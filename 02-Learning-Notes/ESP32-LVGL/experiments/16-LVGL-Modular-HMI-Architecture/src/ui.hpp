#pragma once
#include <stdint.h>

struct NavigationStats
{
    uint32_t transitions;
    uint32_t visits[4];
};

void initializeUI();
void startDiagnostics();

void refreshActiveScreen();
void refreshTelemetry();

void appendSignalSample(int32_t value);
void clearSignalHistory();

const char* activePageName();

NavigationStats navigationStats();
