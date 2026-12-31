#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>

namespace exp21 {
constexpr uint32_t MAGIC = 0x45585021;
constexpr uint8_t VERSION = 2;
constexpr size_t BODY_SIZE = 24, WIRE_SIZE = 28;
enum Stage : uint8_t { BOOTING, SEARCHING, REGISTERED, GPRS_READY, ONLINE, MQTT_DOWN };
struct Packet {
    uint32_t magic, session, seq, uptime;
    uint8_t version, stage, csq, flags;
    int16_t signal, rssi;
};
inline uint32_t crc32(const uint8_t* data, size_t n) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i=0; i<n; ++i) {
        crc ^= data[i];
        for (int b=0;b<8;++b) crc = (crc >> 1) ^ ((crc & 1u) ? 0xEDB88320u : 0u);
    }
    return crc ^ 0xFFFFFFFFu;
}
inline void put32(uint8_t* p, uint32_t v) { for (int i=0;i<4;++i) p[i]=uint8_t(v>>(8*i)); }
inline uint32_t get32(const uint8_t* p) { uint32_t v=0; for(int i=0;i<4;++i) v|=uint32_t(p[i])<<(8*i); return v; }
inline void put16(uint8_t* p, int16_t v) { uint16_t u=static_cast<uint16_t>(v); p[0]=uint8_t(u); p[1]=uint8_t(u>>8); }
inline int16_t get16(const uint8_t* p) { uint32_t u=uint32_t(p[0])|(uint32_t(p[1])<<8); return static_cast<int16_t>(u>=32768 ? int32_t(u)-65536 : int32_t(u)); }
inline void encode(const Packet& p, uint8_t* out) {
    put32(out,p.magic); put32(out+4,p.session); put32(out+8,p.seq); put32(out+12,p.uptime);
    out[16]=p.version; out[17]=p.stage; out[18]=p.csq; out[19]=p.flags;
    put16(out+20,p.signal); put16(out+22,p.rssi); put32(out+24,crc32(out,BODY_SIZE));
}
inline Packet decode(const uint8_t* in) {
    return {get32(in),get32(in+4),get32(in+8),get32(in+12),in[16],in[17],in[18],in[19],get16(in+20),get16(in+22)};
}
inline int16_t percent(uint8_t csq) { return csq<=31 ? (csq*100+15)/31 : -1; }
inline int16_t rssi(uint8_t csq) { return csq<=31 ? -113+2*csq : -32768; }
inline uint8_t flags(uint8_t stage) { return (stage>=REGISTERED?1:0)|(stage>=GPRS_READY?2:0)|(stage==ONLINE?4:0); }
inline Packet make(uint32_t session,uint32_t seq,uint32_t uptime) {
    static const uint8_t stages[]={0,1,1,2,3,4,4,4,4,4,4,5,5,1,1,2,3,4,4,4};
    static const uint8_t csqs[]={99,99,4,12,18,22,26,31,24,18,9,5,0,99,7,14,20,22,25,23};
    size_t i=(seq ? seq-1 : 0)%20;
    return {MAGIC,session,seq,uptime,VERSION,stages[i],csqs[i],flags(stages[i]),percent(csqs[i]),rssi(csqs[i])};
}
enum Result { OK, LENGTH, CRC, BAD_MAGIC, BAD_VERSION, BAD_STAGE, BAD_CSQ, BAD_SIGNAL, BAD_RSSI, RESERVED_FLAGS, BAD_FLAGS, ZERO_SEQ, ZERO_SESSION, DUPLICATE, STALE, NEW_SESSION_SEQ, RETIRED_SESSION, BAD_SOURCE, RESULT_COUNT };
inline const char* name(Result r) {
    static const char* names[]={"OK","LENGTH","CRC","MAGIC","VERSION","STAGE","CSQ","SIGNAL","RSSI","RESERVED_FLAGS","FLAGS","ZERO_SEQ","ZERO_SESSION","DUPLICATE","STALE","NEW_SESSION_SEQ","RETIRED_SESSION","SOURCE"};
    return names[r];
}
inline Result validate(const uint8_t* bytes, size_t len, Packet& p) {
    if(len!=WIRE_SIZE) return LENGTH;
    if(crc32(bytes,BODY_SIZE)!=get32(bytes+24)) return CRC;
    p=decode(bytes);
    if(p.magic!=MAGIC) return BAD_MAGIC;
    if(p.version!=VERSION) return BAD_VERSION;
    if(p.stage>MQTT_DOWN) return BAD_STAGE;
    if(p.csq>31 && p.csq!=99) return BAD_CSQ;
    if(p.signal!=percent(p.csq)) return BAD_SIGNAL;
    if(p.rssi!=rssi(p.csq)) return BAD_RSSI;
    if(p.flags&0xF8) return RESERVED_FLAGS;
    if(p.flags!=flags(p.stage)) return BAD_FLAGS;
    if(!p.seq) return ZERO_SEQ;
    if(!p.session) return ZERO_SESSION;
    return OK;
}
struct Tracker {
    uint32_t current=0, retired=0, last=0, sessions=0, gaps=0;
    Result accept(const Packet& p) {
        if(p.session!=current) {
            if(p.session==retired) return RETIRED_SESSION;
            if(p.seq!=1) return NEW_SESSION_SEQ;
            retired=current; current=p.session; last=0; ++sessions;
        }
        if(p.seq==last) return DUPLICATE;
        if(p.seq<last) return STALE;
        gaps+=p.seq-last-1; last=p.seq; return OK;
    }
};
constexpr unsigned CASES=123;
struct TestCase { const char* label; size_t len; Result expected; };
// 100 baseline, 12 malformed, recovery/duplicate/stale/gap, 5 new session, old session replay.
inline TestCase buildCase(unsigned i,uint32_t a,uint32_t b,uint32_t now,uint8_t* out) {
    Packet p=make(a,i+1,now); TestCase c={"BASELINE",WIRE_SIZE,OK};
    if(i>=100 && i<112) {
        p=make(a,101,now);
        switch(i-100) {
            case 0:c={"BAD_LENGTH",27,LENGTH};break;
            case 1:c={"BAD_CRC",28,CRC};break;
            case 2:p.magic^=1;c={"BAD_MAGIC",28,BAD_MAGIC};break;
            case 3:p.version++;c={"BAD_VERSION",28,BAD_VERSION};break;
            case 4:p.stage=255;c={"BAD_STAGE",28,BAD_STAGE};break;
            case 5:p.csq=32;c={"BAD_CSQ",28,BAD_CSQ};break;
            case 6:p.signal=101;c={"BAD_SIGNAL",28,BAD_SIGNAL};break;
            case 7:p.rssi=0;c={"BAD_RSSI",28,BAD_RSSI};break;
            case 8:p.flags|=0x80;c={"RESERVED_FLAGS",28,RESERVED_FLAGS};break;
            case 9:p.flags^=1;c={"INCONSISTENT_FLAGS",28,BAD_FLAGS};break;
            case 10:p.seq=0;c={"ZERO_SEQ",28,ZERO_SEQ};break;
            case 11:p.session=0;c={"ZERO_SESSION",28,ZERO_SESSION};break;
        }
    } else if(i>=112) {
        switch(i) {
            case 112:p=make(a,101,now);c.label="RECOVERY";break;
            case 113:p=make(a,101,now);c={"DUPLICATE_SEQ",28,DUPLICATE};break;
            case 114:p=make(a,100,now);c={"STALE_SEQ",28,STALE};break;
            case 115:p=make(a,103,now);c.label="INTENTIONAL_GAP";break;
            case 116:p=make(a,104,now);c.label="AFTER_GAP";break;
            case 122:p=make(a,1,now);c={"OLD_SESSION_REPLAY",28,RETIRED_SESSION};break;
            default:p=make(b,i-116,now);c.label="NEW_SESSION";break;
        }
    }
    encode(p,out); if(c.expected==CRC) out[24]^=1;
    return c;
}
}
