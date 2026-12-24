/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "fatfs.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

SD_HandleTypeDef hsd1;

/* USER CODE BEGIN PV */
char fileName[32] = {0};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SDMMC1_SD_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
//uint32_t fileSystem;
//uint32_t filetest;
// uint8_t filetext[12] = "I Love STM32"; //Текстовый
// uint32_t testbyte;

//  FATFS fileSystem; // объект файловой системы для
////  //взаимодействия с диском
//  FIL filetest; // объект, описывающий файл
//  uint8_t filetext[12] = "I Love STM32"; //Текстовый
//  //буфер
//  UINT testbyte; //Количество записываемых байт
//  FRESULT result; //Переменная, для хранения
//// uint32_t result;

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
  int32_t timeout;
/* USER CODE END Boot_Mode_Sequence_0 */

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
  /* Wait until CPU2 boots and enters in stop mode or timeout*/
  timeout = 0xFFFF;
  while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0));
  if ( timeout < 0 )
  {
  Error_Handler();
  }
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
/* USER CODE BEGIN Boot_Mode_Sequence_2 */
/* When system initialization is finished, Cortex-M7 will release Cortex-M4 by means of
HSEM notification */
/*HW semaphore Clock enable*/
__HAL_RCC_HSEM_CLK_ENABLE();
/*Take HSEM */
HAL_HSEM_FastTake(HSEM_ID_0);
/*Release HSEM in order to notify the CPU2(CM4)*/
HAL_HSEM_Release(HSEM_ID_0,0);
/* wait until CPU2 wakes up from stop mode */
timeout = 0xFFFF;
while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0));
if ( timeout < 0 )
{
Error_Handler();
}
/* USER CODE END Boot_Mode_Sequence_2 */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SDMMC1_SD_Init();
  HAL_SD_InitCard(&hsd1);
  MX_FATFS_Init();
  /* USER CODE BEGIN 2 */
//  uint8_t dst2[512] = {0};   // Массив для второй FAT
//  uint32_t fat1_sector = 3006;   // Адрес первой FAT
//  uint32_t fat_size = 14881;     // Размер одной FAT
//  uint32_t fat2_sector = fat1_sector + fat_size; // Адрес второй FAT (17887)
//  uint32_t cat = 0;


//   //Читаем второй сектор FAT
//  HAL_SD_ReadBlocks(&hsd1, dst2, cat, 1, 1000);
//
//  HAL_SD_WriteBlocks(&hsd1, dst2, cat, 1, 1000);
//
//  HAL_SD_ReadBlocks(&hsd1, dst2, cat, 1, 1000);
//
//  // Ждем завершения операции
//  while (HAL_SD_GetCardState(&hsd1) != HAL_SD_CARD_TRANSFER)
//  {
//  }


//  FATFS fileSystem; // объект файловой системы для
////  //взаимодействия с диском
//  FIL filetest; // объект, описывающий файл
//  uint8_t filetext[12] = "I Love STM32"; //Текстовый
//  //буфер
//  UINT testbyte; //Количество записываемых байт
//  FRESULT result; //Переменная, для хранения
////  результата выполнения функций. Понадобится при отладке
////  программы
//
//  if(f_mount(&fileSystem, SDPath, 1) == FR_OK) //Монтирование
//  //рабочей области
//   {
//   uint8_t path[13] = "test.txt"; //Объявление строки,
//  //содержащей имя файла
//   path[12] = '\0'; //Задание атрибута конца строки
//   result = f_open(&filetest, (char*)path, FA_WRITE |
//  FA_CREATE_ALWAYS); //Открытие файла
//   result = f_write(&filetest, filetext, 12, &testbyte); //Запись
//  //данных в файл
//   result = f_close(&filetest); //Закрытие файла
//   }
//
//  FATFS fs;
//    FIL file;
//    UINT bytes_read;
//    FRESULT res;
//    uint8_t buffer[512];
//
//    // 1. Монтируем файловую систему
//    res = f_mount(&fs, "", 1);
//    if (res != FR_OK) { /* ошибка */ }
//
//    // 2. Открываем файл
//    res = f_open(&file, "test.txt", FA_READ);
//    if (res != FR_OK) { /* ошибка */ }
//
//    // 3. Читаем 512 байт
//    res = f_read(&file, buffer, sizeof(buffer), &bytes_read);
//    if (res != FR_OK) { /* ошибка */ }
//
//    // 4. Закрываем файл
//    f_close(&file);
//
//    // 5. Размонтируем
//    f_mount(NULL, "", 0);




