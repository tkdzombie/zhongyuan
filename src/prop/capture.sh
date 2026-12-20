#!/bin/zsh
set -eu
cd "$(dirname "$0")/../.."
mkdir -p bin cache/prop
clang++ -std=c++20 -O0 -ffast-math -fobjc-arc -framework Foundation -framework CoreGraphics -framework ImageIO -framework Metal -framework Accelerate -Wno-deprecated-declarations -Wno-deprecated-anon-enum-enum-conversion -Wno-missing-braces -Wno-c++11-narrowing src/prop/extract.mm -o bin/capture_lotus
bin/capture_lotus
