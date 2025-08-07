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
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Com_Debug.h"
#include "Com_Util.h"
#include "Int_DS3553.h"
#include "Int_AT6558R.h"
#include "Int_QS100.h"
#include "Int_LLCC68.h"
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

// 获取 GPS 的有效信息 (得到 $GNRMC 及之后的信息)
void Get_Location_Info(void)
{
  uint8_t *gps_rmc = NULL; // 定位信息中的 RMC 部分
  uint8_t status = 0;      // 用来保存GPS信息的状态 A:有效 V:无效

  // 1 保证信息的有效
  do  // 如果 status 不是 'A' ,则一直循环
  {
    Int_AT6558R_GetGPSInfo(); // 获取 GPS 信息 ,存放在 g_full_gps_info 数组中

    // 提取 定位信息中的 RMC 部分
    // gps_rmc = (uint8_t *)strstr((char *)g_full_gps_info, "$GNRMC");
    gps_rmc = "$GNRMC,062405.000,A,3028.10517,N,11423.55259,E,0.00,0.00,020825,,,A,V*02";
    // 提取 RMC 中的定位状态
    // 有效数据：$GNRMC,062405.000,A,3028.10517,N,11423.55259,E,0.00,0.00,020825,,,A,V*02
    // 无效数据：$GNRMC,,V,,,,,,,,,,N,V*37
    sscanf((char *)gps_rmc, "$GNRMC,%*[^,],%c", &status); // %*[^,]: 跳过第一个逗号前的所有字符（时间字段），* 表示不存储该匹配结果
                                                                   // %c: 读取状态字符并存储到 status 变量中
  } while (status != 'A');
  DEBUG_PRINTLN("--------------------------");
  DEBUG_PRINTLN("GPS $GNRMC--> info : %s",gps_rmc);
  DEBUG_PRINTLN("GPS status : %c",status);

  // 2 提取有效信息 (提取出 经纬度/方向,时间,日期)
  // 2.1 定义变量 保存提取到的有效信息  
  double lat;         //纬度
  uint8_t lat_dir;    //纬度方向
  double lon;         //经度
  uint8_t lon_dir;    //经度方向
  uint8_t time[7];    //时间 时:分:秒 (UTC 时间)
  uint8_t date[7];    //日期 日-月-年
  // 2.2 从定位信息中提取经纬度、方向、时间和日期
  // $GNRMC,062405.000,A,3028.10517,N,11423.55259,E,0.00,0.00,020825,,,A,V*02
  sscanf((char *)gps_rmc,"$GNRMC,%6c.%*5c,%lf,%c,%lf,%c,%*lf,%*lf,%6c",
                                time,&lat,&lat_dir,&lon,&lon_dir,date);

  // 3 处理时间和日期信息
  // 3.1 将信息处理成 YYYY-MM-DD HH:MM:SS 格式 (UTC 时间)
  uint8_t datatime[20] = {0}; 
  sprintf((char *)datatime,"20%c%c-%c%c-%c%c %c%c:%c%c:%c%c",date[4],date[5],date[2],date[3],date[0],date[1],time[0],time[1],time[2],time[3],time[4],time[5]);
  DEBUG_PRINTLN("UTC time : %s",datatime);
  // 3.2 将 UTC时间 转换为本地时间 (北京时间)
  Com_UTC2LocalTime(datatime, datatime);
  DEBUG_PRINTLN("local time : %s",datatime);

  // 4 处理经纬度信息
  // 4.1 处理纬度信息 ddmm.mmmm 转换为 dd.mmmmmm (3028.10517 -> 30.2810517)
  lat = (uint8_t)(lat / 100) + (lat - (uint8_t)(lat / 100) * 100) / 60;
  // 4.2 处理经度信息 ddmm.mmmm 转换为 dd.mmmmmm
  lon = (uint8_t)(lon / 100) + (lon - (uint8_t)(lon / 100) * 100) / 60;
  // 4.3 打印经纬度信息
  DEBUG_PRINTLN("lat : %f,%c",lat,lat_dir);
  DEBUG_PRINTLN("lon : %f,%c",lon,lon_dir);
  DEBUG_PRINTLN("--------------------------");
  
  // // 拼接所有信息
  // char gps_info[256] = {0};
  // sprintf(gps_info,"lat: %f,%c,lon: %f,%c,time: %s",lat,lat_dir,lon,lon_dir,datatime);
  // // QS100 向服务器发送数据
  // Int_QS100_SendSeverData((uint8_t *)gps_info, strlen(gps_info));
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
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */

  DEBUG_PRINTLN("Location Project Start! \n");

  // Int_QS100_Init();
  // QS100 向服务器发送数据
  // Int_QS100_SendSeverData((uint8_t *)"Hello World!", 11);

  // Int_DS3553_Init();  // DS3553计步器 初始化
  // Int_AT6558R_Init(); // AT6558R GPS 初始化
  // 获取GPS的数据信息
  // Get_Location_Info();

  // LLCC68 初始化
  Int_LLCC68_Init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    /* USER CODE BEGIN 3 */
    // 每隔 1s 打印 步数信息
    // DEBUG_PRINTLN("%d", Int_DS3553_GetSteps());
    // Com_Delay_ms(1000);

    // LLCC68 发送数据
    Int_LLCC68_SendData((uint8_t *)"Hello World! Im LLCC68!", 23);
    Com_Delay_ms(2000);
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
