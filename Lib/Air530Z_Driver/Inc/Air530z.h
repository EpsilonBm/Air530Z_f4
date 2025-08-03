#ifndef AIR530Z_H
#define AIR530Z_H

//------------------------
// Includes
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "usart.h"
//------------------------

//------------------------
// Defines
#define RxLength 100
//------------------------

//------------------------
// Typedefs
typedef enum {
    DataProcess, DataReceive
}Air530zState_t;

typedef enum {
    _1Hz = 1000, _2Hz = 500, _4Hz = 250, _5Hz = 200, _10Hz = 100
}Air530zODR_t;

typedef struct {
    char height[6];
    char lat[11];
    char lon[11];
}Air530zRawData_t;

typedef struct {
    int height;
    double lat;
    float lon;
}Air530zData_t;
//------------------------

//------------------------
// Declarations
// > Variables
extern Air530zState_t Air530zState;
extern Air530zRawData_t Air530zRawData;
extern Air530zData_t Air530zData;

// > Functions
void Air530z_Init();
void Air530z_Process(uint8_t *, uint16_t);
void Air530z_Send_Data();
void Air530z_Set_ODR(Air530zODR_t);
//------------------------

#endif //AIR530Z_H
