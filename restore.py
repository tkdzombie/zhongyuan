#!/usr/bin/env python3
"""Download and verify selected parts of the Zhongyuan archive. Python 3.9+ and gh."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time
import zipfile

ROOT = Path(__file__).resolve().parent
INDEX = json.loads((ROOT / 'archive.json').read_text(encoding='utf-8'))
FILES = INDEX['files']
GROUPS = sorted({item['group'] for item in FILES})
API = 'repos/' + INDEX['repo'] + '/releases'
BLOCK = 2 ** 20


def digest(file):
    h = hashlib.sha256()
    with file.open('rb') as f:
        for data in iter(lambda: f.read(BLOCK), b''):
            h.update(data)
    return h.hexdigest()


def read_checks(name):
    return {line[66:]: line[:64] for line in
            (ROOT / name).read_text(encoding='utf-8').splitlines()}


def destination(root, name):
    p = root / name
    if p.is_symlink() or not p.resolve().is_relative_to(root):
        raise ValueError('路径不安全 ' + name)
    return p


def verified(file, expected):
    if not file.exists():
        return False
    if not file.is_file() or digest(file) != expected:
        raise ValueError('文件不匹配，已保留原件，请换用空目录 ' + str(file))
    return True


def catalog(selection):
    data = subprocess.check_output(['gh', 'api', API + '/' + str(INDEX['release']) +
                                    '/assets?per_page=100', '--paginate', '--slurp'])
    records = {entry['name']: entry for page in json.loads(data) for entry in page}
    for item in selection:
        for name, size, sha in item['parts']:
            asset = records.get(name, {})
            if (asset.get('state') != 'uploaded' or asset.get('size') != size or
                    asset.get('digest') != 'sha256:' + sha):
                raise ValueError('GitHub 附件缺失或与清单不符 ' + name)
    return records


def fetch(name, expected, size, catalog, parts, local):
    if local:
        p = destination(local, name)
        if not verified(p, expected):
            raise FileNotFoundError(p)
        return p
    p = destination(parts, name)
    if verified(p, expected):
        return p
    print('下载', name, flush=True)
    tmp = destination(parts, name + '.downloading')
    for attempt in range(4):
        with tmp.open('wb') as out:
            result = subprocess.run(['gh', 'api', API + '/assets/' + str(catalog[name]['id']),
                                     '-H', 'Accept: application/octet-stream'], stdout=out)
        if result.returncode == 0 and tmp.stat().st_size == size and digest(tmp) == expected:
            tmp.replace(p)
            return p
        time.sleep(3 * (attempt + 1))
    raise OSError('下载失败，可重新运行命令 ' + name)


def install(item, out, catalog, local):
    target = destination(out, item['path'])
    if verified(target, item['sha256']):
        print('已核对', item['path'])
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    parts = destination(out, '.zhongyuan-' + item['sha256'][:16])
    parts.mkdir(exist_ok=True)
    tmp = destination(parts, 'joined')
    # Keep only the verified prefix when resuming. Check each part and the final file.
    with tmp.open('r+b' if tmp.exists() else 'w+b') as stream:
        for name, size, sha in item['parts']:
            start = stream.tell()
            if tmp.stat().st_size >= start + size:
                h = hashlib.sha256()
                left = size
                while left:
                    data = stream.read(min(left, BLOCK))
                    if not data:
                        raise IOError(tmp)
                    h.update(data)
                    left -= len(data)
                if h.hexdigest() == sha:
                    continue
            stream.seek(start)
            stream.truncate()
            p = fetch(name, sha, size, catalog, parts, local)
            with p.open('rb') as f:
                shutil.copyfileobj(f, stream, BLOCK)
            stream.flush()
            if not local:
                p.unlink()
        stream.truncate()
    if tmp.stat().st_size != item['bytes'] or digest(tmp) != item['sha256']:
        raise ValueError('合并校验未通过 ' + item['path'])
    if target.exists():
        raise FileExistsError(target)
    tmp.rename(target)
    if not any(parts.iterdir()):
        parts.rmdir()
    print('校验通过', item['path'], flush=True)


def supporting_files(out):
    for rel, sha in read_checks('全套校验.sha256').items():
        if rel in {item['path'] for item in FILES} or '.app/' in rel:
            continue
        p = destination(out, rel)
        if verified(p, sha):
            continue
        source = ROOT / ('本地导览.md' if rel == 'README.md' else rel)
        if not verified(source, sha):
            raise FileNotFoundError(source)
        p.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, p)
    for label in ('全套校验.sha256', '样片校验.sha256'):
        p = destination(out, label)
        if not verified(p, digest(ROOT / label)):
            shutil.copyfile(ROOT / label, p)


def unpack(out, selected):
    if 'studio' in selected and sys.platform == 'darwin':
        app = destination(out, 'delivery/一灯归 · 三维片场.app')
        if not app.exists():
            subprocess.run(['ditto', '-x', '-k', out / 'delivery/一灯归-三维片场.zip',
                            app.parent], check=True)
        for rel, sha in read_checks('全套校验.sha256').items():
            if '.app/' in rel and not verified(destination(out, rel), sha):
                raise FileNotFoundError(rel)
        subprocess.run(['codesign', '--verify', '--deep', '--strict', app], check=True)
    if 'samples' in selected:
        with zipfile.ZipFile(out / 'delivery/Workprints.zip') as z:
            for rel, sha in read_checks('样片校验.sha256').items():
                p = destination(out, rel)
                if verified(p, sha):
                    continue
                p.parent.mkdir(parents=True, exist_ok=True)
                with z.open(rel) as src, p.open('xb') as dst:
                    shutil.copyfileobj(src, dst, BLOCK)
                verified(p, sha)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('groups', nargs='+', choices=GROUPS + ['all'])
    parser.add_argument('-o', '--output', type=Path, default=Path('中元-恢复'))
    parser.add_argument('--from-dir', type=Path, help='从下载好的附件目录离线还原')
    parser.add_argument('--check', action='store_true', help='只比对 GitHub 大小与校验值')
    args = parser.parse_args()
    selected = set(GROUPS if 'all' in args.groups else args.groups)
    items = [item for item in FILES if item['group'] in selected]
    local = args.from_dir.resolve() if args.from_dir else None
    records = catalog(items) if not local or args.check else {}
    print(len(items), '个文件，约 %.2f GB' % (sum(i['bytes'] for i in items) / 1e9))
    if args.check:
        print('GitHub 分卷大小和 SHA-256 全部一致')
        return
    out = args.output.resolve()
    if out == ROOT:
        parser.error('请指定独立的输出目录')
    out.mkdir(parents=True, exist_ok=True)
    supporting_files(out)
    for item in items:
        install(item, out, records, local)
    unpack(out, selected)
    print('恢复完成', out)


if __name__ == '__main__':
    main()
