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
#include "tcs34725.h"
#include "lcd.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
typedef enum {
    COLOR_UNKNOWN,
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE
} Color_t;
uint16_t count_red = 0, count_green = 0, count_blue = 0;
#define SERVO_ROTATE     TIM_CHANNEL_1  // Xoay góc
#define SERVO_LIFT_1     TIM_CHANNEL_2  // Nâng phần 1
#define SERVO_LIFT_2     TIM_CHANNEL_3  // Nâng phần 2
#define SERVO_GRIPPER    TIM_CHANNEL_4  // Gắp/thả

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim2;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

//void setServoAngle(uint8_t angle)
//{
//    // Giả sử góc từ 0° đến 180°
//    // 0° tương ứng 500, 180° tương ứng 2500
//    uint16_t pulse = 500 + ((uint16_t)angle * 2000 / 180);
//    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pulse);
//    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, pulse);
//    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, pulse);
//    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, pulse);
//}
uint16_t angle_to_pulse(uint8_t angle) {
    return (angle * 2000)/180 + 500;
}

void Servo_SetAngle(uint32_t channel, uint8_t angle)
{
    uint16_t pulse = (angle * 2000)/180 + 500;
    __HAL_TIM_SET_COMPARE(&htim2, channel, pulse);
}

//Nhận diện màu
Color_t Detect_Color(void)
	{
    uint16_t r, g, b, c;
    TCS34725_GetRawData(&r, &g, &b, &c);

    if (r > g && r > b) return COLOR_RED;
    else if (g > r && g > b) return COLOR_GREEN;
    else if (b > r && b > g) return COLOR_BLUE;
    else return COLOR_UNKNOWN;
	}

void LCD_Update(Color_t color) {
    char line1[17], line2[17];

    switch (color)
    {
        case COLOR_RED: strcpy(line1, "Mau: DO        "); break;
        case COLOR_GREEN: strcpy(line1, "Mau: XANH LA   "); break;
        case COLOR_BLUE: strcpy(line1, "Mau: XANH DUONG"); break;
        default: strcpy(line1, "Mau: KHONG RO   "); break;
    }

    sprintf(line2, "Do:%02d Xl:%02d Xd:%02d", count_red, count_green, count_blue);

    LCD_setCursor(0, 0);
    LCD_sendChar(line1);
    LCD_setCursor(1, 0);
    LCD_sendChar(line2);
}

void Arm_Lift_Up(void) {
    Servo_SetAngle(SERVO_LIFT_1, 0);
    Servo_SetAngle(SERVO_LIFT_2, 0);
    HAL_Delay(500);
}

void Arm_Lift_Down(void) {
    Servo_SetAngle(SERVO_LIFT_1, 90);
    Servo_SetAngle(SERVO_LIFT_2, 90);
    HAL_Delay(500);
}

void Gripper_Open(void) {
    Servo_SetAngle(SERVO_GRIPPER, 0); // mở
    HAL_Delay(300);
}

void Gripper_Close(void) {
    Servo_SetAngle(SERVO_GRIPPER, 45); // gắp
    HAL_Delay(300);
}

int R , G , B ;
const char* getColorName(int r, int g, int b) {
    if (r < 30 && g < 30 && b < 30)
        return "BLACK";
    else if (r > 200 && g > 200 && b > 200)
        return "WHITE";
    else if (r > g && r > b && g > b)
        return "ORANGE";
    else if (r > g && r > b)
        return "RED";
    else if (g > r && g > b)
        return "GREEN";
    else if (b > r && b > g)
        return "BLUE";
    else if (r > 150 && g > 150 && b < 80)
        return "YELLOW";
    else if (r > 150 && b > 150 && g < 80)
        return "MAGENTA";
    else if (g > 150 && b > 150 && r < 80)
        return "CYAN";
    else
        return "UNKNOWN"; ///////////////////////////////////
}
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
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_TIM2_Init();
  TCS34725_Init(&hi2c1);
  LCD_init();
  /* USER CODE BEGIN 2 */
  // Bắt đầu PWM cho cả 4 servo
  HAL_TIM_PWM_Start(&htim2, SERVO_ROTATE);
  HAL_TIM_PWM_Start(&htim2, SERVO_LIFT_1);
  HAL_TIM_PWM_Start(&htim2, SERVO_LIFT_2);
  HAL_TIM_PWM_Start(&htim2, SERVO_GRIPPER);
  LCD_init();
  LCD_clear();
  char currentColor[17] = "";
  char previousColor[17] = "";
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
//	  Gripper_Open();

	  // B2: Xoay đến vị trí gắp
		Servo_SetAngle(SERVO_GRIPPER, 0);
		HAL_Delay(500);
		Servo_SetAngle(SERVO_GRIPPER, 30);
		HAL_Delay(500);
		Servo_SetAngle(SERVO_GRIPPER, 60);
		HAL_Delay(500);
		Servo_SetAngle(SERVO_GRIPPER, 90);
		HAL_Delay(500);

//		Servo_SetAngle(TIM_CHANNEL_2, 60);
//		HAL_Delay(2000);
//		Servo_SetAngle(SERVO_ROTATE, 120);
//		Servo_SetAngle(TIM_CHANNEL_2, 360);
//		HAL_Delay(2000);
//
//
//	  // B3: Hạ tay
//	  Arm_Lift_Down();
//
//	  // B4: Gắp vật
//	  Gripper_Close();
//
//
//	  TCS34725_GetRGB(&R, &G, &B);


//	         if (colorName == RED) {
//	                     Servo_SetAngle(SERVO_ROTATE, 90); count_red++;
//	                 } else if (colorName == GREEN) {
//	                     Servo_SetAngle(SERVO_ROTATE, 120); count_green++;
//	                 } else if (colorName == BLUE) {
//	                     Servo_SetAngle(SERVO_ROTATE, 150); count_blue++;
//	                 } else {
//	                     Servo_SetAngle(SERVO_ROTATE, 180); // Màu không rõ
//	                 }
//	                 HAL_Delay(700);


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

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 72;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 20000;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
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
