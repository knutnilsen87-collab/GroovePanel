@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=amd64
cd /d "F:\Groovepanel\plugin"
cmake --preset msvc-x64
if errorlevel 1 exit /b 1
cmake --build --preset msvc-x64 --target GroovePanelFX -j
if errorlevel 1 exit /b 1
cmake --build --preset msvc-x64 --target groove_bench -j
if errorlevel 1 exit /b 1
echo BUILD_OK
