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
#ifndef TESTS_H
#define TESTS_H

// Declarations shared by the test files in this folder.
//
// A multi-component project does not need one test folder per component,
// and it must not define setUp(), tearDown() or the Unity runner more
// than once. Instead, each component gets its own test_*.cpp file, the
// test functions are declared here, and test_main.cpp contains the single
// runner that calls them all. To test another component, add a file,
// declare its tests here and add RUN_TEST lines in test_main.cpp.

void test_energy_meter_first_sample_has_no_energy();
void test_energy_meter_constant_power();
void test_energy_meter_trapezoidal_integration();
void test_energy_meter_does_not_integrate_across_a_gap();
void test_energy_meter_reset();
void test_energy_meter_rejects_non_finite_power();
void test_energy_meter_timestamp_rollover();
void test_energy_meter_negative_power_and_peak();

void test_motor_power_electrical_power();
void test_motor_power_mechanical_power();
void test_motor_power_torque_is_inverse_of_mechanical_power();
void test_motor_power_current();
void test_motor_power_efficiency();
void test_motor_power_invalid_inputs();

#endif  // TESTS_H
