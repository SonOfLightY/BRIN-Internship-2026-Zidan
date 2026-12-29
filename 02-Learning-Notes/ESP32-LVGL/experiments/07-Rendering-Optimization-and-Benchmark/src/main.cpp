
/*
 * Project : ESP32 LVGL Development
 * Board   : ESP32-2432S024C
 * Phase   : 01.7 - Rendering Optimization
 *
 * Benchmark:
 * 1. Full redraw
 * 2. Partial redraw
 * 3. Dirty-region redraw
 */

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <algorithm>
#include <cmath>

TFT_eSPI tft;

// ========================================
// 1. BENCHMARK CONFIGURATION
// ========================================

constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint16_t SAMPLE_COUNT = 100;
constexpr uint8_t WARMUP_COUNT = 4;
constexpr uint32_t SAMPLE_DELAY_MS = 100;
constexpr uint32_t STABILITY_INTERVAL_MS = 1000;

// ========================================
// 2. COLOR DESIGN SYSTEM
// ========================================

constexpr uint16_t COLOR_BG      = 0x08A5;
constexpr uint16_t COLOR_CARD    = 0x1947;
constexpr uint16_t COLOR_PRIMARY = 0x3C1E;
constexpr uint16_t COLOR_SUCCESS = 0x262B;
constexpr uint16_t COLOR_WARNING = 0xF4E1;
constexpr uint16_t COLOR_ERROR   = 0xEA28;
constexpr uint16_t COLOR_TEXT    = 0xFFDF;
constexpr uint16_t COLOR_MUTED   = 0x9517;
constexpr uint16_t COLOR_BORDER  = 0x32AA;
constexpr uint16_t COLOR_TRACK   = 0x42AD;

// ========================================
// 3. DATA MODELS
// ========================================

enum ModemState
{
    MODEM_ONLINE,
    MODEM_CONNECTING,
    MODEM_OFFLINE
};

enum RenderMode
{
    FULL_REDRAW,
    PARTIAL_REDRAW,
    DIRTY_REDRAW
};

struct ModemData
{
    ModemState state;
    int16_t rssi;
    uint8_t bars;
    uint8_t progress;
    uint32_t uptime;
};

struct BenchmarkResult
{
    double mean;
    double median;
    double stddev;

    uint32_t minimum;
    uint32_t maximum;

    uint32_t heapStart;
    uint32_t heapEnd;
    uint32_t minSampledHeap;
    uint32_t minLargestBlock;
};

uint32_t renderSamples[SAMPLE_COUNT];

BenchmarkResult results[3];

ModemData stabilityPrevious;

uint32_t stabilityIndex = 0;
uint32_t stabilityStart = 0;
uint32_t lastStabilityUpdate = 0;

// ========================================
// 4. HARDWARE INITIALIZATION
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
// 5. DETERMINISTIC DATASET
// ========================================

ModemData generateData(uint32_t index)
{
    uint32_t slot = index / 2;

    ModemData data = {};

    data.state =
        static_cast<ModemState>(
            (slot / 8) % 3
        );

    // Simulated uptime, not real modem uptime
    data.uptime = index;

    switch (data.state)
    {
        case MODEM_ONLINE:

            data.rssi =
                -75 - static_cast<int16_t>(
                    (slot / 2) % 5
                );

            data.bars = 4;
            data.progress = (slot % 11) * 10;

            break;

        case MODEM_CONNECTING:

            data.rssi =
                -91 - static_cast<int16_t>(
                    (slot / 2) % 3
                );

            data.bars = 2;
            data.progress = 0;

            break;

        default:

            data.rssi = 0;
            data.bars = 0;
            data.progress = 0;

            break;
    }

    return data;
}

const char* getModeName(RenderMode mode)
{
    switch (mode)
    {
        case FULL_REDRAW:
            return "FULL";

        case PARTIAL_REDRAW:
            return "PARTIAL";

        default:
            return "DIRTY";
    }
}

const char* getStateName(ModemState state)
{
    switch (state)
    {
        case MODEM_ONLINE:
            return "ONLINE";

        case MODEM_CONNECTING:
            return "CONNECTING";

        default:
            return "OFFLINE";
    }
}

uint16_t getStateColor(ModemState state)
{
    switch (state)
    {
        case MODEM_ONLINE:
            return COLOR_SUCCESS;

        case MODEM_CONNECTING:
            return COLOR_WARNING;

        default:
            return COLOR_ERROR;
    }
}

