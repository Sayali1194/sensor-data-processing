#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "sensor_data_processing.h"

static int close_to(float a, float b)
{
    return fabsf(a - b) < 0.001f;
}

static void test_valid_reading_limits(void)
{
    assert(is_valid_reading(0.0f));        /* lower boundary is allowed */
    assert(is_valid_reading(400.0f));      /* upper boundary is allowed */
    assert(!is_valid_reading(-0.1f));
    assert(!is_valid_reading(400.1f));
    assert(!is_valid_reading(NAN));        /* the bug the first version had */
}

static void test_median_odd_and_even(void)
{
    float odd[]  = { 30.0f, 10.0f, 20.0f };
    float even[] = { 40.0f, 10.0f, 30.0f, 20.0f };
    assert(close_to(calculate_median(odd, 3), 20.0f));
    assert(close_to(calculate_median(even, 4), 25.0f));
}

static void test_demo_input(void)
{
    const float in[] = { 98.0f, 99.0f, 100.0f, 101.0f, 150.0f, -5.0f };
    float out = 0.0f;
    int rejected = 0;
    assert(process_sensor_data(in, 6, &out, &rejected) == SENSOR_OK);
    assert(close_to(out, 100.0f));
    assert(rejected == 1);
}

static void test_spike_is_ignored(void)
{
    const float in[] = { 100.0f, 101.0f, 99.0f, 400.0f, 100.0f };
    float out = 0.0f;
    assert(process_sensor_data(in, 5, &out, NULL) == SENSOR_OK);
    assert(close_to(out, 100.0f));
}

static void test_nan_is_rejected(void)
{
    const float in[] = { 100.0f, NAN, 102.0f, 101.0f };
    float out = 0.0f;
    int rejected = 0;
    assert(process_sensor_data(in, 4, &out, &rejected) == SENSOR_OK);
    assert(rejected == 1);
    assert(close_to(out, 101.0f));
}

static void test_not_enough_valid_samples(void)
{
    const float in[] = { 100.0f, -1.0f, 500.0f, 101.0f };
    float out = 0.0f;
    assert(process_sensor_data(in, 4, &out, NULL)
           == SENSOR_ERR_NOT_ENOUGH_SAMPLES);
}

static void test_bad_arguments(void)
{
    const float in[] = { 1.0f, 2.0f, 3.0f };
    float big[MAX_READINGS + 1] = { 0 };
    float out = 0.0f;
    assert(process_sensor_data(NULL, 3, &out, NULL) == SENSOR_ERR_BAD_ARGS);
    assert(process_sensor_data(in, 3, NULL, NULL) == SENSOR_ERR_BAD_ARGS);
    assert(process_sensor_data(in, 0, &out, NULL) == SENSOR_ERR_BAD_ARGS);
    assert(process_sensor_data(big, MAX_READINGS + 1, &out, NULL)
           == SENSOR_ERR_BAD_ARGS);
}

static void test_input_is_not_modified(void)
{
    const float in[] = { 30.0f, 10.0f, 20.0f };
    float out = 0.0f;
    process_sensor_data(in, 3, &out, NULL);
    assert(in[0] == 30.0f && in[1] == 10.0f && in[2] == 20.0f);
}

int main(void)
{
    test_valid_reading_limits();
    test_median_odd_and_even();
    test_demo_input();
    test_spike_is_ignored();
    test_nan_is_rejected();
    test_not_enough_valid_samples();
    test_bad_arguments();
    test_input_is_not_modified();
    puts("All tests passed");
    return 0;
}
