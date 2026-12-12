@echo off
rem DEMO AUTOMATICA de BRAWLINK: el personaje juega solo (opcion --demo del juego)
cd /d "%~dp0Codigo\build"
if not exist BRAWLINK.exe (echo Primero compila con compilar_y_ejecutar.bat & pause & exit /b 1)
echo.
echo   DEMO AUTOMATICA DE BRAWLINK
echo   1 = El callejon   2 = La azotea   3 = El dojo   4 = Jefe Kage
echo.
set "N=1"
set /p "N=Que nivel quieres ver (1-4)? [1]: "
start "" BRAWLINK.exe --level %N% --demo
