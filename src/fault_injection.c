
#include <stdio.h>
#include <math.h>
#include "fault_injection.h"
#include "config.h"

/* Fault detection settings */
#define STUCK_LIMIT 3
#define NOISE_THRESHOLD 10.0f

/* Fault detection variables */
static float previous_reading = -1.0f;
static int identical_count = 0;
static int stuck_fault_reported = 0;

/* Generate sensor faults */
float fault_injection_apply(float sensor_value, FaultType fault)
{
    switch (fault)
    {
        case FAULT_NONE:
            return sensor_value;

        case FAULT_OUT_OF_RANGE:
            printf("[FAULT] Injecting out-of-range sensor value.\n");
            return 150.0f;

        case FAULT_STUCK_SENSOR:
            printf("[FAULT] Injecting stuck sensor value.\n");
            return 50.0f;

        case FAULT_NOISE:
            printf("[FAULT] Injecting sensor noise.\n");
            return sensor_value + 15.0f;

        default:
            return sensor_value;
    }
}

/* Initialize fault detection */
void fault_detection_init(void)
{
    previous_reading = -1.0f;
    identical_count = 0;
    stuck_fault_reported = 0;
}

/* Detect sensor faults */
FaultType fault_detection_check(float sensor_value)
{
    /* 1. Out-of-range fault detection */
    if (sensor_value < SENSOR_MIN_VALUE ||
        sensor_value > SENSOR_MAX_VALUE)
    {
        printf("[DETECTION] Out-of-range fault detected!\n");
        return FAULT_OUT_OF_RANGE;
    }

    /* 2. Stuck sensor detection */
    if (previous_reading >= 0.0f &&
        fabsf(sensor_value - previous_reading) < 0.001f)
    {
        identical_count++;
    }
    else
    {
        identical_count = 0;
        stuck_fault_reported = 0;
    }

    if (identical_count >= STUCK_LIMIT &&
        !stuck_fault_reported)
    {
        stuck_fault_reported = 1;

        printf("[DETECTION] Stuck sensor detected!\n");

        previous_reading = sensor_value;

        return FAULT_STUCK_SENSOR;
    }

    /* 3. Noise detection */
    if (previous_reading >= 0.0f &&
        fabsf(sensor_value - previous_reading) > NOISE_THRESHOLD)
    {
        printf("[DETECTION] Abnormal sensor variation detected!\n");

        previous_reading = sensor_value;

        return FAULT_NOISE;
    }

    /* Update previous sensor reading */
    previous_reading = sensor_value;

    return FAULT_NONE;
}
