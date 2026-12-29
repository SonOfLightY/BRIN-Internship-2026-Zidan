/*
 * Experiment 17
 * Cellular Gateway HMI Finalization
 * Phase 08 - Modular HMI
 * Board: ESP32-2432S024C
 * LVGL: 9.3.0
 * Data source: SIMULATION
 */

#include <Arduino.h>
#include <lvgl.h>

#include "config.hpp"
#include "hardware.hpp"
#include "app.hpp"
#include "ui.hpp"

static uint32_t lastReport = 0;

static void reportStatus()
{
    const auto& s = gatewayState();
    const auto hw = hardwareDiagnostics();

    Serial.printf(
        "[STATUS] Uptime: %lu s "
        "| Page: %s | Flushes: %lu "
        "| Pixels: %lu "
        "| Last flush: %lu us "
        "| Touch OK: %lu "
        "| Failed: %lu | Invalid: %lu "
        "| Heap: %u B | Min heap: %u B "
        "| Largest: %u B\n",

        (unsigned long)(millis() / 1000),
        activePageName(),
        (unsigned long)hw.flushCount,
        (unsigned long)hw.totalFlushedPixels,
        (unsigned long)hw.lastFlushUs,
        (unsigned long)hw.touchReadOK,
        (unsigned long)hw.touchReadFailed,
        (unsigned long)hw.invalidCoordinates,
        (unsigned)ESP.getFreeHeap(),
        (unsigned)ESP.getMinFreeHeap(),
        (unsigned)ESP.getMaxAllocHeap()
    );

    Serial.printf(
        "[APP] Source: SIM "
        "| Stage: %s | Power: %s "
        "| Running: %s "
        "| CSQ: %u | Signal: %d "
        "| GSM: %s | GPRS: %s | MQTT: %s "
        "| Samples: %lu | History: %lu/60\n",

        stageName(),
        s.modemPower ? "ON" : "OFF",
        isSamplingActive() ? "YES" : "NO",
        (unsigned)s.csq,
        (int)signalPercent(),
        networkRegistered() ? "YES" : "NO",
        gprsConnected() ? "YES" : "NO",
        mqttConnected() ? "YES" : "NO",
        (unsigned long)s.totalSamples,
        (unsigned long)s.historyCount
    );

    Serial.printf(
        "[EVENTS] Navigation: %lu "
        "| Power: %lu | Sampling: %lu "
        "| Reset: %lu\n",

        (unsigned long)navigationCount(),
        (unsigned long)s.powerEvents,
        (unsigned long)s.samplingEvents,
        (unsigned long)s.resetEvents
    );

    lv_mem_monitor_t mem = {};
    lv_mem_monitor(&mem);

    Serial.printf(
        "[LVGL MEM] Total: %u B "
        "| Free: %u B | Largest: %u B "
        "| Used: %u%% "
        "| Fragmentation: %u%% "
        "| Peak used: %u B\n",

        (unsigned)mem.total_size,
        (unsigned)mem.free_size,
        (unsigned)mem.free_biggest_size,
        (unsigned)mem.used_pct,
        (unsigned)mem.frag_pct,
        (unsigned)mem.max_used
    );
}

void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" CELLULAR GATEWAY HMI");
    Serial.println(" Experiment 17");
    Serial.println(" Phase 08");
    Serial.println(" Source: SIMULATION");
    Serial.println("================================");

    Serial.printf(
        "LVGL version: %d.%d.%d\n",
        LVGL_VERSION_MAJOR,
        LVGL_VERSION_MINOR,
        LVGL_VERSION_PATCH
    );

    initializeHardware();

    Serial.println(
        "[PASS] Hardware module ready"
    );

    initializeApp(millis());

    Serial.println(
        "[PASS] Independent application model ready"
    );

    initializeUI();

    Serial.println(
        "[PASS] UI module ready"
    );

    Serial.println(
        "[PASS] Application-owned history: 60 samples"
    );

    Serial.println(
        "[PASS] Sampling interval: 1000 ms"
    );

    Serial.printf(
        "Heap after initialization: %u B\n",
        (unsigned)ESP.getFreeHeap()
    );

    Serial.println(
        "\n[GATEWAY HMI READY]"
    );

    lastReport = millis();
}

void loop()
{
    uint32_t now = millis();

    uint32_t start = micros();

    bool sampled = appTick(now);

    uint32_t modelUs = micros() - start;

    start = micros();

    uiTick(now);

    uint32_t uiUs = micros() - start;

    if (sampled)
    {
        const auto& s = gatewayState();

        Serial.printf(
            "[SAMPLE] Time: %lu ms "
            "| ID: %lu | Stage: %s "
            "| CSQ: %u | Signal: %d "
            "| History: %lu/60 "
            "| Page: %s "
            "| Model: %lu us | UI: %lu us\n",

            (unsigned long)now,
            (unsigned long)s.totalSamples,
            stageName(),
            (unsigned)s.csq,
            (int)signalPercent(),
            (unsigned long)s.historyCount,
            activePageName(),
            (unsigned long)modelUs,
            (unsigned long)uiUs
        );
    }

    lv_timer_handler();

    if (millis() - lastReport >= REPORT_INTERVAL_MS)
    {
        lastReport = millis();
        reportStatus();
    }

    delay(5);
}
