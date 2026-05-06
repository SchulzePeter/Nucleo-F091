/**
  ******************************************************************************
  * @file           : i2c.c
  * @brief          : Implementaion of the code for the configuration
  *                   of the I2C instances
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
#include "i2c.h"


I2C_HandleTypeDef hi2c2;
static uint8_t ReceiveBuffer[10] = {0x00};

/* I2C2 init function */
/**
 * @brief  Initializes the I2C2 peripheral with predefined configuration settings.
 *
 * This function configures the I2C2 peripheral, including timing, addressing mode,
 * general call behavior, and stretch mode. After setting the initialization
 * parameters, the HAL I2C driver is invoked to apply the configuration.
 *
 * Additionally, the analogue and digital filters are configured to ensure stable
 * I2C communication. Any failure during initialization results in an appropriate
 * application-level error code being returned.
 *
 * @note   The function returns an ErrorCode_t value instead of HAL status codes
 *         to provide a unified error-handling interface for the application.
 *
 * @retval ERR_OK         I2C2 was successfully initialized.
 * @retval ERR_I2C_INIT   HAL_I2C_Init() failed, indicating a configuration or hardware issue.
 */
ErrorCode_t MX_I2C2_Init(void)
{

  hi2c2.Instance = I2C2;
  hi2c2.Init.Timing = 0x20303E5D;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    return ERR_I2C_INIT;
  }
  /** Configure Analogue filter 
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c2, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    //Error_Handler(0);
  }
  /** Configure Digital filter 
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c2, 0) != HAL_OK)
  {
    //Error_Handler(0);
  }

  //HAL_I2C_Master_Receive_IT(&hi2c2, I2C_Address_Si7021, ReceiveBuffer,2); //starts I2C‑Readprocess in Interrupt‑Modus, not blocking

  return ERR_OK;

}

/**
 * @brief  Initializes the low-level hardware resources for the I2C2 peripheral.
 *
 * This MCU Support Package (MSP) function is automatically called by the HAL
 * during HAL_I2C_Init(). It configures all hardware resources required for
 * I2C2 operation, including GPIO pins, peripheral clocks, and (optionally)
 * interrupt settings.
 *
 * For I2C2, the following resources are configured:
 * - GPIOB clock enable
 * - PB10 as I2C2_SCL (AF1, open-drain, pull-up)
 * - PB11 as I2C2_SDA (AF1, open-drain, pull-up)
 * - I2C2 peripheral clock enable
 *
 * @param  i2cHandle  Pointer to the I2C handle structure for which the MSP
 *                    initialization should be performed. Only I2C2 is handled.
 *
 * @note   NVIC interrupt configuration is present but disabled. It can be
 *         enabled if interrupt-driven I2C communication is required.
 */
void HAL_I2C_MspInit(I2C_HandleTypeDef* i2cHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(i2cHandle->Instance==I2C2)
  {
  
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**I2C2 GPIO Configuration    
    PB10     ------> I2C2_SCL
    PB11     ------> I2C2_SDA 
    */
    GPIO_InitStruct.Pin = GPIO_PIN_10|GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_I2C2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* I2C2 clock enable */
    __HAL_RCC_I2C2_CLK_ENABLE();

    /* I2C2 interrupt Init */
    //HAL_NVIC_SetPriority(I2C2_IRQn, 0, 0);
    //HAL_NVIC_EnableIRQ(I2C2_IRQn);
  }
}

/**
 * @brief  De-initializes the low-level hardware resources for the I2C2 peripheral.
 *
 * This MCU Support Package (MSP) function is automatically called by the HAL
 * when HAL_I2C_DeInit() is executed. It reverses all hardware configurations
 * performed during HAL_I2C_MspInit(), ensuring that the I2C2 peripheral and its
 * associated GPIO pins are safely returned to their default state.
 *
 * For I2C2, the following resources are de-initialized:
 * - I2C2 peripheral clock is disabled
 * - PB10 (I2C2_SCL) and PB11 (I2C2_SDA) GPIO pins are de-initialized
 * - I2C2 interrupt is disabled
 *
 * @param  i2cHandle  Pointer to the I2C handle structure for which the MSP
 *                    de-initialization should be performed. Only I2C2 is handled.
 */
void HAL_I2C_MspDeInit(I2C_HandleTypeDef* i2cHandle)
{

  if(i2cHandle->Instance==I2C2)
  {

    /* Peripheral clock disable */
    __HAL_RCC_I2C2_CLK_DISABLE();
  
    /**I2C2 GPIO Configuration    
    PB10     ------> I2C2_SCL
    PB11     ------> I2C2_SDA 
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_10|GPIO_PIN_11);

    /* I2C2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(I2C2_IRQn);

  }
} 


