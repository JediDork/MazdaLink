#include <cassert>
#include "FenDecoder.h"
#include "Capture.h"
#include "StandardPid.h"
int main(){
 FenDecoder f; f.pulse(1200);f.pulse(1200);f.pulse(400);f.pulse(400);f.pulse(400);assert(f.finish()==23);
 f.pulse(800);assert(f.finish()==-1);assert(f.finish()==-1);
 Capture<2> c;c.append({1,1,0,0});c.append({2,2,0,0});c.append({3,3,0,0});CaptureEvent e;assert(c.overwritten()==1&&c.get(0,e)&&e.value==2);
 float v;uint8_t p[]={0x1f,0x40};assert(decodePid(0x0c,p,2,v)&&v==2000);assert(!decodePid(0x0c,p,1,v));
}
