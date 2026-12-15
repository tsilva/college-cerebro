#!/bin/sh
# Reconstruction, 2026. Invoke from this folder, with output in a temporary directory.
set -eu
src='../original/cerebro-0.3.2'
img='../original/imagem'
# Copy only to handle the historical "imagem.h" vs "Imagem.h" spelling
# on case-sensitive filesystems. The recovered sources stay untouched.
mkdir -p "$1/include"
cp "$img/Imagem.h" "$1/include/imagem.h"
clang++ -O3 -std=c++17 -fPIC -shared -funsigned-char -Wno-invalid-source-encoding \
  -Wno-nonportable-include-path -I"$img" -I"$src" -I"$1/include" bridge.cpp \
  "$img/Imagem.cpp" "$src/Camada.cpp" "$src/Neuronio.cpp" "$src/RedeNeuronal.cpp" \
  -o "$1/bridge.so"
