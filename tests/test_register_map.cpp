// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_register_map.cpp
 * @brief The register map the driver writes and reads, as the datasheet's register tables give it:
 * every field's position and width, every single bit, and every option's code. The expected values
 * are written out as literals, so a changed shift or code cannot agree with itself.
 */
#include <array>
#include <cstdint>

#include "test_harness.hpp"
#include "test_support.hpp"

using namespace pf1550;
namespace reg = pf1550::reg;

namespace {

/// The codes of some enumerators, comparable as one value.
template <typename... E>
constexpr std::array<uint32_t, sizeof...(E)> Codes(E... e) noexcept {
  return {static_cast<uint32_t>(e)...};
}

} // namespace

TEST_CASE("Register fields sit at the shift and width of their register table") {
  CHECK_EQ(reg::DeviceIdLow::kMask, 0x07U);
  CHECK_EQ(reg::DeviceIdFamily::kMask, 0xF8U);
  CHECK_EQ(reg::CoinVcoin::kMask, 0x0FU);
  CHECK_EQ(reg::BuckIlim::kMask, 0x03U);
  CHECK_EQ(reg::BuckVolt6::kMask, 0x3FU);
  CHECK_EQ(reg::BuckVolt4::kMask, 0x0FU);
  CHECK_EQ(reg::Ldo5Volt::kMask, 0x1FU);
  CHECK_EQ(reg::Ldo4Volt::kMask, 0x0FU);
  CHECK_EQ(reg::StandbyDly::kMask, 0x03U);
  CHECK_EQ(reg::PorDly::kMask, 0x38U);
  CHECK_EQ(reg::TgReset::kMask, 0xC0U);
  CHECK_EQ(reg::PwronDbnc::kMask, 0x03U);
  CHECK_EQ(reg::OnkeyDbnc::kMask, 0x0CU);
  CHECK_EQ(reg::Uvdet::kMask, 0x03U);
  CHECK_EQ(reg::LowSysWarn::kMask, 0x0CU);
  CHECK_EQ(reg::PwrdnSeq::kMask, 0x07U);
  CHECK_EQ(reg::StateInfo::kMask, 0x3FU);
  CHECK_EQ(reg::I2cSlaveAddr::kMask, 0x07U);
  CHECK_EQ(reg::ChgOperMode::kMask, 0x03U);
  CHECK_EQ(reg::Fchgtime::kMask, 0x07U);
  CHECK_EQ(reg::Eoctime::kMask, 0x38U);
  CHECK_EQ(reg::ChgRestart::kMask, 0x03U);
  CHECK_EQ(reg::Ieoc::kMask, 0x70U);
  CHECK_EQ(reg::ChgCc::kMask, 0x1FU);
  CHECK_EQ(reg::PrechgLbThrs::kMask, 0x60U);
  CHECK_EQ(reg::Chgcv::kMask, 0x3FU);
  CHECK_EQ(reg::VsysMin::kMask, 0xC0U);
  CHECK_EQ(reg::Wdtclr::kMask, 0x03U);
  CHECK_EQ(reg::BatfetOc::kMask, 0x30U);
  CHECK_EQ(reg::ThmCnfg::kMask, 0x03U);
  CHECK_EQ(reg::Regtemp::kMask, 0x0CU);
  CHECK_EQ(reg::VbusLinIlim::kMask, 0xF8U);
  CHECK_EQ(reg::VbusDpmReg::kMask, 0x07U);
  CHECK_EQ(reg::VbusOvTdb::kMask, 0x03U);
  CHECK_EQ(reg::SysWkupDly::kMask, 0x30U);
  CHECK_EQ(reg::CvAdj::kMask, 0x0CU);
  CHECK_EQ(reg::CcAdj::kMask, 0x30U);
  CHECK_EQ(reg::Vbus2SysTdb::kMask, 0x03U);
  CHECK_EQ(reg::LedPwmDuty::kMask, 0x3FU);
  CHECK_EQ(reg::LedFreq::kMask, 0x03U);
  CHECK_EQ(reg::LedCurrent::kMask, 0x0CU);
  CHECK_EQ(reg::ChgSnsState::kMask, 0x0FU);
  CHECK_EQ(reg::BattSnsState::kMask, 0x07U);
}

