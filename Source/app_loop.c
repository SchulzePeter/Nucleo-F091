/**
  ******************************************************************************
  * @file         : app_loop.c
  * @brief        : Implementation of the application loop
  * @author       : P.Schulze
  ******************************************************************************
  */


#include <stdbool.h>
#include <stdio.h>

#include "main.h"
#include "app_loop.h"
#include "usart.h"
#include "gpio.h"
#include "Si7021.h"
#include "tim.h"
#include "adc.h"
#include "pressure_fsr402.h"
#include "tim.h"
#include "config.h"

volatile bool flag_loop25ms = false; // echte Definition, Speicher wird hier angelegt

#if DEBUG
  // check is 25ms loop time right
  static uint32_t start = 0; 
  static uint32_t elapsed = 0;
#endif

uint16_t adc_raw = 0;
ErrorCode_t err = ERR_OK;

ErrorCode_t App_Loop(void)
{

    // execute the following only every 25ms
    if(flag_loop25ms == true) {

#if DEBUG
        // check 25ms loop time
        elapsed = HAL_GetTick() - start;
        start = HAL_GetTick();
#endif
        
        flag_loop25ms = false;

        if (HAL_GPIO_ReadPin(PORT_OnBoardBlueButton, PIN_OnBoardBlueButton) == false)
        {
           //debouncing
           HAL_Delay(DEBOUNCING);
           UART_TransmitMessageAndValue("Humi:", Si7021_readHumidity(Si7021_HumReg));
           UART_TransmitMessageAndValue("Temp:", Si7021_readTemperature(Si7021_TempReg));
           TIM2_SetDutyCycle(20);
           HAL_GPIO_TogglePin(PORT_OnBoardLEDGreen, PIN_OnBoardLEDGreen);
        }

        if(HAL_GPIO_ReadPin(PORT_SteckboardButton, PIN_SteckboardButton) == true)
        {
           //debouncing
           HAL_Delay(DEBOUNCING);
           ui8_DutyCycle = ui8_DutyCycle + 10;
           if(ui8_DutyCycle > PWM_DUTY_MAX)
           {
             ui8_DutyCycle = 0;
           }
           UART_TransmitMessageAndValue("DC:", ui8_DutyCycle);
           TIM2_SetDutyCycle(ui8_DutyCycle);
        }

        // if the pressure bigger than turn on green Steckboard LED and send value
        err = FSR402_ReadRaw(&adc_raw);
        if(adc_raw >= 4096 * 0.9) // 90% of max value 4096 (12bit ADC)
        {
            GPIO_setPin(t_PIN_SteckboardGreenLED, true);
            if(elapsedTime_ms(200))
            {
              UART_TransmitMessageAndValue("adc_raw:", adc_raw);
            }
        }
        else
        {
            GPIO_setPin(t_PIN_SteckboardGreenLED, false);
        }

    }


    return err;

}