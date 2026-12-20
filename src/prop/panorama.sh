#!/bin/zsh
set -eu
cd "$(dirname "$0")/../.."
mkdir -p bin cache/lamps
clang++ -std=c++20 -O3 -ffast-math -fobjc-arc -framework Foundation -framework CoreGraphics -framework ImageIO -framework Metal -framework Accelerate -Wno-deprecated-declarations -Wno-deprecated-anon-enum-enum-conversion -Wno-missing-braces -Wno-c++11-narrowing src/prop/river.mm -o bin/river
bin/river -w 1600 -h 1248 -sm 4096 -tex 1536 -vol 60 -n 160 -count 6 -o cache/lamps/city_
