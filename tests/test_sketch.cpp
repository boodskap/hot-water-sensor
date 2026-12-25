// Runs the sketch itself against a pretend probe on a pretend pipe. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "Arduino.h"
#include "OneWire.h"
uint32_t fakeMs = 0;
uint16_t fakeBatteryMv = 4000;
FakeProbe fakeProbes[8];
static int beepCount = 0;

#include "hot_water_sensor.ino"

void digitalWrite(uint8_t pin, uint8_t level) {
  if (pin == PIN_BUZZER && level == BUZZER_ON) beepCount++;
}

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static void pipe(float c) { fakeProbes[D0].raw = static_cast<int16_t>(c * 16); }
static int early = 0;
static bool receiverThere = true;
static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  reported(receiverThere);
  return r;
}
// Sleeps as sensor_node.h does. The report of an early wake is sent at once.
static void sleepMinutes(uint32_t minutes) {
  const uint32_t start = millis();
  while (millis() - start < minutes * 60000) {
    if (reportNow()) {
      early++;
      round();
    }
    delay(2000);
  }
}

int main() {
  pipe(24.5f);
  setup();
  CHECK(beepCount == 1);
  sensorlink::Report r = round();
  CHECK(r.product == 0 && r.values.count == 4);
  CHECK(r.values.list[0].code == sensorlink::kTemperature && r.values.list[0].value == 245);
  CHECK(r.values.get(sensorlink::kHotWater, 9) == 0 && r.values.get(sensorlink::kLeftOn, 9) == 0);
  CHECK(r.values.get(sensorlink::kSensorFault, 9) == 0 && !r.values.find(sensorlink::kRunTime));
  sleepMinutes(60);
  CHECK(early == 0 && beepCount == 1);

  // The water gets hot: told within about a minute, with two beeps
  pipe(52);
  sleepMinutes(2);
  CHECK(early == 1 && beepCount == 3);
  sleepMinutes(58);
  r = round();
  CHECK(early == 1 && r.values.get(sensorlink::kHotWater, 0) == 1 && r.values.get(sensorlink::kLeftOn, 9) == 0);
  CHECK(r.values.get(sensorlink::kRunTime, 0) >= 57);
  // Nobody switches it off
  sleepMinutes(65);
  CHECK(early == 2 && round().values.get(sensorlink::kLeftOn, 0) == 1);
  CHECK(beepCount == 6);
  sleepMinutes(200);
  CHECK(early == 2 && beepCount == 3 + 6 * 3);
  // It cools down
  pipe(35);
  sleepMinutes(5);
  r = round();
  CHECK(early == 3 && r.values.get(sensorlink::kHotWater, 9) == 0 && r.values.get(sensorlink::kLeftOn, 9) == 0);
  CHECK(r.values.get(sensorlink::kRunTime, 0) > 300);

  // The probe stops answering: a fault, and nothing is made up
  fakeProbes[D0].damaged = true;
  sleepMinutes(15);
  r = round();
  CHECK(early == 4 && r.values.count == 1 && r.values.get(sensorlink::kSensorFault, 0) == 1);
  fakeProbes[D0].damaged = false;
  sleepMinutes(5);
  CHECK(early == 5 && round().values.get(sensorlink::kSensorFault, 9) == 0);

  // The receiver is off when the water gets hot: it keeps trying until it is told
  receiverThere = false;
  sleepMinutes(60);
  early = 0;
  pipe(50);
  sleepMinutes(3);
  CHECK(early > 1);
  receiverThere = true;
  sleepMinutes(1);
  early = 0;
  sleepMinutes(10);
  CHECK(early == 0);

  // An empty battery is left alone
  pipe(25);
  sleepMinutes(5);
  fakeBatteryMv = 3200;
  sleepMinutes(3);
  early = beepCount = 0;
  pipe(60);
  sleepMinutes(200);
  CHECK(early == 0 && beepCount == 0);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
