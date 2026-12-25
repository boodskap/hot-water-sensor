// What the hot water sensor decides: when the water is hot, when the geyser may have been left on,
// and when to beep. It uses no Arduino code, so it can also be tested on a computer. Times are
// millis(), and only differences are used, so it does not matter that they start again after 49 days.
#pragma once
#include <stdint.h>

namespace hotwater {

constexpr uint32_t kMinute = 60000;
constexpr int16_t kCoolerBy = 30;              // tenths of a degree below the limit before it counts as cool
constexpr uint32_t kDipTime = 30 * kMinute;    // cool for less than this, as after a bath: the same hot spell
constexpr uint32_t kLostTime = 10 * kMinute;   // no answer from the probe for this long

struct Limits {
  int16_t hot;         // tenths of a degree, of the pipe
  uint32_t longestMs;  // hot for longer than this: somebody may have forgotten the geyser
};

// The probe on the pipe.
class Probe {
 public:
  void read(int16_t t, uint32_t now) {
    temperature_ = t;
    answeredAt_ = now;
    good_ = true;
    lost_ = false;
  }
  // Call this instead when the probe did not answer. One that never answered is lost as well.
  void missed(uint32_t now) {
    good_ = false;
    if (now - answeredAt_ >= kLostTime) lost_ = true;
  }
  bool good() const { return good_; }  // it answered the last time
  bool lost() const { return lost_; }
  int16_t temperature() const { return temperature_; }

 private:
  bool good_ = false, lost_ = false;
  int16_t temperature_ = 0;
  uint32_t answeredAt_ = 0;
};

// The pipe only shows that it is hot, not whether the geyser's switch is on: a tank stays hot for
// hours after it was switched off. So leftOn() is a reminder and not a fact.
class Water {
 public:
  void read(int16_t t, uint32_t now, const Limits& limits) {
    const int16_t from = hot_ ? limits.hot - kCoolerBy : limits.hot;
    if (t < from) {
      hot_ = leftOn_ = false;
      return;
    }
    if (!hot_ && (!everHot_ || now - lastHot_ >= kDipTime)) {
      since_ = now;
      spells_++;
    }
    hot_ = everHot_ = true;
    lastHot_ = now;
    lastedMs_ = now - since_;
    leftOn_ = lastedMs_ >= limits.longestMs;
  }
  // The probe is lost: nothing is known any more.
  void forget() { hot_ = leftOn_ = everHot_ = false; }

  bool hot() const { return hot_; }
  bool leftOn() const { return leftOn_; }
  bool everHot() const { return everHot_; }
  uint32_t hotMinutes() const { return lastedMs_ / kMinute; }  // of the present hot spell, or the last one
  uint16_t spells() const { return spells_; }                  // goes up when a new one begins

 private:
  bool hot_ = false, leftOn_ = false, everHot_ = false;
  uint16_t spells_ = 0;
  uint32_t since_ = 0, lastHot_ = 0, lastedMs_ = 0;
};

// When to beep: twice when the water gets hot, and three times as a reminder. The reminder comes
// again every ten minutes, but only for the first hour, so that it does not go on all night.
class Beeper {
 public:
  static constexpr uint32_t kAgain = 10 * kMinute;
  static constexpr uint8_t kMost = 6;

  // Returns how many times to beep now, 0 for not now.
  int beeps(const Water& water, uint32_t now) {
    if (!water.leftOn()) reminders_ = 0;
    if (water.spells() != spells_) {
      spells_ = water.spells();
      return 2;
    }
    if (!water.leftOn() || reminders_ >= kMost) return 0;
    if (reminders_ > 0 && now - lastAt_ < kAgain) return 0;
    reminders_++;
    lastAt_ = now;
    return 3;
  }

 private:
  uint16_t spells_ = 0;
  uint8_t reminders_ = 0;
  uint32_t lastAt_ = 0;
};

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

}  // namespace hotwater
