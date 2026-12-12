@echo off
chcp 1251 >nul
setlocal EnableDelayedExpansion
rem ================================================================
rem  Прогон тестов транслятора GVA-2026
rem  Запуск:  run_tests.bat            - все тесты
rem           run_tests.bat lex        - только лексические
rem           run_tests.bat syntax     - только синтаксические
rem           run_tests.bat semantic   - только семантические
rem           run_tests.bat input      - только ошибки параметров/входного файла
rem           run_tests.bat control    - только контрольные примеры
rem  Протоколы каждого теста пишутся в папку tests\_results
rem  Трассировка синтаксического анализа пишется в Debug\syntax.txt
rem ================================================================

cd /d "%~dp0"
set "HERE=%~dp0"
set "EXE=..\Debug\GVA-2026.exe"
set "RES=_results"
set "ONLY=%~1"

if not exist "%EXE%" (
    echo Не найден транслятор %EXE%
    echo Соберите проект в Visual Studio ^(конфигурация Debug, x86^).
    pause
    exit /b 1
)
if not exist "%RES%" mkdir "%RES%"
del /q "%RES%\*" >nul 2>&1

set /a TOTAL=0

if "%ONLY%"=="" goto all
for %%G in (control input lex syntax semantic) do if /i "%ONLY%"=="%%G" goto %%G
echo Неизвестная группа "%ONLY%". Допустимо: control, input, lex, syntax, semantic
exit /b 1

:all
:control
call :title "КОНТРОЛЬНЫЙ ПРИМЕР (все возможности языка)"
call :runfile "0_control\full_features.txt"
if not "%ONLY%"=="" goto finish

:input
call :title "1. ОШИБКИ ПАРАМЕТРОВ И ВХОДНОГО ФАЙЛА (100-115)"
call :header "100: не задан параметр -in"
"%EXE%" | findstr /C:" -> "
call :header "104: слишком длинный параметр -in (больше 299 символов)"
"%EXE%" -in:xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx | findstr /C:" -> "
call :header "110: исходный файл не существует"
"%EXE%" -in:nofile.txt -log:%RES%\110.log >nul
call :showlog "%RES%\110.log"
call :header "112: протокол -log в несуществующем каталоге"
"%EXE%" -in:0_control\full_features.txt -log:no_such_dir\test.log | findstr /C:" -> "
call :header "113: выходной файл -out в несуществующем каталоге"
"%EXE%" -in:0_control\full_features.txt -out:no_such_dir\test.out -log:%RES%\113.log >nul
call :showlog "%RES%\113.log"
call :header "114: нет каталога ..\asm для файла assembly.asm"
set "T114=%TEMP%\gva2026_114\work"
if not exist "!T114!" mkdir "!T114!"
pushd "!T114!"
"!HERE!%EXE%" -in:"!HERE!0_control\full_features.txt" -log:"!HERE!%RES%\114.log" -out:"!HERE!%RES%\114.out" >nul
popd
call :showlog "%RES%\114.log"
call :header "115: исходный файл больше 1 МБ"
call :makebig
"%EXE%" -in:%RES%\big.txt -log:%RES%\115.log >nul
call :showlog "%RES%\115.log"
del /q "%RES%\big.txt" >nul 2>&1
for %%F in (1_input\*.txt) do call :runfile "%%F"
if not "%ONLY%"=="" goto finish

:lex
call :title "2. ЛЕКСИЧЕСКИЕ ОШИБКИ (200-218)"
for %%F in (2_lex\*.txt) do call :runfile "%%F"
if not "%ONLY%"=="" goto finish

:syntax
call :title "3. СИНТАКСИЧЕСКИЕ ОШИБКИ (600-612)"
for %%F in (3_syntax\*.txt) do call :runfile "%%F"
if not "%ONLY%"=="" goto finish

:semantic
call :title "4. СЕМАНТИЧЕСКИЕ ОШИБКИ (401-435)"
for %%F in (4_semantic\*.txt) do call :runfile "%%F"
if not "%ONLY%"=="" goto finish

:finish
rem последним транслируем основной контрольный пример, чтобы
rem Debug\syntax.txt и asm\assembly.asm снова соответствовали ему
if exist "..\Debug\input.txt" (
    "%EXE%" -in:..\Debug\input.txt >nul
)
echo.
echo ================================================================
echo  Выполнено тестов: !TOTAL!.  Протоколы: tests\%RES%
echo ================================================================
pause
exit /b 0

rem ---------------------------------------------------------------
rem  :runfile <файл> - транслирует файл и выводит ошибки из протокола
rem ---------------------------------------------------------------
:runfile
set "F=%~1"
set "N=%~n1"
set "DESC="
for /f "usebackq delims=" %%L in (`findstr /B /C:"$ " "%F%"`) do if not defined DESC set "DESC=%%L"
if defined DESC set "DESC=!DESC:~2!"
set /a TOTAL+=1
echo.
echo ---- [!TOTAL!] %F%
echo      !DESC!
"%EXE%" -in:"%F%" -log:"%RES%\%N%.log" -out:"%RES%\%N%.out" >nul
if !errorlevel! equ 0 (
    echo      РЕЗУЛЬТАТ: ошибок нет, сгенерирован asm\assembly.asm
    goto :eof
)
call :showlog "%RES%\%N%.log"
goto :eof

rem ---------------------------------------------------------------
:showlog
if not exist "%~1" (
    echo      протокол не создан
    goto :eof
)
findstr /B /C:"ERROR CODE" /C:"MESSAGE" /C:"STRING" "%~1"
goto :eof

rem ---------------------------------------------------------------
:header
set /a TOTAL+=1
set "H=%~1"
echo.
echo ---- [!TOTAL!] !H!
goto :eof

rem ---------------------------------------------------------------
:title
echo.
echo ================================================================
echo  %~1
echo ================================================================
goto :eof

rem ---------------------------------------------------------------
rem  :makebig - создаёт файл больше 1 МБ удвоением строки
rem ---------------------------------------------------------------
:makebig
> "%RES%\big.txt" echo declare integer aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa = 1;
for /l %%i in (1,1,14) do (
    copy /b "%RES%\big.txt"+"%RES%\big.txt" "%RES%\big2.txt" >nul
    move /y "%RES%\big2.txt" "%RES%\big.txt" >nul
)
goto :eof
