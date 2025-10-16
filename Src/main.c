/*******************************************************************************
 * File Name		:	main.c
 * Description		:	GPS Parser
 * 						This program can parse a GPS NMEA packet from UART.
 * 						User can watch information from the packet on a terminal and lCD display.
 * 						On the LCD, there are 2 pages to show information and
 * 						the push button changes the page ([1 page -> Altitude & UTC] / [2 page -> Latitude & Longitude])
 *
 * Author			:	Yunseok Myung
 * Date				:	August 8, 2019
 ******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Defines -------------------------------------------------------------------*/
#define STR_TMP_SIZE_X (20)
#define STR_TMP_SIZE_Y (15)
#define NUM_HOW_MANY_PKTS (3)
#define DEBOUNCE_CNT (300000)

/* Structures ----------------------------------------------------------------*/
TIME_FLAG Tim_Flag;
GETTING_UART_PARAMS get_uart_params;
GPS_INFO gps;
DISP disparams;

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM1_Init(void);

/* User function prototypes --------------------------------------------------*/
void get_tokens(char (*str)[STR_TMP_SIZE_Y]);
void parsing_GPS_Info(char (*str)[STR_TMP_SIZE_Y]);
void UART_message(char *msg);
void print_uart_GPS_Info();
uint8_t print_LCD_GPS_Info(uint8_t page);
void print_LCD_welcome();

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)
{

	/* Reset of all peripherals, Initializes the Flash interface and the Systick. */
	HAL_Init();

	/* Configure the system clock */
	SystemClock_Config();

	/* Initialize all configured peripherals */
	MX_GPIO_Init();
	MX_USART2_UART_Init();
	MX_TIM1_Init();
	HD44780_Init();

	// Initialize
	print_LCD_welcome();
	char strTmp[STR_TMP_SIZE_X][STR_TMP_SIZE_Y] = {0};
	// uint8_t gpsIdx = 0;
	memset(&get_uart_params, 0, sizeof(get_uart_params));

	/* Infinite loop */
	while (1)
	{
		HAL_UART_Receive_IT(&huart2, &get_uart_params.recChar, 1);

		if (get_uart_params.sentenceReceived == 1)
		{
			get_uart_params.sentenceReceived = 0; // as we've finished processing the sentence

			memset(&gps, 0, sizeof(gps)); // initialze
			get_tokens(strTmp);
			parsing_GPS_Info(strTmp);
			print_uart_GPS_Info(disparams.curPkt);

			disparams.curPage = print_LCD_GPS_Info(0);
		}

		if (Tim_Flag.Flag_100mSec)
		{
			Tim_Flag.Flag_100mSec = 0;
			if (disparams.changePageFlag == 1) // change page on the lcd
			{
				disparams.changePageFlag = 0;
				disparams.curPage = print_LCD_GPS_Info(disparams.curPage ? 0 : 1);
			}
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : print_LCD_welcome
// DESCRIPTION   :
//	- print welcome message on the LCD
//
// PARAMETERS    :
//	- N/A
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void print_LCD_welcome()
{
	char stringBuffer[16] = {0};
	snprintf(stringBuffer, 16, "GPS Parser");
	HD44780_PutStr_Align(stringBuffer, 0, CENTER);
	snprintf(stringBuffer, 16, "by Yun Myung");
	HD44780_PutStr_Align(stringBuffer, 1, RIGHT);
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : print_LCD_GPS_Info
// DESCRIPTION   :
//	- print GPS information to the LCD
//
// PARAMETERS    :
//	- uint8_t page	-> if it is 0, print altitude and UTC. if it is 1, print latitude and longitude.
//
// RETURNS       :
//	- uint8_t	-> return current page
////////////////////////////////////////////////////////////////////////////////

uint8_t print_LCD_GPS_Info(uint8_t page)
{
	// static uint8_t pageIdx = 0;

	char stringBuffer[16] = {0};
	HD44780_ClrScr();

	if (page == 0)
	{
		// snprintf(stringBuffer, 16, "[#%d]", idx + 1);
		// HD44780_PutStr_Align(stringBuffer, 0, RIGHT);
		snprintf(stringBuffer, 16, "Al: %.2f%c", gps.atti.altitude, gps.atti.unit);
		HD44780_PutStr_Align(stringBuffer, 0, LEFT);
		snprintf(stringBuffer, 16, "UTC: %d:%d:%.2f", gps.time.hh, gps.time.mm, gps.time.ss);
		HD44780_PutStr_Align(stringBuffer, 1, LEFT);

		return 0;
	}
	else if (page == 1)
	{
		snprintf(stringBuffer, 16, "Lat: %d%d.%s%c", gps.lati.deg, gps.lati.min, gps.lati.deci, gps.lati.direction);
		HD44780_PutStr_Align(stringBuffer, 0, LEFT);
		snprintf(stringBuffer, 16, "Lon: %d%d.%s%c", gps.longi.deg, gps.longi.min, gps.longi.deci, gps.longi.direction);
		HD44780_PutStr_Align(stringBuffer, 1, LEFT);

		return 1;
	}

	return 0;
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : print_uart_GPS_Info
// DESCRIPTION   :
//	- print GPS information to the UART
//
// PARAMETERS    :
//	- N/A
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void print_uart_GPS_Info()
{
	char str[50];

	memset(str, 0, sizeof(str));
	sprintf(str, "\r\n================ GPS ================\r\n");
	UART_message(str);

	memset(str, 0, sizeof(str));
	sprintf(str, "# UTC: %d hr %d min %.2f sec\r\n", gps.time.hh, gps.time.mm, gps.time.ss);
	UART_message(str);

	memset(str, 0, sizeof(str));
	sprintf(str, "# Latitude: %d degrees %d minutes %s decimal [%c]\r\n", gps.lati.deg, gps.lati.min, gps.lati.deci, gps.lati.direction);
	UART_message(str);

	memset(str, 0, sizeof(str));
	sprintf(str, "# Longitude: %d degrees %d minutes %s decimal [%c]\r\n", gps.longi.deg, gps.longi.min, gps.longi.deci, gps.longi.direction);
	UART_message(str);

	memset(str, 0, sizeof(str));
	sprintf(str, "# Altitude: %.3f %c\r\n", gps.atti.altitude, gps.atti.unit);
	UART_message(str);
	UART_message("================================\r\n");
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : parsing_GPS_Info
// DESCRIPTION   :
//	- get values from the 2D array which have tokens of the GPS.
//
// PARAMETERS    :
//	- char (*str)[STR_TMP_SIZE_Y] -> to get 2D array
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void parsing_GPS_Info(char (*str)[STR_TMP_SIZE_Y])
{
	char tmp[10] = {0};

	// get UTC
	memcpy(tmp, &str[1][0], 2);
	gps.time.hh = atoi(tmp);

	memset(tmp, 0, sizeof(tmp));
	memcpy(tmp, &str[1][2], 2);
	gps.time.mm = atoi(tmp);

	memset(tmp, 0, sizeof(tmp));
	memcpy(tmp, &str[1][4], strlen(&str[1][0]) - 4);
	gps.time.ss = atof(tmp);

	// get latitude
	memcpy(tmp, &str[2][0], 2);
	gps.lati.deg = atoi(tmp);

	memset(tmp, 0, sizeof(tmp));
	memcpy(tmp, &str[2][2], 2);
	gps.lati.min = atoi(tmp);

	memcpy(&gps.lati.deci[0], &str[2][5], 4);

	// latitude direction
	memcpy(&gps.lati.direction, &str[3][0], 1);

	// get longitude
	memcpy(tmp, &str[4][0], 3);
	gps.longi.deg = atoi(tmp);

	memset(tmp, 0, sizeof(tmp));
	memcpy(tmp, &str[4][3], 2);
	gps.longi.min = atoi(tmp);

	memcpy(&gps.longi.deci[0], &str[4][6], 4);

	// longitude direction
	memcpy(&gps.longi.direction, &str[5][0], 1);

	// altitude
	gps.atti.altitude = atof(&str[9][0]);

	// altitude unit
	memcpy(&gps.atti.unit, &str[10][0], 1);
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : get_tokens
// DESCRIPTION   :
//	- separate packet, and copy to an 2D array respectively.
//
// PARAMETERS    :
//	- char (*str)[STR_TMP_SIZE_Y] -> to get 2D array
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void get_tokens(char (*str)[STR_TMP_SIZE_Y])
{
	char *ptr;
	int i = 0;

	ptr = strtok(get_uart_params.recBuffer, ",");
	while (ptr != NULL)
	{
		sprintf(str[i++], "%s", ptr);
		printf("%s\r\n", ptr);
		ptr = strtok(NULL, ",");
	}
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : HAL_GPIO_EXTI_Callback
// DESCRIPTION   :
//	- callback function for the interrupt due to PUSH BUTTON
//
// PARAMETERS    :
//	- UART_HandleTypeDef	-> structure for GPIO
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

	if (GPIO_Pin == BTN_EXTI3_Pin)
	{

		for (int i = 0; i < DEBOUNCE_CNT; i++)
		{
		}
		if (HAL_GPIO_ReadPin(GPIOA, BTN_EXTI3_Pin) == GPIO_PIN_SET)
		{
			disparams.changePageFlag = 1; // change page
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : HAL_UART_RxCpltCallback
// DESCRIPTION   :
//	- callback function for the interrupt due to UART RX
//
// PARAMETERS    :
//	- UART_HandleTypeDef	-> structure for UART
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART2)
	{

		if (get_uart_params.recChar == '$') // STX! so let's start storing char in the recBuffer
		{
			get_uart_params.recBufferIndex = 0;													 //$ is the first char in a sentence.
			get_uart_params.recBuffer[get_uart_params.recBufferIndex] = get_uart_params.recChar; // so we've got to store it at the
																								 // start of our recBuffer
			get_uart_params.recBufferIndex++; // and inc the index so the next char
											  // is stored in the next position in
											  // the buffer
		}
		else if (get_uart_params.recBufferIndex > 0) // then we're receiving the rest of the sentence
		{
			get_uart_params.recBuffer[get_uart_params.recBufferIndex] = get_uart_params.recChar; // so place the rec'd char in the buffer
			if (get_uart_params.recBufferIndex < RECBUFFERSIZE)									 // and increment the index as long as
			{																					 // we don't exceed the size of the buffer
				get_uart_params.recBufferIndex++;
			}
			else
			{
				get_uart_params.recBufferIndex = 0; // if we're we've exceeded the size of our
				printf("recBuffer Overflow\r\n");	// buffer so let's say so
			}
		}
		if (get_uart_params.recChar == '\r')								  // if we get a cr then we know we're at the
		{																	  // end of our sentence
			get_uart_params.recBuffer[get_uart_params.recBufferIndex] = '\0'; // put a null instead of cr in the buffer
																			  //'cause that's what strings need
			get_uart_params.recBufferIndex = 0;	  // and reset the buffer index
			get_uart_params.sentenceReceived = 1; // and set the flag 'cause we've got a
												  // complete senetence now.
		}
		HAL_UART_Receive_IT(&huart2, &get_uart_params.recChar, 1);
	}
}

////////////////////////////////////////////////////////////////////////////////
// FUNCTION      : UART_message
// DESCRIPTION   :
//	- get a string from parameter, and then print through UART
//	- calculate the size of the string
//
// PARAMETERS    :
//	- msg -> parameter for getting a string
//
// RETURNS       :
//	- N/A
////////////////////////////////////////////////////////////////////////////////

void UART_message(char *msg)
{
	int i = 0;
	while (1)
	{
		if (!msg[i++])
			break;
	}

	HAL_UART_Transmit(&huart2, (uint8_t *)msg, i, HAL_MAX_DELAY);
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

	/** Configure LSE Drive Capability
	 */
	HAL_PWR_EnableBkUpAccess();
	__HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);
	/** Initializes the CPU, AHB and APB busses clocks
	 */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSE | RCC_OSCILLATORTYPE_MSI;
	RCC_OscInitStruct.LSEState = RCC_LSE_ON;
	RCC_OscInitStruct.MSIState = RCC_MSI_ON;
	RCC_OscInitStruct.MSICalibrationValue = 0;
	RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
	RCC_OscInitStruct.PLL.PLLM = 1;
	RCC_OscInitStruct.PLL.PLLN = 16;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
	RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
	RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{
		Error_Handler();
	}
	/** Initializes the CPU, AHB and APB busses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
	{
		Error_Handler();
	}
	PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART2;
	PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
	if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
	{
		Error_Handler();
	}
	/** Configure the main internal regulator output voltage
	 */
	if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
	{
		Error_Handler();
	}
	/** Enable MSI Auto calibration
	 */
	HAL_RCCEx_EnableMSIPLLMode();
}

/**
 * @brief TIM1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM1_Init(void)
{

	/* USER CODE BEGIN TIM1_Init 0 */

	/* USER CODE END TIM1_Init 0 */

	TIM_MasterConfigTypeDef sMasterConfig = {0};
	TIM_OC_InitTypeDef sConfigOC = {0};
	TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

	/* USER CODE BEGIN TIM1_Init 1 */

	/* USER CODE END TIM1_Init 1 */
	htim1.Instance = TIM1;
	htim1.Init.Prescaler = 0;
	htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim1.Init.Period = 0;
	htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim1.Init.RepetitionCounter = 0;
	htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
	{
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
	{
		Error_Handler();
	}
	sConfigOC.OCMode = TIM_OCMODE_PWM1;
	sConfigOC.Pulse = 0;
	sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
	sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
	sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
	sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
	sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
	if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
	{
		Error_Handler();
	}
	sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
	sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
	sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
	sBreakDeadTimeConfig.DeadTime = 0;
	sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
	sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
	sBreakDeadTimeConfig.BreakFilter = 0;
	sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
	sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
	sBreakDeadTimeConfig.Break2Filter = 0;
	sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
	if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
	{
		Error_Handler();
	}
	/* USER CODE BEGIN TIM1_Init 2 */

	/* USER CODE END TIM1_Init 2 */
	HAL_TIM_MspPostInit(&htim1);
}

/**
 * @brief USART2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART2_UART_Init(void)
{

	/* USER CODE BEGIN USART2_Init 0 */

	/* USER CODE END USART2_Init 0 */

	/* USER CODE BEGIN USART2_Init 1 */

	/* USER CODE END USART2_Init 1 */
	huart2.Instance = USART2;
	huart2.Init.BaudRate = 115200;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.StopBits = UART_STOPBITS_1;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart2.Init.OverSampling = UART_OVERSAMPLING_16;
	huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
	huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	if (HAL_UART_Init(&huart2) != HAL_OK)
	{
		Error_Handler();
	}
	/* USER CODE BEGIN USART2_Init 2 */

	/* USER CODE END USART2_Init 2 */
}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	/* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();

	/*Configure GPIO pin : BTN_EXTI1_Pin */
	GPIO_InitStruct.Pin = BTN_EXTI1_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* EXTI interrupt init*/
	HAL_NVIC_SetPriority(EXTI1_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(EXTI1_IRQn);

	/*Configure GPIO pin : BTN_EXTI3_Pin */
	GPIO_InitStruct.Pin = BTN_EXTI3_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* EXTI interrupt init*/
	HAL_NVIC_SetPriority(EXTI3_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(EXTI3_IRQn);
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
void assert_failed(char *file, uint32_t line)
{
	/* USER CODE BEGIN 6 */
	/* User can add his own implementation to report the file name and line number,
	 tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
	/* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
