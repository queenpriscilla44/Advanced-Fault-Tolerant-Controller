#ifndef FAULT_LOGGER_H
#define FAULT_LOGGER_H

#include <stdint.h>
#include <stdbool.h>

#define FAULT_LOG_CAPACITY 10
#define FAULT_MESSAGE_LENGTH 100

/* Event severity */
typedef enum
{
    LOG_INFO = 0,
    LOG_WARNING,
    LOG_ERROR,
    LOG_CRITICAL
} LogSeverity;

/* Types of system events */
typedef enum
{
    EVENT_SENSOR_FAULT = 0,
    EVENT_WATCHDOG_TIMEOUT,
    EVENT_CONTROLLER_FAILURE,
    EVENT_FAILOVER,
    EVENT_SAFE_MODE,
    EVENT_RECOVERY,
    EVENT_COMMUNICATION_ERROR
} FaultEventType;

/* Structure to store one event */
typedef struct
{
    uint32_t timestamp;
    FaultEventType event_type;
    LogSeverity severity;
    char message[FAULT_MESSAGE_LENGTH];
} FaultLogEntry;

/* Function declarations */
void fault_logger_init(void);

bool fault_logger_record(
    FaultEventType event_type,
    LogSeverity severity,
    const char *message
);

uint32_t fault_logger_get_count(void);

bool fault_logger_get_entry(
    uint32_t index,
    FaultLogEntry *entry
);

void fault_logger_print_all(void);

void fault_logger_clear(void);

/* Export fault history to CSV */
bool fault_logger_export_csv(const char *filename);

#endif