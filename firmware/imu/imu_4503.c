// - APPLICABLE SENSOR: Adafruit 4503 IMU 
// - Preprocessor Directives
#include "imu.h"

#define IMU_4503_WHO_AM_I_REG 0x0FU
#define IMU_4503_WHO_AM_I_VAL 0x6AU

// - Control Registers
#define IMU_4503_CTRL1_XL_REG 0x10U      // - Accelerometer
#define IMU_4503_CTRL2_G_REG  0x11U      // - Gyroscope
#define IMU_4503_CTRL3_C_REG  0x12U      // - Utility

// - Configurations
#define IMU_4503_CTRL1_XL_CFG 0x40U      // - Accelerometer
#define IMU_4503_CTRL2_G_CFG  0x40U      // - Gyroscope
#define IMU_4503_CTRL3_C_CFG  0x44U      // - Utility

static bool init_4503_flag = false; // - 4503 Sensor Initialization flag used for testing, will require seperation if two of this sensor are present
static uint32_t fake_timestamp = 0; // - Fake value for testing

// - Init function must establish the baseline connection between the IMU and the Blue Pill
bool init_4503(void){
    init_4503_flag = false; // - Just in case this is not the first boot.
    uint8_t who_am_i = 0U; // - Identifies the sensor
    uint8_t cur_cfg =  0U; // - Holds the config value while assigning it

    // - Gathering Who Am I Identifier
    if (bus_read_register(&imu_4503_bus, IMU_4503_WHO_AM_I_REG, &who_am_i, 1U) != BUS_OK){return init_4503_flag;}
    if (who_am_i != IMU_4503_WHO_AM_I_VAL){return init_4503_flag;}

    // - Configuring the polling 
    cur_cfg = IMU_4503_CTRL1_XL_CFG;
    if (bus_write_register(&imu_4503_bus, IMU_4503_CTRL1_XL_REG, &cur_cfg, 1U) != BUS_OK){return init_4503_flag;}
    
    cur_cfg = IMU_4503_CTRL2_G_CFG;
    if (bus_write_register(&imu_4503_bus, IMU_4503_CTRL2_G_REG, &cur_cfg, 1U) != BUS_OK){return init_4503_flag;}
    
    cur_cfg = IMU_4503_CTRL3_C_CFG;
    if (bus_write_register(&imu_4503_bus, IMU_4503_CTRL3_C_REG, &cur_cfg, 1U) != BUS_OK){return init_4503_flag;}

    init_4503_flag = true;
    return init_4503_flag;
}

bool read_4503(imu_data_packet* packet){
    // - Ensuring the sensor was properly initialized
    if (init_4503_flag != true || packet == NULL){return false;}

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

    packet->rot_x = rota_x;
    packet->rot_y = rota_y;
    packet->rot_z = rota_z;

    packet->timestamp = fake_timestamp;
    packet->status = sys_status;

    return true;
}