#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "FenDecoder.h"
#include "StandardPid.h"
#include "Capture.h"
WebServer server(80);
Capture<32> capture;
void setup(){
 Serial.begin(115200);
 WiFi.mode(WIFI_AP);
 String password=String("ML-")+String((uint32_t)esp_random(),HEX)+String((uint32_t)esp_random(),HEX);
 WiFi.softAP("MazdaLink",password.c_str());
 Serial.println("Bench AP password: "+password);
 server.on("/",[](){server.send(200,"text/html","<!doctype html><meta name='viewport' content='width=device-width'><h1>MazdaLink</h1><p>BENCH SIMULATION ONLY. Vehicle I/O disabled.</p><a href='/api/simulation'>Simulated diagnostics</a> | <a href='/api/status'>Status</a>");});
 server.on("/api/status",[](){server.send(200,"application/json","{\"protocol\":null,\"validated\":false,\"vehicle_io_enabled\":false}");});
 server.on("/api/simulation",[](){
  FenDecoder f; f.pulse(1200);f.pulse(1200);f.pulse(400);f.pulse(400);f.pulse(400);
  uint8_t p[]={0x1f,0x40};float rpm=0;decodePid(0x0c,p,2,rpm);
  capture.append({micros(),uint32_t(rpm),0,0});
  String s=String("{\"simulated\":true,\"fault_code\":")+f.finish()+",\"rpm\":"+String(rpm,0)+",\"capture_count\":"+capture.size()+"}";
  server.send(200,"application/json",s);
 });
 server.begin();
}
void loop(){server.handleClient();delay(1);}
