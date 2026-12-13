#pragma once
#include <stdint.h>
#include <stddef.h>
struct CaptureEvent { uint32_t timestampUs; uint32_t value; uint8_t channel; uint8_t kind; };
template<size_t N> class Capture {
 CaptureEvent events[N]; size_t head=0,count=0; uint32_t dropped=0;
public:
 // Single producer/consumer context only; not ISR-safe.
 void append(CaptureEvent e){if(count==N) ++dropped; else ++count; events[head]=e;head=(head+1)%N;}
 size_t size() const{return count;}
 uint32_t overwritten() const{return dropped;}
 bool get(size_t i,CaptureEvent& e) const{if(i>=count)return false;e=events[(head+N-count+i)%N];return true;}
};
