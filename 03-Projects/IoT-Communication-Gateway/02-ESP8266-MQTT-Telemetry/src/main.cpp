
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <espMqttClient.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <time.h>
#include <stdint.h>
#include "secrets.h"

// ==========================================
// FIRMWARE CONFIGURATION
// ==========================================
const char* FIRMWARE_VERSION = "0.6.0";
const char* STATION_ID = "FS-ESP8266-01";

// MQTT configuration
const char* BROKER_HOST = "192.0.2.1";
const uint16_t BROKER_PORT = 1883;

const char* MQTT_CLIENT_ID = "FS-ESP8266-PUB-01";

const char* MQTT_TOPIC =
    "fixed-station/FS-ESP8266-01/telemetry";

const uint8_t MQTT_QOS = 1;
const uint16_t MQTT_KEEP_ALIVE = 60;

// Telemetry configuration
const char* SCHEMA_VERSION = "1.0";
const int MEASUREMENT_DURATION = 30;

// Persistent sequence configuration
const char* SEQUENCE_FILE = "/sequence.json";
const char* SEQUENCE_TEMP_FILE = "/sequence.tmp";

// Last verified sequence in PostgreSQL
const uint32_t INITIAL_SEQUENCE = 7;

// Time configuration
const char* TIMEZONE = "WIB-7";
const time_t MIN_VALID_EPOCH = 1767225600;

// Timing configuration
const unsigned long WIFI_TIMEOUT = 20000;
const unsigned long NTP_TIMEOUT = 30000;

const unsigned long WIFI_RETRY_INTERVAL = 15000;
const unsigned long MQTT_RETRY_INTERVAL = 15000;
const unsigned long ACK_TIMEOUT = 15000;

const unsigned long FAST_TEST_INTERVAL = 10000;
const unsigned long HOURLY_INTERVAL = 3600000;

// ==========================================
// OPERATION MODES
// ==========================================
enum OperationMode {
    MANUAL_MODE,
    FAST_TEST_MODE,
    HOURLY_MODE
};

OperationMode currentMode = MANUAL_MODE;

// ==========================================
// GLOBAL STATE
// ==========================================
espMqttClient mqttClient;

uint32_t sequenceNumber = 0;
uint16_t pendingPacketId = 0;

bool filesystemReady = false;
bool sequenceReady = false;

bool awaitingAck = false;
bool ackTimeoutReported = false;

bool previousWiFiStatus = false;
bool ntpConfigured = false;

unsigned long lastWiFiAttempt = 0;
unsigned long lastMqttAttempt = 0;
unsigned long lastPublishTime = 0;
unsigned long publishStartTime = 0;

uint32_t successfulPublishes = 0;

String pendingPayload;
String pendingMessageId;

// ==========================================
// PERSISTENT SEQUENCE STORAGE
// ==========================================
bool readSequenceFile(
    const char* path,
    uint32_t& result
) {
    File file = LittleFS.open(path, "r");

    if (!file) {
        return false;
    }

    JsonDocument doc;

    DeserializationError error =
        deserializeJson(doc, file);

    file.close();

    if (error) {
        return false;
    }

    if (!doc["last_sequence"].is<uint32_t>()) {
        return false;
    }

    result = doc["last_sequence"].as<uint32_t>();

    return result >= INITIAL_SEQUENCE;
}

bool saveSequence(uint32_t value) {
    if (!filesystemReady) {
        return false;
    }

    JsonDocument doc;

    doc["last_sequence"] = value;

    File file = LittleFS.open(
        SEQUENCE_TEMP_FILE,
        "w"
    );

    if (!file) {
        Serial.println(
            "[FAIL] Cannot open temporary sequence file"
        );

        return false;
    }

    size_t expectedSize = measureJson(doc);
    size_t writtenSize = serializeJson(doc, file);

    file.flush();
    file.close();

    if (writtenSize != expectedSize) {
        Serial.println("[FAIL] Sequence write incomplete");
        return false;
    }

    uint32_t verifiedValue = 0;

    if (!readSequenceFile(
            SEQUENCE_TEMP_FILE,
            verifiedValue
        ) || verifiedValue != value) {

        Serial.println(
            "[FAIL] Sequence file verification failed"
        );

        return false;
    }

    if (!LittleFS.rename(
            SEQUENCE_TEMP_FILE,
            SEQUENCE_FILE
        )) {

        Serial.println("[FAIL] Sequence file rename failed");
        return false;
    }

    if (!readSequenceFile(
            SEQUENCE_FILE,
            verifiedValue
        ) || verifiedValue != value) {

        Serial.println(
            "[FAIL] Persistent sequence verification failed"
        );

        return false;
    }

    return true;
}

