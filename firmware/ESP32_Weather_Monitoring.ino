#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// ---------- Settings (edit these) ----------
const char* WIFI_SSID  = "name";
const char* WIFI_PASS  = "password";
const char* SERVER_URL = "Enter your IP Address";  // laptop IP running app.py

// Pin Definitions
#define DHTPIN 4       // Bare DHT11 Pin 2 (DATA)
#define DHTTYPE DHT11
#define MQ135PIN 34    // MQ-135 Analog Output (AO) -> D34 (GPIO 34)
#define RAINPIN 35     // Rain Sensor Analog Output (AO) -> D35 (GPIO 35)

DHT dht(DHTPIN, DHTTYPE);

// ---------- WiFi ----------
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.print("Connecting to WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 40) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected. ESP32 IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nWiFi failed, will retry");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(DHTPIN, INPUT_PULLUP);
  dht.begin();

  Serial.println("================================================");
  Serial.println("   IoT Weather & Air Quality Monitoring System  ");
  Serial.println("================================================");
  connectWiFi();
  delay(2000);
}

void loop() {
  connectWiFi();   // reconnect if WiFi drops

  // 1. Read Sensors
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int airQualityRaw = analogRead(MQ135PIN);
  int rainRaw = analogRead(RAINPIN);

  // 2. Display Temperature & Humidity (DHT11)
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Temperature    : Sensor Error (Hardware Fault)");
    Serial.println("Humidity       : Sensor Error (Hardware Fault)");
  } else {
    Serial.print("Temperature    : ");
    Serial.print(temperature, 1);
    Serial.println(" C");

    Serial.print("Humidity       : ");
    Serial.print(humidity, 1);
    Serial.println(" %");
  }

  // 3. Display Air Quality (MQ-135)
  Serial.print("Air Quality    : ");
  Serial.print(airQualityRaw);
  if (airQualityRaw < 100) {
    Serial.println(" (Good)");
  } else if (airQualityRaw < 300) {
    Serial.println(" (Moderate)");
  } else {
    Serial.println(" (Poor / Smoke Detected!)");
  }

  // 4. Display Rain Status (Rain Sensor)
  Serial.print("Rain Status    : ");
  Serial.print(rainRaw);
  if (rainRaw < 1500) {
    Serial.println(" (Heavy Rain)");
  } else if (rainRaw < 3000) {
    Serial.println(" (Light Rain)");
  } else {
    Serial.println(" (Dry)");
  }

  // 5. Send to the server (skip if the DHT11 gave an error)
  if (!isnan(temperature) && !isnan(humidity) && WiFi.status() == WL_CONNECTED) {

    // server understands "Rain" or "Dry"
    const char* rain = (rainRaw < 3000) ? "Rain" : "Dry";

    char body[160];
    snprintf(body, sizeof(body),
             "{\"temperature\":%.1f,\"humidity\":%.1f,\"pressure\":0,\"rain\":\"%s\",\"air_quality\":%d}",
             temperature, humidity, rain, airQualityRaw);

    HTTPClient http;
    http.begin(SERVER_URL);
    http.addHeader("Content-Type", "application/json");
    http.setTimeout(5000);
    int code = http.POST(body);
    Serial.print("Sent: ");
    Serial.println(body);
    Serial.print("Server response: ");
    Serial.println(code);   // 200 means success
    http.end();
  }

const char* s0_hum  = (humidity >= 85.0)    ? "10" : (humidity >= 70.0)    ? "01" : "00";
  const char* s1_temp = (temperature >= 40.0) ? "10" : (temperature >= 33.0) ? "01" : "00";
  const char* s2_rain = (rainRaw < 1500)      ? "10" : (rainRaw < 3000)      ? "01" : "00";
  const char* s3_gas  = (airQualityRaw >= 2200) ? "10" : (airQualityRaw >= 1300) ? "01" : "00";

  Serial.print("VERILOG_BITS:");
  Serial.print(s3_gas);
  Serial.print(s2_rain);
  Serial.print(s1_temp);
  Serial.println(s0_hum);

  Serial.println("------------------------------------------------");
  delay(2000);
}