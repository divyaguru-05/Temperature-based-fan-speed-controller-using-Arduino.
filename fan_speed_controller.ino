/*
  Temperature-Based Fan Speed Controller
  ------------------------------------------------------------------
  Board: Arduino (Uno/Nano or similar)
  Sensor: LM35 Temperature Sensor (analog)
  Output: DC Fan controlled via PWM (through a transistor/motor driver)

  How it works:
  1. The LM35 sensor outputs an analog voltage proportional to temperature.
  2. Arduino reads this analog value and converts it to degrees Celsius.
  3. Based on the temperature, the fan speed is adjusted using PWM:
     - Below a low threshold  -> Fan OFF
     - Between low & high     -> Fan speed increases proportionally
     - Above a high threshold -> Fan runs at full speed
  4. This keeps the fan speed proportional to how hot it is, instead of
     just an ON/OFF fan, saving power and reducing noise when it's cooler.

  Wiring:
  - LM35 OUT   -> A0 (Analog input)
  - Fan/Motor  -> D9 (PWM output, through a transistor e.g. NPN + flyback diode,
                  or a motor driver module - do NOT connect a fan directly to
                  the Arduino pin, it can draw too much current)
*/

#define TEMP_SENSOR_PIN A0
#define FAN_PIN 9

// ---- Temperature thresholds (in Celsius) ----
const float TEMP_LOW = 25.0;   // below this, fan stays off
const float TEMP_HIGH = 40.0;  // at or above this, fan runs at full speed

void setup() {
  Serial.begin(9600);
  pinMode(FAN_PIN, OUTPUT);
  Serial.println("Temperature-Based Fan Speed Controller Initialized.");
}

void loop() {
  float temperatureC = readTemperature();
  int fanSpeed = calculateFanSpeed(temperatureC);

  analogWrite(FAN_PIN, fanSpeed);

  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.print(" C  |  Fan Speed (PWM 0-255): ");
  Serial.println(fanSpeed);

  delay(1000); // update every second
}

// Reads the LM35 sensor and converts the analog value to Celsius
float readTemperature() {
  int rawValue = analogRead(TEMP_SENSOR_PIN);
  // LM35: 10mV per degree Celsius, Arduino ADC reference = 5V, 10-bit resolution (0-1023)
  float voltage = rawValue * (5.0 / 1023.0);
  float temperatureC = voltage * 100.0;
  return temperatureC;
}

// Maps temperature to a PWM fan speed value (0-255)
int calculateFanSpeed(float temperatureC) {
  if (temperatureC <= TEMP_LOW) {
    return 0; // fan off, it's cool enough
  } else if (temperatureC >= TEMP_HIGH) {
    return 255; // full speed, it's too hot
  } else {
    // proportionally scale fan speed between LOW and HIGH thresholds
    return (int)((temperatureC - TEMP_LOW) / (TEMP_HIGH - TEMP_LOW) * 255);
  }
}
