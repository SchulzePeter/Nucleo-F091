/**
  ******************************************************************************
  * @file           : error_handling.h
  * @brief          : This file provides the error handling of the application.
  * @author         : P.Schulze
  ******************************************************************************
  */

/* Define to prevent multiple integrations */
#ifndef __ERROR_HANDLING_H
#define __ERROR_HANDLING_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
 extern "C" {
#endif


/**
 * @brief  Application-wide error code enumeration.
 *
 * This enumeration defines all error codes used throughout the application
 * to provide a unified and hardware-independent error-handling mechanism.
 * Each value represents a specific failure condition that may occur during
 * peripheral initialization, sensor communication, or parameter validation.
 *
 * The codes are returned by initialization functions, peripheral drivers,
 * and application logic to indicate success or the type of failure that
 * occurred.
 */
typedef enum
{
    ERR_OK = 0,                //  0, No error, operation completed successfully 
    ERR_HAL_INIT,              //  1, HAL initialization failed 
    ERR_GPIO_INIT,             //  2, GPIO initialization failed 
    ERR_I2C_INIT,              //  3, I2C peripheral initialization failed 
    ERR_ADC_CAL,               //  4, ADC calibration did not complete in time 
    ERR_ADC_NOT_READY,         //  5, ADC did not reach ready state 
    ERR_ADC_OUT_OF_RANGE,      //  6, ADC row value out of range
    ERR_USART_INIT,            //  7, USART initialization failed 
    ERR_TIM2_PWM_INIT,         //  8, Tim2 PWM initialization failed 
    ERR_TIM2_PWM_CHANNEL,      //  9, Tim2 PWM Channel initialization failed 
    ERR_SENSOR_DISCONNECTED,   // 10, Sensor did not respond or returned invalid data 
    ERR_INVALID_PARAMETER,     // 11, Function received an invalid argument 
    ERR_UNKNOWN                // 12, Undefined or unexpected error condition 
} ErrorCode_t;


// This function is executed in case of error occurrence.
void Error_Handler(ErrorCode_t err);



#ifdef __cplusplus
}
#endif

#endif /* __ERROR_HANDLING_H */