#pragma once
#include <stdint.h>
class FenDecoder {
 unsigned tens=0, ones=0;
 bool invalid=false;
 static bool near(uint32_t v,uint32_t target){return v>=target*75/100 && v<=target*125/100;}
public:
 void reset(){tens=ones=0;invalid=false;}
 // Logical active pulse; electrical polarity is handled externally.
 void pulse(uint32_t ms){
  if(near(ms,1200) && !ones && tens<9) ++tens;
  else if(near(ms,400) && ones<9) ++ones;
  else invalid=true;
 }
 // Caller supplies a verified end-of-code boundary.
 int finish(){int code=(!invalid && (tens||ones))?int(tens*10+ones):-1;reset();return code;}
};
