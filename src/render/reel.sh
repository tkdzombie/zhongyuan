#!/bin/zsh
# Render one immutable reel in a directory isolated from the next set build.
set -euo pipefail
cd "$(dirname "$0")/../.."
export PATH="/opt/homebrew/bin:$PATH"
section=$1; version=$2; n=${3:-112}; sm=${4:-5120}; vol=${5:-64}; size=${6:-2048}
first=$((section*960))
num=960
tag="$(printf "%02d" $section)_$version"
root="$PWD"
run="$root/cache/reel_$tag"
target="$root/master/$tag"
mkdir -p "$root"/{master,review,log,cache} "$run"/{bin,src/render}
if [[ -s "$target.mov" ]];then echo "Already rendered $tag";exit 0;fi
ln -sfn "$root/assets" "$run/assets"
ln -sfn "$root/cache" "$run/cache"
cp src/render/*.{h,metal,mm} "$run/src/render/"
cp bin/yideng "$run/bin/"
cd "$run"
date -u
echo "Section $section | version $version | first $first | n $n | sm $sm | vol $vol | tex $size"
bin/yideng -w 3840 -h 1608 -n "$n" -sm "$sm" -vol "$vol" -tex "$size" -f "$first" -count "$num" -raw 16 | \
ffmpeg -hide_banner -loglevel warning -nostdin -y -filter_threads 4 -f rawvideo -pix_fmt rgba64le -s 3840x1608 -framerate 24 -i pipe:0 -vf "scale=out_color_matrix=bt709:in_range=full:out_range=tv:flags=lanczos+accurate_rnd+full_chroma_int,format=p210le" -c:v prores_videotoolbox -profile:v hq -tag:v apch -color_range tv -colorspace bt709 -color_primaries bt709 -color_trc bt709 -an "$target.work.mov"
frames=$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$target.work.mov")
if [[ "$frames" != "$num" ]];then echo "Bad length $frames != $num";exit 3;fi
mv "$target.work.mov" "$target.mov"
ffprobe -v error -show_entries stream=codec_name,profile,pix_fmt,width,height,r_frame_rate,duration,nb_frames "$target.mov"
ffmpeg -hide_banner -loglevel warning -nostdin -y -hwaccel videotoolbox -i "$target.mov" -filter_threads 4 -vf 'scale=1920:804:flags=lanczos,format=yuv420p' -c:v libx264 -threads 6 -preset fast -crf 16 -movflags +faststart -an "$root/review/${tag}.mp4"
echo READY "$target.mov";date -u
