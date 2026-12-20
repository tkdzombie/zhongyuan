#!/bin/zsh
set -eu
cd "$(dirname "$0")/../.."
mkdir -p bin
if [[ ! -x bin/native || src/qa/native.mm -nt bin/native ]];then
  clang++ -std=c++20 -O2 -fobjc-arc -Wno-deprecated-declarations -framework Foundation -framework AVFoundation -framework CoreMedia -framework AudioToolbox -framework CoreGraphics src/qa/native.mm -o bin/native
fi
bin/native "$@"
