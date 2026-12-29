
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 02.2 - Touch Controller Identification
 *           02.3 - Raw Touch Coordinate Reading
 */

#include <Arduino.h>
#include <Wire.h>
#include <TFT_eSPI.h>

TFT_eSPI tft;

// ========================================
// 1. HARDWARE CONFIGURATION
// ========================================

constexpr uint8_t TOUCH_SDA = 33;
constexpr uint8_t TOUCH_SCL = 32;
constexpr uint8_t TOUCH_ADDR = 0x15;

constexpr uint32_t I2C_CLOCK = 100000;
constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t POLL_INTERVAL_MS = 50;

// Touch controller registers
constexpr uint8_t REG_TOUCH_NUM = 0x02;
constexpr uint8_t REG_CHIP_ID = 0xA7;
constexpr uint8_t REG_FW_VERSION = 0xA9;
constexpr uint8_t REG_FACTORY_ID = 0xAA;

// ========================================
// 2. RUNTIME VARIABLES
// ========================================

uint32_t lastPoll = 0;
uint32_t lastReport = 0;

uint32_t successfulReads = 0;
uint32_t failedReads = 0;
uint32_t touchSamples = 0;

bool wasPressed = false;

// ========================================
// 3. RGB LED CONTROL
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
// 4. I2C REGISTER READING
// ========================================

bool readRegisters(
    uint8_t reg,
    uint8_t* buffer,
    size_t length
)
{
    Wire.beginTransmission(TOUCH_ADDR);
    Wire.write(reg);

    // Repeated START
    uint8_t result =
        Wire.endTransmission(false);

    if (result != 0)
    {
        return false;
    }

    size_t received = Wire.requestFrom(
        TOUCH_ADDR,
        length,
        true
    );

    if (received != length)
    {
        while (Wire.available())
        {
            Wire.read();
        }

        return false;
    }

    for (size_t i = 0; i < length; i++)
    {
        int value = Wire.read();

        if (value < 0)
        {
            return false;
        }

        buffer[i] = (uint8_t)value;
    }

    return true;
}

// ========================================
// 5. CHIP IDENTIFICATION
// ========================================

const char* identifyChip(uint8_t chipID)
{
    switch (chipID)
    {
        case 0x20:
            return "CST716";

        case 0xB4:
            return "CST816S";

        case 0xB5:
            return "CST816T";

        case 0xB6:
            return "CST816D";

        case 0xB7:
            return "CST820";

        default:
            return "UNKNOWN";
    }
}

void identifyController()
{
    Serial.println(
        "\n[CONTROLLER IDENTIFICATION]"
    );

    uint8_t chipID = 0;
    uint8_t firmware = 0;
    uint8_t factory = 0;

    if (readRegisters(REG_CHIP_ID, &chipID, 1))
    {
        Serial.printf(
            "Chip ID (0xA7): 0x%02X\n",
            (unsigned)chipID
        );

        Serial.printf(
            "Controller candidate: %s\n",
            identifyChip(chipID)
        );
    }
    else
    {
        Serial.println(
            "[WARN] Chip ID read failed"
        );
    }

    if (readRegisters(
            REG_FW_VERSION, &firmware, 1))
    {
        Serial.printf(
            "Firmware (0xA9): 0x%02X\n",
            (unsigned)firmware
        );
    }
    else
    {
        Serial.println(
            "[WARN] Firmware version unavailable"
        );
    }

    if (readRegisters(
            REG_FACTORY_ID, &factory, 1))
    {
        Serial.printf(
            "Factory ID (0xAA): 0x%02X\n",
            (unsigned)factory
        );
    }
    else
    {
        Serial.println(
            "[WARN] Factory ID unavailable"
        );
    }

    Serial.println("------------------------");
}

// ========================================
// 6. RAW TOUCH DATA
// ========================================

