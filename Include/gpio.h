/**
  ******************************************************************************
  * @file         : gpio.h
  * @brief        : This file provides code for the configuration of all 
  *                 used GPIO pins.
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
#ifndef __GPIO_H
#define __GPIO_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
 extern "C" {
#endif


#include <stdbool.h>
#include "error_handling.h"


#define PIN_OnBoardBlueButton GPIO_PIN_13 // start read si7021
#define PORT_OnBoardBlueButton GPIOC      // start read si7021  

#define PIN_SteckboardButton GPIO_PIN_10 // increase the DutyCycle
#define PORT_SteckboardButton GPIOA      // increase the DutyCycle

#define PIN_OnBoardLEDGreen GPIO_PIN_5  // signal si7021 reading 
#define PORT_OnBoardLEDGreen GPIOA      // signal si7021 reading

#define PIN_USART3_TX GPIO_PIN_4 // TX line 
#define PORT_USART3_TX GPIOC     // TX line

#define PIN_USART3_RX GPIO_PIN_5 // RX line 
#define PORT_USART3_RX GPIOC     // RX line

#define PIN_SteckboardGreenLED GPIO_PIN_4 // green LED SteckBoard
#define PORT_SteckboardGreenLED GPIOB     // green LED SteckBoard

/**
 * @brief  Defines symbolic names for application-specific GPIO output pins.
 */
typedef enum {
    t_PIN_SteckboardGreenLED,   /**< Green LED on the breadboard */
    t_PIN_OnBoardLEDGreen,      /**< Green LED on the MCU board */
} gpin_outputs_t;


//Initializes all configured GPIO pins of the application.
ErrorCode_t MX_GPIO_Init(void);

//Sets the output state of a configured GPIO pin.
void GPIO_setPin(gpin_outputs_t pin, bool state);


#ifdef __cplusplus
}
#endif

#endif /*__GPIO_H */


