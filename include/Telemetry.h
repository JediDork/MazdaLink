#pragma once
#include <stdint.h>
#include "StandardPid.h"
struct Sample {float value=0;uint32_t timeMs=0;bool valid=false;};
class Telemetry {
 Sample samples[256];
public:
 bool update(uint8_t pid,const uint8_t* p,size_t n,uint32_t now){float v;if(!decodePid(pid,p,n,v))return false;samples[pid].value=v;samples[pid].timeMs=now;samples[pid].valid=true;return true;}
 bool get(uint8_t pid,uint32_t now,uint32_t maxAge,float& out)const{const auto& s=samples[pid];if(!s.valid||uint32_t(now-s.timeMs)>maxAge)return false;out=s.value;return true;}
};
