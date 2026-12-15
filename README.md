
# Sensor Data Processing and Validation in C

## Overview

This is a small embedded-C demonstration project that
simulates sensor measurements and processes the readings
using validation and median filtering.

## Features

- Sensor reading validation
- Configurable minimum and maximum reading limits
- Rejection of invalid measurements
- Median filtering to reduce the effect of occasional spikes
- Error handling when insufficient valid samples are available
- Fixed-size buffers to keep memory usage predictable

## Implementation

The project uses C and standard library functions.

The processing flow is:

1. Receive a batch of sensor readings.
2. Validate each reading against configured limits.
3. Store valid readings in a fixed-size buffer.
4. Sort the valid readings.
5. Calculate the median.
6. Return the processing status and filtered result.

## Sample Input

98, 99, 100, 101, 150, -5

## Sample Output

Invalid reading rejected: -5.00

Filtered sensor value: 100.00

## How to Run

Compile using GCC:

gcc sensor_data_processing.c -o sensor_demo

Run:

./sensor_demo

## Design Considerations

- Fixed-size buffers avoid dynamic memory allocation.
- Input validation prevents out-of-range readings from
  entering the filtering stage.
- Median filtering reduces sensitivity to occasional spikes.
- Processing logic is separated into individual functions.

## Limitations

This is a standalone demonstration using simulated sensor
readings. It does not include physical sensor acquisition,
ultrasonic-specific calibration, hardware drivers, or
remote cloud communication.

## Future Improvements

- Separate interface and implementation files.
- Add unit tests and boundary-condition testing.
- Integrate with an STM32 sensor acquisition task.
- Add calibration offset and remote command handling.
