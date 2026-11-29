
#ifndef REDUNDANT_CONTROLLER_H
#define REDUNDANT_CONTROLLER_H

#include <stdbool.h>
#include "controller.h"

/* Identify which controller is currently active */
typedef enum
{
    ACTIVE_NONE = 0,
    ACTIVE_PRIMARY,
    ACTIVE_BACKUP
} ActiveController;

/* Redundant controller functions */
void redundant_controller_init(void);

void redundant_controller_update(SystemState primary_state);

void redundant_controller_set_backup_health(bool healthy);

ActiveController redundant_controller_get_active(void);

bool redundant_controller_is_failover_active(void);

#endif
