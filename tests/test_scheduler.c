
#include <stdio.h>
#include <assert.h>
#include "task_scheduler.h"

/* Track task execution order */
static int execution_order[10];
static int execution_count = 0;

/* Test task functions */
void low_priority_task(void)
{
    execution_order[execution_count++] = 1;
}

void medium_priority_task(void)
{
    execution_order[execution_count++] = 2;
}

void high_priority_task(void)
{
    execution_order[execution_count++] = 3;
}

/* Test 1: Task registration */
void test_task_registration(void)
{
    scheduler_init();

    assert(scheduler_add_task(
        "Sensor", high_priority_task, 100, 3));

    assert(scheduler_get_task_count() == 1);

    printf("[PASS] Task registration\n");
}

/* Test 2: Priority execution */
void test_priority_execution(void)
{
    scheduler_init();
    execution_count = 0;

    scheduler_add_task(
        "Low", low_priority_task, 100, 1);

    scheduler_add_task(
        "Medium", medium_priority_task, 100, 2);

    scheduler_add_task(
        "High", high_priority_task, 100, 3);

    scheduler_run(100);

    assert(execution_count == 3);
    assert(execution_order[0] == 3);
    assert(execution_order[1] == 2);
    assert(execution_order[2] == 1);

    printf("[PASS] Priority-based execution\n");
}

/* Test 3: Periodic execution */
void test_periodic_execution(void)
{
    scheduler_init();
    execution_count = 0;

    scheduler_add_task(
        "Periodic", high_priority_task, 200, 1);

    scheduler_run(100);
    assert(execution_count == 0);

    scheduler_run(100);
    assert(execution_count == 1);

    scheduler_run(200);
    assert(execution_count == 2);

    printf("[PASS] Periodic task execution\n");
}

/* Test 4: Maximum task capacity */
void test_task_capacity(void)
{
    scheduler_init();

    for (int i = 0; i < MAX_TASKS; i++)
    {
        assert(scheduler_add_task(
            "Capacity Test",
            high_priority_task,
            100,
            1));
    }

    assert(scheduler_get_task_count() == MAX_TASKS);

    assert(!scheduler_add_task(
        "Extra Task",
        high_priority_task,
        100,
        1));

    printf("[PASS] Maximum task capacity\n");
}

int main(void)
{
    printf("\n====================================\n");
    printf(" SCHEDULER UNIT TESTS\n");
    printf("====================================\n");

    test_task_registration();
    test_priority_execution();
    test_periodic_execution();
    test_task_capacity();

    printf("\nALL SCHEDULER TESTS PASSED!\n");

    return 0;
}