// ========================================
// 6. SHARED GRAPHICS FUNCTIONS
// ========================================

void drawText(
    const char* text,
    int16_t x,
    int16_t y,
    uint16_t foreground,
    uint16_t background,
    uint8_t font = 1,
    uint8_t datum = TL_DATUM
)
{
    tft.setTextSize(1);
    tft.setTextDatum(datum);
    tft.setTextPadding(0);

    tft.setTextColor(
        foreground,
        background
    );

    tft.drawString(
        text, x, y, font
    );
}

void drawStaticDashboard()
{
    tft.fillScreen(COLOR_BG);

    tft.fillRect(
        0, 0, 320, 34,
        COLOR_CARD
    );

    drawText(
        "CELLULAR GATEWAY",
        12, 3,
        COLOR_TEXT, COLOR_CARD, 2
    );

    drawText(
        "SIM800L | Render Benchmark",
        12, 21,
        COLOR_MUTED, COLOR_CARD
    );

    tft.fillRoundRect(
        10, 44, 146, 82,
        6, COLOR_CARD
    );

    tft.fillRoundRect(
        164, 44, 146, 82,
        6, COLOR_CARD
    );

    tft.fillRoundRect(
        10, 134, 300, 66,
        6, COLOR_CARD
    );

    drawText(
        "SIGNAL STRENGTH",
        20, 52,
        COLOR_MUTED, COLOR_CARD
    );

    drawText(
        "NETWORK STATUS",
        174, 52,
        COLOR_MUTED, COLOR_CARD
    );

    drawText(
        "DATA TRANSMISSION",
        20, 142,
        COLOR_MUTED, COLOR_CARD
    );

    drawText(
        "MQTT",
        20, 181,
        COLOR_MUTED, COLOR_CARD
    );

    tft.drawFastHLine(
        10, 208, 300,
        COLOR_BORDER
    );

    drawText(
        "DEMO MODE",
        250, 220,
        COLOR_WARNING, COLOR_BG
    );
}

// ========================================
// 7. INDEPENDENT DYNAMIC FIELDS
// ========================================

// Field A: Modem state

void drawModemState(const ModemData& data)
{
    uint16_t color =
        getStateColor(data.state);

    tft.fillRect(
        220, 5, 100, 24,
        COLOR_CARD
    );

    if (data.state == MODEM_CONNECTING)
    {
        tft.fillTriangle(
            230, 12,
            225, 21,
            235, 21,
            color
        );
    }
    else if (data.state == MODEM_OFFLINE)
    {
        tft.drawCircle(
            230, 17, 5, color
        );

        tft.drawLine(
            227, 14,
            233, 20,
            color
        );
    }
    else
    {
        tft.fillCircle(
            230, 17, 4, color
        );
    }

    drawText(
        getStateName(data.state),
        240, 13,
        color, COLOR_CARD
    );
}

// Field B: Signal strength

void drawSignal(const ModemData& data)
{
    tft.fillRect(
        18, 67, 130, 48,
        COLOR_CARD
    );

    uint16_t color =
        getStateColor(data.state);

    for (uint8_t i = 0; i < 5; i++)
    {
        int16_t height = (i + 1) * 7;

        tft.fillRect(
            20 + i * 10,
            109 - height,
            7,
            height,
            i < data.bars
                ? color
                : COLOR_TRACK
        );
    }

    char buffer[16];

    if (data.state == MODEM_OFFLINE)
    {
        snprintf(
            buffer, sizeof(buffer), "--"
        );
    }
    else
    {
        snprintf(
            buffer, sizeof(buffer),
            "%d", data.rssi
        );
    }

    drawText(
        buffer,
        80, 77,
        COLOR_TEXT, COLOR_CARD, 2
    );

    drawText(
        "dBm",
        80, 99,
        COLOR_MUTED, COLOR_CARD
    );
}

// Field C: Network status

void drawNetwork(const ModemData& data)
{
    tft.fillRect(
        172, 67, 130, 48,
        COLOR_CARD
    );

    const char* network;
    const char* registration;

    switch (data.state)
    {
        case MODEM_ONLINE:

            network = "GPRS";
            registration = "REGISTERED";
            break;

        case MODEM_CONNECTING:

            network = "GSM";
            registration = "SEARCHING";
            break;

        default:

            network = "--";
            registration = "NO NETWORK";
            break;
    }

    uint16_t color =
        getStateColor(data.state);

    drawText(
        network,
        174, 74,
        COLOR_TEXT, COLOR_CARD, 2
    );

    tft.fillCircle(
        178, 106, 3,
        color
    );

    drawText(
        registration,
        187, 102,
        color, COLOR_CARD
    );
}

