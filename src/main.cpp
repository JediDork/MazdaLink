#include <Arduino.h>
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
ESP8266WebServer server(80);
#else
#include <WiFi.h>
#include <WebServer.h>
WebServer server(80);
#endif
// No vehicle GPIO is configured or driven in this foundation.
void setup() {
 Serial.begin(115200);
 WiFi.mode(WIFI_AP);
 WiFi.softAP("MazdaLink");
 server.on("/", [](){
  server.send(200,"text/html","<!doctype html><meta name='viewport' content='width=device-width'><h1>MazdaLink</h1><p>Experimental firmware. ECU disconnected; protocol detection not implemented.</p><a href='/api/status'>Status JSON</a>");
 });
 server.on("/api/status", [](){
  server.send(200,"application/json","{\"protocol\":null,\"validated\":false,\"vehicle_io_enabled\":false}");
 });
 server.begin();
}
void loop() { server.handleClient(); delay(1); }
