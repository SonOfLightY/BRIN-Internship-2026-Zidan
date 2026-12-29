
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
// 10. LVGL DESIGN SYSTEM
// ========================================

constexpr uint32_t UI_BG      = 0x0F172A;
constexpr uint32_t UI_CARD    = 0x1E293B;
constexpr uint32_t UI_PRIMARY = 0x2563EB;
constexpr uint32_t UI_SUCCESS = 0x22C55E;
constexpr uint32_t UI_WARNING = 0xF59E0B;
constexpr uint32_t UI_ERROR   = 0xEF4444;
constexpr uint32_t UI_TEXT    = 0xF8FAFC;
constexpr uint32_t UI_MUTED   = 0x94A3B8;
constexpr uint32_t UI_TRACK   = 0x475569;

// Styles must remain valid while objects use them.
static lv_style_t cardStyle;
static lv_style_t buttonStyle;
static lv_style_t buttonPressedStyle;

void initializeStyles()
{
    // Reusable card style
    lv_style_init(&cardStyle);

    lv_style_set_bg_color(
        &cardStyle, lv_color_hex(UI_CARD)
    );

    lv_style_set_bg_opa(
        &cardStyle, LV_OPA_COVER
    );

    lv_style_set_radius(&cardStyle, 8);
    lv_style_set_border_width(&cardStyle, 0);
    lv_style_set_pad_all(&cardStyle, 0);
    lv_style_set_shadow_width(&cardStyle, 0);

    // Default button style
    lv_style_init(&buttonStyle);

    lv_style_set_bg_color(
        &buttonStyle, lv_color_hex(UI_PRIMARY)
    );

    lv_style_set_bg_opa(
        &buttonStyle, LV_OPA_COVER
    );

    lv_style_set_radius(&buttonStyle, 8);
    lv_style_set_border_width(&buttonStyle, 0);
    lv_style_set_shadow_width(&buttonStyle, 0);

    lv_style_set_text_color(
        &buttonStyle, lv_color_hex(UI_TEXT)
    );

    // Pressed button style
    lv_style_init(&buttonPressedStyle);

    lv_style_set_bg_color(
        &buttonPressedStyle,
        lv_color_hex(0x1D4ED8)
    );
}

// ========================================
// 10.1. REUSABLE UI COMPONENTS
// ========================================

lv_obj_t* createLabel(
    lv_obj_t* parent,
    const char* text,
    int32_t x,
    int32_t y,
    uint32_t color
)
{
    lv_obj_t* label = lv_label_create(parent);

    lv_label_set_text(label, text);

    lv_obj_set_pos(label, x, y);

    lv_obj_set_style_text_color(
        label, lv_color_hex(color), 0
    );

    return label;
}

lv_obj_t* createCard(
    lv_obj_t* parent,
    int32_t x,
    int32_t y,
    int32_t width,
    int32_t height
)
{
    lv_obj_t* card = lv_obj_create(parent);

    lv_obj_remove_style_all(card);

    lv_obj_add_style(
        card,
        &cardStyle,
        LV_PART_MAIN
    );

    lv_obj_set_size(card, width, height);
    lv_obj_set_pos(card, x, y);

    lv_obj_remove_flag(
        card,
        LV_OBJ_FLAG_SCROLLABLE
    );

    lv_obj_remove_flag(
        card,
        LV_OBJ_FLAG_CLICKABLE
    );

    return card;
}

// ========================================
// 11. LVGL WIDGET DASHBOARD
// ========================================