// Field D: Progress bar

void drawProgress(const ModemData& data)
{
    uint8_t percent =
        constrain(data.progress, 0, 100);

    tft.fillRect(
        260, 140, 41, 14,
        COLOR_CARD
    );

    char buffer[8];

    snprintf(
        buffer,
        sizeof(buffer),
        "%u%%",
        (unsigned)percent
    );

    drawText(
        buffer,
        300, 142,
        COLOR_TEXT, COLOR_CARD,
        1, TR_DATUM
    );

    tft.fillRoundRect(
        20, 160,
        280, 8,
        4, COLOR_TRACK
    );

    int16_t filledWidth =
        (280UL * percent) / 100;

    if (filledWidth >= 8)
    {
        tft.fillRoundRect(
            20, 160,
            filledWidth, 8,
            4, COLOR_PRIMARY
        );
    }
    else if (filledWidth > 0)
    {
        tft.fillRect(
            20, 162,
            filledWidth, 4,
            COLOR_PRIMARY
        );
    }
}

// Field E: MQTT status

void drawMQTT(const ModemData& data)
{
    tft.fillRect(
        180, 177, 121, 17,
        COLOR_CARD
    );

    const char* status;

    switch (data.state)
    {
        case MODEM_ONLINE:
            status = "CONNECTED";
            break;

        case MODEM_CONNECTING:
            status = "CONNECTING";
            break;

        default:
            status = "DISCONNECTED";
            break;
    }

    drawText(
        status,
        300, 181,
        getStateColor(data.state),
        COLOR_CARD,
        1, TR_DATUM
    );
}

// Field F: Uptime

void drawUptime(const ModemData& data)
{
    tft.fillRect(
        10, 215, 220, 20,
        COLOR_BG
    );

    char buffer[40];

    snprintf(
        buffer,
        sizeof(buffer),
        "UPTIME %02lu:%02lu:%02lu",
        (unsigned long)(data.uptime / 3600),
        (unsigned long)((data.uptime / 60) % 60),
        (unsigned long)(data.uptime % 60)
    );

    drawText(
        buffer,
        12, 220,
        COLOR_MUTED, COLOR_BG
    );
}

// ========================================
// 8. RENDERING STRATEGIES
// ========================================

// Method 1: Entire screen

uint8_t renderFull(const ModemData& data)
{
    drawStaticDashboard();

    drawModemState(data);
    drawSignal(data);
    drawNetwork(data);
    drawProgress(data);
    drawMQTT(data);
    drawUptime(data);

    return 6;
}

// Method 2: All dynamic fields

uint8_t renderPartial(const ModemData& data)
{
    drawModemState(data);
    drawSignal(data);
    drawNetwork(data);
    drawProgress(data);
    drawMQTT(data);
    drawUptime(data);

    return 6;
}

// Method 3: Changed fields only

uint8_t renderDirty(
    const ModemData& previous,
    const ModemData& current
)
{
    uint8_t updatedFields = 0;

    bool stateChanged =
        previous.state != current.state;

    if (stateChanged)
    {
        drawModemState(current);
        updatedFields++;
    }

    if (
        stateChanged ||
        previous.rssi != current.rssi ||
        previous.bars != current.bars
    )
    {
        drawSignal(current);
        updatedFields++;
    }

    if (stateChanged)
    {
        drawNetwork(current);
        updatedFields++;
    }

    if (
        previous.progress != current.progress
    )
    {
        drawProgress(current);
        updatedFields++;
    }

    if (stateChanged)
    {
        drawMQTT(current);
        updatedFields++;
    }

    if (previous.uptime != current.uptime)
    {
        drawUptime(current);
        updatedFields++;
    }

    return updatedFields;
}

uint8_t executeRender(
    RenderMode mode,
    const ModemData& previous,
    const ModemData& current
)
{
    switch (mode)
    {
        case FULL_REDRAW:
            return renderFull(current);

        case PARTIAL_REDRAW:
            return renderPartial(current);

        default:
            return renderDirty(
                previous, current
            );
    }
}

