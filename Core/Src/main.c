/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "../../Drivers/Stepper_A4988_Driver/Inc/a4988.h"
#include "../../Drivers/VL53L0X_Driver/core/inc/vl53l0x_api.h"
#include "pid.h"
#include "math.h"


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
uint16_t joystick_x;
float manual_stepper_pos;
float auto_stepper_pos;
float control_action;


uint16_t sensor_offset;
uint16_t reading;
uint8_t positive_reading_count;
VL53L0X_Error error = VL53L0X_ERROR_NONE;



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
  MX_DMA_Init();
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  MX_TIM6_Init();
  MX_I2C1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  /* USER CODE BEGIN 2 */

	// Initialize Motors
  	HAL_TIM_Base_Start_IT(&htim6);	// 50ms timer for adc

  	HAL_TIM_Base_Start_IT(&htim3);	// step counter for Manual Motor
 	HAL_TIM_Base_Start_IT(&htim5);	// step counter for Automatic Motor

 	Stepper_Init(&Stepper_handler_manual,htim2,htim3,DIR_manual_Pin,DIR_manual_GPIO_Port); // init manual motor
  	Stepper_Init(&Stepper_handler_auto,htim4,htim5,DIR_auto_Pin,DIR_auto_GPIO_Port); // init automatic motor

  	HAL_GPIO_WritePin(EN_auto_GPIO_Port, EN_auto_Pin, RESET); // enables automatic motor (manual motor is always enabled)

  	// Initialize ToF Sensor
  	error |= VL53L0X_InitSensor(SensorDev);
	do{
		sensor_offset = 0;
		for(uint8_t i=0;i<3;i++){
			error |= VL53L0X_PerformSingleRangingMeasurement(SensorDev, &ranging_meas);
			sensor_offset += ranging_meas.RangeMilliMeter;
		  }
		sensor_offset = sensor_offset/3; // set sensor offset. NOTE: automatic motor need to be at zero-position
		if(!(sensor_offset>0 && sensor_offset<500)){
			error = 1;
		}else{
			error = 0;
		}
	}while(error);


  	// Initialize PID
  	pid_init(&PID_handler, 1, 0, 0, -MM_PER_REV, MM_PER_REV);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  // sensor reading
	  reading = 0;
	  positive_reading_count = 0;
	  for(uint8_t i=0;i<3;i++){
		  error |= VL53L0X_PerformSingleRangingMeasurement(SensorDev, &ranging_meas); // perform measurement in polling mode

		  // turn on LED2 if sensor is working
		  if(ranging_meas.RangeMilliMeter>0 && ranging_meas.RangeMilliMeter<500){
			  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, SET);
		  }else{
			  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, RESET);
		  }

		  if(ranging_meas.RangeMilliMeter - sensor_offset >=0){
			  reading += ranging_meas.RangeMilliMeter;
			  positive_reading_count ++;
			  }
	  }
	  if(positive_reading_count != 0){
		  reading = reading/((uint16_t)positive_reading_count) - sensor_offset; // reading is obtained as mean of three sensor readings
	  }
	  else{
		  reading = 0; // if no positive value, consider reading equal to 0
	  }

	  // sample motors position
	  manual_stepper_pos = Stepper_handler_manual.position;
	  if((reading >= MIN_POSITION) && (reading <= MAX_POSITION) ){ // check if reading is inside the allowed movement range

		  if(fabsf(auto_stepper_pos - (reading))>1){ // check if current reading deviates from past value of more than 1 mm: if so, update current position
		  		auto_stepper_pos = reading;
		  		Stepper_handler_auto.position = auto_stepper_pos;
		    	}

		  // compute control action and actuate
		  pid_set_setpoint(&PID_handler, manual_stepper_pos);
	  	  control_action = pid_compute_control_action(&PID_handler, auto_stepper_pos);
	  	  control_action += auto_stepper_pos; // Stepper_MoveMM() needs absolute position, not relative
	  	  Stepper_MoveMM(&Stepper_handler_auto, control_action);
	  }
	  	  HAL_Delay(1000);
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 360;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
