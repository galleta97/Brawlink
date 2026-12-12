@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0Codigo"
for /f "usebackq delims=" %%p in (`powershell -NoProfile -Command "[Environment]::GetEnvironmentVariable('Path','Machine')+';'+[Environment]::GetEnvironmentVariable('Path','User')"`) do set "PATH=%%p"
set "LOG=%~dp0prueba_bd_log.txt"
set "CAP=%~dp0capturas"
echo === PRUEBA BD %date% %time% === > "%LOG%"
cmake --build build --target BRAWLINK >> "%LOG%" 2>&1
if errorlevel 1 ( echo ERROR AL COMPILAR >> "%LOG%" & exit /b 1 )
echo COMPILADO OK >> "%LOG%"
cd /d "%~dp0Codigo\build"
set "E=BRAWLINK.exe"
call :run bd_nivel1  --level 1 --demo --profile Renzo --quit-after 100 --shot-every 6
call :run bd_ranking --scene ranking  --profile Renzo --quit-after 3 --shot-every 1.5
mkdir "%CAP%\datos" 2>nul
copy /y "%APPDATA%\Brawlink\brawlink.db" "%CAP%\datos\" >> "%LOG%" 2>&1
echo FIN PRUEBA >> "%LOG%"
exit /b 0
:run
set "N=%1"
shift
set "ARGS="
:loop
if "%~1"=="" goto go
set "ARGS=!ARGS! %1"
shift
goto loop
:go
echo --- %N% !ARGS! >> "%LOG%"
start "" /wait %E% !ARGS! --shots "%CAP%\%N%"
echo     salida %errorlevel% >> "%LOG%"
exit /b 0