//  FATFS fileSystem;          // структура файловой системы
//  FIL filetest;              // структура файла
//  UINT testbyte;             // количество прочитанных/записанных байт
//  FRESULT result;            // результат выполнения функций
//
//  uint8_t bmp[30054];        // массив размером 30054 байта
//
//  // 1. Монтирование диска
//  if (f_mount(&fileSystem, SDPath, 1) == FR_OK)
//  {
//      // 2. Открываем файл red.bmp для чтения
//      result = f_open(&filetest, "red.bmp", FA_READ);
//      if (result == FR_OK)
//      {
//          // Чтение по 512 байт со сдвигом
//          uint32_t offset = 0;
//          while (offset < 30054)
//          {
//              // Для последнего блока читаем остаток (30054 % 512 = 358)
//              UINT len = (30054 - offset > 512) ? 512 : (30054 - offset);
//              result = f_read(&filetest, bmp + offset, len, &testbyte);
//              offset += testbyte;
//          }
//          // Закрытие файла (п.55)
//          f_close(&filetest);
//      }
//
//      // 3. Рисуем квадрат в массиве
//      // Исходное изображение красное (100x100), рисуем квадрат 20x20 синего цвета
//      // В BMP порядок байт: BLUE, GREEN, RED
//      for (int y = 40; y < 60; y++)
//      {
//          for (int x = 40; x < 60; x++)
//          {
//              int bmp_y = 99 - y; // BMP хранится снизу вверх
//              uint32_t off = 54 + (bmp_y * 100 + x) * 3;
//              bmp[off + 0] = 0xFF; // BLUE
//              bmp[off + 1] = 0x00; // GREEN
//              bmp[off + 2] = 0x00; // RED
//          }
//      }
//
//      // 4. Закрываем и открываем заново для записи
//      result = f_open(&filetest, "red.bmp", FA_WRITE | FA_CREATE_ALWAYS);
//      if (result == FR_OK)
//      {
//          // Запись по 512 байт со сдвигом
//          uint32_t offset = 0;
//          while (offset < 30054)
//          {
//              UINT len = (30054 - offset > 512) ? 512 : (30054 - offset);
//              result = f_write(&filetest, bmp + offset, len, &testbyte);
//              offset += testbyte;
//          }
//          // Закрытие файла
//          f_close(&filetest);
//      }
//
//      // Размонтирование
//      f_mount(NULL, SDPath, 0);
//  }




  FATFS fileSystem;
  FIL filetest;
  UINT testbyte;
  FRESULT result;

  char taskLine[64] = {0};
  uint8_t bmp[30054];

  // 1. Монтирование диска
  if (f_mount(&fileSystem, "0:/", 1) == FR_OK)
	  HAL_Delay(100);
  {
      // 2. Чтение LAB3.txt
      result = f_open(&filetest, "LAB3.txt", FA_READ);
      if (result == FR_OK)
      {
          result = f_read(&filetest, taskLine, sizeof(taskLine) - 1, &testbyte);
          taskLine[testbyte] = '\0';
          f_close(&filetest);
      }

      // 3. Парсинг строки ""
      char fileName[32] = {0};
      char colorChar = 'K';
      int startX = 0;
      int startY = 0;

      int i = 0, part = 0;
      char *p = taskLine;
      while (*p && part < 4)
      {
          if (*p == ',')
          {
              part++;
              p++;
              continue;
          }
          if (part == 0)      fileName[i++] = *p;
          else if (part == 1) colorChar = *p;
          else if (part == 2) startX = startX * 10 + (*p - '0');
          else if (part == 3) startY = startY * 10 + (*p - '0');
          p++;
      }
      fileName[i] = '\0';

////      / Чтение BMP по 512 байт со сдвигом (методичка, п.55)
//      uint32_t offset = 0;
//      while (offset < 30054)
//      {
//          UINT len = (30054 - offset > 512) ? 512 : (30054 - offset);
//          result = f_read(&filetest, bmp + offset, len, &testbyte);
//
//          if (result != FR_OK || testbyte == 0)
//          {
//              // Ошибка чтения — выходим, чтобы не зациклиться
//              __NOP();
//              break;
//          }
//          offset += testbyte;
//      }



      // 4. Чтение выбранного BMP
      result = f_open(&filetest, fileName, FA_READ);
      if (result == FR_OK)
      {
          uint32_t offset = 0;
          while (offset < 30054)
          {
              UINT len = (30054 - offset > 512) ? 512 : (30054 - offset);
              result = f_read(&filetest, bmp + offset, len, &testbyte);
              offset += testbyte;
          }
          f_close(&filetest);
      }

      // 5. Выбор цвета (BGR)
      // --- ЭТАП РИСОВАНИЯ КВАДРАТА 30x30 (в стиле задания 55) ---

      // Ограничиваем координаты, чтобы квадрат не вышел за 100x100
      if (startX < 0)  startX = 0;
      if (startY < 0)  startY = 0;
      if (startX > 70) startX = 70;
      if (startY > 70) startY = 70;

      // Определяем цвет (B, G, R) по букве из LAB3.txt
      uint8_t B = 0, G = 0, R = 0;
      switch (colorChar)
      {
          case 'R': R = 0xFF; G = 0x00; B = 0x00; break;
          case 'G': R = 0x00; G = 0xFF; B = 0x00; break;
          case 'B': R = 0x00; G = 0x00; B = 0xFF; break;
          case 'W': R = 0xFF; G = 0xFF; B = 0xFF; break;
          case 'K': R = 0x00; G = 0x00; B = 0x00; break;
          case 'Y': R = 0xFF; G = 0xFF; B = 0x00; break;
          default:  R = 0x00; G = 0x00; B = 0x00; break;
      }

      // Рисуем квадрат 30x30 (аналог цикла из задания 55)
      for (int y = startY; y < startY + 30; y++)
      {
          for (int x = startX; x < startX + 30; x++)
          {
              int bmp_y = 99 - y; // BMP хранится снизу вверх
              uint32_t off = 54 + (bmp_y * 100 + x) * 3;
              bmp[off + 0] = B; // BLUE
              bmp[off + 1] = G; // GREEN
              bmp[off + 2] = R; // RED
          }
      }

      // 7. Запись BMP обратно
      result = f_open(&filetest, fileName, FA_WRITE | FA_CREATE_ALWAYS);
      if (result == FR_OK)
      {
          uint32_t offset = 0;
          while (offset < 30054)
          {
              UINT len = (30054 - offset > 512) ? 512 : (30054 - offset);
              result = f_write(&filetest, bmp + offset, len, &testbyte);
              offset += testbyte;
          }
          f_close(&filetest);
          HAL_Delay(100);
      }

      // 8. Размонтирование
      f_mount(NULL, "0:/", 0);
  }

  uint8_t dst2[512] = {0};
  HAL_SD_ReadBlocks(&hsd1, dst2, 0, 1, 1000);

  HAL_SD_ReadBlock(&hsd1,dst2,0,67,67);
  HAL_SD_WriteBlock(&hsd1,dst,add,1,1000);
  //DrawSquareFromTask();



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

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);
  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 10;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV16;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV1;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SDMMC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SDMMC1_SD_Init(void)
{

  /* USER CODE BEGIN SDMMC1_Init 0 */

  /* USER CODE END SDMMC1_Init 0 */

  /* USER CODE BEGIN SDMMC1_Init 1 */

  /* USER CODE END SDMMC1_Init 1 */
  hsd1.Instance = SDMMC1;
  hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
  hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
  hsd1.Init.BusWide = SDMMC_BUS_WIDE_4B;
  hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;
  hsd1.Init.ClockDiv = 20;
  hsd1.Init.TranceiverPresent = SDMMC_TRANSCEIVER_NOT_PRESENT;
  if (HAL_SD_Init(&hsd1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SDMMC1_Init 2 */

  /* USER CODE END SDMMC1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();

}

/* USER CODE BEGIN 4 */


//// Вспомогательная функция: получить код цвета из буквы (в порядке BGR для BMP)
//static void GetBGR(char c, uint8_t *B, uint8_t *G, uint8_t *R)
//{
//    switch (c)
//    {
//        case 'R': *R = 0xFF; *G = 0x00; *B = 0x00; break; // Красный
//        case 'G': *R = 0x00; *G = 0xFF; *B = 0x00; break; // Зелёный
//        case 'B': *R = 0x00; *G = 0x00; *B = 0xFF; break; // Синий
//        case 'W': *R = 0xFF; *G = 0xFF; *B = 0xFF; break; // Белый
//        case 'K': *R = 0x00; *G = 0x00; *B = 0x00; break; // Чёрный
//        case 'Y': *R = 0xFF; *G = 0xFF; *B = 0x00; break; // Жёлтый
//        default:  *R = 0x00; *G = 0x00; *B = 0x00; break; // По умолчанию чёрный
//    }
//}
//
//// Основная функция задания
//void DrawSquareFromTask(void)
//{
//    FATFS fileSystem;
//    FIL filetest;
//    UINT testbyte;
//    FRESULT result;
//
//    char taskLine[64] = {0};   // строка из LAB3.txt
//    uint8_t bmp[30054];        // массив под BMP 100x100 RGB24
//
//    // 1. Монтирование диска
//    if (f_mount(&fileSystem, SDPath, 1) == FR_OK)
//    {
//        // 2. Чтение текстового файла LAB3.txt
//        result = f_open(&filetest, "LAB3.txt", FA_READ);
//        if (result == FR_OK)
//        {
//            result = f_read(&filetest, taskLine, sizeof(taskLine) - 1, &testbyte);
//            taskLine[testbyte] = '\0'; // завершающий ноль
//            f_close(&filetest);
//        }
//
//        // 3. Парсинг строки вида "BMP1.bmp,R,50,40"
//        char fileName[32] = {0};
//        char colorChar = 'K';
//        int startX = 0;
//        int startY = 0;
//
//        // Разбиваем по запятым
//        int i = 0, part = 0;
//        char *p = taskLine;
//        while (*p && part < 4)
//        {
//            if (*p == ',')
//            {
//                part++;
//                p++;
//                continue;
//            }
//            if (part == 0)      fileName[i++] = *p;
//            else if (part == 1) colorChar = *p;
//            else if (part == 2) startX = startX * 10 + (*p - '0');
//            else if (part == 3) startY = startY * 10 + (*p - '0');
//            p++;
//        }
//        fileName[i] = '\0';
//
//        // 4. Открываем нужный BMP для чтения
//        result = f_open(&filetest, fileName, FA_READ);
//        if (result == FR_OK)
//        {
//            // Чтение по 512 байт со сдвигом (как требует методичка)
//            uint32_t offset = 0;
//            while (offset < 30054)
//            {
//                UINT len = (30054 - offset > 512) ? 512 : (30054 - offset);
//                result = f_read(&filetest, bmp + offset, len, &testbyte);
//                offset += testbyte;
//            }
//            f_close(&filetest);
//        }
//
//        // 5. Рисуем квадрат 30x30
//        uint8_t B, G, R;
//        GetBGR(colorChar, &B, &G, &R);
//
//        for (int y = startY; y < startY + 30 && y < 100; y++)
//        {
//            for (int x = startX; x < startX + 30 && x < 100; x++)
//            {
//                int bmp_y = 99 - y; // BMP хранится снизу вверх
//                uint32_t off = 54 + (bmp_y * 100 + x) * 3;
//                bmp[off + 0] = B;
//                bmp[off + 1] = G;
//                bmp[off + 2] = R;
//            }
//        }
//
//        // 6. Открываем заново для записи и пишем по 512 байт
//        result = f_open(&filetest, fileName, FA_WRITE | FA_CREATE_ALWAYS);
//        if (result == FR_OK)
//        {
//            uint32_t offset = 0;
//            while (offset < 30054)
//            {
//                UINT len = (30054 - offset > 512) ? 512 : (30054 - offset);
//                result = f_write(&filetest, bmp + offset, len, &testbyte);
//                offset += testbyte;
//            }
//            f_close(&filetest);
//        }
//
//        // 7. Размонтирование
//        f_mount(NULL, SDPath, 0);
//    }
//}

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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
