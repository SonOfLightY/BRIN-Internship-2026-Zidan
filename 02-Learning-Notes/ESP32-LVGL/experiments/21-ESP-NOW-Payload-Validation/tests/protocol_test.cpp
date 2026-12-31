#include "../src/protocol.hpp"
#include <cassert>
#include <cstdio>
using namespace exp21;
int main(){
    assert(crc32(reinterpret_cast<const uint8_t*>("123456789"),9)==0xCBF43926u);
    uint8_t bytes[WIRE_SIZE]; Tracker t; unsigned counts[RESULT_COUNT]={};
    for(unsigned i=0;i<CASES;i++){
        auto c=buildCase(i,0x12345678,0x87654321,1000*i,bytes); Packet p={};
        Result r=validate(bytes,c.len,p); if(r==OK) r=t.accept(p);
        assert(r==c.expected);++counts[r];
    }
    assert(counts[OK]==108 && t.sessions==2 && t.gaps==1 && t.last==5);
    for(int i=1;i<RESULT_COUNT;i++) printf("%s=%u\n",name(static_cast<Result>(i)),counts[i]);
    assert(counts[NEW_SESSION_SEQ]==0 && counts[BAD_SOURCE]==0);
    assert(counts[RETIRED_SESSION]==1 && counts[DUPLICATE]==1 && counts[STALE]==1);
    printf("PASS: %u cases, %u accepted, %u rejected, %u sessions, %u intentional gap\n",CASES,counts[OK],CASES-counts[OK],t.sessions,t.gaps);
}
