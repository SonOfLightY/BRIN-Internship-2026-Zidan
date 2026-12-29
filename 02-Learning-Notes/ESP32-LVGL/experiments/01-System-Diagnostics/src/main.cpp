
/*
 * Project  : ESP32 LVGL Development
 * Board    : ESP32-2432S024C
 * Phase    : 01.1 - System Diagnostics
 * Author   : Zidan Fadil Yahya
 */

#include <Arduino.h>

constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t REPORT_INTERVAL_MS = 2000;

uint32_t lastReport = 0;

void printSystemInformation()
{
    Serial.println();
    Serial.println("========================================");
    Serial.println(" ESP32-2432S024C SYSTEM DIAGNOSTICS");
    Serial.println("========================================");

    Serial.printf("Chip model       : %s\n",
                  ESP.getChipModel());

    Serial.printf("Chip revision    : %u\n",
                  (unsigned)ESP.getChipRevision());

    Serial.printf("CPU cores        : %u\n",
                  (unsigned)ESP.getChipCores());

    Serial.printf("CPU frequency    : %u MHz\n",
                  (unsigned)ESP.getCpuFreqMHz());

    Serial.printf("Flash size       : %u bytes\n",
                  (unsigned)ESP.getFlashChipSize());

    Serial.printf("Flash frequency  : %u MHz\n",
                  (unsigned)(ESP.getFlashChipSpeed() / 1000000));

    Serial.printf("Total heap       : %u bytes\n",
                  (unsigned)ESP.getHeapSize());

    Serial.printf("Free heap        : %u bytes\n",
                  (unsigned)ESP.getFreeHeap());

    Serial.printf("Minimum free heap: %u bytes\n",
                  (unsigned)ESP.getMinFreeHeap());

    Serial.printf("Largest free heap: %u bytes\n",
                  (unsigned)ESP.getMaxAllocHeap());

    Serial.printf("PSRAM available  : %s\n",
                  psramFound() ? "YES" : "NO");

    Serial.printf("PSRAM size       : %u bytes\n",
                  (unsigned)ESP.getPsramSize());

    Serial.printf("Free PSRAM       : %u bytes\n",
                  (unsigned)ESP.getFreePsram());

    Serial.printf("SDK version      : %s\n",
                  ESP.getSdkVersion());

    Serial.println("========================================");
    Serial.println("SYSTEM INITIALIZATION COMPLETE");
    Serial.println("========================================");
}

void setup()
{
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    printSystemInformation();
}

void loop()
{
    uint32_t now = millis();

    if (now - lastReport >= REPORT_INTERVAL_MS)
    {
        lastReport = now;

        Serial.printf(
            "[HEARTBEAT] Uptime: %lu s | Free heap: %u bytes\n",
            (unsigned long)(now / 1000),
            (unsigned)ESP.getFreeHeap()
        );
    }

    delay(10);
}
