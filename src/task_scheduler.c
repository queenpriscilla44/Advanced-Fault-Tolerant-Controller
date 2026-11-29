
#include <stdio.h>
#include "task_scheduler.h"

/* Scheduler task storage */
static ScheduledTask tasks[MAX_TASKS];

static unsigned int task_count = 0;

/* Initialize scheduler */
void scheduler_init(void)
{
    task_count = 0;

    for (unsigned int i = 0; i < MAX_TASKS; i++)
    {
        tasks[i].name = NULL;
        tasks[i].function = NULL;
        tasks[i].period_ms = 0;
        tasks[i].elapsed_ms = 0;
        tasks[i].priority = 0;
        tasks[i].enabled = false;
    }

    printf("[SCHEDULER] Initialized successfully.\n");
}

/* Register a task */
bool scheduler_add_task(
    const char *name,
    TaskFunction function,
    unsigned int period_ms,
    unsigned int priority)
{
    if (name == NULL ||
        function == NULL ||
        period_ms == 0 ||
        task_count >= MAX_TASKS)
    {
        printf("[SCHEDULER] Task registration failed.\n");
        return false;
    }

    tasks[task_count].name = name;
    tasks[task_count].function = function;
    tasks[task_count].period_ms = period_ms;
    tasks[task_count].elapsed_ms = 0;
    tasks[task_count].priority = priority;
    tasks[task_count].enabled = true;

    printf("[SCHEDULER] Registered task: %s\n", name);

    task_count++;

    return true;
}

/* Execute scheduled tasks */
void scheduler_run(unsigned int elapsed_ms)
{
    bool task_due[MAX_TASKS] = { false };

    /* Identify tasks ready for execution */
    for (unsigned int i = 0; i < task_count; i++)
    {
        if (tasks[i].enabled)
        {
            tasks[i].elapsed_ms += elapsed_ms;

            if (tasks[i].elapsed_ms >= tasks[i].period_ms)
            {
                task_due[i] = true;

                tasks[i].elapsed_ms %= tasks[i].period_ms;
            }
        }
    }

    /* Execute tasks according to priority */
    for (unsigned int count = 0; count < task_count; count++)
    {
        int selected_task = -1;

        for (unsigned int i = 0; i < task_count; i++)
        {
            if (task_due[i])
            {
                if (selected_task == -1 ||
                    tasks[i].priority >
                    tasks[selected_task].priority)
                {
                    selected_task = (int)i;
                }
            }
        }

        if (selected_task == -1)
        {
            break;
        }

        printf("[SCHEDULER] Executing: %s\n",
               tasks[selected_task].name);

        tasks[selected_task].function();

        task_due[selected_task] = false;
    }
}

/* Get registered task count */
unsigned int scheduler_get_task_count(void)
{
    return task_count;
}
