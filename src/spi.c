
#include <stdio.h>
#include "spi.h"
#include "fault_logger.h"

static bool initialized = false;
static bool slave_selected = false;

/* Initialize SPI master */
bool spi_init(void)
{
    initialized = true;
    slave_selected = false;

    printf("[SPI] Master initialized successfully.\n");
    printf("[SPI] MOSI, MISO, SCLK and CS configured.\n");

    return true;
}

/* Select slave device */
bool spi_select_slave(void)
{
    if (!initialized)
    {
        printf("[SPI] Error: Master not initialized.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "SPI slave selection failed: Master not initialized."
        );

        return false;
    }

    if (slave_selected)
    {
        printf("[SPI] Error: Slave already selected.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_WARNING,
            "SPI slave selection failed: Slave already selected."
        );

        return false;
    }

    slave_selected = true;

    printf("[SPI] Chip Select activated.\n");

    return true;
}

/* Deselect slave device */
void spi_deselect_slave(void)
{
    if (slave_selected)
    {
        slave_selected = false;
        printf("[SPI] Chip Select deactivated.\n");
    }
}

/* Transfer one byte between master and slave */
bool spi_transfer(uint8_t master_data, uint8_t *received_data)
{
    if (!initialized || !slave_selected || received_data == NULL)
    {
        printf("[SPI] Transfer failed.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "SPI data transfer failed."
        );

        return false;
    }

    /* Simulated slave response */
    uint8_t slave_data = (uint8_t)(master_data ^ 0xFF);

    printf("[SPI MOSI] Master sent: 0x%02X\n", master_data);
    printf("[SPI MISO] Slave returned: 0x%02X\n", slave_data);
    printf("[SPI SCLK] Clock generated for 8 bits.\n");

    *received_data = slave_data;

    return true;
}

bool spi_is_initialized(void)
{
    return initialized;
}

bool spi_is_slave_selected(void)
{
    return slave_selected;
}
