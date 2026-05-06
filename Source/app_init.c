/**
  ******************************************************************************
  * @file         : app_init.c
  * @brief        : Implementation of the application's initialisation.
  * @author       : P.Schulze
  ******************************************************************************
  */

#include <stdbool.h>

#include "main.h"
#include "app_init.h"
#include "usart.h"
#include "gpio.h"
#include "i2c.h"
#include "tim.h"
#include "adc.h"
#include "config.h"



/**
 * @brief   Initializes the entire application.
 *
 * Performs all required initialization steps to bring the system into
 * an operational state. This includes:
 * - HAL core initialization (Flash interface, SysTick, internal HAL states)
 * - Initialization of all configured peripherals (GPIO, I2C, ADC, UART, Timers)
 * - Setting default PWM duty cycle
 * - Sending an initialization confirmation via UART
 *
 * @note    This function should be called once during system startup.
 *
 * @return  true if the application was successfully initialized.
 */
ErrorCode_t App_Init(void)
{

  ErrorCode_t err = ERR_OK;

   /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  if(HAL_Init() != HAL_OK)
    return ERR_HAL_INIT; 

  /***************** Initialize all configured peripherals *********************/
  /*Configure GPIOs*/
  if(MX_GPIO_Init() != ERR_OK)
    return ERR_GPIO_INIT;

  /* Initialize and Configure I2C */
  if(MX_I2C2_Init() != ERR_OK)
    return ERR_I2C_INIT;

  /* Initialize and Configure ADC */
  err = ADC_Init(); // ADC_Init can return different error codes
  if(err != ERR_OK)
    return err;

  /* Initialize and Configure ADC */
  if(MX_USART3_UART_Init() != ERR_OK)
    return ERR_USART_INIT;

  //Initializes and Configure TIM2 for PWM generation with the specified frequency.
  err = TIM2_Init(PWM_FREQUENCY); // TIM2_Init can return different error code
  if(err != ERR_OK)
    return err; 
  
  MX_TIM3_25ms_Init();

  GPIO_setPin(t_PIN_OnBoardLEDGreen, true);
  GPIO_setPin(t_PIN_SteckboardGreenLED, false);

  // set duty to default and send it via UART
  TIM2_SetDutyCycle(PWM_DUTY_MIN);
  UART_TransmitMessageAndValue("DC:", TIM2_GetDutyCycle());
  UART_TransmitMessageAndValue("SysClock [kHz]:", HAL_RCC_GetSysClockFreq() / 1000); // expected value 48000kHz

  //check ADC_TIMEOUT 
  UART_TransmitMessageAndValue("ADCRDY",ADC1->ISR & ADC_ISR_ADRDY);
  uint32_t start = 0; 
  uint32_t temp = 0;
  temp = ADC_TIMEOUT;
  start = HAL_GetTick();
  while ((ADC1->ISR & ADC_ISR_ADRDY) && --temp);
  UART_TransmitMessageAndValue("ADC_TIMEOUT: [ms]",(uint16_t)  HAL_GetTick() - start);  // cast uint32 to uint16

  UART_Transmit("App Init Successful\r");

  return ERR_OK;
}

