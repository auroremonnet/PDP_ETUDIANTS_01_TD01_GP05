#include <Arduino.h>
#include <Adafruit_Sensor.h> // Optionnel mais recommandé pour la clarté
#include <DHT.h>

#define CAPTEUR 33
#define LED 26
#define DHTTYPE DHT11 // Spécifie bien DHT11 ici

DHT dht(CAPTEUR, DHTTYPE);

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(115200);
  
  dht.begin();
  Serial.println("--- Capteur pret ---");
}

void loop() {
  delay(5000); // Mesure toutes les 5 secondes

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Erreur de lecture : verifiez le cablage !");
  } else {
    Serial.print("Humidite: ");
    Serial.print(h);
    Serial.print("% | Temp: ");
    Serial.print(t);
    Serial.println("°C");
  }
}