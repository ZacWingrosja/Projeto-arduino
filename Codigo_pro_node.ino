#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <ESP8266WebServer.h>

ESP8266WebServer server(80);
int servoState = 180; 

unsigned long ultimoComando = 0;

const long delayComando = 1000;



// --- Funções web ---


void handleMover() {
  if (millis() - ultimoComando > delayComando) {
    if (servoState == 180) {
      servoState = 90;
    } else {
      servoState = 180;
    }
    
    Serial.write('M');
    
    ultimoComando = millis();
  }
  
  server.sendHeader("Location", "/");
  server.send(302, "text/plain", "");
}

void handleRoot() {
  String html = R"rawliteral(
    <!DOCTYPE html>
    <html lang="pt-br">
    <head>
      <meta charset="UTF-8">
      <meta name="viewport" content="width=device-width, initial-scale=1.0">
      <title>Controle do Portão</title>
      <style>
        :root { --base-color: #ffffff; --base-variant: #e8e9ed; --text-color: #111528; --secondary-text: #232738; --primary-color: #3a435d; --accent-color: #0071ff; --cor-botao-aberto: #2ecc71; --cor-botao-fechado: #e74c3c; }
        body.darkmode { --base-color: #070b1d; --base-variant: #101425; --text-color: #ffffff; --secondary-text: #a4a5b8; }
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body { min-height: 100vh; background-color: var(--base-color); color: var(--text-color); font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif; text-align: center; padding: 1em; transition: background-color 0.3s, color 0.3s; }
        h1 { font-size: 1.8rem; color: var(--text-color); margin-top: 70px; }
        #theme-switch { height: 50px; width: 50px; border: none; padding: 0; border-radius: 50%; background-color: var(--base-variant); display: flex; justify-content: center; align-items: center; position: fixed; top: 20px; right: 20px; cursor: pointer; }
        #theme-switch svg { fill: var(--text-color); }
        #theme-switch svg:last-child { display: none; }
        .darkmode #theme-switch svg:first-child { display: none; }
        .darkmode #theme-switch svg:last-child { display: block; }
        .button { display: inline-block; border: none; border-radius: 8px; color: white; padding: 16px 40px; text-decoration: none; font-size: 24px; margin-top: 10px; margin-bottom: 30px; cursor: pointer; }
        .button.aberto { background-color: var(--cor-botao-aberto); }
        .button.fechado { background-color: var(--cor-botao-fechado); }
      </style>
    </head>
    <body>
      <button id="theme-switch"><svg xmlns="http://www.w3.org/2000/svg" height="24px" viewBox="0 -960 960 960" width="24px"><path d="M480-120q-150 0-255-105T120-480q0-150 105-255t255-105q14 0 27.5 1t26.5 3q-41 29-65.5 75.5T444-660q0 90 63 153t153 63q55 0 101-24.5t75-65.5q2 13 3 26.5t1 27.5q0 150-105 255T480-120Z"/></svg><svg xmlns="http://www.w3.org/2000/svg" height="24px" viewBox="0 -960 960 960" width="24px"><path d="M480-280q-83 0-141.5-58.5T280-480q0-83 58.5-141.5T480-680q83 0 141.5 58.5T680-480q0 83-58.5 141.5T480-280ZM200-440H40v-80h160v80Zm720 0H760v-80h160v80ZM440-760v-160h80v160h-80Zm0 720v-160h80v160h-80ZM256-650l-101-97 57-59 96 100-52 56Zm492 496-97-101 53-55 101 97-57 59Zm-98-550 97-101 59 57-100 96-56-52ZM154-212l101-97 55 53-97 101-59-57Z"/></svg></button>
      <h1>Controle da Garagem</h1>
      <div>
  )rawliteral";

  // --- LÓGICA DINÂMICA DO BOTÃO ---
  // O NodeMCU verifica sua própria memória para decidir qual botão mostrar.
  if (servoState == 180) { // Se está "fechado"
    html += "<a href='/mover'><button class='button aberto'>Abrir</button></a>";
  } else { // Se está "aberto"
    html += "<a href='/mover'><button class='button fechado'>Fechar</button></a>";
  }
  // --- FIM DA LÓGICA DINÂMICA ---

  html += R"rawliteral(
      </div>
      <script>
        const themeSwitch = document.getElementById('theme-switch');
        const body = document.body;
        const enableDarkmode = () => { body.classList.add('darkmode'); localStorage.setItem('darkmode', 'active'); };
        const disableDarkmode = () => { body.classList.remove('darkmode'); localStorage.setItem('darkmode', null); };
        if (localStorage.getItem('darkmode') === 'active') { enableDarkmode(); }
        themeSwitch.addEventListener('click', () => {
          let darkmode = localStorage.getItem('darkmode');
          (darkmode !== 'active') ? enableDarkmode() : disableDarkmode();
        });
      </script>
    </body>
    </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

void setup() {
  // A velocidade da conversa com o Arduino deve ser a mesma do AltSoftSerial
  Serial.begin(9600);
  
  WiFiManager wm;
  if (!wm.autoConnect("PortalDoPortao", "senha123")) {
    ESP.restart();
  }
  
  Serial.print("NodeMCU conectado! IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/mover", handleMover); // Define a ação para o clique do botão
  server.begin();
  Serial.println("Servidor Web pronto.");
}

void loop() {
  server.handleClient();
}