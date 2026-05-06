/**
  ******************************************************************************
  * @file         : tim.c
  * @brief        : Implementation of the configurations of the timer instances.
  * @author       : P.Schulze
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "tim.h"
#include "usart.h"
#include "config.h"


/************************* PWM Timer *****************************************************************************/

TIM_HandleTypeDef htim2;
TIM_OC_InitTypeDef pwmConfig;

static uint8_t ui8_temp_dc = 0;

/**
 * @brief  Initializes TIM2 for PWM generation with the specified frequency.
 *
 * This function configures TIM2 to operate in PWM mode on channel 1. The timer
 * period is calculated based on the system core clock and the desired PWM
 * frequency. After configuring the timer base, the function initializes the PWM
 * subsystem and sets up the output compare channel with default parameters.
 *
 * If any HAL initialization step fails, the function returns an application-
 * specific error code to indicate the failure reason.
 *
 * @param  frequency  Desired PWM frequency in Hz.
 *
 * @retval ERR_OK                 Timer and PWM channel successfully initialized.
 * @retval ERR_TIM2_PWM_INIT      HAL_TIM_PWM_Init() failed.
 * @retval ERR_TIM2_PWM_CHANNEL   HAL_TIM_PWM_ConfigChannel() failed.
 */
ErrorCode_t TIM2_Init(uint32_t frequency) {

    /* Select TIM2 as the active timer instance */
    htim2.Instance = TIM2;

    /* No prescaler → timer runs at SystemCoreClock */
    htim2.Init.Prescaler = 0;

    /* Count upwards */
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;

    /* Set auto‑reload value based on desired PWM frequency */
    htim2.Init.Period = SystemCoreClock / frequency - 1;

    /* No clock division */
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;

    /* Enable preload so ARR updates take effect safely */
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

    /* Initialize TIM2 in PWM mode */
    if (HAL_TIM_PWM_Init(&htim2) != HAL_OK) {
        return ERR_TIM2_PWM_INIT;
    }

    /* Configure PWM channel 1 */
    pwmConfig.OCMode = TIM_OCMODE_PWM1;
    pwmConfig.Pulse = 0;                       /* Start with 0% duty cycle */
    pwmConfig.OCPolarity = TIM_OCPOLARITY_LOW; /* Active low output */
    pwmConfig.OCFastMode = TIM_OCFAST_ENABLE;  /* Fast compare mode */

    /* Apply PWM channel configuration */
    if (HAL_TIM_PWM_ConfigChannel(&htim2, &pwmConfig, TIM_CHANNEL_1) != HAL_OK) {
        return ERR_TIM2_PWM_CHANNEL;
    } else {
        UART_Transmit("Config PWM Channel pass\r");
    }

    /* Configure GPIO pins for TIM2 PWM output */
    HAL_TIM2_MspPostInit(&htim2);

    /* Optional: enable TIM2 interrupt
       HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
       HAL_NVIC_EnableIRQ(TIM2_IRQn);
    */

    return ERR_OK;
}


/**
 * @brief  Initializes the GPIO pin used for TIM2 PWM output.
 *
 * This MCU Support Package (MSP) post-initialization function is called after
 * HAL_TIM_PWM_Init() to configure the GPIO pin required for TIM2 channel 2
 * PWM output. It sets up the corresponding pin in alternate function mode
 * with the correct electrical characteristics.
 *
 * For TIM2, the following configuration is applied:
 *   - PA15 configured as TIM2_CH2 (PWM output)
 *   - Alternate function AF2
 *   - Push-pull, no pull-up/down, high-speed output
 *
 * @param  timHandle  Pointer to the TIM handle structure. Only TIM2 is handled.
 */
