
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 01.6 - Text Rendering and Typography
 * Author  : Zidan Fadil Yahya
 */

#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft;

// ========================================
// 1. SYSTEM CONFIGURATION
// ========================================

constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t UPDATE_INTERVAL_MS = 2000;

uint32_t lastUpdate = 0;
uint8_t sampleIndex = 0;

// ========================================
// 2. COLOR DESIGN SYSTEM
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

// ========================================
// 3. SIMULATED TEST DATA
// ========================================

struct TestData
{
    const char* rssi;
    const char* status;
    const char* progress;
    uint16_t statusColor;
};

const TestData samples[] = {
    {
        "-75 dBm",
        "ONLINE",
        "100%",
        COLOR_SUCCESS
    },
    {
        "-113 dBm",
        "CONNECTING",
        "9%",
        COLOR_WARNING
    },
    {
        "N/A",
        "DISCONNECTED",
        "0%",
        COLOR_ERROR
    },
    {
        "-91 dBm",
        "ONLINE",
        "75%",
        COLOR_SUCCESS
    }
};

constexpr size_t SAMPLE_COUNT =
    sizeof(samples) / sizeof(samples[0]);

// ========================================
// 4. TEXT METRICS
// ========================================

struct TextMetrics
{
    uint8_t font;
    uint8_t size;
    int16_t width;
    int16_t height;
    bool fits;
};

// ========================================
// 5. HARDWARE INITIALIZATION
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
// 6. GENERAL TEXT RENDERING
// ========================================

void drawText(
    const char* text,
    int16_t x,
    int16_t y,
    uint8_t font,
    uint8_t size,
    uint8_t datum,
    uint16_t foreground,
    uint16_t background
)
{
    tft.setTextFont(font);
    tft.setTextSize(size);
    tft.setTextDatum(datum);
    tft.setTextPadding(0);

    tft.setTextColor(
        foreground,
        background
    );

    tft.drawString(text, x, y, font);
}

// ========================================
// 7. FONT METRICS TEST
// ========================================

void testFontMetrics()
{
    Serial.println("\n[TEST 1] FONT METRICS");

    const char* text = "SIM800L";

    for (uint8_t font = 1; font <= 2; font++)
    {
        for (uint8_t size = 1; size <= 2; size++)
        {
            tft.setTextFont(font);
            tft.setTextSize(size);

            int16_t width =
                tft.textWidth(text, font);

            int16_t height =
                tft.fontHeight(font);

            Serial.printf(
                "Font: %u | Size: %u "
                "| Width: %d px "
                "| Height: %d px\n",
                (unsigned)font,
                (unsigned)size,
                width,
                height
            );
        }
    }

    tft.setTextSize(1);
}

// ========================================
// 8. AUTOMATIC TEXT FITTING
// ========================================

TextMetrics drawFittedText(
    const char* text,
    int16_t x,
    int16_t y,
    int16_t width,
    int16_t height,
    uint16_t foreground,
    uint16_t background
)
{
    struct FontOption
    {
        uint8_t font;
        uint8_t size;
    };

    const FontOption options[] = {
        {2, 2},
        {2, 1},
        {1, 1}
    };

    // Clear only the allocated field
    tft.fillRect(
        x, y,
        width, height,
        background
    );

    tft.setTextPadding(0);

    for (const auto& option : options)
    {
        tft.setTextFont(option.font);
        tft.setTextSize(option.size);

        int16_t textWidth =
            tft.textWidth(text, option.font);

        int16_t textHeight =
            tft.fontHeight(option.font);

        bool fits =
            textWidth > 0 &&
            textHeight > 0 &&
            textWidth <= width - 4 &&
            textHeight <= height - 4;

        if (fits)
        {
            tft.setTextDatum(MC_DATUM);

            tft.setTextColor(
                foreground,
                background
            );

            tft.drawString(
                text,
                x + width / 2,
                y + height / 2,
                option.font
            );

            return {
                option.font,
                option.size,
                textWidth,
                textHeight,
                true
            };
        }
    }

    // Fallback when the original text is too long
    drawText(
        "--",
        x + width / 2,
        y + height / 2,
        1,
        1,
        MC_DATUM,
        foreground,
        background
    );

    return {1, 1, 0, 0, false};
}

// ========================================
// 9. STATIC TYPOGRAPHY DASHBOARD
// ========================================

