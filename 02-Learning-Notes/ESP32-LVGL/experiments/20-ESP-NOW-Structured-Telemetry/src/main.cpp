
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_random.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <cstring>

constexpr uint8_t CHANNEL = 6;
constexpr uint8_t VERSION = 1;
constexpr uint32_t MAGIC = 0x45585020;
constexpr uint32_t INTERVAL_MS = 1000;
constexpr uint32_t TEST_PACKETS = 100;

enum Stage : uint8_t
{
    BOOTING,
    SEARCHING,
    REGISTERED,
    GPRS_READY,
    ONLINE,
    MQTT_DOWN
};

struct TelemetryPacket
{
    uint32_t magic;
    uint32_t sessionId;
    uint32_t sequence;
    uint32_t uptimeMs;

    uint8_t version;
    uint8_t stage;
    uint8_t csq;
    uint8_t flags;

    int16_t signalPercent;
    int16_t rssiEstimate;
};

static_assert(sizeof(TelemetryPacket) == 24);

const char* stageName(uint8_t stage)
{
    switch (stage)
    {
        case BOOTING: return "BOOTING";
        case SEARCHING: return "SEARCHING";
        case REGISTERED: return "REGISTERED";
        case GPRS_READY: return "GPRS_READY";
        case ONLINE: return "ONLINE";
        case MQTT_DOWN: return "MQTT_DOWN";
        default: return "UNKNOWN";
    }
}

void requireOK(esp_err_t result)
{
    if (result == ESP_OK)
        return;

    Serial.printf("[FAIL] %s\n",
        esp_err_to_name(result));

    while (true)
        delay(1000);
}

void initializeWireless()
{
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(false);
    WiFi.setSleep(false);

    requireOK(
        esp_wifi_set_channel(
            CHANNEL,
            WIFI_SECOND_CHAN_NONE
        )
    );

    uint8_t mac[6] = {};
    bool valid = false;

    for (int attempt = 0; attempt < 20; attempt++)
    {
        if (esp_wifi_get_mac(WIFI_IF_STA, mac) == ESP_OK)
        {
            for (uint8_t value : mac)
                valid |= (value != 0);

            if (valid)
                break;
        }

        delay(100);
    }

    if (!valid)
        requireOK(ESP_FAIL);

    Serial.printf(
        "[PASS] STA MAC: %02X:%02X:%02X:%02X:%02X:%02X\n",
        mac[0], mac[1], mac[2],
        mac[3], mac[4], mac[5]
    );

    uint8_t actualChannel;
    wifi_second_chan_t secondary;

    requireOK(
        esp_wifi_get_channel(
            &actualChannel,
            &secondary
        )
    );

    if (actualChannel != CHANNEL)
        requireOK(ESP_FAIL);

    Serial.printf(
        "[PASS] Channel: %u\n",
        actualChannel
    );

    requireOK(esp_now_init());

    Serial.printf(
        "[INFO] Payload size: %u bytes\n",
        (unsigned)sizeof(TelemetryPacket)
    );
}

void printTelemetry(
    const char* prefix,
    const TelemetryPacket& p
)
{
    Serial.printf(
        "[%s] Session: %08lX | Seq: %lu "
        "| Stage: %s | CSQ: %u "
        "| Signal: %d | RSSI_EST: %d "
        "| GSM: %u | GPRS: %u | MQTT: %u "
        "| Uptime: %lu ms\n",
        prefix,
        (unsigned long)p.sessionId,
        (unsigned long)p.sequence,
        stageName(p.stage),
        p.csq,
        p.signalPercent,
        p.rssiEstimate,
        (p.flags & 1) != 0,
        (p.flags & 2) != 0,
        (p.flags & 4) != 0,
        (unsigned long)p.uptimeMs
    );
}

#if ROLE_SENDER

#include "peer_mac.h"

struct SimulationFrame
{
    Stage stage;
    uint8_t csq;
};

static const SimulationFrame frames[] = {
    {BOOTING,    99},
    {SEARCHING,  99},
    {SEARCHING,   4},
    {REGISTERED, 12},
    {GPRS_READY, 18},
    {ONLINE,     22},
    {ONLINE,     26},
    {ONLINE,     31},
    {ONLINE,     24},
    {ONLINE,     18},
    {ONLINE,      9},
    {MQTT_DOWN,   5},
    {MQTT_DOWN,   0},
    {SEARCHING,  99},
    {SEARCHING,   7},
    {REGISTERED, 14},
    {GPRS_READY, 20},
    {ONLINE,     22},
    {ONLINE,     25},
    {ONLINE,     23}
};

