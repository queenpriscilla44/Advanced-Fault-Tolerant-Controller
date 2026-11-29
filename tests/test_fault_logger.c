
#include <stdio.h>
#include <assert.h>
#include <string.h>

#include "fault_logger.h"

int main(void)
{
    printf("\n================================\n");
    printf(" FAULT LOGGER UNIT TESTS\n");
    printf("================================\n");

    FaultLogEntry entry;

    /* Test initialization */
    fault_logger_init();

    assert(fault_logger_get_count() == 0);
    printf("[PASS] Logger initialization\n");

    /* Test sensor fault logging */
    assert(fault_logger_record(
        EVENT_SENSOR_FAULT,
        LOG_WARNING,
        "Sensor reading out of range"
    ));

    assert(fault_logger_get_count() == 1);
    printf("[PASS] Sensor fault logging\n");

    /* Test critical event logging */
    assert(fault_logger_record(
        EVENT_CONTROLLER_FAILURE,
        LOG_CRITICAL,
        "Controller failure detected"
    ));

    printf("[PASS] Critical event logging\n");

    /* Test event retrieval */
    assert(fault_logger_get_entry(0, &entry));

    assert(entry.event_type == EVENT_SENSOR_FAULT);
    assert(entry.severity == LOG_WARNING);

    assert(strcmp(entry.message,
                  "Sensor reading out of range") == 0);

    printf("[PASS] Event retrieval\n");

    /* Test timestamp ordering */
    FaultLogEntry second_entry;

    assert(fault_logger_get_entry(1, &second_entry));
    assert(second_entry.timestamp > entry.timestamp);

    printf("[PASS] Event timestamp ordering\n");

    /* Test invalid index */
    assert(fault_logger_get_entry(10, &entry) == false);
    printf("[PASS] Invalid index rejection\n");

    /* Test NULL pointer protection */
    assert(fault_logger_get_entry(0, NULL) == false);
    printf("[PASS] NULL pointer protection\n");

    /* Test NULL message protection */
    assert(fault_logger_record(
        EVENT_SENSOR_FAULT,
        LOG_WARNING,
        NULL
    ) == false);

    printf("[PASS] Invalid message rejection\n");

    /* Test circular buffer */
    fault_logger_clear();

    for (int i = 0; i < FAULT_LOG_CAPACITY + 2; i++)
    {
        assert(fault_logger_record(
            EVENT_SENSOR_FAULT,
            LOG_INFO,
            "Circular buffer test"
        ));
    }

    assert(fault_logger_get_count() == FAULT_LOG_CAPACITY);
    printf("[PASS] Circular buffer capacity\n");

    /* Test oldest event overwrite */
    assert(fault_logger_get_entry(0, &entry));
    assert(entry.timestamp == 3);

    printf("[PASS] Oldest event overwrite\n");

    /* Test clear operation */
    fault_logger_clear();

    assert(fault_logger_get_count() == 0);
    printf("[PASS] Logger clear operation\n");

    printf("\nALL FAULT LOGGER TESTS PASSED!\n");

    return 0;
}
