
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Touch   : CST820 candidate (Chip ID 0xB7)
 * Phase   : 02.4 - Coordinate Mapping
 *           02.5 - Interactive Touch HMI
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
constexpr uint32_t POLL_INTERVAL_MS = 20;

constexpr int16_t DISPLAY_WIDTH = 320;
constexpr int16_t DISPLAY_HEIGHT = 240;

// ========================================
// 2. COLOR DESIGN SYSTEM
// ========================================

constexpr uint16_t COLOR_BG      = 0x08A5;
constexpr uint16_t COLOR_CARD    = 0x1947;
constexpr uint16_t COLOR_SUCCESS = 0x262B;
constexpr uint16_t COLOR_ERROR   = 0xEA28;
constexpr uint16_t COLOR_WARNING = 0xF4E1;
constexpr uint16_t COLOR_TEXT    = 0xFFDF;
constexpr uint16_t COLOR_MUTED   = 0x9517;

// ========================================
// 3. DATA MODEL
// ========================================

struct TouchData
{
    bool pressed;

    uint16_t rawX;
    uint16_t rawY;

    int16_t x;
    int16_t y;
};

struct Button
{
    int16_t x;
    int16_t y;
    int16_t width;
    int16_t height;

    const char* label;
    uint16_t color;
};

const Button buttonOn = {
    15, 130, 138, 65,
    "ON", COLOR_SUCCESS
};

const Button buttonOff = {
    167, 130, 138, 65,
    "OFF", COLOR_ERROR
};

enum TestMode
{
    MODE_MAPPING,
    MODE_BUTTON
};

TestMode currentMode = MODE_MAPPING;

bool modemPower = false;
bool wasPressed = false;

uint32_t touchEvents = 0;
uint32_t successfulReads = 0;
uint32_t failedReads = 0;
uint32_t invalidCoordinates = 0;

uint32_t lastPoll = 0;
uint32_t lastReport = 0;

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
// 5. TOUCH REGISTER READING
// ========================================

bool readRegisters(
    uint8_t reg,
    uint8_t* buffer,
    size_t length
)
{
    Wire.beginTransmission(TOUCH_ADDR);
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
    {
        return false;
    }

    size_t received = Wire.requestFrom(
        TOUCH_ADDR, length, true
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
            return false;

        buffer[i] = (uint8_t)value;
    }

    return true;
}

// ========================================
// 6. COORDINATE TRANSFORMATION
// ========================================

bool mapCoordinates(
    uint16_t rawX,
    uint16_t rawY,
    int16_t& x,
    int16_t& y
)
{
    // Expected native portrait coordinates
    if (rawX >= 240 || rawY >= 320)
    {
        return false;
    }

    // Landscape rotation 1
    x = rawY;
    y = DISPLAY_HEIGHT - 1 - rawX;

    return (
        x >= 0 &&
        x < DISPLAY_WIDTH &&
        y >= 0 &&
        y < DISPLAY_HEIGHT
    );
}

// ========================================
// 7. TOUCH DATA ACQUISITION
// ========================================

bool readTouch(TouchData& touch)
{
    uint8_t data[5] = {};

    touch = {};

    if (!readRegisters(0x02, data, 5))
    {
        failedReads++;
        return false;
    }

    successfulReads++;

    uint8_t fingers = data[0] & 0x03;

    touch.pressed = fingers > 0;

    if (!touch.pressed)
    {
        return true;
    }

    touch.rawX =
        ((uint16_t)(data[1] & 0x0F) << 8)
        | data[2];

    touch.rawY =
        ((uint16_t)(data[3] & 0x0F) << 8)
        | data[4];

    if (!mapCoordinates(
        touch.rawX,
        touch.rawY,
        touch.x,
        touch.y
    ))
    {
        invalidCoordinates++;

        Serial.printf(
            "[INVALID] Raw: (%u,%u)\n",
            (unsigned)touch.rawX,
            (unsigned)touch.rawY
        );

        return false;
    }

    return true;
}

// ========================================
// 8. GENERAL TEXT HELPER
// ========================================