bool initializeSequenceStorage() {
    Serial.println();
    Serial.println("=== PERSISTENT STORAGE ===");

    // Prevent automatic formatting on mount failure
    LittleFSConfig fsConfig;
    fsConfig.setAutoFormat(false);

    LittleFS.setConfig(fsConfig);

    if (!LittleFS.begin()) {
        Serial.println("[FAIL] LittleFS mount failed");
        Serial.println("[INFO] Publishing disabled");
        Serial.println(
            "[INFO] Filesystem requires inspection"
        );

        return false;
    }

    filesystemReady = true;

    Serial.println("[PASS] LittleFS mounted");

    bool mainExists =
        LittleFS.exists(SEQUENCE_FILE);

    bool tempExists =
        LittleFS.exists(SEQUENCE_TEMP_FILE);

    uint32_t mainValue = 0;
    uint32_t tempValue = 0;

    bool mainValid =
        mainExists &&
        readSequenceFile(SEQUENCE_FILE, mainValue);

    bool tempValid =
        tempExists &&
        readSequenceFile(SEQUENCE_TEMP_FILE, tempValue);

    // First-time initialization
    if (!mainExists && !tempExists) {
        sequenceNumber = INITIAL_SEQUENCE;

        Serial.println(
            "[INFO] Initializing sequence storage"
        );

        if (!saveSequence(sequenceNumber)) {
            return false;
        }
    }

    // Recover highest valid stored sequence
    else if (mainValid || tempValid) {
        sequenceNumber =
            mainValid ? mainValue : tempValue;

        if (tempValid && tempValue > sequenceNumber) {
            sequenceNumber = tempValue;
        }

        if (!mainValid ||
            sequenceNumber != mainValue ||
            tempExists) {

            if (!saveSequence(sequenceNumber)) {
                return false;
            }
        }
    }

    // Do not silently reset corrupted state
    else {
        Serial.println(
            "[FAIL] Stored sequence state is invalid"
        );

        Serial.println("[INFO] Publishing disabled");

        return false;
    }

    Serial.print("[PASS] Loaded sequence: ");
    Serial.println(sequenceNumber);

    Serial.print("Next sequence: ");
    Serial.println(sequenceNumber + 1);

    return true;
}

bool reserveNextSequence() {
    if (!sequenceReady) {
        Serial.println(
            "[FAIL] Persistent sequence unavailable"
        );

        return false;
    }

    if (sequenceNumber == UINT32_MAX) {
        Serial.println("[FAIL] Sequence limit reached");
        return false;
    }

    uint32_t nextSequence = sequenceNumber + 1;

    if (!saveSequence(nextSequence)) {
        sequenceReady = false;

        Serial.println(
            "[FAIL] Cannot persist next sequence"
        );

        Serial.println("[INFO] Publishing disabled");

        return false;
    }

    sequenceNumber = nextSequence;

    Serial.print("[PASS] Sequence persisted: ");
    Serial.println(sequenceNumber);

    return true;
}

// ==========================================
// WIFI CONNECTION
// ==========================================
bool connectWiFi() {
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);

    Serial.println("[INFO] Connecting to Wi-Fi...");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long startTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startTime < WIFI_TIMEOUT) {

        delay(500);
        Serial.print(".");
    }

    Serial.println();

    previousWiFiStatus =
        WiFi.status() == WL_CONNECTED;

    lastWiFiAttempt = millis();

    if (!previousWiFiStatus) {
        Serial.println("[FAIL] Wi-Fi connection timeout");
        return false;
    }

    Serial.println("[PASS] Wi-Fi connected");

    Serial.print("IP Address : ");
    Serial.println(WiFi.localIP());

    Serial.print("RSSI       : ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");

    return true;
}

