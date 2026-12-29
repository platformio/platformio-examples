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
#include <float.h>
#include <motor_power.h>

namespace {
const float kPi = 3.14159265358979323846f;

bool is_finite(float value) { return value >= -FLT_MAX && value <= FLT_MAX; }

float checked(float value) { return is_finite(value) ? value : 0.0f; }
}  // namespace

float MotorPower::electrical_power_w(float voltage_v, float current_a) {
  if (!is_finite(voltage_v) || !is_finite(current_a)) {
    return 0.0f;
  }
  return checked(voltage_v * current_a);
}

float MotorPower::mechanical_power_w(float torque_nm, float speed_rpm) {
  if (!is_finite(torque_nm) || !is_finite(speed_rpm)) {
    return 0.0f;
  }
  // rpm to rad/s is rpm * 2 * pi / 60.
  return checked(torque_nm * speed_rpm * 2.0f * kPi / 60.0f);
}

float MotorPower::torque_nm(float mechanical_power_w, float speed_rpm) {
  if (!is_finite(mechanical_power_w) || !is_finite(speed_rpm) ||
      speed_rpm == 0.0f) {
    return 0.0f;
  }
  return checked(mechanical_power_w * 60.0f / (speed_rpm * 2.0f * kPi));
}

float MotorPower::current_a(float electrical_power_w, float voltage_v) {
  if (!is_finite(electrical_power_w) || !is_finite(voltage_v) ||
      voltage_v == 0.0f) {
    return 0.0f;
  }
  return checked(electrical_power_w / voltage_v);
}

float MotorPower::efficiency_percent(float mechanical_power_w,
                                     float electrical_power_w) {
  if (!is_finite(mechanical_power_w) || !is_finite(electrical_power_w) ||
      electrical_power_w == 0.0f) {
    return 0.0f;
  }
  return checked(100.0f * mechanical_power_w / electrical_power_w);
}