void drawText(
    const char* text,
    int16_t x,
    int16_t y,
    uint16_t fg,
    uint16_t bg,
    uint8_t font = 1,
    uint8_t size = 1,
    uint8_t datum = TL_DATUM
)
{
    tft.setTextSize(size);
    tft.setTextDatum(datum);
    tft.setTextPadding(0);
    tft.setTextColor(fg, bg);

    tft.drawString(text, x, y, font);

    tft.setTextSize(1);
}

// ========================================
// 9. MODE A - COORDINATE MAPPING
// ========================================

void drawTarget(int16_t x, int16_t y)
{
    tft.drawCircle(x, y, 12, TFT_CYAN);

    tft.drawFastHLine(
        x - 15, y, 31, TFT_CYAN
    );

    tft.drawFastVLine(
        x, y - 15, 31, TFT_CYAN
    );
}

void drawMappingScreen()
{
    tft.fillScreen(TFT_BLACK);

    drawText(
        "TOUCH MAPPING TEST",
        160, 3,
        TFT_WHITE, TFT_BLACK,
        2, 1, TC_DATUM
    );

    drawTarget(20, 35);
    drawTarget(299, 35);
    drawTarget(160, 120);
    drawTarget(20, 210);
    drawTarget(299, 210);

    Serial.println("\n[MODE] MAPPING");

    Serial.println(
        "Touch or drag on the display."
    );

    Serial.println(
        "Green dots indicate mapped coordinates."
    );
}

void handleMapping(const TouchData& touch)
{
    // Persistent markers for visual verification
    tft.fillCircle(
        touch.x,
        touch.y,
        4,
        TFT_GREEN
    );
}

// ========================================
// 10. MODE B - INTERACTIVE BUTTONS
// ========================================

void drawButton(const Button& button)
{
    tft.fillRoundRect(
        button.x,
        button.y,
        button.width,
        button.height,
        7,
        button.color
    );

    drawText(
        button.label,
        button.x + button.width / 2,
        button.y + button.height / 2,
        TFT_WHITE,
        button.color,
        2, 2, MC_DATUM
    );
}

void updateModemStatus()
{
    tft.fillRect(
        25, 76, 270, 30,
        COLOR_CARD
    );

    drawText(
        modemPower ? "ON" : "OFF",
        160, 91,
        modemPower
            ? COLOR_SUCCESS
            : COLOR_ERROR,
        COLOR_CARD,
        2, 2, MC_DATUM
    );

    tft.fillRect(
        15, 211, 220, 20,
        COLOR_BG
    );

    char buffer[40];

    snprintf(
        buffer,
        sizeof(buffer),
        "Touch events: %lu",
        (unsigned long)touchEvents
    );

    drawText(
        buffer,
        15, 218,
        COLOR_MUTED, COLOR_BG
    );
}

void drawButtonScreen()
{
    tft.fillScreen(COLOR_BG);

    tft.fillRect(
        0, 0, 320, 34,
        COLOR_CARD
    );

    drawText(
        "TOUCH BUTTON TEST",
        160, 17,
        COLOR_TEXT, COLOR_CARD,
        2, 1, MC_DATUM
    );

    tft.fillRoundRect(
        15, 48, 290, 65,
        6, COLOR_CARD
    );

    drawText(
        "SIMULATED MODEM POWER",
        160, 56,
        COLOR_MUTED, COLOR_CARD,
        1, 1, TC_DATUM
    );

    drawButton(buttonOn);
    drawButton(buttonOff);

    drawText(
        "DEMO MODE",
        305, 218,
        COLOR_WARNING, COLOR_BG,
        1, 1, TR_DATUM
    );

    updateModemStatus();

    Serial.println("\n[MODE] BUTTON");
}

// ========================================
// 11. BUTTON HIT TEST
// ========================================

bool contains(
    const Button& button,
    int16_t x,
    int16_t y
)
{
    return (
        x >= button.x &&
        x < button.x + button.width &&
        y >= button.y &&
        y < button.y + button.height
    );
}

