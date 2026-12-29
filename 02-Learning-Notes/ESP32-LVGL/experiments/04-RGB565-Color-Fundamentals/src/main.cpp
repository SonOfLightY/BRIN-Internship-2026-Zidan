
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 01.4 - RGB565 Color Fundamentals
 * Author  : Zidan Fadil Yahya
 */

#include <Arduino.h>
#include <TFT_eSPI.h>

constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t PAGE_DURATION_MS = 6000;

TFT_eSPI tft = TFT_eSPI();

struct ColorDefinition
{
    const char* name;
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

// Candidate HMI color palette
const ColorDefinition palette[] = {
    {"PRIMARY",  59, 130, 246},
    {"SUCCESS",  34, 197,  94},
    {"WARNING", 245, 158,  11},
    {"ERROR",   239,  68,  68},
    {"SURFACE",  30,  41,  59},
    {"TEXT",    248, 250, 252}
};

// Manual RGB888 to RGB565 conversion
uint16_t rgb888To565(uint8_t r, uint8_t g, uint8_t b)
{
    return ((uint16_t)(r >> 3) << 11) |
           ((uint16_t)(g >> 2) << 5)  |
           (b >> 3);
}

void disableRGB()
{
    const uint8_t pins[] = {4, 16, 17};

    for (uint8_t pin : pins)
    {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, HIGH);
    }
}

void printMemory()
{
    Serial.printf(
        "Free heap    : %u bytes\n",
        (unsigned)ESP.getFreeHeap()
    );

    Serial.printf(
        "Largest block: %u bytes\n",
        (unsigned)ESP.getMaxAllocHeap()
    );
}

void testColorConversion()
{
    Serial.println("\n[TEST 1] RGB565 CONVERSION");

    uint8_t passed = 0;

    for (const auto& item : palette)
    {
        uint16_t manual = rgb888To565(
            item.r, item.g, item.b
        );

        uint16_t library = tft.color565(
            item.r, item.g, item.b
        );

        bool match = manual == library;

        if (match)
        {
            passed++;
        }

        Serial.printf(
            "%-8s RGB(%3u,%3u,%3u) "
            "| Manual: 0x%04X "
            "| Library: 0x%04X | %s\n",
            item.name,
            (unsigned)item.r,
            (unsigned)item.g,
            (unsigned)item.b,
            (unsigned)manual,
            (unsigned)library,
            match ? "PASS" : "FAIL"
        );
    }

    Serial.printf(
        "Conversion result: %u/6 PASS\n",
        (unsigned)passed
    );
}

void drawTitle(const char* title)
{
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString(title, 10, 5, 2);
}

void showColorPalette()
{
    uint32_t start = micros();

    drawTitle("RGB565 COLOR PALETTE");

    for (uint8_t i = 0; i < 6; i++)
    {
        int16_t x = 10 + (i % 2) * 155;
        int16_t y = 33 + (i / 2) * 67;

        uint16_t color = rgb888To565(
            palette[i].r,
            palette[i].g,
            palette[i].b
        );

        // Draw custom color swatch
        tft.fillRect(x, y, 145, 37, color);

        tft.setTextColor(TFT_WHITE, TFT_BLACK);

        tft.drawString(
            palette[i].name,
            x,
            y + 42,
            1
        );

        char hexText[8];

        snprintf(
            hexText,
            sizeof(hexText),
            "0x%04X",
            (unsigned)color
        );

        tft.drawString(
            hexText,
            x + 95,
            y + 42,
            1
        );
    }

    uint32_t elapsed = micros() - start;

    Serial.printf(
        "\n[DISPLAY] Color palette"
        " | Render time: %.2f ms\n",
        elapsed / 1000.0f
    );
}

enum GradientType
{
    GRADIENT_RED,
    GRADIENT_GREEN,
    GRADIENT_BLUE,
    GRADIENT_GRAYSCALE
};

void drawGradient(
    int16_t x,
    int16_t y,
    int16_t width,
    int16_t height,
    GradientType type
)
{
    if (width < 2 || height < 1)
    {
        return;
    }

    tft.startWrite();

    for (int16_t i = 0; i < width; i++)
    {
        uint8_t intensity =
            (uint32_t)i * 255 / (width - 1);

        uint8_t r = 0;
        uint8_t g = 0;
        uint8_t b = 0;

        switch (type)
        {
            case GRADIENT_RED:
                r = intensity;
                break;

            case GRADIENT_GREEN:
                g = intensity;
                break;

            case GRADIENT_BLUE:
                b = intensity;
                break;

            case GRADIENT_GRAYSCALE:
                r = intensity;
                g = intensity;
                b = intensity;
                break;
        }

        uint16_t color = rgb888To565(r, g, b);

        tft.drawFastVLine(
            x + i,
            y,
            height,
            color
        );
    }

    tft.endWrite();

    tft.drawRect(
        x - 1,
        y - 1,
        width + 2,
        height + 2,
        TFT_DARKGREY
    );
}

void showGradientTest()
{
    uint32_t start = micros();

    drawTitle("RGB565 GRADIENT TEST");

    const char* labels[] = {
        "RED",
        "GREEN",
        "BLUE",
        "GRAYSCALE"
    };

    for (uint8_t i = 0; i < 4; i++)
    {
        int16_t y = 30 + i * 52;

        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.drawString(labels[i], 10, y + 3, 1);

        drawGradient(
            10,
            y + 18,
            300,
            27,
            static_cast<GradientType>(i)
        );
    }

    uint32_t elapsed = micros() - start;

    Serial.printf(
        "[DISPLAY] Gradient test"
        " | Render time: %.2f ms\n",
        elapsed / 1000.0f
    );
}

void setup()
{
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" RGB565 COLOR FUNDAMENTALS");
    Serial.println("================================");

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

    testColorConversion();

    Serial.println("\n[INITIAL MEMORY]");
    printMemory();
}

void loop()
{
    showColorPalette();
    delay(PAGE_DURATION_MS);

    showGradientTest();
    delay(PAGE_DURATION_MS);

    Serial.println("\n[CYCLE COMPLETE]");
    printMemory();
}
