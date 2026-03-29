#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "DHT.h"

// WiFi credentials
const char* ssid = "MonaConnect";
const char* password = "";

// ---------------- API ----------------
const char* serverName = "https://ecse3038-lab5-tester-2026.onrender.com/api/sensor";
const char* apiKey = "Gracy#6368";

// -DHT22 Setup
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// TIMING Control
unsigned long lastTime = 0;
unsigned long interval = 3000;

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n WiFi Connected!");
  Serial.println(WiFi.localIP());

  dht.begin();
}

// LOOP 
void loop() {

  if ((millis() - lastTime) > interval) {

    lastTime = millis();

    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi connection lost. Reconnecting...");
      WiFi.begin(ssid, password);
      return;
    }

    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();

    // Not a Number ??
    if (isnan(temp) || isnan(hum)) {
      Serial.println("Invalid sensor reading");
      return;
    }

    Serial.println("Reading Sensor...");
    Serial.print("Temp: "); Serial.println(temp);
    Serial.print("Humidity: "); Serial.println(hum);

    HTTPClient http;
    http.begin(serverName);

    http.addHeader("Content-Type", "application/json");
    http.addHeader("api-key", apiKey);

    StaticJsonDocument<200> doc;
    doc["sensor_type"] = "DHT22";

    JsonObject values = doc.createNestedObject("values");
    values["temperature"] = temp;
    values["humidity"] = hum;

    String jsonString;
    serializeJson(doc, jsonString);

    Serial.println("Sending:");
    Serial.println(jsonString);

    int httpResponseCode = http.POST(jsonString);

    Serial.print("Response Code: ");
    Serial.println(httpResponseCode);

    if (httpResponseCode > 0) {
      String response = http.getString();
Serial.println("Server Response:");
Serial.println(response);
    } else {
      Serial.print("Error: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  }
}