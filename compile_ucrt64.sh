#!/usr/bin/env bash
set -e
cd /c/Unisinos/EntregaGB_ProgramacaoGrafica
g++ main.cpp gl_utils.cpp stb_image.cpp -I. -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lglew32 -lglfw3 -lopengl32 -lgdi32 -o EntregaGB_ProgramacaoGrafica.exe
./EntregaGB_ProgramacaoGrafica.exe
