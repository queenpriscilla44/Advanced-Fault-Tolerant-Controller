
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "spi.h"
#include "fault_logger.h"

int main(void)
{
    printf("\n============================\n");
    printf(" SPI COMMUNICATION TESTS\n");
    printf("============================\n");

    uint8_t received_data = 0;
    FaultLogEntry entry;

    fault_logger_init();

    assert(spi_init() == true);
    assert(spi_is_initialized() == true);
    printf("[PASS] SPI initialization\n");

    /* Transfer without selecting slave */
    assert(spi_transfer(0x55, &received_data) == false);
    assert(fault_logger_get_count() == 1);
    assert(fault_logger_get_entry(0, &entry) == true);
    assert(entry.event_type == EVENT_COMMUNICATION_ERROR);
    printf("[PASS] Transfer rejection and fault logging\n");

    /* Select slave */
    assert(spi_select_slave() == true);
    assert(spi_is_slave_selected() == true);
    printf("[PASS] Slave selection\n");

    /* Prevent duplicate selection */
    assert(spi_select_slave() == false);
    assert(fault_logger_get_count() == 2);
    assert(fault_logger_get_entry(1, &entry) == true);
    assert(entry.severity == LOG_WARNING);
    printf("[PASS] Duplicate selection rejection and fault logging\n");

    /* Transfer data */
    assert(spi_transfer(0x55, &received_data) == true);
    assert(received_data == 0xAA);
    printf("[PASS] SPI data transfer\n");

    /* NULL pointer protection */
    assert(spi_transfer(0x55, NULL) == false);
    assert(fault_logger_get_count() == 3);
    assert(fault_logger_get_entry(2, &entry) == true);
    assert(entry.event_type == EVENT_COMMUNICATION_ERROR);
    printf("[PASS] NULL pointer protection and fault logging\n");

    /* Deselect slave */
    spi_deselect_slave();
    assert(spi_is_slave_selected() == false);
    printf("[PASS] Slave deselection\n");

    /* Transfer after deselection */
    assert(spi_transfer(0x55, &received_data) == false);
    assert(fault_logger_get_count() == 4);
    assert(fault_logger_get_entry(3, &entry) == true);
    assert(strcmp(entry.message, "SPI data transfer failed.") == 0);
    printf("[PASS] Transfer rejection after deselection and fault logging\n");

    printf("\nALL SPI TESTS PASSED!\n");

    return 0;
}
