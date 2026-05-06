/**
  ******************************************************************************
  * @file         : app_init.h
  * @brief        : This file provides code for application initialisation
  * @author       : P.Schulze
  ******************************************************************************
  */

/* Define to prevent multiple integrations */
#ifndef __APP_INIT_H
#define __APP_INIT_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
extern "C" {
#endif


#include "error_handling.h"

ErrorCode_t App_Init(void);


#ifdef __cplusplus
}
#endif

#endif /* __APP_INIT_H */