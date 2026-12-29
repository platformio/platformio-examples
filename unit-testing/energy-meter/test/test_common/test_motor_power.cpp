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
#include <math.h>
#include <motor_power.h>
#include <unity.h>

#include "tests.h"

void test_motor_power_electrical_power() {
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 30.0f,
                           MotorPower::electrical_power_w(12.0f, 2.5f));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, -30.0f,
                           MotorPower::electrical_power_w(12.0f, -2.5f));
}

void test_motor_power_mechanical_power() {
  // 0.1 Nm at 1500 rpm is 0.1 * 1500 * 2 * pi / 60 = 15.708 W.
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 15.708f,
                           MotorPower::mechanical_power_w(0.1f, 1500.0f));
}

void test_motor_power_torque_is_inverse_of_mechanical_power() {
  const float power_w = MotorPower::mechanical_power_w(0.25f, 1200.0f);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.25f,
                           MotorPower::torque_nm(power_w, 1200.0f));
}

void test_motor_power_current() {
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 2.5f, MotorPower::current_a(30.0f, 12.0f));
}

void test_motor_power_efficiency() {
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 60.0f,
                           MotorPower::efficiency_percent(18.0f, 30.0f));
}

void test_motor_power_invalid_inputs() {
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, MotorPower::torque_nm(10.0f, 0.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, MotorPower::current_a(10.0f, 0.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f,
                           MotorPower::efficiency_percent(10.0f, 0.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f,
                           MotorPower::electrical_power_w(NAN, 1.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f,
                           MotorPower::mechanical_power_w(INFINITY, 1.0f));
}
