
#include <stdio.h>

#define MAX_READINGS 10
#define MIN_SENSOR_VALUE 0.0f
#define MAX_SENSOR_VALUE 400.0f
#define MIN_VALID_SAMPLES 3

/* Check whether a sensor reading is within the allowed range */
int is_valid_reading(float value)
{
    if (value < MIN_SENSOR_VALUE || value > MAX_SENSOR_VALUE)
    {
        return 0;
    }

    return 1;
}

/* Sort sensor readings in ascending order */
void sort_readings(float readings[], int count)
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

/* Calculate the median of the readings */
float calculate_median(float readings[], int count)
{
    sort_readings(readings, count);

    if (count % 2 == 1)
    {
        return readings[count / 2];
    }

    return (readings[count / 2 - 1] +
            readings[count / 2]) / 2.0f;
}

/* Process sensor readings and return the filtered result */
int process_sensor_data(float raw_readings[],
                        int total_readings,
                        float *filtered_value)
{
    float valid_readings[MAX_READINGS];
    int valid_count = 0;
    int i;

    if (raw_readings == NULL || filtered_value == NULL ||
        total_readings <= 0 || total_readings > MAX_READINGS)
    {
        return 0;
    }

    for (i = 0; i < total_readings; i++)
    {
        if (is_valid_reading(raw_readings[i]))
        {
            valid_readings[valid_count] = raw_readings[i];
            valid_count++;
        }
        else
        {
            printf("Invalid reading rejected: %.2f\n",
                   raw_readings[i]);
        }
    }

    if (valid_count < MIN_VALID_SAMPLES)
    {
        printf("Error: Not enough valid sensor readings.\n");
        return 0;
    }

    *filtered_value = calculate_median(valid_readings,
                                       valid_count);

    return 1;
}

int main(void)
{
    float sensor_readings[] = {
        98.0f, 99.0f, 100.0f, 101.0f, 150.0f, -5.0f
    };

    int total_readings =
        sizeof(sensor_readings) / sizeof(sensor_readings[0]);

    float filtered_value = 0.0f;

    printf("Sensor Data Processing Demo\n");
    printf("----------------------------\n");

    if (process_sensor_data(sensor_readings,
                            total_readings,
                            &filtered_value))
    {
        printf("\nFiltered sensor value: %.2f\n",
               filtered_value);
    }
    else
    {
        printf("\nSensor data processing failed.\n");
    }

    return 0;
}
