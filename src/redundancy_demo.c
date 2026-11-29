
#include <stdio.h>

#include "controller.h"
#include "redundant_controller.h"

int main(void)
{
    printf("====================================\n");
    printf(" REDUNDANT CONTROLLER DEMONSTRATION\n");
    printf("====================================\n");

    /* Initialize primary controller */
    controller_init();

    /* Initialize redundancy management */
    redundant_controller_init();

    printf("\n--- NORMAL OPERATION ---\n");

    redundant_controller_update(
        controller_get_state());

    printf("Active Controller: %d\n",
           redundant_controller_get_active());

    printf("\n--- PRIMARY CONTROLLER FAILURE ---\n");

    /* Simulate primary controller failure */
    controller_force_failure();

    /* Detect failure and activate backup */
    redundant_controller_update(
        controller_get_state());

    printf("Active Controller: %d\n",
           redundant_controller_get_active());

    printf("\n--- FAILOVER STATUS ---\n");

    if (redundant_controller_is_failover_active())
    {
        printf("Automatic failover successful.\n");
    }
    else
    {
        printf("Failover not activated.\n");
    }

    printf("\nRedundancy demonstration completed.\n");

    return 0;
}