// ========================================
// 9. STATISTICAL ANALYSIS
// ========================================

void calculateStatistics(
    BenchmarkResult& result
)
{
    double sum = 0;

    result.minimum = renderSamples[0];
    result.maximum = renderSamples[0];

    for (uint16_t i = 0; i < SAMPLE_COUNT; i++)
    {
        uint32_t value = renderSamples[i];

        sum += value;

        if (value < result.minimum)
            result.minimum = value;

        if (value > result.maximum)
            result.maximum = value;
    }

    result.mean = sum / SAMPLE_COUNT;

    double squaredSum = 0;

    for (uint16_t i = 0; i < SAMPLE_COUNT; i++)
    {
        double difference =
            renderSamples[i] - result.mean;

        squaredSum += difference * difference;
    }

    // Sample standard deviation
    result.stddev = sqrt(
        squaredSum / (SAMPLE_COUNT - 1)
    );

    // Sorting is performed after measurements
    std::sort(
        renderSamples,
        renderSamples + SAMPLE_COUNT
    );

    if (SAMPLE_COUNT % 2 == 0)
    {
        result.median =
            (
                (double)renderSamples[
                    SAMPLE_COUNT / 2 - 1
                ] +
                renderSamples[
                    SAMPLE_COUNT / 2
                ]
            ) / 2.0;
    }
    else
    {
        result.median =
            renderSamples[SAMPLE_COUNT / 2];
    }
}

void printResult(
    RenderMode mode,
    const BenchmarkResult& result
)
{
    Serial.printf(
        "\n[RESULT] %s REDRAW\n",
        getModeName(mode)
    );

    Serial.printf(
        "Samples       : %u\n",
        (unsigned)SAMPLE_COUNT
    );

    Serial.printf(
        "Mean          : %.3f ms\n",
        result.mean / 1000.0
    );

    Serial.printf(
        "Median        : %.3f ms\n",
        result.median / 1000.0
    );

    Serial.printf(
        "Minimum       : %.3f ms\n",
        result.minimum / 1000.0
    );

    Serial.printf(
        "Maximum       : %.3f ms\n",
        result.maximum / 1000.0
    );

    Serial.printf(
        "Std deviation : %.3f ms\n",
        result.stddev / 1000.0
    );

    Serial.printf(
        "Heap start    : %u B\n",
        (unsigned)result.heapStart
    );

    Serial.printf(
        "Heap end      : %u B\n",
        (unsigned)result.heapEnd
    );

    Serial.printf(
        "Min sampled heap: %u B\n",
        (unsigned)result.minSampledHeap
    );

    Serial.printf(
        "Min largest block: %u B\n",
        (unsigned)result.minLargestBlock
    );

    Serial.printf(
        "Boot heap low watermark: %u B\n",
        (unsigned)ESP.getMinFreeHeap()
    );
}

// ========================================
// 10. BENCHMARK EXECUTION
// ========================================

void runBenchmark(RenderMode mode)
{
    Serial.printf(
        "\n[BENCHMARK START] %s\n",
        getModeName(mode)
    );

    ModemData previous = generateData(0);

    renderFull(previous);

    // Warm-up: excluded from results
    for (uint8_t i = 1; i <= WARMUP_COUNT; i++)
    {
        ModemData current = generateData(i);

        executeRender(
            mode, previous, current
        );

        previous = current;

        delay(1);
    }

    // Restore identical initial display
    previous = generateData(0);
    renderFull(previous);

    delay(20);

    BenchmarkResult result = {};

    result.heapStart = ESP.getFreeHeap();
    result.minSampledHeap = result.heapStart;
    result.minLargestBlock = ESP.getMaxAllocHeap();

    // Measured dataset
    for (uint16_t i = 1; i <= SAMPLE_COUNT; i++)
    {
        ModemData current = generateData(i);

        // Measure rendering only
        uint32_t start = micros();

        uint8_t updatedFields =
            executeRender(
                mode,
                previous,
                current
            );

        uint32_t elapsed =
            micros() - start;

        renderSamples[i - 1] = elapsed;

        uint32_t heap = ESP.getFreeHeap();
        uint32_t largest = ESP.getMaxAllocHeap();

        if (heap < result.minSampledHeap)
            result.minSampledHeap = heap;

        if (largest < result.minLargestBlock)
            result.minLargestBlock = largest;

        // CSV logging outside measured interval
        Serial.printf(
            "DATA,%s,%u,%s,%d,%u,%u,"
            "%u,%u,%u\n",
            getModeName(mode),
            (unsigned)i,
            getStateName(current.state),
            current.rssi,
            (unsigned)current.progress,
            (unsigned)updatedFields,
            (unsigned)elapsed,
            (unsigned)heap,
            (unsigned)largest
        );

        previous = current;

        // Allow visual observation
        delay(SAMPLE_DELAY_MS);
    }

    result.heapEnd = ESP.getFreeHeap();

    calculateStatistics(result);

    results[static_cast<uint8_t>(mode)] =
        result;

    printResult(mode, result);
}

