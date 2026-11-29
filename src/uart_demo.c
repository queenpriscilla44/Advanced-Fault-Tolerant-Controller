
#include <stdio.h>
#include "uart.h"

int main(void)
{
    printf("\n================================\n");
    printf(" UART COMMUNICATION DEMONSTRATION\n");
    printf("================================\n");

    uart_init(9600);

    printf("\n--- TRANSMISSION ---\n");

    uart_transmit('H');
    uart_transmit('E');
    uart_transmit('L');
    uart_transmit('L');
    uart_transmit('O');

    printf("\n--- RECEPTION ---\n");

    uart_simulate_receive('A');

    uint8_t received_data;

    if (uart_receive(&received_data))
    {
        printf("Received character: %c\n", received_data);
    }

    printf("\nUART demonstration completed.\n");

    return 0;
}
