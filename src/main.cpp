#include "WiFi.h"
#include <WebServer.h>
#include <DHTesp.h> 

#define PIN_TRIG 5
#define PIN_ECHO 18
#define DHT_PIN 15

#define LED_GAMER_AZUL 34
#define LED_GAMER_VERMELHO 35
#define LED_GAMER_AMARELO 32
#define LED_GAMER_LARANJA 16
#define LED_GAMER_CIANO 17

DHTesp dhtSensor;
WebServer server(80);

float temperaturaAtual = 0;
float umidadeAtual = 0;
int distanciaAtual = 0;

void handleSensores() {
  String html = "<html><body>";
  html += "<h1>Sensores IoT</h1>";
  html += "<h2>Temperatura: " + String(temperaturaAtual) + " C</h2>";
  html += "<h2>Umidade: " + String(umidadeAtual) + " %</h2>";
  html += "<h2>Distancia: " + String(distanciaAtual) + " cm</h2>";
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  Serial.println("Initializing WiFi...");
  WiFi.mode(WIFI_STA);
  Serial.println("Setup done!");

  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);
  
  server.on("/sensores", handleSensores);
  server.begin();
  Serial.println("Servidor web iniciado na porta 80");
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  pinMode(LED_GAMER_AZUL, OUTPUT);
  pinMode(LED_GAMER_VERMELHO, OUTPUT);
  pinMode(LED_GAMER_AMARELO, OUTPUT);
  pinMode(LED_GAMER_LARANJA, OUTPUT);
  pinMode(LED_GAMER_CIANO, OUTPUT);
}

void resetaLeds(){
  digitalWrite(LED_GAMER_AZUL, LOW);
  digitalWrite(LED_GAMER_VERMELHO, LOW);
  digitalWrite(LED_GAMER_AMARELO, LOW);
}

void resetaLedsDistancia(){
  digitalWrite(LED_GAMER_LARANJA, LOW);
  digitalWrite(LED_GAMER_CIANO, LOW);
}

void acendeLeds(double temperatura) {
  resetaLeds();

  if (temperatura < 10) {
    digitalWrite(LED_GAMER_AZUL, HIGH);   
  }
  else if (temperatura >= 10 && temperatura < 27) { 
    digitalWrite(LED_GAMER_AMARELO, HIGH);
  }
  else {
    digitalWrite(LED_GAMER_VERMELHO, HIGH);
  }
}

void acendeLedsDistancia(double distancia) {
  resetaLedsDistancia();

  if (distancia >= 1 && distancia <= 3.9) {
    digitalWrite(LED_GAMER_CIANO, HIGH);
  }

  if (distancia < 1) {
    digitalWrite(LED_GAMER_CIANO, HIGH);
    digitalWrite(LED_GAMER_LARANJA, HIGH);
    Serial.println("Cuidado muito perto do obstáculo");
  }
}

void loop() {
  server.handleClient();
  
  TempAndHumidity data = dhtSensor.getTempAndHumidity();
  acendeLeds(data.temperature);

  temperaturaAtual = data.temperature;
  umidadeAtual = data.humidity;

  String temperature = String(data.temperature, 2) + "°C";  
  String humidity = String(data.humidity, 1) + "%";          

  Serial.println("Temperatura: " + temperature);
  Serial.println("Umidade: " + humidity);

  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  int duration = pulseIn(PIN_ECHO, HIGH);
  distanciaAtual = duration / 58;  
  
  Serial.print("Distância em CM: ");
  Serial.println(distanciaAtual);

  double distanciaMetros = (duration / 58.0) / 100.0;  

  acendeLedsDistancia(distanciaMetros);  

  delay(2000);

  Serial.println("Scanning...");

  int n = WiFi.scanNetworks();
  Serial.println("Scan done!");
  if (n == 0) {
    Serial.println("No networks found.");
  } else {
    Serial.println();
    Serial.print(n);
    Serial.println(" networks found");
    for (int i = 0; i < n; ++i) {
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(")");
      Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " " : "*");
      delay(10);
    }
  }
  Serial.println("");

  delay(5000);
}