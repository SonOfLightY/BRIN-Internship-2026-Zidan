
/*
 * Project    : ESP32 LVGL Development
 * Board      : ESP32-2432S024C
 * Experiment : 14
 * Phase      : 06 - Data Visualization
 * LVGL       : 9.3.0
 * Touch      : CST820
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
constexpr uint32_t SAMPLE_INTERVAL_MS = 1000;
constexpr uint32_t HISTORY_SIZE = 60;

// ========================================
// 2. LVGL DRAW BUFFER
// ========================================

alignas(4) static uint16_t drawBuffer[
    SCREEN_WIDTH * BUFFER_LINES
];

static lv_display_t* display = nullptr;
static lv_indev_t* touchDevice = nullptr;

// ========================================
// 3. SYSTEM DIAGNOSTICS
// ========================================

uint32_t flushCount = 0;
uint32_t totalFlushedPixels = 0;
uint32_t lastFlushUs = 0;

uint32_t touchReadOK = 0;
uint32_t touchReadFailed = 0;
uint32_t invalidCoordinates = 0;

uint32_t lastReport = 0;

bool lastPressed = false;
int16_t lastX = 0;
int16_t lastY = 0;
uint32_t lastValidTouchRead = 0;

// ========================================
// 4. UI DESIGN SYSTEM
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
constexpr uint32_t UI_CHART   = 0x38BDF8;

// ========================================
// 5. APPLICATION DATA MODEL
// ========================================

struct TelemetryState
{
    bool running;
    bool hasSample;
    int32_t signalQuality;
    uint32_t totalSamples;
    uint32_t historyCount;
};

static TelemetryState telemetry = {
    true,
    false,
    0,
    0,
    0
};

static uint32_t pauseEvents = 0;
static uint32_t resumeEvents = 0;
static uint32_t resetEvents = 0;

// Deterministic simulated signal sequence.
// Includes minimum, maximum and thresholds.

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

// ========================================
// 6. LVGL WIDGET REFERENCES
// ========================================

static lv_obj_t* signalArc = nullptr;
static lv_obj_t* signalValueLabel = nullptr;
static lv_obj_t* signalStatusLabel = nullptr;
static lv_obj_t* sampleLabel = nullptr;

static lv_obj_t* signalChart = nullptr;
static lv_chart_series_t* signalSeries = nullptr;

static lv_obj_t* pauseButtonLabel = nullptr;

static lv_timer_t* telemetryTimer = nullptr;

// ========================================
// 7. RGB LED CONTROL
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
// 8. LVGL TIME BASE
// ========================================

uint32_t lvglTick()
{
    return millis();
}

// ========================================
// 9. DISPLAY FLUSH CALLBACK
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

    lv_display_flush_ready(disp);
}

// ========================================
// 10. CST820 REGISTER READING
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
// 11. LVGL TOUCH INPUT CALLBACK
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

// ========================================
// 12. REUSABLE UI COMPONENTS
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
        label,
        lv_color_hex(color),
        0
    );

    return label;
}

lv_obj_t* createButton(
    lv_obj_t* parent,
    int32_t x,
    int32_t y,
    int32_t width,
    int32_t height,
    uint32_t color
)
{
    lv_obj_t* button = lv_button_create(parent);

    lv_obj_remove_style_all(button);

    lv_obj_set_size(button, width, height);
    lv_obj_set_pos(button, x, y);

    lv_obj_set_style_bg_color(
        button,
        lv_color_hex(color),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        button,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_radius(button, 6, 0);

    lv_obj_set_style_text_color(
        button,
        lv_color_hex(UI_TEXT),
        0
    );

    lv_obj_set_style_bg_opa(
        button,
        LV_OPA_70,
        static_cast<lv_style_selector_t>(
            LV_PART_MAIN
        ) |
        static_cast<lv_style_selector_t>(
            LV_STATE_PRESSED
        )
    );

    return button;
}

// ========================================
// 13. SIGNAL CLASSIFICATION
// ========================================

uint32_t getSignalColor(int32_t value)
{
    if (value >= 60)
        return UI_SUCCESS;

    if (value >= 30)
        return UI_WARNING;

    return UI_ERROR;
}

const char* getSignalStatus(int32_t value)
{
    if (value == 0)
        return "NO SIGNAL";

    if (value >= 60)
        return "GOOD SIGNAL";

    if (value >= 30)
        return "FAIR SIGNAL";

    return "WEAK SIGNAL";
}

// ========================================
// 14. DASHBOARD SYNCHRONIZATION
// ========================================

void updateDashboard()
{
    lv_label_set_text_fmt(
        sampleLabel,
        "Samples: %lu",
        (unsigned long)telemetry.totalSamples
    );

    if (!telemetry.hasSample)
    {
        lv_arc_set_value(signalArc, 0);

        lv_label_set_text(
            signalValueLabel,
            "--"
        );

        lv_label_set_text(
            signalStatusLabel,
            telemetry.running
                ? "WAITING DATA"
                : "PAUSED"
        );

        lv_obj_set_style_text_color(
            signalValueLabel,
            lv_color_hex(UI_MUTED),
            0
        );

        lv_obj_set_style_text_color(
            signalStatusLabel,
            lv_color_hex(UI_MUTED),
            0
        );

        lv_obj_center(signalValueLabel);

        return;
    }

    uint32_t color = getSignalColor(
        telemetry.signalQuality
    );

    lv_arc_set_value(
        signalArc,
        telemetry.signalQuality
    );

    lv_obj_set_style_arc_color(
        signalArc,
        lv_color_hex(color),
        LV_PART_INDICATOR
    );

    lv_label_set_text_fmt(
        signalValueLabel,
        "%d%%",
        (int)telemetry.signalQuality
    );

    lv_obj_set_style_text_color(
        signalValueLabel,
        lv_color_hex(color),
        0
    );

    lv_obj_center(signalValueLabel);

    lv_label_set_text(
        signalStatusLabel,
        telemetry.running
            ? getSignalStatus(telemetry.signalQuality)
            : "PAUSED"
    );

    lv_obj_set_style_text_color(
        signalStatusLabel,
        lv_color_hex(
            telemetry.running ? color : UI_WARNING
        ),
        0
    );
}

// ========================================
// 15. PERIODIC TELEMETRY TIMER
// ========================================

void telemetryCallback(lv_timer_t* timer)
{
    (void)timer;

    if (!telemetry.running)
        return;

    uint32_t start = micros();

    // Acquire simulated telemetry.
    telemetry.signalQuality =
        simulatedSignal[simulationIndex];

    simulationIndex =
        (simulationIndex + 1) %
        SIMULATION_LENGTH;

    telemetry.hasSample = true;
    telemetry.totalSamples++;

    if (telemetry.historyCount < HISTORY_SIZE)
    {
        telemetry.historyCount++;
    }

    // Append a new value to rolling history.
    lv_chart_set_next_value(
        signalChart,
        signalSeries,
        telemetry.signalQuality
    );

    updateDashboard();

    uint32_t updateUs = micros() - start;

    Serial.printf(
        "[SAMPLE] Time: %lu ms "
        "| ID: %lu "
        "| Signal: %d%% "
        "| History: %lu/%lu "
        "| State: %s "
        "| Update: %lu us\n",

        (unsigned long)millis(),
        (unsigned long)telemetry.totalSamples,
        (int)telemetry.signalQuality,
        (unsigned long)telemetry.historyCount,
        (unsigned long)HISTORY_SIZE,
        getSignalStatus(telemetry.signalQuality),
        (unsigned long)updateUs
    );
}

// ========================================
// 16. PAUSE / RESUME EVENT
// ========================================

void pauseButtonEvent(lv_event_t* event)
{
    if (
        lv_event_get_code(event)
        != LV_EVENT_CLICKED
    )
    {
        return;
    }

    if (telemetry.running)
    {
        telemetry.running = false;
        pauseEvents++;

        lv_timer_pause(telemetryTimer);

        lv_label_set_text(
            pauseButtonLabel,
            "RESUME"
        );

        Serial.printf(
            "[CONTROL] PAUSE "
            "| Event: %lu "
            "| Samples: %lu\n",

            (unsigned long)pauseEvents,
            (unsigned long)telemetry.totalSamples
        );
    }
    else
    {
        telemetry.running = true;
        resumeEvents++;

        // Start a fresh one-second interval.
        lv_timer_reset(telemetryTimer);
        lv_timer_resume(telemetryTimer);

        lv_label_set_text(
            pauseButtonLabel,
            "PAUSE"
        );

        Serial.printf(
            "[CONTROL] RESUME "
            "| Event: %lu "
            "| Samples: %lu\n",

            (unsigned long)resumeEvents,
            (unsigned long)telemetry.totalSamples
        );
    }

    lv_obj_center(pauseButtonLabel);

    updateDashboard();
}

// ========================================
// 17. RESET EVENT
// ========================================

void resetButtonEvent(lv_event_t* event)
{
    if (
        lv_event_get_code(event)
        != LV_EVENT_CLICKED
    )
    {
        return;
    }

    resetEvents++;

    telemetry.hasSample = false;
    telemetry.signalQuality = 0;
    telemetry.totalSamples = 0;
    telemetry.historyCount = 0;

    simulationIndex = 0;

    // Clear all chart points.
    lv_chart_set_all_values(
        signalChart,
        signalSeries,
        LV_CHART_POINT_NONE
    );

    lv_chart_set_x_start_point(
        signalChart,
        signalSeries,
        0
    );

    lv_chart_refresh(signalChart);

    // Preserve the current running/paused state.
    lv_timer_reset(telemetryTimer);

    updateDashboard();

    Serial.printf(
        "[CONTROL] RESET "
        "| Event: %lu "
        "| Samples: %lu "
        "| Running: %s\n",

        (unsigned long)resetEvents,
        (unsigned long)telemetry.totalSamples,
        telemetry.running ? "YES" : "NO"
    );
}

// ========================================
// 18. CREATE SIGNAL GAUGE
// ========================================

void createSignalGauge(lv_obj_t* screen)
{
    signalArc = lv_arc_create(screen);

    lv_obj_remove_style_all(signalArc);

    lv_obj_set_size(signalArc, 76, 76);
    lv_obj_set_pos(signalArc, 15, 27);

    lv_arc_set_rotation(signalArc, 135);

    lv_arc_set_bg_angles(
        signalArc,
        0,
        270
    );

    lv_arc_set_range(signalArc, 0, 100);
    lv_arc_set_value(signalArc, 0);

    lv_obj_set_style_arc_width(
        signalArc,
        8,
        LV_PART_MAIN
    );

    lv_obj_set_style_arc_color(
        signalArc,
        lv_color_hex(UI_TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_arc_opa(
        signalArc,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_arc_rounded(
        signalArc,
        true,
        LV_PART_MAIN
    );

    lv_obj_set_style_arc_width(
        signalArc,
        8,
        LV_PART_INDICATOR
    );

    lv_obj_set_style_arc_color(
        signalArc,
        lv_color_hex(UI_SUCCESS),
        LV_PART_INDICATOR
    );

    lv_obj_set_style_arc_opa(
        signalArc,
        LV_OPA_COVER,
        LV_PART_INDICATOR
    );

    lv_obj_set_style_arc_rounded(
        signalArc,
        true,
        LV_PART_INDICATOR
    );

    // Gauge is output-only.
    lv_obj_remove_style(
        signalArc,
        nullptr,
        LV_PART_KNOB
    );

    lv_obj_remove_flag(
        signalArc,
        LV_OBJ_FLAG_CLICKABLE
    );

    lv_obj_remove_flag(
        signalArc,
        LV_OBJ_FLAG_SCROLLABLE
    );

    signalValueLabel = lv_label_create(signalArc);

    lv_label_set_text(signalValueLabel, "--");

    lv_obj_set_style_text_color(
        signalValueLabel,
        lv_color_hex(UI_MUTED),
        0
    );

    lv_obj_center(signalValueLabel);

    Serial.println("[PASS] Signal arc created");
}

// ========================================
// 19. CREATE SIGNAL HISTORY CHART
// ========================================

void createSignalChart(lv_obj_t* screen)
{
    signalChart = lv_chart_create(screen);

    lv_obj_remove_style_all(signalChart);

    lv_obj_set_size(signalChart, 272, 68);
    lv_obj_set_pos(signalChart, 38, 124);

    lv_obj_set_style_bg_color(
        signalChart,
        lv_color_hex(UI_CARD),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        signalChart,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_border_width(
        signalChart,
        0,
        LV_PART_MAIN
    );

    lv_obj_set_style_pad_all(
        signalChart,
        1,
        LV_PART_MAIN
    );

    lv_obj_set_style_line_color(
        signalChart,
        lv_color_hex(UI_TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_line_width(
        signalChart,
        1,
        LV_PART_MAIN
    );

    lv_obj_set_style_line_opa(
        signalChart,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_line_width(
        signalChart,
        2,
        LV_PART_ITEMS
    );

    // Hide individual point markers.
    lv_obj_set_style_width(
        signalChart,
        0,
        LV_PART_INDICATOR
    );

    lv_obj_set_style_height(
        signalChart,
        0,
        LV_PART_INDICATOR
    );

    lv_obj_remove_flag(
        signalChart,
        LV_OBJ_FLAG_SCROLLABLE
    );

    lv_obj_remove_flag(
        signalChart,
        LV_OBJ_FLAG_CLICKABLE
    );

    lv_chart_set_type(
        signalChart,
        LV_CHART_TYPE_LINE
    );

    lv_chart_set_point_count(
        signalChart,
        HISTORY_SIZE
    );

    // LVGL 9.3.0 axis API.
    lv_chart_set_axis_range(
        signalChart,
        LV_CHART_AXIS_PRIMARY_Y,
        0,
        100
    );

    lv_chart_set_div_line_count(
        signalChart,
        3,
        6
    );

    lv_chart_set_update_mode(
        signalChart,
        LV_CHART_UPDATE_MODE_SHIFT
    );

    signalSeries = lv_chart_add_series(
        signalChart,
        lv_color_hex(UI_CHART),
        LV_CHART_AXIS_PRIMARY_Y
    );

    if (signalSeries == nullptr)
    {
        Serial.println(
            "[FAIL] Chart series allocation"
        );

        while (true)
        {
            delay(1000);
        }
    }

    lv_chart_set_all_values(
        signalChart,
        signalSeries,
        LV_CHART_POINT_NONE
    );

    lv_chart_refresh(signalChart);

    // Static axis labels.
    createLabel(
        screen, "100", 5, 118, UI_MUTED
    );

    createLabel(
        screen, "50", 13, 150, UI_MUTED
    );

    createLabel(
        screen, "0", 22, 182, UI_MUTED
    );

    Serial.println("[PASS] Signal chart created");
    Serial.println("[PASS] Chart history: 60 points");
}

// ========================================
// 20. CREATE TELEMETRY INTERFACE
// ========================================

void createInterface()
{
    lv_obj_t* screen = lv_screen_active();

    lv_obj_set_style_bg_color(
        screen,
        lv_color_hex(UI_BG),
        0
    );

    lv_obj_set_style_bg_opa(
        screen,
        LV_OPA_COVER,
        0
    );

    lv_obj_set_style_pad_all(screen, 0, 0);

    lv_obj_remove_flag(
        screen,
        LV_OBJ_FLAG_SCROLLABLE
    );

    // Header
    createLabel(
        screen,
        "CELLULAR TELEMETRY",
        10, 6,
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
        -10, 6
    );

    // Current signal gauge
    createSignalGauge(screen);

    createLabel(
        screen,
        "SIGNAL QUALITY",
        105, 32,
        UI_MUTED
    );

    signalStatusLabel = createLabel(
        screen,
        "WAITING DATA",
        105, 54,
        UI_MUTED
    );

    sampleLabel = createLabel(
        screen,
        "Samples: 0",
        105, 76,
        UI_MUTED
    );

    // Rolling signal history
    createLabel(
        screen,
        "SIGNAL HISTORY",
        10, 103,
        UI_TEXT
    );

    createSignalChart(screen);

    // Pause / resume button
    lv_obj_t* pauseButton = createButton(
        screen,
        10, 204,
        145, 30,
        UI_PRIMARY
    );

    pauseButtonLabel =
        lv_label_create(pauseButton);

    lv_label_set_text(
        pauseButtonLabel,
        "PAUSE"
    );

    lv_obj_center(pauseButtonLabel);

    lv_obj_add_event_cb(
        pauseButton,
        pauseButtonEvent,
        LV_EVENT_CLICKED,
        nullptr
    );

    // Reset button
    lv_obj_t* resetButton = createButton(
        screen,
        165, 204,
        145, 30,
        UI_TRACK
    );

    lv_obj_t* resetLabel =
        lv_label_create(resetButton);

    lv_label_set_text(
        resetLabel,
        "RESET"
    );

    lv_obj_center(resetLabel);

    lv_obj_add_event_cb(
        resetButton,
        resetButtonEvent,
        LV_EVENT_CLICKED,
        nullptr
    );

    updateDashboard();

    Serial.println("[PASS] Pause/resume registered");
    Serial.println("[PASS] Reset registered");
    Serial.println("[PASS] Telemetry interface created");
}

// ========================================
// 21. SYSTEM AND MEMORY DIAGNOSTICS
// ========================================

void reportStatus()
{
    Serial.printf(
        "[STATUS] Flushes: %lu "
        "| Pixels: %lu "
        "| Last flush: %lu us "
        "| Touch OK: %lu "
        "| Failed: %lu "
        "| Invalid: %lu "
        "| Heap: %u B "
        "| Min heap: %u B "
        "| Largest: %u B\n",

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

    Serial.printf(
        "[APP] Running: %s "
        "| Samples: %lu "
        "| History: %lu/%lu "
        "| Has sample: %s "
        "| Signal: %d%% "
        "| Pause: %lu "
        "| Resume: %lu "
        "| Reset: %lu\n",

        telemetry.running ? "YES" : "NO",
        (unsigned long)telemetry.totalSamples,
        (unsigned long)telemetry.historyCount,
        (unsigned long)HISTORY_SIZE,
        telemetry.hasSample ? "YES" : "NO",
        (int)telemetry.signalQuality,
        (unsigned long)pauseEvents,
        (unsigned long)resumeEvents,
        (unsigned long)resetEvents
    );

    // Inspect LVGL's internal memory allocator.
    lv_mem_monitor_t monitor = {};

    lv_mem_monitor(&monitor);

    Serial.printf(
        "[LVGL MEM] Total: %u B "
        "| Free: %u B "
        "| Largest: %u B "
        "| Used: %u%% "
        "| Fragmentation: %u%% "
        "| Peak used: %u B\n",

        (unsigned)monitor.total_size,
        (unsigned)monitor.free_size,
        (unsigned)monitor.free_biggest_size,
        (unsigned)monitor.used_pct,
        (unsigned)monitor.frag_pct,
        (unsigned)monitor.max_used
    );
}

// ========================================
// 22. SYSTEM INITIALIZATION
// ========================================

void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n================================");
    Serial.println(" LVGL DATA VISUALIZATION");
    Serial.println(" Experiment 14");
    Serial.println(" Phase 06");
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

    // Initialize physical TFT.
    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    Serial.println("[PASS] TFT initialization");

    // Initialize CST820 touchscreen.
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

    // Initialize LVGL.
    lv_init();

    lv_tick_set_cb(lvglTick);

    Serial.println("[PASS] LVGL initialized");

    // Register physical display.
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

    // Register touch input.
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

    // Construct GUI.
    createInterface();

    // Start periodic simulated telemetry.
    telemetryTimer = lv_timer_create(
        telemetryCallback,
        SAMPLE_INTERVAL_MS,
        nullptr
    );

    if (telemetryTimer == nullptr)
    {
        Serial.println(
            "[FAIL] Telemetry timer allocation"
        );

        while (true)
        {
            delay(1000);
        }
    }

    Serial.printf(
        "[PASS] Telemetry timer: %lu ms\n",
        (unsigned long)SAMPLE_INTERVAL_MS
    );

    Serial.printf(
        "Heap after initialization: %u B\n",
        (unsigned)ESP.getFreeHeap()
    );

    Serial.println("\n[LVGL SYSTEM READY]");

    lastReport = millis();
}

// ========================================
// 23. MAIN APPLICATION LOOP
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