void HAL_TIM2_MspPostInit(TIM_HandleTypeDef *timHandle) {

    GPIO_InitTypeDef GPIO_InitStruct;
    if (timHandle->Instance == TIM2) {
        /**TIM2 GPIO Configuration    
          PA15     ------> TIM2_CH2    // HERE PWM
         */
        GPIO_InitStruct.Pin = GPIO_PIN_15;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_InitStruct.Alternate = GPIO_AF2_TIM2;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
}

/**
 * @brief  Initializes the low-level hardware resources for TIM2 PWM operation.
 *
 * This MCU Support Package (MSP) function is called by the HAL during
 * HAL_TIM_PWM_Init(). It enables the peripheral clock for TIM2 and configures
 * the interrupt controller so that TIM2 can generate interrupts if required
 * by the application.
 *
 * Configurations performed:
 *   - Enable TIM2 peripheral clock
 *   - Set TIM2 interrupt priority
 *   - Enable TIM2 interrupt in the NVIC
 *
 * @param  tim_pwmHandle  Pointer to the TIM handle structure. Only TIM2 is handled.
 */
void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *tim_pwmHandle) {
    if (tim_pwmHandle->Instance == TIM2) {
        /* TIM2 clock enable */
        __HAL_RCC_TIM2_CLK_ENABLE();

        /* TIM2 interrupt Init */
        HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
        HAL_NVIC_EnableIRQ(TIM2_IRQn);
    }
}

void HAL_TIM_PWM_MspDeInit(TIM_HandleTypeDef *tim_pwmHandle) {
    if (tim_pwmHandle->Instance == TIM2) {

        /* Peripheral clock disable */
        __HAL_RCC_TIM2_CLK_DISABLE();

        /* TIM2 interrupt Deinit */
        HAL_NVIC_DisableIRQ(TIM2_IRQn);
    }
}

/**
 * @brief  Sets the PWM duty cycle for TIM2 channel 1.
 *
 * This function updates the PWM duty cycle by adjusting the CCR (compare)
 * value of TIM2 channel 1. The input value is validated against the allowed
 * duty cycle range (PWM_DUTY_MIN to PWM_DUTY_MAX). If the value is outside
 * the valid range, a default fallback value is applied.
 *
 * The duty cycle is calculated as a percentage of the timer period and the
 * PWM channel is temporarily stopped, reconfigured, and restarted to apply
 * the new settings.
 *
 * @param  dc  Duty cycle in percent (0–100). Only values within the defined
 *             limits are accepted; otherwise a fallback value is used.
 */
void TIM2_SetDutyCycle(uint8_t dc){

 
    if((dc >= PWM_DUTY_MIN) && (dc <= PWM_DUTY_MAX)){
      /* dc is valid → keep value */
      dc = dc;
    }
    else{
      /* Fallback value (10% duty cycle) */
      dc = 2; 
    }

    /* Store duty cycle for external use */
    ui8_temp_dc = dc;

    /* Calculate CCR value:
       PWM is inverted → higher dc means lower CCR value */
    pwmConfig.Pulse = (htim2.Init.Period / 100.0) * (100 - dc);

    /* Stop PWM before reconfiguring the channel */
    HAL_TIM_PWM_Stop_IT(&htim2, TIM_CHANNEL_1);

    /* Apply updated PWM configuration */
    HAL_TIM_PWM_ConfigChannel(&htim2, &pwmConfig, TIM_CHANNEL_1);

    /* Restart PWM with new duty cycle */
    HAL_TIM_PWM_Start_IT(&htim2, TIM_CHANNEL_1);
}


/**
 * @brief  Returns the currently applied PWM duty cycle for TIM2 channel 1.
 *
 * This function provides read access to the last duty cycle value that was
 * set via TIM2_SetDutyCycle(). The value is stored in an internal variable
 * and represents the duty cycle in percent.
 *
 * @retval uint8_t  Current duty cycle (0–100%).
 */
uint8_t TIM2_GetDutyCycle(void){

    return ui8_temp_dc;
}

// stop PWM only for TIM_CHANNEL_1
void TIM2_Stop(void) {
      HAL_TIM_PWM_Stop_IT(&htim2, TIM_CHANNEL_1);
}


