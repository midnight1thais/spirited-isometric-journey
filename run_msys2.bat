@echo off
setlocal
set PATH=C:\msys64\ucrt64\bin;%PATH%
cd /d C:\Unisinos\EntregaGB_ProgramacaoGrafica

echo Compilando no MSYS2 UCRT64...
g++ main.cpp gl_utils.cpp stb_image.cpp -I. -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lglew32 -lglfw3 -lopengl32 -lgdi32 -o EntregaGB_ProgramacaoGrafica.exe
if errorlevel 1 (
    echo.
    echo Erro na compilacao. Confira se o terminal UCRT64 e as bibliotecas foram instaladas.
    pause
    exit /b 1
)

echo Executando...
EntregaGB_ProgramacaoGrafica.exe
pause
