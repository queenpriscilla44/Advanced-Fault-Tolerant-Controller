
#include <stdio.h>

#include "controller.h"
#include "fault_logger.h"

/* Watchdog variables */
static unsigned int watchdog_elapsed_ms = 0;
static bool watchdog_expired = false;

/* Initialize watchdog */
void watchdog_init(void)
{
    watchdog_elapsed_ms = 0;
    watchdog_expired = false;

    printf("[WATCHDOG] Initialized successfully.\n");
}

/* Reset watchdog timer when controller responds */
void watchdog_kick(void)
{
    if (!watchdog_expired)
    {
        watchdog_elapsed_ms = 0;
    }
}

/* Check watchdog timeout */
void watchdog_check(unsigned int elapsed_ms)
{
    if (watchdog_expired)
    {
        return;
    }

    watchdog_elapsed_ms += elapsed_ms;

    if (watchdog_elapsed_ms >= WATCHDOG_TIMEOUT)
    {
        watchdog_expired = true;

        printf("[WATCHDOG] TIMEOUT DETECTED!\n");
        printf("[WATCHDOG] Controller is not responding.\n");

        fault_logger_record(
            EVENT_WATCHDOG_TIMEOUT,
            LOG_CRITICAL,
            "Watchdog timeout detected."
        );

        controller_force_failure();
    }
}

/* Return actual watchdog timeout status */
bool watchdog_is_expired(void)
{
    return watchdog_expired;
}
