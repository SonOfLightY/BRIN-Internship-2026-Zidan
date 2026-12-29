
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 01.2 - RGB LED and Backlight
 * Author  : Zidan Fadil Yahya
 */

#include <Arduino.h>

// Hardware pin mapping (reference)
constexpr uint8_t LED_RED   = 4;
constexpr uint8_t LED_GREEN = 16;
constexpr uint8_t LED_BLUE  = 17;
constexpr uint8_t LCD_BL    = 27;

// PWM configuration
constexpr uint32_t PWM_FREQ = 5000;
constexpr uint8_t PWM_RES   = 8;
constexpr uint32_t PWM_MAX  = 255;

bool pwmReady = false;

// RGB LED uses active-LOW logic
void setRGB(bool red, bool green, bool blue)
{
    digitalWrite(LED_RED,   red   ? LOW : HIGH);
    digitalWrite(LED_GREEN, green ? LOW : HIGH);
    digitalWrite(LED_BLUE,  blue  ? LOW : HIGH);
}

void testRGB()
{
    Serial.println("\n[TEST 1] RGB LED");

    Serial.println("GPIO 4: Expected RED");
    setRGB(true, false, false);
    delay(2000);

    Serial.println("GPIO 16: Expected GREEN");
    setRGB(false, true, false);
    delay(2000);

    Serial.println("GPIO 17: Expected BLUE");
    setRGB(false, false, true);
    delay(2000);

    Serial.println("Expected YELLOW");
    setRGB(true, true, false);
    delay(2000);

    Serial.println("Expected CYAN");
    setRGB(false, true, true);
    delay(2000);

    Serial.println("Expected MAGENTA");
    setRGB(true, false, true);
    delay(2000);

    Serial.println("Expected WHITE");
    setRGB(true, true, true);
    delay(2000);

    Serial.println("RGB OFF");
    setRGB(false, false, false);
    delay(2000);
}

void setBrightness(uint8_t percent)
{
    if (!pwmReady)
    {
        Serial.println("[ERROR] PWM unavailable");
        return;
    }

    percent = constrain(percent, 0, 100);

    uint32_t duty =
        ((uint32_t)percent * PWM_MAX + 50) / 100;

    bool success = ledcWrite(LCD_BL, duty);

    Serial.printf(
        "Backlight: %u%% | Duty: %u | Write: %s\n",
        (unsigned)percent,
        (unsigned)duty,
        success ? "OK" : "FAIL"
    );
}

void testBacklight()
{
    Serial.println("\n[TEST 2] LCD BACKLIGHT");

    const uint8_t levels[] = {
        0, 25, 50, 75, 100, 75, 50, 25, 0
    };

    for (uint8_t level : levels)
    {
        setBrightness(level);
        delay(2000);
    }
}

void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" RGB LED AND BACKLIGHT TEST");
    Serial.println("================================");

    pinMode(LED_RED, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);

    setRGB(false, false, false);

    pwmReady = ledcAttach(
        LCD_BL,
        PWM_FREQ,
        PWM_RES
    );

    if (pwmReady)
    {
        Serial.println("[OK] Backlight PWM initialized");
        setBrightness(0);
    }
    else
    {
        Serial.println("[ERROR] PWM initialization failed");
    }

    Serial.printf("Free heap: %u bytes\n",
                  (unsigned)ESP.getFreeHeap());
}

void loop()
{
    testRGB();

    if (pwmReady)
    {
        testBacklight();
    }

    Serial.printf("\nFree heap: %u bytes\n",
                  (unsigned)ESP.getFreeHeap());

    Serial.println("[CYCLE COMPLETE]");
    delay(3000);
}
