
#include <stdio.h>
#include "controller.h"
#include "fault_injection.h"

int main(void)
{
    float sensor_value = 45.0f;
    float modified_value;

    FaultType detected_fault;

    printf("====================================\n");
    printf(" ADVANCED FAULT-TOLERANT CONTROLLER\n");
    printf("====================================\n");

    /* Initialize all modules */
    controller_init();
    watchdog_init();
    watchdog_kick();
    fault_detection_init();

    /* TEST 1: Normal operation */
    printf("\n--- NORMAL SENSOR OPERATION ---\n");

    modified_value = fault_injection_apply(
        sensor_value, FAULT_NONE);

    detected_fault = fault_detection_check(modified_value);

    controller_monitor_sensor(modified_value);
    controller_update();

    /* TEST 2: Out-of-range fault */
    printf("\n--- OUT-OF-RANGE FAULT TEST ---\n");

    modified_value = fault_injection_apply(
        sensor_value, FAULT_OUT_OF_RANGE);

    detected_fault = fault_detection_check(modified_value);

    controller_monitor_sensor(modified_value);
    controller_update();

    /* TEST 3: Stuck sensor fault */
    printf("\n--- STUCK SENSOR FAULT TEST ---\n");

    fault_detection_init();

    for (int i = 1; i <= 5; i++)
    {
        modified_value = fault_injection_apply(
            sensor_value, FAULT_STUCK_SENSOR);

        detected_fault = fault_detection_check(modified_value);

        printf("Reading %d: %.2f\n", i, modified_value);

        if (detected_fault == FAULT_STUCK_SENSOR)
        {
            printf("[MAIN] Stuck sensor fault detected!\n");

            controller_report_sensor_fault();
            controller_update();
        }
    }

    /* TEST 4: Noise fault */
    printf("\n--- NOISE FAULT TEST ---\n");

    fault_detection_init();

    fault_detection_check(30.0f);

    modified_value = fault_injection_apply(
        sensor_value, FAULT_NOISE);

    detected_fault = fault_detection_check(modified_value);

    if (detected_fault == FAULT_NOISE)
    {
        printf("[MAIN] Noise fault detected!\n");

        controller_report_sensor_fault();
        controller_update();
    }

    /* Final system state */
    printf("\n--- FINAL SYSTEM STATE ---\n");

    printf("Current System State: %d\n",
           controller_get_state());

    printf("\nSystem execution completed.\n");

    return 0;
}
