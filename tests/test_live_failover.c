
#include <stdio.h>
#include <assert.h>

#include "controller.h"
#include "redundant_controller.h"

int main(void)
{
    printf("\n========================================\n");
    printf(" LIVE CONTROLLER FAILOVER TEST\n");
    printf("========================================\n");

    controller_init();
    redundant_controller_init();

    printf("\n[STEP 1] Checking initial controller...\n");

    ActiveController active = redundant_controller_get_active();

    assert(active == ACTIVE_PRIMARY);

    printf("PASS: PRIMARY controller is active.\n");

    printf("\n[STEP 2] Injecting primary controller failure...\n");

    controller_force_failure();

    printf("Primary controller failure injected.\n");

    printf("\n[STEP 3] Updating redundant controller...\n");

    redundant_controller_update(controller_get_state());

    active = redundant_controller_get_active();

    printf("\n[STEP 4] Checking failover result...\n");

    assert(active == ACTIVE_BACKUP);

    printf("PASS: BACKUP controller is now active.\n");

    printf("\n========================================\n");
    printf(" FAILOVER TEST PASSED\n");
    printf(" PRIMARY -> BACKUP\n");
    printf("========================================\n");

    return 0;
}
