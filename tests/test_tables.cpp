// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_tables.cpp
 * @brief The datasheet tables the driver carries, written out again: where each interrupt source
 * lives, the start-up sequence of each pre-programmed option, the reset release delays and the
 * first and last value of each voltage and current grid.
 */
#include <array>
#include <cstddef>
#include <cstdint>

#include "test_harness.hpp"
#include "test_support.hpp"

using namespace pf1550;

TEST_CASE("Each interrupt source is read from its group and bit (Tables 90 to 110, 150)") {
  struct Row {
    IrqSource source;
    IrqGroup group;
    uint8_t bit;
    bool fault;
  };
  using G = IrqGroup;
  using S = IrqSource;
  const std::array<Row, kIrqSourceCount> rows = {{
      {S::ChgSupplement, G::Charger, 0, false},
      {S::ChgBat2Soc, G::Charger, 1, false},
      {S::ChgBattery, G::Charger, 2, false},
      {S::ChgCharger, G::Charger, 3, false},
      {S::ChgVbus, G::Charger, 5, false},
      {S::ChgVbusDpm, G::Charger, 6, false},
      {S::ChgThermistor, G::Charger, 7, false},
      {S::Sw1LowSideLimit, G::SwLowSide, 0, true},
      {S::Sw2LowSideLimit, G::SwLowSide, 1, true},
      {S::Sw3LowSideLimit, G::SwLowSide, 2, true},
      {S::Sw1HighSideLimit, G::SwHighSide, 0, true},
      {S::Sw2HighSideLimit, G::SwHighSide, 1, true},
      {S::Sw3HighSideLimit, G::SwHighSide, 2, true},
      {S::Sw1DvsDone, G::SwDvs, 0, false},
      {S::Sw2DvsDone, G::SwDvs, 1, false},
      {S::Ldo1Fault, G::Ldo, 0, true},
      {S::Ldo2Fault, G::Ldo, 1, true},
      {S::Ldo3Fault, G::Ldo, 2, true},
      {S::Temp110, G::Temp, 0, false},
      {S::Temp125, G::Temp, 2, true},
      {S::OnkeyPush, G::Onkey, 0, false},
      {S::Onkey1s, G::Onkey, 1, false},
      {S::Onkey2s, G::Onkey, 2, false},
      {S::Onkey3s, G::Onkey, 3, false},
      {S::Onkey4s, G::Onkey, 4, false},
      {S::Onkey8s, G::Onkey, 5, false},
      {S::PowerUp, G::Misc, 0, false},
      {S::PowerDown, G::Misc, 1, false},
      {S::PwronChange, G::Misc, 2, false},
      {S::LowSysWarning, G::Misc, 3, false},
      {S::SysOvervoltage, G::Misc, 4, true},
  }};
  for (const Row& row : rows) {
    CHECK(LocationOf(row.source).group == row.group);
    CHECK_EQ(LocationOf(row.source).bit, row.bit);
    CHECK_EQ(IsFaultSource(row.source), row.fault);
    // Only its own bit of its own group reports the source, and only a fault source is a fault.
    std::array<uint8_t, kIrqGroups> status{};
    status[static_cast<std::size_t>(row.group)] = static_cast<uint8_t>(1U << row.bit);
    InterruptEvents events{};
    events.status = status;
    for (const Row& other : rows) {
      CHECK_EQ(Has(events, other.source), other.source == row.source);
    }
    CHECK_EQ(HasFault(status), row.fault);
  }
  CHECK(!IsFaultSource(static_cast<IrqSource>(kIrqSourceCount)));
  CHECK_EQ(LocationOf(static_cast<IrqSource>(kIrqSourceCount)).bit, 0U);
}

