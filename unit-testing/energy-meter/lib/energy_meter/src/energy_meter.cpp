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
#include <energy_meter.h>
#include <float.h>

namespace {
bool is_finite(float value) { return value >= -FLT_MAX && value <= FLT_MAX; }
float magnitude(float value) { return value < 0.0f ? -value : value; }
}  // namespace

EnergyMeter::EnergyMeter(uint32_t max_gap_ms)
    : max_gap_ms_(max_gap_ms),
      energy_wh_(0.0f),
      last_power_w_(0.0f),
      peak_power_w_(0.0f),
      last_timestamp_ms_(0),
      elapsed_ms_(0),
      sample_count_(0),
      has_sample_(false) {}

bool EnergyMeter::add_sample(float power_w, uint32_t timestamp_ms) {
  if (!is_finite(power_w)) {
    return false;
  }
  if (has_sample_) {
    const uint32_t interval_ms = timestamp_ms - last_timestamp_ms_;
    if (interval_ms <= max_gap_ms_) {
      // Trapezoidal integration. W * ms / 3,600,000 = Wh.
      const float average_power_w = 0.5f * (last_power_w_ + power_w);
      energy_wh_ +=
          average_power_w * static_cast<float>(interval_ms) / 3600000.0f;
      elapsed_ms_ += interval_ms;
    }
    // For a longer gap, add nothing: the load during the gap is
    // unknown. This sample starts a new integration segment.
  }
  last_power_w_ = power_w;
  last_timestamp_ms_ = timestamp_ms;
  has_sample_ = true;
  ++sample_count_;
  if (magnitude(power_w) > peak_power_w_) {
    peak_power_w_ = magnitude(power_w);
  }
  return true;
}

void EnergyMeter::reset() {
  energy_wh_ = 0.0f;
  last_power_w_ = 0.0f;
  peak_power_w_ = 0.0f;
  last_timestamp_ms_ = 0;
  elapsed_ms_ = 0;
  sample_count_ = 0;
  has_sample_ = false;
}

float EnergyMeter::energy_wh() const { return energy_wh_; }
float EnergyMeter::energy_kwh() const { return energy_wh_ / 1000.0f; }
float EnergyMeter::average_power_w() const {
  if (elapsed_ms_ == 0) {
    return 0.0f;
  }
  return energy_wh_ * 3600000.0f / static_cast<float>(elapsed_ms_);
}
float EnergyMeter::last_power_w() const { return last_power_w_; }
float EnergyMeter::peak_power_w() const { return peak_power_w_; }
uint32_t EnergyMeter::elapsed_ms() const { return elapsed_ms_; }
uint32_t EnergyMeter::sample_count() const { return sample_count_; }
bool EnergyMeter::has_sample() const { return has_sample_; }
