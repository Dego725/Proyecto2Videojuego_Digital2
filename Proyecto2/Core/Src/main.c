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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ili9341.h"
#include "bitmaps.h"
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */




/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

// Dimensiones del mapa y del sprite
#define MAP_WIDTH   320
#define MAP_HEIGHT  200   // según tu definición inicial
#define SPRITE_W    15
#define SPRITE_H    24
#define T1    31
#define T2    77
#define T3    231
#define T4    296



/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
DAC_HandleTypeDef hdac;
DMA_HandleTypeDef hdma_dac1;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim6;
TIM_HandleTypeDef htim10;

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
UART_HandleTypeDef huart3;

/* USER CODE BEGIN PV */

//Manejo de burbujas y puntos




extern uint8_t fondo[];
extern uint8_t terreno[];
extern uint8_t BubbleSprite[];
uint8_t rx_data1[1] = "";
uint8_t rx_data2[1] = "";

int posg1[10] = {T4, T1, T4, T3, T4, T2, T1, T3, T2, T2};
int posg2[10] = {T2, T3, T4, T3, T2, T1, T3, T2, T4, T1};
int posg3[10] = {T3, T1, T2, T4, T1, T1, T2, T4, T2, T3};


uint8_t flag_start_game = 0;
//control personaje verde


int green_x = 50;
int green_y = 50;
int old_x = 50;
int old_y = 50;


uint8_t frame = 0;
uint8_t cplayer1 = 0;
uint8_t flip1 = 0;

//control personaje rojo
int red_x = 150;
int red_y = 150;
int old_x2 = 50;
int old_y2 = 50;
uint8_t frame2 = 0;
uint8_t cplayer2 = 0;
uint8_t flip2 = 0;

int g1 = 183;
int g2 = 100;
int g3 = 34;

uint8_t i1 = 0;
uint8_t i2 = 0;
uint8_t i3 = 0;
uint8_t f = 0;

int scorep1 = 0;
int scorep2 = 0;
char tscorep1[5];
char tscorep2[5];

uint8_t timer = 60;
uint8_t ct = 0;
char ttimer[2];




/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_TIM10_Init(void);
static void MX_DAC_Init(void);
static void MX_TIM6_Init(void);
/* USER CODE BEGIN PFP */

void Sprite_Update(void);


//Funcion de colisiones
void CheckCollisionPlayer2(void);
void CheckCollisionPlayer1(void);

int CheckPlayersCollision(int x1, int y1, int w1, int h1,int x2, int y2, int w2, int h2);
int UpdateBubble(int g1, int pos[], uint8_t i);
int bubbleflag(uint8_t flag, uint8_t ix);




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
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  MX_USART3_UART_Init();
  MX_TIM10_Init();
  MX_DAC_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */





    HAL_UART_Receive_IT(&huart1, rx_data1, 1);
    HAL_UART_Receive_IT(&huart3, rx_data2, 1);

    HAL_TIM_Base_Start_IT(&htim10); // Timer10 init


	LCD_Init();

	LCD_Clear(0x00);
//	FillRect(0, 0, 319, 239, 0xFFFF);
//	FillRect(50, 60, 20, 20, 0xF800);
//	FillRect(70, 60, 20, 20, 0x07E0);
//	FillRect(90, 60, 20, 20, 0x001F);

	LCD_Bitmap(0, 0, 320, 240, fondo);
	//FillRect(0, 0, 319, 206, 0x421b);

	//LCD_Print("Hola Mundo", 20, 100, 1, 0x001F, 0xCAB9);

	//LCD_Sprite(int x, int y, int width, int height, unsigned char bitmap[],int columns, int index, char flip, char offset);
	//LCD_Sprite(60,100,32,32,pesaSprite,4,3,0,1);
	//LCD_Sprite(100,100,32,32,pesaSprite,4,2,0,1);

	//LCD_Bitmap(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned char bitmap[]);
	//LCD_Bitmap(0, 0, 320, 240, fondo);

