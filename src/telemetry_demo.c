
#include <stdio.h>

#include "telemetry.h"

int main(void)
{
    printf("====================================\n");
    printf(" TELEMETRY MONITORING DEMO\n");
    printf("====================================\n");

    telemetry_init();

    TelemetryData data = {
        .temperature = 35.5f,
        .voltage = 12.0f,
        .current = 2.5f,
        .controller_state = TELEMETRY_NORMAL,
        .active_controller = TELEMETRY_CONTROLLER_PRIMARY,
        .watchdog_status = WATCHDOG_HEALTHY,
        .communication_status = COMMUNICATION_OK
    };

    printf("\n--- PRIMARY CONTROLLER TELEMETRY ---\n");
    telemetry_record(&data);

    data.temperature = 42.0f;
    data.voltage = 11.8f;
    data.current = 2.8f;
    data.controller_state = TELEMETRY_DEGRADED;
    data.active_controller = TELEMETRY_CONTROLLER_BACKUP;

    printf("\n--- BACKUP CONTROLLER TELEMETRY ---\n");
    telemetry_record(&data);

    telemetry_print_latest();
    telemetry_print_all();

    printf("\nTelemetry demonstration completed.\n");

    return 0;
}
