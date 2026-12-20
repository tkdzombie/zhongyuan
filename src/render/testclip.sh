#!/bin/zsh
set -euo pipefail
cd "$(dirname "$0")/../.."
export PATH="/opt/homebrew/bin:$PATH"
mkdir -p test
src/render/compile.sh
bin/yideng -n 32 -mode 2 -w 1920 -h 804 -f 93 -o test/check_model_
bin/yideng -n 32 -w 1920 -h 804 -f 93 -o test/check_frame_
bin/yideng -n 48 -w 3840 -h 1608 -f 0 -count 144 -raw 16 -sm 4096 -vol 36 | ffmpeg -loglevel warning -nostdin -y -filter_threads 4 -f rawvideo -pix_fmt rgba64le -s 3840x1608 -framerate 24 -i pipe:0 -vf "scale=out_color_matrix=bt709:in_range=full:out_range=tv:flags=lanczos+accurate_rnd+full_chroma_int,format=p210le" -vcodec prores_videotoolbox -profile:v hq -tag:v apch -color_range tv -colorspace bt709 -color_primaries bt709 -color_trc bt709 -an test/lotus-master.mov
ffmpeg -loglevel warning -nostdin -y -filter_threads 4 -i test/lotus-master.mov -vf 'scale=1920:804:flags=lanczos,format=yuv420p' -an -c:v libx264 -threads 6 -preset medium -crf 15 -movflags +faststart test/lotus-check.mp4
ffprobe -v error -show_entries stream=codec_name,profile,width,height,pix_fmt,nb_frames,duration test/lotus-master.mov
