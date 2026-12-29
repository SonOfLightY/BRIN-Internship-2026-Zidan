#pragma once
#include <stdint.h>

constexpr uint16_t SCREEN_WIDTH = 320;
constexpr uint16_t SCREEN_HEIGHT = 240;
constexpr uint16_t BUFFER_LINES = 20;

constexpr uint8_t TOUCH_SDA = 33;
constexpr uint8_t TOUCH_SCL = 32;
constexpr uint8_t TOUCH_ADDR = 0x15;

constexpr uint32_t I2C_CLOCK = 100000;
constexpr uint32_t REPORT_INTERVAL_MS = 5000;
constexpr uint32_t SAMPLE_INTERVAL_MS = 1000;
constexpr uint32_t HISTORY_SIZE = 60;
