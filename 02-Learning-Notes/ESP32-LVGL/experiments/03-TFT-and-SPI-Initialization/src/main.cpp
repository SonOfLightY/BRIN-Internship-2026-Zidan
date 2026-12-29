
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 01.3 - TFT and SPI Initialization
 * Author  : Zidan Fadil Yahya
 */

#include <Arduino.h>
#include <TFT_eSPI.h>

constexpr uint32_t SERIAL_BAUD = 115200;

// Previously verified RGB LED pins
constexpr uint8_t LED_RED   = 4;
constexpr uint8_t LED_GREEN = 16;
constexpr uint8_t LED_BLUE  = 17;

// Display instance
TFT_eSPI tft = TFT_eSPI();

void disableRGB()
{
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);

    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_BLUE, HIGH);
}

void printMemoryInformation()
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

void testScreen(uint16_t color, const char* name)
{
    uint32_t start = micros();

    tft.fillScreen(color);

    uint32_t elapsed = micros() - start;

    Serial.printf(
        "[DISPLAY] %s | Fill time: %.2f ms\n",
        name,
        elapsed / 1000.0f
    );

    delay(3000);
}

void setup()
{
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    Serial.println();
    Serial.println("================================");
    Serial.println(" TFT DISPLAY INITIALIZATION");
    Serial.println("================================");

    disableRGB();

    Serial.println("\n[BEFORE TFT INIT]");
    printMemoryInformation();

    uint32_t start = millis();

    tft.init();
    tft.setRotation(1);

    uint32_t elapsed = millis() - start;

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    Serial.println("\n[DISPLAY CONFIGURATION]");

    Serial.printf("Width       : %d px\n",
                  tft.width());

    Serial.printf("Height      : %d px\n",
                  tft.height());

    Serial.printf("SPI clock   : %u MHz\n",
                  (unsigned)(SPI_FREQUENCY / 1000000));

    Serial.printf("Init time   : %lu ms\n",
                  (unsigned long)elapsed);

    Serial.println("\n[AFTER TFT INIT]");
    printMemoryInformation();

    Serial.println("\n[START DISPLAY TEST]");
}

void loop()
{
    testScreen(TFT_RED,   "RED");
    testScreen(TFT_GREEN, "GREEN");
    testScreen(TFT_BLUE,  "BLUE");
    testScreen(TFT_WHITE, "WHITE");
    testScreen(TFT_BLACK, "BLACK");

    Serial.println("\n[CYCLE COMPLETE]");
    printMemoryInformation();
}
