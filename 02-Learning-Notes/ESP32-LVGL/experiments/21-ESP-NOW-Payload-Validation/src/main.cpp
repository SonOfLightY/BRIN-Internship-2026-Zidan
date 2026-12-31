#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_random.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <atomic>
#include "protocol.hpp"
#include "peer_config.h"
using namespace exp21;
constexpr uint8_t CHANNEL=6;
void requireOK(esp_err_t e) {
    if(e==ESP_OK) return;
    Serial.printf("[FAIL] %s\n",esp_err_to_name(e));
    while(true) delay(1000);
}
void wireless() {
    if(!WiFi.mode(WIFI_STA)) requireOK(ESP_FAIL);
    WiFi.setAutoReconnect(false); WiFi.setSleep(false);
    requireOK(esp_wifi_set_channel(CHANNEL,WIFI_SECOND_CHAN_NONE));
    uint8_t mac[6]={}; bool valid=false;
    for(int i=0;i<20;++i) {
        if(esp_wifi_get_mac(WIFI_IF_STA,mac)==ESP_OK) {
            for(auto v:mac) valid|=(v!=0);
            if(valid) break;
        }
        delay(100);
    }
    if(!valid) requireOK(ESP_FAIL);
#if ROLE_SENDER
    if(memcmp(mac,SENDER_MAC,6)!=0) requireOK(ESP_ERR_INVALID_ARG);
#else
    if(memcmp(mac,RECEIVER_MAC,6)!=0) requireOK(ESP_ERR_INVALID_ARG);
#endif
    uint8_t channel=0; wifi_second_chan_t secondary;
    requireOK(esp_wifi_get_channel(&channel,&secondary));
    if(channel!=CHANNEL) requireOK(ESP_FAIL);
    Serial.printf("[PASS] Local MAC verified | Channel: %u | Wire: %u bytes\n",channel,(unsigned)WIRE_SIZE);
    requireOK(esp_now_init());
}
#if ROLE_SENDER
static unsigned step=0, submitted=0;
static uint32_t a=0,b=0,lastSend=0;
static bool running=false, finished=false;
void sendStep() {
    uint8_t bytes[WIRE_SIZE];
    auto c=buildCase(step,a,b,millis(),bytes);
    auto p=decode(bytes);
    auto e=esp_now_send(RECEIVER_MAC,bytes,c.len);
    if(e==ESP_OK) ++submitted;
    Serial.printf("[TX] Case: %u | %s | Session: %08lX | Seq: %lu | Len: %u | Expect: %s | Submit: %s | Uptime: %lu ms\n",step+1,c.label,(unsigned long)p.session,(unsigned long)p.seq,(unsigned)c.len,name(c.expected),esp_err_to_name(e),(unsigned long)p.uptime);
    if(++step==CASES) {
        running=false; finished=true;
        Serial.printf("[DONE] Attempts: %u | Submitted: %u | Expected accept: 108 | Expected reject: 15\n",step,submitted);
    }
}
#else
struct Envelope { uint8_t mac[6]; int len; uint8_t bytes[WIRE_SIZE]; };
static QueueHandle_t rxQueue=nullptr;
static std::atomic<uint32_t> dropped{0};
static Tracker tracker;
static uint32_t counts[RESULT_COUNT]={};
static uint32_t total=0,lastReport=0;
void onReceive(const esp_now_recv_info_t* info,const uint8_t* data,int len) {
    if(!info || !info->src_addr || !data) return;
    Envelope env={}; env.len=len; memcpy(env.mac,info->src_addr,6);
    if(len==int(WIRE_SIZE)) memcpy(env.bytes,data,WIRE_SIZE);
    if(xQueueSend(rxQueue,&env,0)!=pdTRUE) dropped.fetch_add(1,std::memory_order_relaxed);
}
void summary() {
    Serial.printf("[SUMMARY] RX: %lu | Accepted: %lu | Rejected: %lu | Sessions: %lu | Gap: %lu | Queue drops: %lu\n",(unsigned long)total,(unsigned long)counts[OK],(unsigned long)(total-counts[OK]),(unsigned long)tracker.sessions,(unsigned long)tracker.gaps,(unsigned long)dropped.load());
    Serial.print("[REASONS]");
    for(int i=1;i<RESULT_COUNT;++i) if(counts[i]) Serial.printf(" %s=%lu",name(static_cast<Result>(i)),(unsigned long)counts[i]);
    Serial.println();
}
void process(const Envelope& env) {
    Packet p={};
    Result r=memcmp(env.mac,SENDER_MAC,6)!=0 ? BAD_SOURCE : validate(env.bytes,env.len,p);
    uint32_t oldSession=tracker.current,oldGaps=tracker.gaps;
    if(r==OK) r=tracker.accept(p);
    ++total; ++counts[r];
    if(r==OK) {
        if(oldSession!=tracker.current) Serial.printf("[SESSION] New: %08lX\n",(unsigned long)tracker.current);
        if(oldGaps!=tracker.gaps) Serial.printf("[GAP] Missing: %lu\n",(unsigned long)(tracker.gaps-oldGaps));
        Serial.printf("[ACCEPT] RX: %lu | Session: %08lX | Seq: %lu | Stage: %u | CSQ: %u | Signal: %d | RSSI_EST: %d | Flags: %u | Sender uptime: %lu ms\n",(unsigned long)total,(unsigned long)p.session,(unsigned long)p.seq,p.stage,p.csq,p.signal,p.rssi,p.flags,(unsigned long)p.uptime);
    } else Serial.printf("[REJECT] RX: %lu | Reason: %s | Len: %d\n",(unsigned long)total,name(r),env.len);
    if(total==CASES) summary();
}
#endif
void setup() {
    Serial.begin(115200); delay(1500);
    Serial.println("\nExperiment 21 - ESP-NOW Payload Validation | SIMULATION");
    if(crc32(reinterpret_cast<const uint8_t*>("123456789"),9)!=0xCBF43926u) requireOK(ESP_FAIL);
    Serial.println("[PASS] CRC32 self-test: CBF43926");
    wireless();
#if ROLE_SENDER
    esp_now_peer_info_t peer={}; memcpy(peer.peer_addr,RECEIVER_MAC,6);
    peer.channel=CHANNEL;peer.ifidx=WIFI_IF_STA;peer.encrypt=false;
    requireOK(esp_now_add_peer(&peer));
    Serial.println("[READY] Sender | Type s then Enter (one test per boot)");
#else
    rxQueue=xQueueCreate(32,sizeof(Envelope)); if(!rxQueue) requireOK(ESP_ERR_NO_MEM);
    requireOK(esp_now_register_recv_cb(onReceive));
    Serial.println("[READY] Receiver | Awaiting packets");
#endif
}
void loop() {
#if ROLE_SENDER
    while(Serial.available()) if(Serial.read()=='s' && !running && !finished) {
        do {a=esp_random();} while(!a);
        do {b=esp_random();} while(!b || b==a);
        Serial.printf("[TEST] Session A: %08lX | Session B: %08lX\n",(unsigned long)a,(unsigned long)b);
        running=true;lastSend=millis();
    }
    if(running && millis()-lastSend>=1000) {lastSend=millis();sendStep();}
#else
    Envelope env;
    while(xQueueReceive(rxQueue,&env,0)==pdTRUE) process(env);
    if(millis()-lastReport>=10000) {lastReport=millis();summary();}
    while(Serial.available()) if(Serial.read()=='p') summary();
#endif
    delay(5);
}
