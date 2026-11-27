// - APPLICABLE SENSOR: Adafruit 1009 Barometer
// - Preprocessor Directives
#include "baro.h"

// - Need only for RNG, will delete or disable after testing phase
#include <stdlib.h>
#include <time.h>


static bool init_1009_flag = false; // - 1009 Sensor Initialization flag used for testing, will require seperation if two of this sensor are present
static uint32_t fake_timestamp = 0; // - Fake value for testing

// - Init function must establish the baseline connection between the Barometer and the Blue Pill
bool init_1009(void){
    init_1009_flag = true;
    srand(42); // - Scrap if no longer testing
    return init_1009_flag;
}

bool read_1009(baro_data_packet* packet){
    // - Ensuring the sensor was properly initialized
    if (init_1009_flag != true || packet == NULL){
        return false;// - Indicates Failure
    }

    // - Fake values for testing purposes
    fake_timestamp = fake_timestamp + 100;
    
    // - Pressure
    float fake_pres = ((float)rand() / RAND_MAX);
    
    bool sys_status = 1; // - System Status

    packet->pres = fake_pres;
    
    packet->timestamp = fake_timestamp;
    packet->status = sys_status;

    return true;
}