void drawStaticDashboard()
{
    tft.fillScreen(COLOR_BG);

    // Header
    tft.fillRect(
        0, 0, 320, 34,
        COLOR_CARD
    );

    drawText(
        "TYPOGRAPHY TEST",
        12, 3,
        2, 1,
        TL_DATUM,
        COLOR_TEXT,
        COLOR_CARD
    );

    drawText(
        "ESP32 | TFT_eSPI",
        12, 21,
        1, 1,
        TL_DATUM,
        COLOR_MUTED,
        COLOR_CARD
    );

    // Font comparison
    drawText(
        "FONT 1",
        12, 41,
        1, 1,
        TL_DATUM,
        COLOR_MUTED,
        COLOR_BG
    );

    drawText(
        "SIM800L",
        12, 55,
        1, 1,
        TL_DATUM,
        COLOR_TEXT,
        COLOR_BG
    );

    drawText(
        "FONT 2",
        172, 41,
        1, 1,
        TL_DATUM,
        COLOR_MUTED,
        COLOR_BG
    );

    drawText(
        "SIM800L",
        172, 51,
        2, 1,
        TL_DATUM,
        COLOR_TEXT,
        COLOR_BG
    );

    // Text alignment demonstration
    drawText(
        "LEFT",
        16, 79,
        1, 1,
        TL_DATUM,
        COLOR_TEXT,
        COLOR_BG
    );

    drawText(
        "CENTER",
        160, 79,
        1, 1,
        TC_DATUM,
        COLOR_TEXT,
        COLOR_BG
    );

    drawText(
        "RIGHT",
        304, 79,
        1, 1,
        TR_DATUM,
        COLOR_TEXT,
        COLOR_BG
    );

    const int16_t anchors[] = {
        16, 160, 304
    };

    for (int16_t anchor : anchors)
    {
        tft.drawFastVLine(
            anchor, 95, 6,
            COLOR_PRIMARY
        );
    }

    tft.drawFastHLine(
        12, 104, 296,
        COLOR_BORDER
    );

    // Dynamic RSSI field
    tft.fillRoundRect(
        10, 112,
        144, 77,
        5, COLOR_CARD
    );

    drawText(
        "RSSI",
        20, 120,
        1, 1,
        TL_DATUM,
        COLOR_MUTED,
        COLOR_CARD
    );

    // Dynamic status field
    tft.fillRoundRect(
        166, 112,
        144, 77,
        5, COLOR_CARD
    );

    drawText(
        "MODEM STATUS",
        176, 120,
        1, 1,
        TL_DATUM,
        COLOR_MUTED,
        COLOR_CARD
    );

    // Footer
    tft.drawFastHLine(
        10, 197, 300,
        COLOR_BORDER
    );

    drawText(
        "PADDING TEST",
        12, 209,
        1, 1,
        TL_DATUM,
        COLOR_MUTED,
        COLOR_BG
    );
}

// ========================================
// 10. TEXT PADDING TEST
// ========================================

void drawProgressText(const char* text)
{
    tft.setTextFont(1);
    tft.setTextSize(2);
    tft.setTextDatum(TR_DATUM);

    tft.setTextColor(
        COLOR_PRIMARY,
        COLOR_BG
    );

    // Reserve a fixed 96-pixel text area
    tft.setTextPadding(96);

    tft.drawString(
        text,
        300, 205,
        1
    );

    // Prevent padding affecting other objects
    tft.setTextPadding(0);
    tft.setTextSize(1);
}

// ========================================
// 11. PERFORMANCE REPORTING
// ========================================

void reportMetrics(
    const char* field,
    const TextMetrics& metrics
)
{
    Serial.printf(
        "%s | Font: %u "
        "| Size: %u "
        "| Box: %d x %d px "
        "| Fit: %s\n",
        field,
        (unsigned)metrics.font,
        (unsigned)metrics.size,
        metrics.width,
        metrics.height,
        metrics.fits ? "PASS" : "FAIL"
    );
}

// ========================================
// 12. DYNAMIC TEXT UPDATE
// ========================================

void updateDashboard()
{
    const TestData& data =
        samples[sampleIndex];

    uint32_t start = micros();

    TextMetrics rssiMetrics =
        drawFittedText(
            data.rssi,
            14, 137,
            136, 44,
            COLOR_TEXT,
            COLOR_CARD
        );

    TextMetrics statusMetrics =
        drawFittedText(
            data.status,
            170, 137,
            136, 44,
            data.statusColor,
            COLOR_CARD
        );

    drawProgressText(data.progress);

    uint32_t elapsed =
        micros() - start;

    Serial.printf(
        "\n[TEST SAMPLE %u]\n",
        (unsigned)(sampleIndex + 1)
    );

    Serial.printf(
        "RSSI: %s | Status: %s "
        "| Progress: %s\n",
        data.rssi,
        data.status,
        data.progress
    );

    reportMetrics(
        "RSSI",
        rssiMetrics
    );

    reportMetrics(
        "STATUS",
        statusMetrics
    );

    Serial.printf(
        "Render time: %.2f ms\n",
        elapsed / 1000.0f
    );

    Serial.printf(
        "Free heap: %u bytes\n",
        (unsigned)ESP.getFreeHeap()
    );

    Serial.printf(
        "Minimum heap: %u bytes\n",
        (unsigned)ESP.getMinFreeHeap()
    );

    Serial.printf(
        "Largest block: %u bytes\n",
        (unsigned)ESP.getMaxAllocHeap()
    );
}

// ========================================
// 13. MAIN APPLICATION
// ========================================

void setup()
{
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" TEXT RENDERING AND TYPOGRAPHY");
    Serial.println(" Phase 01.6");
    Serial.println("================================");

    disableRGB();

    tft.init();
    tft.setRotation(1);
    tft.setTextWrap(false, false);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    Serial.printf(
        "Resolution: %d x %d\n",
        tft.width(),
        tft.height()
    );

    Serial.printf(
        "Font mask: 0x%04X\n",
        (unsigned)tft.fontsLoaded()
    );

    testFontMetrics();

    Serial.println("\n[TEST 2] DYNAMIC TEXT");

    drawStaticDashboard();
    updateDashboard();

    lastUpdate = millis();

    Serial.println("\n[SYSTEM READY]");
}

void loop()
{
    uint32_t now = millis();

    if (now - lastUpdate >= UPDATE_INTERVAL_MS)
    {
        lastUpdate = now;

        sampleIndex =
            (sampleIndex + 1) % SAMPLE_COUNT;

        updateDashboard();
    }

    delay(1);
}
