#include <Arduino.h>

static const int PIN_VOLTAGE = 34;
static const int PIN_CURRENT = 35;
static const int PIN_PF = 32;
static const int PIN_ALERT_LED = 2;

static const float POWER_ALERT_W = 1200.0f;
static const float TARIFF_PER_KWH = 7.5f;

unsigned long lastSampleMs = 0;
unsigned long lastLogMs = 0;
unsigned long lastHeartbeatMs = 0;
double energyWh = 0.0;

float mapFloat(float value, float inMin, float inMax, float outMin, float outMax) {
  return (value - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_ALERT_LED, OUTPUT);
  analogReadResolution(12);
  digitalWrite(PIN_ALERT_LED, LOW);

  delay(250);

  Serial.println();
  Serial.println("Smart Energy Audit Node (Solo) - Wokwi Proof Build");
  Serial.println("STATUS: boot_ok");
  Serial.println("CSV: time_s,voltage_v,current_a,pf,power_w,energy_wh,cost_inr,alert");

  lastSampleMs = millis();
  lastLogMs = millis();
  lastHeartbeatMs = millis();
}

void loop() {
  const unsigned long now = millis();
  const float dtHours = (now - lastSampleMs) / 3600000.0f;
  lastSampleMs = now;

  const int rawV = analogRead(PIN_VOLTAGE);
  const int rawI = analogRead(PIN_CURRENT);
  const int rawPf = analogRead(PIN_PF);

  const float vrms = mapFloat((float)rawV, 0.0f, 4095.0f, 180.0f, 260.0f);
  const float irms = mapFloat((float)rawI, 0.0f, 4095.0f, 0.0f, 15.0f);
  const float pf = mapFloat((float)rawPf, 0.0f, 4095.0f, 0.55f, 1.00f);

  const float powerW = vrms * irms * pf;
  energyWh += powerW * dtHours;
  const float costInr = (energyWh / 1000.0f) * TARIFF_PER_KWH;

  const bool alert = powerW >= POWER_ALERT_W;
  digitalWrite(PIN_ALERT_LED, alert ? HIGH : LOW);

  if (now - lastLogMs >= 1000) {
    const float timeS = now / 1000.0f;
    Serial.print(timeS, 1); Serial.print(",");
    Serial.print(vrms, 1); Serial.print(",");
    Serial.print(irms, 2); Serial.print(",");
    Serial.print(pf, 2); Serial.print(",");
    Serial.print(powerW, 1); Serial.print(",");
    Serial.print((float)energyWh, 2); Serial.print(",");
    Serial.print(costInr, 3); Serial.print(",");
    Serial.println(alert ? "HIGH_LOAD" : "NORMAL");

    lastLogMs = now;
  }

  if (now - lastHeartbeatMs >= 3000) {
    Serial.println("STATUS: running");
    lastHeartbeatMs = now;
  }

  delay(150);
}