// ========================================
// 11. FINAL COMPARISON
// ========================================

void printComparison()
{
    double baseline = results[FULL_REDRAW].mean;

    Serial.println(
        "\n================================"
    );

    Serial.println(
        " FINAL BENCHMARK COMPARISON"
    );

    Serial.println(
        "================================"
    );

    for (uint8_t i = 0; i < 3; i++)
    {
        double mean = results[i].mean;

        double speedup =
            mean > 0 ? baseline / mean : 0;

        double reduction =
            baseline > 0
            ? (baseline - mean) / baseline * 100
            : 0;

        Serial.printf(
            "%-8s | Mean: %8.3f ms "
            "| Speedup: %6.2fx "
            "| Reduction: %6.2f%%\n",
            getModeName(
                static_cast<RenderMode>(i)
            ),
            mean / 1000.0,
            speedup,
            reduction
        );
    }

    Serial.println(
        "\n[BENCHMARK COMPLETE]"
    );
}

// ========================================
// 12. STABILITY MONITORING
// ========================================

void startStabilityTest()
{
    stabilityIndex = 0;

    stabilityPrevious =
        generateData(stabilityIndex);

    renderFull(stabilityPrevious);

    stabilityStart = millis();
    lastStabilityUpdate = stabilityStart;

    Serial.println(
        "\n[STABILITY TEST START]"
    );

    Serial.println(
        "Mode: DIRTY REGION"
    );
}

// ========================================
// 13. MAIN APPLICATION
// ========================================

void setup()
{
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    Serial.println(
        "\n================================"
    );

    Serial.println(
        " RENDERING OPTIMIZATION"
    );

    Serial.println(
        " Phase 01.7 - Performance Benchmark"
    );

    Serial.println(
        "================================"
    );

    disableRGB();

    tft.init();
    tft.setRotation(1);
    tft.setTextWrap(false, false);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    Serial.printf(
        "Resolution: %d x %d\n",
        tft.width(),
        tft.height()
    );

    Serial.println(
        "Dataset: deterministic simulation"
    );

    Serial.printf(
        "Measured samples per mode: %u\n",
        (unsigned)SAMPLE_COUNT
    );

    Serial.println(
        "CSV,type/mode/sample/state/rssi/"
        "progress/fields/render_us/"
        "free_heap/largest_block"
    );

    runBenchmark(FULL_REDRAW);
    runBenchmark(PARTIAL_REDRAW);
    runBenchmark(DIRTY_REDRAW);

    printComparison();

    startStabilityTest();
}

void loop()
{
    uint32_t now = millis();

    if (
        now - lastStabilityUpdate
        >= STABILITY_INTERVAL_MS
    )
    {
        lastStabilityUpdate = now;

        stabilityIndex++;

        ModemData current =
            generateData(stabilityIndex);

        uint32_t start = micros();

        uint8_t fields =
            renderDirty(
                stabilityPrevious,
                current
            );

        uint32_t elapsed =
            micros() - start;

        stabilityPrevious = current;

        // Report periodically
        if (stabilityIndex % 10 == 0)
        {
            Serial.printf(
                "[STABILITY] Elapsed: %lu s "
                "| Updates: %lu "
                "| Fields: %u "
                "| Render: %.3f ms "
                "| Heap: %u B "
                "| Min heap: %u B "
                "| Largest: %u B\n",
                (unsigned long)(
                    (millis() - stabilityStart) / 1000
                ),
                (unsigned long)stabilityIndex,
                (unsigned)fields,
                elapsed / 1000.0,
                (unsigned)ESP.getFreeHeap(),
                (unsigned)ESP.getMinFreeHeap(),
                (unsigned)ESP.getMaxAllocHeap()
            );
        }
    }

    delay(1);
}
