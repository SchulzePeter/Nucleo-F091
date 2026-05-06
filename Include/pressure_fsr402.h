/**
  *****************************************************************************************
  * File Name          : pressure_fsr402.h
  * Description        : This file provides code access to Round Force Sensor FSR402 V1.0.
  *****************************************************************************************
  * @attention
  *
  *
  *
  */

    /* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FSR402_H
#define __FSR402_H
#ifdef __cplusplus
 extern "C" {
#endif

#include "main.h"
#include "error_handling.h"

//Reads the raw ADC value of the FSR402 sensor
ErrorCode_t FSR402_ReadRaw(uint16_t *rawValue);

// Converts the raw ADC value of the FSR402 sensor into a voltage.
float FSR402_ReadVoltage(void);



#ifdef __cplusplus
}
#endif
#endif /*__ FSR402_H */