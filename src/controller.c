
#include <stdio.h>
#include <math.h>

#include "controller.h"
#include "fault_logger.h"

/* Recovery configuration */
#define RECOVERY_VALID_READINGS 3

/* Controller variables */
static SystemState current_state = SYSTEM_INIT;
static int sensor_failure_count = 0;
static int recovery_valid_count = 0;

/* Initialize controller */
void controller_init(void)
{
    current_state = SYSTEM_NORMAL;
    sensor_failure_count = 0;
    recovery_valid_count = 0;

    printf("Controller initialized successfully.\n");
}

/* Force controller into critical failure */
void controller_force_failure(void)
{
    if (current_state == SYSTEM_FAILURE)
    {
        return;
    }

    current_state = SYSTEM_FAILURE;
    recovery_valid_count = 0;

    fault_logger_record(
        EVENT_CONTROLLER_FAILURE,
        LOG_CRITICAL,
        "Controller entered critical failure mode."
    );

    printf("[CONTROLLER] Entering SYSTEM_FAILURE mode.\n");
}

/* Report detected sensor fault */
void controller_report_sensor_fault(void)
{
    if (current_state == SYSTEM_FAILURE)
    {
        return;
    }

    sensor_failure_count++;
    recovery_valid_count = 0;

    fault_logger_record(
        EVENT_SENSOR_FAULT,
        LOG_WARNING,
        "Sensor fault reported."
    );

    printf("[CONTROLLER] Sensor fault reported.\n");
    printf("[CONTROLLER] Failure count: %d\n",
           sensor_failure_count);

    if (sensor_failure_count >= MAX_SENSOR_FAILURES)
    {
        if (current_state != SYSTEM_SAFE_MODE)
        {
            current_state = SYSTEM_SAFE_MODE;

            fault_logger_record(
                EVENT_SAFE_MODE,
                LOG_CRITICAL,
                "Controller entered safe mode."
            );
        }

        printf("[SAFETY] Entering SYSTEM_SAFE_MODE.\n");
    }
    else
    {
        current_state = SYSTEM_DEGRADED;
    }
}

/* Monitor sensor readings */
void controller_monitor_sensor(float sensor_value)
{
    if (current_state == SYSTEM_FAILURE)
    {
        printf("[SAFETY] Controller failure is latched.\n");
        return;
    }

    /* Reject invalid sensor readings */
    if (!(sensor_value >= SENSOR_MIN_VALUE &&
          sensor_value <= SENSOR_MAX_VALUE))
    {
        sensor_failure_count++;
        recovery_valid_count = 0;

        fault_logger_record(
            EVENT_SENSOR_FAULT,
            LOG_WARNING,
            "Invalid sensor reading detected."
        );

        printf("WARNING: Invalid sensor reading: %.2f\n",
               sensor_value);

        printf("Sensor failure count: %d\n",
               sensor_failure_count);

        if (sensor_failure_count >= MAX_SENSOR_FAILURES)
        {
            if (current_state != SYSTEM_SAFE_MODE)
            {
                current_state = SYSTEM_SAFE_MODE;

                fault_logger_record(
                    EVENT_SAFE_MODE,
                    LOG_CRITICAL,
                    "Controller entered safe mode."
                );
            }

            printf("[SAFETY] Entering SYSTEM_SAFE_MODE.\n");
        }
        else
        {
            current_state = SYSTEM_DEGRADED;
        }

        return;
    }

    printf("Valid sensor reading: %.2f\n", sensor_value);

    /* Count consecutive valid readings during recovery */
    if (current_state == SYSTEM_DEGRADED ||
        current_state == SYSTEM_SAFE_MODE)
    {
        recovery_valid_count++;

        printf("[RECOVERY] Valid readings: %d/%d\n",
               recovery_valid_count,
               RECOVERY_VALID_READINGS);

        if (recovery_valid_count >= RECOVERY_VALID_READINGS)
        {
            printf("[RECOVERY] Sensor stability verified.\n");
            printf("[RECOVERY] Recovery request can now be made.\n");
        }
    }
    else if (current_state == SYSTEM_NORMAL)
    {
        sensor_failure_count = 0;
        recovery_valid_count = 0;
    }
}

/* Request controlled recovery */
bool controller_request_recovery(void)
{
    if (current_state != SYSTEM_DEGRADED &&
        current_state != SYSTEM_SAFE_MODE)
    {
        printf("[RECOVERY] Recovery request rejected.\n");
        return false;
    }

    if (recovery_valid_count < RECOVERY_VALID_READINGS)
    {
        printf("[RECOVERY] Insufficient valid readings.\n");
        return false;
    }

    current_state = SYSTEM_RECOVERY;
    sensor_failure_count = 0;
    recovery_valid_count = 0;

    fault_logger_record(
        EVENT_RECOVERY,
        LOG_INFO,
        "Controller recovery approved."
    );

    printf("[RECOVERY] Recovery approved.\n");

    return true;
}

/* Update controller state */
void controller_update(void)
{
    switch (current_state)
    {
        case SYSTEM_INIT:
            printf("System initializing...\n");
            break;

        case SYSTEM_NORMAL:
            printf("System operating normally.\n");
            break;

        case SYSTEM_DEGRADED:
            printf("WARNING: System operating in DEGRADED mode.\n");
            break;

        case SYSTEM_SAFE_MODE:
            printf("CRITICAL: System operating in SAFE MODE.\n");
            printf("[SAFETY] Normal operation restricted.\n");
            break;

        case SYSTEM_FAILURE:
            printf("CRITICAL: System FAILURE detected!\n");
            break;

        case SYSTEM_RECOVERY:
            printf("[RECOVERY] System recovered successfully.\n");
            current_state = SYSTEM_NORMAL;
            break;

        default:
            controller_force_failure();
            printf("ERROR: Unknown system state.\n");
            break;
    }
}

/* Return current system state */
SystemState controller_get_state(void)
{
    return current_state;
}

/* Triple Modular Redundancy voting */
bool controller_tmr_vote(
    float sensor1,
    float sensor2,
    float sensor3,
    float *voted_value)
{
    if (voted_value == NULL)
    {
        return false;
    }

    if (sensor1 >= SENSOR_MIN_VALUE &&
        sensor1 <= SENSOR_MAX_VALUE &&
        sensor2 >= SENSOR_MIN_VALUE &&
        sensor2 <= SENSOR_MAX_VALUE &&
        fabsf(sensor1 - sensor2) <= SENSOR_TOLERANCE)
    {
        *voted_value = (sensor1 + sensor2) / 2.0f;
        return true;
    }

    if (sensor1 >= SENSOR_MIN_VALUE &&
        sensor1 <= SENSOR_MAX_VALUE &&
        sensor3 >= SENSOR_MIN_VALUE &&
        sensor3 <= SENSOR_MAX_VALUE &&
        fabsf(sensor1 - sensor3) <= SENSOR_TOLERANCE)
    {
        *voted_value = (sensor1 + sensor3) / 2.0f;
        return true;
    }

    if (sensor2 >= SENSOR_MIN_VALUE &&
        sensor2 <= SENSOR_MAX_VALUE &&
        sensor3 >= SENSOR_MIN_VALUE &&
        sensor3 <= SENSOR_MAX_VALUE &&
        fabsf(sensor2 - sensor3) <= SENSOR_TOLERANCE)
    {
        *voted_value = (sensor2 + sensor3) / 2.0f;
        return true;
    }

    return false;
}
