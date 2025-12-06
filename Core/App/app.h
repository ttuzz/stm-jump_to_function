/*
 * app.h
 * Simple application entrypoints: App_Init and App_Loop
 */
#ifndef APP_H
#define APP_H

#include "main.h"

/* Address where the second application (FLASH_APP) is located.
	Must match the linker script `FLASH_APP` origin. */
#ifndef FLASH_APP_START_ADDRESS
#define FLASH_APP_START_ADDRESS 0x08040000U
#endif

void App_Init(void);
void App_Loop(void);

/* Jump to the application located at FLASH_APP_START_ADDRESS */
void flash_jump_to_app(void);

/* Persistent UART state structure written to RAM at 0x30000000 before jumping.
	 Keep this struct minimal and self-contained (no pointers to buffers).
*/
typedef struct {
	uint32_t Instance; /* USART peripheral base address */
	UART_InitTypeDef Init; /* UART init configuration */
	uint32_t Reserved[4]; /* reserved for future use */
} UART_Persistent_t;

/* Store huart3 state into 0x30000000 so the next image can read it */
void flash_store_uart3_state(void);

#endif /* APP_H */
