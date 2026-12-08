@echo off
setlocal enabledelayedexpansion
chcp 65001 > nul
cd /d "%~dp0"

:: ---------- 0. Visual Studio tools (x86) ----------
set "VS_PATH="
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat" set "VS_PATH=%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat"
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Professional\Common7\Tools\VsDevCmd.bat" set "VS_PATH=%ProgramFiles%\Microsoft Visual Studio\2022\Professional\Common7\Tools\VsDevCmd.bat"
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\Common7\Tools\VsDevCmd.bat" set "VS_PATH=%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\Common7\Tools\VsDevCmd.bat"

if "%VS_PATH%"=="" goto no_vs
call "%VS_PATH%" -arch=x86

:: ---------- 1. Запуск транслятора GVA-2026.exe ----------
echo [1/4] Запуск транслятора GVA-2026.exe...

"E:\study\curs_project\SE\GVA-2026\Debug\GVA-2026.exe" -in:"E:\study\curs_project\SE\GVA-2026\Debug\input.txt"

if errorlevel 1 (
    echo.
    echo [КРИТИЧЕСКАЯ ОШИБКА] Программа GVA-2026.exe завершилась с ошибкой ^(Код: %errorlevel%^).
    echo Дальнейшая сборка отменена.
    goto error_end
)

:: ---------- 2. Ассемблирование (ml) ----------
echo [2/4] Ассемблирование (ml)...
ml /c /coff /nologo assembly.asm
if errorlevel 1 (
    echo
    echo [ОШИБКА] Ошибка компиляции ассемблерного кода ^(ml^).
    goto error_end
)

:: ---------- 3. Линковка (link) ----------
echo [3/4] Линковка (link)...
link /nologo /subsystem:console /out:assembly.exe /entry:mainCRTStartup assembly.obj StandartLib.lib kernel32.lib ucrtd.lib vcruntimed.lib msvcrtd.lib msvcprtd.lib
if errorlevel 1 (
    echo
    echo [ОШИБКА] Ошибка линковки исполняемого файла ^(link^).
    goto error_end
)

:: ---------- 4. Успешное завершение ----------
echo.
echo [4/4] Сборка успешно завершена! Создан файл assembly.exe.
assembly.exe
goto script_end

:no_vs
echo [КРИТИЧЕСКАЯ ОШИБКА] Инструменты Visual Studio не найдены!
goto error_end

:error_end
echo
echo Сборка прервана из-за ошибок.
pause
endlocal
exit /b 1

:script_end
pause
endlocal
exit /b 0