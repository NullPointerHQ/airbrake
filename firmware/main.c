// - Preprocessor Directives
// - C Libraries
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

// - STM Drivers
#include "stm32f1xx_hal.h"

// - Custom Firmware Headers
#include "baro.h"
#include "imu.h"
#include "bus_io.h"

// - Temporary Patch Functions
void SystemClock_Config(void);
void MX_GPIO_Init(void);
void MX_SPI1_Init(void);

int main (void){

    // - IMU Data Packets and Pointers
    imu_data_packet imu_4503_packet  = {0};
    imu_data_packet *imu_4503_packet_ptr = &imu_4503_packet;

    // imu_data_packet imu_4097_packet  = {0};
    // imu_data_packet *imu_4097_packet_ptr = &imu_4097_packet;

    // - Barometer Data Packets 
    // baro_data_packet    baro_1009_packet = {0};
    // baro_data_packet *baro_1009_packet_ptr = &baro_1009_packet;

    // baro_data_packet baro_4258_packet = {0};
    // baro_data_packet *baro_4258_packet_ptr = &baro_4258_packet;

    bool op_status = false; //  - Operation status, tracks whether the operation succeded or not

    // - Initialization Block
    HAL_Init();                 // - Hardware Abstraction Layer (HAL)
    SystemClock_Config();       // - System Clock
    MX_GPIO_Init();             // - Chip-select
    MX_SPI1_Init();             // - SPI, TODO: Get SPI and Bus Handles

    op_status = init_4503();    // - Adafruit 4503 IMU
    if (op_status == false){    // - Adafruit 4503 IMU Error Catch
        printf("[ERROR] Adafruit 4503 IMU: Startup sequence failure, check bus or who_am_i functions.\n");
        while (1){
            __WFI();// - Wait for Interrupt
        }
    }
    
    // op_status = init_4097();    // -  4097 IMU
    // if (op_status == false){    // -  4097 IMU Error Catch
    //     printf("[ERROR]  4097 IMU: Startup sequence failure, check bus or who_am_i functions.\n");
    //     while (1){
    //         __WFI();// - Wait for Interrupt
    //     }
    // }

    // op_status = init_1009();    // -  1009 Barometer
    // if (op_status == false){    // -  1009 Barometer Error Catch
    //     printf("[ERROR]  1009 Barometer: Startup sequence failure, check bus or who_am_i functions.\n");
    //     while (1){
    //         __WFI();// - Wait for Interrupt
    //     }
    // }

    //     op_status = init_4258();    // -  4258 Barometer
    // if (op_status == false){    // -  4258 Barometer Error Catch
    //     printf("[ERROR]  4258 Barometer: Startup sequence failure, check bus or who_am_i functions.\n");
    //     while (1){
    //         __WFI();// - Wait for Interrupt
    //     }
    // }

    while(1){
        // - Polling the sensors

        op_status = read_4503(imu_4503_packet_ptr);// - Adafruit 4503 IMU
        printf("Adafruit 4503 | Operation Status: %d | Time: %u | Acceleration {X: %.2f | Y: %.2f | Z: %.2f} | Rotation: {X: %.2f | Y: %.2f | Z: %.2f} | Sys Status: %d\n", 
        op_status,
        imu_4503_packet.timestamp,
        imu_4503_packet.accel_x,
        imu_4503_packet.accel_y,
        imu_4503_packet.accel_z,
        imu_4503_packet.rot_x, 
        imu_4503_packet.rot_y,
        imu_4503_packet.rot_z,
        imu_4503_packet.status);
        
        // op_status = read_4097(imu_4097_packet_ptr); // - Adafruit 4097
        // printf("Adafruit 4097 | Operation Status: %d | Time: %u | Acceleration {X: %.2f | Y: %.2f | Z: %.2f} | Rotation: {X: %.2f | Y: %.2f | Z: %.2f} | Sys Status: %d\n", 
        // op_status,
        // imu_4097_packet.timestamp,imu_4097_packet.accel_x, imu_4097_packet.accel_y, imu_4097_packet.accel_z,
        // imu_4097_packet.rot_x, imu_4097_packet.rot_y, imu_4097_packet.rot_z, imu_4097_packet.status);
        
        // op_status = read_1009(baro_1009_packet_ptr);// - Embedded Adeventures MOD-1009
        // printf("Embedded Adventures MOD-1009 | Operation Status: %d | Time: %u | Pressure: %.2f | Sys Status: %d\n", 
        // op_status, baro_1009_packet.timestamp, baro_1009_packet.pres, baro_1009_packet.status);

        // op_status = read_4258(baro_4258_packet_ptr); // - Adafruit 4258
        // printf("Adafruit 4258 | Operation Status: %d | Time: %u | Pressure: %.2f | Sys Status: %d\n", 
        // op_status, baro_4258_packet.timestamp, baro_4258_packet.pres, baro_4258_packet.status);
    }
    return 1;
}