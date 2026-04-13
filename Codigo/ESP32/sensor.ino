#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "rilabsoft";
const char* password = "campusjalpa";

String serverName = "http://10.10.14.162:3000/api/lecturas";

void setup() {

  Serial.begin(115200);

  WiFi.begin(ssid, password);

  Serial.print("Conectando");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado");
  Serial.println(WiFi.localIP());

  dht.begin();
}

void loop() {

  if (WiFi.status() == WL_CONNECTED) {

    float temperatura = dht.readTemperature();
    float humedad = dht.readHumidity();

    if (isnan(temperatura) || isnan(humedad)) {
      Serial.println("Error leyendo sensor");
      return;
    }

    HTTPClient http;

    http.begin(serverName);
    http.addHeader("Content-Type", "application/json");

    String json = "{";
    json += "\"sensorId\":\"Javier\",";
    json += "\"temperatura\":" + String(temperatura) + ",";
    json += "\"humedad\":" + String(humedad) + ",";
    json += "\"ubicacion\":\"Laboratorio IoT\"";
    json += "}";

    Serial.println(json);
    int httpResponseCode = http.POST(json);

    Serial.print("Código HTTP: ");
    Serial.println(httpResponseCode);

    http.end();
  }

  delay(10000);
}
