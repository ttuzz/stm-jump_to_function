@echo off
rem build.bat - build project only (no automatic debug/GDB steps)
rem Usage:
rem   build.bat          -> build with default flags
rem   build.bat clean    -> run "make clean" then build

setlocal
set MAKE_FLAGS=-j12

rem Ensure we run from the script directory (project root) so relative paths in the Makefile work
pushd "%~dp0" >nul

if /I "%1"=="clean" (
  echo Running make clean...
  make clean
  if errorlevel 1 (
    echo Clean failed.
    popd >nul
    pause
    exit /b %errorlevel%
  )
)

echo Building project (make %MAKE_FLAGS% all)...
make %MAKE_FLAGS% all
if errorlevel 1 (
  echo.
  echo Build failed.
  popd >nul
  pause
  exit /b %errorlevel%
)

echo.
echo Build succeeded: jump_and_share_ram.elf
echo Output: jump_and_share_ram.elf

popd >nul

endlocal
