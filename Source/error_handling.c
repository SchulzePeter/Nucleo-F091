/**
  ******************************************************************************
  * @file           : error_handling.c
  * @brief          : Implementation of the application's error handling.
  * @author         : P.Schulze
  ******************************************************************************
  */

#include "error_handling.h"
#include "usart.h"


/**
  * @brief  This function is executed in case of error occurrence.
  * @param  error code
  * @retval None
  */
void Error_Handler(ErrorCode_t err)
{
    switch (err)
    {
        case ERR_OK:
            return;

        case ERR_HAL_INIT:
            UART_Transmit("Error: ERR_HAL_INIT\n");
            break;

        case ERR_GPIO_INIT:
            UART_Transmit("Error: ERR_GPIO_INIT\n");
            break;

        case ERR_I2C_INIT:
            UART_Transmit("Error: ERR_I2C_INIT\n");
            break;

        case ERR_ADC_CAL:
            UART_Transmit("Error: ERR_ADC_CAL\n");
            break;

        case ERR_ADC_NOT_READY:
            UART_Transmit("Error: ERR_ADC_NOT_READY\n");
            break;

        case ERR_ADC_OUT_OF_RANGE:
            UART_Transmit("Error: ERR_ADC_OUT_OF_RANG\n");
            break;

        case ERR_USART_INIT:
            UART_Transmit("Error: ERR_USART_INIT\n");
            break;

        case ERR_TIM2_PWM_INIT:
            UART_Transmit("Error: ERR_TIM2_PWM_INIT\n");
            break;

        case ERR_TIM2_PWM_CHANNEL:
            UART_Transmit("Error: ERR_TIM2_PWM_CHANNEL\n");
            break;

        case ERR_SENSOR_DISCONNECTED:
            UART_Transmit("Error: ERR_SENSOR_DISCONNECTED\n");
            break;

        case ERR_UNKNOWN:
            UART_Transmit("Error: ERR_UNKNOWN\n");
            break;
        
        default:
            //UART_Transmit("Error: xxxx\n");
            break;
    }

}