// ==========================================
// TIME SYNCHRONIZATION
// ==========================================
bool isTimeValid() {
    return time(nullptr) >= MIN_VALID_EPOCH;
}

void configureNtp() {
    configTime(
        TIMEZONE,
        "pool.ntp.org",
        "time.google.com",
        "time.cloudflare.com"
    );

    ntpConfigured = true;
}

void synchronizeTime() {
    Serial.println("[INFO] Synchronizing NTP time...");

    configureNtp();

    unsigned long startTime = millis();

    while (!isTimeValid() &&
           millis() - startTime < NTP_TIMEOUT) {

        delay(500);
        Serial.print(".");
    }

    Serial.println();

    if (isTimeValid()) {
        Serial.println(
            "[PASS] NTP synchronization successful"
        );
    } else {
        Serial.println(
            "[FAIL] NTP synchronization timeout"
        );
    }
}

String formatTimestamp(time_t timestamp) {
    struct tm timeInfo;
    char buffer[32];

    if (localtime_r(
            &timestamp,
            &timeInfo
        ) == nullptr) {

        return "";
    }

    if (strftime(
            buffer,
            sizeof(buffer),
            "%Y-%m-%dT%H:%M:%S",
            &timeInfo
        ) == 0) {

        return "";
    }

    return String(buffer) + "+07:00";
}

// ==========================================
// MESSAGE ID GENERATION
// ==========================================
String generateMessageId() {
    char buffer[96];

    snprintf(
        buffer,
        sizeof(buffer),
        "%s-%06lX-%lu-%08lX-%lu",
        STATION_ID,
        (unsigned long)ESP.getChipId(),
        (unsigned long)time(nullptr),
        (unsigned long)ESP.random(),
        (unsigned long)sequenceNumber
    );

    return String(buffer);
}

// ==========================================
// OPERATION MODE
// ==========================================
const char* getModeName() {
    switch (currentMode) {
        case MANUAL_MODE:
            return "MANUAL";

        case FAST_TEST_MODE:
            return "FAST TEST";

        case HOURLY_MODE:
            return "HOURLY";

        default:
            return "UNKNOWN";
    }
}

void printMenu() {
    Serial.println();
    Serial.println("=== TELEMETRY CONTROL MENU ===");
    Serial.println("p : Publish one dummy telemetry");
    Serial.println("1 : Manual mode");
    Serial.println("2 : Fast test mode (10 seconds)");
    Serial.println("3 : Hourly mode (3600 seconds)");
    Serial.println("s : Show system status");
    Serial.println("h : Show command menu");
    Serial.println("==============================");
}

void setOperationMode(OperationMode mode) {
    currentMode = mode;

    lastPublishTime = millis();

    Serial.print("[INFO] Operation mode: ");
    Serial.println(getModeName());
}

// ==========================================
// MQTT CALLBACKS
// ==========================================
void onMqttConnect(bool sessionPresent) {
    Serial.println();
    Serial.println("[PASS] MQTT broker connected");
    Serial.println("[PASS] MQTT CONNACK received");

    Serial.print("Session Present: ");
    Serial.println(sessionPresent ? "YES" : "NO");

    printMenu();
}

void onMqttDisconnect(
    espMqttClientTypes::DisconnectReason reason
) {
    Serial.println();
    Serial.println("[WARNING] MQTT disconnected");

    Serial.print("Disconnect Reason: ");
    Serial.println(static_cast<int>(reason));

    if (awaitingAck) {
        currentMode = MANUAL_MODE;

        Serial.println(
            "[WARNING] Pending telemetry outcome uncertain"
        );

        Serial.println(
            "[INFO] Automatic publishing paused"
        );
    }
}

