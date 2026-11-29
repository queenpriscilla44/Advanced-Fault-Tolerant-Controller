
#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdbool.h>

bool uart_init(uint32_t baud_rate);

bool uart_transmit(uint8_t data);

bool uart_simulate_receive(uint8_t data);

bool uart_receive(uint8_t *data);

bool uart_is_rx_ready(void);

bool uart_is_initialized(void);

uint32_t uart_get_baud_rate(void);

#endif
