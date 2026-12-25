// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/hot_water_sensor/hot_water_logic.h"

using namespace hotwater;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static const Limits limits = {450, 120 * kMinute};

// A clock and a pipe, read once a minute.
struct Bench {
  Water water;
  Beeper beeper;
  uint32_t now;
  int readyBeeps = 0, reminders = 0;
  explicit Bench(uint32_t start = 0) : now(start) {}
  // The pipe goes evenly from one temperature to the other.
  void pipe(int from, int to, int minutes) {
    for (int m = 0; m < minutes; m++) {
      water.read(static_cast<int16_t>(from + (to - from) * m / minutes), now, limits);
      for (int i = 0; i < 30; i++) {  // the beeper is asked every 2 s
        const int n = beeper.beeps(water, now);
        if (n == 2) readyBeeps++;
        if (n == 3) reminders++;
        now += 2000;
      }
    }
  }
};

int main() {
  // DS18B20 numbers from its data sheet
  CHECK(tenths(0x0191) == 251);
  CHECK(tenths(static_cast<int16_t>(0xFF5E)) == -101);
  CHECK(tenths(0) == 0);

  // The clock may start again in the middle of any of this.
  const uint32_t starts[] = {0, UINT32_MAX - 90 * kMinute, UINT32_MAX - 200 * kMinute};
  for (const uint32_t start : starts) {
    {  // Switched on, a bath, switched off
      Bench b(start);
      b.pipe(220, 220, 10);
      CHECK(!b.water.hot() && !b.water.everHot() && b.readyBeeps == 0);
      b.pipe(220, 580, 20);
      CHECK(b.water.hot() && b.readyBeeps == 1 && b.water.spells() == 1);
      b.pipe(580, 300, 60);
      CHECK(!b.water.hot() && !b.water.leftOn() && b.reminders == 0);
      CHECK(b.water.hotMinutes() > 30 && b.water.hotMinutes() < 60);
      b.pipe(300, 300, 600);
      CHECK(b.readyBeeps == 1 && b.reminders == 0);
      // The next morning is a new spell
      b.pipe(300, 600, 20);
      CHECK(b.readyBeeps == 2 && b.water.hotMinutes() < 20);
    }
    {  // Forgotten all day: told once, with six reminders and no more
      Bench b(start);
      b.pipe(600, 600, 119);
      CHECK(!b.water.leftOn() && b.reminders == 0);
      b.pipe(600, 600, 3);
      CHECK(b.water.leftOn() && b.reminders == 1);
      b.pipe(600, 600, 30);
      CHECK(b.reminders == 4);
      b.pipe(600, 600, 600);
      CHECK(b.water.leftOn() && b.reminders == 6 && b.readyBeeps == 1);
      b.pipe(400, 400, 1);  // switched off at last
      CHECK(!b.water.hot() && !b.water.leftOn());
    }
    {  // A bath cools the pipe for a while, but the geyser is still on: the same spell
      Bench b(start);
      b.pipe(600, 600, 60);
      b.pipe(350, 350, 25);
      CHECK(!b.water.hot());
      b.pipe(600, 600, 34);
      CHECK(b.water.hot() && !b.water.leftOn() && b.readyBeeps == 1);
      b.pipe(600, 600, 3);
      CHECK(b.water.leftOn());
      // Cool for longer: a new one
      b.pipe(350, 350, 35);
      b.pipe(600, 600, 100);
      CHECK(b.water.hot() && !b.water.leftOn() && b.readyBeeps == 2);
    }
  }
  {  // A pipe that hovers round the limit does not flicker
    Bench b;
    for (int i = 0; i < 20; i++) {
      b.pipe(452, 452, 1);
      CHECK(b.water.hot());
      b.pipe(425, 425, 1);
      CHECK(b.water.hot());
    }
    b.pipe(419, 419, 1);
    CHECK(!b.water.hot());
    b.pipe(449, 449, 5);
    CHECK(!b.water.hot());
  }
  {  // A probe that breaks
    Probe p;
    p.missed(5 * kMinute);
    CHECK(!p.lost() && !p.good());
    p.missed(10 * kMinute);
    CHECK(p.lost());
    p.read(250, 11 * kMinute);
    CHECK(!p.lost() && p.good() && p.temperature() == 250);
    Bench b;
    b.pipe(600, 600, 130);
    b.water.forget();
    CHECK(!b.water.hot() && !b.water.leftOn() && !b.water.everHot());
  }

  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
