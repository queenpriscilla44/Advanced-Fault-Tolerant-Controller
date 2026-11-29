
#ifndef SPI_H
#define SPI_H

#include <stdint.h>
#include <stdbool.h>

bool spi_init(void);

bool spi_select_slave(void);

void spi_deselect_slave(void);

bool spi_transfer(uint8_t master_data, uint8_t *received_data);

bool spi_is_initialized(void);

bool spi_is_slave_selected(void);

#endif