void onMqttPublish(uint16_t packetId) {
    Serial.println();
    Serial.println("=== MQTT ACKNOWLEDGEMENT ===");

    Serial.print("Received Packet ID : ");
    Serial.println(packetId);

    if (!awaitingAck ||
        packetId != pendingPacketId) {

        Serial.println("[WARNING] Unexpected packet ID");
        return;
    }

    Serial.println("[PASS] MQTT PUBACK received");

    Serial.print("Message ID       : ");
    Serial.println(pendingMessageId);

    Serial.print("ACK elapsed time : ");
    Serial.print(millis() - publishStartTime);
    Serial.println(" ms");

    successfulPublishes++;

    awaitingAck = false;
    ackTimeoutReported = false;

    pendingPacketId = 0;

    pendingPayload = "";
    pendingMessageId = "";

    Serial.print("Acknowledged publishes: ");
    Serial.println(successfulPublishes);

    Serial.println(
        "[INFO] Verify database storage separately"
    );
}

// ==========================================
// MQTT CONFIGURATION
// ==========================================
void configureMqtt() {
    mqttClient.setServer(
        BROKER_HOST,
        BROKER_PORT
    );

    mqttClient.setCredentials(
        MQTT_USERNAME,
        MQTT_PASSWORD
    );

    mqttClient.setClientId(MQTT_CLIENT_ID);
    mqttClient.setKeepAlive(MQTT_KEEP_ALIVE);
    mqttClient.setCleanSession(true);

    mqttClient.onConnect(onMqttConnect);
    mqttClient.onDisconnect(onMqttDisconnect);
    mqttClient.onPublish(onMqttPublish);

    Serial.println("[PASS] MQTT client configured");
}

void connectMqtt() {
    if (WiFi.status() != WL_CONNECTED ||
        mqttClient.connected()) {

        return;
    }

    lastMqttAttempt = millis();

    Serial.println(
        "[INFO] Connecting to MQTT broker..."
    );

    mqttClient.connect();
}

// ==========================================
// WIFI & MQTT CONNECTION MANAGEMENT
// ==========================================
void maintainConnections() {
    unsigned long now = millis();

    bool wifiConnected =
        WiFi.status() == WL_CONNECTED;

    if (!wifiConnected) {
        if (previousWiFiStatus) {
            Serial.println("[WARNING] Wi-Fi lost");

            if (awaitingAck) {
                currentMode = MANUAL_MODE;

                Serial.println(
                    "[INFO] Automatic publishing paused"
                );
            }
        }

        if (now - lastWiFiAttempt >=
            WIFI_RETRY_INTERVAL) {

            lastWiFiAttempt = now;

            Serial.println(
                "[INFO] Attempting Wi-Fi reconnect"
            );

            WiFi.reconnect();
        }
    } else {
        if (!previousWiFiStatus) {
            Serial.println(
                "[PASS] Wi-Fi connection recovered"
            );

            Serial.print("IP Address: ");
            Serial.println(WiFi.localIP());

            if (!ntpConfigured || !isTimeValid()) {
                configureNtp();
            }
        }

        if (!mqttClient.connected() &&
            now - lastMqttAttempt >=
            MQTT_RETRY_INTERVAL) {

            connectMqtt();
        }
    }

    previousWiFiStatus = wifiConnected;
}

