
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "i2c.h"
#include "fault_logger.h"

int main(void)
{
    printf("\n============================\n");
    printf(" I2C COMMUNICATION TESTS\n");
    printf("============================\n");

    uint8_t received_data = 0;
    FaultLogEntry entry;

    fault_logger_init();

    /* Initialization */
    assert(i2c_init() == true);
    assert(i2c_is_initialized() == true);

    printf("[PASS] I2C initialization\n");

    /* Register devices */
    assert(i2c_register_device(0x10) == true);
    assert(i2c_register_device(0x20) == true);

    printf("[PASS] Multiple slave registration\n");

    /* Duplicate address */
    assert(i2c_register_device(0x10) == false);

    assert(fault_logger_get_count() == 1);
    assert(fault_logger_get_entry(0, &entry) == true);
    assert(entry.event_type == EVENT_COMMUNICATION_ERROR);
    assert(entry.severity == LOG_WARNING);

    printf("[PASS] Duplicate address rejection and fault logging\n");

    /* Invalid address */
    assert(i2c_register_device(0x00) == false);

    assert(fault_logger_get_count() == 2);
    assert(fault_logger_get_entry(1, &entry) == true);
    assert(entry.event_type == EVENT_COMMUNICATION_ERROR);

    printf("[PASS] Invalid address rejection and fault logging\n");

    /* Start condition */
    assert(i2c_start() == true);
    assert(i2c_is_active() == true);

    printf("[PASS] START condition\n");

    /* Duplicate START */
    assert(i2c_start() == false);

    assert(fault_logger_get_count() == 3);
    assert(fault_logger_get_entry(2, &entry) == true);

    printf("[PASS] Duplicate START rejection and fault logging\n");

    /* Write data */
    assert(i2c_write(0x10, 0x55) == true);

    printf("[PASS] I2C data write\n");

    /* Read data */
    assert(i2c_read(0x10, &received_data) == true);
    assert(received_data == 0x55);

    printf("[PASS] I2C data read\n");

    /* Access second slave */
    assert(i2c_write(0x20, 0xAA) == true);
    assert(i2c_read(0x20, &received_data) == true);
    assert(received_data == 0xAA);

    printf("[PASS] Multiple slave communication\n");

    /* Unregistered device */
    assert(i2c_read(0x30, &received_data) == false);

    assert(fault_logger_get_count() == 4);
    assert(fault_logger_get_entry(3, &entry) == true);
    assert(strcmp(entry.message,
                  "I2C read failed: Device not found.") == 0);

    printf("[PASS] Unknown device rejection and fault logging\n");

    /* NULL pointer */
    assert(i2c_read(0x10, NULL) == false);

    assert(fault_logger_get_count() == 5);
    assert(fault_logger_get_entry(4, &entry) == true);

    printf("[PASS] NULL pointer protection and fault logging\n");

    /* Stop condition */
    i2c_stop();

    assert(i2c_is_active() == false);

    printf("[PASS] STOP condition\n");

    /* Write after STOP */
    assert(i2c_write(0x10, 0x55) == false);

    assert(fault_logger_get_count() == 6);
    assert(fault_logger_get_entry(5, &entry) == true);
    assert(entry.event_type == EVENT_COMMUNICATION_ERROR);

    printf("[PASS] Inactive bus protection and fault logging\n");

    printf("\nALL I2C TESTS PASSED!\n");

    return 0;
}
