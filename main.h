/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Blue_Teeth_TX_Pin GPIO_PIN_2
#define Blue_Teeth_TX_GPIO_Port GPIOA
#define Blue_Teeth_RX_Pin GPIO_PIN_3
#define Blue_Teeth_RX_GPIO_Port GPIOA
#define beep_Pin GPIO_PIN_0
#define beep_GPIO_Port GPIOB
#define OPEN_MV_TX_Pin GPIO_PIN_10
#define OPEN_MV_TX_GPIO_Port GPIOB
#define OPEN_MV_RX_Pin GPIO_PIN_11
#define OPEN_MV_RX_GPIO_Port GPIOB
#define L_Motor1_Pin GPIO_PIN_12
#define L_Motor1_GPIO_Port GPIOA
#define L_Motor2_Pin GPIO_PIN_15
#define L_Motor2_GPIO_Port GPIOA
#define R_Motor1_Pin GPIO_PIN_3
#define R_Motor1_GPIO_Port GPIOB
#define R_Motor2_Pin GPIO_PIN_4
#define R_Motor2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