// ==========================================
// JSON TELEMETRY GENERATION
// ==========================================
bool generateTelemetry() {
    if (!isTimeValid()) {
        Serial.println("[FAIL] System time invalid");
        return false;
    }

    time_t windowEnd = time(nullptr);

    time_t windowStart =
        windowEnd - MEASUREMENT_DURATION;

    String startTimestamp =
        formatTimestamp(windowStart);

    String endTimestamp =
        formatTimestamp(windowEnd);

    if (startTimestamp.isEmpty() ||
        endTimestamp.isEmpty()) {

        Serial.println(
            "[FAIL] Timestamp formatting failed"
        );

        return false;
    }

    // Save sequence before attempting transmission
    if (!reserveNextSequence()) {
        return false;
    }

    pendingMessageId = generateMessageId();

    float sensor1 =
        random(3000, 8001) / 100.0f;

    float sensor2 =
        random(2400, 3501) / 100.0f;

    JsonDocument doc;

    doc["schema_version"] = SCHEMA_VERSION;
    doc["station_id"] = STATION_ID;
    doc["message_id"] = pendingMessageId;
    doc["sequence_number"] = sequenceNumber;
    doc["data_type"] = "dummy";

    doc["window_start"] = startTimestamp;
    doc["window_end"] = endTimestamp;

    doc["position"] = nullptr;

    JsonArray sensors =
        doc["sensors"].to<JsonArray>();

    JsonObject sensor1Object =
        sensors.add<JsonObject>();

    sensor1Object["id"] = "sensor_1";
    sensor1Object["value"] = sensor1;
    sensor1Object["unit"] = "%";
    sensor1Object["status"] = "dummy";

    JsonObject sensor2Object =
        sensors.add<JsonObject>();

    sensor2Object["id"] = "sensor_2";
    sensor2Object["value"] = sensor2;
    sensor2Object["unit"] = "C";
    sensor2Object["status"] = "dummy";

    if (doc.overflowed()) {
        Serial.println("[FAIL] JSON allocation failed");
        return false;
    }

    pendingPayload = "";

    size_t expectedSize = measureJson(doc);

    size_t actualSize =
        serializeJson(doc, pendingPayload);

    if (actualSize == 0 ||
        actualSize != expectedSize) {

        Serial.println(
            "[FAIL] JSON serialization failed"
        );

        return false;
    }

    Serial.println();
    Serial.println("=== DUMMY TELEMETRY DATA ===");

    serializeJsonPretty(doc, Serial);
    Serial.println();

    return true;
}

// ==========================================
// MQTT TELEMETRY PUBLISH
// ==========================================
void publishTelemetry() {
    if (!sequenceReady) {
        Serial.println(
            "[FAIL] Persistent storage unavailable"
        );

        return;
    }

    if (!mqttClient.connected()) {
        Serial.println(
            "[FAIL] MQTT broker not connected"
        );

        return;
    }

    if (awaitingAck) {
        Serial.println(
            "[WARNING] Waiting for previous PUBACK"
        );

        return;
    }

    if (!generateTelemetry()) {
        currentMode = MANUAL_MODE;
        return;
    }

    Serial.println();
    Serial.println("=== MQTT TRANSMISSION ===");

    Serial.print("Topic        : ");
    Serial.println(MQTT_TOPIC);

    Serial.print("Message ID   : ");
    Serial.println(pendingMessageId);

    Serial.print("Sequence     : ");
    Serial.println(sequenceNumber);

    Serial.print("QoS          : ");
    Serial.println(MQTT_QOS);

    Serial.print("Payload Size : ");
    Serial.print(pendingPayload.length());
    Serial.println(" bytes");

    publishStartTime = millis();

    pendingPacketId = mqttClient.publish(
        MQTT_TOPIC,
        MQTT_QOS,
        false,
        reinterpret_cast<const uint8_t*>(
            pendingPayload.c_str()
        ),
        pendingPayload.length()
    );

    if (pendingPacketId == 0) {
        Serial.println(
            "[FAIL] Publish request rejected"
        );

        Serial.println(
            "[INFO] Reserved sequence will not be reused"
        );

        currentMode = MANUAL_MODE;

        return;
    }

    awaitingAck = true;
    ackTimeoutReported = false;

    lastPublishTime = millis();

    Serial.print("Packet ID    : ");
    Serial.println(pendingPacketId);

    Serial.println(
        "[INFO] Waiting for MQTT PUBACK..."
    );
}

// ==========================================
// AUTOMATIC TELEMETRY
// ==========================================
void handleAutomaticTelemetry() {
    if (currentMode == MANUAL_MODE) {
        return;
    }

    if (!sequenceReady ||
        !mqttClient.connected() ||
        !isTimeValid() ||
        awaitingAck) {

        return;
    }

    unsigned long interval =
        currentMode == FAST_TEST_MODE
        ? FAST_TEST_INTERVAL
        : HOURLY_INTERVAL;

    if (millis() - lastPublishTime >= interval) {
        lastPublishTime = millis();

        publishTelemetry();
    }
}

