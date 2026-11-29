#include <stdio.h>
#include <string.h>

#include "fault_logger.h"

/* Circular buffer for storing fault events */
static FaultLogEntry log_buffer[FAULT_LOG_CAPACITY];

static uint32_t log_count = 0;
static uint32_t oldest_index = 0;
static uint32_t system_timestamp = 0;

/* Convert event type into readable text */
static const char *event_type_to_string(FaultEventType type)
{
    switch (type)
    {
        case EVENT_SENSOR_FAULT:
            return "SENSOR_FAULT";

        case EVENT_WATCHDOG_TIMEOUT:
            return "WATCHDOG_TIMEOUT";

        case EVENT_CONTROLLER_FAILURE:
            return "CONTROLLER_FAILURE";

        case EVENT_FAILOVER:
            return "FAILOVER";

        case EVENT_SAFE_MODE:
            return "SAFE_MODE";

        case EVENT_RECOVERY:
            return "RECOVERY";

        case EVENT_COMMUNICATION_ERROR:
            return "COMMUNICATION_ERROR";

        default:
            return "UNKNOWN";
    }
}

/* Convert severity into readable text */
static const char *severity_to_string(LogSeverity severity)
{
    switch (severity)
    {
        case LOG_INFO:
            return "INFO";

        case LOG_WARNING:
            return "WARNING";

        case LOG_ERROR:
            return "ERROR";

        case LOG_CRITICAL:
            return "CRITICAL";

        default:
            return "UNKNOWN";
    }
}

/* Write a safely escaped CSV text field */
static bool write_csv_field(FILE *file, const char *value)
{
    if (file == NULL || value == NULL)
    {
        return false;
    }

    if (fputc('"', file) == EOF)
    {
        return false;
    }

    while (*value != '\0')
    {
        if (*value == '"')
        {
            if (fputc('"', file) == EOF ||
                fputc('"', file) == EOF)
            {
                return false;
            }
        }
        else
        {
            if (fputc(*value, file) == EOF)
            {
                return false;
            }
        }

        value++;
    }

    return fputc('"', file) != EOF;
}

/* Initialize fault logger */
void fault_logger_init(void)
{
    memset(log_buffer, 0, sizeof(log_buffer));

    log_count = 0;
    oldest_index = 0;
    system_timestamp = 0;

    printf("[LOGGER] Fault logger initialized.\n");
}

/* Record a fault or system event */
bool fault_logger_record(
    FaultEventType event_type,
    LogSeverity severity,
    const char *message)
{
    if (message == NULL ||
        event_type < EVENT_SENSOR_FAULT ||
        event_type > EVENT_COMMUNICATION_ERROR ||
        severity < LOG_INFO ||
        severity > LOG_CRITICAL)
    {
        return false;
    }

    uint32_t write_index;

    if (log_count < FAULT_LOG_CAPACITY)
    {
        write_index =
            (oldest_index + log_count) % FAULT_LOG_CAPACITY;

        log_count++;
    }
    else
    {
        write_index = oldest_index;

        oldest_index =
            (oldest_index + 1) % FAULT_LOG_CAPACITY;
    }

    FaultLogEntry *entry = &log_buffer[write_index];

    system_timestamp++;

    entry->timestamp = system_timestamp;
    entry->event_type = event_type;
    entry->severity = severity;

    snprintf(entry->message,
             sizeof(entry->message),
             "%s",
             message);

    printf("[LOGGER] Event recorded: %s\n", message);

    return true;
}

/* Return number of stored events */
uint32_t fault_logger_get_count(void)
{
    return log_count;
}

/* Retrieve event by chronological index */
bool fault_logger_get_entry(
    uint32_t index,
    FaultLogEntry *entry)
{
    if (entry == NULL || index >= log_count)
    {
        return false;
    }

    uint32_t actual_index =
        (oldest_index + index) % FAULT_LOG_CAPACITY;

    *entry = log_buffer[actual_index];

    return true;
}

/* Print all stored events */
void fault_logger_print_all(void)
{
    printf("\n========== FAULT EVENT LOG ==========\n");

    if (log_count == 0)
    {
        printf("No events recorded.\n");
        return;
    }

    for (uint32_t i = 0; i < log_count; i++)
    {
        FaultLogEntry entry;

        if (fault_logger_get_entry(i, &entry))
        {
            printf("[TIME %u] [TYPE %d] [SEVERITY %d] %s\n",
                   (unsigned int)entry.timestamp,
                   (int)entry.event_type,
                   (int)entry.severity,
                   entry.message);
        }
    }

    printf("=====================================\n");
}

/* Clear event history */
void fault_logger_clear(void)
{
    memset(log_buffer, 0, sizeof(log_buffer));

    log_count = 0;
    oldest_index = 0;
    system_timestamp = 0;

    printf("[LOGGER] Event history cleared.\n");
}

/* Export fault history to CSV */
bool fault_logger_export_csv(const char *filename)
{
    if (filename == NULL)
    {
        return false;
    }

    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("[LOGGER] Could not create CSV file.\n");
        return false;
    }

    bool success = true;

    if (fprintf(file,
        "timestamp,event_type,severity,message\n") < 0)
    {
        success = false;
    }

    for (uint32_t i = 0; success && i < log_count; i++)
    {
        FaultLogEntry entry;

        if (!fault_logger_get_entry(i, &entry))
        {
            success = false;
            break;
        }

        if (fprintf(file,
            "%u,%s,%s,",
            (unsigned int)entry.timestamp,
            event_type_to_string(entry.event_type),
            severity_to_string(entry.severity)) < 0)
        {
            success = false;
            break;
        }

        if (!write_csv_field(file, entry.message))
        {
            success = false;
            break;
        }

        if (fputc('\n', file) == EOF)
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
        printf("[LOGGER] CSV export completed: %s\n", filename);
    }
    else
    {
        printf("[LOGGER] CSV export failed.\n");
    }

    return success;
}