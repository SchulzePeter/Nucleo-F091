/**
  *****************************************************************************************
  * File Name          : pressure_fsr402.c
  * Description        : This file provides code access to Round Force Sensor FSR402 V1.0.
  *****************************************************************************************
  * @attention
  *
  *
  *
  */

#include "pressure_fsr402.h"
#include "adc.h"

/**
 * @brief  Reads the raw ADC value of the FSR402 sensor.
 *
 * This function performs a single ADC conversion and returns the result
 * through the provided pointer. A plausibility check ensures that the
 * returned value is within the valid 12-bit ADC range (0…4095). If the
 * value is out of range, an error code is returned and the output
 * variable remains unchanged.
 *
 * @param[out] rawValue  Pointer to a variable where the valid ADC value
 *                       will be stored.
 *
 * @retval ERR_OK                 ADC value successfully read and valid.
 * @retval ERR_ADC_OUT_OF_RANGE   ADC returned a value outside 0…4095.
 */
ErrorCode_t FSR402_ReadRaw(uint16_t *rawValue)
{
    uint16_t value = ADC_Read();

    // Plausibility check: 12-bit ADC → max 4095
    if (value > 4095)
        return ERR_ADC_OUT_OF_RANGE;

    *rawValue = value;   // write result to caller

    return ERR_OK;
}

/**
 * @brief  Converts the raw ADC value of the FSR402 sensor into a voltage.
 *
 * This function calls FSR402_ReadRaw() to obtain a validated 12‑bit ADC
 * measurement. The returned raw value is then converted into a voltage
 * based on a 3.3 V reference and the ADC resolution (0…4095). If the
 * raw read operation fails, the returned voltage may be undefined.
 *
 * @return  Sensor voltage in volts (0.0f … 3.3f).
 */
float FSR402_ReadVoltage(void)
{
  uint16_t adc_raw = 0;
  FSR402_ReadRaw(&adc_raw);
  return (3.3f * adc_raw) / 4095.0f;
}




