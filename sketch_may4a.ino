#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_RELAY";
const char* password = "12345678";

WebServer server(80);

#define RELAY_PIN 26

bool relayState = false;

const int RELAY_ON = HIGH;
const int RELAY_OFF = LOW;

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <title>ESP32 Relay Control</title>
  <style>
    body {
      font-family: Arial;
      text-align: center;
      background: #f2f2f2;
      margin-top: 60px;
    }
    h1 {
      font-size: 32px;
    }
    .status {
      font-size: 24px;
      margin: 25px;
    }
    button {
      font-size: 30px;
      padding: 20px 50px;
      margin: 15px;
      border: none;
      border-radius: 15px;
      color: white;
    }
    .on {
      background: green;
    }
    .off {
      background: red;
    }
  </style>
</head>
<body>
  <h1>ESP32 Relay Control</h1>
  <div class="status">Relay status: <b>)rawliteral";

  html += relayState ? "ON" : "OFF";

  html += R"rawliteral(</b></div>

  <a href="/on"><button class="on">ON</button></a>
  <a href="/off"><button class="off">OFF</button></a>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void handleOn() {
  relayState = true;
  digitalWrite(RELAY_PIN, RELAY_ON);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff() {
  relayState = false;
  digitalWrite(RELAY_PIN, RELAY_OFF);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);

  // Виставляємо OFF ще до запуску Wi-Fi
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  WiFi.softAP(ssid, password);

  Serial.println("WiFi started");
  Serial.print("WiFi name: ");
  Serial.println(ssid);
  Serial.print("Password: ");
  Serial.println(password);
  Serial.print("Open in browser: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}