TEST_CASE("Single control and status bits are the ones of their register table") {
  CHECK_EQ(reg::kCoinChen, 0x10U);
  CHECK_EQ(reg::kCtrlEn, 0x01U);
  CHECK_EQ(reg::kCtrlStbyEn, 0x02U);
  CHECK_EQ(reg::kCtrlOmode, 0x04U);
  CHECK_EQ(reg::kCtrlLpwr, 0x08U);
  CHECK_EQ(reg::kBuckDvsSpeed, 0x10U);
  CHECK_EQ(reg::kBuckFpwmInDvs, 0x20U);
  CHECK_EQ(reg::kBuckFpwm, 0x40U);
  CHECK_EQ(reg::kBuckRdisEnb, 0x80U);
  CHECK_EQ(reg::kLdoLsEn, 0x10U);
  CHECK_EQ(reg::kVsnvsLibgdis, 0x20U);
  CHECK_EQ(reg::kStandbyInv, 0x04U);
  CHECK_EQ(reg::kPwronRstEn, 0x10U);
  CHECK_EQ(reg::kRestartEn, 0x20U);
  CHECK_EQ(reg::kRegScpEn, 0x40U);
  CHECK_EQ(reg::kOnkeyRstEn, 0x80U);
  CHECK_EQ(reg::kGotoShip, 0x01U);
  CHECK_EQ(reg::kGotoCoreOff, 0x02U);
  CHECK_EQ(reg::kChgOperWdten, 0x08U);
  CHECK_EQ(reg::kChgOperDisbatfet, 0x10U);
  CHECK_EQ(reg::kTprechg, 0x80U);
  CHECK_EQ(reg::kBovrcDisbatfet, 0x08U);
  CHECK_EQ(reg::kWdTime, 0x40U);
  CHECK_EQ(reg::kBovrcNovbus, 0x80U);
  CHECK_EQ(reg::kThmCold, 0x10U);
  CHECK_EQ(reg::kThmHot, 0x20U);
  CHECK_EQ(reg::kTempFbEn, 0x80U);
  CHECK_EQ(reg::kVinDpmStop, 0x20U);
  CHECK_EQ(reg::kActDisPhy, 0x01U);
  CHECK_EQ(reg::kUsbPhy49, 0x02U);
  CHECK_EQ(reg::kUsbPhyLdo, 0x04U);
  CHECK_EQ(reg::kChgIntGen, 0x01U);
  CHECK_EQ(reg::kEocInt, 0x02U);
  CHECK_EQ(reg::kThmWarm, 0x01U);
  CHECK_EQ(reg::kThmCool, 0x02U);
  CHECK_EQ(reg::kVbus2SysThrsh, 0x04U);
  CHECK_EQ(reg::kLedRamp, 0x40U);
  CHECK_EQ(reg::kLedEn, 0x80U);
  CHECK_EQ(reg::kOvfltBfetEn, 0x01U);
  CHECK_EQ(reg::kWdfltBfetEn, 0x02U);
  CHECK_EQ(reg::kThmsusBfetEn, 0x04U);
  CHECK_EQ(reg::kTshdnBfetEn, 0x08U);
  CHECK_EQ(reg::kTmrfltBfetEn, 0x10U);
  CHECK_EQ(reg::kLedCurrent6mA, 0x04U);
  CHECK_EQ(reg::kLedCfg, 0x10U);
  CHECK_EQ(reg::kLedOvrd, 0x20U);
  CHECK_EQ(reg::kChgSnsWdt, 0x20U);
  CHECK_EQ(reg::kChgSnsThm, 0x40U);
  CHECK_EQ(reg::kChgSnsTreg, 0x80U);
  CHECK_EQ(reg::kBattSnsOc, 0x20U);
  CHECK_EQ(reg::kVbusUvlo, 0x04U);
  CHECK_EQ(reg::kVbusIn2Sys, 0x08U);
  CHECK_EQ(reg::kVbusOvlo, 0x10U);
  CHECK_EQ(reg::kVbusValid, 0x20U);
  CHECK_EQ(reg::kVbusDpm, 0x80U);
}

