#include "config.h"
#include "WiFiUtilities.h"
#include "SoundUtilities.h"

void micTask(void* parameter) {
  // Inicializar I2S
  setupI2S();
  setI2SPins();
  startI2SCapture();

  // Buffer de envío
  int16_t sendBuffer[I2S_BUFFER_LENGTH];

  while (true) {
    // Leer hasta llenar el buffer completo (bloque grande)
    size_t bytesRead = readI2SData();
    if (bytesRead == 0) {
      // Si no hay datos, pequeña pausa y continuar
      vTaskDelay(2);
      continue;
    }

    // Aplicar ganancia dinámica suave
    applyGain(bytesRead, GAIN_VALUE);

    int numSamples = bytesRead / sizeof(int16_t);
    int offset = 0;

    // Enviar todo el buffer por chunks grandes
    const int CHUNK_SAMPLES = 512;  // puedes ajustar según WebSocket
    while (offset < numSamples) {
      int chunkSize = min(CHUNK_SAMPLES, numSamples - offset);

      wsClient.sendBinary(
        (const char*)&audioBuffer[offset],
        chunkSize * sizeof(int16_t));

      offset += chunkSize;
    }

    // Pequeña pausa para no bloquear FreeRTOS
    vTaskDelay(1);
  }
}

void setup() {
  Serial.begin(BAUD);

  initWiFi();

  // Solo conectar WebSocket si WiFi se conectó correctamente
  if (WiFi.status() == WL_CONNECTED) {
    connectWebSocketServer();
  }

  xTaskCreatePinnedToCore(micTask, "micTask", 10000, NULL, 1, NULL, 0);
}

void loop() {
  wifiUtilitiesLoop();         // Atiende OTA o portal cautivo
  handleWebSocketReconnect();  // Mantiene conexión WS
}