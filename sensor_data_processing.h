#ifndef SENSOR_DATA_PROCESSING_H
#define SENSOR_DATA_PROCESSING_H

#define MAX_READINGS      10
#define MIN_SENSOR_VALUE  0.0f     /* example units: mm */
#define MAX_SENSOR_VALUE  400.0f
#define MIN_VALID_SAMPLES 3

typedef enum
{
    SENSOR_OK = 0,
    SENSOR_ERR_BAD_ARGS,
    SENSOR_ERR_NOT_ENOUGH_SAMPLES
} sensor_status_t;

int is_valid_reading(float value);
float calculate_median(float readings[], int count);

/* Filters raw readings and returns the median of the valid ones.
 * rejected_count is optional (may be NULL). */
sensor_status_t process_sensor_data(const float raw_readings[],
                                    int total_readings,
                                    float *filtered_value,
                                    int *rejected_count);

#endif