void handleButton(const TouchData& touch)
{
    if (contains(
        buttonOn, touch.x, touch.y
    ))
    {
        modemPower = true;
        touchEvents++;

        Serial.println("[BUTTON] ON");

        updateModemStatus();
    }
    else if (contains(
        buttonOff, touch.x, touch.y
    ))
    {
        modemPower = false;
        touchEvents++;

        Serial.println("[BUTTON] OFF");

        updateModemStatus();
    }
    else
    {
        Serial.println(
            "[BUTTON] Outside button area"
        );
    }
}

// ========================================
// 12. TOUCH EVENT HANDLER
// ========================================

void processTouch()
{
    TouchData touch;

    uint32_t start = micros();

    bool valid = readTouch(touch);

    uint32_t elapsed = micros() - start;

    if (!valid)
    {
        // Do not interpret failed reads as release
        return;
    }

    if (touch.pressed)
    {
        bool newPress = !wasPressed;

        if (newPress)
        {
            Serial.printf(
                "[PRESS] Raw: (%u,%u) "
                "| Mapped: (%d,%d) "
                "| Read+map: %lu us\n",
                (unsigned)touch.rawX,
                (unsigned)touch.rawY,
                touch.x,
                touch.y,
                (unsigned long)elapsed
            );
        }

        if (currentMode == MODE_MAPPING)
        {
            handleMapping(touch);
        }
        else if (newPress)
        {
            handleButton(touch);
        }

        wasPressed = true;
    }
    else
    {
        if (wasPressed)
        {
            Serial.println("[RELEASE]");
        }

        wasPressed = false;
    }
}

// ========================================
// 13. SERIAL COMMAND HANDLER
// ========================================

void processCommands()
{
    while (Serial.available())
    {
        char command = Serial.read();

        switch (command)
        {
            case 'm':
            case 'M':

                currentMode = MODE_MAPPING;
                drawMappingScreen();
                break;

            case 'b':
            case 'B':

                currentMode = MODE_BUTTON;
                drawButtonScreen();
                break;

            case 'c':
            case 'C':

                if (currentMode == MODE_MAPPING)
                {
                    drawMappingScreen();
                }

                break;

            default:
                break;
        }
    }
}

// ========================================
// 14. STATUS REPORT
// ========================================

void reportStatus()
{
    Serial.printf(
        "[STATUS] Read OK: %lu "
        "| Failed: %lu "
        "| Invalid: %lu "
        "| Button events: %lu "
        "| Heap: %u B "
        "| Largest: %u B\n",

        (unsigned long)successfulReads,
        (unsigned long)failedReads,
        (unsigned long)invalidCoordinates,
        (unsigned long)touchEvents,
        (unsigned)ESP.getFreeHeap(),
        (unsigned)ESP.getMaxAllocHeap()
    );
}

// ========================================
// 15. MAIN APPLICATION
// ========================================

void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" TOUCH MAPPING AND INTERACTIVE HMI");
    Serial.println(" Phase 02.4 / 02.5");
    Serial.println("================================");

    disableRGB();

    if (!Wire.begin(
        TOUCH_SDA,
        TOUCH_SCL,
        I2C_CLOCK
    ))
    {
        Serial.println("[FAIL] I2C initialization");

        while (true)
        {
            delay(1000);
        }
    }

    Wire.setTimeOut(50);

    Serial.println("[PASS] I2C initialization");

    uint8_t chipID = 0;

    if (readRegisters(0xA7, &chipID, 1))
    {
        Serial.printf(
            "Chip ID: 0x%02X\n",
            (unsigned)chipID
        );
    }

    tft.init();
    tft.setRotation(1);
    tft.setTextWrap(false, false);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    Serial.println("Mapping: X = Raw Y");
    Serial.println("         Y = 239 - Raw X");

    Serial.println("\nCommands:");
    Serial.println("m = Mapping mode");
    Serial.println("b = Button mode");
    Serial.println("c = Clear mapping screen");

    drawMappingScreen();

    lastPoll = millis();
    lastReport = millis();
}

void loop()
{
    processCommands();

    uint32_t now = millis();

    if (now - lastPoll >= POLL_INTERVAL_MS)
    {
        lastPoll = now;

        processTouch();
    }

    if (now - lastReport >= 5000)
    {
        lastReport = now;

        reportStatus();
    }

    delay(1);
}
