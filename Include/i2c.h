/**
  ******************************************************************************
  * @file          : i2c.h
  * @brief        : This file provides code for the configuration of the I2C instances.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Define to prevent multiple integrations */
#ifndef __I2C_H
#define __I2C_H

/* Allow C++ to use C linkage (no name mangling) */
#ifdef __cplusplus
 extern "C" {
#endif

#include "error_handling.h"

// Initializes the I2C2 peripheral with predefined configuration settings.
ErrorCode_t MX_I2C2_Init(void);


#ifdef __cplusplus
}
#endif
#endif /*__I2C_H */


