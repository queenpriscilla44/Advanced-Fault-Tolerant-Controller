
#include <stdio.h>
#include <assert.h>

#include "telemetry.h"

int main(void)
{
    printf("\n====================================\n");
    printf(" TELEMETRY UNIT TESTS\n");
    printf("====================================\n");

    telemetry_init();

    /* Test 1: Initialization */
    assert(telemetry_get_count() == 0);

    printf("[PASS] Telemetry initialization\n");

    /* Test 2: Normal telemetry recording */
    TelemetryData data = {
        .temperature = 35.5f,
        .voltage = 12.0f,
        .current = 2.5f,
        .controller_state = TELEMETRY_NORMAL,
        .active_controller = TELEMETRY_CONTROLLER_PRIMARY,
        .watchdog_status = WATCHDOG_HEALTHY,
        .communication_status = COMMUNICATION_OK
    };

    assert(telemetry_record(&data));
    assert(telemetry_get_count() == 1);

    printf("[PASS] Normal telemetry recording\n");

    /* Test 3: Record retrieval */
    TelemetryData retrieved;

    assert(telemetry_get_record(0, &retrieved));

    assert(retrieved.temperature == 35.5f);
    assert(retrieved.voltage == 12.0f);
    assert(retrieved.current == 2.5f);
    assert(retrieved.timestamp == 1);

    printf("[PASS] Telemetry retrieval\n");

    /* Test 4: Backup controller status */
    data.active_controller = TELEMETRY_CONTROLLER_BACKUP;
    data.controller_state = TELEMETRY_DEGRADED;

    assert(telemetry_record(&data));
    assert(telemetry_get_record(1, &retrieved));

    assert(retrieved.active_controller ==
           TELEMETRY_CONTROLLER_BACKUP);

    printf("[PASS] Backup controller telemetry\n");

    /* Test 5: Watchdog timeout status */
    data.watchdog_status = TELEMETRY_WATCHDOG_TIMEOUT;

    assert(telemetry_record(&data));
    assert(telemetry_get_record(2, &retrieved));

    assert(retrieved.watchdog_status ==
           TELEMETRY_WATCHDOG_TIMEOUT);

    printf("[PASS] Watchdog timeout telemetry\n");

    /* Test 6: Communication error status */
    data.communication_status = COMMUNICATION_ERROR;

    assert(telemetry_record(&data));
    assert(telemetry_get_record(3, &retrieved));

    assert(retrieved.communication_status == COMMUNICATION_ERROR);

    printf("[PASS] Communication error telemetry\n");

    /* Test 7: NULL protection */
    assert(!telemetry_record(NULL));
    assert(!telemetry_get_record(0, NULL));

    printf("[PASS] NULL pointer protection\n");

    /* Test 8: Invalid controller state */
    data.controller_state = (TelemetryControllerState)99;

    assert(!telemetry_record(&data));

    printf("[PASS] Invalid controller state protection\n");

    /* Test 9: Invalid active controller */
    data.controller_state = TELEMETRY_NORMAL;
    data.active_controller = (TelemetryActiveController)99;

    assert(!telemetry_record(&data));

    printf("[PASS] Invalid active controller protection\n");

    /* Test 10: Circular buffer capacity */
    telemetry_clear();

    data.active_controller = TELEMETRY_CONTROLLER_PRIMARY;
    data.controller_state = TELEMETRY_NORMAL;
    data.watchdog_status = WATCHDOG_HEALTHY;
    data.communication_status = COMMUNICATION_OK;

    for (int i = 0; i < TELEMETRY_MAX_RECORDS + 5; i++)
    {
        data.temperature = (float)i;

        assert(telemetry_record(&data));
    }

    assert(telemetry_get_count() == TELEMETRY_MAX_RECORDS);

    assert(telemetry_get_record(0, &retrieved));
    assert(retrieved.temperature == 5.0f);

    assert(telemetry_get_record(
        TELEMETRY_MAX_RECORDS - 1,
        &retrieved
    ));

    assert(retrieved.temperature ==
           (float)(TELEMETRY_MAX_RECORDS + 4));

    printf("[PASS] Circular buffer and overwrite\n");

    /* Test 11: Clearing telemetry */
    telemetry_clear();

    assert(telemetry_get_count() == 0);

    printf("[PASS] Telemetry clearing\n");

    printf("\nALL TELEMETRY TESTS PASSED!\n");

    return 0;
}