constexpr uint32_t FRAME_COUNT =
    sizeof(frames) / sizeof(frames[0]);

static uint32_t sessionId = 0;
static uint32_t sequence = 0;
static uint32_t lastSend = 0;
static uint32_t submitted = 0;
static bool running = false;

TelemetryPacket createPacket()
{
    const auto& frame =
        frames[(sequence - 1) % FRAME_COUNT];

    TelemetryPacket p = {};

    p.magic = MAGIC;
    p.version = VERSION;
    p.sessionId = sessionId;
    p.sequence = sequence;
    p.uptimeMs = millis();
    p.stage = frame.stage;
    p.csq = frame.csq;

    bool valid = p.csq <= 31;

    p.signalPercent = valid
        ? (p.csq * 100 + 15) / 31
        : -1;

    p.rssiEstimate = valid
        ? -113 + 2 * p.csq
        : -32768;

    if (p.stage >= REGISTERED)
        p.flags |= 1;

    if (p.stage >= GPRS_READY)
        p.flags |= 2;

    if (p.stage == ONLINE)
        p.flags |= 4;

    return p;
}

#else

static QueueHandle_t rxQueue = nullptr;
static uint32_t sessionId = 0;
static uint32_t received = 0;
static bool hasSession = false;

void onReceive(
    const esp_now_recv_info_t* info,
    const uint8_t* data,
    int length
)
{
    if (length != sizeof(TelemetryPacket))
        return;

    TelemetryPacket p;
    memcpy(&p, data, sizeof(p));

    xQueueSend(rxQueue, &p, 0);
}

#endif

void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n========================");
    Serial.println("Experiment 20 - ESP-NOW");
    Serial.println("Structured Telemetry");
    Serial.println("Source: SIMULATION");
    Serial.println("========================");

    initializeWireless();

#if ROLE_SENDER

    esp_now_peer_info_t peer = {};

    memcpy(peer.peer_addr, RECEIVER_MAC, 6);

    peer.channel = CHANNEL;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = false;

    requireOK(esp_now_add_peer(&peer));

    Serial.println("[PASS] Unicast peer registered");
    Serial.println("[PASS] Sender ready");
    Serial.println("[READY] Type s to start test");

#else

    rxQueue = xQueueCreate(
        32,
        sizeof(TelemetryPacket)
    );

    if (rxQueue == nullptr)
        requireOK(ESP_ERR_NO_MEM);

    requireOK(
        esp_now_register_recv_cb(onReceive)
    );

    Serial.println("[PASS] Receiver ready");

#endif
}

void loop()
{
#if ROLE_SENDER

    while (Serial.available())
    {
        char command = Serial.read();

        if (command == 's' && !running)
        {
            sessionId = esp_random();
            sequence = 0;
            submitted = 0;
            lastSend = millis();
            running = true;

            Serial.printf(
                "[SESSION] Started: %08lX\n",
                (unsigned long)sessionId
            );
        }
    }

    if (running &&
        millis() - lastSend >= INTERVAL_MS)
    {
        lastSend = millis();
        sequence++;

        TelemetryPacket packet = createPacket();

        esp_err_t result = esp_now_send(
            RECEIVER_MAC,
            reinterpret_cast<uint8_t*>(&packet),
            sizeof(packet)
        );

        if (result == ESP_OK)
            submitted++;

        printTelemetry("TX", packet);

        Serial.printf(
            "[SUBMIT] %s\n",
            esp_err_to_name(result)
        );

        if (sequence == TEST_PACKETS)
        {
            running = false;

            Serial.printf(
                "[DONE] Attempts: %lu | Submitted: %lu\n",
                (unsigned long)sequence,
                (unsigned long)submitted
            );
        }
    }

#else

    TelemetryPacket packet;

    while (xQueueReceive(
        rxQueue, &packet, 0
    ) == pdTRUE)
    {
        if (packet.magic != MAGIC ||
            packet.version != VERSION)
        {
            Serial.println("[REJECT] Invalid header");
            continue;
        }

        if (!hasSession ||
            packet.sessionId != sessionId)
        {
            hasSession = true;
            sessionId = packet.sessionId;
            received = 0;

            Serial.printf(
                "[SESSION] New: %08lX\n",
                (unsigned long)sessionId
            );
        }

        received++;

        printTelemetry("RX", packet);

        Serial.printf(
            "[COUNT] Received: %lu\n",
            (unsigned long)received
        );
    }

#endif

    delay(5);
}
