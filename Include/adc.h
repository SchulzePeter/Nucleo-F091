/**
  ******************************************************************************
  * @file         : adc.h
  * @brief        : This file provides the code access adc.
  * @author       : P.Schulze
  ******************************************************************************
  */

/* Define to prevent multiple integrations */
#ifndef __ADC_H
#define __ADC_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "error_handling.h"

// Initializes the ADC peripheral and configures the required GPIO and ADC settings.
ErrorCode_t ADC_Init(void);

// Performs a single ADC conversion and returns the raw result.
uint16_t ADC_Read(void);

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H */