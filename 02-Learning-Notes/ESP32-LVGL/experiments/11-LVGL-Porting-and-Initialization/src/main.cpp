
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 03.1 - LVGL Initialization
 * LVGL    : 9.3.0
 */

#include <Arduino.h>
#include <Wire.h>
#include <TFT_eSPI.h>
#include <lvgl.h>

TFT_eSPI tft;

// ========================================
// 1. HARDWARE CONFIGURATION
// ========================================

constexpr uint16_t SCREEN_WIDTH = 320;
constexpr uint16_t SCREEN_HEIGHT = 240;
constexpr uint16_t BUFFER_LINES = 20;

constexpr uint8_t TOUCH_SDA = 33;
constexpr uint8_t TOUCH_SCL = 32;
constexpr uint8_t TOUCH_ADDR = 0x15;

constexpr uint32_t I2C_CLOCK = 100000;
constexpr uint32_t REPORT_INTERVAL_MS = 5000;

// ========================================
// 2. LVGL DRAW BUFFER
// ========================================

// RGB565 uses 2 bytes per pixel.
alignas(4) static uint16_t drawBuffer[
    SCREEN_WIDTH * BUFFER_LINES
];

// ========================================
// 3. RUNTIME VARIABLES
// ========================================

static lv_display_t* display = nullptr;
static lv_indev_t* touchDevice = nullptr;

static lv_obj_t* counterLabel = nullptr;

uint32_t buttonCount = 0;
uint32_t flushCount = 0;
uint32_t touchReadOK = 0;
uint32_t touchReadFailed = 0;
uint32_t invalidCoordinates = 0;

uint32_t lastFlushUs = 0;
uint32_t totalFlushedPixels = 0;
uint32_t lastReport = 0;

bool lastPressed = false;

int16_t lastX = 0;
int16_t lastY = 0;

uint32_t lastValidTouchRead = 0;

// ========================================
// 4. RGB LED CONTROL
// ========================================

void disableRGB()
{
    const uint8_t pins[] = {4, 16, 17};

    for (uint8_t pin : pins)
    {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, HIGH);
    }
}

// ========================================
// 5. LVGL TIME BASE
// ========================================

uint32_t lvglTick()
{
    return millis();
}

// ========================================
// 6. DISPLAY FLUSH CALLBACK
// ========================================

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

    // Synchronous transfer is now complete.
    lv_display_flush_ready(disp);
}

// ========================================
// 7. CST820 REGISTER READING
// ========================================

