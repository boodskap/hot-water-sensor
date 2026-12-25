// Hot water sensor: Seeed XIAO nRF52840 + Wio-SX1262 + one DS18B20 probe strapped to the outside of
// the geyser's hot water pipe, and a buzzer. Nothing connects to the geyser's wiring. Sleeping,
// radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "hot_water_logic.h"
#include "sensor_node.h"

constexpr uint8_t PIN_PROBE = D0;   // with 4.7 k to 3V3
constexpr uint8_t PIN_BUZZER = D6;  // signal pin of the buzzer board

constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C

OneWire bus(PIN_PROBE);
hotwater::Probe probe;
hotwater::Water water;
hotwater::Beeper beeper;
bool converting = false;
uint32_t convertingSince = 0;
uint32_t sampledAt = 0;
bool sampledOnce = false;
bool batteryEmpty = false;

struct State {
  bool hot, leftOn, fault;
  bool operator!=(const State& o) const { return hot != o.hot || leftOn != o.leftOn || fault != o.fault; }
};
State measured = {}, told = {};  // what the report on its way says, and the last one that arrived

// ---------- Probe ----------

void startConversion() {
  // 11 bits: write the scratchpad (two spare bytes and the resolution), and then measure
  if (bus.reset()) {
    bus.skip();
    bus.write(0x4E);
    bus.write(0);
    bus.write(0);
    bus.write(0x5F);
    bus.reset();
    bus.skip();
    bus.write(0x44);
  }
  converting = true;
  convertingSince = millis();
}

// Returns false if the probe did not answer properly.
bool readProbe(int16_t& tenths) {
  uint8_t data[9];
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0xBE);
  for (uint8_t& b : data) b = bus.read();
  if (OneWire::crc8(data, 8) != data[8] || data[4] == 0) return false;
  const int16_t raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  // Exactly 85 °C is what it says when it lost power and has not measured. A pipe that really is
  // that hot is missed for a minute, until it is a little warmer or cooler.
  if (raw == 0x0550) return false;
  tenths = hotwater::tenths(raw);
  return true;
}

void collect() {
  converting = false;
  const uint32_t now = millis();
  int16_t t;
  if (readProbe(t)) {
    probe.read(t, now);
    hotwater::Limits l;
    l.hot = setting(sensorlink::kHotC) * 10;
    l.longestMs = setting(sensorlink::kMaxRunMin) * hotwater::kMinute;
    water.read(t, now, l);
  } else {
    probe.missed(now);
    if (probe.lost()) water.forget();
  }
  sampledAt = now;
  sampledOnce = true;
}

// ---------- Buzzer ----------

void beep(int times, uint32_t ms) {
  for (int i = 0; i < times; i++) {
    if (i > 0) delay(120);
    digitalWrite(PIN_BUZZER, BUZZER_ON);
    delay(ms);
    digitalWrite(PIN_BUZZER, !BUZZER_ON);
  }
}

State stateNow() { return {water.hot(), water.leftOn(), probe.lost()}; }

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {
  digitalWrite(PIN_BUZZER, !BUZZER_ON);
  pinMode(PIN_BUZZER, OUTPUT);
  beep(1, 60);  // the buzzer works
}

// Asked every two seconds while the sensor sleeps.
bool reportNow() {
  const uint32_t now = millis();
  if (converting) {
    if (now - convertingSince >= CONVERSION_MS) collect();
  } else if (!sampledOnce || now - sampledAt >= SAMPLE_EVERY_MS) {
    batteryEmpty = readBatteryMv() < BATTERY_STOP_MV;
    if (batteryEmpty) sampledAt = now;  // look again later
    else startConversion();
  }
  if (batteryEmpty) return false;
  const int beeps = beeper.beeps(water, now);
  if (beeps && setting(sensorlink::kBuzzer)) beep(beeps, 150);
  return stateNow() != told;
}

void measure(sensorlink::Report& report, float) {
  // Normally reportNow() has a recent reading. This is for the first round.
  if (converting || !sampledOnce || millis() - sampledAt > 2 * SAMPLE_EVERY_MS) {
    startConversion();
    delay(CONVERSION_MS);
    collect();
  }
  measured = stateNow();
  if (probe.good()) report.values.add(sensorlink::kTemperature, probe.temperature());
  // Without the probe nobody knows, so then only the fault is told.
  if (!measured.fault) {
    report.values.add(sensorlink::kHotWater, measured.hot);
    report.values.add(sensorlink::kLeftOn, measured.leftOn);
    if (water.everHot()) report.values.add(sensorlink::kRunTime, water.hotMinutes());
  }
  report.values.add(sensorlink::kSensorFault, measured.fault);
}

void reported(bool delivered) {
  if (delivered) told = measured;
}

void setup() { beginNode(); }
void loop() { runNode(); }
