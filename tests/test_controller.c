
#include "fault_injection.h"
#include "controller.h"

#include <stdio.h>
#include <assert.h>

/* MAIN CONTROLLER TESTS */
void test_controller(void)
{
    printf("\n--- FAULT-TOLERANT CONTROLLER TESTING ---\n");

    /* Test initial state */
    assert(controller_get_state() == SYSTEM_INIT);
    printf("[PASS] Initial state test\n");

    /* Initialize */
    controller_init();

    assert(controller_get_state() == SYSTEM_NORMAL);
    printf("[PASS] Initialization test\n");

    /* Normal sensor reading */
    controller_monitor_sensor(50.0f);

    assert(controller_get_state() == SYSTEM_NORMAL);
    printf("[PASS] Normal sensor test\n");

    /* First sensor fault */
    controller_monitor_sensor(120.0f);

    assert(controller_get_state() == SYSTEM_DEGRADED);
    printf("[PASS] Degraded mode test\n");

    /* Second sensor fault */
    controller_monitor_sensor(150.0f);

    assert(controller_get_state() == SYSTEM_DEGRADED);
    printf("[PASS] Second fault test\n");

    /* Third sensor fault */
    controller_monitor_sensor(180.0f);

    assert(controller_get_state() == SYSTEM_SAFE_MODE);
    printf("[PASS] Safe mode activation test\n");

    /* One valid reading must not recover the system */
    controller_monitor_sensor(50.0f);

    assert(controller_get_state() == SYSTEM_SAFE_MODE);
    printf("[PASS] Single reading recovery rejection\n");

    /* Second valid reading */
    controller_monitor_sensor(50.0f);

    assert(controller_get_state() == SYSTEM_SAFE_MODE);
    printf("[PASS] Recovery stability check\n");

    /* Third valid reading */
    controller_monitor_sensor(50.0f);

    assert(controller_get_state() == SYSTEM_SAFE_MODE);
    printf("[PASS] Three valid readings verification\n");

    /* Explicit recovery request */
    assert(controller_request_recovery() == true);

    assert(controller_get_state() == SYSTEM_RECOVERY);
    printf("[PASS] Controlled recovery request\n");

    controller_update();

    assert(controller_get_state() == SYSTEM_NORMAL);
    printf("[PASS] Return to normal operation\n");

    /* TMR TESTING */
    printf("\n--- TMR TESTING ---\n");

    float voted_value = 0.0f;

    assert(controller_tmr_vote(45.0f, 45.0f, 120.0f,
                               &voted_value) == true);
    assert(voted_value == 45.0f);
    printf("[PASS] Sensor 1 and 2 majority voting\n");

    assert(controller_tmr_vote(45.0f, 120.0f, 45.0f,
                               &voted_value) == true);
    assert(voted_value == 45.0f);
    printf("[PASS] Sensor 1 and 3 majority voting\n");

    assert(controller_tmr_vote(120.0f, 45.0f, 45.0f,
                               &voted_value) == true);
    assert(voted_value == 45.0f);
    printf("[PASS] Sensor 2 and 3 majority voting\n");

    assert(controller_tmr_vote(20.0f, 50.0f, 80.0f,
                               &voted_value) == false);
    printf("[PASS] No majority detection\n");

    /* Tolerance-based voting */
    assert(controller_tmr_vote(45.0f, 45.2f, 120.0f,
                               &voted_value) == true);

    assert(voted_value > 45.09f && voted_value < 45.11f);
    printf("[PASS] Tolerance-based voting\n");

    /* Readings outside tolerance */
    assert(controller_tmr_vote(45.0f, 45.6f, 80.0f,
                               &voted_value) == false);
    printf("[PASS] Tolerance rejection test\n");

    /* Invalid sensor readings */
    assert(controller_tmr_vote(120.0f, 150.0f, 45.0f,
                               &voted_value) == false);
    printf("[PASS] Invalid sensor voting test\n");

    /* NULL output pointer */
    assert(controller_tmr_vote(45.0f, 45.0f, 45.0f,
                               NULL) == false);
    printf("[PASS] NULL pointer test\n");
}

