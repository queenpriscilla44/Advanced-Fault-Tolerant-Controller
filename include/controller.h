
#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <stdbool.h>
#include "config.h"

typedef enum
{
    SYSTEM_INIT = 0,
    SYSTEM_NORMAL,
    SYSTEM_DEGRADED,
    SYSTEM_FAILURE,
    SYSTEM_RECOVERY,
    SYSTEM_SAFE_MODE
} SystemState;

/* Controller functions */
void controller_init(void);
void controller_update(void);

void controller_force_failure(void);
void controller_report_sensor_fault(void);
void controller_monitor_sensor(float sensor_value);

/* Safe mode and recovery */
bool controller_request_recovery(void);

SystemState controller_get_state(void);

/* Watchdog functions */
void watchdog_init(void);
void watchdog_kick(void);
void watchdog_check(unsigned int elapsed_ms);
bool watchdog_is_expired(void);

/* Triple Modular Redundancy */
bool controller_tmr_vote(
    float sensor1,
    float sensor2,
    float sensor3,
    float *voted_value
);

#endif
