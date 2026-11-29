
#include <stdio.h>

#include "redundant_controller.h"
#include "fault_logger.h"

/* Redundant controller status */
static ActiveController active_controller = ACTIVE_NONE;
static bool backup_healthy = true;
static bool failover_active = false;

/* Initialize redundant controller */
void redundant_controller_init(void)
{
    active_controller = ACTIVE_PRIMARY;
    backup_healthy = true;
    failover_active = false;

    printf("[REDUNDANCY] Primary controller active.\n");
    printf("[REDUNDANCY] Backup controller ready.\n");
}

/* Update backup controller health */
void redundant_controller_set_backup_health(bool healthy)
{
    backup_healthy = healthy;

    if (!healthy)
    {
        printf("[REDUNDANCY] Backup controller fault detected.\n");
    }
    else
    {
        printf("[REDUNDANCY] Backup controller healthy.\n");
    }
}

/* Detect primary failure and perform failover */
void redundant_controller_update(SystemState primary_state)
{
    if (primary_state == SYSTEM_FAILURE &&
        active_controller == ACTIVE_PRIMARY)
    {
        printf("[REDUNDANCY] Primary controller failure detected!\n");

        if (backup_healthy)
        {
            active_controller = ACTIVE_BACKUP;
            failover_active = true;

            fault_logger_record(
                EVENT_FAILOVER,
                LOG_CRITICAL,
                "Primary failed. Switched to backup controller."
            );

            printf("[FAILOVER] Switching to backup controller.\n");
            printf("[FAILOVER] Backup controller is now active.\n");
        }
        else
        {
            active_controller = ACTIVE_NONE;

            fault_logger_record(
                EVENT_FAILOVER,
                LOG_CRITICAL,
                "Primary failed. Backup unavailable. No active controller."
            );

            printf("[FAILOVER] Backup unavailable!\n");
            printf("[FAILOVER] No operational controller available.\n");
        }
    }

    /* Detect backup failure after failover */
    if (active_controller == ACTIVE_BACKUP &&
        !backup_healthy)
    {
        active_controller = ACTIVE_NONE;

        fault_logger_record(
            EVENT_FAILOVER,
            LOG_CRITICAL,
            "Backup controller failed after failover. No active controller."
        );

        printf("[FAILOVER] Backup controller also failed!\n");
        printf("[FAILOVER] System has no active controller.\n");
    }
}

/* Return active controller */
ActiveController redundant_controller_get_active(void)
{
    return active_controller;
}

/* Check whether failover occurred */
bool redundant_controller_is_failover_active(void)
{
    return failover_active;
}
