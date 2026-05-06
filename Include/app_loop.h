/**
  ******************************************************************************
  * @file         : app_loop.h
  * @brief        : This file provides code for the application loop.
  * @author       : P.Schulze
  ******************************************************************************
  */

/* Define to prevent multiple integrations */
#ifndef __APP_LOOP_H
#define __APP_LOOP_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#include "error_handling.h"


static uint8_t ui8_DutyCycle = 0;

/* External variable */
extern volatile bool flag_loop25ms; // Declaration only; variable is defined elsewhere, also used in ISR

ErrorCode_t App_Loop(void);

#ifdef __cplusplus
}
#endif

#endif /* __APP_LOOP_H */