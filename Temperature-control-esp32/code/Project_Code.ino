#include <Arduino.h>
#include <math.h>

// Pin configuration
#define THERMISTOR_PIN 34
#define MOSFET_PIN     25

// Thermistor configuration
#define SERIES_RESISTOR 10000.0
#define NOMINAL_RESISTANCE 10000.0
#define NOMINAL_TEMPERATURE 25.0
#define BETA_COEFFICIENT 3950.0

// Temperature thresholds
#define TEMP_ON  35.0
#define TEMP_OFF 33.0

// Thermistor voltage divider:

float readTemperature() {
  int adcValue = analogRead(THERMISTOR_PIN);

  float voltage = adcValue * (3.3 / 4095.0);

  if (voltage <= 0.01 || voltage >= 3.29) {
    return NAN;
  }

  float resistance =
    SERIES_RESISTOR * voltage / (3.3 - voltage);

  float steinhart;
  steinhart = resistance / NOMINAL_RESISTANCE;
  steinhart = log(steinhart);
  steinhart /= BETA_COEFFICIENT;
  steinhart += 1.0 / (NOMINAL_TEMPERATURE + 273.15);
  steinhart = 1.0 / steinhart;

  return steinhart - 273.15;
}

void setup() {
  Serial.begin(115200);

  pinMode(MOSFET_PIN, OUTPUT);
  digitalWrite(MOSFET_PIN, LOW);

  analogReadResolution(12);

  Serial.println("Temperature-Based Load Controller");
}

void loop() {

  float temperature = readTemperature();

  if (isnan(temperature)) {
    digitalWrite(MOSFET_PIN, LOW);
    Serial.println("Sensor error!");
    delay(1000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // Temperature-based load control
  if (temperature >= TEMP_ON) {
    digitalWrite(MOSFET_PIN, HIGH);
    Serial.println("Temperature HIGH - LED ON");
  }

  else if (temperature <= TEMP_OFF) {
    digitalWrite(MOSFET_PIN, LOW);
    Serial.println("Temperature NORMAL - LED OFF");
  }

  else {
    Serial.println("Maintaining previous load state");
  }

  delay(1000);
}
