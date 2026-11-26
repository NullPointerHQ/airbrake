// - APPLICABLE SENSOR: IMU 
// - Preprocessor Directives
#include "imu.h"
#include <stddef.h>
#include <stdint.h>

// - Need only for RNG, will delete or disable after testing phase
#include <stdlib.h>
#include <time.h>


static bool init_4503_flag = false; // - 4503 Sensor Initialization flag used for testing, will require seperation if two of this sensor are present
static uint32_t fake_timestamp = 0; // - Fake value for testing

// - Init function must establish the baseline connection between the IMU and the Blue Pill
bool init_4503(void){
    init_4503_flag = true;
    srand(42); // - Scrap if no longer testing
    return init_4503_flag;
}

bool read_4503(imu_data_packet* packet){
    // - Ensuring the sensor was properly initialized
    if (init_4503_flag != true || packet == NULL){
        return false;// - Indicates Failure
    }

    // - Fake values for testing purposes
    fake_timestamp = fake_timestamp + 100;
    
    // - X, Y, Z acceleration for Accelerometer
    float accell_x = ((float)rand() / RAND_MAX);
    float accell_y = ((float)rand() / RAND_MAX);
    float accell_z = ((float)rand() / RAND_MAX);

    // - X, Y, Z rotation for Gyroscope
    float rota_x = ((float)rand() / RAND_MAX);
    float rota_y = ((float)rand() / RAND_MAX);
    float rota_z = ((float)rand() / RAND_MAX);

    bool sys_status = 1; // - System Status

    packet->accel_x = accell_x;
    packet->accel_y = accell_y;
    packet->accel_z = accell_z;

    packet->rota_x = rota_x;
    packet->rota_y = rota_y;
    packet->rota_z = rota_z;

    packet->timestamp = fake_timestamp;
    packet->status = sys_status;

    return true;
}