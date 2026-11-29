
#include <stdio.h>
#include "i2c.h"

int main(void)
{
    printf("\n================================\n");
    printf(" I2C COMMUNICATION DEMONSTRATION\n");
    printf("================================\n");

    uint8_t received_data = 0;

    i2c_init();

    /* Register two simulated sensors */
    i2c_register_device(0x10);
    i2c_register_device(0x20);

    printf("\n--- MASTER COMMUNICATION ---\n");

    i2c_start();

    i2c_write(0x10, 0x45);
    i2c_read(0x10, &received_data);

    printf("Sensor 1 data: 0x%02X\n", received_data);

    i2c_write(0x20, 0x75);
    i2c_read(0x20, &received_data);

    printf("Sensor 2 data: 0x%02X\n", received_data);

    i2c_stop();

    printf("\nI2C demonstration completed.\n");

    return 0;
}
