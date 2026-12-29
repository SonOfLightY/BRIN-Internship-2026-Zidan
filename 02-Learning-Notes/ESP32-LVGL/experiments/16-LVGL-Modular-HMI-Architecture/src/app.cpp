#include <Arduino.h>
#include <lvgl.h>

#include "config.hpp"
#include "hardware.hpp"
#include "app.hpp"
#include "ui.hpp"

static GatewayState gateway = {
    true,
    true,
    false,
    0,
    0,
    0
};

static const int32_t simulatedSignal[] = {
    72, 80, 90, 100,
    85, 60, 59, 45,
    30, 29, 15, 0,
    25, 45, 70, 85
};

constexpr uint32_t SIMULATION_LENGTH =
    sizeof(simulatedSignal) /
    sizeof(simulatedSignal[0]);

static uint32_t simulationIndex = 0;


static uint32_t powerEvents = 0;
static uint32_t samplingEvents = 0;
static uint32_t resetEvents = 0;

static lv_timer_t* telemetryTimer = nullptr;


const GatewayState& gatewayState()
{
    return gateway;
}

ApplicationEvents applicationEvents()
{
    return {
        powerEvents,
        samplingEvents,
        resetEvents
    };
}

bool isSamplingActive()
{
    return gateway.modemPower &&
           gateway.samplingEnabled;
}

void synchronizeTimer()
{
    if (telemetryTimer == nullptr)
        return;

    if (isSamplingActive())
    {
        lv_timer_reset(telemetryTimer);
        lv_timer_resume(telemetryTimer);
    }
    else
    {
        lv_timer_pause(telemetryTimer);
    }
}


// Application command: modem power
void setModemPower(bool enabled)
{
    if (enabled == gateway.modemPower)
        return;

    gateway.modemPower = enabled;
    gateway.hasSample = false;

    powerEvents++;

    synchronizeTimer();
    refreshActiveScreen();

    Serial.printf(
        "[POWER] Event: %lu | State: %s "
        "| Samples: %lu | History: %lu/60\n",
        (unsigned long)powerEvents,
        gateway.modemPower ? "ON" : "OFF",
        (unsigned long)gateway.totalSamples,
        (unsigned long)gateway.historyCount
    );
}

// Application command: telemetry sampling
void setSamplingEnabled(bool enabled)
{
    if (enabled == gateway.samplingEnabled)
        return;

    gateway.samplingEnabled = enabled;

    samplingEvents++;

    synchronizeTimer();
    refreshActiveScreen();

    Serial.printf(
        "[SAMPLING] Event: %lu "
        "| Requested: %s | Effective: %s "
        "| Samples: %lu\n",
        (unsigned long)samplingEvents,
        gateway.samplingEnabled ? "ON" : "OFF",
        isSamplingActive() ? "RUNNING" : "PAUSED",
        (unsigned long)gateway.totalSamples
    );
}

// Application command: clear telemetry history
void resetHistory()
{
    resetEvents++;

    gateway.hasSample = false;
    gateway.signalQuality = 0;
    gateway.totalSamples = 0;
    gateway.historyCount = 0;

    simulationIndex = 0;

    clearSignalHistory();

    synchronizeTimer();
    refreshActiveScreen();

    Serial.printf(
        "[RESET] Event: %lu "
        "| Samples: 0 | History: 0/60 "
        "| Running: %s\n",
        (unsigned long)resetEvents,
        isSamplingActive() ? "YES" : "NO"
    );
}

// Background telemetry processing
static void telemetryCallback(lv_timer_t* timer)
{
    (void)timer;

    if (!isSamplingActive())
        return;

    uint32_t start = micros();

    gateway.signalQuality =
        simulatedSignal[simulationIndex];

    simulationIndex =
        (simulationIndex + 1) %
        SIMULATION_LENGTH;

    gateway.hasSample = true;
    gateway.totalSamples++;

    if (gateway.historyCount < HISTORY_SIZE)
        gateway.historyCount++;

    appendSignalSample(gateway.signalQuality);

    refreshTelemetry();

    uint32_t updateUs = micros() - start;

    Serial.printf(
        "[SAMPLE] Time: %lu ms "
        "| ID: %lu | Signal: %d%% "
        "| History: %lu/60 "
        "| Page: %s | Update: %lu us\n",
        (unsigned long)millis(),
        (unsigned long)gateway.totalSamples,
        (int)gateway.signalQuality,
        (unsigned long)gateway.historyCount,
        activePageName(),
        (unsigned long)updateUs
    );
}

void startTelemetry()
{
    telemetryTimer = lv_timer_create(
        telemetryCallback,
        SAMPLE_INTERVAL_MS,
        nullptr
    );

    if (telemetryTimer == nullptr)
        fatalError("Telemetry timer allocation");

    Serial.println("[PASS] Telemetry timer: 1000 ms");
}
