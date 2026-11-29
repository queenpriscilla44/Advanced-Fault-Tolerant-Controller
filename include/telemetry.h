#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <stdint.h>
#include <stdbool.h>

#define TELEMETRY_MAX_RECORDS 20

typedef enum
{
    TELEMETRY_NORMAL = 0,
    TELEMETRY_DEGRADED,
    TELEMETRY_SAFE_MODE,
    TELEMETRY_FAILURE
} TelemetryControllerState;

typedef enum
{
    TELEMETRY_CONTROLLER_PRIMARY = 0,
    TELEMETRY_CONTROLLER_BACKUP
} TelemetryActiveController;

typedef enum
{
    WATCHDOG_HEALTHY = 0,
    TELEMETRY_WATCHDOG_TIMEOUT
} TelemetryWatchdogStatus;

typedef enum
{
    COMMUNICATION_OK = 0,
    COMMUNICATION_ERROR
} TelemetryCommunicationStatus;

typedef struct
{
    uint32_t timestamp;

    float temperature;
    float voltage;
    float current;

    TelemetryControllerState controller_state;
    TelemetryActiveController active_controller;

    TelemetryWatchdogStatus watchdog_status;
    TelemetryCommunicationStatus communication_status;

} TelemetryData;

void telemetry_init(void);

bool telemetry_record(const TelemetryData *data);

uint32_t telemetry_get_count(void);

bool telemetry_get_record(
    uint32_t index,
    TelemetryData *data
);

void telemetry_print_latest(void);

void telemetry_print_all(void);

void telemetry_clear(void);

/* Export telemetry history to CSV */
bool telemetry_export_csv(const char *filename);

#endif