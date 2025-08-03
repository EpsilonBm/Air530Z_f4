#include "Air530z.h"

Air530zState_t Air530zState;
Air530zRawData_t Air530zRawData;
Air530zData_t Air530zData;

/**
  * @brief  The init of the sensor
  */
void Air530z_Init() {
    // Set command "PCAS03", which select specific lines back
    // command format : $PCAS03,nGGA,nGLL,nGSA,nGSV,nRMC,nVTG,nZDA,nANT,nDHV,nLPS,res1,res2, nUTC, nGST, res3, res4, res5, nTIM * CS<CR><LF>
    char cmdraw[] ="PCAS03,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0";
    char cs = 0;
    for (unsigned int i = 0;i < strlen(cmdraw);i++) {
        cs ^= cmdraw[i];
    }
    char cmd[strlen(cmdraw) + 6];
    sprintf(cmd, "$%s*%02X\r\n", cmdraw, cs);
    // Send command

    //HAL_UART_Transmit_IT(&huart1, (uint8_t *)cmd, strlen(cmd));
    //HAL_UART_Transmit_DMA(&huart2, (uint8_t *)cmd, strlen(cmd));
    HAL_UART_Transmit(&huart2, (uint8_t *)cmd, strlen(cmd), HAL_MAX_DELAY);

    // Set state
    Air530zState = DataReceive;
}

/**
  * @brief  The simple process of the raw data from the sensor
  */
void Air530z_Process(uint8_t * RxData, uint16_t RxLen) {
    // GGA format : $-GGA,UTCtime,lat,uLat,lon,uLon,FS,numSv,HDOP,msl,uMsl,sep,uSep,diffAge, diffSta * CS<CR><LF>
    // GGA example : $GNGGA,051243.000,3943.53613,N,11610.12052,E,1,21,1.3,44.4,M,-10.5,M,,*53
    // $GNGGA,115256.000,,,,,0,00,5.9,,,,,,*40
    // Split the data by getting the index of ','
    //  ,44.4,
    //  123456
    //   0123
    int index[17] = {0};
    int j = 1;
    for (int i = 0;i < RxLen;i++) {
        if (RxData[i] == ',') {
            index[j] = i;
            j++;
        }
    }
    if (strlen(RxData) < 65) {
        HAL_UART_Transmit_DMA(&huart1, "NO DATA\r\n", 9);
        // Set the state
        Air530zState = DataReceive;
        return;
    }
    // Get the height
    // 2 for the decimal(and the dot), 4 for the integer
    char height[6] = {0};
    //memcpy(height, RxData + index[9] + 1, index[10] - index[9] - 1);
    for (int i = 0;i < index[10] - index[9] - 1;i++) {
        height[i] = RxData[index[9] + 1 + i];
    }
    height[index[10] - index[9] - 1] = '\n';
    strcpy(Air530zRawData.height, height);

    // Send the data
    Air530z_Send_Data();

    // Set the state
    Air530zState = DataReceive;

    //-----------------------------
    // Test
    //HAL_UART_Transmit(&huart1, (uint8_t *)RxData, RxLen, HAL_MAX_DELAY);
}

/**
  * @brief  Send the data to the computer
  */
void Air530z_Send_Data() {
    //-----------------------------
    // Test
    // Height:
    HAL_UART_Transmit_DMA(&huart1, (uint8_t *)Air530zRawData.height, strlen(Air530zRawData.height));
}

/**
  * @brief  Set the ODR of the sensor
  * @param  ODR the ODR to set, Hz is the face and the period is the underlying.
  */
void Air530z_Set_ODR(Air530zODR_t ODR) {
    char cmdraw[18];
    sprintf(cmdraw, "PCAS02,%d", (int)ODR);
    char cs = 0;
    for (unsigned int i = 0;i < strlen(cmdraw);i++) {
        cs ^= cmdraw[i];
    }
    char cmd[strlen(cmdraw) + 6];
    sprintf(cmd, "$%s*%02X\r\n", cmdraw, cs);
    HAL_UART_Transmit(&huart2, (uint8_t *)cmd, strlen(cmd), HAL_MAX_DELAY);
}