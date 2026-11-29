
#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

#include <stdbool.h>
#include "config.h"

/* Task function pointer */
typedef void (*TaskFunction)(void);

/* Task structure */
typedef struct
{
    const char *name;
    TaskFunction function;

    unsigned int period_ms;
    unsigned int elapsed_ms;
    unsigned int priority;

    bool enabled;

} ScheduledTask;

/* Scheduler function declarations */

void scheduler_init(void);

bool scheduler_add_task(
    const char *name,
    TaskFunction function,
    unsigned int period_ms,
    unsigned int priority
);

void scheduler_run(unsigned int elapsed_ms);

unsigned int scheduler_get_task_count(void);

#endif
