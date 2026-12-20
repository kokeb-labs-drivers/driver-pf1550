// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_led.cpp
 * @brief The run-time LED setter and its read-back: automatic and software modes, write order,
 * refusals. (T17.)
 */
#include "test_support.hpp"

using namespace pf1550;
using namespace pf1550_test;

namespace {
/// The automatic mode a board uses by default: on while charging, 1 Hz flashing on a fault.
LedConfig Automatic() {
  LedConfig l{};
  l.frequency = LedFrequency::Hz1;
  l.mode = LedMode::OnWhileCharging;
  l.software_override = false;
  return l;
}

/// Software control: LED_EN, the duty, the ramp and the frequency.
LedConfig Software(bool on, uint8_t duty, LedFrequency f, bool ramp = false) {
  LedConfig l{};
  l.enable = on;
  l.duty_32nds = duty;
  l.ramp = ramp;
  l.frequency = f;
  l.mode = LedMode::OnWhileCharging;
  l.software_override = true;
  return l;
}

/// The index of the last write to `address` in the chip's write log, or the log's size when none.
std::size_t LastWriteIndex(Rig& rig, uint8_t address) {
  const auto& w = rig.Chip().writes;
  for (std::size_t i = w.size(); i > 0; --i) {
    if (w[i - 1].address == address) {
      return i - 1;
    }
  }
  return w.size();
}
} // namespace

TEST_CASE("T17 SetLed: automatic mode writes LED_CNFG = 0x04 and LED_PWM = 0x00") {
  Rig rig(2);
  Driver d(rig.port, rig.cfg);
  CHECK_EQ(d.SetLed(Automatic()).error, Error::NotInitialized);
  REQUIRE(d.EnsureInitialized().ok());
  CHECK(d.SetLed(Automatic()).ok());
  CHECK_EQ(rig.Chip().Peek(0x9E) & 0x3FU, 0x04U); // LEDOVRD = 0, LED_CFG = 0, 6 mA, 1 Hz
  CHECK_EQ(rig.Chip().Peek(0x9C), 0x00U);
  CHECK(!rig.Chip().Led().software_override);
}

TEST_CASE("T17 SetLed: software modes write the expected bytes, in a glitch-free order") {
  Rig rig(2);
  Driver d(rig.port, rig.cfg);
  REQUIRE(d.EnsureInitialized().ok());
  REQUIRE(d.SetLed(Automatic()).ok());

  // On at full duty (256 Hz PWM): LED_EN, duty 32; LEDOVRD, 6 mA, 256 Hz.
  CHECK(d.SetLed(Software(true, 32, LedFrequency::Hz256)).ok());
  CHECK_EQ(rig.Chip().Peek(0x9C), 0xA0U);
  CHECK_EQ(rig.Chip().Peek(0x9E) & 0x3FU, 0x26U);
  // Into software control LED_PWM is written before LED_CNFG.
  CHECK(LastWriteIndex(rig, 0x9C) < LastWriteIndex(rig, 0x9E));

  // Dimmed: duty 8/32.
  CHECK(d.SetLed(Software(true, 8, LedFrequency::Hz256)).ok());
  CHECK_EQ(rig.Chip().Peek(0x9C), 0x88U);

  // Blinking at 0.5, 1 and 8 Hz with half duty and the ramp.
  CHECK(d.SetLed(Software(true, 16, LedFrequency::Hz0p5, true)).ok());
  CHECK_EQ(rig.Chip().Peek(0x9C), 0xD0U);
  CHECK_EQ(rig.Chip().Peek(0x9E) & 0x3FU, 0x25U);
  CHECK(d.SetLed(Software(true, 16, LedFrequency::Hz1)).ok());
  CHECK_EQ(rig.Chip().Peek(0x9C), 0x90U);
  CHECK_EQ(rig.Chip().Peek(0x9E) & 0x3FU, 0x24U);
  CHECK(d.SetLed(Software(true, 16, LedFrequency::Hz8)).ok());
  CHECK_EQ(rig.Chip().Peek(0x9E) & 0x3FU, 0x27U);

  // Off under software control.
  CHECK(d.SetLed(Software(false, 0, LedFrequency::Hz1)).ok());
  CHECK_EQ(rig.Chip().Peek(0x9C), 0x00U);
  CHECK_EQ(rig.Chip().Peek(0x9E) & 0x3FU, 0x24U);
  CHECK(rig.Chip().Led().software_override);
  CHECK(!rig.Chip().Led().enabled);

  // Back to automatic: LED_CNFG first, so the state machine owns the LED before LED_PWM changes.
  REQUIRE(d.SetLed(Software(true, 32, LedFrequency::Hz8)).ok());
  CHECK(d.SetLed(Automatic()).ok());
  CHECK_EQ(rig.Chip().Peek(0x9E) & 0x3FU, 0x04U);
  CHECK_EQ(rig.Chip().Peek(0x9C), 0x00U);
  CHECK(LastWriteIndex(rig, 0x9E) < LastWriteIndex(rig, 0x9C));
}

