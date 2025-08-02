#ifndef AIR530Z_H
#define AIR530Z_H

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "usart.h"
#define RxLength 100

typedef enum {
    DataProcess, DataReceive
}Air530zStateTypeDef;

typedef struct {
    char height[6];
    char lat[11];
    char lon[11];

}Air530zRawData;

typedef struct {
    int height;
    double lat;
    float lon;
}Air530zData;

extern Air530zStateTypeDef Air530zState;

void Air530z_Init();
void Air530z_Process(uint8_t *, uint16_t);

#endif //AIR530Z_H
