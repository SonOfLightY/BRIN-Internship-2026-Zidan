#include <Arduino.h>
#include <lvgl.h>

#include "config.hpp"
#include "hardware.hpp"
#include "app.hpp"
#include "ui.hpp"

// Read-only reference to application state.
static const GatewayState& gateway = gatewayState();

static uint32_t navigationEvents = 0;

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

enum Page : uint8_t
{
    PAGE_HOME = 0,
    PAGE_DATA = 1,
    PAGE_DIAG = 2,
    PAGE_SETTINGS = 3,
    PAGE_COUNT = 4
};

static Page activePage = PAGE_HOME;

static const char* pageNames[] = {
    "HOME",
    "DATA",
    "DIAG",
    "SET"
};

static Page navigationTargets[] = {
    PAGE_HOME,
    PAGE_DATA,
    PAGE_DIAG,
    PAGE_SETTINGS
};

static lv_obj_t* screens[PAGE_COUNT] = {};

static uint32_t pageVisits[PAGE_COUNT] = {
    1, 0, 0, 0
};

// Home screen
static lv_obj_t* homePower = nullptr;
static lv_obj_t* homeSignal = nullptr;
static lv_obj_t* homeNetwork = nullptr;
static lv_obj_t* homeSampling = nullptr;
static lv_obj_t* homeSamples = nullptr;

// Telemetry screen
static lv_obj_t* signalArc = nullptr;
static lv_obj_t* signalValueLabel = nullptr;
static lv_obj_t* telemetryStatus = nullptr;
static lv_obj_t* telemetrySamples = nullptr;

static lv_obj_t* signalChart = nullptr;
static lv_chart_series_t* signalSeries = nullptr;

// Diagnostics screen
static lv_obj_t* diagHeap = nullptr;
static lv_obj_t* diagPool = nullptr;
static lv_obj_t* diagTouch = nullptr;
static lv_obj_t* diagUptime = nullptr;
static lv_obj_t* diagFragmentation = nullptr;
static lv_obj_t* diagNavigation = nullptr;

// Settings screen
static lv_obj_t* powerSwitch = nullptr;
static lv_obj_t* samplingSwitch = nullptr;
static lv_obj_t* settingsStatus = nullptr;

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

void setLabel(
    lv_obj_t* label,
    const char* text,
    uint32_t color
)
{
    lv_label_set_text(label, text);

    lv_obj_set_style_text_color(
        label, lv_color_hex(color), 0
    );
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

    lv_obj_set_size(card, width, height);
    lv_obj_set_pos(card, x, y);

    lv_obj_set_style_bg_color(
        card, lv_color_hex(UI_CARD), 0
    );

    lv_obj_set_style_bg_opa(
        card, LV_OPA_COVER, 0
    );

    lv_obj_set_style_radius(card, 8, 0);
    lv_obj_set_style_pad_all(card, 0, 0);

    lv_obj_remove_flag(
        card, LV_OBJ_FLAG_SCROLLABLE
    );

    lv_obj_remove_flag(
        card, LV_OBJ_FLAG_CLICKABLE
    );

    return card;
}

lv_obj_t* createButton(
    lv_obj_t* parent,
    const char* text,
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
        button, lv_color_hex(color), 0
    );

    lv_obj_set_style_bg_opa(
        button, LV_OPA_COVER, 0
    );

    lv_obj_set_style_radius(button, 6, 0);

    lv_obj_set_style_text_color(
        button, lv_color_hex(UI_TEXT), 0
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

    lv_obj_t* label = lv_label_create(button);

    lv_label_set_text(label, text);
    lv_obj_center(label);

    return button;
}

lv_obj_t* createValueCard(
    lv_obj_t* parent,
    const char* title,
    int32_t x,
    int32_t y
)
{
    lv_obj_t* card = createCard(
        parent, x, y, 145, 65
    );

    createLabel(
        card, title, 10, 8, UI_MUTED
    );

    return createLabel(
        card, "--", 10, 34, UI_TEXT
    );
}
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

