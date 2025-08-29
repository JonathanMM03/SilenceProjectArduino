#ifndef WIFI_UTILITIES_H
#define WIFI_UTILITIES_H

#include <WiFi.h>
#include <ArduinoWebsockets.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ArduinoOTA.h>
#include "config.h"

extern websockets::WebsocketsClient wsClient;
extern bool isWsConnected;

void initWiFi();
void connectWebSocketServer();
void onWsEvents(websockets::WebsocketsEvent event, String data);
void handleWebSocketReconnect();
void wifiUtilitiesLoop();
void handleUpdateWss();

#endif