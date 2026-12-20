#!/bin/zsh
set -euo pipefail
cd "$(dirname "$0")/../.."
mkdir -p cache/bench
cd cache/bench
export PATH="/opt/homebrew/bin:$PATH"
if [[ ! -s sample.mov ]]; then
 : > joined.txt
 for cue in 00_a4@23 02_c3@15 04_e3@0 06_g3@8 07_h3@27 08_i5@23 09_j4@30 09_j4@33;do
    reel=${cue%@*}
    n=${cue#*@}
    ffmpeg -v error -y -ss $n -i "../../master/$reel.mov" -frames:v 48 -map 0:v -c copy -an "$cue.mov"
    echo "file '$cue.mov'" >> joined.txt
 done
 ffmpeg -v error -y -f concat -safe 0 -i joined.txt -map 0:v -c copy -bsf:v prores_metadata=color_primaries=bt709:color_trc=bt709:colorspace=bt709 -color_range tv -color_primaries bt709 -color_trc bt709 -colorspace bt709 -movflags +write_colr sample.mov
 ffprobe -v error -select_streams v -show_entries stream=nb_frames,color_space,color_primaries,color_transfer -of csv sample.mov
fi
transform="scale=in_range=tv:out_range=tv:in_color_matrix=bt709:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int"
for config in "$@";do
 if [[ "${config:0:2}" == 'vt' ]];then
  quality="${config:2}"
  encode=(-vf "$transform,format=p010le" -c:v hevc_videotoolbox -profile:v main10 -q:v $quality -prio_speed 0 -spatial_aq 1 -g 48)
 else
  quality="${config##*_}"
  speed="${config%_*}"
  encode=(-vf "$transform,format=yuv420p10le" -c:v libx265 -profile:v main10 -preset "$speed" -crf $quality -x265-params "pools=10:frame-threads=3:aq-mode=3:aq-strength=0.85:qcomp=0.71:psy-rdoq=1.0:deblock=-1,-1:keyint=96:min-keyint=1:bframes=6:open-gop=0:rc-lookahead=56:colorprim=bt709:transfer=bt709:colormatrix=bt709")
 fi
 echo "---- $config $(date -u)"
 nice -n 8 ffmpeg -hide_banner -benchmark -y -threads 3 -i sample.mov -filter_threads 3 "${encode[@]}" -force_key_frames "expr:gte(t,n_forced*2)" -tag:v hvc1 -movflags +faststart+write_colr -color_range tv -colorspace bt709 -color_trc bt709 -color_primaries bt709 -an "$config.mp4" > "$config.log" 2>&1
 tail -c 480 "$config.log" | tr '\r' '\n'|tail -6
 ffprobe -v error -select_streams v -show_entries stream=nb_frames,duration,pix_fmt,bit_rate,color_range,color_primaries,color_space,color_transfer -of csv "$config.mp4"
 ffmpeg -hide_banner -nostats -threads 3 -i "$config.mp4" -threads 4 -i sample.mov -filter_complex_threads 4 -filter_complex "[1:v]$transform,format=yuv420p10le,split=2[r][t];[0:v]split=2[a][b];[a][r]ssim=stats_file=$config.ssim[v];[b][t]psnr=stats_file=$config.psnr[p]" -map '[v]' -map '[p]' -an -f null - >"$config.analysis" 2>&1
 tail -3 "$config.analysis"
done
