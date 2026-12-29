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
#include <Arduino.h>
#include <energy_meter.h>
#include <motor_power.h>

namespace {
// Simulated sensor readings for a small DC motor. Replace these arrays
// with readings from, for example, an INA219/INA226 current sensor and a
// tachometer when using the example with real hardware.
struct Sample {
  float voltage_v;
  float current_a;
  float torque_nm;
  float speed_rpm;
};

const Sample kSamples[] = {
    {12.0f, 0.0f, 0.00f, 0.0f},    {12.0f, 1.8f, 0.08f, 900.0f},
    {12.0f, 2.4f, 0.12f, 1500.0f}, {11.8f, 2.1f, 0.11f, 1450.0f},
    {12.1f, 1.2f, 0.06f, 1200.0f}, {12.0f, 0.0f, 0.00f, 0.0f},
};
const size_t kSampleCount = sizeof(kSamples) / sizeof(kSamples[0]);
const unsigned long kSampleIntervalMs = 1000;

EnergyMeter energy_meter;
size_t sample_index = 0;
unsigned long last_sample_ms = 0;
}  // namespace

void setup() {
  Serial.begin(115200);
  Serial.println("DC motor energy meter");
}

void loop() {
  const unsigned long now_ms = millis();
  if (now_ms - last_sample_ms < kSampleIntervalMs) {
    return;
  }
  last_sample_ms = now_ms;

  const Sample& sample = kSamples[sample_index];
  sample_index = (sample_index + 1) % kSampleCount;

  const float electrical_w =
      MotorPower::electrical_power_w(sample.voltage_v, sample.current_a);
  const float mechanical_w =
      MotorPower::mechanical_power_w(sample.torque_nm, sample.speed_rpm);
  energy_meter.add_sample(electrical_w, static_cast<uint32_t>(now_ms));

  Serial.print("electrical=");
  Serial.print(electrical_w, 2);
  Serial.print(" W mechanical=");
  Serial.print(mechanical_w, 2);
  Serial.print(" W efficiency=");
  Serial.print(MotorPower::efficiency_percent(mechanical_w, electrical_w), 1);
  Serial.print(" % energy=");
  Serial.print(energy_meter.energy_wh(), 4);
  Serial.println(" Wh");
}
