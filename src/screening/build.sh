#!/bin/zsh
set -eu
cd "$(dirname "$0")/../.."
mkdir -p bin cache log test
clang++ -std=c++20 -O${OPT:-2} -ffast-math -fobjc-arc -framework Foundation -framework CoreGraphics -framework ImageIO -framework Metal -framework Accelerate -Wno-deprecated-declarations -Wno-deprecated-anon-enum-enum-conversion -Wno-missing-braces -Wno-c++11-narrowing src/screening/cover.mm -o bin/cover
