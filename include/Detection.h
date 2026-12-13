#pragma once
#include <stdint.h>
#include <stddef.h>
#include "Iso9141.h"
class Detection {
 uint8_t fenCount=0,serialCount=0,lastCode=0;
public:
 void reset(){fenCount=serialCount=lastCode=0;}
 void observeFen(int code){if(code<1||code>99){fenCount=0;return;}if(lastCode==code){if(fenCount<2)++fenCount;}else{lastCode=code;fenCount=1;}}
 // Standard ISO 9141 response to an outstanding Mode 01 PID 00 request.
 // Caller must establish physical transport and correlate request first.
 bool observeSupportedPids(const uint8_t* p,size_t n,bool correlated){
 if(!correlated||n!=10||!isoValid(p,n)||p[0]!=0x48||p[1]!=0x6b||p[3]!=0x41||p[4]!=0){serialCount=0;return false;}
 if(serialCount<2)++serialCount;return true;
 }
 bool fenCandidate()const{return fenCount>=2;}
 bool serialCandidate()const{return serialCount>=2;}
};
