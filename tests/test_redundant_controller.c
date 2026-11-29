
#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "redundant_controller.h"
#include "fault_logger.h"

/* Test 1: Normal operation */
void test_normal_operation(void)
{
    fault_logger_init();
    redundant_controller_init();

    redundant_controller_update(SYSTEM_NORMAL);

    assert(redundant_controller_get_active() == ACTIVE_PRIMARY);
    assert(!redundant_controller_is_failover_active());

    /* No failure event should be recorded */
    assert(fault_logger_get_count() == 0);

    printf("[PASS] Normal primary operation\n");
}

/* Test 2: Primary failure with healthy backup */
void test_primary_failover(void)
{
    fault_logger_init();
    redundant_controller_init();

    redundant_controller_update(SYSTEM_FAILURE);

    assert(redundant_controller_get_active() == ACTIVE_BACKUP);
    assert(redundant_controller_is_failover_active());

    /* Verify failover event was logged */
    assert(fault_logger_get_count() == 1);

    FaultLogEntry entry;

    assert(fault_logger_get_entry(0, &entry));
    assert(entry.event_type == EVENT_FAILOVER);
    assert(entry.severity == LOG_CRITICAL);

    assert(strcmp(
        entry.message,
        "Primary failed. Switched to backup controller."
    ) == 0);

    printf("[PASS] Primary failure and backup takeover\n");
    printf("[PASS] Failover event recorded correctly\n");
}

/* Test 3: Primary failure with unavailable backup */
void test_backup_unavailable(void)
{
    fault_logger_init();
    redundant_controller_init();

    redundant_controller_set_backup_health(false);

    redundant_controller_update(SYSTEM_FAILURE);

    assert(redundant_controller_get_active() == ACTIVE_NONE);
    assert(!redundant_controller_is_failover_active());

    /* Verify unavailable backup event was logged */
    assert(fault_logger_get_count() == 1);

    FaultLogEntry entry;

    assert(fault_logger_get_entry(0, &entry));
    assert(entry.event_type == EVENT_FAILOVER);
    assert(entry.severity == LOG_CRITICAL);

    assert(strcmp(
        entry.message,
        "Primary failed. Backup unavailable. No active controller."
    ) == 0);

    printf("[PASS] Backup unavailable handling\n");
    printf("[PASS] Backup unavailable event recorded\n");
}

/* Test 4: Backup failure after takeover */
void test_backup_failure(void)
{
    fault_logger_init();
    redundant_controller_init();

    /* First, activate backup */
    redundant_controller_update(SYSTEM_FAILURE);

    assert(redundant_controller_get_active() == ACTIVE_BACKUP);
    assert(fault_logger_get_count() == 1);

    /* Simulate backup failure */
    redundant_controller_set_backup_health(false);

    redundant_controller_update(SYSTEM_FAILURE);

    assert(redundant_controller_get_active() == ACTIVE_NONE);

    /* Two events should be recorded */
    assert(fault_logger_get_count() == 2);

    FaultLogEntry entry;

    /* Verify second event */
    assert(fault_logger_get_entry(1, &entry));
    assert(entry.event_type == EVENT_FAILOVER);
    assert(entry.severity == LOG_CRITICAL);

    assert(strcmp(
        entry.message,
        "Backup controller failed after failover. No active controller."
    ) == 0);

    printf("[PASS] Backup failure handling\n");
    printf("[PASS] Backup failure event recorded\n");
}

int main(void)
{
    printf("\n====================================\n");
    printf(" REDUNDANT CONTROLLER UNIT TESTS\n");
    printf("====================================\n");

    test_normal_operation();
    test_primary_failover();
    test_backup_unavailable();
    test_backup_failure();

    printf("\nALL REDUNDANCY TESTS PASSED!\n");

    return 0;
}
