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
#include <math.h>
#include <unity.h>

#include "tests.h"

void test_energy_meter_first_sample_has_no_energy() {
  EnergyMeter meter;
  TEST_ASSERT_FALSE(meter.has_sample());
  TEST_ASSERT_TRUE(meter.add_sample(42.0f, 1000));
  TEST_ASSERT_TRUE(meter.has_sample());
  TEST_ASSERT_EQUAL_UINT32(1, meter.sample_count());
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.0f, meter.energy_wh());
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 42.0f, meter.last_power_w());
}

void test_energy_meter_constant_power() {
  EnergyMeter meter;
  meter.add_sample(60.0f, 0);
  meter.add_sample(60.0f, 60000);
  // 60 W for 60 s is 1 Wh.
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.0f, meter.energy_wh());
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 60.0f, meter.average_power_w());
  TEST_ASSERT_EQUAL_UINT32(60000, meter.elapsed_ms());
}

void test_energy_meter_trapezoidal_integration() {
  EnergyMeter meter;
  meter.add_sample(0.0f, 0);
  meter.add_sample(100.0f, 36000);
  // The average power over the ramp is 50 W for 36 s, which is 0.5 Wh.
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.5f, meter.energy_wh());
}

void test_energy_meter_does_not_integrate_across_a_gap() {
  EnergyMeter meter(5000);
  meter.add_sample(100.0f, 0);
  meter.add_sample(100.0f, 1000);
  // A 99 s gap with a 5 s limit must not invent energy.
  meter.add_sample(100.0f, 100000);
  meter.add_sample(100.0f, 101000);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.0555556f, meter.energy_wh());
  TEST_ASSERT_EQUAL_UINT32(2000, meter.elapsed_ms());
}

void test_energy_meter_reset() {
  EnergyMeter meter;
  meter.add_sample(60.0f, 0);
  meter.add_sample(60.0f, 60000);
  meter.reset();
  TEST_ASSERT_FALSE(meter.has_sample());
  TEST_ASSERT_EQUAL_UINT32(0, meter.sample_count());
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.0f, meter.energy_wh());
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.0f, meter.peak_power_w());
}

void test_energy_meter_rejects_non_finite_power() {
  EnergyMeter meter;
  meter.add_sample(10.0f, 0);
  TEST_ASSERT_FALSE(meter.add_sample(NAN, 1000));
  TEST_ASSERT_FALSE(meter.add_sample(INFINITY, 2000));
  TEST_ASSERT_EQUAL_UINT32(1, meter.sample_count());
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 10.0f, meter.last_power_w());
}

void test_energy_meter_timestamp_rollover() {
  EnergyMeter meter;
  meter.add_sample(36.0f, 4294967000UL);
  // 1000 ms later the 32-bit millisecond counter has wrapped to 704.
  meter.add_sample(36.0f, 704);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.01f, meter.energy_wh());
  TEST_ASSERT_EQUAL_UINT32(1000, meter.elapsed_ms());
}

void test_energy_meter_negative_power_and_peak() {
  EnergyMeter meter(3600000);
  meter.add_sample(-20.0f, 0);
  meter.add_sample(-20.0f, 1800000);
  // Regenerated energy is negative: -20 W for 0.5 h is -10 Wh.
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, -10.0f, meter.energy_wh());
  TEST_ASSERT_FLOAT_WITHIN(0.00001f, -0.01f, meter.energy_kwh());
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, -20.0f, meter.average_power_w());
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 20.0f, meter.peak_power_w());
}
