// - Preprocessor Directives
#include "bus_io.h"
#include "stm32f1xx_hal.h"
#include <stddef.h>

// - Helper Function ensures the sensor is properly configured
static sensor_status_type sensor_config_checker (const sensor_bus_config_type* sensor_config, const void* data_store, const uint16_t data_size){
    
    // - Checking for NULL pointer or packet
    if ( (sensor_config == NULL) || (data_store == NULL) ){
        return BUS_POINTER_ISSUE;
    }

    if (data_size == 0U){
        return BUS_BAD_ARGUMENT;
    }
    
    if (sensor_config->bus_handle == NULL){
        return BUS_NOT_INITIALIZED;
    }

    // - Checking if the sensor's bus type was assigned
    if (sensor_config->bus_type != BUS_SPI && sensor_config->bus_type != BUS_I2C){
        return BUS_BAD_ARGUMENT;
    }

    else{
        return BUS_SUCCESS;
    }
}

sensor_status_type bus_read_register(const sensor_bus_config_type* sensor_config, 
                                    uint8_t target_reg, uint8_t* data_store, uint16_t data_size){
    
    // - Checking if the sensor is configured correctly
    sensor_status = sensor_config_checker(sensor_config, data_store, data_size);
    if (sensor_status != BUS_SUCCESS){
        return sensor_status;
    }

    target_bus = sensor_config-> bus_type;

    if (target_bus == BUS_I2C){
        I2C_HandleTypeDef* hi2x = (I2C_HandleTypeDef*)sensor_config->bus_handle; // - Grabs the I2C sensor handle
        uint16_t shifted_addr = (uint16_t)(sensor_config->i2c_addr << 1); // - Shifting the orignal address by 1 bit to the left to account for the Read/Write bit

        // - Calling the HAL read function and getting the outcome
        HAL_StatusTypeDef hal_status =  HAL_I2C_Mem_Read(hi2x, shifted_addr, (uint16_t)target_reg, I2C_MEMADD_SIZE_8BIT, data_store, data_size, 100U);

        if (hal_status != HAL_OK){
            return BUS_HARDWARE_FAILURE;
        }
        else{
            return BUS_SUCCESS;
        }
    }
}

sensor_status_type bus_write_register(const sensor_bus_config_type* sensor_config,
                                      uint8_t target_reg, uint8_t* data_store, uint16_t data_size){
    
    // - Checking if the sensor is configured correctly
    sensor_status = sensor_config_checker(sensor_config, data_store, data_size);
    if (sensor_status != BUS_SUCCESS){
        return sensor_status;
    }

    target_bus = sensor_config->bus_type;

    if (target_bus == BUS_I2C){
        I2C_HandleTypeDef* hi2x = (I2C_HandleTypeDef*)sensor_config->bus_handle; // - Grabs the I2C sensor handle
        uint16_t shifted_addr = (uint16_t)(sensor_config->i2c_addr << 1); // - Shifting the orignal address by 1 bit to the left to account for the Read/Write bit

        // - Calling the HAL write function and getting the outcome
        HAL_StatusTypeDef hal_status =  HAL_I2C_Mem_Write(hi2x, shifted_addr, (uint16_t)target_reg, I2C_MEMADD_SIZE_8BIT, data_store, data_size, 100U);

        if (hal_status != HAL_OK){
            return BUS_HARDWARE_FAILURE;
        }
        else{
            return BUS_SUCCESS;
        }
    }
}