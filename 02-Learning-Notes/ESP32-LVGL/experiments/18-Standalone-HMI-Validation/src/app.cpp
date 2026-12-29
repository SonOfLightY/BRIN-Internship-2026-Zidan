#include "app.hpp"
#include <algorithm>

static GatewayState gateway = {};

static uint32_t lastSampleTime = 0;
static uint32_t simulationIndex = 0;

struct SimulationFrame
{
    Stage stage;
    uint8_t csq;
};

// Deterministic connectivity scenarios.
// All states and values are simulated.

static const SimulationFrame frames[] = {
    {Stage::BOOTING,    99},
    {Stage::SEARCHING,  99},
    {Stage::SEARCHING,   4},
    {Stage::REGISTERED, 12},
    {Stage::GPRS_READY, 18},
    {Stage::ONLINE,     22},
    {Stage::ONLINE,     26},
    {Stage::ONLINE,     31},
    {Stage::ONLINE,     24},
    {Stage::ONLINE,     18},
    {Stage::ONLINE,      9},
    {Stage::MQTT_DOWN,   5},
    {Stage::MQTT_DOWN,   0},
    {Stage::SEARCHING,  99},
    {Stage::SEARCHING,   7},
    {Stage::REGISTERED, 14},
    {Stage::GPRS_READY, 20},
    {Stage::ONLINE,     22},
    {Stage::ONLINE,     25},
    {Stage::ONLINE,     23}
};

constexpr uint32_t FRAME_COUNT =
    sizeof(frames) / sizeof(frames[0]);

const GatewayState& gatewayState()
{
    return gateway;
}

bool isSamplingActive()
{
    return gateway.modemPower &&
           gateway.samplingEnabled;
}

bool signalValid()
{
    return gateway.modemPower &&
           gateway.hasSample &&
           gateway.csq <= 31;
}

bool networkRegistered()
{
    if (!gateway.modemPower)
        return false;

    return gateway.stage == Stage::REGISTERED ||
           gateway.stage == Stage::GPRS_READY ||
           gateway.stage == Stage::ONLINE ||
           gateway.stage == Stage::MQTT_DOWN;
}

bool gprsConnected()
{
    return gateway.modemPower &&
           (gateway.stage == Stage::GPRS_READY ||
            gateway.stage == Stage::ONLINE ||
            gateway.stage == Stage::MQTT_DOWN);
}

bool mqttConnected()
{
    return gateway.modemPower &&
           gateway.stage == Stage::ONLINE;
}

int32_t signalPercent()
{
    if (!signalValid())
        return -1;

    return (gateway.csq * 100 + 15) / 31;
}

const char* stageName()
{
    switch (gateway.stage)
    {
        case Stage::OFF:
            return "OFF";

        case Stage::BOOTING:
            return "BOOTING";

        case Stage::SEARCHING:
            return "SEARCHING";

        case Stage::REGISTERED:
            return "REGISTERED";

        case Stage::GPRS_READY:
            return "GPRS READY";

        case Stage::ONLINE:
            return "ONLINE";

        case Stage::MQTT_DOWN:
            return "MQTT DOWN";
    }

    return "UNKNOWN";
}

void initializeApp(uint32_t now)
{
    gateway = GatewayState{};

    gateway.modemPower = true;
    gateway.samplingEnabled = true;

    gateway.stage = Stage::BOOTING;
    gateway.csq = 99;

    gateway.revision = 1;

    std::fill(
        gateway.history,
        gateway.history + HISTORY_SIZE,
        -1
    );

    simulationIndex = 0;
    lastSampleTime = now;
}

void setModemPower(bool enabled, uint32_t now)
{
    if (enabled == gateway.modemPower)
        return;

    gateway.modemPower = enabled;
    gateway.hasSample = false;
    gateway.csq = 99;

    gateway.stage = enabled
        ? Stage::BOOTING
        : Stage::OFF;

    simulationIndex = 0;
    lastSampleTime = now;

    gateway.powerEvents++;
    gateway.revision++;
}

void setSamplingEnabled(bool enabled, uint32_t now)
{
    if (enabled == gateway.samplingEnabled)
        return;

    gateway.samplingEnabled = enabled;

    lastSampleTime = now;

    gateway.samplingEvents++;
    gateway.revision++;
}

void resetHistory()
{
    std::fill(
        gateway.history,
        gateway.history + HISTORY_SIZE,
        -1
    );

    gateway.totalSamples = 0;
    gateway.historyCount = 0;

    gateway.resetEvents++;
    gateway.revision++;
}

bool appTick(uint32_t now)
{
    if (!isSamplingActive())
        return false;

    if (now - lastSampleTime < SAMPLE_INTERVAL_MS)
        return false;

    lastSampleTime = now;

    const SimulationFrame& frame =
        frames[simulationIndex];

    simulationIndex =
        (simulationIndex + 1) % FRAME_COUNT;

    gateway.stage = frame.stage;
    gateway.csq = frame.csq;
    gateway.hasSample = true;

    // Rolling history belongs to the application.
    // Invalid signal values become missing points.

    for (uint32_t i = 1; i < HISTORY_SIZE; i++)
    {
        gateway.history[i - 1] =
            gateway.history[i];
    }

    gateway.history[HISTORY_SIZE - 1] =
        signalPercent();

    gateway.totalSamples++;

    if (gateway.historyCount < HISTORY_SIZE)
        gateway.historyCount++;

    gateway.revision++;

    return true;
}