void createInterface()
{
    initializeStyles();

    lv_obj_t* screen = lv_screen_active();

    lv_obj_set_style_bg_color(
        screen, lv_color_hex(UI_BG), 0
    );

    lv_obj_set_style_bg_opa(
        screen, LV_OPA_COVER, 0
    );

    lv_obj_set_style_pad_all(screen, 0, 0);

    lv_obj_remove_flag(
        screen,
        LV_OBJ_FLAG_SCROLLABLE
    );

    // ====================================
    // A. HEADER
    // ====================================

    createLabel(
        screen,
        "CELLULAR GATEWAY",
        10, 10,
        UI_TEXT
    );

    lv_obj_t* demoLabel = createLabel(
        screen,
        "DEMO",
        0, 0,
        UI_WARNING
    );

    lv_obj_align(
        demoLabel,
        LV_ALIGN_TOP_RIGHT,
        -10, 10
    );

    // ====================================
    // B. SIGNAL STRENGTH CARD
    // ====================================

    lv_obj_t* signalCard = createCard(
        screen,
        10, 35,
        300, 70
    );

    createLabel(
        signalCard,
        "SIGNAL STRENGTH",
        10, 8,
        UI_MUTED
    );

    lv_obj_t* rssiLabel = createLabel(
        signalCard,
        "-75 dBm",
        0, 0,
        UI_SUCCESS
    );

    lv_obj_align(
        rssiLabel,
        LV_ALIGN_TOP_RIGHT,
        -10, 8
    );

    // Native LVGL progress bar
    lv_obj_t* signalBar = lv_bar_create(
        signalCard
    );

    lv_obj_remove_style_all(signalBar);

    lv_obj_set_size(signalBar, 280, 10);
    lv_obj_set_pos(signalBar, 10, 30);

    lv_bar_set_range(signalBar, 0, 100);

    lv_bar_set_value(
        signalBar,
        75,
        LV_ANIM_OFF
    );

    lv_obj_set_style_bg_color(
        signalBar,
        lv_color_hex(UI_TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        signalBar,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_radius(
        signalBar,
        LV_RADIUS_CIRCLE,
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        signalBar,
        lv_color_hex(UI_SUCCESS),
        LV_PART_INDICATOR
    );

    lv_obj_set_style_bg_opa(
        signalBar,
        LV_OPA_COVER,
        LV_PART_INDICATOR
    );

    lv_obj_set_style_radius(
        signalBar,
        LV_RADIUS_CIRCLE,
        LV_PART_INDICATOR
    );

    createLabel(
        signalCard,
        "GPRS | CONNECTED",
        10, 49,
        UI_MUTED
    );

    // ====================================
    // C. INTERACTIVE WIDGET CARD
    // ====================================

    lv_obj_t* controlCard = createCard(
        screen,
        10, 113,
        300, 70
    );

    createLabel(
        controlCard,
        "TEST SLIDER",
        10, 8,
        UI_MUTED
    );

    createLabel(
        controlCard,
        "POWER",
        225, 8,
        UI_MUTED
    );

    // Native LVGL slider
    lv_obj_t* slider = lv_slider_create(
        controlCard
    );

    lv_obj_set_size(slider, 170, 10);
    lv_obj_set_pos(slider, 15, 40);

    lv_slider_set_range(slider, 0, 100);

    lv_slider_set_value(
        slider,
        50,
        LV_ANIM_OFF
    );

    lv_obj_set_style_bg_color(
        slider,
        lv_color_hex(UI_TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        slider,
        lv_color_hex(UI_PRIMARY),
        LV_PART_INDICATOR
    );

    lv_obj_set_style_bg_color(
        slider,
        lv_color_hex(UI_TEXT),
        LV_PART_KNOB
    );

    // Native LVGL switch
    lv_obj_t* powerSwitch = lv_switch_create(
        controlCard
    );

    lv_obj_set_size(powerSwitch, 52, 26);
    lv_obj_set_pos(powerSwitch, 225, 31);

    lv_obj_remove_state(
        powerSwitch,
        LV_STATE_CHECKED
    );

    lv_obj_set_style_bg_color(
        powerSwitch,
        lv_color_hex(UI_TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        powerSwitch,
        lv_color_hex(UI_SUCCESS),
        LV_PART_INDICATOR | LV_STATE_CHECKED
    );

    lv_obj_set_style_bg_color(
        powerSwitch,
        lv_color_hex(UI_TEXT),
        LV_PART_KNOB
    );

    // ====================================
    // D. TEST BUTTON
    // ====================================

    lv_obj_t* button = lv_button_create(screen);

    lv_obj_remove_style_all(button);

    lv_obj_add_style(
        button,
        &buttonStyle,
        LV_PART_MAIN | LV_STATE_DEFAULT
    );

    lv_obj_add_style(
        button,
        &buttonPressedStyle,
        LV_PART_MAIN | LV_STATE_PRESSED
    );

    lv_obj_set_size(button, 150, 38);
    lv_obj_set_pos(button, 10, 192);

    lv_obj_t* buttonLabel = lv_label_create(button);

    lv_label_set_text(
        buttonLabel,
        "TEST BUTTON"
    );

    lv_obj_center(buttonLabel);

    // Reuse the verified event callback.
    lv_obj_add_event_cb(
        button,
        buttonEvent,
        LV_EVENT_CLICKED,
        nullptr
    );

    // Reuse existing global counterLabel.
    counterLabel = createLabel(
        screen,
        "Clicks: 0",
        180, 204,
        UI_TEXT
    );

    Serial.println("[PASS] Reusable styles initialized");
    Serial.println("[PASS] Signal bar created");
    Serial.println("[PASS] Slider created");
    Serial.println("[PASS] Switch created");
    Serial.println("[PASS] Styled button created");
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
    Serial.println(" LVGL WIDGETS AND STYLING");
    Serial.println(" Phase 04");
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
