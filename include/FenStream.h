#pragma once
#include "FenDecoder.h"
class FenStream {
 FenDecoder decoder;
 bool initialized=false, active=false, pending=false;
 uint32_t since=0;
public:
 void reset(){decoder.reset();initialized=active=pending=false;since=0;}
 int edge(bool next,uint32_t now){
  if(!initialized){initialized=true;active=next;since=now;return -1;}
  if(next==active)return -1;
  int result=-1;
  if(active){decoder.pulse((now-since)/1000);pending=true;}
  else if(pending && now-since>=3000000UL){result=decoder.finish();pending=false;}
  active=next;since=now;return result;
 }
 int tick(uint32_t now){if(initialized&&!active&&pending&&now-since>=3000000UL){pending=false;return decoder.finish();}return -1;}
};
