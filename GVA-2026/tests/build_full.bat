@echo off
chcp 1251 >nul
setlocal
rem ================================================================
rem  Трансляция, сборка и запуск программы на GVA-2026
rem  Запуск:  build_full.bat                 - 0_control\full_features.txt
rem           build_full.bat <файл.txt>      - любой другой исходник
rem ================================================================
cd /d "%~dp0"
set "SRC=%~1"
if "%SRC%"=="" set "SRC=0_control\full_features.txt"
if not exist "_results" mkdir "_results"

echo [1/4] Трансляция %SRC% ...
"..\Debug\GVA-2026.exe" -in:"%SRC%" -log:"_results\build.log" -out:"_results\build.out"
if %errorlevel% neq 0 (
    echo Трансляция завершилась с ошибками:
    findstr /B /C:"ERROR CODE" /C:"MESSAGE" /C:"STRING" "_results\build.log"
    goto fail
)

set "VS_PATH="
for %%E in (Community Professional Enterprise BuildTools) do (
    if exist "%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\Tools\VsDevCmd.bat" set "VS_PATH=%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\Tools\VsDevCmd.bat"
)
if not defined VS_PATH (
    echo Не найдены инструменты Visual Studio 2022 ^(VsDevCmd.bat^).
    goto fail
)
call "%VS_PATH%" -arch=x86 >nul
cd /d "%~dp0..\asm"

echo [2/4] Ассемблирование ^(ml^) ...
ml /c /coff /nologo assembly.asm
if errorlevel 1 goto fail

echo [3/4] Компоновка ^(link^) ...
link /nologo /subsystem:console assembly.obj
if errorlevel 1 goto fail

echo [4/4] Запуск assembly.exe
echo ----------------------------------------------------------------
assembly.exe
echo.
echo ----------------------------------------------------------------
pause
exit /b 0

:fail
echo Сборка прервана.
pause
exit /b 1