bool readRegisters(
    uint8_t reg,
    uint8_t* buffer,
    size_t length
)
{
    Wire.beginTransmission(TOUCH_ADDR);
    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
    {
        return false;
    }

    size_t received = Wire.requestFrom(
        TOUCH_ADDR,
        length,
        true
    );

    if (received != length)
    {
        while (Wire.available())
        {
            Wire.read();
        }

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

// ========================================
// 8. LVGL TOUCH INPUT CALLBACK
// ========================================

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
                // Verified landscape transformation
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

    // Avoid indefinitely retaining a stale touch.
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

// ========================================
// 9. BUTTON EVENT CALLBACK
// ========================================

void buttonEvent(lv_event_t* event)
{
    if (lv_event_get_code(event)
        != LV_EVENT_CLICKED)
    {
        return;
    }

    buttonCount++;

    lv_label_set_text_fmt(
        counterLabel,
        "Clicks: %lu",
        (unsigned long)buttonCount
    );

    Serial.printf(
        "[LVGL EVENT] Click #%lu\n",
        (unsigned long)buttonCount
    );
}

// ========================================
// 10. COLOR TEST BLOCK
// ========================================

void createColorBlock(
    lv_obj_t* parent,
    int16_t x,
    uint32_t color,
    const char* text
)
{
    lv_obj_t* block = lv_obj_create(parent);

    lv_obj_remove_style_all(block);

    lv_obj_set_size(block, 92, 38);

    lv_obj_set_pos(block, x, 65);

    lv_obj_set_style_bg_color(
        block,
        lv_color_hex(color),
        0
    );

    lv_obj_set_style_bg_opa(
        block,
        LV_OPA_COVER,
        0
    );

    lv_obj_set_style_radius(block, 6, 0);

    lv_obj_remove_flag(
        block,
        LV_OBJ_FLAG_SCROLLABLE
    );

    lv_obj_t* label = lv_label_create(block);

    lv_label_set_text(label, text);

    lv_obj_set_style_text_color(
        label,
        lv_color_hex(0xFFFFFF),
        0
    );

    lv_obj_center(label);
}

// ========================================
// 11. CREATE FIRST LVGL SCREEN
// ========================================

void createInterface()
{
    lv_obj_t* screen = lv_screen_active();

    lv_obj_set_style_bg_color(
        screen,
        lv_color_hex(0x0F172A),
        0
    );

    lv_obj_set_style_bg_opa(
        screen,
        LV_OPA_COVER,
        0
    );

    lv_obj_remove_flag(
        screen,
        LV_OBJ_FLAG_SCROLLABLE
    );

    // Header
    lv_obj_t* title = lv_label_create(screen);

    lv_label_set_text(
        title,
        "LVGL INITIALIZATION"
    );

    lv_obj_set_style_text_color(
        title,
        lv_color_hex(0xF8FAFC),
        0
    );

    lv_obj_align(
        title,
        LV_ALIGN_TOP_MID,
        0, 12
    );

    // Subtitle
    lv_obj_t* subtitle = lv_label_create(screen);

    lv_label_set_text(
        subtitle,
        "ESP32 | LVGL 9.3.0 | CST820"
    );

    lv_obj_set_style_text_color(
        subtitle,
        lv_color_hex(0x94A3B8),
        0
    );

    lv_obj_align(
        subtitle,
        LV_ALIGN_TOP_MID,
        0, 35
    );

    // RGB565 color verification
    createColorBlock(
        screen, 14, 0xFF0000, "RED"
    );

    createColorBlock(
        screen, 114, 0x00FF00, "GREEN"
    );

    createColorBlock(
        screen, 214, 0x0000FF, "BLUE"
    );

    // Event counter
    counterLabel = lv_label_create(screen);

    lv_label_set_text(
        counterLabel,
        "Clicks: 0"
    );

    lv_obj_set_style_text_color(
        counterLabel,
        lv_color_hex(0xF8FAFC),
        0
    );

    lv_obj_align(
        counterLabel,
        LV_ALIGN_TOP_MID,
        0, 120
    );

    // Interactive LVGL button
    lv_obj_t* button = lv_button_create(screen);

    lv_obj_set_size(button, 200, 54);

    lv_obj_set_pos(button, 60, 150);

    lv_obj_set_style_bg_color(
        button,
        lv_color_hex(0x2563EB),
        LV_PART_MAIN
    );

    lv_obj_add_event_cb(
        button,
        buttonEvent,
        LV_EVENT_CLICKED,
        nullptr
    );

    lv_obj_t* buttonLabel =
        lv_label_create(button);

    lv_label_set_text(
        buttonLabel,
        "TOUCH ME"
    );

    lv_obj_center(buttonLabel);

    // Footer
    lv_obj_t* footer = lv_label_create(screen);

    lv_label_set_text(
        footer,
        "Partial rendering | RGB565"
    );

    lv_obj_set_style_text_color(
        footer,
        lv_color_hex(0x94A3B8),
        0
    );

    lv_obj_align(
        footer,
        LV_ALIGN_BOTTOM_MID,
        0, -7
    );
}

// ========================================
// 12. SYSTEM DIAGNOSTICS
// ========================================

void reportStatus()
{
    Serial.printf(
        "[STATUS] Clicks: %lu "
        "| Flushes: %lu "
        "| Pixels: %lu "
        "| Last flush: %lu us "
        "| Touch OK: %lu "
        "| Failed: %lu "
        "| Invalid: %lu "
        "| Heap: %u B "
        "| Min heap: %u B "
        "| Largest: %u B\n",

        (unsigned long)buttonCount,
        (unsigned long)flushCount,
        (unsigned long)totalFlushedPixels,
        (unsigned long)lastFlushUs,
        (unsigned long)touchReadOK,
        (unsigned long)touchReadFailed,
        (unsigned long)invalidCoordinates,
        (unsigned)ESP.getFreeHeap(),
        (unsigned)ESP.getMinFreeHeap(),
        (unsigned)ESP.getMaxAllocHeap()
    );
}

// ========================================
// 13. SYSTEM INITIALIZATION
// ========================================

void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" LVGL PORTING AND INITIALIZATION");
    Serial.println(" Phase 03.1");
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

    disableRGB();

    // Initialize physical TFT display
    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    Serial.println("[PASS] TFT initialization");

    // Initialize capacitive touch controller
    if (!Wire.begin(
        TOUCH_SDA,
        TOUCH_SCL,
        I2C_CLOCK
    ))
    {
        Serial.println("[FAIL] I2C initialization");

        while (true)
        {
            delay(1000);
        }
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

    // Initialize LVGL
    lv_init();

    lv_tick_set_cb(lvglTick);

    Serial.println("[PASS] LVGL initialized");

    // Register display
    display = lv_display_create(
        SCREEN_WIDTH,
        SCREEN_HEIGHT
    );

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

    // Register touchscreen
    touchDevice = lv_indev_create();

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

    // Build first GUI
    createInterface();

    Serial.println("[PASS] Interface created");

    Serial.printf(
        "Heap after initialization: %u B\n",
        (unsigned)ESP.getFreeHeap()
    );

    Serial.println("\n[LVGL SYSTEM READY]");

    lastReport = millis();
}

// ========================================
// 14. MAIN LOOP
// ========================================

void loop()
{
    lv_timer_handler();

    uint32_t now = millis();

    if (now - lastReport >= REPORT_INTERVAL_MS)
    {
        lastReport = now;

        reportStatus();
    }

    delay(5);
}
