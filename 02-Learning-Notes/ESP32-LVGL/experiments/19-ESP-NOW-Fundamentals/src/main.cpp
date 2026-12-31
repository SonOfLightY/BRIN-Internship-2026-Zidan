
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <cstring>

constexpr uint8_t CHANNEL = 6;
constexpr uint32_t INTERVAL_MS = 1000;
constexpr uint32_t TEST_PACKETS = 100;
constexpr uint32_t MAGIC = 0x45585019;

struct Packet
{
    uint32_t magic;
    uint32_t sequence;
    uint32_t uptimeMs;
};

static_assert(sizeof(Packet) == 12);

#if ROLE_SENDER

static uint32_t sequence = 0;
static uint32_t lastSend = 0;

static uint8_t broadcastAddress[] = {
    0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF
};

#else

static QueueHandle_t rxQueue = nullptr;
static uint32_t received = 0;

void onReceive(
    const esp_now_recv_info_t* info,
    const uint8_t* data,
    int length
)
{
    if (length != sizeof(Packet))
        return;

    Packet packet;
    memcpy(&packet, data, sizeof(packet));

    if (packet.magic != MAGIC)
        return;

    xQueueSend(rxQueue, &packet, 0);
}

#endif

void requireOK(esp_err_t result)
{
    if (result == ESP_OK)
        return;

    Serial.printf(
        "[FAIL] %s\n",
        esp_err_to_name(result)
    );

    while (true)
        delay(1000);
}

void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println("\n========================");
    Serial.println("Experiment 19 - ESP-NOW");
    Serial.println("========================");

    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);

    requireOK(
        esp_wifi_set_channel(
            CHANNEL,
            WIFI_SECOND_CHAN_NONE
        )
    );

    Serial.printf(
        "[INFO] MAC: %s\n",
        WiFi.macAddress().c_str()
    );

    Serial.printf("[INFO] Channel: %u\n", CHANNEL);

    requireOK(esp_now_init());

#if ROLE_SENDER

    esp_now_peer_info_t peer = {};

    memcpy(
        peer.peer_addr,
        broadcastAddress,
        6
    );

    peer.channel = CHANNEL;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = false;

    requireOK(esp_now_add_peer(&peer));

    Serial.println("[PASS] Sender ready");
    lastSend = millis();

#else

    rxQueue = xQueueCreate(16, sizeof(Packet));

    if (rxQueue == nullptr)
        requireOK(ESP_ERR_NO_MEM);

    requireOK(
        esp_now_register_recv_cb(onReceive)
    );

    Serial.println("[PASS] Receiver ready");

#endif
}

void loop()
{
#if ROLE_SENDER

    if (sequence < TEST_PACKETS &&
        millis() - lastSend >= INTERVAL_MS)
    {
        lastSend = millis();

        Packet packet = {
            MAGIC,
            ++sequence,
            millis()
        };

        esp_err_t result = esp_now_send(
            broadcastAddress,
            reinterpret_cast<uint8_t*>(&packet),
            sizeof(packet)
        );

        Serial.printf(
            "[TX] Seq: %lu | Submit: %s\n",
            (unsigned long)packet.sequence,
            esp_err_to_name(result)
        );

        if (sequence == TEST_PACKETS)
            Serial.println("[DONE] 100 attempts");
    }

#else

    Packet packet;

    while (xQueueReceive(
        rxQueue, &packet, 0
    ) == pdTRUE)
    {
        received++;

        Serial.printf(
            "[RX] Seq: %lu | Received: %lu "
            "| Sender uptime: %lu ms\n",
            (unsigned long)packet.sequence,
            (unsigned long)received,
            (unsigned long)packet.uptimeMs
        );
    }

#endif

    delay(5);
}
