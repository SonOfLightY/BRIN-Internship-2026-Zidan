
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 01.5 - Graphics Primitives
 * Author  : Zidan Fadil Yahya
 *
 * Description:
 * SIM800L HMI prototype using simulated modem
 * telemetry and TFT_eSPI graphics primitives.
 */

#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft;

// ========================================
// 1. SYSTEM CONFIGURATION
// ========================================

constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t UPDATE_INTERVAL_MS = 1000;
constexpr uint32_t SCENARIO_INTERVAL_MS = 8000;

// ========================================
// 2. RGB565 DESIGN SYSTEM
// ========================================

constexpr uint16_t COLOR_BG      = 0x08A5;
constexpr uint16_t COLOR_CARD    = 0x1947;
constexpr uint16_t COLOR_PRIMARY = 0x3C1E;
constexpr uint16_t COLOR_SUCCESS = 0x262B;
constexpr uint16_t COLOR_WARNING = 0xF4E1;
constexpr uint16_t COLOR_ERROR   = 0xEA28;
constexpr uint16_t COLOR_TEXT    = 0xFFDF;
constexpr uint16_t COLOR_MUTED   = 0x9517;
constexpr uint16_t COLOR_BORDER  = 0x32AA;
constexpr uint16_t COLOR_TRACK   = 0x42AD;

// ========================================
// 3. MODEM DATA MODEL
// ========================================

enum ModemState
{
    MODEM_ONLINE,
    MODEM_CONNECTING,
    MODEM_OFFLINE
};

struct ModemData
{
    ModemState state;
    int16_t rssi;
    bool rssiValid;
    uint8_t signalBars;
    uint8_t progress;

    const char* network;
    const char* registration;
    const char* mqttStatus;
};

ModemData modem;

uint32_t lastUpdate = 0;
uint32_t lastScenario = 0;
uint32_t bootTime = 0;
uint8_t scenario = 0;

// ========================================
// 4. HARDWARE INITIALIZATION
// ========================================

void disableRGB()
{
    const uint8_t pins[] = {4, 16, 17};

    for (uint8_t pin : pins)
    {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, HIGH);
    }
}

// ========================================
// 5. SIMULATED MODEM DATA
// ========================================

void updateDummyData()
{
    uint32_t seconds =
        (millis() - bootTime) / 1000;

    switch (scenario)
    {
        case 0:
            modem.state = MODEM_ONLINE;
            modem.rssi = -75 - (seconds % 5);
            modem.rssiValid = true;
            modem.signalBars = 4;
            modem.progress = (seconds % 10) * 10;
            modem.network = "GPRS";
            modem.registration = "REGISTERED";
            modem.mqttStatus = "CONNECTED";
            break;

        case 1:
            modem.state = MODEM_CONNECTING;
            modem.rssi = -91 - (seconds % 3);
            modem.rssiValid = true;
            modem.signalBars = 2;
            modem.progress = 0;
            modem.network = "GSM";
            modem.registration = "SEARCHING";
            modem.mqttStatus = "CONNECTING";
            break;

        default:
            modem.state = MODEM_OFFLINE;
            modem.rssi = 0;
            modem.rssiValid = false;
            modem.signalBars = 0;
            modem.progress = 0;
            modem.network = "--";
            modem.registration = "NO NETWORK";
            modem.mqttStatus = "DISCONNECTED";
            break;
    }
}

uint16_t getStatusColor()
{
    switch (modem.state)
    {
        case MODEM_ONLINE:
            return COLOR_SUCCESS;

        case MODEM_CONNECTING:
            return COLOR_WARNING;

        default:
            return COLOR_ERROR;
    }
}

const char* getStateName()
{
    switch (modem.state)
    {
        case MODEM_ONLINE:
            return "ONLINE";

        case MODEM_CONNECTING:
            return "CONNECTING";

        default:
            return "OFFLINE";
    }
}

// ========================================
// 6. REUSABLE GRAPHICS COMPONENTS
// ========================================

void drawText(
    const char* text,
    int16_t x,
    int16_t y,
    uint16_t color,
    uint16_t background,
    uint8_t font = 1
)
{
    tft.setTextDatum(TL_DATUM);
    tft.setTextSize(1);
    tft.setTextColor(color, background);
    tft.drawString(text, x, y, font);
}

void drawCard(
    int16_t x,
    int16_t y,
    int16_t width,
    int16_t height
)
{
    tft.fillRoundRect(
        x, y,
        width, height,
        6,
        COLOR_CARD
    );
}

