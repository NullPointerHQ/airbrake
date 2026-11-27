/* Include Guards*/
#ifndef BARO_H
#define BARO_H
// Preprocessor Directives
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct{
    uint32_t        timestamp; // - Holds the timestamp as an unsigned 32 bit integer
    float           pres;
    bool            status; // - System Status
} baro_data_packet; // - Struct renamed to 'baro_data_packet'

// - Initialization Function Prototype for Barometers
bool init_4258(void); 
bool init_1009(void); 

// - 'Read' Function Prototypes for Barometers
bool read_4258(baro_data_packet* packet);
bool read_1009(baro_data_packet* packet);

#endif /* BARO_H */