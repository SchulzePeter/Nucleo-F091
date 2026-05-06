/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : This file provides the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */


/* Define to prevent multiple integrations */
#ifndef __MAIN_H
#define __MAIN_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
extern "C" {
#endif


#include "stm32f0xx_hal.h"


extern UART_HandleTypeDef huart3;

typedef enum {
    APP_INIT = 0x00,
    APP_LOOP,
    APP_ERROR,
    APP_DEINT
} application_t;



#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

