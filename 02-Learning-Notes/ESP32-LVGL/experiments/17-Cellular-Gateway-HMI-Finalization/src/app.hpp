#pragma once
#include <stdint.h>
#include "config.hpp"

enum class Stage : uint8_t
{
    OFF,
    BOOTING,
    SEARCHING,
    REGISTERED,
    GPRS_READY,
    ONLINE,
    MQTT_DOWN
};

struct GatewayState
{
    bool modemPower;
    bool samplingEnabled;
    bool hasSample;

    Stage stage;
    uint8_t csq;

    uint32_t totalSamples;
    uint32_t historyCount;
    uint32_t revision;

    uint32_t powerEvents;
    uint32_t samplingEvents;
    uint32_t resetEvents;

    int32_t history[HISTORY_SIZE];
};

void initializeApp(uint32_t now);
bool appTick(uint32_t now);

const GatewayState& gatewayState();

bool isSamplingActive();
bool signalValid();

bool networkRegistered();
bool gprsConnected();
bool mqttConnected();

int32_t signalPercent();

const char* stageName();

void setModemPower(bool enabled, uint32_t now);
void setSamplingEnabled(bool enabled, uint32_t now);
void resetHistory();
