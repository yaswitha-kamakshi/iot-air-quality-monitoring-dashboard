#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

#define DHTPIN   4
#define DHTTYPE  DHT22
#define GAS_PIN  34      // pot 1 = MQ-135 stand-in
#define PM_PIN   35      // pot 2 = PM2.5 stand-in
#define LED_PIN  2

const char* ssid        = "Wokwi-GUEST";
const char* mqtt_server = "broker.hivemq.com";
const char* TOPIC       = "airq-vizag-7392/node1/data";   // must match Node-RED topic

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastSend = 0;

void connectWiFi() {
  WiFi.begin(ssid, "", 6);
  while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print("."); }
  Serial.println("\nWiFi connected");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("MQTT connecting...");
    if (client.connect("AirNode1-sim-vizag7392")) Serial.println("ok");
    else { Serial.println("retry"); delay(2000); }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();
  connectWiFi();
  client.setServer(mqtt_server, 1883);
  client.setKeepAlive(120);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  if (millis() - lastSend >= 5000) {
    lastSend = millis();

    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) { Serial.println("DHT read failed"); return; }

    int gas    = map(analogRead(GAS_PIN), 0, 4095, 0, 500);   // gas index 0-500
    float pm25 = analogRead(PM_PIN) * 300.0 / 4095.0;          // 0-300 ug/m3
    float pm10 = pm25 * 1.6;                                   // simulated relation

    bool alert = (pm25 > 100 || gas > 250);
    digitalWrite(LED_PIN, alert ? HIGH : LOW);

    char payload[200];
    snprintf(payload, sizeof(payload),
      "{\"temp\":%.1f,\"hum\":%.1f,\"gas\":%d,\"pm25\":%.1f,\"pm10\":%.1f}",
      t, h, gas, pm25, pm10);

    client.publish(TOPIC, payload);
    Serial.println(payload);
  }
}
