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

typedef enum {
    BUS_HARDWARE_FAILURE = 10, // - Something is physically broken
    BUS_BAD_ARGUMENT = 11,     // - Misconfiguration of the bus cnx, revise.
    BUS_POINTER_ISSUE = 12,    // - Pointer Issue
    BUS_NOT_INITIALIZED = 13,  // - NULL, Sensor is not initialized
    BUS_SUCCESS = 20            // - Great Success!
}sensor_status_type;

#endif /* BUS_IO_H */