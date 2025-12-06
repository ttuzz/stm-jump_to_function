@echo off
rem build_and_debug.bat - build project and optionally launch GDB client
rem Usage:
rem   build_and_debug.bat          -> only build
rem   build_and_debug.bat gdb      -> build, then start arm-none-eabi-gdb and run commands in gdb_cmds.gdb

setlocal
set MAKE_FLAGS=-j12

echo Building project...
make %MAKE_FLAGS% all
if errorlevel 1 (
  echo.
  echo Build failed.
  pause
  exit /b %errorlevel%
)

echo.
echo Build succeeded: jump_and_share_ram.elf
echo.
echo Next steps:
echo  - Start your GDB server for the probe (e.g. ST-LINK gdb server or OpenOCD) and make it listen on port 3333.
echo  - Then run this script again with the 'gdb' argument to start the GDB client and connect to the target.
echo.

if /I "%1"=="gdb" (
  if not exist "jump_and_share_ram.elf" (
    echo ELF not found: jump_and_share_ram.elf
    exit /b 1
  )
  echo Launching GDB client and applying commands from gdb_cmds.gdb
  arm-none-eabi-gdb -q jump_and_share_ram.elf -x gdb_cmds.gdb
)

endlocal
