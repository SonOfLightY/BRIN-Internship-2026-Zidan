#include <Arduino.h>
#include <lvgl.h>
#include <cstring>

#include "app.hpp"
#include "ui.hpp"
#include "hardware.hpp"
#include "config.hpp"

// ----------------------------------------
// Design system
// ----------------------------------------

constexpr uint32_t BG      = 0x0F172A;
constexpr uint32_t CARD    = 0x1E293B;
constexpr uint32_t PRIMARY = 0x2563EB;
constexpr uint32_t GREEN   = 0x22C55E;
constexpr uint32_t AMBER   = 0xF59E0B;
constexpr uint32_t RED     = 0xEF4444;
constexpr uint32_t TEXT    = 0xF8FAFC;
constexpr uint32_t MUTED   = 0x94A3B8;
constexpr uint32_t TRACK   = 0x475569;
constexpr uint32_t CYAN    = 0x38BDF8;

enum Page : uint8_t
{
    HOME, DATA, DIAG, SET, PAGE_COUNT
};

static Page activePage = HOME;

static Page targets[] = {
    HOME, DATA, DIAG, SET
};

static const char* names[] = {
    "HOME", "DATA", "DIAG", "SET"
};

static lv_obj_t* screens[PAGE_COUNT] = {};

static uint32_t navCount = 0;
static uint32_t lastRevision = 0;
static uint32_t lastDiag = 0;

// Home widgets
static lv_obj_t* modemLabel;
static lv_obj_t* networkLabel;
static lv_obj_t* gprsLabel;
static lv_obj_t* mqttLabel;
static lv_obj_t* homeStatus;
static lv_obj_t* homeSamples;

// Telemetry widgets
static lv_obj_t* gauge;
static lv_obj_t* gaugeValue;
static lv_obj_t* rssiLabel;
static lv_obj_t* csqLabel;
static lv_obj_t* dataStatus;
static lv_obj_t* historyLabel;
static lv_obj_t* chart;
static lv_chart_series_t* series;

// Diagnostics widgets
static lv_obj_t* diagHeap;
static lv_obj_t* diagPool;
static lv_obj_t* diagTouch;
static lv_obj_t* diagUptime;
static lv_obj_t* diagFrag;
static lv_obj_t* diagUART;

// Settings widgets
static lv_obj_t* powerSwitch;
static lv_obj_t* samplingSwitch;
static lv_obj_t* settingsStatus;

// ----------------------------------------
// Reusable components
// ----------------------------------------

static lv_obj_t* label(
    lv_obj_t* parent, const char* text,
    int x, int y, uint32_t color)
{
    lv_obj_t* obj = lv_label_create(parent);

    lv_label_set_text(obj, text);
    lv_obj_set_pos(obj, x, y);

    lv_obj_set_style_text_color(
        obj, lv_color_hex(color), 0
    );

    return obj;
}

static void setText(
    lv_obj_t* obj, const char* text)
{
    if (std::strcmp(
        lv_label_get_text(obj), text) != 0)
    {
        lv_label_set_text(obj, text);
    }
}

static void setLabel(
    lv_obj_t* obj,
    const char* text,
    uint32_t color)
{
    setText(obj, text);

    lv_obj_set_style_text_color(
        obj, lv_color_hex(color), 0
    );
}

static lv_obj_t* panel(
    lv_obj_t* parent, int x, int y,
    int w, int h, uint32_t color)
{
    lv_obj_t* obj = lv_obj_create(parent);

    lv_obj_remove_style_all(obj);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_pos(obj, x, y);

    lv_obj_set_style_bg_color(
        obj, lv_color_hex(color), 0
    );

    lv_obj_set_style_bg_opa(
        obj, LV_OPA_COVER, 0
    );

    lv_obj_set_style_radius(obj, 7, 0);
    lv_obj_set_style_pad_all(obj, 0, 0);

    lv_obj_remove_flag(
        obj, LV_OBJ_FLAG_SCROLLABLE
    );

    lv_obj_remove_flag(
        obj, LV_OBJ_FLAG_CLICKABLE
    );

    return obj;
}

