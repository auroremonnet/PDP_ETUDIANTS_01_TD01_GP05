#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>

#define CAPTEUR 33
#define LED 26
#define DHTTYPE DHT11

DHT dht(CAPTEUR, DHTTYPE);

// Temps de sommeil en secondes
#define TIME_TO_SLEEP 5 
// Facteur de conversion de microsecondes en secondes
#define uS_TO_S_FACTOR 1000000ULL 

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  dht.begin();

  Serial.println("\n--- Réveil de l'ESP32 ---");

  // On attend un court instant que le capteur soit prêt
  delay(2000); 

  // Lecture des données
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Erreur de lecture du DHT11 !");
  } else {
    Serial.print("Humidité: "); Serial.print(h);
    Serial.print("% | Température: "); Serial.print(t);
    Serial.println("°C");
  }

  // Configuration du réveil après 5 secondes
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  
  Serial.println("Entrée en mode Deep Sleep pour 5s...");
  Serial.flush(); // On s'assure que le message est bien envoyé avant de dormir
  
  esp_deep_sleep_start();
}

void loop() {
  // Cette partie ne sera jamais atteinte car l'ESP32 redémarre après le sommeil
}