// ==========================================
// ACK TIMEOUT MONITORING
// ==========================================
void monitorPublishAcknowledgement() {
    // Read fresh time after publish processing
    unsigned long now = millis();

    if (awaitingAck &&
        !ackTimeoutReported &&
        now - publishStartTime >= ACK_TIMEOUT) {

        ackTimeoutReported = true;

        currentMode = MANUAL_MODE;

        Serial.println("[WARNING] PUBACK timeout");

        Serial.println(
            "[INFO] Automatic publishing paused"
        );

        Serial.println(
            "[INFO] Pending message retained for diagnosis"
        );
    }
}

// ==========================================
// SYSTEM STATUS
// ==========================================
void printSystemStatus() {
    Serial.println();
    Serial.println("=== SYSTEM STATUS ===");

    Serial.print("Firmware : ");
    Serial.println(FIRMWARE_VERSION);

    Serial.print("Mode     : ");
    Serial.println(getModeName());

    Serial.print("Wi-Fi    : ");
    Serial.println(
        WiFi.status() == WL_CONNECTED
        ? "CONNECTED"
        : "DISCONNECTED"
    );

    Serial.print("NTP      : ");
    Serial.println(
        isTimeValid()
        ? "TIME VALID"
        : "TIME INVALID"
    );

    Serial.print("MQTT     : ");
    Serial.println(
        mqttClient.connected()
        ? "CONNECTED"
        : "DISCONNECTED"
    );

    Serial.print("LittleFS : ");
    Serial.println(
        filesystemReady
        ? "MOUNTED"
        : "UNAVAILABLE"
    );

    Serial.print("Sequence Storage : ");
    Serial.println(
        sequenceReady
        ? "READY"
        : "UNAVAILABLE"
    );

    Serial.print("Sequence : ");
    Serial.println(sequenceNumber);

    Serial.print("Pending ACK : ");
    Serial.println(awaitingAck ? "YES" : "NO");

    Serial.print("Acknowledged Publishes : ");
    Serial.println(successfulPublishes);

    Serial.print("Free Heap : ");
    Serial.print(ESP.getFreeHeap());
    Serial.println(" bytes");

    Serial.print("Uptime : ");
    Serial.print(millis() / 1000);
    Serial.println(" seconds");
}

// ==========================================
// SERIAL INPUT
// ==========================================
void handleSerialInput() {
    while (Serial.available() > 0) {
        char command = Serial.read();

        switch (command) {
            case 'p':
            case 'P':
                publishTelemetry();
                break;

            case '1':
                setOperationMode(MANUAL_MODE);
                break;

            case '2':
                setOperationMode(FAST_TEST_MODE);
                break;

            case '3':
                setOperationMode(HOURLY_MODE);
                break;

            case 's':
            case 'S':
                printSystemStatus();
                break;

            case 'h':
            case 'H':
                printMenu();
                break;

            case '\r':
            case '\n':
                break;

            default:
                Serial.println(
                    "[WARNING] Invalid command"
                );

                break;
        }
    }
}

// ==========================================
// INITIALIZATION
// ==========================================
void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("========================================");
    Serial.println("FIXED STATION GATEWAY FIRMWARE");
    Serial.println("BRIN INTERNSHIP 2026");
    Serial.println("========================================");

    Serial.print("Firmware Version : ");
    Serial.println(FIRMWARE_VERSION);

    Serial.print("Station ID       : ");
    Serial.println(STATION_ID);

    randomSeed(ESP.random());

    // Restore persistent sequence number
    sequenceReady = initializeSequenceStorage();

    configureMqtt();

    if (connectWiFi()) {
        synchronizeTime();
        connectMqtt();
    }

    // Always begin in manual mode
    setOperationMode(MANUAL_MODE);

    printSystemStatus();
    printMenu();
}

// ==========================================
// MAIN LOOP
// ==========================================
void loop() {
    mqttClient.loop();

    maintainConnections();

    handleSerialInput();

    handleAutomaticTelemetry();

    monitorPublishAcknowledgement();

    delay(10);
}
