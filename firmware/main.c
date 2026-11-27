// - Preprocessor Directives
#include "baro.h"
#include "imu.h"

int main (void){
    // - Creating dummy packets and setting the values to zero across the board for each
    imu_data_packet     dummy_imu_packet  = {0};
    baro_data_packet    dummy_baro_packet = {0};

    // - Packet pointers
    imu_data_packet*    dummy_imu_packet_ptr = NULL;
    baro_data_packet*  dummy_baro_packet_ptr = NULL;

    // - Connecting the pointers to the packets
    dummy_imu_packet_ptr = &dummy_imu_packet;
    dummy_baro_packet_ptr = &dummy_baro_packet;

    bool op_status = false; //  - Operation status, tracks whether the operation succeded or not

    // - Ininitailizing the snesors
    // - IMUs
    init_4097();
    init_4503();
    // - Barometers
    init_1009();
    init_4258();

    // - Pulling Data from the sensors
    while(1){
        // - IMUs
        op_status = read_4097(dummy_imu_packet_ptr); // - Pulling the data from the sensor
        printf("Adafruit 4097 | Operation Status: %d | Time: %u | Acceleration {X: %.2f | Y: %.2f | Z: %.2f} | Rotation: {X: %.2f | Y: %.2f | Z: %.2f} | Sys Status: %d\n", 
        op_status,
        dummy_imu_packet.timestamp,
        dummy_imu_packet.accel_x,
        dummy_imu_packet.accel_y,
        dummy_imu_packet.accel_z,
        dummy_imu_packet.rot_x, 
        dummy_imu_packet.rot_y,
        dummy_imu_packet.rot_z,
        dummy_imu_packet.status);

        op_status = false; // - Resetting the operation status
        op_status = read_4503(dummy_imu_packet_ptr);
        printf("Adafruit 4503 | Operation Status: %d | Time: %u | Acceleration {X: %.2f | Y: %.2f | Z: %.2f} | Rotation: {X: %.2f | Y: %.2f | Z: %.2f} | Sys Status: %d\n", 
        op_status,
        dummy_imu_packet.timestamp,
        dummy_imu_packet.accel_x,
        dummy_imu_packet.accel_y,
        dummy_imu_packet.accel_z,
        dummy_imu_packet.rot_x, 
        dummy_imu_packet.rot_y,
        dummy_imu_packet.rot_z,
        dummy_imu_packet.status);
        
        op_status = false; // - Resetting the operation status

        // - Barometers
        op_status = read_1009(dummy_baro_packet_ptr);
        printf("Embedded Adeventures MOD-1009 | Operation Status: %d | Time: %u | Pressure: %.2f | Sys Status: %d\n", 
        op_status,
        dummy_baro_packet.timestamp,
        dummy_baro_packet.pres,
        dummy_baro_packet.status);

        op_status = false; // - Resetting the operation status

        op_status = read_4258(dummy_baro_packet_ptr);
        printf("Adafruit 4258 | Operation Status: %d | Time: %u | Pressure: %.2f | Sys Status: %d\n", 
        op_status,
        dummy_baro_packet.timestamp,
        dummy_baro_packet.pres,
        dummy_baro_packet.status);
    }
    
    return 1;
}