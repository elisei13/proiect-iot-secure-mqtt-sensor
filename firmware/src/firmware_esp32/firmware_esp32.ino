#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "secrets.h"

#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
WiFiClientSecure espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.print("Conectare la Wi-Fi: ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi conectat! IP: " + WiFi.localIP().toString());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectare la broker MQTTS (port 8883)...");
    bool connected;

    // Dacă avem user/parolă configurate (pentru serverul Colegului B)
    if (strlen(MQTT_USER) > 0) {
      connected = client.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASSWORD);
    } else {
      // Conectare fără user/parolă (pentru test.mosquitto.org)
      connected = client.connect(MQTT_CLIENT_ID);
    }

    if (connected) {
      Serial.println(" CONECTAT SECURIZAT (TLS)!");
    } else {
      char err_buf[100];
      espClient.lastError(err_buf, sizeof(err_buf));
      Serial.print("Detalii eroare TLS: ");
      Serial.println(err_buf);
      Serial.print(" Esuat, cod eroare=");
      Serial.print(client.state());
      Serial.println(" -> Reincerc in 5 secunde...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  setup_wifi();

  // Configurăm certificatul CA pentru verificarea identității serverului
  espClient.setCACert(ROOT_CA);
  client.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  delay(5000);  // Trimite date la fiecare 5 secunde

  float umiditate = dht.readHumidity();
  float temperatura = dht.readTemperature();

  if (isnan(umiditate) || isnan(temperatura)) {
    Serial.println("Eroare citire DHT22!");
    return;
  }

  // Construim mesajul în format JSON
  String payload = "{\"temperatura\": " + String(temperatura, 1) + ", \"umiditate\": " + String(umiditate, 1) + "}";

  Serial.print("Trimit pe topic [" + String(MQTT_TOPIC) + "]: ");
  Serial.println(payload);

  client.publish(MQTT_TOPIC, payload.c_str());
}