static lv_obj_t* button(
    lv_obj_t* parent, const char* text,
    int x, int y, int w, int h,
    uint32_t color)
{
    lv_obj_t* obj = lv_button_create(parent);

    lv_obj_remove_style_all(obj);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_pos(obj, x, y);

    lv_obj_set_style_bg_color(
        obj, lv_color_hex(color), 0
    );

    lv_obj_set_style_bg_opa(
        obj, LV_OPA_COVER, 0
    );

    lv_obj_set_style_radius(obj, 6, 0);

    lv_obj_set_style_bg_opa(
        obj, LV_OPA_70,
        static_cast<lv_style_selector_t>(
            LV_PART_MAIN
        ) |
        static_cast<lv_style_selector_t>(
            LV_STATE_PRESSED
        )
    );

    lv_obj_t* textObj =
        label(obj, text, 0, 0, TEXT);

    lv_obj_center(textObj);

    return obj;
}

static lv_obj_t* valueCard(
    lv_obj_t* parent,
    const char* title,
    int x, int y)
{
    lv_obj_t* obj = panel(
        parent, x, y, 145, 60, CARD
    );

    label(obj, title, 9, 7, MUTED);

    return label(
        obj, "--", 9, 31, TEXT
    );
}

static lv_obj_t* toggle(
    lv_obj_t* parent, int x, int y)
{
    lv_obj_t* obj = lv_switch_create(parent);

    lv_obj_set_size(obj, 52, 26);
    lv_obj_set_pos(obj, x, y);

    lv_obj_set_style_bg_color(
        obj, lv_color_hex(TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        obj, lv_color_hex(GREEN),

        static_cast<lv_style_selector_t>(
            LV_PART_INDICATOR
        ) |
        static_cast<lv_style_selector_t>(
            LV_STATE_CHECKED
        )
    );

    lv_obj_set_style_bg_color(
        obj, lv_color_hex(TEXT),
        LV_PART_KNOB
    );

    return obj;
}

static void syncToggle(
    lv_obj_t* obj, bool enabled)
{
    if (enabled)
        lv_obj_add_state(obj, LV_STATE_CHECKED);
    else
        lv_obj_remove_state(obj, LV_STATE_CHECKED);
}

// ----------------------------------------
// Screen updates
// ----------------------------------------

static uint32_t signalColor(int value)
{
    if (value < 0)
        return MUTED;

    if (value >= 60)
        return GREEN;

    if (value >= 30)
        return AMBER;

    return RED;
}

static void updateHome()
{
    const auto& s = gatewayState();

    const bool ready =
        s.modemPower && s.hasSample &&
        s.stage != Stage::BOOTING;

    setLabel(
        modemLabel,
        !s.modemPower ? "OFF" :
        ready ? "READY" : "BOOTING",
        ready ? GREEN :
        s.modemPower ? AMBER : MUTED
    );

    setLabel(
        networkLabel,
        networkRegistered() ? "REGISTERED" :
        !s.modemPower ? "OFFLINE" :
        s.stage == Stage::BOOTING ?
        "WAITING" : "SEARCHING",
        networkRegistered() ? GREEN : AMBER
    );

    setLabel(
        gprsLabel,
        gprsConnected() ?
        "CONNECTED" : "OFFLINE",
        gprsConnected() ? GREEN : MUTED
    );

    setLabel(
        mqttLabel,
        mqttConnected() ?
        "CONNECTED" : "OFFLINE",
        mqttConnected() ? GREEN :
        s.stage == Stage::MQTT_DOWN ?
        RED : MUTED
    );

    setLabel(
        homeStatus,
        !s.modemPower ? "MODEM OFF" :
        !s.samplingEnabled ?
        "PAUSED | LAST DATA" : stageName(),
        !s.modemPower ? MUTED :
        !s.samplingEnabled ? AMBER :
        mqttConnected() ? GREEN : AMBER
    );

    lv_label_set_text_fmt(
        homeSamples,
        "Samples: %lu | History: %lu/60",
        (unsigned long)s.totalSamples,
        (unsigned long)s.historyCount
    );
}

static void updateData()
{
    const auto& s = gatewayState();

    int value = signalPercent();
    uint32_t color = signalColor(value);

    lv_arc_set_value(
        gauge, value < 0 ? 0 : value
    );

    lv_obj_set_style_arc_color(
        gauge, lv_color_hex(color),
        LV_PART_INDICATOR
    );

    if (signalValid())
    {
        lv_label_set_text_fmt(
            gaugeValue, "%d%%", value
        );

        lv_label_set_text_fmt(
            csqLabel, "CSQ: %u / 31",
            (unsigned)s.csq
        );

        // Nominal approximation for
        // intermediate CSQ values.
        // Endpoints are not exact readings.

        if (s.csq == 0)
            setText(rssiLabel, "RSSI: LOW LIMIT");

        else if (s.csq == 31)
            setText(rssiLabel, "RSSI: HIGH LIMIT");

        else
            lv_label_set_text_fmt(
                rssiLabel, "RSSI: ~%d dBm",
                -113 + 2 * (int)s.csq
            );
    }
    else
    {
        setText(gaugeValue, "N/A");
        setText(rssiLabel, "RSSI: N/A");
        setText(csqLabel, "CSQ: N/A (99)");
    }

    lv_obj_set_style_text_color(
        gaugeValue, lv_color_hex(color), 0
    );

    lv_obj_set_style_text_color(
        rssiLabel, lv_color_hex(color), 0
    );

    lv_obj_center(gaugeValue);

    setLabel(
        dataStatus,
        !s.modemPower ? "MODEM OFF" :
        !s.samplingEnabled ? "PAUSED" :
        !signalValid() ? "SIGNAL UNKNOWN" :
        value >= 60 ? "GOOD SIGNAL" :
        value >= 30 ? "FAIR SIGNAL" :
        "WEAK SIGNAL",

        !s.modemPower ? MUTED :
        !s.samplingEnabled ? AMBER : color
    );

    lv_label_set_text_fmt(
        historyLabel,
        "SIGNAL HISTORY: %lu/60",
        (unsigned long)s.historyCount
    );

    // Copy application-owned history into
    // the chart only when DATA is visible.

    int32_t* points =
        lv_chart_get_series_y_array(
            chart, series
        );

    if (points == nullptr)
        fatalError("Chart data array");

    for (uint32_t i = 0; i < HISTORY_SIZE; i++)
    {
        points[i] =
            s.history[i] < 0
            ? LV_CHART_POINT_NONE
            : s.history[i];
    }

    lv_chart_refresh(chart);
}

static void updateDiag()
{
    const auto hw = hardwareDiagnostics();

    lv_mem_monitor_t mem = {};
    lv_mem_monitor(&mem);

    lv_label_set_text_fmt(
        diagHeap, "%u B",
        (unsigned)ESP.getFreeHeap()
    );

    lv_label_set_text_fmt(
        diagPool, "%u B",
        (unsigned)mem.free_size
    );

    lv_label_set_text_fmt(
        diagTouch, "%lu",
        (unsigned long)(
            hw.touchReadFailed +
            hw.invalidCoordinates
        )
    );

    lv_label_set_text_fmt(
        diagUptime, "%lu s",
        (unsigned long)(millis() / 1000)
    );

    lv_label_set_text_fmt(
        diagFrag, "%u%%",
        (unsigned)mem.frag_pct
    );

    setText(diagUART, "NOT CONNECTED");
}

static void updateSettings()
{
    const auto& s = gatewayState();

    syncToggle(powerSwitch, s.modemPower);
    syncToggle(samplingSwitch, s.samplingEnabled);

    setLabel(
        settingsStatus,
        !s.modemPower ? "Modem OFF - simulation" :
        !s.samplingEnabled ? "Sampling paused" :
        "Simulation running",
        isSamplingActive() ? GREEN : AMBER
    );
}

static void refreshPage()
{
    switch (activePage)
    {
        case HOME: updateHome(); break;
        case DATA: updateData(); break;
        case DIAG: updateDiag(); break;
        case SET:  updateSettings(); break;
        default: break;
    }
}

// ----------------------------------------
// Navigation
// ----------------------------------------

const char* activePageName()
{
    return names[activePage];
}

uint32_t navigationCount()
{
    return navCount;
}

static void navigate(lv_event_t* event)
{
    Page* page = static_cast<Page*>(
        lv_event_get_user_data(event)
    );

    if (!page || *page == activePage ||
        *page >= PAGE_COUNT)
        return;

    const char* previous = activePageName();

    activePage = *page;
    navCount++;

    refreshPage();

    lv_screen_load(screens[activePage]);

    lastRevision = gatewayState().revision;
    lastDiag = millis();

    Serial.printf(
        "[NAV] Event: %lu | %s -> %s "
        "| Samples: %lu\n",
        (unsigned long)navCount,
        previous, activePageName(),
        (unsigned long)gatewayState().totalSamples
    );
}

static void configureScreen(
    lv_obj_t* screen,
    const char* title,
    Page page)
{
    lv_obj_set_style_bg_color(
        screen, lv_color_hex(BG), 0
    );

    lv_obj_set_style_bg_opa(
        screen, LV_OPA_COVER, 0
    );

    lv_obj_set_style_pad_all(screen, 0, 0);

    lv_obj_remove_flag(
        screen, LV_OBJ_FLAG_SCROLLABLE
    );

    label(screen, title, 10, 6, TEXT);

    lv_obj_t* sim =
        label(screen, "SIM", 0, 0, AMBER);

    lv_obj_align(
        sim, LV_ALIGN_TOP_RIGHT, -10, 6
    );

    for (uint8_t i = 0; i < PAGE_COUNT; i++)
    {
        lv_obj_t* nav = button(
            screen, names[i],
            10 + i * 76, 204, 72, 30,
            i == page ? PRIMARY : CARD
        );

        lv_obj_add_event_cb(
            nav, navigate,
            LV_EVENT_CLICKED,
            &targets[i]
        );
    }
}

// ----------------------------------------
// HOME screen
// ----------------------------------------

static void createHome()
{
    lv_obj_t* screen = screens[HOME];

    configureScreen(
        screen, "CELLULAR GATEWAY", HOME
    );

    modemLabel = valueCard(
        screen, "SIM800L", 10, 32
    );

    networkLabel = valueCard(
        screen, "GSM NETWORK", 165, 32
    );

    gprsLabel = valueCard(
        screen, "GPRS", 10, 100
    );

    mqttLabel = valueCard(
        screen, "MQTT", 165, 100
    );

    homeStatus = label(
        screen, "--", 10, 168, AMBER
    );

    homeSamples = label(
        screen, "Samples: 0", 10, 185, MUTED
    );
}

// ----------------------------------------
// DATA screen
// ----------------------------------------

static void createData()
{
    lv_obj_t* screen = screens[DATA];

    configureScreen(
        screen, "SIGNAL TELEMETRY", DATA
    );

    gauge = lv_arc_create(screen);

    lv_obj_remove_style_all(gauge);

    lv_obj_set_size(gauge, 76, 76);
    lv_obj_set_pos(gauge, 15, 27);

    lv_arc_set_rotation(gauge, 135);
    lv_arc_set_bg_angles(gauge, 0, 270);
    lv_arc_set_range(gauge, 0, 100);
    lv_arc_set_value(gauge, 0);

    lv_obj_set_style_arc_width(
        gauge, 8, LV_PART_MAIN
    );

    lv_obj_set_style_arc_color(
        gauge, lv_color_hex(TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_arc_opa(
        gauge, LV_OPA_COVER, LV_PART_MAIN
    );

    lv_obj_set_style_arc_width(
        gauge, 8, LV_PART_INDICATOR
    );

    lv_obj_set_style_arc_color(
        gauge, lv_color_hex(GREEN),
        LV_PART_INDICATOR
    );

    lv_obj_set_style_arc_opa(
        gauge, LV_OPA_COVER,
        LV_PART_INDICATOR
    );

    lv_obj_set_style_arc_rounded(
        gauge, true, LV_PART_MAIN
    );

    lv_obj_set_style_arc_rounded(
        gauge, true, LV_PART_INDICATOR
    );

    lv_obj_remove_flag(
        gauge, LV_OBJ_FLAG_CLICKABLE
    );

    lv_obj_remove_flag(
        gauge, LV_OBJ_FLAG_SCROLLABLE
    );

    gaugeValue = label(
        gauge, "N/A", 0, 0, MUTED
    );

    lv_obj_center(gaugeValue);

    rssiLabel = label(
        screen, "RSSI: N/A", 105, 32, TEXT
    );

    csqLabel = label(
        screen, "CSQ: N/A", 105, 54, MUTED
    );

    dataStatus = label(
        screen, "--", 105, 76, MUTED
    );

    historyLabel = label(
        screen, "SIGNAL HISTORY: 0/60",
        10, 103, TEXT
    );

    chart = lv_chart_create(screen);

    lv_obj_remove_style_all(chart);

    lv_obj_set_size(chart, 272, 68);
    lv_obj_set_pos(chart, 38, 124);

    lv_obj_set_style_bg_color(
        chart, lv_color_hex(CARD), 0
    );

    lv_obj_set_style_bg_opa(
        chart, LV_OPA_COVER, 0
    );

    lv_obj_set_style_pad_all(chart, 1, 0);

    lv_obj_set_style_line_color(
        chart, lv_color_hex(TRACK), 0
    );

    lv_obj_set_style_line_width(chart, 1, 0);

    lv_obj_set_style_line_opa(
        chart, LV_OPA_COVER, 0
    );

    lv_obj_set_style_line_width(
        chart, 2, LV_PART_ITEMS
    );

    lv_obj_set_style_width(
        chart, 0, LV_PART_INDICATOR
    );

    lv_obj_set_style_height(
        chart, 0, LV_PART_INDICATOR
    );

    lv_obj_remove_flag(
        chart, LV_OBJ_FLAG_CLICKABLE
    );

    lv_obj_remove_flag(
        chart, LV_OBJ_FLAG_SCROLLABLE
    );

    lv_chart_set_type(
        chart, LV_CHART_TYPE_LINE
    );

    lv_chart_set_point_count(
        chart, HISTORY_SIZE
    );

    lv_chart_set_axis_range(
        chart, LV_CHART_AXIS_PRIMARY_Y,
        0, 100
    );

    lv_chart_set_div_line_count(
        chart, 3, 6
    );

    series = lv_chart_add_series(
        chart, lv_color_hex(CYAN),
        LV_CHART_AXIS_PRIMARY_Y
    );

    if (!series)
        fatalError("Chart series allocation");

    lv_chart_set_all_values(
        chart, series, LV_CHART_POINT_NONE
    );

    label(screen, "100", 5, 118, MUTED);
    label(screen, "50", 13, 150, MUTED);
    label(screen, "0", 22, 182, MUTED);
}

// ----------------------------------------
// DIAG screen
// ----------------------------------------

static lv_obj_t* diagnosticRow(
    lv_obj_t* screen,
    const char* title,
    int y)
{
    lv_obj_t* row = panel(
        screen, 10, y, 300, 25, CARD
    );

    label(row, title, 8, 4, MUTED);

    lv_obj_t* result =
        label(row, "--", 0, 0, CYAN);

    lv_obj_align(
        result, LV_ALIGN_RIGHT_MID,
        -8, 0
    );

    return result;
}

static void createDiag()
{
    lv_obj_t* screen = screens[DIAG];

    configureScreen(
        screen, "GATEWAY DIAGNOSTICS", DIAG
    );

    diagUART = diagnosticRow(
        screen, "UART", 29
    );

    diagHeap = diagnosticRow(
        screen, "ESP32 heap", 58
    );

    diagPool = diagnosticRow(
        screen, "LVGL pool free", 87
    );

    diagTouch = diagnosticRow(
        screen, "Touch errors", 116
    );

    diagUptime = diagnosticRow(
        screen, "Uptime", 145
    );

    diagFrag = diagnosticRow(
        screen, "Fragmentation", 174
    );
}

// ----------------------------------------
// SETTINGS callbacks
// ----------------------------------------

static void powerChanged(lv_event_t* event)
{
    (void)event;

    bool enabled = lv_obj_has_state(
        powerSwitch, LV_STATE_CHECKED
    );

    setModemPower(enabled, millis());

    Serial.printf(
        "[POWER] State: %s | Event: %lu\n",
        enabled ? "ON" : "OFF",
        (unsigned long)gatewayState().powerEvents
    );
}

static void samplingChanged(lv_event_t* event)
{
    (void)event;

    bool enabled = lv_obj_has_state(
        samplingSwitch, LV_STATE_CHECKED
    );

    setSamplingEnabled(enabled, millis());

    Serial.printf(
        "[SAMPLING] Requested: %s "
        "| Effective: %s | Event: %lu\n",
        enabled ? "ON" : "OFF",
        isSamplingActive() ?
        "RUNNING" : "PAUSED",
        (unsigned long)gatewayState().samplingEvents
    );
}

static void resetClicked(lv_event_t* event)
{
    (void)event;

    resetHistory();

    Serial.printf(
        "[RESET] History: 0/60 | Event: %lu\n",
        (unsigned long)gatewayState().resetEvents
    );
}

static void createSettings()
{
    lv_obj_t* screen = screens[SET];

    configureScreen(
        screen, "GATEWAY SETTINGS", SET
    );

    lv_obj_t* powerCard = panel(
        screen, 10, 32, 300, 46, CARD
    );

    label(
        powerCard, "Modem power (SIM)",
        10, 14, TEXT
    );

    powerSwitch = toggle(
        powerCard, 235, 10
    );

    lv_obj_t* sampleCard = panel(
        screen, 10, 86, 300, 46, CARD
    );

    label(
        sampleCard, "Telemetry sampling",
        10, 14, TEXT
    );

    samplingSwitch = toggle(
        sampleCard, 235, 10
    );

    lv_obj_t* reset = button(
        screen, "RESET HISTORY",
        10, 140, 300, 30, TRACK
    );

    settingsStatus = label(
        screen, "--", 10, 180, GREEN
    );

    updateSettings();

    lv_obj_add_event_cb(
        powerSwitch, powerChanged,
        LV_EVENT_VALUE_CHANGED, nullptr
    );

    lv_obj_add_event_cb(
        samplingSwitch, samplingChanged,
        LV_EVENT_VALUE_CHANGED, nullptr
    );

    lv_obj_add_event_cb(
        reset, resetClicked,
        LV_EVENT_CLICKED, nullptr
    );
}

// ----------------------------------------
// Public UI interface
// ----------------------------------------

void initializeUI()
{
    screens[HOME] = lv_screen_active();

    for (uint8_t i = 1; i < PAGE_COUNT; i++)
    {
        screens[i] = lv_obj_create(nullptr);

        if (!screens[i])
            fatalError("Screen allocation");
    }

    createHome();
    createData();
    createDiag();
    createSettings();

    activePage = HOME;

    updateHome();
    lv_screen_load(screens[HOME]);

    lastRevision = gatewayState().revision;

    Serial.println(
        "[PASS] Four gateway screens created"
    );
}

void uiTick(uint32_t now)
{
    const auto& s = gatewayState();

    if (activePage == DIAG)
    {
        if (now - lastDiag >= 1000)
        {
            lastDiag = now;
            updateDiag();
        }
    }
    else if (s.revision != lastRevision)
    {
        if (activePage != SET)
            refreshPage();

        else
        {
            // Update settings only if the
            // visible status actually changed.
            const char* expected =
                !s.modemPower ?
                "Modem OFF - simulation" :
                !s.samplingEnabled ?
                "Sampling paused" :
                "Simulation running";

            if (std::strcmp(
                lv_label_get_text(settingsStatus),
                expected) != 0)
            {
                updateSettings();
            }
        }
    }

    lastRevision = s.revision;
}
