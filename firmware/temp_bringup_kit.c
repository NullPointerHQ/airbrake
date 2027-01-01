#ifndef TEMP_BRINGUP_KIT_SYSTEM_CORE_CLOCK
#define TEMP_BRINGUP_KIT_SYSTEM_CORE_CLOCK

uint32_t SystemCoreClock =  72000000U;

#endif

// - IMU 4503
#include "imu.h"
sensor_bus_config_type imu_4503_bus = { // - IMU 4503 Bus Config
    .id = 1, // - DO NOT REUSE THIS ID
    .bus_type = 1,// - 1 for SPI
    .bus_handle = NULL,
    .chip_sel_port = NULL,
    .chip_sel_pin = 0,
};

// - STM32 HAL Functions
#include "stm32f1xx_hal.h"
SPI_HandleTypeDef hspi1;

void SystemClock_Config(void){}
void MX_GPIO_Init(void){}
void MX_SPI1_Init(void){}

