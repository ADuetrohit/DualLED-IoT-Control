#include <ESP8266WiFi.h>
#include <pgmspace.h>

// WiFi credentials
const char* ssid = "NOKIA 3310";
const char* password = "123456987";

// LED pins
const int led1 = D1; // GPIO5
const int led2 = D2; // GPIO4

WiFiServer server(80);

// State variables
bool led1State = false;
bool led2State = false;
bool blinkAlt = false;

// Store HTML page in Flash
const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html>
<head>
  <title>ESP8266 LED Control</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial; text-align: center; background-color: #f0f0f0; }
    h2 { color: #333; }
    button { font-size: 20px; padding: 10px 20px; margin: 5px; border-radius: 10px; cursor: pointer; }
    .on { background-color: #4CAF50; color: white; }
    .off { background-color: #f44336; color: white; }
    .blink { background-color: #ff9800; color: white; }
  </style>
</head>
<body>
  <h2>ESP8266 LED Control</h2>
  <p>
    <a href="/LED1ON"><button class="on">LED1 ON</button></a>
    <a href="/LED1OFF"><button class="off">LED1 OFF</button></a>
  </p>
  <p>
    <a href="/LED2ON"><button class="on">LED2 ON</button></a>
    <a href="/LED2OFF"><button class="off">LED2 OFF</button></a>
  </p>
  <p>
    <a href="/BLINKALT"><button class="blink">Alternate Blink</button></a>
  </p>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(9600);
  delay(1000);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);

  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    String request = client.readStringUntil('\r');
    client.flush();

    // Handle requests
    if (request.indexOf("/LED1ON") != -1) { led1State = true; blinkAlt = false; }
    if (request.indexOf("/LED1OFF") != -1) { led1State = false; blinkAlt = false; }
    if (request.indexOf("/LED2ON") != -1) { led2State = true; blinkAlt = false; }
    if (request.indexOf("/LED2OFF") != -1) { led2State = false; blinkAlt = false; }
    if (request.indexOf("/BLINKALT") != -1) { blinkAlt = true; }

    // Send HTML page
    client.println(F("HTTP/1.1 200 OK"));
    client.println(F("Content-Type: text/html"));
    client.println(F("Connection: close"));
    client.println();
    client.println(FPSTR(HTML_PAGE));
  }

  // Update LEDs
  if (blinkAlt) {
    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
    delay(500);
    digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH);
    delay(500);
  } else {
    digitalWrite(led1, led1State ? HIGH : LOW);
    digitalWrite(led2, led2State ? HIGH : LOW);
  }
}