void updateHome()
{
    setLabel(
        homePower,
        gateway.modemPower ? "ON" : "OFF",
        gateway.modemPower
            ? UI_SUCCESS
            : UI_MUTED
    );

    if (!gateway.modemPower ||
        !gateway.hasSample)
    {
        setLabel(
            homeSignal, "N/A", UI_MUTED
        );

        setLabel(
            homeNetwork,
            gateway.modemPower
                ? "WAITING"
                : "OFFLINE",
            UI_MUTED
        );
    }
    else
    {
        uint32_t color = getSignalColor(
            gateway.signalQuality
        );

        lv_label_set_text_fmt(
            homeSignal,
            "%d%%",
            (int)gateway.signalQuality
        );

        lv_obj_set_style_text_color(
            homeSignal,
            lv_color_hex(color),
            0
        );

        setLabel(
            homeNetwork,
            gateway.signalQuality > 0
                ? "SIGNAL OK"
                : "NO SIGNAL",
            color
        );
    }

    setLabel(
        homeSampling,
        isSamplingActive()
            ? "RUNNING"
            : "PAUSED",
        isSamplingActive()
            ? UI_CHART
            : UI_WARNING
    );

    lv_label_set_text_fmt(
        homeSamples,
        "Samples: %lu | History: %lu/60",
        (unsigned long)gateway.totalSamples,
        (unsigned long)gateway.historyCount
    );
}

void updateTelemetry()
{
    lv_label_set_text_fmt(
        telemetrySamples,
        "Samples: %lu",
        (unsigned long)gateway.totalSamples
    );

    if (!gateway.modemPower ||
        !gateway.hasSample)
    {
        lv_arc_set_value(signalArc, 0);

        setLabel(
            signalValueLabel,
            "N/A",
            UI_MUTED
        );

        setLabel(
            telemetryStatus,
            !gateway.modemPower
                ? "MODEM OFF"
                : gateway.samplingEnabled
                    ? "WAITING DATA"
                    : "PAUSED",
            UI_MUTED
        );
    }
    else
    {
        uint32_t color = getSignalColor(
            gateway.signalQuality
        );

        lv_arc_set_value(
            signalArc,
            gateway.signalQuality
        );

        lv_obj_set_style_arc_color(
            signalArc,
            lv_color_hex(color),
            LV_PART_INDICATOR
        );

        lv_label_set_text_fmt(
            signalValueLabel,
            "%d%%",
            (int)gateway.signalQuality
        );

        lv_obj_set_style_text_color(
            signalValueLabel,
            lv_color_hex(color),
            0
        );

        setLabel(
            telemetryStatus,
            gateway.samplingEnabled
                ? getSignalStatus(
                    gateway.signalQuality
                  )
                : "PAUSED",
            gateway.samplingEnabled
                ? color
                : UI_WARNING
        );
    }

    lv_obj_center(signalValueLabel);
}
void updateDiagnostics()
{
    const auto hw = hardwareDiagnostics();
    lv_mem_monitor_t monitor = {};

    lv_mem_monitor(&monitor);

    lv_label_set_text_fmt(
        diagHeap,
        "%u B",
        (unsigned)ESP.getFreeHeap()
    );

    lv_label_set_text_fmt(
        diagPool,
        "%u B",
        (unsigned)monitor.free_size
    );

    lv_label_set_text_fmt(
        diagTouch,
        "%lu",
        (unsigned long)(
            hw.touchReadFailed +
            hw.invalidCoordinates
        )
    );

    lv_label_set_text_fmt(
        diagUptime,
        "%lu s",
        (unsigned long)(millis() / 1000)
    );

    lv_label_set_text_fmt(
        diagFragmentation,
        "%u%%",
        (unsigned)monitor.frag_pct
    );

    lv_label_set_text_fmt(
        diagNavigation,
        "%lu",
        (unsigned long)navigationEvents
    );
}

void updateSettings()
{
    if (gateway.modemPower)
    {
        lv_obj_add_state(
            powerSwitch,
            LV_STATE_CHECKED
        );
    }
    else
    {
        lv_obj_remove_state(
            powerSwitch,
            LV_STATE_CHECKED
        );
    }

    if (gateway.samplingEnabled)
    {
        lv_obj_add_state(
            samplingSwitch,
            LV_STATE_CHECKED
        );
    }
    else
    {
        lv_obj_remove_state(
            samplingSwitch,
            LV_STATE_CHECKED
        );
    }

    setLabel(
        settingsStatus,
        !gateway.modemPower
            ? "Sampling blocked: modem OFF"
            : gateway.samplingEnabled
                ? "Sampling active"
                : "Sampling paused",
        isSamplingActive()
            ? UI_SUCCESS
            : UI_WARNING
    );
}

