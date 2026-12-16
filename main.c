#include <stdio.h>
#include "sensor_data_processing.h"

int main(void)
{
    float sensor_readings[] = { 98.0f, 99.0f, 100.0f, 101.0f, 150.0f, -5.0f };
    int total_readings = sizeof(sensor_readings) / sizeof(sensor_readings[0]);
    float filtered_value = 0.0f;
    int rejected = 0;

    printf("Sensor Data Processing Demo\n");
    printf("----------------------------\n");

    sensor_status_t status = process_sensor_data(sensor_readings,
                                                 total_readings,
                                                 &filtered_value,
                                                 &rejected);
    printf("Rejected readings: %d\n", rejected);

    if (status == SENSOR_OK)
    {
        printf("Filtered sensor value: %.2f\n", filtered_value);
    }
    else if (status == SENSOR_ERR_NOT_ENOUGH_SAMPLES)
    {
        printf("Error: not enough valid sensor readings.\n");
    }
    else
    {
        printf("Error: bad input.\n");
    }
    return status == SENSOR_OK ? 0 : 1;
}
