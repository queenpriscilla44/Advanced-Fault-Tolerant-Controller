
#include <stdio.h>
#include "i2c.h"
#include "fault_logger.h"

typedef struct
{
    uint8_t address;
    uint8_t data;
    bool registered;
} I2CDevice;

static I2CDevice devices[I2C_MAX_DEVICES];

static bool initialized = false;
static bool bus_active = false;

/* Initialize I2C bus */
bool i2c_init(void)
{
    for (int i = 0; i < I2C_MAX_DEVICES; i++)
    {
        devices[i].registered = false;
        devices[i].address = 0;
        devices[i].data = 0;
    }

    initialized = true;
    bus_active = false;

    printf("[I2C] Bus initialized successfully.\n");
    printf("[I2C] SDA and SCL configured.\n");

    return true;
}

/* Register a slave device */
bool i2c_register_device(uint8_t address)
{
    if (!initialized || address < 0x08 || address > 0x77)
    {
        printf("[I2C] Invalid device address.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "I2C device registration failed: Invalid address or bus not initialized."
        );

        return false;
    }

    for (int i = 0; i < I2C_MAX_DEVICES; i++)
    {
        if (devices[i].registered &&
            devices[i].address == address)
        {
            printf("[I2C] Duplicate address detected.\n");

            fault_logger_record(
                EVENT_COMMUNICATION_ERROR,
                LOG_WARNING,
                "I2C device registration failed: Duplicate address."
            );

            return false;
        }
    }

    for (int i = 0; i < I2C_MAX_DEVICES; i++)
    {
        if (!devices[i].registered)
        {
            devices[i].address = address;
            devices[i].data = 0;
            devices[i].registered = true;

            printf("[I2C] Device registered: 0x%02X\n", address);

            return true;
        }
    }

    printf("[I2C] Device registry full.\n");

    fault_logger_record(
        EVENT_COMMUNICATION_ERROR,
        LOG_ERROR,
        "I2C device registration failed: Registry full."
    );

    return false;
}

/* Generate START condition */
bool i2c_start(void)
{
    if (!initialized || bus_active)
    {
        printf("[I2C] START condition rejected.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_WARNING,
            "I2C START condition rejected."
        );

        return false;
    }

    bus_active = true;

    printf("[I2C] START condition generated.\n");

    return true;
}

/* Find a registered device */
static I2CDevice *find_device(uint8_t address)
{
    for (int i = 0; i < I2C_MAX_DEVICES; i++)
    {
        if (devices[i].registered &&
            devices[i].address == address)
        {
            return &devices[i];
        }
    }

    return NULL;
}

/* Write data to a slave */
bool i2c_write(uint8_t address, uint8_t data)
{
    if (!bus_active)
    {
        printf("[I2C] Write failed: Bus inactive.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "I2C write failed: Bus inactive."
        );

        return false;
    }

    I2CDevice *device = find_device(address);

    if (device == NULL)
    {
        printf("[I2C] No device found at 0x%02X\n", address);

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "I2C write failed: Device not found."
        );

        return false;
    }

    device->data = data;

    printf("[I2C] Write to 0x%02X: 0x%02X\n",
           address, data);

    return true;
}

/* Read data from a slave */
bool i2c_read(uint8_t address, uint8_t *data)
{
    if (!bus_active || data == NULL)
    {
        printf("[I2C] Read failed.\n");

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "I2C read failed: Inactive bus or invalid pointer."
        );

        return false;
    }

    I2CDevice *device = find_device(address);

    if (device == NULL)
    {
        printf("[I2C] No device found at 0x%02X\n", address);

        fault_logger_record(
            EVENT_COMMUNICATION_ERROR,
            LOG_ERROR,
            "I2C read failed: Device not found."
        );

        return false;
    }

    *data = device->data;

    printf("[I2C] Read from 0x%02X: 0x%02X\n",
           address, *data);

    return true;
}

/* Generate STOP condition */
void i2c_stop(void)
{
    if (bus_active)
    {
        bus_active = false;
        printf("[I2C] STOP condition generated.\n");
    }
}

bool i2c_is_initialized(void)
{
    return initialized;
}

bool i2c_is_active(void)
{
    return bus_active;
}