void drawSignalBars(
    int16_t x,
    int16_t bottom,
    uint8_t activeBars,
    uint16_t color
)
{
    activeBars = constrain(activeBars, 0, 5);

    for (uint8_t i = 0; i < 5; i++)
    {
        int16_t height = (i + 1) * 7;

        uint16_t barColor =
            (i < activeBars)
            ? color
            : COLOR_TRACK;

        tft.fillRect(
            x + i * 10,
            bottom - height,
            7,
            height,
            barColor
        );
    }
}

void drawProgressBar(
    int16_t x,
    int16_t y,
    int16_t width,
    int16_t height,
    uint8_t percent
)
{
    percent = constrain(percent, 0, 100);

    tft.fillRoundRect(
        x, y,
        width, height,
        4,
        COLOR_TRACK
    );

    int16_t filledWidth =
        ((uint32_t)width * percent) / 100;

    if (filledWidth >= 8)
    {
        tft.fillRoundRect(
            x, y,
            filledWidth, height,
            4,
            COLOR_PRIMARY
        );
    }
    else if (filledWidth > 0)
    {
        tft.fillRect(
            x + 2,
            y + 2,
            filledWidth,
            height - 4,
            COLOR_PRIMARY
        );
    }
}

void drawStatusIcon(int16_t x, int16_t y)
{
    uint16_t color = getStatusColor();

    if (modem.state == MODEM_CONNECTING)
    {
        // Warning triangle
        tft.fillTriangle(
            x, y - 5,
            x - 5, y + 4,
            x + 5, y + 4,
            color
        );
    }
    else if (modem.state == MODEM_OFFLINE)
    {
        // Disconnected indicator
        tft.drawCircle(x, y, 5, color);

        tft.drawLine(
            x - 3, y - 3,
            x + 3, y + 3,
            color
        );
    }
    else
    {
        tft.fillCircle(x, y, 4, color);
    }
}

// ========================================
// 7. STATIC DASHBOARD LAYER
// ========================================

void drawStaticDashboard()
{
    tft.fillScreen(COLOR_BG);

    // Header
    tft.fillRect(
        0, 0,
        320, 34,
        COLOR_CARD
    );

    drawText(
        "CELLULAR GATEWAY",
        12, 3,
        COLOR_TEXT, COLOR_CARD,
        2
    );

    drawText(
        "SIM800L | HMI Prototype",
        12, 21,
        COLOR_MUTED, COLOR_CARD
    );

    // Signal strength card
    drawCard(10, 44, 146, 82);

    drawText(
        "SIGNAL STRENGTH",
        20, 52,
        COLOR_MUTED, COLOR_CARD
    );

    // Network card
    drawCard(164, 44, 146, 82);

    drawText(
        "NETWORK STATUS",
        174, 52,
        COLOR_MUTED, COLOR_CARD
    );

    // Data transmission card
    drawCard(10, 134, 300, 66);

    drawText(
        "DATA TRANSMISSION",
        20, 142,
        COLOR_MUTED, COLOR_CARD
    );

    drawText(
        "MQTT",
        20, 181,
        COLOR_MUTED, COLOR_CARD
    );

    // Footer separator
    tft.drawFastHLine(
        10, 208,
        300,
        COLOR_BORDER
    );

    drawText(
        "DEMO MODE",
        250, 220,
        COLOR_WARNING, COLOR_BG
    );
}

// ========================================
// 8. DYNAMIC DASHBOARD LAYER
// ========================================

