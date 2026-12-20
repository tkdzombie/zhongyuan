# 中元 · 一灯归

七月半，一只点着朱砂的纸鹤乘莲灯入江，去找一个再也不会回信的人。

![两界同天](film/剧照/两界同天.jpg)

八分钟无对白三维动画。12 章，121 镜，3840 × 1608，24 fps。片中有闪电、亮度骤变和快速旋转。

[影片与制作档案](https://github.com/tkdzombie/zhongyuan/releases) · [创作手记](doc/创作手记.md) · [分镜与剪辑](doc/剪辑表.csv) · [源码重渲](doc/源工程.md) · [电影画册](output/pdf/一灯归-电影画册.pdf)

Git 目录保存源代码、各卷渲染版本、剪辑表、资料和校验清单。成片、可独立重建的源工程、原始素材与声音、三维片场和影院放映包在 Releases 中。

## 直接观看

登录有权限的 GitHub 账号，可从 [v1.0.0](https://github.com/tkdzombie/zhongyuan/releases/tag/v1.0.0) 下载。高清正片是完整的八分钟 H.264 版本。4K 正片和母版分卷存放，下面的脚本会自动合并。

[高清正片](https://github.com/tkdzombie/zhongyuan/releases/download/v1.0.0/Film-HD.mp4) · [一分钟预告](https://github.com/tkdzombie/zhongyuan/releases/download/v1.0.0/Trailer-HD.mp4) · [两界同天 4K](https://github.com/tkdzombie/zhongyuan/releases/download/v1.0.0/Confluence-4K.mov) · [三维镜头分解](https://github.com/tkdzombie/zhongyuan/releases/download/v1.0.0/Making-of.mp4)

## 恢复原文件

准备 Python 3.9 或更新版本和新版 [GitHub CLI](https://cli.github.com/)。首次使用先用 `gh auth login` 登录。下面的命令会在当前目录生成独立的「中元-恢复」文件夹，已核对的文件会跳过。中途断开后重新运行相同命令即可继续。

```sh
gh repo clone tkdzombie/zhongyuan
cd zhongyuan
python3 restore.py film
```

以下各行可以单独使用。选择多个组时用空格分开。选用 `-o` 指定其他输出目录。

```sh
python3 restore.py ears
python3 restore.py source studio
python3 restore.py hd film ears promo theatre sound gallery
python3 restore.py master
python3 restore.py dcp
python3 restore.py all --check
python3 restore.py all -o "/Volumes/Archive/中元"
```

| 参数 | 内容 | 下载量约 |
|---|---|---:|
| film | 4K HEVC 正片，默认立体声，附 5.1 环绕轨 | 2.89 GB |
| ears | 4K 双耳空间混音 MOV | 2.96 GB |
| hd | 高清正片 | 885 MB |
| promo | 横竖预告、两界同天、镜头分解 | 1.67 GB |
| gallery | 8K 剧照与海报 | 3.26 GB |
| theatre | 放映册与三维道具，想看全部内容请同时下载 hd、film、ears、promo、sound、gallery | 85 MB |
| sound | 原声、配乐分轨、环绕声等九份 WAV | 1.01 GB |
| source | 独立源工程压缩包，含模型、材质和乐器采样 | 1.36 GB |
| studio | 三维片场和重拍示例，macOS 下自动解压并核对应用 | 482 MB |
| samples | 制作期保留的 43 份样片和试渲，自动解压 | 1.76 GB |
| master | ProRes 422 HQ 母版，双声道与 5.1 PCM | 31.14 GB |
| dcp | 4K Scope 影院放映包，六个文件 | 13.33 GB |
| all | 全部 156 个发行附件，建议准备 70 GB 以上可用空间 | 60.84 GB |

### 源工程与试映

- [完整源工程](https://github.com/tkdzombie/zhongyuan/releases/download/v1.0.0/Yideng-Source.zip) 可独立下载。将 ZIP 解压至空目录，在 Yideng 目录内按 [独立重渲说明](doc/独立重渲.md) 操作。GitHub 自动生成的 Source code 压缩包只含 Git 目录中的文件。
- [三维片场](https://github.com/tkdzombie/zhongyuan/releases/download/v1.0.0/Yideng-Studio.zip) 适用于 Apple 芯片 Mac，需 macOS 14 或更高版本。应用使用本地签名，未做 Apple 公证。详见 [操作说明](doc/三维片场.md)。
- 还原后从输出文件夹打开 `film/一灯归 · 放映册.html` 或直接播放影片。影院包位于输出目录 `delivery/DCP/` 内，导入放映服务器时保留完整子目录和六个文件。已通过软件核验，实地放映前请试放。

### 校验与离线还原

[附件清单](archive.json) 给出每个分卷的名称、大小、SHA-256 和完整文件的原始相对路径。脚本先核对 GitHub 提供的附件摘要，再逐卷验证，最后比对合并结果。已存在但内容不符的同名文件将保留并报错。`--check` 只检查已上传附件的元数据。

如果已下载全部发行附件，可把它们集中放入同一目录，保持原始英文文件名。使用 `python3 restore.py all --from-dir /path/to/assets` 离线还原。[分卷校验表](SHA256SUMS) 适用于原始附件目录。在 Mac 上恢复全部内容后，可在输出目录运行以下命令。

```sh
shasum -a 256 -c 全套校验.sha256
shasum -a 256 -c 样片校验.sha256
```

![二十四帧](film/剧照/00-剧照索引.jpg)
