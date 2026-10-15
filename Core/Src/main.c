/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "headfile.h"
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
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_TIM6_Init();
  MX_TIM5_Init();
  MX_I2C1_Init();
  MX_TIM7_Init();
  MX_TIM8_Init();
  /* USER CODE BEGIN 2 */
	MPU6050_Init();
	OLED_Init();
	HAL_TIM_PWM_Start(&htim1 ,TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim2 ,TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim3 ,TIM_CHANNEL_1); 
	HAL_TIM_Base_Start_IT(&htim6);	
	HAL_TIM_Base_Start_IT(&htim7);	
	HAL_TIM_PWM_Start(&htim4 ,TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim4 ,TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim5 ,TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim5 ,TIM_CHANNEL_2);
	HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_12 ,1);//in1
	HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_13 ,0);//in2
	HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_14 ,1);//in3
	HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_15 ,0);//in4
	HAL_GPIO_WritePin(GPIOD ,GPIO_PIN_4 ,1);
	
	
	
	OLED_ShowString(1,1,"place:       cm");
	OLED_ShowNum(1,7,place,4);
	OLED_ShowChar(1,11,'.');
	OLED_ShowNum(1,12,place * 100,2);
	OLED_ShowString(2,1,"speed:     cm/s");
	OLED_ShowNum(2,7,speed,2);
	OLED_ShowChar(2,9,'.');
	OLED_ShowNum(2,10,speed * 100,2);
	OLED_ShowString(3,1,"coin:");
	OLED_ShowNum(3,10,coin_num,2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {		
		bluetooth_rx();
		openmv_rx();

		if(car_mode == 1)
		{
			red_detect();
			Get_Motor_Speed();
			car_speed = 60;
			kp = 0.3;
			if(angle <= -700)
				start_Flag = 1;
		}
		
		if(car_mode == 2)
		{

			switch(coin_num)
			{
				case 0:car_speed = 20;car_kp = 3;break;
				case 1:car_speed = 40;car_kp = 5;break;
				case 2:car_speed = 60;car_kp = 5;break;
				default:
					break;
			}

			if(changering_Flag == 0)
			{
				red_detect();
				openmv_rx();
				kp = 0.3;
				Get_Motor_Speed();
				if(coin_num == 3 && coinnumok_Flag == 1)
					changering_Flag = 1;
				if(coinnumok_Flag == 0 && angle <= -350)
					start_Flag = 1;
			}
			if(changering_Flag == 1)
			{
				change_ring();
				voice_led();
				kp = 0.7;
				car_speed = 40;
			}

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
}

/* USER CODE BEGIN 4 */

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
