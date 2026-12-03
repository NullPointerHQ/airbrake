/* Include Guards*/
#ifndef BUS_IO_H
#define BUS_IO_H

// - Preprocessor Directives
#include <stdint.h>
#include <stdbool.h>

// - Sets the bus type for the snesor whether its SPI or I2C
typedef enum {       // - Enum, similar in function to a struct but behaves more like a switchboard.
    BUS_NONE = 0,
    BUS_SPI  = 1,
    BUS_I2C  = 2
}sensor_bus_type;

// - Status codes for the sensor
typedef enum {
    BUS_HARDWARE_FAILURE = 10, // - Something is physically broken
    BUS_BAD_ARGUMENT = 11,     // - Misconfiguration of the bus cnx, revise.
    BUS_POINTER_ISSUE = 12,    // - Pointer Issue
    BUS_NOT_INITIALIZED = 13,  // - NULL, Sensor is not initialized
    BUS_SUCCESS = 20            // - Great Success!
}sensor_status_type;

// - Cnx Information
typedef struct {
    uint8_t             id; // - Unique ID for sensors of the same type.
    sensor_bus_type     bus_type; // - 0 for not configured yet, 1 for SPI and 2 for I2C
    void                *bus_handle;

    // - Only one of these two is necessary, not both
    // - I2C
    uint8_t             i2c_addr;// - Adress for I2C Bus

    // - SPI
    void                *chip_sel_port;
    uint16_t             chip_sel_pin;
}sensor_bus_config_type;

sensor_status_type bus_read_register(const sensor_bus_config_type* sensor_config, uint8_t target_reg, uint8_t* data_store, uint16_t data_size);
sensor_status_type bus_write_register(const sensor_bus_config_type* sensor_config, uint8_t target_reg, const uint8_t* data_store, uint16_t data_size);
#endif /* BUS_IO_H */