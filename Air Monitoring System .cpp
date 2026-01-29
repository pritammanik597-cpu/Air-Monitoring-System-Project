#include "DHT.h"

#define DHT11PIN 4
#define DHT11TYPE DHT11
#define MQ135_PIN 34

DHT dht(DHT11PIN, DHT11TYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  delay(2000);

  Serial.println("Air Quality Monitoring System (ESP32 + DHT11 + MQ135)");
  Serial.println("--------------------------------------------------------");
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  int gasValue = analogRead(MQ135_PIN);

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("X Failed to read from DHT sensor! Retrying...");
    delay(2000);
    return;
  }

  float AQI = map(gasValue, 0, 4095, 0, 500);
  String airStatus;

  if (AQI <= 50)
    airStatus = "Good";
  else if (AQI <= 100)
    airStatus = "Moderate";
  else if (AQI <= 150)
    airStatus = "Unhealthy for Sensitive Groups";
  else if (AQI <= 200)
    airStatus = "Unhealthy";
  else if (AQI <= 300)
    airStatus = "Very Unhealthy";
  else
    airStatus = "Hazardous";

  Serial.println();
  Serial.println("--------------------------------------------------------");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Gas Sensor Value: ");
  Serial.println(gasValue);

  Serial.print("Approx. AQI: ");
  Serial.print(AQI);
  Serial.print(" | Air Quality: ");
  Serial.println(airStatus);

  Serial.println("--------------------------------------------------------");

  delay(2000);
}