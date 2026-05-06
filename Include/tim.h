/**
  ******************************************************************************
  * @file         : tim.h
  * @brief        : This file provides the configurations of the timer instances.
  * @author       : P.Schulze
  ******************************************************************************
  */


/* Define to prevent multiple integrations */
#ifndef __TIM_H
#define __TIM_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f0xx_hal.h"
#include <stdbool.h>
#include "error_handling.h"


//********** PWM Timer **************************************************

//Initializes TIM2 for PWM generation with the specified frequency.
ErrorCode_t TIM2_Init(uint32_t frequency);

// Initializes the GPIO pin used for TIM2 PWM output.
void HAL_TIM2_MspPostInit(TIM_HandleTypeDef *htim);

//Sets the PWM duty cycle for TIM2 channel 1.
void TIM2_SetDutyCycle(uint8_t dc);

//Returns the currently applied PWM duty cycle for TIM2 channel 1.
uint8_t TIM2_GetDutyCycle(void);

void TIM2_Stop(void);


//********** 25ms loop timer********************************************
extern TIM_HandleTypeDef htim3; // // Declaration only; variable is defined elsewhere

//Initializes TIM3 to generate a periodic interrupt every 25 ms.
void MX_TIM3_25ms_Init(void);


//*********** elapsed timer ms ******************************************
//Checks whether a specified time interval has elapsed.
bool elapsedTime_ms(uint32_t duration_ms);



#ifdef __cplusplus
}
#endif

#endif /*__TIM_H */

