
#include <stdio.h>
#include "spi.h"

int main(void)
{
    printf("\n================================\n");
    printf(" SPI COMMUNICATION DEMONSTRATION\n");
    printf("================================\n");

    uint8_t received_data = 0;

    spi_init();

    printf("\n--- MASTER TO SLAVE TRANSFER ---\n");

    spi_select_slave();

    spi_transfer(0x55, &received_data);

    printf("\nMaster received: 0x%02X\n", received_data);

    spi_deselect_slave();

    printf("\nSPI demonstration completed.\n");

    return 0;
}
