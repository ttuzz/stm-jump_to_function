/*
 * app_func.c
 * Defines `app()` placed at a fixed flash address (0x08020000).
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_gpio.h"
#include "stm32h7xx_hal_uart.h"
#include "main.h"

/* Use the existing UART3 handle from the main application */
extern UART_HandleTypeDef huart3;

/* Export prototypes */
void app(void);
void app2(void);
int app3(int input);

#define LD1_Pin GPIO_PIN_0
#define LD1_GPIO_Port GPIOB
#define LD2_Pin GPIO_PIN_1
#define LD2_GPIO_Port GPIOB

/* Place app1 at 0x08020000 (offset 0x0 in .app_section) */
void __attribute__((section(".app_section.app1"), used, noinline)) app(void)
{
  /* GPIO is already initialized by main, just use it */
   /* Infinite loop - this function doesn't return */
   for (;;)
   {
      //HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
      (void)HAL_UART_Transmit(&huart3, (const uint8_t*)"app1\r\n", 6, HAL_MAX_DELAY);
      HAL_Delay(1000);
   }
}

/* Place app2 at 0x08021000 (offset 0x1000 in .app_section) */
void __attribute__((section(".app_section.app2"), used, noinline)) app2(void)
{
  /* GPIO is already initialized by main, just use it */
   /* Infinite loop - this function doesn't return */
   for (;;)
   {
      //HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
      (void)HAL_UART_Transmit(&huart3, (const uint8_t*)"app2\r\n", 6, HAL_MAX_DELAY);
      HAL_Delay(500);
   }
}

/* Place app3 at 0x08022000 (offset 0x2000 in .app_section) */
/* This function takes an integer, adds 5, and returns it */
int __attribute__((section(".app_section.app3"), used, noinline)) app3(int input)
{
   //char msg[64];
   int result = input + 5;
   
   /* Print input and result */
   //snprintf(msg, sizeof(msg), "bootlooder printf: input=%d, result=%d\r\n", input, result);
   //HAL_UART_Transmit(&huart3, (const uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
   //HAL_Delay(50);
   return result;
}
