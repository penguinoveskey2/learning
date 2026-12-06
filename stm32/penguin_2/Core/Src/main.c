/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "tim.h"
#include "usart.h"
#include "usb_device.h"
#include "gpio.h"
#include "CRCs.h"
#include <string.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile uint32_t guagua = 0;   // 10ms tick
uint8_t ppp;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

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
  MX_TIM2_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN 2 */

	HAL_TIM_Base_Start_IT(&htim2);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	HAL_UART_Receive_IT(&huart1, &ppp, 1);
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    static uint32_t gaga = 0;
    if (guagua - gaga >= 1)
    {
        gaga = guagua;
 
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC|RCC_PERIPHCLK_USB;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  PeriphClkInit.UsbClockSelection = RCC_USBCLKSOURCE_PLL_DIV1_5;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2)
    {
        guagua++;
    }
}
#if 0
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  static uint8_t step=0;
	static uint8_t frame[3];
	
	if (huart->Instance == USART1)
    {
			if(step==0)
				{
					if(ppp==0xA5)
					{
						step++;
						frame[0]=ppp;
					}
					else
					{
						step=0;
					}
				}
			else if(step==1)
			{
				step++;
				frame[1]=ppp;
			}
			else
			{
				step=0;
				frame[2]=ppp;
				if (CRC08_Calculate(frame, 2) == frame[2])
				{
					HAL_UART_Transmit(&huart1, frame, 3, 100);
					uint8_t angle=frame[1];
					if(angle>180)
					{
						angle=180;
					}
					__HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,500+angle*11);
					
				}
			}
			HAL_UART_Receive_IT(&huart1, &ppp, 1);
    }
}
#endif



/* USER CODE END 4 */
static void find(const char*aaa,const char *bbb)
{
	int llen=0;
	int lbegin=0;
	for(int i=0;aaa[i]!='\0';i++)
{
	for (int j=0;bbb[j]!= '\0';j++)
	{
		int t=0;
		while((aaa[i+t]!='\0')&&(bbb[j+t]!='\0')&&aaa[i+t]==bbb[j+t])
		{
			t++;
		}
		if(t>llen)
		{
			lbegin=i;
			llen=t;
		}
	}
}

if(llen==0)
{
	HAL_UART_Transmit(&huart1, (uint8_t*)"NONE\r\n", 6, 100);
}
else
{
		HAL_UART_Transmit(&huart1,(uint8_t*)&aaa[lbegin], llen, 100);
		HAL_UART_Transmit(&huart1, (uint8_t*)"\r\n", 2, 100);
}
}



void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	static char ccc[40];
	static char ddd[40];
	static uint8_t who = 0;
	static uint8_t gaga = 0;

	if (huart->Instance == USART1)
	{
		char *current = (who == 0) ? ccc : ddd;

		if (ppp == '\n')
		{
			if (gaga > 0 && current[gaga-1] == '\r')
			{
				gaga--;
			}
			current[gaga] = '\0';

			if (who == 0)
			{
				who = 1;
				gaga = 0;
			}
			else
			{
				find(ccc, ddd);
				who = 0;
				gaga = 0;
			}
		}
		else
		{
			if (gaga < 39)
			{
				current[gaga] = ppp;
				gaga++;
			}
		}

		HAL_UART_Receive_IT(&huart1, &ppp, 1);
	}
}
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
#ifdef USE_FULL_ASSERT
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
