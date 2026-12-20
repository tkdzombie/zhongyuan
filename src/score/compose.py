"""Perform one or more cues. Example: .venv/bin/python src/score/compose.py A L"""
from stage import *
from importlib import import_module

def run(label,layer='score'):
    index=ord(label.upper())-65
    name=('music_' if layer=='score' else 'sound_')+label.lower()
    cue=import_module(name)
    stage=Pit(index,layer=layer)
    print(TITLES[index],BPM[index],'BPM',flush=True)
    cue.play(stage)
    stage.render()
if __name__=='__main__':
    args=sys.argv[1:]
    for label in args:
        if label.startswith('-'):continue
        for c in label:run(c,'sound' if '--fx' in args else 'score')
