# SilenceESP32-S3 - Streaming de Audio en Tiempo Real

Este proyecto permite capturar audio desde el micrófono MEMS del ESP32-S3 y transmitirlo en tiempo real vía **WebSocket**. Incluye manejo de WiFi, portal AP para configuración, OTA y control de ganancia dinámica. Todo está modularizado para mantener el código limpio y escalable.

## 🔹 Conexiones INMP441 → ESP32-S3

| Pin INMP441 | Pin ESP32-S3 | Señal / Función |
|-------------|--------------|----------------|
| VDD         | 3.3V         | Alimentación |
| GND         | GND          | Tierra |
| SD          | GPIO25       | Datos de audio (I2S Data) |
| SCK         | GPIO27       | Reloj de bits I2S (BCLK) |
| WS          | GPIO26       | Word Select / Frame Sync (LRCLK) |


## 🔹 Estructura del Proyecto
```mermaid
graph TD
    A[src] --> B[config.h]
    A --> C[SoundUtilities.h/.cpp]
    A --> D[WiFiUtilities.h/.cpp]
    A --> E[main.ino]

    B --> B1[Pines, constantes y parámetros]
    C --> C1[Captura I2S, buffers, ganancia, depuración]
    D --> D1[WiFi STA/AP, portal cautivo, OTA, WebSocket]
    E --> E1[Setup y loop principal, creación de tareas]
```

## 🔹 Funcionalidades

### Audio
- Captura desde I2S en bloques completos.  
- Aplica **ganancia dinámica** o manual a las muestras.  
- Envía datos en **chunks grandes** por WebSocket para minimizar cortes.

### Conectividad
- Intenta **conexión automática a WiFi** con credenciales guardadas.  
- Si falla, activa **punto de acceso (AP)** y portal cautivo para ingresar SSID/Password.  
- Conecta y mantiene un **WebSocket** activo, con reconexión automática.  
- Permite **actualizar host WebSocket dinámicamente** vía endpoint HTTP.

### OTA
- Habilita **actualizaciones Over-The-Air** si WiFi está conectado.  
- Reporta progreso, errores y eventos de actualización.

### Memoria Persistente
- Usa **Preferences** para guardar credenciales WiFi y host WS.  
- Permite leer/escribir de manera segura.

---

## 🔹 Flujo General del Proyecto

```mermaid
flowchart TD
    A[Inicio ESP32] --> B{¿SSID guardado?}
    B -- Sí --> C[Intentar conexión WiFi STA]
    B -- No --> D[Activar AP y portal cautivo]
    C --> E{Conectado?}
    E -- Sí --> F[Configurar OTA y cargar host WS]
    E -- No --> D
    D --> G[Escanear redes WiFi]
    G --> H[Formulario HTML con opciones]
    H --> I[Guardar credenciales y host WS]
    I --> J[Reiniciar ESP32]
    F --> K[Conectar WebSocket]
    K --> L{WS Conectado?}
    L -- Sí --> M[Streaming de Audio Activo]
    L -- No --> N[Reintentar reconexión WS periódica]
```

## 🔹 Firma del Proyecto

<p align="center">
💻 Proyecto desarrollado y mantenido por Andragonix
</p>
