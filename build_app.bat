@echo off
rem Build the small app image that will be placed at 0x08020000
setlocal
set SDK=%~dp0
rem Adjust paths to your toolchain as necessary; this mirrors the main project's compile flags
set INCLUDES=-I"%~dp0Core\Inc" -I"%~dp0Drivers\STM32H7xx_HAL_Driver\Inc" -I"%~dp0Drivers\STM32H7xx_HAL_Driver\Inc\Legacy" -I"%~dp0Drivers\CMSIS\Device\ST\STM32H7xx\Include" -I"%~dp0Drivers\CMSIS\Include"
set CFLAGS=-mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard -g -O0 -DSTM32H753xx -DUSE_HAL_DRIVER -DDEBUG -std=gnu11 --specs=nano.specs -ffunction-sections -fdata-sections

arm-none-eabi-gcc %CFLAGS% %INCLUDES% -c "%~dp0Core\App\app_func.c" -o "%~dp0Core\App\app_func.o"
arm-none-eabi-gcc %CFLAGS% %INCLUDES% -c "%~dp0Core\App\app_vector.c" -o "%~dp0Core\App\app_vector.o"

arm-none-eabi-ld -T "%~dp0STM32H753ZITX_APP.ld" -o "%~dp0Core\App\app.elf" "%~dp0Core\App\app_vector.o" "%~dp0Core\App\app_func.o"
arm-none-eabi-objcopy -O binary "%~dp0Core\App\app.elf" "%~dp0Core\App\app.bin"
if %errorlevel% neq 0 pause
endlocal
