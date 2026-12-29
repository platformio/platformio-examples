/*
 Copyright (c) 2014-present PlatformIO <contact@piolabs.com>

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

     http://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
**/
#include <unity.h>

#include "tests.h"

// Unity requires these functions to be defined exactly once, no matter
// how many test files the suite is split into.
void setUp() {}
void tearDown() {}

namespace {
int run_tests() {
  UNITY_BEGIN();

  RUN_TEST(test_energy_meter_first_sample_has_no_energy);
  RUN_TEST(test_energy_meter_constant_power);
  RUN_TEST(test_energy_meter_trapezoidal_integration);
  RUN_TEST(test_energy_meter_does_not_integrate_across_a_gap);
  RUN_TEST(test_energy_meter_reset);
  RUN_TEST(test_energy_meter_rejects_non_finite_power);
  RUN_TEST(test_energy_meter_timestamp_rollover);
  RUN_TEST(test_energy_meter_negative_power_and_peak);

  RUN_TEST(test_motor_power_electrical_power);
  RUN_TEST(test_motor_power_mechanical_power);
  RUN_TEST(test_motor_power_torque_is_inverse_of_mechanical_power);
  RUN_TEST(test_motor_power_current);
  RUN_TEST(test_motor_power_efficiency);
  RUN_TEST(test_motor_power_invalid_inputs);

  return UNITY_END();
}
}  // namespace

#ifdef ARDUINO
#include <Arduino.h>

void setup() {
  // Wait for the serial connection to be established.
  delay(2000);
  run_tests();
}

void loop() {}
#else
int main() { return run_tests(); }
#endif
