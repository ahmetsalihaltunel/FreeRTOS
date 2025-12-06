/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  *
  * This project toggles 3 different LEDS using FreeRTOS tasks.
  * When the user press the button, targeted LED task turn LED ON and deletes itself.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"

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
#define DWT_CTRL								(*(volatile uint32_t*)0xE0001000)
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
static void LED2_handler(void* parameters);
static void LED3_handler(void* parameters);
static void LED4_handler(void* parameters);
static void button_handler(void* parameters);

extern void SEGGER_UART_init(uint32_t);

// Create handle for the tasks
TaskHandle_t led2_handle;
TaskHandle_t led3_handle;
TaskHandle_t led4_handle;
TaskHandle_t button_task_handle;

TaskHandle_t volatile next_task_handle = NULL;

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

	// Variable to store the return status of task creation
	BaseType_t status;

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
  /* USER CODE BEGIN 2 */

  // Enable the CYCCNT counter
  DWT_CTRL |= (1 << 0);

  // Initialize SEGGER SystemView UART communication with a baud rate of 500000
  SEGGER_UART_init(500000);

  // Configure SEGGER SystemView for runtime tracing and analysis
  SEGGER_SYSVIEW_Conf();

  // Create tasks and verify their creation
  status = xTaskCreate(LED2_handler, "LED2_Task", 200, NULL, 3, &led2_handle);
  configASSERT(status == pdPASS);

  next_task_handle = led2_handle;

  status = xTaskCreate(LED3_handler, "LED3_Task", 200, NULL, 2, &led3_handle);
  configASSERT(status == pdPASS);

  status = xTaskCreate(LED4_handler, "LED4_Task", 200, NULL, 1, &led4_handle);
  configASSERT(status == pdPASS);

  status = xTaskCreate(button_handler, "Button_Task", 200, NULL, 4, &button_task_handle);
  configASSERT(status == pdPASS);


  // Start the FreeRTOS scheduler; from this point, tasks start running
  vTaskStartScheduler();


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LD2_Pin|LD3_Pin|LD4_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : USART_TX_Pin USART_RX_Pin */
  GPIO_InitStruct.Pin = USART_TX_Pin|USART_RX_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LD2_Pin LD3_Pin LD4_Pin */
  GPIO_InitStruct.Pin = LD2_Pin|LD3_Pin|LD4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

// Task function to toggle LED2
static void LED2_handler(void* parameters)
{
	BaseType_t status;

    // Infinite loop to keep the task running
	while(1)
	{
        // Log message to SEGGER SystemView
		SEGGER_SYSVIEW_PrintfTarget("Toggling LED_2");

        // Toggle the LED2
		HAL_GPIO_TogglePin(GPIOA, LD2_Pin);

		// Wait for a notification or timeout after 1000ms
		status = xTaskNotifyWait(0, 0, NULL, pdMS_TO_TICKS(1000));

		if(status == pdTRUE)
		{
			// Suspend scheduler to safely update shared variables
			vTaskSuspendAll();

			// Set the next task handle to the LED3 task
			next_task_handle = led3_handle;

		    // Resume the scheduler after update
			xTaskResumeAll();

			// Set pin HIGH, event for systemviwer and delete the task
			HAL_GPIO_WritePin(GPIOA, LD2_Pin, GPIO_PIN_SET);
			SEGGER_SYSVIEW_PrintfTarget("Delete LED2-Task");
			vTaskDelete(NULL);
		}
	}
}

// Task function to toggle LED3
static void LED3_handler(void* parameters)
{
	BaseType_t status;

    // Infinite loop to keep the task running
	while(1)
	{
        // Log message to SEGGER SystemView
		SEGGER_SYSVIEW_PrintfTarget("Toggling LED_3");

        // Toggle the LED3
		HAL_GPIO_TogglePin(GPIOA, LD3_Pin);

		// Wait for a notification or timeout after 800ms
		status = xTaskNotifyWait(0, 0, NULL, pdMS_TO_TICKS(800));

		// If a notification was received (button pressed)
		if(status == pdTRUE)
		{
			// Suspend scheduler to safely update shared variables
			vTaskSuspendAll();

			// Set the next task handle to the LED4 task
			next_task_handle = led4_handle;

			// Resume the scheduler after update
			xTaskResumeAll();

			// Set pin HIGH, event for systemviwer and delete the task
			HAL_GPIO_WritePin(GPIOA, LD3_Pin, GPIO_PIN_SET);
			SEGGER_SYSVIEW_PrintfTarget("Delete LED3-Task");
			vTaskDelete(NULL);
		}
	}
}

// Task function to toggle LED4
static void LED4_handler(void* parameters)
{
	BaseType_t status;

    // Infinite loop to keep the task running
	while(1)
	{
        // Log message to SEGGER SystemView
		SEGGER_SYSVIEW_PrintfTarget("Toggling LED_4");

        // Toggle the LED4
		HAL_GPIO_TogglePin(GPIOA, LD4_Pin);

		// Wait for a notification or timeout after 400ms
		status = xTaskNotifyWait(0, 0, NULL, pdMS_TO_TICKS(400));

		// If a notification was received (button pressed)
		if(status == pdTRUE)
		{
			// Suspend scheduler to safely update shared variables
			vTaskSuspendAll();

			// Set the next task handle to NULL
			next_task_handle = NULL;

			// Resume the scheduler after update
			xTaskResumeAll();

			// Set pin HIGH, event for systemviwer and delete the tasks
			HAL_GPIO_WritePin(GPIOA, LD4_Pin, GPIO_PIN_SET);
			SEGGER_SYSVIEW_PrintfTarget("Delete LED4-Task and Button_Task");
			vTaskDelete(button_task_handle);
			vTaskDelete(NULL);
		}
	}
}

// Task function for button
static void button_handler(void* parameters)
{
	uint8_t button_read = 0;
	uint8_t previous_read = 0;

    // Infinite loop to keep the task running
	while(1)
	{
		// Read the button statement
		button_read = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);

		// The condition is for detect falling edge
		// Runs only once, even if button is held.
		if(button_read == GPIO_PIN_RESET && previous_read == GPIO_PIN_SET)
		{
			// Send notification to the next task
			xTaskNotify(next_task_handle, 0, eNoAction);
		}

		// Update previous button state
		previous_read = button_read;

		vTaskDelay(pdMS_TO_TICKS(10));

	}
}

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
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