//	for (int x = 0; x < 319; x++) {
//		LCD_Bitmap(x, 116, 16, 16, tile2);
//		LCD_Bitmap(x, 68, 16, 16, tile);
//		LCD_Bitmap(x, 207, 16, 16, tile);
//		LCD_Bitmap(x, 223, 16, 16, tile);
//		x += 15;
//	}

	//Polling para iniciar el juego

	while (flag_start_game==0){

	}

	//FillRect(0, 0, 319, 239, 0x00); // Colocar pantalla de juego
	LCD_Bitmap(0, 0, 320, 240, terreno);

	LCD_Print("J1:", 100, 215, 1, 0xd7, 0x00);
	LCD_Print("J2:", 165, 215, 1, 0xd7, 0x00);

	HAL_Delay(2000);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1) {
			old_x = green_x;
		    old_y = green_y;
		    old_x2 = red_x;
			old_y2 = red_y;
			//oldg1 = g1;

		    switch (cplayer1) {
		        case 1: green_x += 10; break; // derecha
		        case 2: green_x -= 10; break; // izquierda
		        case 3: green_y -= 10; break; // arriba
		        case 4: green_y += 10; break; // abajo
		        default: break; // quieto
		    }
		    switch (cplayer2) {
		    		        case 1: red_x += 10; break; // derecha
		    		        case 2: red_x -= 10; break; // izquierda
		    		        case 3: red_y -= 10; break; // arriba
		    		        case 4: red_y += 10; break; // abajo
		    		        default: break; // quieto
		    		    }
		    CheckCollisionPlayer2();
		    CheckCollisionPlayer1();


		    g1 = UpdateBubble(g1, posg1, i1);
		    i1 = bubbleflag(f, i1);
		    g2 = UpdateBubble(g2, posg2, i2);
		    i2 = bubbleflag(f, i2);
		    g3 = UpdateBubble(g3, posg3, i3);
		    i3 = bubbleflag(f, i3);


		    cplayer1 = 0;
		    cplayer2 = 0;


		    // --- 2. Limpiar el área anterior ---
		    if (old_x != green_x || old_y != green_y) {
		    	FillRect(old_x, old_y, 15, 24, 0x00);
			}

		    if (old_x2 != red_x || old_y2 != red_y) {
		   		    	FillRect(old_x2, old_y2, 15, 24, 0x00);
		   			}

		    // --- 3. Dibujar sprite animado en nueva posición ---
		    LCD_Sprite(green_x, green_y, 15, 24, GreenSprite, 4, frame, flip1, 0);
		    LCD_Sprite(red_x, red_y, 15, 24, RedSprite, 4, frame, flip2, 0);





		    // --- 4. Avanzar frame de animación ---
		    frame++;
		    if (frame >= 3) frame = 0; // ciclo entre 0,1,2

		    // --- 5. Delay para controlar velocidad ---
		    HAL_Delay(100);
		    ct += 1;
		    if(ct == 8){
		    	timer-=1;
		    	ct = 0;
		    }
		    sprintf(ttimer, "%02d", timer);
		    LCD_Print(ttimer, 150, 0, 1, 0xd7, 0x00);
		    if(timer == 0){
		    	while(1);
		    }



//	LCD_Sprite(60,100,15,24,GreenSprite,4,3,0,0);
//	HAL_Delay(200);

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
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

/**
  * @brief DAC Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC_Init(void)
{

  /* USER CODE BEGIN DAC_Init 0 */

  /* USER CODE END DAC_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC_Init 1 */

  /* USER CODE END DAC_Init 1 */

  /** DAC Initialization
  */
  hdac.Instance = DAC;
  if (HAL_DAC_Init(&hdac) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT1 config
  */
  sConfig.DAC_Trigger = DAC_TRIGGER_T6_TRGO;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC_Init 2 */

  /* USER CODE END DAC_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 839;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 9986;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/**
  * @brief TIM10 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM10_Init(void)
{

  /* USER CODE BEGIN TIM10_Init 0 */

  /* USER CODE END TIM10_Init 0 */

  /* USER CODE BEGIN TIM10_Init 1 */

  /* USER CODE END TIM10_Init 1 */
  htim10.Instance = TIM10;
  htim10.Init.Prescaler = 8399;
  htim10.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim10.Init.Period = 9999;
  htim10.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim10.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim10) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM10_Init 2 */

  /* USER CODE END TIM10_Init 2 */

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
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);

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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LCD_CS_Pin|SD_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_RESET_Pin */
  GPIO_InitStruct.Pin = LCD_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(LCD_RESET_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LCD_CS_Pin SD_CS_Pin */
  GPIO_InitStruct.Pin = LCD_CS_Pin|SD_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_DC_Pin */
  GPIO_InitStruct.Pin = LCD_DC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LCD_DC_GPIO_Port, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

//Verifiacion de colisión con el borde del mapa

// --- Función para limitar coordenadas del jugador 1 (verde) ---
// --- Función para limitar coordenadas del jugador 1 (verde) ---
void CheckCollisionPlayer1(void) {
    if (green_x < 0) green_x = 0;
    if (green_x > (MAP_WIDTH - SPRITE_W)) green_x = MAP_WIDTH - SPRITE_W;

    if (green_y < 0) green_y = 0;
    if (green_y > (MAP_HEIGHT - SPRITE_H)) green_y = MAP_HEIGHT - SPRITE_H;
}

void CheckCollisionPlayer2(void) {
    if (red_x < 0) red_x = 0;
    if (red_x > (MAP_WIDTH - SPRITE_W)) red_x = MAP_WIDTH - SPRITE_W;

    if (red_y < 0) red_y = 0;
    if (red_y > (MAP_HEIGHT - SPRITE_H)) red_y = MAP_HEIGHT - SPRITE_H;

    // Colisión contra jugador 2
    if (CheckPlayersCollision(green_x, green_y, SPRITE_W, SPRITE_H,
                              red_x, red_y, SPRITE_W, SPRITE_H)) {
        // Revertir al valor anterior
        green_x = old_x;
        green_y = old_y;
    }

    // Colisión contra jugador 1
    if (CheckPlayersCollision(red_x, red_y, SPRITE_W, SPRITE_H,
                              green_x, green_y, SPRITE_W, SPRITE_H)) {
        // Revertir al valor anterior
        red_x = old_x2;
        red_y = old_y2;
    }


}

// Devuelve 1 si hay colisión, 0 si no
int CheckPlayersCollision(int x1, int y1, int w1, int h1,
                          int x2, int y2, int w2, int h2) {
    if (x1 < x2 + w2 &&
        x1 + w1 > x2 &&
        y1 < y2 + h2 &&
        y1 + h1 > y2) {
        return 1; // hay solapamiento
    }
    return 0;
}


// Buffers globales de recepción (1 byte cada uno)


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART1) {
        uint8_t data1 = rx_data1[0];

        if (flag_start_game == 0 && data1 != 0) {
            flag_start_game = 1; // Encender el juego
        }

        switch (data1) {
            case 'a':
                cplayer1 = 2;
                flip1 = 0;
                break;
            case 'w':
                cplayer1 = 3;
                break;
            case 's':
                cplayer1 = 4;
                break;
            case 'd':
                cplayer1 = 1;
                flip1 = 1;
                break;
        }

        // Re-armar la recepción para el siguiente byte
        HAL_UART_Receive_IT(&huart1, rx_data1, 1);
    }

    else if (huart->Instance == USART3) {
        uint8_t data2 = rx_data2[0];

        switch (data2) {
            case 'j':
                cplayer2 = 2;
                flip2 = 0;
                break;
            case 'i':
                cplayer2 = 3;
                break;
            case 'k':
                cplayer2 = 4;
                break;
            case 'l':
                cplayer2 = 1;
                flip2 = 1;
                break;
        }

        // Re-armar la recepción para el siguiente byte
        HAL_UART_Receive_IT(&huart3, rx_data2, 1);
    }
}


