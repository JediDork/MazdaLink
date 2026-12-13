#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "FenDecoder.h"
#include "StandardPid.h"
#include "Capture.h"
#include "Detection.h"
#include "Telemetry.h"
#include "FenStream.h"
#include "Dashboard.h"
#include <driver/gpio.h>
WebServer server(80);
Capture<32> capture;
Capture<256> physical;
FenStream fen;
Detection observed;
int lastCode=-1;
struct Edge {uint32_t at;bool level;};
volatile Edge queue[128];
volatile unsigned head=0,tail=0,lost=0;
portMUX_TYPE mux=portMUX_INITIALIZER_UNLOCKED;
void IRAM_ATTR fenIsr(){portENTER_CRITICAL_ISR(&mux);unsigned next=(head+1)%128;if(next==tail)++lost;else{queue[head].at=micros();queue[head].level=gpio_get_level(GPIO_NUM_25);head=next;}portEXIT_CRITICAL_ISR(&mux);}
void recordCode(int code){if(code>0){lastCode=code;observed.observeFen(code);}}
void pollFen(){static unsigned seenLost=0;while(true){Edge e;portENTER_CRITICAL(&mux);if(seenLost!=lost){seenLost=lost;tail=head;fen.reset();observed.reset();lastCode=-1;}if(tail==head){portEXIT_CRITICAL(&mux);break;}e.at=queue[tail].at;e.level=queue[tail].level;tail=(tail+1)%128;portEXIT_CRITICAL(&mux);physical.append({e.at,uint32_t(e.level),25,1});recordCode(fen.edge(e.level,e.at));}recordCode(fen.tick(micros()));}
void setup(){
 Serial.begin(115200);
 pinMode(25,INPUT_PULLDOWN); // conditioned active-high 3.3V bench input only
 attachInterrupt(digitalPinToInterrupt(25),fenIsr,CHANGE);
 WiFi.mode(WIFI_AP);
 String password=String("ML-")+String((uint32_t)esp_random(),HEX)+String((uint32_t)esp_random(),HEX);
 WiFi.softAP("MazdaLink",password.c_str());
 Serial.println("Bench AP password: "+password);
 server.on("/",[](){server.send(200,"text/html",DASHBOARD);});
 server.on("/api/status",[](){String s=String("{\"mode\":\"Conditioned 3.3V bench capture only\",\"vehicle_io_enabled\":false,\"fen_candidate\":")+(observed.fenCandidate()?"true":"false")+",\"last_code\":"+String(lastCode)+",\"edges\":"+String(physical.size())+",\"overwritten\":"+String(physical.overwritten())+",\"queue_lost\":"+String(lost)+"}";server.send(200,"application/json",s);});
 server.on("/api/simulation",[](){
  FenDecoder f; f.pulse(1200);f.pulse(1200);f.pulse(400);f.pulse(400);f.pulse(400);
  uint8_t p[]={0x1f,0x40};float rpm=0;decodePid(0x0c,p,2,rpm);
  capture.append({micros(),uint32_t(rpm),0,0});
  String s=String("{\"simulated\":true,\"fault_code\":")+f.finish()+",\"rpm\":"+String(rpm,0)+",\"capture_count\":"+capture.size()+"}";
  server.send(200,"application/json",s);
 });
 server.on("/api/detection-demo",[](){
 Detection d;d.observeFen(23);d.observeFen(23);
 uint8_t frame[]={0x48,0x6b,0x10,0x41,0,0x80,0,0,0,0};frame[9]=isoChecksum(frame,9);
 d.observeSupportedPids(frame,10,true);d.observeSupportedPids(frame,10,true);
 String s=String("{\"simulated\":true,\"fen_candidate\":")+(d.fenCandidate()?"true":"false")+",\"iso9141_candidate\":"+(d.serialCandidate()?"true":"false")+"}";
 server.send(200,"application/json",s);
 });
 server.on("/api/capture.csv",[](){
 String s="timestamp_us,channel,kind,value,simulated\n";CaptureEvent e;
 for(size_t i=0;capture.get(i,e);++i){s+=String(e.timestampUs)+","+String(e.channel)+","+String(e.kind)+","+String(e.value)+",true\n";}
 for(size_t i=0;physical.get(i,e);++i){s+=String(e.timestampUs)+","+String(e.channel)+","+String(e.kind)+","+String(e.value)+",false\n";}
 server.send(200,"text/csv",s);
 });
 server.begin();
}
void loop(){pollFen();server.handleClient();delay(1);}