TEST_CASE("Every option is written with the code the register table gives it") {
  CHECK(Codes(Option::A0, Option::A1, Option::A2, Option::A3, Option::A4, Option::A5, Option::A6,
              Option::A7, Option::A8, Option::A9, Option::Unknown) ==
        (std::array<uint32_t, 11>{0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U, 9U, 10U}));
  CHECK(Codes(PowerState::Wait, PowerState::Run, PowerState::Standby, PowerState::Sleep,
              PowerState::RegsDisable,
              PowerState::Unknown) == (std::array<uint32_t, 6>{0U, 1U, 2U, 3U, 4U, 5U}));
  CHECK(Codes(Rail::Sw1, Rail::Sw2, Rail::Sw3, Rail::Ldo1, Rail::Ldo2, Rail::Ldo3, Rail::VrefDdr) ==
        (std::array<uint32_t, 7>{0U, 1U, 2U, 3U, 4U, 5U, 6U}));
  CHECK(Codes(Dvs::Disabled, Dvs::Enabled) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(SwCurrentLimit::A1p0, SwCurrentLimit::A1p2, SwCurrentLimit::A1p5,
              SwCurrentLimit::A2p0) == (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(DvsSpeed::Us2, DvsSpeed::Us4) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(ChargerMode::Off, ChargerMode::LinearOnly, ChargerMode::Charge) ==
        (std::array<uint32_t, 3>{0U, 1U, 2U}));
  CHECK(Codes(FastChargeTimer::Disabled, FastChargeTimer::Hours2, FastChargeTimer::Hours4,
              FastChargeTimer::Hours6, FastChargeTimer::Hours8, FastChargeTimer::Hours10,
              FastChargeTimer::Hours12, FastChargeTimer::Hours14) ==
        (std::array<uint32_t, 8>{0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U}));
  CHECK(Codes(EocTimer::Debounce16s, EocTimer::Min10, EocTimer::Min20, EocTimer::Min30,
              EocTimer::Min40, EocTimer::Min50, EocTimer::Min60,
              EocTimer::Min70) == (std::array<uint32_t, 8>{0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U}));
  CHECK(Codes(PrechargeTimer::Min30, PrechargeTimer::Min45) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(Restart::Mv100, Restart::Mv150, Restart::Mv200, Restart::Disabled) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(SystemMin::Mv3500, SystemMin::Mv3700, SystemMin::Mv4300) ==
        (std::array<uint32_t, 3>{0U, 1U, 2U}));
  CHECK(Codes(Thermistor::Ignore, Thermistor::Suspend, Thermistor::Jeita1, Thermistor::Jeita2) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(ThermalRegTemp::C80, ThermalRegTemp::C95, ThermalRegTemp::C110) ==
        (std::array<uint32_t, 3>{0U, 1U, 2U}));
  CHECK(Codes(WatchdogTime::S80, WatchdogTime::S32) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(BatfetOc::Disabled, BatfetOc::A2p2, BatfetOc::A2p8, BatfetOc::A3p2) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(Cold::C0, Cold::CMinus10) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(Hot::C60, Hot::C55) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(Cool::C15, Cool::C10) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(Warm::C45, Warm::C50) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(CvAdjust::Mv60, CvAdjust::Mv100, CvAdjust::Mv160, CvAdjust::Mv200) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(CcAdjust::Pct25, CcAdjust::Pct50, CcAdjust::Pct75, CcAdjust::Pct100) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(DpmVoltage::Mv3900, DpmVoltage::Mv4000, DpmVoltage::Mv4100, DpmVoltage::Mv4200,
              DpmVoltage::Mv4300, DpmVoltage::Mv4400, DpmVoltage::Mv4500,
              DpmVoltage::Mv4600) == (std::array<uint32_t, 8>{0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U}));
  CHECK(Codes(DpmStop::Mv200, DpmStop::Mv250) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(ShortDebounce::Us100, ShortDebounce::Ms1, ShortDebounce::Ms10) ==
        (std::array<uint32_t, 3>{0U, 1U, 2U}));
  CHECK(Codes(WakeupDelay::Ms8, WakeupDelay::Ms16, WakeupDelay::Ms32, WakeupDelay::Ms100) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(Vbus2SysThreshold::Mv50, Vbus2SysThreshold::Mv175) ==
        (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(UsbPhyVoltage::V3p3, UsbPhyVoltage::V4p9) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(LedFrequency::Hz1, LedFrequency::Hz0p5, LedFrequency::Hz256, LedFrequency::Hz8) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(LedMode::OnWhileCharging, LedMode::FlashWhileCharging) ==
        (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(StandbyDelay::None, StandbyDelay::Cycles1, StandbyDelay::Cycles2,
              StandbyDelay::Cycles3) == (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(Debounce::Ms31, Debounce::Ms125, Debounce::Ms750) ==
        (std::array<uint32_t, 3>{0U, 1U, 2U}));
  CHECK(Codes(GlobalReset::S4, GlobalReset::S8, GlobalReset::S12, GlobalReset::S16) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(Uvdet::Mv2650, Uvdet::Mv2800, Uvdet::Mv3000, Uvdet::Mv3100) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(LowSysWarn::Mv3300, LowSysWarn::Mv3500, LowSysWarn::Mv3700, LowSysWarn::Mv3900) ==
        (std::array<uint32_t, 4>{0U, 1U, 2U, 3U}));
  CHECK(Codes(AsFoundPolicy::Report, AsFoundPolicy::MakeSafe) == (std::array<uint32_t, 2>{0U, 1U}));
  CHECK(Codes(ChargerState::Precharge, ChargerState::FastChargeCc, ChargerState::FastChargeCv,
              ChargerState::EndOfCharge, ChargerState::Done, ChargerState::TimerFault,
              ChargerState::ThermistorSuspend, ChargerState::Off, ChargerState::BatteryOvervoltage,
              ChargerState::ThermalShutdown, ChargerState::LinearOnly, ChargerState::Unknown) ==
        (std::array<uint32_t, 12>{0U, 1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U, 10U, 12U, 255U}));
  CHECK(Codes(BatteryState::NoValidVbus, BatteryState::BelowPrecharge,
              BatteryState::CannotChargePastPrecharge, BatteryState::AbovePrecharge,
              BatteryState::Overvoltage, BatteryState::NotDetected,
              BatteryState::Unknown) == (std::array<uint32_t, 7>{0U, 1U, 2U, 4U, 5U, 6U, 255U}));
  CHECK(Codes(Fault::None, Fault::TimerFault, Fault::ThermistorSuspend, Fault::ThermalShutdown,
              Fault::BatteryOvervoltage, Fault::BatteryOvercurrent, Fault::WatchdogExpired,
              Fault::BatteryMissing, Fault::UnknownState) ==
        (std::array<uint32_t, 9>{0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U}));
  CHECK(Codes(IrqGroup::Charger, IrqGroup::SwLowSide, IrqGroup::SwHighSide, IrqGroup::SwDvs,
              IrqGroup::Ldo, IrqGroup::Temp, IrqGroup::Onkey,
              IrqGroup::Misc) == (std::array<uint32_t, 8>{0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U}));
  CHECK(Codes(IrqSource::ChgSupplement, IrqSource::ChgBat2Soc, IrqSource::ChgBattery,
              IrqSource::ChgCharger, IrqSource::ChgVbus, IrqSource::ChgVbusDpm,
              IrqSource::ChgThermistor, IrqSource::Sw1LowSideLimit, IrqSource::Sw2LowSideLimit,
              IrqSource::Sw3LowSideLimit, IrqSource::Sw1HighSideLimit, IrqSource::Sw2HighSideLimit,
              IrqSource::Sw3HighSideLimit, IrqSource::Sw1DvsDone, IrqSource::Sw2DvsDone,
              IrqSource::Ldo1Fault, IrqSource::Ldo2Fault, IrqSource::Ldo3Fault, IrqSource::Temp110,
              IrqSource::Temp125, IrqSource::OnkeyPush, IrqSource::Onkey1s, IrqSource::Onkey2s,
              IrqSource::Onkey3s, IrqSource::Onkey4s, IrqSource::Onkey8s, IrqSource::PowerUp,
              IrqSource::PowerDown, IrqSource::PwronChange, IrqSource::LowSysWarning,
              IrqSource::SysOvervoltage) ==
        (std::array<uint32_t, 31>{0U,  1U,  2U,  3U,  4U,  5U,  6U,  7U,  8U,  9U,  10U,
                                  11U, 12U, 13U, 14U, 15U, 16U, 17U, 18U, 19U, 20U, 21U,
                                  22U, 23U, 24U, 25U, 26U, 27U, 28U, 29U, 30U}));
}