void updateDashboard()
{
    uint16_t statusColor = getStatusColor();
    char buffer[40];

    // A. Modem status
    tft.fillRect(
        220, 5,
        100, 24,
        COLOR_CARD
    );

    drawStatusIcon(230, 17);

    drawText(
        getStateName(),
        240, 13,
        statusColor, COLOR_CARD
    );

    // B. Signal strength
    tft.fillRect(
        18, 67,
        130, 48,
        COLOR_CARD
    );

    drawSignalBars(
        20, 109,
        modem.signalBars,
        statusColor
    );

    if (modem.rssiValid)
    {
        snprintf(
            buffer,
            sizeof(buffer),
            "%d",
            modem.rssi
        );
    }
    else
    {
        snprintf(buffer, sizeof(buffer), "--");
    }

    drawText(
        buffer,
        80, 77,
        COLOR_TEXT, COLOR_CARD,
        2
    );

    drawText(
        "dBm",
        80, 99,
        COLOR_MUTED, COLOR_CARD
    );

    // C. Network status
    tft.fillRect(
        172, 67,
        130, 48,
        COLOR_CARD
    );

    drawText(
        modem.network,
        174, 74,
        COLOR_TEXT, COLOR_CARD,
        2
    );

    tft.fillCircle(
        178, 106,
        3,
        statusColor
    );

    drawText(
        modem.registration,
        187, 102,
        statusColor, COLOR_CARD
    );

    // D. Data transmission
    tft.fillRect(
        260, 140,
        40, 14,
        COLOR_CARD
    );

    snprintf(
        buffer,
        sizeof(buffer),
        "%u%%",
        (unsigned)modem.progress
    );

    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(COLOR_TEXT, COLOR_CARD);
    tft.drawString(buffer, 300, 142, 1);

    drawProgressBar(
        20, 160,
        280, 8,
        modem.progress
    );

    // E. MQTT status
    tft.fillRect(
        180, 177,
        120, 17,
        COLOR_CARD
    );

    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(statusColor, COLOR_CARD);

    tft.drawString(
        modem.mqttStatus,
        300, 181,
        1
    );

    // F. Uptime
    uint32_t totalSeconds =
        (millis() - bootTime) / 1000;

    snprintf(
        buffer,
        sizeof(buffer),
        "UPTIME %02lu:%02lu:%02lu",
        (unsigned long)(totalSeconds / 3600),
        (unsigned long)((totalSeconds / 60) % 60),
        (unsigned long)(totalSeconds % 60)
    );

    tft.fillRect(
        10, 215,
        220, 20,
        COLOR_BG
    );

    drawText(
        buffer,
        12, 220,
        COLOR_MUTED, COLOR_BG
    );
}

// ========================================
// 9. PERFORMANCE MONITORING
// ========================================

void reportTelemetry(uint32_t renderUs)
{
    char rssiText[16];

    if (modem.rssiValid)
    {
        snprintf(
            rssiText,
            sizeof(rssiText),
            "%d dBm",
            modem.rssi
        );
    }
    else
    {
        snprintf(
            rssiText,
            sizeof(rssiText),
            "N/A"
        );
    }

    Serial.printf(
        "[DEMO] State: %-10s "
        "| RSSI: %-8s "
        "| Progress: %3u%% "
        "| Render: %.2f ms "
        "| Heap: %u B\n",
        getStateName(),
        rssiText,
        (unsigned)modem.progress,
        renderUs / 1000.0f,
        (unsigned)ESP.getFreeHeap()
    );
}

// ========================================
// 10. MAIN APPLICATION
// ========================================

void setup()
{
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" SIM800L HMI PROTOTYPE");
    Serial.println(" Phase 01.5 - Graphics Primitives");
    Serial.println("================================");
    Serial.println("DATA SOURCE: SIMULATION ONLY");

    disableRGB();

    tft.init();
    tft.setRotation(1);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    Serial.printf(
        "Resolution: %d x %d\n",
        tft.width(),
        tft.height()
    );

    bootTime = millis();

    updateDummyData();

    uint32_t start = micros();

    drawStaticDashboard();
    updateDashboard();

    uint32_t elapsed = micros() - start;

    Serial.printf(
        "Initial full render: %.2f ms\n",
        elapsed / 1000.0f
    );

    Serial.printf(
        "Free heap: %u bytes\n",
        (unsigned)ESP.getFreeHeap()
    );

    Serial.printf(
        "Largest block: %u bytes\n",
        (unsigned)ESP.getMaxAllocHeap()
    );

    lastUpdate = millis();
    lastScenario = lastUpdate;

    Serial.println("[SYSTEM READY]");
}

void loop()
{
    uint32_t now = millis();

    // Change simulated modem state
    if (now - lastScenario >= SCENARIO_INTERVAL_MS)
    {
        lastScenario = now;

        scenario = (scenario + 1) % 3;

        Serial.printf(
            "\n[SCENARIO CHANGE] ID: %u\n",
            (unsigned)scenario
        );
    }

    // Update dynamic display regions
    if (now - lastUpdate >= UPDATE_INTERVAL_MS)
    {
        lastUpdate = now;

        updateDummyData();

        uint32_t start = micros();

        updateDashboard();

        uint32_t elapsed = micros() - start;

        reportTelemetry(elapsed);
    }

    yield();
}
