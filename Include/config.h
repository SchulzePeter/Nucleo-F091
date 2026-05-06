/**
  ******************************************************************************
  * @file           : config.h
  * @brief          : This file provides the default values.
  * @author         : P.Schulze
  ******************************************************************************
  */

/* Define to prevent multiple integrations */
#ifndef __CONFIG_H
#define __CONFIG_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
extern "C" {
#endif

#define PWM_FREQUENCY   100
#define PWM_DUTY_MIN    0
#define PWM_DUTY_MAX    100

#define DEBOUNCING      250

#define ADC_TIMEOUT     100000 // 1/48MHz (one clk cycle (Takt)) * 100000 = 2,08ms  * (clk cycles for while, read ADC register and --timeout) ~31 -> ADC_TIMEOUT ~ 64ms

#define DEBUG           0  // Enable (1) or disable (0) debug code  


#ifdef __cplusplus
}
#endif

#endif /* __CONFIG_H */