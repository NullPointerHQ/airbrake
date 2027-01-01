/* Include Guards*/
#ifndef IMU_H
#define IMU_H
// Preprocessor Directives
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

#include "../bus_io.h" // - Tells the compiler to look for the header file one folder up, ENSURE PATH IS CONSTANT
#include "stm32f1xx_hal.h"

extern sensor_bus_config_type imu_4503_bus;// - Bus config struct for IMU 4503 carried in from bus_io

typedef struct{
    uint32_t        timestamp; // - Holds the timestamp as an unsigned 32 bit integer

    // - X, Y, Z acceleration for Accelerometer
    float           accel_x;
    float           accel_y;
    float           accel_z;

    // - X, Y, Z rotation for Gyroscope
    float           rot_x;
    float           rot_y;
    float           rot_z;

    bool            status; // - System Status
} imu_data_packet; // - Struct renamed to 'imu_data_packet'

// - Initialization Function Prototype for IMUs
bool init_4503(void); 
bool init_4097(void); 

// - 'Read' Function Prototypes for IMUs
bool read_4503(imu_data_packet* packet);
bool read_4097(imu_data_packet* packet);

#endif /* IMU_H */