#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ==== Pines I2S ====
#define I2S_SD   10   // pin de datos
#define I2S_WS   11   // pin word select (LRCLK)
#define I2S_SCK  12   // pin bit clock
#define I2S_PORT I2S_NUM_0
#define LR       -1   // no usado (tierra)

// ==== UART ====
#define BAUD 9600

// ==== Audio ====
#define I2S_BUFFER_LENGTH 256   // muestras por buffer, mayor para WebSocket
#define BUFFER_CNT 10            // buffers DMA (coincide con el primer sketch)
#define SAMPLE_RATE 44100
#define GAIN_VALUE 3.0f          // ganancia fija inicial
#define AUDIO_SHIFT 12           // escalado de 32→16 bits
#define AUDIO_TARGET_PEAK 30000.0f  // objetivo de normalización
#define AUDIO_MAX_GAIN 20.0f        // límite máximo de ganancia
const int CHUNK_SAMPLES = 256;

#define I2S_BUFFER_COUNT 8

// ==== WiFi ====
#define WIFI_SSID     "*****"
#define WIFI_PASSWORD "*****"

// ==== LED ====
#define NEOPIXEL_PIN 38

// ==== WebSocket ====
extern char WEBSOCKET_SERVER_HOST[32];
extern String wssHost;

const uint16_t WEBSOCKET_SERVER_PORT = 80;
const unsigned long WEBSOCKET_RECONNECT_INTERVAL_MS = 3000;

#endif