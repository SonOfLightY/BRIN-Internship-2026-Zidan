#pragma once
#include <stdint.h>

struct HardwareDiagnostics
{
    uint32_t flushCount;
    uint32_t totalFlushedPixels;
    uint32_t lastFlushUs;
    uint32_t touchReadOK;
    uint32_t touchReadFailed;
    uint32_t invalidCoordinates;
};

void initializeHardware();
void fatalError(const char* message);

HardwareDiagnostics hardwareDiagnostics();
