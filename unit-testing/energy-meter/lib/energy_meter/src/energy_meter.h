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
#ifndef ENERGY_METER_H
#define ENERGY_METER_H

#include <stdint.h>

// Integrates instantaneous power samples into consumed energy.
//
// The class is deliberately free of Arduino dependencies so the same code
// can run in firmware and in a native (desktop) unit test. Timestamps are
// monotonic milliseconds, for example the value returned by millis().
// Unsigned subtraction also handles a millis() roll-over, provided samples
// are taken more often than the roll-over period.
class EnergyMeter {
 public:
  // Samples separated by more than max_gap_ms are not integrated across
  // the gap. This avoids inventing energy for a period in which a sensor
  // was disconnected or the device was asleep. The sample after a gap
  // starts a new integration segment.
  explicit EnergyMeter(uint32_t max_gap_ms = 60000);

  // Add one power sample. Negative power is accepted and represents
  // regenerated or exported energy. Returns false, without changing the
  // meter, for a non-finite power value.
  bool add_sample(float power_w, uint32_t timestamp_ms);

  void reset();

  float energy_wh() const;
  float energy_kwh() const;
  // Mean power over the time that was actually integrated.
  float average_power_w() const;
  float last_power_w() const;
  // Largest power magnitude seen since construction or reset().
  float peak_power_w() const;
  uint32_t elapsed_ms() const;
  uint32_t sample_count() const;
  bool has_sample() const;

 private:
  uint32_t max_gap_ms_;
  float energy_wh_;
  float last_power_w_;
  float peak_power_w_;
  uint32_t last_timestamp_ms_;
  uint32_t elapsed_ms_;
  uint32_t sample_count_;
  bool has_sample_;
};

#endif  // ENERGY_METER_H
