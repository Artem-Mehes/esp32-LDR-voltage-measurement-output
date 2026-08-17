#include <Arduino.h>

#define LDR_PIN 4

void setup()
{
  Serial.begin(115200);
  Serial.println("raw  | measured mV | calculated mV | error mV | error %");
  Serial.println("-----+-------------+---------------+----------+--------");
}

void loop()
{
  int raw = analogRead(LDR_PIN);

  int millivolts = analogReadMilliVolts(LDR_PIN);
  float calculatedVoltage = raw * 3300.0f / 4095.0f;
  float errorMv = calculatedVoltage - millivolts;
  float errorPercent = millivolts != 0 ? (errorMv / millivolts) * 100.0f : 0.0f;

  Serial.printf("%-4d | %-11d | %-13.2f | %+8.2f | %+6.2f%%\n",
                raw, millivolts, calculatedVoltage, errorMv, errorPercent);

  delay(100);
}
