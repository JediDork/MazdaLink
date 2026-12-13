#include <cassert>
#include "Detection.h"
#include "FenStream.h"
#include "Telemetry.h"
#include "FenDecoder.h"
#include "Capture.h"
#include "StandardPid.h"
int main(){
 FenDecoder f; f.pulse(1200);f.pulse(1200);f.pulse(400);f.pulse(400);f.pulse(400);assert(f.finish()==23);
 f.pulse(800);assert(f.finish()==-1);assert(f.finish()==-1);
 Capture<2> c;c.append({1,1,0,0});c.append({2,2,0,0});c.append({3,3,0,0});CaptureEvent e;assert(c.overwritten()==1&&c.get(0,e)&&e.value==2);
 float v;uint8_t p[]={0x1f,0x40};assert(decodePid(0x0c,p,2,v)&&v==2000);assert(!decodePid(0x0c,p,1,v));
 Detection d;d.observeFen(23);assert(!d.fenCandidate());d.observeFen(23);assert(d.fenCandidate());
 uint8_t frame[]={0x48,0x6b,0x10,0x41,0,0x80,0,0,0,0};frame[9]=isoChecksum(frame,9);
 assert(!d.observeSupportedPids(frame,10,false));assert(d.observeSupportedPids(frame,10,true));assert(!d.serialCandidate());assert(d.observeSupportedPids(frame,10,true));assert(d.serialCandidate());frame[9]^=1;assert(!d.observeSupportedPids(frame,10,true));assert(!d.serialCandidate());
 IsoHandshake h;uint8_t k;assert(h.feed(0x55)&&h.feed(0x08)&&h.feed(0x08)&&h.complement(k)&&k==0xf7&&h.feed(0xcc)&&h.complete());
 Telemetry t;assert(!t.get(0x0c,0,100,v));assert(t.update(0x0c,p,2,10));assert(t.get(0x0c,20,100,v)&&v==2000);assert(!t.get(0x0c,111,100,v));
 FenStream stream;stream.edge(false,0);stream.edge(true,100000);stream.edge(false,1300000);stream.edge(true,1700000);stream.edge(false,2900000);stream.edge(true,4500000);stream.edge(false,4900000);stream.edge(true,5300000);stream.edge(false,5700000);stream.edge(true,6100000);stream.edge(false,6500000);assert(stream.tick(9499999)==-1);assert(stream.tick(9500000)==23);assert(stream.tick(10000000)==-1);
}
