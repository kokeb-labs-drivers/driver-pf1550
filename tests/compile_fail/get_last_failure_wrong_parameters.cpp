// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file get_last_failure_wrong_parameters.cpp
 * @brief Must NOT compile: a `GetLastFailure` hook with the wrong parameters is a mistake, not "no
 * hook" (handbook KB-CPP20-007).
 *
 * EXPECT: GetLastFailure hook must be
 */
#include <cstddef>
#include <cstdint>

#include "pf1550.hpp"

class WrongHookPort : public pf1550::I2cInterface<WrongHookPort> {
public:
  bool EnsureInitialized() noexcept {
    return true;
  }
  bool Write(uint8_t addr, const uint8_t* data, std::size_t len) noexcept {
    (void)addr;
    (void)data;
    return len > 0U;
  }
  bool WriteRead(uint8_t addr, const uint8_t* tx, std::size_t tx_len, uint8_t* rx,
                 std::size_t rx_len) noexcept {
    (void)addr;
    (void)tx;
    (void)rx;
    return (tx_len > 0U) && (rx_len > 0U);
  }
  void DelayUs(uint32_t us) noexcept {
    (void)us;
  }
  bool GetLastFailure() noexcept {
    return true;
  }
};

int main() {
  WrongHookPort port;
  pf1550::PF1550<WrongHookPort> sensor(port, pf1550::Config{});
  return static_cast<int>(sensor.EnsureInitialized().error);
}
