#include "WiFiUtilities.h"
#include "pages.h"
#include <Preferences.h>
#include <ArduinoOTA.h>

websockets::WebsocketsClient wsClient;
bool isWsConnected = false;

WebServer server(80);
DNSServer dnsServer;

Preferences preferences;

bool wifiConnected = false;

String wssHost = "209.97.146.187";

const char* AP_SSID = "ESP32_Config";
const char* AP_PASS = "12345678";

IPAddress AP_IP(192,168,4,1);
IPAddress AP_GATEWAY(192,168,4,1);
IPAddress AP_SUBNET(255,255,255,0);

String savedSSID;
String savedPASS;

unsigned long lastWsReconnectAttempt = 0;

// --- Función para cargar host WebSocket desde preferencias ---
void loadWssHost() {
  preferences.begin("wss", true);
  wssHost = preferences.getString("host", wssHost);
  preferences.end();

  if (wssHost.length() == 0) {
    wssHost = WiFi.gatewayIP().toString();
  }
  Serial.println("Host WS cargado: " + wssHost);
}

// --- Función para guardar host WebSocket en preferencias ---
void saveWssHost(const String& host) {
  preferences.begin("wss", false);
  preferences.putString("host", host);
  preferences.end();
  wssHost = host;
  Serial.println("Host WS guardado: " + host);
}

// --- Manejo de páginas no encontradas (portal cautivo AP) ---
void handleNotFound() {
  if (server.hostHeader() != AP_IP.toString()) {
    server.sendHeader("Location", String("http://") + AP_IP.toString());
    server.send(302, "text/plain", "");
    return;
  }

  int n = WiFi.scanNetworks();
  String options;
  for (int i=0; i<n; i++) {
    String ssid = WiFi.SSID(i);
    int rssi = WiFi.RSSI(i);
    if (ssid.length() > 0) {
      options += "<option value=\"" + ssid + "\">" + ssid + " (" + String(rssi) + " dBm)</option>";
    }
  }
  if (n == 0) options = "<option disabled>No se encontraron redes WiFi</option>";

  String html = String(CONFIG_PAGE_HTML_PART1) + String(COMMON_STYLES) + String(CONFIG_PAGE_HTML_PART1_b) + options + String(CONFIG_PAGE_HTML_PART2);
  server.send(200, "text/html", html);
}

// --- Guardar credenciales WiFi ---
void handleSave() {
  if (server.hasArg("ssid") && server.hasArg("pass")) {
    savedSSID = server.arg("ssid");
    savedPASS = server.arg("pass");

    preferences.begin("wifi", false);
    preferences.putString("ssid", savedSSID);
    preferences.putString("pass", savedPASS);
    preferences.end();

    server.send(200, "text/html", CONNECTING_PAGE_HTML);

    delay(1000);
    ESP.restart();
  } else {
    server.send(400, "text/plain", "Faltan parámetros");
  }
}

// --- Endpoint para actualizar host WebSocket dinámicamente ---
void handleWssUpdate() {
  if (server.hasArg("host")) {
    String newHost = server.arg("host");
    if (newHost.length() > 0) {
      saveWssHost(newHost);
      server.send(200, "text/plain", "Host WebSocket actualizado a: " + newHost);
      return;
    }
  }
  server.send(400, "text/plain", "Parámetro 'host' requerido");
}

void startAP() {
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(AP_IP, AP_GATEWAY, AP_SUBNET);
  WiFi.softAP(AP_SSID, AP_PASS);

  dnsServer.start(53, "*", AP_IP);

  server.onNotFound(handleNotFound);
  server.on("/save", HTTP_POST, handleSave);
  server.on("/wssupdate", HTTP_POST, handleWssUpdate);  // <--- nuevo endpoint para actualizar wssHost
  server.begin();

  Serial.println("Modo AP activo. Conéctate a: " + String(AP_SSID));
}

bool tryConnectWiFi() {
  preferences.begin("wifi", true);
  savedSSID = preferences.getString("ssid", "");
  savedPASS = preferences.getString("pass", "");
  preferences.end();

  if (savedSSID.length() == 0) return false;

  WiFi.mode(WIFI_STA);
  WiFi.begin(savedSSID.c_str(), savedPASS.c_str());
  WiFi.setHostname("SilenceESP32-S3");

  Serial.print("Intentando conectar a WiFi ");
  Serial.print(savedSSID);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(500);
    Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi conectado con IP: " + WiFi.localIP().toString());
    return true;
  } else {
    Serial.println("\nNo se pudo conectar a WiFi");
    return false;
  }
}

void setupOTA() {
  ArduinoOTA.setHostname("ESP32_Silence");

  ArduinoOTA.onStart([]() {
    Serial.println("OTA iniciada");
  });
  ArduinoOTA.onEnd([]() {
    Serial.println("\nOTA terminada");
  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progreso OTA: %u%%\r", (progress / (total / 100)));
  });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error OTA[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Error de autenticación");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Error al iniciar");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Error de conexión");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Error de recepción");
    else if (error == OTA_END_ERROR) Serial.println("Error al finalizar");
  });

  ArduinoOTA.begin();
}

// --- FUNCIONES PÚBLICAS ---

void initWiFi() {
  wifiConnected = tryConnectWiFi();

  loadWssHost(); // Carga host WebSocket guardado o default

  if (!wifiConnected) {
    startAP();
  } else {
    setupOTA();
  }
}

void connectWebSocketServer() {
  if (wsClient.connect(wssHost.c_str(), WEBSOCKET_SERVER_PORT, "/")) {
    wsClient.onEvent(onWsEvents);
    Serial.println("🟢 WebSocket conectado a " + wssHost);
  } else {
    Serial.println("🔴 Error al conectar WebSocket a " + wssHost);
  }
}

void onWsEvents(websockets::WebsocketsEvent event, String data) {
  if (event == websockets::WebsocketsEvent::ConnectionOpened) {
    Serial.println("✅ WebSocket conectado");
    isWsConnected = true;
  } else if (event == websockets::WebsocketsEvent::ConnectionClosed) {
    Serial.println("⚠ WebSocket desconectado");
    isWsConnected = false;
  } else if (event == websockets::WebsocketsEvent::GotPing) {
    Serial.println("📶 Ping recibido");
  } else if (event == websockets::WebsocketsEvent::GotPong) {
    Serial.println("📶 Pong recibido");
  }
}

void handleWebSocketReconnect() {
  wsClient.poll();

  if (!isWsConnected && millis() - lastWsReconnectAttempt > WEBSOCKET_RECONNECT_INTERVAL_MS) {
    Serial.println("♻ Intentando reconexión al WebSocket...");
    connectWebSocketServer();
    lastWsReconnectAttempt = millis();
  }
}

void wifiUtilitiesLoop() {
  if (!wifiConnected) {
    dnsServer.processNextRequest();
    server.handleClient();
  } else {
    ArduinoOTA.handle();
  }
}

bool isWsConnectedFunc() {
  return isWsConnected;
}

String getSavedSSID() {
  preferences.begin("wifi", true);
  String ssid = preferences.getString("ssid", "");
  preferences.end();
  return ssid;
}

// Función para guardar nuevas credenciales WiFi
void saveWiFiCredentials(const String& ssid, const String& pass) {
  preferences.begin("wifi", false);
  preferences.putString("ssid", ssid);
  preferences.putString("pass", pass);
  preferences.end();
  savedSSID = ssid;
  savedPASS = pass;
}