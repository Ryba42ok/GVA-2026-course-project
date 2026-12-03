@echo off
setlocal
cd /d "%~dp0"

rem ---------- 0. Visual Studio tools (x86) ----------
set "VS_PATH="
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat" set "VS_PATH=%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat"
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Professional\Common7\Tools\VsDevCmd.bat" set "VS_PATH=%ProgramFiles%\Microsoft Visual Studio\2022\Professional\Common7\Tools\VsDevCmd.bat"
if exist "%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\Common7\Tools\VsDevCmd.bat" set "VS_PATH=%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\Common7\Tools\VsDevCmd.bat"
if not defined VS_PATH goto no_vs
call "%VS_PATH%" -arch=x86

start "" /wait "E:\study\curs_project\SE\GVA-2026\Debug\GVA-2026.exe" -in:"E:\study\curs_project\SE\GVA-2026\Debug\input.txt"

echo [3/5] ml
ml /c /coff /nologo assembly.asm

echo [4/5] link
link /nologo /subsystem:console  /out:assembly.exe /entry:mainCRTStartup assembly.obj StandartLib.lib kernel32.lib ucrtd.lib vcruntimed.lib msvcrtd.lib msvcprtd.lib

pause
endlocal