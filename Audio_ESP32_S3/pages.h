#ifndef PAGES_H
#define PAGES_H

#include <Arduino.h>

// --- Estilos CSS Comunes ---
const char COMMON_STYLES[] PROGMEM = R"rawliteral(
  body {
    background: #f0f4f8;
    font-family: Arial, sans-serif;
    display: flex;
    height: 100vh;
    margin: 0;
    justify-content: center;
    align-items: center;
  }
  .container {
    background: white;
    padding: 24px 32px;
    border-radius: 8px;
    box-shadow: 0 4px 8px rgb(0 0 0 / 0.1);
    width: 90%;
    max-width: 400px;
    text-align: center;
  }
  h2 {
    margin-bottom: 16px;
    color: #333;
  }
  select, input[type="password"], input[type="submit"] {
    width: 100%;
    padding: 10px;
    margin-top: 12px;
    border: 1px solid #ccc;
    border-radius: 4px;
    font-size: 1rem;
  }
  input[type="submit"] {
    background-color: #0078D7;
    color: white;
    font-weight: bold;
    cursor: pointer;
    margin-top: 20px;
  }
  input[type="submit"]:hover {
    background-color: #005a9e;
  }
)rawliteral";

// Contenido HTML para la página de configuración WiFi (portal cautivo)
const char CONFIG_PAGE_HTML_PART1[] PROGMEM = R"rawliteral(
  <!DOCTYPE html>
  <html lang="es">
  <head>
    <meta charset="UTF-8" />
    <meta name="viewport" content="width=device-width, initial-scale=1" />
    <title>Configurar WiFi</title>
    <style>
)rawliteral"; // <--- Finaliza aqui para que puedas insertar COMMON_STYLES

const char CONFIG_PAGE_HTML_PART1_b[] PROGMEM = R"rawliteral(
    </style>
  </head>
  <body>
    <div class="container">
      <h2>Configurar WiFi</h2>
      <form action="/save" method="POST">
        <label for="ssid">Selecciona la red WiFi:</label><br />
        <select id="ssid" name="ssid" required>
)rawliteral";

const char CONFIG_PAGE_HTML_PART2[] PROGMEM = R"rawliteral(
        </select>
        <label for="pass">Contraseña:</label><br />
        <input type="password" id="pass" name="pass" placeholder="Introduce la contraseña" required />
        <input type="submit" value="Guardar y Conectar" />
      </form>
    </div>
  </body>
  </html>
)rawliteral";

// Contenido HTML para la página de "Conectando..."
const char CONNECTING_PAGE_HTML[] PROGMEM = R"rawliteral(
  <!DOCTYPE html>
  <html lang="es">
  <head>
    <meta charset="UTF-8" />
    <title>Conectando</title>
    <style>
      body {
        font-family: Arial, sans-serif;
        text-align:center;
        padding: 40px;
        background: #f0f4f8;
        display: flex;
        height: 100vh;
        margin: 0;
        justify-content: center;
        align-items: center;
        flex-direction: column;
      }
      h3 {
          color: #333;
      }
      p {
          color: #555;
      }
    </style>
  </head>
  <body>
    <h3>Conectando a nueva red...</h3>  
    <p>Si no conecta, reinicia el dispositivo manualmente.</p>
  </body>
  </html>
)rawliteral";

#endif