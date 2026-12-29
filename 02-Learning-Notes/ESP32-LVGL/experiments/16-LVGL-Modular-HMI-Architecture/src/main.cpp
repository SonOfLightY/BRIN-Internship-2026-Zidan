/*
 * Project    : ESP32 LVGL Development
 * Board      : ESP32-2432S024C
 * Experiment : 16
 * Phase      : 08 - Modular HMI Architecture
 * LVGL       : 9.3.0
 */

#include <Arduino.h>
#include <lvgl.h>

#include "config.hpp"
#include "hardware.hpp"
#include "app.hpp"
#include "ui.hpp"

static uint32_t lastReport = 0;

void reportStatus()
{
    const auto hw = hardwareDiagnostics();
    const auto& gateway = gatewayState();
    const auto events = applicationEvents();
    const auto nav = navigationStats();

    Serial.printf(
        "[STATUS] Flushes: %lu "
        "| Pixels: %lu "
        "| Last flush: %lu us "
        "| Touch OK: %lu "
        "| Failed: %lu "
        "| Invalid: %lu "
        "| Heap: %u B "
        "| Min heap: %u B "
        "| Largest: %u B\n",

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
        "[APP] Page: %s "
        "| Power: %s "
        "| Sampling requested: %s "
        "| Running: %s "
        "| Has sample: %s "
        "| Samples: %lu "
        "| History: %lu/60 "
        "| Signal: %d%%\n",

        activePageName(),

        gateway.modemPower
            ? "ON" : "OFF",

        gateway.samplingEnabled
            ? "YES" : "NO",

        isSamplingActive()
            ? "YES" : "NO",

        gateway.hasSample
            ? "YES" : "NO",

        (unsigned long)gateway.totalSamples,
        (unsigned long)gateway.historyCount,
        (int)gateway.signalQuality
    );

    Serial.printf(
        "[EVENTS] Navigation: %lu "
        "| Power: %lu "
        "| Sampling: %lu "
        "| Reset: %lu\n",

        (unsigned long)nav.transitions,
        (unsigned long)events.power,
        (unsigned long)events.sampling,
        (unsigned long)events.reset
    );

    Serial.printf(
        "[VISITS] HOME: %lu "
        "| DATA: %lu "
        "| DIAG: %lu "
        "| SET: %lu\n",

        (unsigned long)nav.visits[0],
        (unsigned long)nav.visits[1],
        (unsigned long)nav.visits[2],
        (unsigned long)nav.visits[3]
    );

    lv_mem_monitor_t monitor = {};

    lv_mem_monitor(&monitor);

    Serial.printf(
        "[LVGL MEM] Total: %u B "
        "| Free: %u B "
        "| Largest: %u B "
        "| Used: %u%% "
        "| Fragmentation: %u%% "
        "| Peak used: %u B\n",

        (unsigned)monitor.total_size,
        (unsigned)monitor.free_size,
        (unsigned)monitor.free_biggest_size,
        (unsigned)monitor.used_pct,
        (unsigned)monitor.frag_pct,
        (unsigned)monitor.max_used
    );
}


void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" LVGL MODULAR HMI ARCHITECTURE");
    Serial.println(" Experiment 16");
    Serial.println(" Phase 08");
    Serial.println("================================");

    Serial.printf(
        "LVGL version: %d.%d.%d\n",
        LVGL_VERSION_MAJOR,
        LVGL_VERSION_MINOR,
        LVGL_VERSION_PATCH
    );

    Serial.printf(
        "Heap before initialization: %u B\n",
        (unsigned)ESP.getFreeHeap()
    );

    initializeHardware();
    Serial.println("[PASS] Hardware module ready");

    initializeUI();
    Serial.println("[PASS] UI module ready");

    startTelemetry();
    Serial.println("[PASS] Application module ready");

    startDiagnostics();

    Serial.printf(
        "Heap after initialization: %u B\n",
        (unsigned)ESP.getFreeHeap()
    );

    Serial.println("\n[MODULAR HMI READY]");

    lastReport = millis();
}

void loop()
{
    lv_timer_handler();

    uint32_t now = millis();

    if (
        now - lastReport >=
        REPORT_INTERVAL_MS
    )
    {
        lastReport = now;

        reportStatus();
    }

    delay(5);
}
