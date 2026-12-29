#include <Arduino.h>
#include <Wire.h>
#include <TFT_eSPI.h>
#include <lvgl.h>

#include "config.hpp"
#include "hardware.hpp"

TFT_eSPI tft;

alignas(4) static uint16_t drawBuffer[
    SCREEN_WIDTH * BUFFER_LINES
];

static lv_display_t* display = nullptr;
static lv_indev_t* touchDevice = nullptr;

static uint32_t flushCount = 0;
static uint32_t totalFlushedPixels = 0;
static uint32_t lastFlushUs = 0;

static uint32_t touchReadOK = 0;
static uint32_t touchReadFailed = 0;
static uint32_t invalidCoordinates = 0;



static bool lastPressed = false;
static int16_t lastX = 0;
static int16_t lastY = 0;
static uint32_t lastValidTouchRead = 0;

void disableRGB()
{
    const uint8_t pins[] = {4, 16, 17};

    for (uint8_t pin : pins)
    {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, HIGH);
    }
}

uint32_t lvglTick()
{
    return millis();
}

void fatalError(const char* message)
{
    Serial.printf("[FAIL] %s\n", message);

    while (true)
    {
        delay(1000);
    }
}

void displayFlush(
    lv_display_t* disp,
    const lv_area_t* area,
    uint8_t* pixelMap
)
{
    uint32_t width =
        area->x2 - area->x1 + 1;

    uint32_t height =
        area->y2 - area->y1 + 1;

    uint32_t pixels = width * height;
    uint32_t start = micros();

    tft.startWrite();

    tft.setAddrWindow(
        area->x1,
        area->y1,
        width,
        height
    );

    tft.pushColors(
        reinterpret_cast<uint16_t*>(pixelMap),
        pixels,
        true
    );

    tft.endWrite();

    lastFlushUs = micros() - start;

    flushCount++;
    totalFlushedPixels += pixels;

    lv_display_flush_ready(disp);
}

bool readRegisters(
    uint8_t reg,
    uint8_t* buffer,
    size_t length
)
{
    Wire.beginTransmission(TOUCH_ADDR);
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
        return false;

    size_t received = Wire.requestFrom(
        TOUCH_ADDR,
        length,
        true
    );

    if (received != length)
    {
        while (Wire.available())
            Wire.read();

        return false;
    }

    for (size_t i = 0; i < length; i++)
    {
        int value = Wire.read();

        if (value < 0)
            return false;

        buffer[i] = (uint8_t)value;
    }

    return true;
}

void touchRead(
    lv_indev_t* indev,
    lv_indev_data_t* data
)
{
    (void)indev;

    uint8_t buffer[5] = {};

    bool success = readRegisters(
        0x02,
        buffer,
        sizeof(buffer)
    );

    if (success)
    {
        touchReadOK++;

        uint8_t fingers = buffer[0] & 0x03;

        if (fingers == 0)
        {
            lastPressed = false;
            lastValidTouchRead = millis();
        }
        else
        {
            uint16_t rawX =
                ((uint16_t)(buffer[1] & 0x0F) << 8)
                | buffer[2];

            uint16_t rawY =
                ((uint16_t)(buffer[3] & 0x0F) << 8)
                | buffer[4];

            if (rawX < 240 && rawY < 320)
            {
                lastX = rawY;
                lastY = 239 - rawX;

                lastPressed = true;
                lastValidTouchRead = millis();
            }
            else
            {
                invalidCoordinates++;
            }
        }
    }
    else
    {
        touchReadFailed++;
    }

    if (
        lastPressed &&
        millis() - lastValidTouchRead > 100
    )
    {
        lastPressed = false;
    }

    data->point.x = lastX;
    data->point.y = lastY;

    data->state = lastPressed
        ? LV_INDEV_STATE_PRESSED
        : LV_INDEV_STATE_RELEASED;
}


HardwareDiagnostics hardwareDiagnostics()
{
    return {
        flushCount,
        totalFlushedPixels,
        lastFlushUs,
        touchReadOK,
        touchReadFailed,
        invalidCoordinates
    };
}

void initializeHardware()
{
    disableRGB();

    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    Serial.println("[PASS] TFT initialization");

    if (!Wire.begin(
        TOUCH_SDA,
        TOUCH_SCL,
        I2C_CLOCK
    ))
    {
        fatalError("I2C initialization");
    }

    Wire.setTimeOut(50);

    Serial.println("[PASS] I2C initialization");

    uint8_t chipID = 0;

    if (readRegisters(0xA7, &chipID, 1))
    {
        Serial.printf(
            "Touch Chip ID: 0x%02X\n",
            (unsigned)chipID
        );
    }

    lv_init();

    lv_tick_set_cb(lvglTick);

    Serial.println("[PASS] LVGL initialized");

    display = lv_display_create(
        SCREEN_WIDTH,
        SCREEN_HEIGHT
    );

    if (display == nullptr)
        fatalError("Display allocation");

    lv_display_set_color_format(
        display,
        LV_COLOR_FORMAT_RGB565
    );

    lv_display_set_flush_cb(
        display,
        displayFlush
    );

    lv_display_set_buffers(
        display,
        drawBuffer,
        nullptr,
        sizeof(drawBuffer),
        LV_DISPLAY_RENDER_MODE_PARTIAL
    );

    Serial.printf(
        "[PASS] Display registered: %u x %u\n",
        SCREEN_WIDTH,
        SCREEN_HEIGHT
    );

    Serial.printf(
        "Draw buffer: %u bytes\n",
        (unsigned)sizeof(drawBuffer)
    );

    touchDevice = lv_indev_create();

    if (touchDevice == nullptr)
        fatalError("Touch input allocation");

    lv_indev_set_type(
        touchDevice,
        LV_INDEV_TYPE_POINTER
    );

    lv_indev_set_display(
        touchDevice,
        display
    );

    lv_indev_set_read_cb(
        touchDevice,
        touchRead
    );

    Serial.println("[PASS] Touch input registered");
}
