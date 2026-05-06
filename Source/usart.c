/**
  ******************************************************************************
  * @file         : usart.c
  * @brief        : Implementation for the configurations of the USART instances.
  * @author       : P.Schulze
  ******************************************************************************
  */


/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <string.h>
#include <stdio.h>
#include "usart.h"
#include "Si7021.h"
#include "tim.h"
#include "gpio.h"
#include "error_handling.h"

#define BUFFERSIZE (1023) // maximum number of bytes that can be stored in the UART receive buffer

UART_HandleTypeDef huart3; // Handle structure for USART3 peripheral used by the HAL UART driver to store all runtime configuration parameters

static uint8_t RxBuffer[10] = {0x00};

static uint8_t UART3_Buffer[BUFFERSIZE] = {0};
static uint16_t UART3_BufferSize = 0;

/**
 * @brief  Initializes the USART3 peripheral with predefined UART settings.
 *
 * This function configures the USART3 peripheral, including baud rate,
 * word length, stop bits, parity, hardware flow control, and oversampling.
 * After applying the configuration, HAL_UART_Init() is called to initialize
 * the hardware. If initialization fails, an application-level error code is
 * returned.
 *
 * After successful initialization, the function enables interrupt-driven
 * UART reception by calling HAL_UART_Receive_IT(), allowing the system to
 * receive incoming bytes asynchronously without blocking the CPU.
 *
 * @note   The function returns application-specific error codes instead of
 *         HAL status values to provide a unified error-handling interface.
 *
 * @retval ERR_OK            USART3 was successfully initialized.
 * @retval ERR_USART_INIT    HAL_UART_Init() failed, indicating a configuration
 *                           or hardware-related issue.
 */
ErrorCode_t MX_USART3_UART_Init(void)
{

  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    return ERR_USART_INIT;
  }

  HAL_UART_Receive_IT(&huart3, RxBuffer, 1);

  return ERR_OK;

}

/**
 * @brief  Initializes the low-level hardware resources for the USART3 peripheral.
 *
 * This MCU Support Package (MSP) function is automatically called by the HAL
 * during HAL_UART_Init(). It configures all hardware resources required for
 * USART3 operation, including GPIO pins, peripheral clocks, and interrupt
 * settings.
 *
 * For USART3, the following resources are configured:
 * - USART3 peripheral clock enable
 * - GPIOC clock enable
 * - PC4 configured as USART3_TX (AF1, push-pull, pull-up, high speed)
 * - PC5 configured as USART3_RX (AF1, pull-up, high speed)
 * - USART3 interrupt priority and NVIC enable
 *
 * @param  uartHandle  Pointer to the UART handle structure for which the MSP
 *                     initialization should be performed. Only USART3 is handled.
 */
void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(uartHandle->Instance==USART3)
  {
    /* USART3 clock enable */
    __HAL_RCC_USART3_CLK_ENABLE();
  
    __HAL_RCC_GPIOC_CLK_ENABLE();
    /**USART3 GPIO Configuration    
    PC4     ------> USART3_TX
    PC5     ------> USART3_RX 
    */
    GPIO_InitStruct.Pin = PIN_USART3_TX|PIN_USART3_RX;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_USART3;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    /* USART3 interrupt Init */
    HAL_NVIC_SetPriority(USART3_8_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART3_8_IRQn);
  }
}


