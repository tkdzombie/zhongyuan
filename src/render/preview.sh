#!/bin/zsh
set -euo pipefail
cd "$(dirname "$0")/../.."
export PATH="/opt/homebrew/bin:$PATH"
mkdir -p test log
if [[ $OSTYPE == darwin* && -x /opt/homebrew/bin/ffmpeg ]];then
  encode=(/opt/homebrew/bin/ffmpeg)
else
  encode=(bin/ffmpeg)
fi
name=${1:-D}
start=${2:-2880}
count=${3:-960}
samples=${4:-16}
width=${5:-1440}
height=${6:-604}
bin/yideng -w "$width" -h "$height" -tex 1024 -sm 2048 -vol 26 -f "$start" -count "$count" -n "$samples" -raw 8 | \
"${encode[@]}" -hide_banner -loglevel error -nostdin -y -filter_threads 2 -f rawvideo -pix_fmt rgba -s "${width}x${height}" -framerate 24 -i pipe:0 -vf "scale=out_color_matrix=bt709:in_range=full:out_range=tv:flags=lanczos+accurate_rnd,format=yuv420p" -c:v libx264 -preset veryfast -threads 4 -crf 15 -color_range tv -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart -an "test/${name}.mp4"
