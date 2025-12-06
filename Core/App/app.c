/*
 * app.c
 * Minimal application code. Kept independent from CubeMX-generated code.
 */
#include "app.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "stm32h7xx.h"
#include "core_cm7.h"

/* huart3 is defined in main.c */
extern UART_HandleTypeDef huart3;


/**
 * @brief   Actually jumps to the user application.
 * @param   void
 * @return  void
 */

typedef void (*fnc_ptr)(void);
void flash_jump_to_app(void)
{
  /* Function pointer to the address of the user application. */
  fnc_ptr jump_to_app;
  jump_to_app = (fnc_ptr)(*(volatile uint32_t*) (FLASH_APP_START_ADDRESS+4u));
  //HAL_RCC_DeInit();
  HAL_DeInit();
  /* Change the main stack pointer. */
  SCB->VTOR = FLASH_APP_START_ADDRESS;
  __set_MSP(*(volatile uint32_t*)FLASH_APP_START_ADDRESS);
  jump_to_app();
}


/* Write a minimal copy of huart3 state into RAM at 0x30000000.
   The stored structure is `UART_Persistent_t` defined in app.h.
*/
void flash_store_uart3_state(void)
{
  UART_Persistent_t s;
  /* Fill fields from huart3 (avoid copying pointers/buffers). */
  s.Instance = (uint32_t)huart3.Instance;
  s.Init = huart3.Init;
  s.Reserved[0] = 0;
  s.Reserved[1] = 0;
  s.Reserved[2] = 0;
  s.Reserved[3] = 0;

  /* Copy the struct to the target RAM address 0x30000000 (D2 RAM). */
  volatile void *dst = (volatile void *)0x30000000U;
  memcpy((void *)dst, &s, sizeof(s));
  /* Make sure write is complete before jumping */
  __DSB();
  __ISB();
}



void App_Init(void)
{
  /* App-level initialization (non-CubeMX). Keep short to avoid init ordering issues. */
  printf("App: Init\r\n");
}

void App_Loop(void)
{
  static uint32_t counter = 0;
  static uint32_t runs = 0;

  /* Demonstration periodic action: run 5 times then jump to the app in FLASH_APP. */
  if (runs < 5)
  {
    printf("BOOT: Loop %lu\r\n", (unsigned long)counter++);
    runs++;
    HAL_Delay(500);
  }
  else
  {
    printf("BOOT: Jumping to FLASH_APP at 0x%08lX\r\n", (unsigned long)FLASH_APP_START_ADDRESS);
    HAL_Delay(50);
    /* Store UART3 state to RAM so the application can pick it up */
    flash_store_uart3_state();
    flash_jump_to_app();
  }
}


