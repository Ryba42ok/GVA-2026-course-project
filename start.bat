@echo off
chcp 1251 >nul
setlocal
rem ================================================================
rem  Трансляция, сборка и запуск контрольного примера GVA-2026
rem  Лежит в корне:  курсач\start.bat
rem                  курсач\GVA-2026\   курсач\tests\
rem  Запуск:  start.bat              - GVA-2026\Debug\input.txt
rem           start.bat <файл.txt>   - любой другой исходник
rem  При любой ошибке трансляции сборка сразу прекращается.
rem ================================================================

cd /d "%~dp0"
set "ROOT=%~dp0GVA-2026"
set "EXE=%ROOT%\Debug\GVA-2026.exe"
set "ASM=%ROOT%\asm"
set "SRC=%ROOT%\Debug\input.txt"
if not "%~1"=="" set "SRC=%~f1"
set "LOG=%SRC%.log"

if not exist "%EXE%" (
    echo [ОШИБКА] Не найден транслятор %EXE%
    echo Соберите проект в Visual Studio ^(Debug, x86^).
    goto error_end
)
if not exist "%SRC%" (
    echo [ОШИБКА] Не найден исходный файл %SRC%
    goto error_end
)

:: ---------- 0. Инструменты Visual Studio (x86) ----------
set "VS_PATH="
for %%E in (Community Professional Enterprise BuildTools) do (
    if exist "%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\Tools\VsDevCmd.bat" set "VS_PATH=%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\Tools\VsDevCmd.bat"
)
if not defined VS_PATH goto no_vs
call "%VS_PATH%" -arch=x86 >nul

:: ---------- 1. Трансляция ----------
echo [1/4] Трансляция %SRC% ...
rem старый assembly.asm удаляем, чтобы не собрать его по ошибке
if exist "%ASM%\assembly.asm" del /q "%ASM%\assembly.asm"
if exist "%ASM%\assembly.obj" del /q "%ASM%\assembly.obj"
if exist "%ASM%\assembly.exe" del /q "%ASM%\assembly.exe"
if exist "%LOG%" del /q "%LOG%"

rem транслятор пишет ../Debug/syntax.txt и ../asm/assembly.asm
rem относительно текущего каталога, поэтому запускаем его из GVA-2026\Debug
pushd "%ROOT%\Debug"
"%EXE%" -in:"%SRC%"
set "RC=%errorlevel%"
popd

rem транслятор при ошибке возвращает -1, поэтому проверяем "не равно 0",
rem а не "if errorlevel 1"; дополнительно смотрим протокол и наличие asm
set "FAILED="
if not "%RC%"=="0" set "FAILED=1"
if exist "%LOG%" findstr /B /C:"ERROR CODE" "%LOG%" >nul && set "FAILED=1"
if not exist "%ASM%\assembly.asm" set "FAILED=1"
if defined FAILED (
    echo.
    echo [ОШИБКА ТРАНСЛЯЦИИ] Код возврата: %RC%
    if exist "%LOG%" findstr /B /C:"ERROR CODE" /C:"MESSAGE" /C:"STRING" "%LOG%"
    echo Протокол: %LOG%
    echo Сборка остановлена.
    goto error_end
)
echo Трансляция выполнена без ошибок.

:: ---------- 2. Ассемблирование (ml) ----------
echo [2/4] Ассемблирование ^(ml^)...
cd /d "%ASM%"
ml /c /coff /nologo assembly.asm
if errorlevel 1 (
    echo [ОШИБКА] Ошибка компиляции ассемблерного кода ^(ml^).
    goto error_end
)

:: ---------- 3. Компоновка (link) ----------
echo [3/4] Компоновка ^(link^)...
link /nologo /subsystem:console assembly.obj
if errorlevel 1 (
    echo [ОШИБКА] Ошибка компоновки исполняемого файла ^(link^).
    goto error_end
)

:: ---------- 4. Запуск ----------
echo.
echo [4/4] Сборка успешно завершена. Запуск assembly.exe
echo ----------------------------------------------------------------
assembly.exe
echo.
echo ----------------------------------------------------------------
goto script_end

:no_vs
echo [ОШИБКА] Инструменты Visual Studio 2022 не найдены.
goto error_end

:error_end
echo.
pause
endlocal
exit /b 1

:script_end
pause
endlocal
exit /b 0
