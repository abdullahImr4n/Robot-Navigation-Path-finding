@echo off
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 (
  echo CMake is required. Install CMake and add it to PATH.
  pause
  exit /b 1
)
cmake -S . -B build -A x64
if errorlevel 1 goto failed
cmake --build build --config Release
if errorlevel 1 goto failed
ctest --test-dir build -C Release --output-on-failure
if errorlevel 1 goto failed
echo Build and tests completed. Run build\Release\RobotNavigation3D.exe
pause
exit /b 0
:failed
echo Build or tests failed. See the messages above.
pause
exit /b 1
