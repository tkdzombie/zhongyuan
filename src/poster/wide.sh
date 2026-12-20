#!/bin/zsh
set -eu
cd "$(dirname "$0")/../.."
mkdir -p bin test cache log
clang++ -std=c++20 -O${OPT:-3} -ffast-math -fobjc-arc -framework Foundation -framework CoreGraphics -framework ImageIO -framework Metal -framework Accelerate -Wno-deprecated-declarations -Wno-deprecated-anon-enum-enum-conversion -Wno-missing-braces -Wno-c++11-narrowing src/poster/confluence.mm -o bin/confluence
if [[ "${1:-}" == "still" ]]; then
    set -o pipefail
    mkdir -p delivery
    clang++ -std=c++20 -O2 -fobjc-arc -framework Foundation -framework CoreGraphics -framework ImageIO src/finish/still_output.mm -o bin/confluence_output
    bin/confluence -w 7680 -h 4320 -f 4 -n 512 -sm 8192 -tex 2048 -vol 128 -raw 16 | bin/confluence_output 7680 4320 delivery/Confluence_8K.png
    shasum -a 256 delivery/Confluence_8K.png > delivery/Confluence_8K.sha256
fi
