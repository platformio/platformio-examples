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
#ifndef MOTOR_POWER_H
#define MOTOR_POWER_H

// Small, hardware-independent calculations for a DC motor drive.
//
// Keeping these calculations in a private library, rather than in the
// Arduino sketch, lets them be unit tested on a desktop machine as well
// as on the target board. Invalid inputs (non-finite values, or a zero
// divisor) return 0 instead of propagating NaN through a control loop.
class MotorPower {
 public:
  // Electrical input power: P = V * I.
  static float electrical_power_w(float voltage_v, float current_a);

  // Mechanical output power: P = torque * angular velocity.
  static float mechanical_power_w(float torque_nm, float speed_rpm);

  // Shaft torque for a mechanical power at a given speed.
  static float torque_nm(float mechanical_power_w, float speed_rpm);

  // Current drawn for an electrical power at a given bus voltage.
  static float current_a(float electrical_power_w, float voltage_v);

  // Efficiency as a percentage. The result is not clamped: a value
  // above 100% in a real system points to a sensor or wiring error,
  // which is useful diagnostic information.
  static float efficiency_percent(float mechanical_power_w,
                                  float electrical_power_w);
};

#endif  // MOTOR_POWER_H
