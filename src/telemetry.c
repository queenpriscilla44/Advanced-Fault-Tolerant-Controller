#include <stdio.h>
#include <string.h>

#include "telemetry.h"

/* Circular buffer for storing telemetry snapshots */
static TelemetryData telemetry_buffer[TELEMETRY_MAX_RECORDS];

static uint32_t telemetry_count = 0;
static uint32_t oldest_index = 0;
static uint32_t telemetry_timestamp = 0;

/* Convert controller state into readable text */
static const char *controller_state_to_string(
    TelemetryControllerState state)
{
    switch (state)
    {
        case TELEMETRY_NORMAL:
            return "NORMAL";

        case TELEMETRY_DEGRADED:
            return "DEGRADED";

        case TELEMETRY_SAFE_MODE:
            return "SAFE_MODE";

        case TELEMETRY_FAILURE:
            return "FAILURE";

        default:
            return "UNKNOWN";
    }
}

/* Convert active controller into readable text */
static const char *active_controller_to_string(
    TelemetryActiveController controller)
{
    switch (controller)
    {
        case TELEMETRY_CONTROLLER_PRIMARY:
            return "PRIMARY";

        case TELEMETRY_CONTROLLER_BACKUP:
            return "BACKUP";

        default:
            return "UNKNOWN";
    }
}

/* Initialize telemetry system */
void telemetry_init(void)
{
    memset(telemetry_buffer, 0, sizeof(telemetry_buffer));

    telemetry_count = 0;
    oldest_index = 0;
    telemetry_timestamp = 0;

    printf("[TELEMETRY] Telemetry system initialized.\n");
}

/* Record a telemetry snapshot */
bool telemetry_record(const TelemetryData *data)
{
    if (data == NULL)
    {
        return false;
    }

    if (data->controller_state < TELEMETRY_NORMAL ||
        data->controller_state > TELEMETRY_FAILURE ||
        data->active_controller < TELEMETRY_CONTROLLER_PRIMARY ||
        data->active_controller > TELEMETRY_CONTROLLER_BACKUP ||
        data->watchdog_status < WATCHDOG_HEALTHY ||
        data->watchdog_status > TELEMETRY_WATCHDOG_TIMEOUT ||
        data->communication_status < COMMUNICATION_OK ||
        data->communication_status > COMMUNICATION_ERROR)
    {
        return false;
    }

    uint32_t write_index;

    if (telemetry_count < TELEMETRY_MAX_RECORDS)
    {
        write_index =
            (oldest_index + telemetry_count) % TELEMETRY_MAX_RECORDS;

        telemetry_count++;
    }
    else
    {
        write_index = oldest_index;

        oldest_index =
            (oldest_index + 1) % TELEMETRY_MAX_RECORDS;
    }

    TelemetryData *record = &telemetry_buffer[write_index];

    *record = *data;

    telemetry_timestamp++;
    record->timestamp = telemetry_timestamp;

    printf("[TELEMETRY] Snapshot recorded.\n");

    return true;
}

/* Return number of stored snapshots */
uint32_t telemetry_get_count(void)
{
    return telemetry_count;
}

/* Retrieve snapshot by chronological index */
bool telemetry_get_record(uint32_t index, TelemetryData *data)
{
    if (data == NULL || index >= telemetry_count)
    {
        return false;
    }

    uint32_t actual_index =
        (oldest_index + index) % TELEMETRY_MAX_RECORDS;

    *data = telemetry_buffer[actual_index];

    return true;
}

/* Print latest telemetry snapshot */
void telemetry_print_latest(void)
{
    if (telemetry_count == 0)
    {
        printf("[TELEMETRY] No snapshots available.\n");
        return;
    }

    TelemetryData data;

    if (telemetry_get_record(telemetry_count - 1, &data))
    {
        printf("\n========== LATEST TELEMETRY ==========\n");

        printf("Timestamp: %u\n",
               (unsigned int)data.timestamp);

        printf("Temperature: %.2f\n", data.temperature);
        printf("Voltage: %.2f V\n", data.voltage);
        printf("Current: %.2f A\n", data.current);

        printf("Controller State: %d\n",
               (int)data.controller_state);

        printf("Active Controller: %d\n",
               (int)data.active_controller);

        printf("Watchdog Status: %d\n",
               (int)data.watchdog_status);

        printf("Communication Status: %d\n",
               (int)data.communication_status);

        printf("======================================\n");
    }
}

/* Print all telemetry snapshots */
void telemetry_print_all(void)
{
    printf("\n========== TELEMETRY HISTORY ==========\n");

    if (telemetry_count == 0)
    {
        printf("No telemetry snapshots recorded.\n");
        printf("=======================================\n");
        return;
    }

    for (uint32_t i = 0; i < telemetry_count; i++)
    {
        TelemetryData data;

        if (telemetry_get_record(i, &data))
        {
            printf("\n[TIMESTAMP %u]\n",
                   (unsigned int)data.timestamp);

            printf("Temperature: %.2f\n", data.temperature);
            printf("Voltage: %.2f V\n", data.voltage);
            printf("Current: %.2f A\n", data.current);

            printf("Controller State: %d\n",
                   (int)data.controller_state);

            printf("Active Controller: %d\n",
                   (int)data.active_controller);

            printf("Watchdog Status: %d\n",
                   (int)data.watchdog_status);

            printf("Communication Status: %d\n",
                   (int)data.communication_status);
        }
    }

    printf("\n=======================================\n");
}

/* Clear telemetry history */
void telemetry_clear(void)
{
    memset(telemetry_buffer, 0, sizeof(telemetry_buffer));

    telemetry_count = 0;
    oldest_index = 0;
    telemetry_timestamp = 0;

    printf("[TELEMETRY] Telemetry history cleared.\n");
}

/* Export telemetry history to CSV */
bool telemetry_export_csv(const char *filename)
{
    if (filename == NULL)
    {
        return false;
    }

    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("[TELEMETRY] Could not create CSV file.\n");
        return false;
    }

    bool success = true;

    if (fprintf(file,
        "timestamp,temperature,voltage,current,"
        "controller_state,active_controller,"
        "watchdog_status,communication_status\n") < 0)
    {
        success = false;
    }

    for (uint32_t i = 0; success && i < telemetry_count; i++)
    {
        TelemetryData data;

        if (!telemetry_get_record(i, &data))
        {
            success = false;
            break;
        }

        const char *watchdog =
            data.watchdog_status == WATCHDOG_HEALTHY
                ? "HEALTHY"
                : "TIMEOUT";

        const char *communication =
            data.communication_status == COMMUNICATION_OK
                ? "OK"
                : "ERROR";

        if (fprintf(file,
            "%u,%.2f,%.2f,%.2f,%s,%s,%s,%s\n",
            (unsigned int)data.timestamp,
            data.temperature,
            data.voltage,
            data.current,
            controller_state_to_string(data.controller_state),
            active_controller_to_string(data.active_controller),
            watchdog,
            communication) < 0)
        {
            success = false;
        }
    }

    if (fclose(file) != 0)
    {
        success = false;
    }

    if (success)
    {
        printf("[TELEMETRY] CSV export completed: %s\n", filename);
    }
    else
    {
        printf("[TELEMETRY] CSV export failed.\n");
    }

    return success;
}