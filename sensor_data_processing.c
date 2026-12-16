#include <math.h>
#include <stddef.h>
#include "sensor_data_processing.h"

/* Check whether a sensor reading is within the allowed range.
 * NaN is rejected explicitly: comparisons with NaN are always false,
 * so the range check alone would let it through. */
int is_valid_reading(float value)
{
    if (isnan(value))
    {
        return 0;
    }
    if (value < MIN_SENSOR_VALUE || value > MAX_SENSOR_VALUE)
    {
        return 0;
    }
    return 1;
}

/* Sort sensor readings in ascending order (bubble sort, fine for 10 items) */
static void sort_readings(float readings[], int count)
{
    int i, j;
    float temp;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (readings[j] > readings[j + 1])
            {
                temp = readings[j];
                readings[j] = readings[j + 1];
                readings[j + 1] = temp;
            }
        }
    }
}

/* Calculate the median of the readings (sorts the array in place) */
float calculate_median(float readings[], int count)
{
    sort_readings(readings, count);

    if (count % 2 == 1)
    {
        return readings[count / 2];
    }
    return (readings[count / 2 - 1] + readings[count / 2]) / 2.0f;
}

/* Process sensor readings and return the filtered result */
sensor_status_t process_sensor_data(const float raw_readings[],
                                    int total_readings,
                                    float *filtered_value,
                                    int *rejected_count)
{
    float valid_readings[MAX_READINGS];
    int valid_count = 0;
    int i;

    if (raw_readings == NULL || filtered_value == NULL ||
        total_readings <= 0 || total_readings > MAX_READINGS)
    {
        return SENSOR_ERR_BAD_ARGS;
    }

    for (i = 0; i < total_readings; i++)
    {
        if (is_valid_reading(raw_readings[i]))
        {
            valid_readings[valid_count] = raw_readings[i];
            valid_count++;
        }
    }

    if (rejected_count != NULL)
    {
        *rejected_count = total_readings - valid_count;
    }

    if (valid_count < MIN_VALID_SAMPLES)
    {
        return SENSOR_ERR_NOT_ENOUGH_SAMPLES;
    }

    *filtered_value = calculate_median(valid_readings, valid_count);
    return SENSOR_OK;
}