void updateActiveScreen()
{
    switch (activePage)
    {
        case PAGE_HOME:
            updateHome();
            break;

        case PAGE_DATA:
            updateTelemetry();
            break;

        case PAGE_DIAG:
            updateDiagnostics();
            break;

        case PAGE_SETTINGS:
            updateSettings();
            break;

        default:
            break;
    }
}

void navigateTo(Page target)
{
    if (target >= PAGE_COUNT ||
        target == activePage)
    {
        return;
    }

    Page previous = activePage;

    activePage = target;

    navigationEvents++;
    pageVisits[target]++;

    // Synchronize destination before loading.
    updateActiveScreen();

    lv_screen_load(screens[target]);

    Serial.printf(
        "[NAV] Event: %lu | %s -> %s "
        "| Samples: %lu | Visits: %lu\n",

        (unsigned long)navigationEvents,
        pageNames[previous],
        pageNames[target],
        (unsigned long)gateway.totalSamples,
        (unsigned long)pageVisits[target]
    );
}

void navigationEvent(lv_event_t* event)
{
    if (
        lv_event_get_code(event)
        != LV_EVENT_CLICKED
    )
    {
        return;
    }

    Page* target = static_cast<Page*>(
        lv_event_get_user_data(event)
    );

    if (target != nullptr)
        navigateTo(*target);
}

