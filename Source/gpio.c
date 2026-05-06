/**
  ******************************************************************************
  * @file         : gpio.c
  * @brief        : Implementation of code for the configuration of all 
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

#include "main.h"
#include "gpio.h"


/**
 * @brief  Initializes all configured GPIO pins of the application.
 *
 * @note   The HAL API does not return status information for GPIO setup.
 *         Therefore, this function performs explicit checks such as verifying
 *         that the GPIOA clock is enabled. Additional validation steps may be
 *         added as needed.
 *
 * @retval ERR_OK          GPIO initialization completed successfully.
 * @retval ERR_GPIO_INIT   A GPIO‑related initialization error occurred
 */
ErrorCode_t MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(PORT_OnBoardLEDGreen, PIN_OnBoardLEDGreen, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(PORT_SteckboardGreenLED, PIN_SteckboardGreenLED, GPIO_PIN_RESET);

  /*Configure GPIO pin : OnBoard blue button */
  GPIO_InitStruct.Pin = PIN_OnBoardBlueButton;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(PORT_OnBoardBlueButton, &GPIO_InitStruct);

  /*Configure GPIO pin : PA3 */
  GPIO_InitStruct.Pin = PIN_SteckboardButton;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(PORT_SteckboardButton, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = PIN_OnBoardLEDGreen;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(PORT_OnBoardLEDGreen, &GPIO_InitStruct);

  /*Configure GPIO pins : PA9 and PA10 */
  GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF1_USART1;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = PIN_SteckboardGreenLED;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(PORT_SteckboardGreenLED, &GPIO_InitStruct);

  /* Verify that the GPIOA peripheral clock is enabled; return an error if not */
  /* HAL cannot report errors here; any failure must be checked manually (check clock, register or pin state) */
  if (!__HAL_RCC_GPIOA_IS_CLK_ENABLED())
        return ERR_GPIO_INIT;

  return ERR_OK;
}

/**
 * @brief  Sets the output state of a configured GPIO pin.
 *
 * This function writes the specified logic level to one of the supported
 * application-defined GPIO output pins. The pin is selected via the
 * gpin_outputs_t enumeration, and the desired state is written using the
 * HAL GPIO API. Pins not explicitly handled in the switch statement are
 * ignored.
 *
 * @param  pin    The application-defined output pin to modify.
 * @param  state  The desired logic level (true = set/high, false = reset/low).
 *
 */
void GPIO_setPin(gpin_outputs_t pin, bool state) {
  
  switch (pin) {
    case t_PIN_SteckboardGreenLED:
      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, state);
      break;
    case t_PIN_OnBoardLEDGreen:
      HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, state);
      break;
    default:
      //printf("Pin(%d) not configurated", pin);
      break;
  }
}

