
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "uart.h"
#include "fault_logger.h"

int main(void)
{
    printf("\n============================\n");
    printf(" UART COMMUNICATION TESTS\n");
    printf("============================\n");

    uint8_t received_data = 0;
    FaultLogEntry entry;

    fault_logger_init();

    /* Test invalid baud rate and fault logging */
    assert(uart_init(0) == false);
    assert(fault_logger_get_count() == 1);

    assert(fault_logger_get_entry(0, &entry) == true);
    assert(entry.event_type == EVENT_COMMUNICATION_ERROR);

    printf("[PASS] Invalid baud rate rejection and fault logging\n");

    /* Test initialization */
    assert(uart_init(9600) == true);
    assert(uart_is_initialized() == true);
    assert(uart_get_baud_rate() == 9600);

    printf("[PASS] UART initialization\n");

    /* Test transmission */
    assert(uart_transmit('A') == true);
    printf("[PASS] UART data transmission\n");

    /* Test receive status before reception */
    assert(uart_is_rx_ready() == false);
    printf("[PASS] Empty receive register detection\n");

    /* Test simulated reception */
    assert(uart_simulate_receive('B') == true);
    assert(uart_is_rx_ready() == true);

    printf("[PASS] UART data reception\n");

    /* Test receive register overflow */
    assert(uart_simulate_receive('C') == false);

    assert(fault_logger_get_count() == 2);
    assert(fault_logger_get_entry(1, &entry) == true);
    assert(entry.event_type == EVENT_COMMUNICATION_ERROR);
    assert(entry.severity == LOG_WARNING);
    assert(strcmp(entry.message,
                  "UART receive register overflow.") == 0);

    printf("[PASS] Receive overflow fault logging\n");

    /* Test reading received data */
    assert(uart_receive(&received_data) == true);
    assert(received_data == 'B');

    printf("[PASS] Received data verification\n");

    /* Test receive register clearing */
    assert(uart_is_rx_ready() == false);
    printf("[PASS] Receive register clearing\n");

    /* Test NULL pointer and fault logging */
    assert(uart_receive(NULL) == false);

    assert(fault_logger_get_count() == 3);
    assert(fault_logger_get_entry(2, &entry) == true);
    assert(entry.event_type == EVENT_COMMUNICATION_ERROR);

    printf("[PASS] NULL pointer protection and fault logging\n");

    printf("\nALL UART TESTS PASSED!\n");

    return 0;
}
