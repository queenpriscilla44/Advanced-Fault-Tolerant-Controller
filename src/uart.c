
#include <stdio.h>
#include "uart.h"
#include "fault_logger.h"

/* Simulated UART hardware registers */
static bool initialized = false;
static bool rx_ready = false;
static uint32_t configured_baud_rate = 0;
static uint8_t rx_register = 0;

/* Initialize UART */
bool uart_init(uint32_t baud_rate)
{
    if (baud_rate < 1200 || baud_rate > 115200)
    {
        printf("[UART] Invalid baud rate!\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "UART initialization failed: Invalid baud rate."
        );

        return false;
    }

    configured_baud_rate = baud_rate;
    initialized = true;
    rx_ready = false;
    rx_register = 0;

    printf("[UART] Initialized successfully.\n");
    printf("[UART] Baud rate: %lu\n",
           (unsigned long)configured_baud_rate);

    return true;
}

/* Transmit one byte */
bool uart_transmit(uint8_t data)
{
    if (!initialized)
    {
        printf("[UART] Transmission failed: Not initialized.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "UART transmission failed: UART not initialized."
        );

        return false;
    }

    printf("[UART TX] Transmitted: 0x%02X ('%c')\n",
           data,
           (data >= 32 && data <= 126) ? data : '.');

    return true;
}

/* Simulate receiving one byte */
bool uart_simulate_receive(uint8_t data)
{
    if (!initialized)
    {
        printf("[UART] Reception failed: Not initialized.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "UART reception failed: UART not initialized."
        );

        return false;
    }

    if (rx_ready)
    {
        printf("[UART] Receive register is full.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_WARNING,
            "UART receive register overflow."
        );

        return false;
    }

    rx_register = data;
    rx_ready = true;

    printf("[UART RX] Data received: 0x%02X\n", data);

    return true;
}

/* Read received byte */
bool uart_receive(uint8_t *data)
{
    if (!initialized || data == NULL || !rx_ready)
    {
        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_WARNING,
            "UART receive operation failed."
        );

        return false;
    }

    *data = rx_register;
    rx_ready = false;

    printf("[UART] Data read successfully.\n");

    return true;
}

/* Check receive status */
bool uart_is_rx_ready(void)
{
    return rx_ready;
}

/* Check initialization status */
bool uart_is_initialized(void)
{
    return initialized;
}

/* Return configured baud rate */
uint32_t uart_get_baud_rate(void)
{
    return configured_baud_rate;
}
