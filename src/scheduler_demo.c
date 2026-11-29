
#include <stdio.h>
#include "task_scheduler.h"

/* Task 1: Sensor monitoring */
void sensor_monitoring_task(void)
{
    printf("  [SENSOR] Monitoring sensor readings.\n");
}

/* Task 2: Watchdog monitoring */
void watchdog_monitoring_task(void)
{
    printf("  [WATCHDOG] Checking controller response.\n");
}

/* Task 3: Telemetry update */
void telemetry_update_task(void)
{
    printf("  [TELEMETRY] Updating system data.\n");
}

int main(void)
{
    printf("====================================\n");
    printf(" REAL-TIME TASK SCHEDULER DEMO\n");
    printf("====================================\n");

    /* Initialize scheduler */
    scheduler_init();

    /* Register scheduled tasks */
    scheduler_add_task(
        "Sensor Monitoring",
        sensor_monitoring_task,
        200,
        3
    );

    scheduler_add_task(
        "Watchdog Monitoring",
        watchdog_monitoring_task,
        300,
        2
    );

    scheduler_add_task(
        "Telemetry Update",
        telemetry_update_task,
        600,
        1
    );

    printf("\n--- SCHEDULER EXECUTION ---\n");

    /* Simulate six 100 ms scheduling intervals */
    for (int i = 1; i <= 6; i++)
    {
        printf("\n[TIME: %d ms]\n", i * 100);

        scheduler_run(100);
    }

    printf("\nTotal registered tasks: %u\n",
           scheduler_get_task_count());

    printf("\nScheduler demonstration completed.\n");

    return 0;
}
