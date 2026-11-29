
#include <stdio.h>
#include "fault_logger.h"

int main(void)
{
    printf("\n================================\n");
    printf(" FAULT LOGGER DEMONSTRATION\n");
    printf("================================\n");

    /* Initialize logger */
    fault_logger_init();

    /* Simulate different system events */

    fault_logger_record(
        EVENT_SENSOR_FAULT,
        LOG_WARNING,
        "Temperature sensor out of range"
    );

    fault_logger_record(
        EVENT_WATCHDOG_TIMEOUT,
        LOG_ERROR,
        "Watchdog timeout detected"
    );

    fault_logger_record(
        EVENT_FAILOVER,
        LOG_CRITICAL,
        "Primary controller failed; backup activated"
    );

    fault_logger_record(
        EVENT_SAFE_MODE,
        LOG_CRITICAL,
        "System entered safe mode"
    );

    fault_logger_record(
        EVENT_RECOVERY,
        LOG_INFO,
        "System recovery completed"
    );

    /* Display all recorded events */
    fault_logger_print_all();

    return 0;
}