TEST_CASE("INT_CATEGORY has one summary bit per block, three for the bucks") {
  CHECK_EQ(CategoryBitsOf(IrqGroup::Charger), 0x01U);
  CHECK_EQ(CategoryBitsOf(IrqGroup::SwLowSide), 0x0EU);
  CHECK_EQ(CategoryBitsOf(IrqGroup::SwHighSide), 0x0EU);
  CHECK_EQ(CategoryBitsOf(IrqGroup::SwDvs), 0x06U);
  CHECK_EQ(CategoryBitsOf(IrqGroup::Ldo), 0x10U);
  CHECK_EQ(CategoryBitsOf(IrqGroup::Onkey), 0x20U);
  CHECK_EQ(CategoryBitsOf(IrqGroup::Temp), 0x40U);
  CHECK_EQ(CategoryBitsOf(IrqGroup::Misc), 0x80U);
  CHECK_EQ(CategoryBitsOf(static_cast<IrqGroup>(kIrqGroups)), 0U);
}

TEST_CASE("Each pre-programmed option starts the rails in the order of Table 85") {
  struct Row {
    Option option;
    std::array<uint8_t, kRailCount> order;
    uint32_t slot_us;
    bool pwron_edge;
    bool sw1_dvs;
    bool sw2_dvs;
    uint32_t duration_us;
  };
  const std::array<Row, 9> rows = {{
      {Option::A1, {1, 2, 3, 4, 4, 5, 5}, 500, false, false, true, 2000},
      {Option::A2, {5, 5, 1, 1, 1, 1, 5}, 2000, false, true, false, 8000},
      {Option::A3, {3, 3, 3, 3, 2, 3, 3}, 2000, false, true, false, 4000},
      {Option::A4, {4, 3, 2, 1, 2, 1, 3}, 2000, false, true, true, 6000},
      {Option::A5, {3, 3, 3, 3, 2, 3, 3}, 2000, false, true, false, 4000},
      {Option::A6, {3, 3, 3, 3, 2, 3, 3}, 2000, false, true, false, 4000},
      {Option::A7, {3, 3, 3, 3, 2, 3, 3}, 2000, false, true, false, 4000},
      {Option::A8, {3, 3, 3, 3, 2, 3, 3}, 2000, true, true, false, 4000},
      {Option::A9, {3, 3, 3, 3, 3, 3, 3}, 2000, false, false, false, 4000},
  }};
  for (const Row& row : rows) {
    const auto p = StartupProfileOf(row.option);
    REQUIRE(p.ok());
    CHECK(p.value.order == row.order);
    CHECK_EQ(p.value.slot_us, row.slot_us);
    CHECK_EQ(p.value.pwron_edge, row.pwron_edge);
    CHECK_EQ(p.value.sw1_dvs, row.sw1_dvs);
    CHECK_EQ(p.value.sw2_dvs, row.sw2_dvs);
    CHECK_EQ(PowerUpDurationUs(p.value), row.duration_us);
  }
}

TEST_CASE("A rail in slot n turns on n - 1 slots after the first; order 0 and 1 at once") {
  StartupProfile p{};
  CHECK_EQ(p.slot_us, 0U);
  CHECK(!p.pwron_edge && !p.sw1_dvs && !p.sw2_dvs);
  p.slot_us = 500;
  p.order = {0, 1, 2, 3, 4, 5, 7};
  CHECK_EQ(PowerUpDelayUs(p, Rail::Sw1), 0U);
  CHECK_EQ(PowerUpDelayUs(p, Rail::Sw2), 0U);
  CHECK_EQ(PowerUpDelayUs(p, Rail::Sw3), 500U);
  CHECK_EQ(PowerUpDelayUs(p, Rail::VrefDdr), 3000U);
  CHECK_EQ(PowerUpDurationUs(p), 3000U);
  p.order = {1, 1, 1, 1, 1, 1, 1};
  CHECK_EQ(PowerUpDurationUs(p), 0U);
}

TEST_CASE("POR_DLY codes give the delays of Table 135") {
  const std::array<uint32_t, 8> ms = {2, 0, 4, 8, 16, 128, 256, 1024};
  for (uint32_t code = 0U; code < ms.size(); ++code) {
    CHECK_EQ(ResetReleaseDelayMs(code).ok(), code != 1U);
    if (code != 1U) {
      CHECK_EQ(ResetReleaseDelayMs(code).value, ms[code]);
    }
  }
  CHECK(!ResetReleaseDelayMs(8U).ok());
}

