
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 02.1 - I2C Device Discovery
 */

#include <Arduino.h>
#include <Wire.h>

// ========================================
// 1. HARDWARE CONFIGURATION
// ========================================

constexpr uint8_t TOUCH_SDA = 33;
constexpr uint8_t TOUCH_SCL = 32;

constexpr uint32_t I2C_CLOCK = 100000;
constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t SCAN_INTERVAL_MS = 5000;

constexpr uint8_t EXPECTED_ADDRESS = 0x15;

uint32_t lastScan = 0;
uint32_t scanCount = 0;

// ========================================
// 2. DISABLE RGB LED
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
// 3. I2C DEVICE SCANNER
// ========================================

void scanI2C()
{
    uint8_t devicesFound = 0;
    uint8_t errorsFound = 0;

    bool expectedDeviceFound = false;

    scanCount++;

    Serial.printf(
        "\n[SCAN %lu]\n",
        (unsigned long)scanCount
    );

    uint32_t start = micros();

    for (uint8_t address = 0x08;
         address <= 0x77;
         address++)
    {
        Wire.beginTransmission(address);

        uint8_t result =
            Wire.endTransmission();

        if (result == 0)
        {
            devicesFound++;

            Serial.printf(
                "[FOUND] Address: 0x%02X\n",
                address
            );

            if (address == EXPECTED_ADDRESS)
            {
                expectedDeviceFound = true;

                Serial.println(
                    "  Candidate: CST8xx touch controller"
                );
            }
        }
        else if (result != 2)
        {
            errorsFound++;

            Serial.printf(
                "[ERROR] Address: 0x%02X | Code: %u\n",
                address,
                result
            );
        }
    }

    uint32_t elapsed = micros() - start;

    Serial.println("------------------------");

    Serial.printf(
        "Devices found : %u\n",
        devicesFound
    );

    Serial.printf(
        "Bus errors    : %u\n",
        errorsFound
    );

    Serial.printf(
        "Scan duration : %.2f ms\n",
        elapsed / 1000.0f
    );

    Serial.printf(
        "Expected 0x15 : %s\n",
        expectedDeviceFound
            ? "ACK RECEIVED"
            : "NOT DETECTED"
    );

    Serial.printf(
        "Free heap     : %u bytes\n",
        (unsigned)ESP.getFreeHeap()
    );

    Serial.println("------------------------");
}

// ========================================
// 4. SYSTEM INITIALIZATION
// ========================================

void setup()
{
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" CAPACITIVE TOUCHSCREEN");
    Serial.println(" Phase 02.1 - I2C Discovery");
    Serial.println("================================");

    disableRGB();

    Serial.printf("SDA GPIO  : %u\n", TOUCH_SDA);
    Serial.printf("SCL GPIO  : %u\n", TOUCH_SCL);
    Serial.printf("I2C Clock : %lu Hz\n",
                  (unsigned long)I2C_CLOCK);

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

    scanI2C();

    lastScan = millis();
}

// ========================================
// 5. MAIN LOOP
// ========================================

void loop()
{
    uint32_t now = millis();

    if (now - lastScan >= SCAN_INTERVAL_MS)
    {
        lastScan = now;

        scanI2C();
    }

    delay(1);
}
