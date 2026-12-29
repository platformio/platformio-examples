Unit Testing: Energy Meter
==========================

This example shows how to unit test a project that consists of more than
one component, without copying the tests into separate ``embedded`` and
``desktop`` folders.

A small DC motor drive is split into two private libraries:

* ``lib/energy_meter`` integrates instantaneous power samples into energy
  (Wh/kWh), using trapezoidal integration. It handles a gap in the samples,
  negative (regenerated) power, non-finite sensor values and a millisecond
  counter roll-over.
* ``lib/motor_power`` converts between electrical power, mechanical power,
  torque, current and efficiency.

Neither library depends on Arduino, so the same code can be tested on a
desktop machine and on the target board. ``src/main.cpp`` feeds simulated
voltage, current, torque and speed readings into both libraries; replace
the simulated samples with readings from a current sensor (for example an
INA219 or INA226) and a tachometer to use it with real hardware.

Multi-file test layout
----------------------

All tests live in one folder, ``test/test_common``, and both environments
select it with ``test_filter`` in ``platformio.ini``:

.. code-block:: text

    test/test_common/
    |-- tests.h                  declarations of every test function
    |-- test_energy_meter.cpp    tests for lib/energy_meter
    |-- test_motor_power.cpp     tests for lib/motor_power
    `-- test_main.cpp            setUp(), tearDown() and the Unity runner

Unity requires ``setUp()``, ``tearDown()`` and the test runner to be
defined exactly once, however many files the suite is split into. That is
why the test functions are declared in ``tests.h`` and called from the
single runner in ``test_main.cpp``, instead of every test file providing
its own ``main()``/``setup()``.

To test another component, add ``test_<component>.cpp`` in the same
folder, declare its test functions in ``tests.h`` and add ``RUN_TEST``
lines in ``test_main.cpp``. No new test folder or environment is needed.

Running the tests
-----------------

Run the tests on the desktop machine (no board required):

.. code-block:: bash

    pio test -e native

Run the same tests on an Arduino Uno:

.. code-block:: bash

    pio test -e uno

Build and upload the example sketch:

.. code-block:: bash

    pio run -e uno -t upload
    pio device monitor

Expected serial output (115200 baud) repeats a simulated load cycle, for
example:

.. code-block:: text

    DC motor energy meter
    electrical=0.00 W mechanical=0.00 W efficiency=0.0 % energy=0.0000 Wh
    electrical=21.60 W mechanical=7.54 W efficiency=34.9 % energy=0.0030 Wh
    electrical=28.80 W mechanical=18.85 W efficiency=65.4 % energy=0.0100 Wh
