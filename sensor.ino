#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

// --- Configuração DHT11 ---
#define DHTPIN D1       // GPIO5 (D1 no NodeMCU)
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// --- Configuração LDR ---
#define LDRPIN A0       // entrada analógica do ESP-12E

// --- Configuração Wi-Fi ---
const char* ssid = "GuardioesdaGalaxia_5G";
const char* password = "Falcon9!9!";

// --- Configuração MQTT ---
const char* mqtt_server = "192.168.1.100";  // IP do broker MQTT
WiFiClient espClient;
PubSubClient client(espClient);

// --- Funções ---
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando ao MQTT...");
    if (client.connect("ESP12EClient")) {
      Serial.println("conectado");
    } else {
      Serial.print("falhou, rc=");
      Serial.print(client.state());
      Serial.println(" tentando novamente em 5s");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  delay(2000);

  // --- Leitura do DHT11 ---
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Falha ao ler DHT11!");
    return;
  }

  // --- Leitura do LDR ---
  int ldrValue = analogRead(LDRPIN);

  // --- Debug Serial ---
  Serial.print("Umidade: ");
  Serial.print(h);
  Serial.print(" %\t");
  Serial.print("Temperatura: ");
  Serial.print(t);
  Serial.print(" *C\t");
  Serial.print("Luminosidade: ");
  Serial.println(ldrValue);

  // --- Envio MQTT ---
  char msg[150];
  snprintf(msg, sizeof(msg),
           "{\"temperatura\":%.2f, \"umidade\":%.2f, \"ldr\":%d}",
           t, h, ldrValue);

  client.publish("casa/sala/sensores", msg);
}
