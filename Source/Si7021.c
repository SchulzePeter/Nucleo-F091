/**
  ******************************************************************************
  * @file         : Si7021C.c
  * @brief        : Implementaion code access to SparkFun Humidity and Temperature Sensor Breakout - Si7021.
  * @author       : P.Schulze
  ******************************************************************************
  */

#include "Si7021.h"


uint8_t Si7021_readHumidity(uint8_t reg){

    uint8_t data[2] = {0};
    HAL_I2C_Master_Transmit(&hi2c2, I2C_Address_Si7021, &reg, 1, Si7021_Timout);
    HAL_I2C_Master_Receive(&hi2c2, I2C_Address_Si7021, data, 2, Si7021_Timout);
    return ((125* (data[0]<<8 | data[1]))/65536)-6; // see datasheet sparkfun Si7021, Si7021-incl I2C und register.pdf (C:\Users\pitsc\OneDrive\Computer-Software-usw\Programme Treiber Datesheets)
}

uint8_t Si7021_readTemperature(uint8_t reg){
    
    uint8_t data[2] = {0};
    HAL_I2C_Master_Transmit(&hi2c2, I2C_Address_Si7021, &reg, 1, Si7021_Timout);
    HAL_I2C_Master_Receive(&hi2c2, I2C_Address_Si7021, data, 2, Si7021_Timout);
    return ((175.72* (data[0]<<8 | data[1]))/65536)-46.85; // see datasheet sparkfun Si7021, see above 

}