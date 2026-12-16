# Sensor Data Processing and Validation in C

Small embedded-C demo: simulated sensor readings are validated and filtered
with a median filter. No hardware is used.

## Features
- Range check on each reading (configurable limits, example units: mm)
- Rejects invalid values, including NaN
- Median filter, so occasional spikes do not change the result
- Clear status codes: OK, bad arguments, not enough valid samples
- Fixed-size buffers, no dynamic memory
- Unit tests, including boundary values and bad input

## Files
- `sensor_data_processing.c/.h`: the logic (no printing, easy to test)
- `main.c`: demo program
- `test_sensor_data_processing.c`: unit tests

## Run (needs gcc and make)
    make test
    make run

Sample input: 98, 99, 100, 101, 150, -5
Output: 1 rejected reading, filtered value 100.00

## Limitations
Simulated readings only. No sensor driver, ultrasonic-specific calibration,
or remote communication. Float math is fine on a PC; on a small MCU without
a floating-point unit, integer math would be preferred.

## Possible next steps
- Calibration offset applied after filtering
- Remote command handling and saving settings
- Run on an STM32 or ESP32 sensor task
