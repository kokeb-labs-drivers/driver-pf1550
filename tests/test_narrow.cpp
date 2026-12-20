// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_narrow.cpp
 * @brief The single-field setters: buck current limit, VBUS input limit, battery overcurrent.
 * (T07, T08, T09.)
 */
#include "test_support.hpp"

using namespace pf1550;
using namespace pf1550_test;

namespace {
/// The bits of `address` outside `mask`, as the chip holds them.
uint32_t Outside(Rig& rig, uint8_t address, uint32_t mask) {
  return static_cast<uint32_t>(rig.Chip().Peek(address)) & ~mask;
}
} // namespace

TEST_CASE("T09 SetCurrentLimit writes only the ILIM field of the buck's CTRL1") {
  Rig rig(2);
  Driver d(rig.port, rig.cfg);
  CHECK_EQ(d.SetCurrentLimit(Rail::Sw1, SwCurrentLimit::A2p0).error, Error::NotInitialized);
  REQUIRE(d.EnsureInitialized().ok());
  const std::array<uint8_t, 3> ctrl1 = {0x36, 0x3C, 0x42};
  const std::array<Rail, 3> bucks = {Rail::Sw1, Rail::Sw2, Rail::Sw3};
  for (std::size_t i = 0U; i < bucks.size(); ++i) {
    const uint32_t kept = Outside(rig, ctrl1[i], 0x03U);
    const std::size_t before = WriteCount(rig);
    CHECK(d.SetCurrentLimit(bucks[i], SwCurrentLimit::A2p0).ok());
    CHECK_EQ(rig.Chip().Peek(ctrl1[i]) & 0x03U, 0x03U);
    CHECK_EQ(Outside(rig, ctrl1[i], 0x03U), kept);
    CHECK_EQ(WriteCount(rig), before + 1U); // one register, one write
    CHECK(LastWriteWas(rig, ctrl1[i], rig.Chip().Peek(ctrl1[i])));
  }
  CHECK(d.SetCurrentLimit(Rail::Sw2, SwCurrentLimit::A1p0).ok());
  CHECK_EQ(rig.Chip().Peek(0x3C) & 0x03U, 0x00U);
  const std::size_t before = WriteCount(rig);
  CHECK_EQ(d.SetCurrentLimit(Rail::Ldo1, SwCurrentLimit::A2p0).error, Error::InvalidArgument);
  CHECK_EQ(d.SetCurrentLimit(Rail::VrefDdr, SwCurrentLimit::A2p0).error, Error::InvalidArgument);
  CHECK_EQ(d.SetCurrentLimit(Rail::Sw1, static_cast<SwCurrentLimit>(4)).error,
           Error::InvalidArgument);
  CHECK_EQ(WriteCount(rig), before); // a refused request sends nothing
}

TEST_CASE("T07 SetInputLimit writes only VBUS_LIN_ILIM, inside Limits") {
  Rig rig(2);
  rig.cfg.limits.input_max_ma = 1000;
  Driver d(rig.port, rig.cfg);
  CHECK_EQ(d.SetInputLimit(1000).error, Error::NotInitialized);
  REQUIRE(d.EnsureInitialized().ok());
  const uint32_t kept = Outside(rig, 0x94, 0xF8U);
  CHECK(d.SetInputLimit(1000).ok());
  CHECK_EQ(static_cast<uint32_t>(rig.Chip().Peek(0x94)) >> 3U,
           19U); // Table 163: code 19 is 1000 mA
  CHECK_EQ(Outside(rig, 0x94, 0xF8U), kept);
  CHECK(d.SetInputLimit(100).ok());
  CHECK_EQ(static_cast<uint32_t>(rig.Chip().Peek(0x94)) >> 3U, 9U);
  const std::size_t before = WriteCount(rig);
  CHECK_EQ(d.SetInputLimit(1500).error, Error::OutOfLimits); // above Limits.input_max_ma
  CHECK_EQ(d.SetInputLimit(999).error, Error::InvalidArgument);
  CHECK_EQ(d.SetInputLimit(0).error, Error::InvalidArgument);
  CHECK_EQ(WriteCount(rig), before);
  // With VBUSIN invalid the field is held in reset: the write does not hold.
  rig.Chip().env.vbus_limit_held = true;
  CHECK_EQ(d.SetInputLimit(1000).error, Error::VerifyFailed);
}

TEST_CASE("T08 SetBatteryOvercurrent writes BATFET_OC, BOVRC_NOVBUS and BOVRC_DISBATFET only") {
  Rig rig(2);
  Driver d(rig.port, rig.cfg);
  CHECK_EQ(d.SetBatteryOvercurrent(BatfetOc::A2p2, true).error, Error::NotInitialized);
  REQUIRE(d.EnsureInitialized().ok());
  constexpr uint32_t kMask = 0xB8U; // BOVRC_NOVBUS, BATFET_OC, BOVRC_DISBATFET
  const uint32_t kept = Outside(rig, 0x91, kMask);
  CHECK(d.SetBatteryOvercurrent(BatfetOc::A2p2, true).ok());
  CHECK_EQ(rig.Chip().Peek(0x91) & kMask, 0x90U); // BATFET_OC = 01, BOVRC_NOVBUS = 1
  CHECK_EQ(Outside(rig, 0x91, kMask), kept);
  CHECK(d.SetBatteryOvercurrent(BatfetOc::A3p2, true).ok());
  CHECK_EQ(rig.Chip().Peek(0x91) & kMask, 0xB0U);
  // A reduction needs its acknowledgement; a refused request sends nothing.
  const std::size_t before = WriteCount(rig);
  CHECK_EQ(d.SetBatteryOvercurrent(BatfetOc::Disabled, true).error, Error::Unsafe);
  CHECK_EQ(d.SetBatteryOvercurrent(BatfetOc::A2p2, false).error, Error::Unsafe);
  CHECK_EQ(d.SetBatteryOvercurrent(static_cast<BatfetOc>(4), true).error, Error::InvalidArgument);
  CHECK_EQ(WriteCount(rig), before);
}

TEST_CASE("T08 SetBatteryOvercurrent: an acknowledged reduction is written") {
  Config c = BaseConfig();
  c.ack.allow_batfet_oc_off = true;
  Rig rig(2, c);
  Driver d(rig.port, rig.cfg);
  REQUIRE(d.EnsureInitialized().ok());
  CHECK(d.SetBatteryOvercurrent(BatfetOc::A2p8, false).ok());
  CHECK_EQ(rig.Chip().Peek(0x91) & 0xB8U, 0x20U);
}
