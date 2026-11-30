@echo off
setlocal
cd /d "%~dp0"

echo A compilar recursos...
windres -i resources.rc -o resources.o
if errorlevel 1 goto erro

echo A compilar o executavel unico...
gcc -O2 -municode -mwindows -I"vendor" -o "OpenCode Wallpaper.exe" native_fundo.c resources.o -lgdiplus -lcomdlg32 -lshell32 -lgdi32 -luser32 -lkernel32 -lole32 -lwindowscodecs -ladvapi32 -lwininet
if errorlevel 1 goto erro

echo.
echo Pronto: OpenCode Wallpaper.exe
echo.
echo Para ativar atualizacao automatica:
echo  1. Edite UPDATE_REPO em native_fundo.c com "usuario/repo"
echo  2. Publicue o exe num GitHub Release com o nome OpenCode Wallpaper.exe
echo  3. Recompile com este script
echo.
exit /b 0

:erro
echo ERRO na compilacao.
exit /b 1
