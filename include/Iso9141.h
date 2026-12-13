#pragma once
#include <stdint.h>
#include <stddef.h>
inline uint8_t isoChecksum(const uint8_t* p,size_t n){uint8_t s=0;for(size_t i=0;i<n;++i)s+=p[i];return s;}
inline bool isoValid(const uint8_t* p,size_t n){return p&&n>=4&&isoChecksum(p,n-1)==p[n-1];}
// Byte-level handshake parser only; transport timing and keyword compatibility must be validated separately.
class IsoHandshake {
 unsigned state=0; uint8_t keyword=0;
public:
 void reset(){state=0;keyword=0;}
 bool feed(uint8_t b){switch(state){case 0:state=b==0x55?1:5;break;case 1:state=2;break;case 2:keyword=b;state=3;break;case 3:state=5;break;case 4:state=b==0xcc?6:5;break;default:break;}return state!=5;}
 bool complement(uint8_t& b){if(state!=3)return false;b=uint8_t(~keyword);state=4;return true;}
 bool complete()const{return state==6;}
};