void configureScreen(
    lv_obj_t* screen,
    const char* title,
    Page page
)
{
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

    createLabel(
        screen,
        title,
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

    // Common navigation bar.
    for (uint8_t i = 0; i < PAGE_COUNT; i++)
    {
        lv_obj_t* button = createButton(
            screen,
            pageNames[i],
            10 + i * 76,
            204,
            72,
            30,
            i == page
                ? UI_PRIMARY
                : UI_CARD
        );

        lv_obj_add_event_cb(
            button,
            navigationEvent,
            LV_EVENT_CLICKED,
            &navigationTargets[i]
        );
    }
}

void createHomeScreen()
{
    lv_obj_t* screen = screens[PAGE_HOME];

    configureScreen(
        screen,
        "CELLULAR GATEWAY",
        PAGE_HOME
    );

    homePower = createValueCard(
        screen, "MODEM", 10, 32
    );

    homeSignal = createValueCard(
        screen, "SIGNAL", 165, 32
    );

    homeNetwork = createValueCard(
        screen, "NETWORK", 10, 105
    );

    homeSampling = createValueCard(
        screen, "SAMPLING", 165, 105
    );

    homeSamples = createLabel(
        screen,
        "Samples: 0 | History: 0/60",
        10, 180,
        UI_MUTED
    );

    Serial.println("[PASS] HOME screen created");
}

void createSignalGauge(lv_obj_t* screen)
{
    signalArc = lv_arc_create(screen);

    lv_obj_remove_style_all(signalArc);

    lv_obj_set_size(signalArc, 76, 76);
    lv_obj_set_pos(signalArc, 15, 27);

    lv_arc_set_rotation(signalArc, 135);
    lv_arc_set_bg_angles(signalArc, 0, 270);

    lv_arc_set_range(signalArc, 0, 100);
    lv_arc_set_value(signalArc, 0);

    lv_obj_set_style_arc_width(
        signalArc, 8, LV_PART_MAIN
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
        signalArc, true, LV_PART_MAIN
    );

    lv_obj_set_style_arc_width(
        signalArc, 8, LV_PART_INDICATOR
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
        signalArc, true, LV_PART_INDICATOR
    );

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

    signalValueLabel =
        lv_label_create(signalArc);

    lv_label_set_text(
        signalValueLabel,
        "N/A"
    );

    lv_obj_set_style_text_color(
        signalValueLabel,
        lv_color_hex(UI_MUTED),
        0
    );

    lv_obj_center(signalValueLabel);
}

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

    lv_obj_set_style_pad_all(
        signalChart, 1, LV_PART_MAIN
    );

    lv_obj_set_style_line_color(
        signalChart,
        lv_color_hex(UI_TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_line_width(
        signalChart, 1, LV_PART_MAIN
    );

    lv_obj_set_style_line_opa(
        signalChart,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_line_width(
        signalChart, 2, LV_PART_ITEMS
    );

    lv_obj_set_style_width(
        signalChart, 0, LV_PART_INDICATOR
    );

    lv_obj_set_style_height(
        signalChart, 0, LV_PART_INDICATOR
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

    lv_chart_set_axis_range(
        signalChart,
        LV_CHART_AXIS_PRIMARY_Y,
        0, 100
    );

    lv_chart_set_div_line_count(
        signalChart, 3, 6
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
        fatalError("Chart series allocation");

    lv_chart_set_all_values(
        signalChart,
        signalSeries,
        LV_CHART_POINT_NONE
    );

    lv_chart_refresh(signalChart);

    createLabel(
        screen, "100", 5, 118, UI_MUTED
    );

    createLabel(
        screen, "50", 13, 150, UI_MUTED
    );

    createLabel(
        screen, "0", 22, 182, UI_MUTED
    );
}

void createDataScreen()
{
    lv_obj_t* screen = screens[PAGE_DATA];

    configureScreen(
        screen,
        "SIGNAL TELEMETRY",
        PAGE_DATA
    );

    createSignalGauge(screen);

    createLabel(
        screen,
        "SIGNAL QUALITY",
        105, 32,
        UI_MUTED
    );

    telemetryStatus = createLabel(
        screen,
        "WAITING DATA",
        105, 54,
        UI_MUTED
    );

    telemetrySamples = createLabel(
        screen,
        "Samples: 0",
        105, 76,
        UI_MUTED
    );

    createLabel(
        screen,
        "SIGNAL HISTORY",
        10, 103,
        UI_TEXT
    );

    createSignalChart(screen);

    Serial.println("[PASS] DATA screen created");
}

lv_obj_t* createDiagnosticRow(
    lv_obj_t* screen,
    const char* title,
    int32_t y
)
{
    lv_obj_t* card = createCard(
        screen,
        10, y,
        300, 25
    );

    createLabel(
        card, title, 8, 4, UI_MUTED
    );

    lv_obj_t* value = createLabel(
        card, "--", 0, 0, UI_CHART
    );

    lv_obj_align(
        value,
        LV_ALIGN_RIGHT_MID,
        -8, 0
    );

    return value;
}

void createDiagnosticsScreen()
{
    lv_obj_t* screen = screens[PAGE_DIAG];

    configureScreen(
        screen,
        "SYSTEM DIAGNOSTICS",
        PAGE_DIAG
    );

    diagHeap = createDiagnosticRow(
        screen, "ESP32 heap", 29
    );

    diagPool = createDiagnosticRow(
        screen, "LVGL pool free", 58
    );

    diagTouch = createDiagnosticRow(
        screen, "Touch errors", 87
    );

    diagUptime = createDiagnosticRow(
        screen, "Uptime", 116
    );

    diagFragmentation = createDiagnosticRow(
        screen, "Fragmentation", 145
    );

    diagNavigation = createDiagnosticRow(
        screen, "Navigation events", 174
    );

    Serial.println("[PASS] DIAG screen created");
}

void powerEvent(lv_event_t* event)
{
    if (lv_event_get_code(event)
        != LV_EVENT_VALUE_CHANGED)
        return;

    setModemPower(
        lv_obj_has_state(
            powerSwitch,
            LV_STATE_CHECKED
        )
    );
}

void samplingEvent(lv_event_t* event)
{
    if (lv_event_get_code(event)
        != LV_EVENT_VALUE_CHANGED)
        return;

    setSamplingEnabled(
        lv_obj_has_state(
            samplingSwitch,
            LV_STATE_CHECKED
        )
    );
}

void resetHistoryEvent(lv_event_t* event)
{
    if (lv_event_get_code(event)
        != LV_EVENT_CLICKED)
        return;

    resetHistory();
}


lv_obj_t* createToggle(
    lv_obj_t* parent,
    int32_t x,
    int32_t y
)
{
    lv_obj_t* widget = lv_switch_create(
        parent
    );

    lv_obj_set_size(widget, 52, 26);
    lv_obj_set_pos(widget, x, y);

    lv_obj_set_style_bg_color(
        widget,
        lv_color_hex(UI_TRACK),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        widget,
        lv_color_hex(UI_SUCCESS),

        static_cast<lv_style_selector_t>(
            LV_PART_INDICATOR
        ) |
        static_cast<lv_style_selector_t>(
            LV_STATE_CHECKED
        )
    );

    lv_obj_set_style_bg_color(
        widget,
        lv_color_hex(UI_TEXT),
        LV_PART_KNOB
    );

    return widget;
}

void createSettingsScreen()
{
    lv_obj_t* screen = screens[PAGE_SETTINGS];

    configureScreen(
        screen,
        "GATEWAY SETTINGS",
        PAGE_SETTINGS
    );

    lv_obj_t* powerCard = createCard(
        screen, 10, 32, 300, 46
    );

    createLabel(
        powerCard,
        "Modem power (demo)",
        10, 14,
        UI_TEXT
    );

    powerSwitch = createToggle(
        powerCard, 235, 10
    );

    lv_obj_t* samplingCard = createCard(
        screen, 10, 86, 300, 46
    );

    createLabel(
        samplingCard,
        "Telemetry sampling",
        10, 14,
        UI_TEXT
    );

    samplingSwitch = createToggle(
        samplingCard, 235, 10
    );

    lv_obj_t* resetButton = createButton(
        screen,
        "RESET HISTORY",
        10, 140,
        300, 30,
        UI_TRACK
    );

    settingsStatus = createLabel(
        screen,
        "Sampling active",
        10, 180,
        UI_SUCCESS
    );

    updateSettings();

    lv_obj_add_event_cb(
        powerSwitch,
        powerEvent,
        LV_EVENT_VALUE_CHANGED,
        nullptr
    );

    lv_obj_add_event_cb(
        samplingSwitch,
        samplingEvent,
        LV_EVENT_VALUE_CHANGED,
        nullptr
    );

    lv_obj_add_event_cb(
        resetButton,
        resetHistoryEvent,
        LV_EVENT_CLICKED,
        nullptr
    );

    Serial.println("[PASS] SET screen created");
}

void createScreens()
{
    // Reuse the display's initial screen.
    screens[PAGE_HOME] = lv_screen_active();

    // Allocate remaining screens once.
    for (uint8_t i = 1; i < PAGE_COUNT; i++)
    {
        screens[i] = lv_obj_create(nullptr);

        if (screens[i] == nullptr)
            fatalError("Screen allocation");
    }

    createHomeScreen();
    createDataScreen();
    createDiagnosticsScreen();
    createSettingsScreen();

    activePage = PAGE_HOME;

    updateHome();

    lv_screen_load(screens[PAGE_HOME]);

    Serial.println("[PASS] Four screens initialized");
    Serial.println("[NAV] Initial page: HOME");
}

void diagnosticsCallback(lv_timer_t* timer)
{
    (void)timer;

    if (activePage == PAGE_DIAG)
        updateDiagnostics();
}

void initializeUI()
{
    createScreens();
}

void startDiagnostics()
{
    lv_timer_t* timer = lv_timer_create(
        diagnosticsCallback,
        1000,
        nullptr
    );

    if (timer == nullptr)
        fatalError("Diagnostics timer allocation");

    Serial.println("[PASS] Diagnostics timer: 1000 ms");
}

void refreshActiveScreen()
{
    updateActiveScreen();
}

void refreshTelemetry()
{
    if (activePage == PAGE_HOME)
        updateHome();

    else if (activePage == PAGE_DATA)
        updateTelemetry();
}

void appendSignalSample(int32_t value)
{
    lv_chart_set_next_value(
        signalChart,
        signalSeries,
        value
    );
}

void clearSignalHistory()
{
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
}

const char* activePageName()
{
    return pageNames[activePage];
}

NavigationStats navigationStats()
{
    return {
        navigationEvents,
        {
            pageVisits[PAGE_HOME],
            pageVisits[PAGE_DATA],
            pageVisits[PAGE_DIAG],
            pageVisits[PAGE_SETTINGS]
        }
    };
}
