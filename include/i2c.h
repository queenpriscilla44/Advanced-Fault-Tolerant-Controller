
#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include <stdbool.h>

#define I2C_MAX_DEVICES 5

bool i2c_init(void);

bool i2c_register_device(uint8_t address);

bool i2c_start(void);

bool i2c_write(uint8_t address, uint8_t data);

bool i2c_read(uint8_t address, uint8_t *data);

void i2c_stop(void);

bool i2c_is_initialized(void);

bool i2c_is_active(void);

#endif
