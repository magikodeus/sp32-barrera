#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

const char* ssid     = "TU_WIFI";
const char* password = "TU_CLAVE";
const char* apiKey   = "TU_WRITE_API_KEY";

#define DHTPIN 4
#define DHTTYPE DHT22
#define TRIG_PIN 12
#define ECHO_PIN 14

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  while (WiFi.status() != WL_CONNECTED) delay(500);
}

void loop() {
  float humedad = dht.readHumidity();
  float temperatura = dht.readTemperature();

  // Medir distancia
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duracion = pulseIn(ECHO_PIN, HIGH);
  float distancia = duracion * 0.034 / 2;

  // Enviar a ThingSpeak
  String url = "http://api.thingspeak.com/update?api_key=";
  url += apiKey;
  url += "&field1=" + String(distancia);
  url += "&field2=" + String(humedad);
  url += "&field3=" + String(temperatura);

  HTTPClient http;
  http.begin(url);
  http.GET();
  http.end();

  delay(20000); // ThingSpeak acepta 1 envío cada 15s en plan gratuito
}