/************* 25ms loop timer ************************************************************************************/
/**
 * @brief  Handle structure for TIM3 base timer.
 *
 * This global timer handle stores all configuration parameters, runtime state,
 * and hardware register mappings required by the HAL to operate TIM3. It is
 * used by initialization functions, interrupt handlers, and all HAL timer
 * operations related to the 25 ms periodic timer.
 */
TIM_HandleTypeDef htim3;

/**
 * @brief  Initializes TIM3 to generate a periodic interrupt every 25 ms.
 *
 * This function configures TIM3 as a basic timer with a 1 ms tick resolution
 * by applying a prescaler to the 48 MHz system clock. The auto‑reload value
 * is set so that the timer overflows every 25 ms, triggering an update event.
 *
 * After initialization, the timer is started in interrupt mode, allowing the
 * application to execute periodic tasks inside the TIM3 interrupt callback.
 *
 * Timer configuration:
 *   - Prescaler: 48000‑1 → 1 kHz timer clock (1 ms per tick)
 *   - Period: 25‑1 → overflow every 25 ms
 *   - Mode: Up‑counting
 *
 * @note  The TIM3 clock must be enabled before initialization.
 */
void MX_TIM3_25ms_Init(void)
{
    // Takt für TIM3 einschalten
    __HAL_RCC_TIM3_CLK_ENABLE();

    htim3.Instance = TIM3;

    // Prescaler teilt 48 MHz herunter:
    // 48.000.000 / 48.000 = 1.000 Hz → 1 ms pro Timer-Tick
    htim3.Init.Prescaler = 48000 - 1;

    // Timer zählt nach oben
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;

    // Period = 25 ms:
    // Timer läuft von 0 bis 24 → 25 Ticks → 25 ms
    htim3.Init.Period = 25 - 1;

    // Keine zusätzliche Teilung
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;

    // Timer konfigurieren, called intern HAL_TIM_Base_MspInit()
    HAL_TIM_Base_Init(&htim3);

    // Timer starten und Update-Interrupt aktivieren
    HAL_TIM_Base_Start_IT(&htim3);
}


/**
 * @brief  Initializes the low-level hardware resources for TIM3 base timer.
 *
 * This MCU Support Package (MSP) function is called by HAL_TIM_Base_Init()
 * to configure interrupt-related settings for TIM3. It sets the interrupt
 * priority and enables the TIM3 interrupt in the NVIC so that periodic
 * update events can trigger the corresponding interrupt handler.
 *
 * Only TIM3 is handled in this implementation.
 *
 * @param  tim_baseHandle  Pointer to the TIM handle structure.
 */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{
    if(tim_baseHandle->Instance == TIM3)
    {
        // Interrupt-Priorität setzen (1 ist meist sinnvoll)
        HAL_NVIC_SetPriority(TIM3_IRQn, 1, 0);

        // Interrupt im NVIC aktivieren
        HAL_NVIC_EnableIRQ(TIM3_IRQn);
    }
}


/******************** elapsed timer ms **********************************************************************************************/

/**
 * @brief  Checks whether a specified time interval has elapsed.
 *
 * This function implements a non-blocking software timer based on the HAL
 * system tick (1 ms resolution). It returns true once the given duration
 * has passed since the last successful check. Internally, it uses a static
 * timestamp that is updated only when the interval has elapsed.
 *
 * This allows periodic tasks to run without using delays or hardware timers.
 *
 * @param  duration_ms  Time interval in milliseconds.
 *
 * @retval true   The specified interval has elapsed.
 * @retval false  The interval has not yet elapsed.
 */
bool elapsedTime_ms(uint32_t duration_ms)
{
    /* Static timestamp keeps its value between function calls */
    static uint32_t lastTimestamp = 0;

    /* Read current system time (HAL tick = 1 ms) */
    uint32_t now = HAL_GetTick();

    /* Check if the requested time interval has elapsed */
    if ((now - lastTimestamp) >= duration_ms)
    {
        /* Update timestamp for the next interval */
        lastTimestamp = now;
        return true;
    }

    return false;
}