TEST_CASE("T17 SetLed keeps the reserved bits of LED_CNFG and refuses a bad request") {
  Rig rig(2);
  Driver d(rig.port, rig.cfg);
  REQUIRE(d.EnsureInitialized().ok());
  const uint32_t reserved = static_cast<uint32_t>(rig.Chip().Peek(0x9E)) & 0xC0U;
  CHECK(d.SetLed(Software(true, 4, LedFrequency::Hz1)).ok());
  CHECK_EQ(static_cast<uint32_t>(rig.Chip().Peek(0x9E)) & 0xC0U, reserved);
  const std::size_t before = WriteCount(rig);
  CHECK_EQ(d.SetLed(Software(true, 33, LedFrequency::Hz1)).error, Error::InvalidArgument);
  LedConfig bad = Automatic();
  bad.frequency = static_cast<LedFrequency>(4);
  CHECK_EQ(d.SetLed(bad).error, Error::InvalidArgument);
  bad = Automatic();
  bad.mode = static_cast<LedMode>(2);
  CHECK_EQ(d.SetLed(bad).error, Error::InvalidArgument);
  CHECK_EQ(WriteCount(rig), before); // a refused request sends nothing
}

TEST_CASE("T17 ReadLed decodes what SetLed and Configure() wrote") {
  Rig rig(2);
  Driver d(rig.port, rig.cfg);
  CHECK_EQ(d.ReadLed().error, Error::NotInitialized);
  REQUIRE(d.EnsureInitialized().ok());
  REQUIRE(d.SetLed(Software(true, 12, LedFrequency::Hz8, true)).ok());
  Result<LedConfig> r = d.ReadLed();
  REQUIRE(r.ok());
  CHECK(r.value.apply);
  CHECK(r.value.enable);
  CHECK_EQ(r.value.duty_32nds, 12U);
  CHECK(r.value.ramp);
  CHECK_EQ(r.value.frequency, LedFrequency::Hz8);
  CHECK_EQ(r.value.mode, LedMode::OnWhileCharging);
  CHECK(r.value.software_override);

  REQUIRE(d.SetLed(Automatic()).ok());
  r = d.ReadLed();
  REQUIRE(r.ok());
  CHECK(!r.value.software_override);
  CHECK(!r.value.enable);
  CHECK_EQ(r.value.frequency, LedFrequency::Hz1);

  // The LED block of Configure() reads back the same way.
  Config c = BaseConfig();
  c.led = Software(true, 16, LedFrequency::Hz256, true);
  c.led.apply = true;
  c.led.mode = LedMode::FlashWhileCharging;
  Rig rig2(2, c);
  Driver d2(rig2.port, rig2.cfg);
  REQUIRE(d2.EnsureInitialized().ok());
  REQUIRE(d2.Configure().ok());
  r = d2.ReadLed();
  REQUIRE(r.ok());
  CHECK_EQ(r.value.duty_32nds, 16U);
  CHECK_EQ(r.value.mode, LedMode::FlashWhileCharging);
  CHECK_EQ(r.value.frequency, LedFrequency::Hz256);
}

TEST_CASE("T17 SetLed: software control after a reset is refused, automatic is restored") {
  Config c = BaseConfig();
  c.sw1.dvs = Dvs::Enabled; // option 2 (A2): SW1 is a DVS buck
  Rig rig(2, c);
  Driver d(rig.port, rig.cfg);
  REQUIRE(d.EnsureInitialized().ok());
  // A change away from the start-up value (LDO1 enabled in sleep), so that a reset can be seen.
  REQUIRE(d.SetRailModes(Rail::Ldo1, {true, true, true, false}).ok());
  REQUIRE(d.SetLed(Software(true, 16, LedFrequency::Hz1)).ok());
  rig.Chip().Reset(2);
  rig.Chip().Poke(0x9E, 0x24); // as if the LED had stayed under software control
  rig.Chip().writes.Clear();
  CHECK_EQ(d.SetLed(Software(true, 8, LedFrequency::Hz8)).error, Error::DeviceReset);
  CHECK(!WroteTo(rig, 0x9C));
  CHECK(!WroteTo(rig, 0x9E));
  CHECK(d.SetLed(Automatic()).ok()); // identified is enough
  CHECK_EQ(rig.Chip().Peek(0x9E) & 0x3FU, 0x04U);
}

TEST_CASE("T17 SetLed: automatic is restored after a failed start, software control is not") {
  Rig bad(1); // A1: charging with no timer, policy Report: the start fails
  Driver d(bad.port, bad.cfg);
  CHECK_EQ(d.EnsureInitialized().error, Error::Unsafe);
  bad.Chip().Poke(0x9E, 0x24);
  bad.Chip().writes.Clear();
  CHECK_EQ(d.SetLed(Software(true, 32, LedFrequency::Hz256)).error, Error::NotInitialized);
  CHECK(!WroteTo(bad, 0x9E));
  CHECK(d.SetLed(Automatic()).ok());
  CHECK_EQ(bad.Chip().Peek(0x9E) & 0x3FU, 0x04U);
  Rig none(2);
  Driver unidentified(none.port, none.cfg);
  CHECK_EQ(unidentified.SetLed(Automatic()).error, Error::NotInitialized); // never identified
}
