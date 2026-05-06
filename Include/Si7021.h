/**
  ******************************************************************************
  * @file         : Si7021C.h
  * @brief        : This file provides code access to SparkFun Humidity and Temperature Sensor Breakout - Si7021.
  * @author       : P.Schulze
  ******************************************************************************
  */


/* Define to prevent multiple integrations */
#ifndef __SI7021_H
#define __SI7021_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
 extern "C" {
#endif


#include <stdbool.h>
#include "main.h"

/* Extern reference to the I2C2 handle. The actual variable is defined in i2c.c and made accessible here for use in other modules. */
extern I2C_HandleTypeDef hi2c2;

#define Si7021_Timout 100

#define I2C_Address_Si7021 0x40 << 1 // 

//register values
#define Si7021_HumReg 0xE5 //Measure Relative Humidity, Hold Master Mode
#define Si7021_TempReg 0xE0 //Read Temperature Value from Previous RH Measurement 


uint8_t Si7021_readHumidity(uint8_t reg);
uint8_t Si7021_readTemperature(uint8_t reg);



#ifdef __cplusplus
}
#endif

#endif /*__ SI7021_H */