void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART3)
  {
    /* Peripheral clock disable */
    __HAL_RCC_USART3_CLK_DISABLE();
  
    /**USART3 GPIO Configuration    
    PC4     ------> USART3_TX
    PC5     ------> USART3_RX 
    */
    HAL_GPIO_DeInit(GPIOC, PIN_USART3_TX|PIN_USART3_RX);

    /* USART3 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART3_8_IRQn);
  }
} 

/**
 * @brief  Transmits a fixed "hello world" message over USART3.
 *
 * This function sends the string "hello world" using blocking UART
 * transmission. It uses HAL_UART_Transmit(), which waits until all bytes
 * have been transmitted or the specified timeout expires.
 *
 * @note   This function is blocking and should not be used in
 *         time‑critical sections of the application.
 */
void UART_TransmitHelloWorld(void)
{
    char message[] = "hello world\r";
    HAL_UART_Transmit(&huart3, (uint8_t*)message, strlen(message), 10000);
}

/**
 * @brief  Transmits a null‑terminated string over USART3.
 *
 * This function sends the provided character string using blocking UART
 * transmission. HAL_UART_Transmit() waits until all bytes have been sent
 * or the specified timeout expires. The function assumes that the input
 * string is null‑terminated and uses strlen() to determine its length.
 *
 * @note   This function is blocking and may stall the CPU until the
 *         transmission is complete. It should not be used in
 *         time‑critical application sections.
 *
 * @param  message  Pointer to a null‑terminated character string to transmit.
 */
void UART_Transmit(char message[])
{
    //char message[] = message; //"HardFault\r\n";
    HAL_UART_Transmit(&huart3, (uint8_t*)message, strlen(message), 10000);
}

/**
 * @brief  Transmits a text message followed by a numeric value over USART3.
 *
 * This function formats the provided message and 16‑bit unsigned integer into
 * a single output string using sprintf(), and then transmits it via blocking
 * UART communication. The resulting output has the format:
 *
 *     "<message> <value>\r"
 *
 * The function uses HAL_UART_Transmit(), which blocks until all bytes have
 * been transmitted or the timeout expires.
 *
 * @note   Since this function is blocking, it should not be used inside
 *         time‑critical sections or high‑frequency loops.
 *
 * @param  message  Null‑terminated character string to transmit.
 * @param  value    Unsigned 16‑bit integer appended to the message.
 */
void UART_TransmitMessageAndValue(char message[], uint16_t value)
{

  char str [20] = {};
  sprintf(str, "%s %u \r" ,message, value);
  HAL_UART_Transmit(&huart3, (uint8_t*)str, strlen(str), 10000);

}


/**
 * @brief  Processes a received UART command byte and performs the corresponding action.
 *
 * This function is called whenever a new byte is received on USART3. The input
 * byte is interpreted as a command that triggers different application-level
 * operations such as reading sensor values or adjusting the PWM duty cycle.
 *
 * @param  data  The received UART byte representing the command.
 */
void UART3_getSerialData(uint8_t data){
    
    uint8_t dc = 0;
    
    switch (data){
        case 0x00: // Read humidity from the Si7021 sensor and transmit the value
              UART_TransmitMessageAndValue("Humidity:", Si7021_readHumidity(Si7021_HumReg));
              break;
        case 0x01: // Read temperature from the Si7021 sensor and transmit the value.
              UART_TransmitMessageAndValue("Temperature:", Si7021_readTemperature(Si7021_TempReg));
              break;
        case 0x02: // Increase the PWM duty cycle by 10 and report the new value.
              dc = TIM2_GetDutyCycle();
              UART_TransmitMessageAndValue("DC+:", dc);
              dc = dc + 10;
              TIM2_SetDutyCycle(dc);
              UART_TransmitMessageAndValue("DutyCycle:", TIM2_GetDutyCycle());
              break;
        case 0x03: // Decrease the PWM duty cycle by 10 and report the new value.
              dc = TIM2_GetDutyCycle();
              UART_TransmitMessageAndValue("DC-:", dc);
              dc = dc - 10;
              TIM2_SetDutyCycle(dc);
              UART_TransmitMessageAndValue("DutyCycle:", TIM2_GetDutyCycle());
              break;
        default: // Transmit an error message ("Wrong Input").
              UART_Transmit("Wrong Input\r");
              break;
     }
 }


 void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {

    //UART_Transmit("RxCpltCallback\r");

    UART3_getSerialData(RxBuffer[0]);
    HAL_UART_Receive_IT(&huart3, RxBuffer, 1);
}


void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {

     UART_Transmit("Transmisson finished\r");

}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){

   UART_Transmit("Transmisson Error\r");

}