TEST_CASE("Power-down delays count back from the highest order (section 10.7)") {
  PowerDownSequence s{};
  CHECK(IsPowerDownBypassed(s));
  CHECK_EQ(PowerDownDurationUs(s), 0U);
  s.order = {0, 3, 1, 2, 0, 0, 0};
  CHECK(!IsPowerDownBypassed(s));
  CHECK_EQ(PowerDownDurationUs(s), 6000U);
  CHECK_EQ(PowerDownDelayUs(s, Rail::Sw2), 0U);
  CHECK_EQ(PowerDownDelayUs(s, Rail::Sw1), 6000U);
  CHECK_EQ(PowerDownDelayUs(s, Rail::Sw3), 4000U);
}

TEST_CASE("Each grid accepts its first and last value and refuses one step beyond") {
  CHECK_EQ(ChargeVoltageCode(3500).value, 8U);
  CHECK_EQ(ChargeVoltageCode(4440).value, 55U);
  CHECK(!ChargeVoltageCode(3480).ok() && !ChargeVoltageCode(4460).ok());
  CHECK(!ChargeVoltageCode(3510).ok());
  CHECK_EQ(ChargeVoltageMv(8), 3500U);
  CHECK_EQ(ChargeVoltageMv(9), 3520U);
  CHECK_EQ(ChargeVoltageMv(54), 4420U);
  CHECK_EQ(ChargeVoltageMv(55), 4440U);
  CHECK_EQ(ChargeVoltageMv(63), 4440U);
  CHECK_EQ(ChargeCurrentCode(100).value, 0U);
  CHECK_EQ(ChargeCurrentCode(1000).value, 18U);
  CHECK(!ChargeCurrentCode(50).ok() && !ChargeCurrentCode(1050).ok());
  CHECK(!ChargeCurrentCode(125).ok());
  const std::array<uint32_t, 5> eoc = {5, 10, 20, 30, 50};
  for (uint32_t code = 0U; code < eoc.size(); ++code) {
    CHECK_EQ(TerminationCode(eoc[code]).value, code);
    CHECK_EQ(TerminationMa(code).value, eoc[code]);
  }
  CHECK(!TerminationCode(6).ok() && !TerminationMa(5).ok());
  CHECK_EQ(InputLimitCode(10).value, 0U);
  CHECK_EQ(InputLimitCode(1500).value, 20U);
  CHECK(!InputLimitCode(1499).ok() && !InputLimitMa(21).ok());
  CHECK_EQ(BuckDvsCode(600000).value, 0U);
  CHECK_EQ(BuckDvsCode(1387500).value, 63U);
  CHECK(!BuckDvsCode(587500).ok() && !BuckDvsCode(1400000).ok());
  CHECK(!BuckDvsCode(606000).ok());
  CHECK_EQ(LdoCode(Rail::Ldo2, 1800000).value, 0U);
  CHECK_EQ(LdoCode(Rail::Ldo2, 3300000).value, 15U);
  CHECK(!LdoCode(Rail::Ldo2, 1700000).ok() && !LdoCode(Rail::Ldo2, 1850000).ok());
  CHECK_EQ(LdoCode(Rail::Ldo1, 750000).value, 0U);
  CHECK_EQ(LdoCode(Rail::Ldo1, 800000).value, 1U);
  CHECK_EQ(LdoCode(Rail::Ldo3, 1500000).value, 15U);
  CHECK_EQ(LdoCode(Rail::Ldo1, 1800000).value, 16U);
  CHECK_EQ(LdoCode(Rail::Ldo1, 3300000).value, 31U);
  CHECK(!LdoCode(Rail::Ldo1, 700000).ok() && !LdoCode(Rail::Ldo1, 775000).ok());
  CHECK(!LdoCode(Rail::Ldo1, 1850000).ok() && !LdoCode(Rail::Ldo1, 3400000).ok());
  CHECK(!LdoCode(Rail::Sw1, 1800000).ok());
  CHECK_EQ(CoinVoltageCode(1800).value, 0U);
  CHECK_EQ(CoinVoltageCode(3300).value, 15U);
  CHECK(!CoinVoltageCode(1700).ok() && !CoinVoltageCode(3400).ok() && !CoinVoltageCode(1850).ok());
}
