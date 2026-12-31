// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_documented.cpp
 * @brief Every code of each voltage and current grid against the data sheet tables (31, 37, 41,
 * 43, 159, 160, 163), and the ends of the configuration limits.
 */
#include <array>

#include "pf1550_codec.hpp"
#include "pf1550_config.hpp"
#include "test_support.hpp"

using namespace pf1550;
using namespace pf1550_test;

namespace {

/// `BaseConfig()` changed by `change`, validated.
Error With(Config c, void (*change)(Config&)) {
  change(c);
  return Validate(c);
}

} // namespace

TEST_CASE("documented: charge voltage is 3.50 V plus 20 mV per code, 8 to 55 (Table 160)") {
  for (uint32_t code = 8; code <= 55; ++code) {
    const uint32_t mv = 3500U + (20U * (code - 8U));
    CHECK_EQ(ChargeVoltageCode(mv).value, code);
    CHECK_EQ(ChargeVoltageMv(code), mv);
    CHECK(!ChargeVoltageCode(mv + 10U).ok());
  }
  CHECK_EQ(ChargeVoltageMv(56), 4440U);
  CHECK(!ChargeVoltageCode(4460).ok());
}

TEST_CASE("documented: charge current is 100 mA plus 50 mA per code, 0 to 18 (Table 159)") {
  for (uint32_t code = 0; code <= 18; ++code) {
    const uint32_t ma = 100U + (50U * code);
    CHECK_EQ(ChargeCurrentCode(ma).value, code);
    CHECK_EQ(ChargeCurrentMa(code).value, ma);
    CHECK(!ChargeCurrentCode(ma + 25U).ok());
  }
  CHECK(!ChargeCurrentCode(50).ok());
  CHECK(!ChargeCurrentCode(1050).ok());
}

TEST_CASE("documented: the input current limit and termination tables (Tables 58, 163)") {
  constexpr std::array<uint32_t, 21> kLimit{10,  15,  20,  25,  30,  35,  40,  45,  50,   100, 150,
                                            200, 300, 400, 500, 600, 700, 800, 900, 1000, 1500};
  for (uint32_t code = 0; code < kLimit.size(); ++code) {
    CHECK_EQ(InputLimitMa(code).value, kLimit[code]);
    CHECK_EQ(InputLimitCode(kLimit[code]).value, code);
  }
  CHECK(!InputLimitCode(11).ok());
  constexpr std::array<uint32_t, 5> kEnd{5, 10, 20, 30, 50};
  for (uint32_t code = 0; code < kEnd.size(); ++code) {
    CHECK_EQ(TerminationCode(kEnd[code]).value, code);
    CHECK_EQ(TerminationMa(code).value, kEnd[code]);
  }
  CHECK(!TerminationCode(15).ok());
}

TEST_CASE("documented: the buck tables (Tables 31 and 37)") {
  for (uint32_t code = 0; code < 64; ++code) {
    const uint32_t uv = 600'000U + (12'500U * code);
    CHECK_EQ(BuckDvsCode(uv).value, code);
    CHECK_EQ(BuckDvsUv(code), uv);
    CHECK(!BuckDvsCode(uv + 5000U).ok());
  }
  CHECK(!BuckDvsCode(587'500).ok());
  CHECK(!BuckDvsCode(1'400'000).ok());
  constexpr std::array<uint32_t, 8> kFixed{1'100'000, 1'200'000, 1'350'000, 1'500'000,
                                           1'800'000, 2'500'000, 3'000'000, 3'300'000};
  for (uint32_t code = 0; code < kFixed.size(); ++code) {
    CHECK_EQ(BuckFixedUvOf(code), kFixed[code]);
  }
  for (uint32_t code = 0; code < 16; ++code) {
    CHECK_EQ(Sw3Uv(code), 1'800'000U + (100'000U * code));
  }
}

TEST_CASE("documented: the LDO tables (Tables 41 and 43)") {
  for (const Rail rail : {Rail::Ldo1, Rail::Ldo3}) {
    // Codes 0 to 15 are 0.75 to 1.50 V in 50 mV steps, 16 to 31 are 1.8 to 3.3 V in 100 mV.
    for (uint32_t code = 0; code < 32; ++code) {
      const uint32_t uv =
          (code < 16U) ? (750'000U + (50'000U * code)) : (1'800'000U + (100'000U * (code - 16U)));
      CHECK_EQ(LdoCode(rail, uv).value, code);
      CHECK_EQ(LdoUv(rail, code), uv);
    }
    CHECK(!LdoCode(rail, 700'000).ok());
    CHECK(!LdoCode(rail, 775'000).ok());
    CHECK(!LdoCode(rail, 1'550'000).ok());
    CHECK(!LdoCode(rail, 1'850'000).ok());
    CHECK(!LdoCode(rail, 3'400'000).ok());
  }
  for (uint32_t code = 0; code < 16; ++code) {
    const uint32_t uv = 1'800'000U + (100'000U * code);
    CHECK_EQ(LdoCode(Rail::Ldo2, uv).value, code);
    CHECK_EQ(LdoUv(Rail::Ldo2, code), uv);
  }
  CHECK(!LdoCode(Rail::Ldo2, 1'700'000).ok());
  CHECK(!LdoCode(Rail::Ldo2, 1'850'000).ok());
  CHECK(!LdoCode(Rail::Ldo2, 3'400'000).ok());
  CHECK(!LdoCode(Rail::VrefDdr, 1'800'000).ok());
}

TEST_CASE("documented: coin cell charge voltage is 1.8 V plus 100 mV per code") {
  for (uint32_t code = 0; code < 16; ++code) {
    CHECK_EQ(CoinVoltageCode(1800U + (100U * code)).value, code);
  }
  CHECK(!CoinVoltageCode(1700).ok());
  CHECK(!CoinVoltageCode(1850).ok());
  CHECK(!CoinVoltageCode(3400).ok());
}

TEST_CASE("documented: the ends of the cell, supply and LED limits") {
  CHECK_EQ(With(BaseConfig(), [](Config& c) { c.limits.cell_max_mv = 3500; }), Error::Ok);
  CHECK_EQ(With(BaseConfig(), [](Config& c) { c.limits.cell_max_mv = 4440; }), Error::Ok);
  CHECK_EQ(With(BaseConfig(), [](Config& c) { c.limits.cell_max_charge_ma = 100; }), Error::Ok);
  CHECK_EQ(With(BaseConfig(), [](Config& c) { c.limits.cell_max_charge_ma = 1000; }), Error::Ok);
  CHECK_EQ(With(BaseConfig(), [](Config& c) { c.limits.input_max_ma = 10; }), Error::Ok);
  CHECK_EQ(With(BaseConfig(), [](Config& c) { c.limits.input_max_ma = 1500; }), Error::Ok);
  CHECK_EQ(With(BaseConfig(),
                [](Config& c) {
                  c.led.apply = true;
                  c.led.duty_32nds = 32;
                }),
           Error::Ok);
  // Above 1.8 V the coin cell must tolerate 3.3 V (C40); at 1.8 V it need not.
  CHECK_EQ(With(BaseConfig(),
                [](Config& c) {
                  c.coin.apply = true;
                  c.coin.voltage_mv = 1800;
                  c.limits.coin_cell_max_mv = 1800;
                }),
           Error::Ok);
  CHECK_EQ(With(BaseConfig(),
                [](Config& c) {
                  c.coin.apply = true;
                  c.coin.voltage_mv = 1900;
                  c.limits.coin_cell_max_mv = 3200;
                }),
           Error::OutOfLimits);
}
