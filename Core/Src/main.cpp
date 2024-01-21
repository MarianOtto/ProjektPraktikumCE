/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "string.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <queue>
#include <memory>
#include <iostream>
#include "AbstractEvent.h"
#include "Status.h"
#include "LedEvent.h"
#include "StatusChangedEvent.h"
#include "CancelEvent.h"
#include "CalculationEvent.h"
#include "StartMeasureEvent.h"
#include "EventLoop.h"
#include "ArrayDatastructures.h"
#include "FindTau.h"

#include "main.h"
//#include "eth.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"
#include "adc.h"
#include "dma.h"

#include "lcd.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void SystemClock_Config(void);

std::queue<std::unique_ptr<AbstractEvent>> event_queue;
Status status;
LCD_HandleTypeDef hlcd;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
	hlcd.i2c = &hi2c2;
	hlcd.i2c_addr = LCD_DEFAULT_ADDR;
	hlcd.backlight_enable = true;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  //MX_ETH_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  MX_I2C2_Init();
  MX_SPI1_Init();
  MX_TIM4_Init();
  MX_TIM3_Init();
  MX_TIM7_Init();
  MX_DMA_Init();
  MX_ADC1_Init();

  /* USER CODE BEGIN 2 */

  ADC_HandleTypeDef hadc1;
  HAL_TIM_Base_Start_IT(&htim4);
  LCD_Begin(&hlcd);
  LCD_Clear(&hlcd);
  LCD_SetCursor(&hlcd, 0, 0);

  status.changeStatus(StatusType::idle);
  event_queue.push(std::make_unique<StatusChangedEvent>());
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  processEvents();
	  if (status.getStatus() == StatusType::abort) {
		  status.changeStatus(StatusType::idle);
	  }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
volatile bool enable_blinking = false;
volatile int wait_count = 0;
volatile bool ready_to_press = true;
volatile int microCount = 0;
volatile int Vc_view;
#define Vc_length 10000
uint16_t Vc[Vc_length];

extern "C" void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim) {
	if (htim == &htim4) {
		if (enable_blinking) {
			HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
		}
/*
		if (status.getStatus() == StatusType::processing) {
			if (++wait_count == 20) {
				wait_count = 0;
				event_queue.push(std::make_unique<CalculationEvent>());
			}
		}
		*/
	}
	if (htim == &htim3) {
		ready_to_press = true;
		HAL_TIM_Base_Stop_IT(&htim3);
	}
	if (htim == &htim7){
		if (microCount < Vc_length) {
			HAL_ADC_Start_DMA(&hadc1, (uint32_t*)&(Vc[microCount]), Vc_length);
		}
		microCount++;
	}
}


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
	if (ready_to_press) {
		switch (status.getStatus()) {
			case StatusType::idle: {
				event_queue.push(std::make_unique<StartMeasureEvent>());
				break;
			}
			case StatusType::processing: {
				event_queue.push(std::make_unique<CancelEvent>());
				break;
			}
			case StatusType::abort:
			case StatusType::cleaning: {
				break;
			}
			case StatusType::display: {
				status.changeStatus(StatusType::idle);
			}
			ready_to_press = false;
			HAL_TIM_Base_Start_IT(&htim3);
		}

	}
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
