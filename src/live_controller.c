
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "controller.h"
#include "redundant_controller.h"
#include "fault_logger.h"
#include "telemetry.h"

#define LIVE_SENSOR_MIN 20.0f
#define LIVE_SENSOR_MAX 80.0f

static TelemetryControllerState get_telemetry_state(void)
{
    switch (controller_get_state())
    {
        case SYSTEM_NORMAL:
            return TELEMETRY_NORMAL;

        case SYSTEM_DEGRADED:
        case SYSTEM_RECOVERY:
            return TELEMETRY_DEGRADED;

        case SYSTEM_SAFE_MODE:
            return TELEMETRY_SAFE_MODE;

        case SYSTEM_FAILURE:
        case SYSTEM_INIT:
        default:
            return TELEMETRY_FAILURE;
    }
}

static void export_live_data(void)
{
    telemetry_export_csv("telemetry.csv");
    fault_logger_export_csv("fault_log.csv");
}

static void process_primary_failure(void)
{
    printf("\n[FAULT INJECTION] PRIMARY FAILURE COMMAND RECEIVED.\n");

    if (controller_get_state() != SYSTEM_FAILURE)
    {
        controller_force_failure();
    }

    redundant_controller_update(controller_get_state());

    ActiveController active = redundant_controller_get_active();

    if (active == ACTIVE_BACKUP)
    {
        printf("[FAILOVER] BACKUP controller is active.\n");
    }
    else
    {
        printf("[FAILOVER] Backup controller is not active.\n");
    }

    export_live_data();
}

static void process_sensor_reading(float sensor_value)
{
    TelemetryCommunicationStatus communication = COMMUNICATION_OK;

    printf("\n[LIVE] ESP32 sensor reading: %.2f%%\n", sensor_value);

    if (!isfinite(sensor_value) ||
        sensor_value < 0.0f ||
        sensor_value > 100.0f)
    {
        printf("[COMMUNICATION] Invalid sensor data received.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "Invalid sensor data received from ESP32."
        );

        communication = COMMUNICATION_ERROR;
    }
    else if (sensor_value < LIVE_SENSOR_MIN ||
             sensor_value > LIVE_SENSOR_MAX)
    {
        printf("[FAULT] Sensor value outside operating limits.\n");
        controller_report_sensor_fault();
    }
    else
    {
        controller_monitor_sensor(sensor_value);

        if (controller_get_state() == SYSTEM_DEGRADED ||
            controller_get_state() == SYSTEM_SAFE_MODE)
        {
            if (controller_request_recovery())
            {
                controller_update();
            }
        }
    }

    watchdog_check(100);

    TelemetryWatchdogStatus watchdog_status;

    if (watchdog_is_expired())
    {
        watchdog_status = TELEMETRY_WATCHDOG_TIMEOUT;

        fault_logger_record(
            EVENT_WATCHDOG_TIMEOUT,
            LOG_ERROR,
            "Watchdog timeout during live sensor monitoring."
        );
    }
    else
    {
        watchdog_status = WATCHDOG_HEALTHY;
        watchdog_kick();
    }

    redundant_controller_update(controller_get_state());

    ActiveController active = redundant_controller_get_active();

    if (active != ACTIVE_NONE)
    {
        TelemetryData data = {
            .temperature = sensor_value,
            .voltage = 3.3f,
            .current = 0.0f,
            .controller_state = get_telemetry_state(),
            .active_controller =
                active == ACTIVE_PRIMARY
                    ? TELEMETRY_CONTROLLER_PRIMARY
                    : TELEMETRY_CONTROLLER_BACKUP,
            .watchdog_status = watchdog_status,
            .communication_status = communication
        };

        telemetry_record(&data);
    }

    export_live_data();

    printf("[LIVE] Controller: %d | Active: %d\n",
           (int)controller_get_state(),
           (int)active);

    printf("[LIVE] CSV files updated.\n");
}

int main(void)
{
    char line[128];

    printf("========================================\n");
    printf(" LIVE ESP32 FAULT-TOLERANT CONTROLLER\n");
    printf(" Waiting for ESP32 commands and readings\n");
    printf("========================================\n");

    fault_logger_init();
    telemetry_init();
    controller_init();
    watchdog_init();
    watchdog_kick();
    redundant_controller_init();

    while (fgets(line, sizeof(line), stdin) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        if (strcmp(line, "PRIMARY_FAILURE_COMMAND") == 0)
        {
            process_primary_failure();
            continue;
        }

        char *endptr;
        float sensor_value = strtof(line, &endptr);

        if (endptr == line)
        {
            printf("[LIVE] Ignoring invalid input: %s\n", line);
            continue;
        }

        while (*endptr == ' ' || *endptr == '\t')
        {
            endptr++;
        }

        if (*endptr != '\0')
        {
            printf("[LIVE] Ignoring malformed input: %s\n", line);
            continue;
        }

        process_sensor_reading(sensor_value);
    }

    printf("\n[LIVE] Input stream closed.\n");

    export_live_data();

    return 0;
}
