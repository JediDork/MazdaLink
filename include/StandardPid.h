#pragma once
#include <stdint.h>
#include <stddef.h>
// Payload only, after transport and service/PID validation.
inline bool decodePid(uint8_t pid,const uint8_t* p,size_t n,float& out){
 if(!p||!n)return false;
 float a=p[0];
 switch(pid){
 case 0x04: case 0x11: out=a*100/255;return true;
 case 0x05: case 0x0f: out=a-40;return true;
 case 0x06: case 0x07: out=a/1.28f-100;return true;
 case 0x0e: out=a/2-64;return true;
 case 0x0c: case 0x10: if(n<2)return false;out=(a*256+p[1])/(pid==0x0c?4:100);return true;
 default:return false;
 }
}