/* SAFE MODE AND FAILURE LATCHING TESTS */
void test_safe_mode(void)
{
    printf("\n--- SAFE MODE TESTING ---\n");

    controller_init();

    /* Critical failure must remain latched */
    controller_force_failure();

    controller_monitor_sensor(50.0f);

    assert(controller_get_state() == SYSTEM_FAILURE);
    printf("[PASS] Critical failure remains latched\n");

    /* Recovery must not be allowed from critical failure */
    assert(controller_request_recovery() == false);

    assert(controller_get_state() == SYSTEM_FAILURE);
    printf("[PASS] Critical failure recovery rejection\n");

    /* Reset for backup safe-mode test */
    controller_init();

    controller_report_sensor_fault();
    controller_report_sensor_fault();
    controller_report_sensor_fault();

    assert(controller_get_state() == SYSTEM_SAFE_MODE);
    printf("[PASS] Reported faults activate safe mode\n");

    /* Safe mode requires controlled recovery */
    assert(controller_request_recovery() == false);

    assert(controller_get_state() == SYSTEM_SAFE_MODE);
    printf("[PASS] Unsafe recovery request rejected\n");
}

/* WATCHDOG TESTING */
void test_watchdog(void)
{
    printf("\n--- WATCHDOG TESTING ---\n");

    /* Test 1: Before timeout */
    controller_init();
    watchdog_init();

    watchdog_check(999);

    assert(controller_get_state() == SYSTEM_NORMAL);
    printf("[PASS] Watchdog operates before timeout\n");

    /* Test 2: Timeout detection */
    watchdog_check(1);

    assert(controller_get_state() == SYSTEM_FAILURE);
    printf("[PASS] Watchdog timeout detection\n");

    /* Test 3: Heartbeat reset */
    controller_init();
    watchdog_init();

    watchdog_check(500);
    watchdog_kick();
    watchdog_check(500);

    assert(controller_get_state() == SYSTEM_NORMAL);
    printf("[PASS] Watchdog heartbeat reset\n");

    /* Test 4: Failure remains latched */
    watchdog_check(500);

    assert(controller_get_state() == SYSTEM_FAILURE);

    watchdog_kick();

    assert(controller_get_state() == SYSTEM_FAILURE);
    printf("[PASS] Watchdog failure latching\n");
}

/* FAULT INJECTION TESTING */
void test_fault_injection(void)
{
    printf("\n--- FAULT INJECTION TESTING ---\n");

    float test_value = 45.0f;
    float result;

    result = fault_injection_apply(test_value, FAULT_NONE);

    assert(result == 45.0f);
    printf("[PASS] Normal sensor reading\n");

    result = fault_injection_apply(test_value, FAULT_OUT_OF_RANGE);

    assert(result == 150.0f);
    printf("[PASS] Out-of-range fault injection\n");

    result = fault_injection_apply(test_value, FAULT_STUCK_SENSOR);

    assert(result == 50.0f);
    printf("[PASS] Stuck sensor fault injection\n");

    result = fault_injection_apply(test_value, FAULT_NOISE);

    assert(result == 60.0f);
    printf("[PASS] Noise fault injection\n");
}

/* ADVANCED FAULT DETECTION TESTING */
void test_fault_detection(void)
{
    printf("\n--- ADVANCED FAULT DETECTION TESTS ---\n");

    /* Out-of-range detection */
    fault_detection_init();

    assert(fault_detection_check(150.0f) == FAULT_OUT_OF_RANGE);
    printf("[PASS] Out-of-range fault detection\n");

    /* Stuck sensor detection */
    fault_detection_init();

    fault_detection_check(50.0f);

    fault_detection_check(50.0f);
    fault_detection_check(50.0f);

    assert(fault_detection_check(50.0f) == FAULT_STUCK_SENSOR);
    printf("[PASS] Stuck sensor detection\n");

    /* Noise detection */
    fault_detection_init();

    fault_detection_check(30.0f);

    assert(fault_detection_check(50.0f) == FAULT_NOISE);
    printf("[PASS] Noise detection\n");

    /* Normal variation */
    fault_detection_init();

    fault_detection_check(30.0f);

    assert(fault_detection_check(35.0f) == FAULT_NONE);
    printf("[PASS] Normal sensor variation\n");
}

/* MAIN TEST EXECUTION */
int main(void)
{
    test_controller();
    test_safe_mode();
    test_watchdog();
    test_fault_injection();
    test_fault_detection();

    printf("\n====================================\n");
    printf(" ALL CONTROLLER TESTS PASSED!\n");
    printf("====================================\n");

    return 0;
}