void readTouch()
{
    uint8_t data[5] = {};

    uint32_t start = micros();

    bool success = readRegisters(
        REG_TOUCH_NUM,
        data,
        sizeof(data)
    );

    uint32_t duration = micros() - start;

    if (!success)
    {
        failedReads++;

        // Failed read is not proof of release.
        return;
    }

    successfulReads++;

    uint8_t fingers = data[0] & 0x03;

    if (fingers == 0)
    {
        if (wasPressed)
        {
            Serial.println("[RELEASE]");
        }

        wasPressed = false;

        return;
    }

    uint16_t rawX =
        ((uint16_t)(data[1] & 0x0F) << 8)
        | data[2];

    uint16_t rawY =
        ((uint16_t)(data[3] & 0x0F) << 8)
        | data[4];

    touchSamples++;

    Serial.printf(
        "[TOUCH] Count: %u "
        "| Raw X: %u "
        "| Raw Y: %u "
        "| Read: %lu us "
        "| Bytes: %02X %02X %02X %02X %02X\n",

        (unsigned)fingers,
        (unsigned)rawX,
        (unsigned)rawY,
        (unsigned long)duration,

        (unsigned)data[0],
        (unsigned)data[1],
        (unsigned)data[2],
        (unsigned)data[3],
        (unsigned)data[4]
    );

    wasPressed = true;
}

// ========================================
// 7. VISUAL TEST TARGETS
// ========================================

void drawTarget(
    int16_t x,
    int16_t y,
    const char* label
)
{
    tft.drawCircle(x, y, 12, TFT_CYAN);

    tft.drawFastHLine(
        x - 16, y, 33, TFT_CYAN
    );

    tft.drawFastVLine(
        x, y - 16, 33, TFT_CYAN
    );

    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString(label, x, y + 24, 1);
}

void drawTestScreen()
{
    tft.fillScreen(TFT_BLACK);

    drawTarget(20, 20, "TL");
    drawTarget(299, 20, "TR");
    drawTarget(160, 120, "CENTER");
    drawTarget(20, 199, "BL");
    drawTarget(299, 199, "BR");

    tft.setTextDatum(TC_DATUM);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);

    tft.drawString(
        "RAW TOUCH TEST",
        160, 5, 2
    );

    tft.drawString(
        "Touch each target",
        160, 30, 1
    );
}

// ========================================
// 8. DIAGNOSTIC REPORT
// ========================================

void reportStatus()
{
    Serial.printf(
        "[STATUS] Read OK: %lu "
        "| Read failed: %lu "
        "| Touch samples: %lu "
        "| Heap: %u B\n",

        (unsigned long)successfulReads,
        (unsigned long)failedReads,
        (unsigned long)touchSamples,
        (unsigned)ESP.getFreeHeap()
    );
}

// ========================================
// 9. SYSTEM INITIALIZATION
// ========================================

void setup()
{
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    Serial.println(
        "\n================================"
    );

    Serial.println(
        " TOUCH CONTROLLER IDENTIFICATION"
    );

    Serial.println(
        " Phase 02.2 / 02.3"
    );

    Serial.println(
        "================================"
    );

    disableRGB();

    bool initialized = Wire.begin(
        TOUCH_SDA,
        TOUCH_SCL,
        I2C_CLOCK
    );

    if (!initialized)
    {
        Serial.println("[FAIL] I2C initialization");

        while (true)
        {
            delay(1000);
        }
    }

    Wire.setTimeOut(50);

    Serial.println("[PASS] I2C initialization");

    identifyController();

    tft.init();
    tft.setRotation(1);
    tft.setTextSize(1);
    tft.setTextWrap(false, false);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    drawTestScreen();

    Serial.println(
        "\n[RAW TOUCH TEST READY]"
    );

    Serial.println(
        "Touch each target on the screen."
    );

    Serial.println(
        "Send 'i' to repeat chip identification."
    );
}

// ========================================
// 10. MAIN LOOP
// ========================================

void loop()
{
    uint32_t now = millis();

    if (now - lastPoll >= POLL_INTERVAL_MS)
    {
        lastPoll = now;

        readTouch();
    }

    if (now - lastReport >= 5000)
    {
        lastReport = now;

        reportStatus();
    }

    while (Serial.available())
    {
        char command = Serial.read();

        if (command == 'i' || command == 'I')
        {
            identifyController();
        }
    }

    delay(1);
}
