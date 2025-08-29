#include "SoundUtilities.h"

// Buffers de audio
int32_t rawBuffer[I2S_BUFFER_LENGTH];
int16_t audioBuffer[I2S_BUFFER_LENGTH];

// Ganancia dinámica
float lastGain = 1.0f;

// ==== Inicializa I2S ====
void setupI2S() {
  i2s_mode_t mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX);

  const i2s_config_t i2s_config = {
    .mode = mode,
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = (i2s_comm_format_t)(I2S_COMM_FORMAT_I2S | I2S_COMM_FORMAT_I2S_MSB),
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = I2S_BUFFER_COUNT,
    .dma_buf_len = I2S_BUFFER_LENGTH,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
  };

  esp_err_t err = i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
  if (err != ESP_OK) {
    Serial.printf("Error I2S install: %d\n", err);
  }
}

// ==== Configura pines I2S ====
void setI2SPins() {
  const i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SCK,
    .ws_io_num = I2S_WS,
    .data_out_num = -1,
    .data_in_num = I2S_SD
  };
  i2s_set_pin(I2S_PORT, &pin_config);
}

// ==== Inicia captura I2S ====
void startI2SCapture() {
  i2s_start(I2S_PORT);
}

// ==== Lee datos del micrófono ====
/*size_t readI2SData() {
    size_t bytesRead = 0;

    // Leer con timeout corto para no bloquear
    esp_err_t result = i2s_read(
        I2S_PORT,
        rawBuffer,
        I2S_BUFFER_LENGTH * sizeof(int32_t),
        &bytesRead,
        10 / portTICK_PERIOD_MS
    );

    if (result != ESP_OK || bytesRead == 0) {
        return 0;
    }

    int samples = bytesRead / sizeof(int32_t);
    for (int i = 0; i < samples; i++) {
        audioBuffer[i] = (int16_t)(rawBuffer[i] >> AUDIO_SHIFT);
    }

    return samples * sizeof(int16_t);
}*/
size_t readI2SData() {
  size_t bytesRead = 0;

  // Leer solo I2S_BUFFER_LENGTH muestras (tramo pequeño)
  esp_err_t result = i2s_read(
    I2S_PORT,
    rawBuffer,
    I2S_BUFFER_LENGTH * sizeof(int32_t),
    &bytesRead,
    portMAX_DELAY);

  if (result != ESP_OK || bytesRead == 0) {
    return 0;
  }

  int samples = bytesRead / sizeof(int32_t);

  // Convertir 32 → 16 bits
  for (int i = 0; i < samples; i++) {
    audioBuffer[i] = (int16_t)(rawBuffer[i] >> AUDIO_SHIFT);
  }

  // Devuelve exactamente las muestras leídas en bytes
  return samples * sizeof(int16_t);
}

// ==== Ganancia dinámica suave ====
void applyDynamicGain(size_t bytesRead) {
  if (!bytesRead) return;

  int numSamples = bytesRead / sizeof(int16_t);
  int16_t maxSample = 1;

  for (int i = 0; i < numSamples; i++) {
    int16_t absS = abs(audioBuffer[i]);
    if (absS > maxSample) maxSample = absS;
  }

  float targetGain = (float)AUDIO_TARGET_PEAK / maxSample;
  if (targetGain > AUDIO_MAX_GAIN) targetGain = AUDIO_MAX_GAIN;
  if (targetGain < 1.0f) targetGain = 1.0f;

  lastGain = lastGain * 0.9f + targetGain * 0.1f;

  for (int i = 0; i < numSamples; i++) {
    int32_t amplified = (int32_t)(audioBuffer[i] * lastGain);
    if (amplified > 32767) amplified = 32767;
    if (amplified < -32768) amplified = -32768;
    audioBuffer[i] = (int16_t)amplified;
  }
}

// ==== Ganancia manual ====
void applyGain(size_t bytesRead, float gain) {
  int numSamples = bytesRead / sizeof(int16_t);
  for (int i = 0; i < numSamples; i++) {
    int32_t amplified = (int32_t)(audioBuffer[i] * gain);
    if (amplified > 32767) amplified = 32767;
    if (amplified < -32768) amplified = -32768;
    audioBuffer[i] = (int16_t)amplified;
  }
}

// ==== Depuración ====
void debugPrintBuffer(size_t bytesRead) {
  if (!bytesRead) return;
  int numSamples = bytesRead / sizeof(int16_t);
  Serial.print("Audio samples: ");
  for (int i = 0; i < 10 && i < numSamples; i++) {
    Serial.print(audioBuffer[i]);
    Serial.print(" ");
  }
  Serial.println();
}