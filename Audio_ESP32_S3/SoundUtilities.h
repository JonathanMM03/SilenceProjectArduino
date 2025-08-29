#ifndef SOUND_UTILITIES_H
#define SOUND_UTILITIES_H

#include <Arduino.h>
#include <driver/i2s.h>
#include "config.h"

// Buffers de audio
extern int32_t rawBuffer[I2S_BUFFER_LENGTH];    // crudo 32 bits
extern int16_t audioBuffer[I2S_BUFFER_LENGTH];  // procesado 16 bits

// Ganancia dinámica
extern float lastGain;

// ==== I2S ====
void setupI2S();
void setI2SPins();
void startI2SCapture();
size_t readI2SData();

// ==== Ganancia ====
void applyDynamicGain(size_t bytesRead);
void applyGain(size_t bytesRead, float gain);

// ==== Depuración ====
void debugPrintBuffer(size_t bytesRead);

#endif