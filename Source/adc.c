/**
  ******************************************************************************
  * @file           : adc.c
  * @brief          : Implementaion of the code access adc.
  * @author         : P.Schulze
  ******************************************************************************
  */


#include "main.h"
#include "adc.h"
#include "config.h"

/**
 * @brief  Initializes the ADC peripheral and configures the required GPIO and ADC settings.
 *
 * This function performs the complete initialization sequence for the ADC,
 * including enabling the GPIO and ADC clocks, configuring the analog input pin,
 * running the ADC calibration procedure, enabling the ADC, and selecting the
 * desired input channel and sampling time.
 *
 * Timeout protection is used during calibration and ADC enable operations to
 * prevent the system from blocking indefinitely in case of hardware faults,
 * incorrect clock configuration, or peripheral malfunction.
 *
 * @note   The function returns application-level error codes instead of HAL
 *         status values to provide a unified error-handling interface.
 *
 * @retval ERR_OK               ADC was successfully initialized.
 * @retval ERR_ADC_CAL          ADC calibration did not complete within the timeout.
 * @retval ERR_ADC_NOT_READY    ADC did not reach the ready state within the timeout.
 */
ErrorCode_t ADC_Init(void)
{
    uint32_t timeout = 0;

    // GPIOA Clock
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    // PA1 als Analog
    GPIOA->MODER |= GPIO_MODER_MODER1;

    // ADC Clock
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    // Kalibrierung
    ADC1->CR |= ADC_CR_ADCAL;
    timeout = ADC_TIMEOUT;
    while ((ADC1->CR & ADC_CR_ADCAL) && --timeout);
    if (timeout == 0)
        return ERR_ADC_CAL;   // Calibration failed

    // ADC einschalten
    ADC1->CR |= ADC_CR_ADEN;
    timeout = ADC_TIMEOUT;
    while (!(ADC1->ISR & ADC_ISR_ADRDY) && --timeout);
    if (timeout == 0)
        return ERR_ADC_NOT_READY;   // ADC not ready

    // Channel 1 auswählen
    ADC1->CHSELR = ADC_CHSELR_CHSEL1;

    // Sample Time
    ADC1->SMPR = ADC_SMPR_SMP_2 | ADC_SMPR_SMP_1;

    return ERR_OK;
}


/**
 * @brief  Performs a single ADC conversion and returns the raw result.
 *
 * This function starts a software-triggered ADC conversion on the currently
 * selected ADC channel. It blocks until the conversion is complete by polling
 * the End-of-Conversion (EOC) flag. Once the conversion has finished, the
 * raw 12-bit ADC value is returned from the data register.
 *
 * @note   This function is blocking and should not be used in time-critical
 *         sections or real-time loops without considering the conversion time.
 *
 * @retval uint16_t  The raw ADC conversion result (0–4095 for a 12-bit ADC).
 */
uint16_t ADC_Read(void)
{
    /* Start a single ADC conversion */
    ADC1->CR |= ADC_CR_ADSTART;

    /* Wait until the conversion is complete (polling EOC flag) */
    while (!(ADC1->ISR & ADC_ISR_EOC));

    /* Read and return the raw ADC conversion result */
    return ADC1->DR;
}

