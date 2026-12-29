#pragma once
#include <stdint.h>

struct GatewayState
{
    bool modemPower;
    bool samplingEnabled;
    bool hasSample;
    int32_t signalQuality;
    uint32_t totalSamples;
    uint32_t historyCount;
};


struct ApplicationEvents
{
    uint32_t power;
    uint32_t sampling;
    uint32_t reset;
};

const GatewayState& gatewayState();

ApplicationEvents applicationEvents();

bool isSamplingActive();

void setModemPower(bool enabled);
void setSamplingEnabled(bool enabled);
void resetHistory();
void startTelemetry();
