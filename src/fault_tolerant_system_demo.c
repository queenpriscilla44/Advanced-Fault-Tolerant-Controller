#include <stdio.h>
#include <stdint.h>

#include "controller.h"
#include "task_scheduler.h"
#include "redundant_controller.h"
#include "fault_logger.h"
#include "telemetry.h"
#include "i2c.h"

/* Simulated sensor values */
static float sensor_value = 45.0f;
static unsigned int sensor_cycles = 0;

/* Simulated system measurements */
static float system_voltage = 12.0f;
static float system_current = 2.5f;

/* Simulated status values */
static TelemetryWatchdogStatus watchdog_status = WATCHDOG_HEALTHY;
static TelemetryCommunicationStatus communication_status = COMMUNICATION_OK;

/* Convert controller state into telemetry state */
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

/* Simulate an I2C communication failure */
static void simulate_communication_fault(void)
{
    uint8_t received_data = 0;

    printf("\n--- COMMUNICATION FAULT SIMULATION ---\n");

    if (!i2c_init())
    {
        communication_status = COMMUNICATION_ERROR;
        printf("[COMMUNICATION] I2C initialization failed.\n");
        return;
    }

    if (!i2c_register_device(0x10))
    {
        communication_status = COMMUNICATION_ERROR;
        printf("[COMMUNICATION] Device registration failed.\n");
        return;
    }

    if (!i2c_start())
    {
        communication_status = COMMUNICATION_ERROR;
        printf("[COMMUNICATION] I2C START failed.\n");
        return;
    }

    /* Address 0x30 is intentionally not registered */
    if (!i2c_read(0x30, &received_data))
    {
        communication_status = COMMUNICATION_ERROR;

        printf("[FAULT] I2C communication failure detected.\n");
        printf("[COMMUNICATION] Status changed to ERROR.\n");
    }

    i2c_stop();
}

/* Task 1: Sensor monitoring */
void sensor_monitoring_task(void)
{
    if (controller_get_state() == SYSTEM_FAILURE)
    {
        return;
    }

    sensor_cycles++;

    printf("[TASK] Sensor Monitoring\n");

    /* Inject primary controller failure on third reading */
    if (sensor_cycles == 3)
    {
        printf("[FAULT] Simulating primary controller failure.\n");

        controller_force_failure();
        return;
    }

    controller_monitor_sensor(sensor_value);
}

/* Task 2: Redundancy monitoring */
void redundancy_monitoring_task(void)
{
    printf("[TASK] Redundancy Monitoring\n");

    redundant_controller_update(controller_get_state());
}

/* Task 3: Watchdog monitoring */
void watchdog_monitoring_task(void)
{
    printf("[TASK] Watchdog Monitoring\n");

    watchdog_check(100);

    if (watchdog_is_expired())
    {
        watchdog_status = TELEMETRY_WATCHDOG_TIMEOUT;
    }
    else
    {
        watchdog_status = WATCHDOG_HEALTHY;
        watchdog_kick();
    }
}

/* Task 4: Telemetry reporting */
void telemetry_update_task(void)
{
    printf("[TASK] Telemetry Update\n");

    ActiveController active =
        redundant_controller_get_active();

    if (active == ACTIVE_NONE)
    {
        printf("[TELEMETRY] No active controller. Snapshot skipped.\n");
        return;
    }

    TelemetryData data = {
        .temperature = sensor_value,
        .voltage = system_voltage,
        .current = system_current,

        .controller_state = get_telemetry_state(),

        .active_controller =
            (active == ACTIVE_PRIMARY)
                ? TELEMETRY_CONTROLLER_PRIMARY
                : TELEMETRY_CONTROLLER_BACKUP,

        .watchdog_status = watchdog_status,
        .communication_status = communication_status
    };

    if (telemetry_record(&data))
    {
        printf("[TELEMETRY] Snapshot recorded successfully.\n");
        printf("[TELEMETRY] Sensor Value: %.2f\n", sensor_value);
        printf("[TELEMETRY] Voltage: %.2f V\n", system_voltage);
        printf("[TELEMETRY] Current: %.2f A\n", system_current);
        printf("[TELEMETRY] Controller State: %d\n",
               data.controller_state);
        printf("[TELEMETRY] Active Controller: %d\n",
               data.active_controller);
        printf("[TELEMETRY] Watchdog Status: %d\n",
               data.watchdog_status);
        printf("[TELEMETRY] Communication Status: %d\n",
               data.communication_status);
    }
    else
    {
        printf("[TELEMETRY] Snapshot recording failed.\n");
    }
}

int main(void)
{
    printf("====================================\n");
    printf(" ADVANCED FAULT-TOLERANT SYSTEM\n");
    printf("====================================\n");

    /* Initialize system modules */
    fault_logger_init();
    telemetry_init();

    controller_init();
    watchdog_init();
    watchdog_kick();

    redundant_controller_init();
    scheduler_init();

    /* Initialize communication monitoring */
    simulate_communication_fault();

    /* Register periodic tasks */
    scheduler_add_task(
        "Sensor Monitoring",
        sensor_monitoring_task,
        200,
        4
    );

    scheduler_add_task(
        "Redundancy Monitoring",
        redundancy_monitoring_task,
        100,
        3
    );

    scheduler_add_task(
        "Watchdog Monitoring",
        watchdog_monitoring_task,
        100,
        2
    );

    scheduler_add_task(
        "Telemetry Update",
        telemetry_update_task,
        500,
        1
    );

    printf("\n--- FAULT-TOLERANT SYSTEM STARTED ---\n");

    /* Simulate 10 scheduling intervals */
    for (unsigned int i = 1; i <= 10; i++)
    {
        printf("\n[TIME: %u ms]\n", i * 100);

        scheduler_run(100);
    }

    /* Display final system status */
    printf("\n--- FINAL SYSTEM STATUS ---\n");

    printf("Primary Controller State: %d\n",
           controller_get_state());

    printf("Active Controller: %d\n",
           redundant_controller_get_active());

    printf("Failover Status: %s\n",
           redundant_controller_is_failover_active()
               ? "ACTIVE"
               : "INACTIVE");

    printf("Communication Status: %s\n",
           communication_status == COMMUNICATION_ERROR
               ? "ERROR"
               : "OK");

    /* Display fault history */
    fault_logger_print_all();

    /* Display telemetry history */
    telemetry_print_all();

    /* Export data for Python dashboard */
    printf("\n--- CSV DATA EXPORT ---\n");

    bool telemetry_exported =
        telemetry_export_csv("telemetry.csv");

    bool faults_exported =
        fault_logger_export_csv("fault_log.csv");

    if (telemetry_exported && faults_exported)
    {
        printf("[EXPORT] Both CSV files created successfully.\n");
    }
    else
    {
        printf("[EXPORT] One or more CSV exports failed.\n");
    }

    printf("\nSystem demonstration completed.\n");

    return (telemetry_exported && faults_exported) ? 0 : 1;
}