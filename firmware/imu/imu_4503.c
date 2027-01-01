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

// - Output Registers
#define IMU_4503_OUTX_L_XL_REG 0x28U    // - Accelerometer
#define IMU_4503_OUTX_L_G_REG 0x22U     // - Gyroscope

// - Scaling Factors
#define IMU_4503_ACCELEROMETER_UNIT_SCALE 0.000061f
#define IMU_4503_GYROSCOPIC_UNIT_SCALE    0.00875f

static bool init_4503_flag = false; // - 4503 Sensor Initialization flag used for testing, will require seperation if two of this sensor are present

// - Init function must establish the baseline connection between the IMU and the Blue Pill
bool init_4503(void){
    init_4503_flag = false; // - Just in case this is not the first boot.
    uint8_t who_am_i = 0U; // - Identifies the sensor
    uint8_t cur_cfg =  0U; // - Holds the config value while assigning it

    // - Gathering Who Am I Identifier
    if (bus_read_register(&imu_4503_bus, IMU_4503_WHO_AM_I_REG, &who_am_i, 1U) != BUS_SUCCESS){return init_4503_flag;}
    if (who_am_i != IMU_4503_WHO_AM_I_VAL){return init_4503_flag;}

    // - Configuring the polling 
    cur_cfg = IMU_4503_CTRL1_XL_CFG;
    if (bus_write_register(&imu_4503_bus, IMU_4503_CTRL1_XL_REG, &cur_cfg, 1U) != BUS_SUCCESS){return init_4503_flag;}
    
    cur_cfg = IMU_4503_CTRL2_G_CFG;
    if (bus_write_register(&imu_4503_bus, IMU_4503_CTRL2_G_REG, &cur_cfg, 1U) != BUS_SUCCESS){return init_4503_flag;}
    
    cur_cfg = IMU_4503_CTRL3_C_CFG;
    if (bus_write_register(&imu_4503_bus, IMU_4503_CTRL3_C_REG, &cur_cfg, 1U) != BUS_SUCCESS){return init_4503_flag;}

    init_4503_flag = true;
    return init_4503_flag;
}

bool read_4503(imu_data_packet* packet){
    // - Ensuring the sensor was properly initialized
    if (init_4503_flag != true || packet == NULL){return false;}

    // - Arrays to hold the raw telemetry
    uint8_t raw_accelerometer_data[6] = {0};
    uint8_t raw_gyroscopic_data[6] = {0};

    // - Gathering the raw telemetry
    if (bus_read_register(&imu_4503_bus, IMU_4503_OUTX_L_XL_REG, raw_accelerometer_data, sizeof(raw_accelerometer_data)) != BUS_SUCCESS || bus_read_register(&imu_4503_bus, IMU_4503_OUTX_L_G_REG, raw_gyroscopic_data, sizeof(raw_gyroscopic_data)) != BUS_SUCCESS){
        packet->status = false;
        return false;
     }

    // - Splitting the raw accelerometer and gyroscope data into (X,Y,Z)
    int16_t acceleration_x = (int16_t)(((uint16_t)raw_accelerometer_data[1] << 8) | raw_accelerometer_data[0]);
    int16_t acceleration_y = (int16_t)(((uint16_t)raw_accelerometer_data[3] << 8) | raw_accelerometer_data[2]);
    int16_t acceleration_z = (int16_t)(((uint16_t)raw_accelerometer_data[5] << 8) | raw_accelerometer_data[4]);

    int16_t rotation_x = (int16_t)(((uint16_t)raw_gyroscopic_data[1] << 8) | raw_gyroscopic_data[0]);
    int16_t rotation_y = (int16_t)(((uint16_t)raw_gyroscopic_data[3] << 8) | raw_gyroscopic_data[2]);
    int16_t rotation_z = (int16_t)(((uint16_t)raw_gyroscopic_data[5] << 8) | raw_gyroscopic_data[4]);

    // - Filling in the packet fields 
    packet->accel_x = (acceleration_x * IMU_4503_ACCELEROMETER_UNIT_SCALE);
    packet->accel_y = (acceleration_y * IMU_4503_ACCELEROMETER_UNIT_SCALE);
    packet->accel_z = (acceleration_z * IMU_4503_ACCELEROMETER_UNIT_SCALE);

    packet->rot_x = (rotation_x * IMU_4503_GYROSCOPIC_UNIT_SCALE);
    packet->rot_y = (rotation_y * IMU_4503_GYROSCOPIC_UNIT_SCALE);
    packet->rot_z = (rotation_z * IMU_4503_GYROSCOPIC_UNIT_SCALE);

    packet->timestamp = HAL_GetTick(); // - Gathering the timestamp.
    packet->status = true;

    return true;
}