/**
  ******************************************************************************
  * @file         : usart.h
  * @brief        : This file provides the configurations of the USART instances.
  * @author       : P.Schulze
  ******************************************************************************
  */


/* Define to prevent multiple integrations */
#ifndef __USART_H
#define __USART_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
 extern "C" {
#endif

#include "stdint.h"
#include "stm32f0xx_hal.h"
#include "error_handling.h"

extern UART_HandleTypeDef huart3;

// Initializes the USART3 peripheral with predefined UART settings.
ErrorCode_t MX_USART3_UART_Init(void);

// Transmits a null‑terminated string over USART3.
void UART_Transmit(char message[]);

//Transmits a text message followed by a numeric value over USART3. 
void UART_TransmitMessageAndValue(char message[], uint16_t value);

//Transmits a fixed "hello world" message over USART3.
void UART_TransmitHelloWorld(void);

// Processes a received UART command byte and performs the corresponding action.
void UART3_getSerialData(uint8_t data);

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart);
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart);


#ifdef __cplusplus
}
#endif

#endif /*__USART_H */