int UpdateBubble(int g1, int pos[], uint8_t i) {
    int oldg1 = g1;


    // Mover hacia arriba
    g1 -= 5;


    // Limpiar sprite anterior
    FillRect(pos[i], oldg1, 14, 16, 0x00);

    // Dibujar sprite nuevo (solo frames 0–2)
    LCD_Sprite(pos[i], g1, 14, 16, BubbleSprite, 4, frame, 0, 0);


    if (CheckPlayersCollision(pos[i], g1, 14, 16,
                                          red_x, red_y, SPRITE_W, SPRITE_H)) {
                    // Revertir al valor anterior
            	LCD_Sprite(pos[i], g1, 14, 16, BubbleSprite, 4, 3, 0, 0);
            	HAL_Delay(20);
            	FillRect(pos[i], g1, 14, 16, 0x00);
            	g1 = 183;
            	f = 1;
            	scorep1 += 700;
            	sprintf(tscorep1, "%d", scorep1);
            	LCD_Print(tscorep1, 120, 215, 1, 0xd7, 0x00);
                }

                // Colisión contra jugador 1
                if (CheckPlayersCollision(pos[i], g1, 14, 16,
                                          green_x, green_y, SPRITE_W, SPRITE_H)) {
                	LCD_Sprite(pos[i], g1, 14, 16, BubbleSprite, 4, 3, 0, 0);
                	HAL_Delay(20);
                	FillRect(pos[i], g1, 14, 16, 0x00);
                	g1 = 183;
                	f = 1;
                	scorep2 += 700;
					sprintf(tscorep2, "%d", scorep2);
					LCD_Print(tscorep2, 185, 215, 1, 0xd7, 0x00);
                }


    // Verificar límites
        if (g1 <= -16) {
            g1 = 183; // reiniciar desde abajo
            f=1;
        }

    return g1;
}
int bubbleflag(uint8_t flag, uint8_t ix){
if(flag==1){
		    	f=0;
		    	ix++;
		    	if(ix>9){
		    		ix=0;
		    	}
		    }
	return ix;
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
	while (1) {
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
