
#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "controller.h"
#include "fault_logger.h"

/* Test watchdog initialization */
void test_watchdog_initialization(void)
{
    fault_logger_init();
    controller_init();
    watchdog_init();

    assert(watchdog_is_expired() == false);
    assert(controller_get_state() == SYSTEM_NORMAL);

    printf("[PASS] Watchdog initialization\n");
}

/* Test that watchdog kick resets elapsed time */
void test_watchdog_kick(void)
{
    fault_logger_init();
    controller_init();
    watchdog_init();

    watchdog_check(600);
    assert(watchdog_is_expired() == false);

    watchdog_kick();

    watchdog_check(999);
    assert(watchdog_is_expired() == false);

    printf("[PASS] Watchdog kick resets timer\n");
}

/* Test timeout at exactly the configured threshold */
void test_watchdog_timeout(void)
{
    FaultLogEntry entry;

    fault_logger_init();
    controller_init();
    watchdog_init();

    watchdog_check(WATCHDOG_TIMEOUT - 1);

    assert(watchdog_is_expired() == false);
    assert(controller_get_state() == SYSTEM_NORMAL);

    watchdog_check(1);

    assert(watchdog_is_expired() == true);
    assert(controller_get_state() == SYSTEM_FAILURE);

    /* Watchdog timeout and controller failure are both logged */
    assert(fault_logger_get_count() == 2);

    assert(fault_logger_get_entry(0, &entry) == true);
    assert(entry.event_type == EVENT_WATCHDOG_TIMEOUT);
    assert(entry.severity == LOG_CRITICAL);
    assert(strcmp(entry.message, "Watchdog timeout detected.") == 0);

    printf("[PASS] Watchdog timeout detection\n");
    printf("[PASS] Watchdog timeout fault logging\n");
    printf("[PASS] Controller failure triggered by timeout\n");
}

/* Test that an expired watchdog cannot log repeatedly */
void test_watchdog_no_repeated_timeout(void)
{
    fault_logger_init();
    controller_init();
    watchdog_init();

    watchdog_check(WATCHDOG_TIMEOUT);

    assert(watchdog_is_expired() == true);
    assert(fault_logger_get_count() == 2);

    watchdog_check(500);
    watchdog_check(500);

    assert(fault_logger_get_count() == 2);
    assert(watchdog_is_expired() == true);

    printf("[PASS] No repeated timeout events\n");
}

/* Main test execution */
int main(void)
{
    printf("\n====================================\n");
    printf(" WATCHDOG MONITORING TESTS\n");
    printf("====================================\n");

    test_watchdog_initialization();
    test_watchdog_kick();
    test_watchdog_timeout();
    test_watchdog_no_repeated_timeout();

    printf("\nALL WATCHDOG TESTS PASSED!\n");

    return 0;
}
