
#include <stdio.h>

#include "controller.h"
#include "task_scheduler.h"

/* Simulated sensor reading */
static float sensor_value = 45.0f;

/* Sensor monitoring task */
void sensor_monitoring_task(void)
{
    printf("[TASK] Sensor Monitoring\n");

    controller_monitor_sensor(sensor_value);
}

/* Watchdog monitoring task */
void watchdog_monitoring_task(void)
{
    printf("[TASK] Watchdog Monitoring\n");

    watchdog_check(100);

    /* Simulate a healthy controller response */
    watchdog_kick();
}

/* Telemetry task */
void telemetry_update_task(void)
{
    printf("[TASK] Telemetry Update\n");

    printf("[TELEMETRY] Sensor Value: %.2f\n",
           sensor_value);

    printf("[TELEMETRY] Controller State: %d\n",
           controller_get_state());
}

int main(void)
{
    printf("====================================\n");
    printf(" CONTROLLER SCHEDULER INTEGRATION\n");
    printf("====================================\n");

    /* Initialize controller and watchdog */
    controller_init();
    watchdog_init();

    /* Initialize scheduler */
    scheduler_init();

    /* Register controller tasks */
    scheduler_add_task(
        "Sensor Monitoring",
        sensor_monitoring_task,
        200,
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

    /* Simulate 10 scheduling intervals */
    printf("\n--- CONTROLLER SCHEDULER STARTED ---\n");

    for (int i = 1; i <= 10; i++)
    {
        printf("\n[TIME: %d ms]\n", i * 100);

        scheduler_run(100);
    }

    printf("\n--- FINAL CONTROLLER STATUS ---\n");

    printf("Sensor Value: %.2f\n", sensor_value);

    printf("Controller State: %d\n",
           controller_get_state());

    printf("\nIntegration demonstration completed.\n");

    return 0;
}
