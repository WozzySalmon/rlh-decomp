#!/usr/bin/env python3
"""Replays a PCSX2 input recording (.p2m2, made from a savestate) in a
headless PCSX2 v2.9.162 and records the port's trace rows from it, as
`rlh_trace.py --watch` did while the owner played.

  python3 scripts/replay_p2m2/replay_p2m2.py RUN.p2m2 MCD.ps2 OUT.jsonl.gz
      [--speed X] [--seconds S] [--set KEY=VALUE ...]

RUN.p2m2_SaveState.p2s must sit beside RUN.p2m2 (PCSX2 writes it there).
MCD.ps2 is the memory card as it was when the recording started (slot 1).
The profile (RLH_PCSX2_PROFILE, default ~/.config/PCSX2) is copied, never
changed. PCSX2 has no option to play a recording, so `play_preload.so`
(built here from play_preload.cpp) calls what Tools > Input Recording >
Play calls. `--speed`: the emulation speed (1 = the PS2's; the tracer
keeps up at 1, inferred from the --watch recordings). `--seconds`: stop
after S seconds of tracing instead of at the recording's end. `--set`:
a PCSX2.ini key for this replay (e.g. vuThread=false).
"""
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
# The port's checkout, as paths.py finds it (that module also wants the ELF).
REPO = os.environ.get('RLH_PORT') or os.path.normpath(os.path.join(HERE, '..', '..', '..', 'run_like_hell_bevy'))
sys.path.insert(0, os.path.join(REPO, 'scripts'))
import rlh_trace  # noqa: E402
from pcsx2_pine import Pine  # noqa: E402

PCSX2 = os.environ.get('RLH_PCSX2_DIR', '/root/tools/pcsx2-v2.9.162')
QT = os.path.join(PCSX2, 'squashfs-root/usr/bin/pcsx2-qt')
LAUNCHER = os.path.join(PCSX2, 'run-pcsx2.sh')
ISO = os.environ.get('RLH_ISO', '/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA).iso')
PROFILE = os.environ.get('RLH_PCSX2_PROFILE', os.path.expanduser('~/.config/PCSX2'))
SLOT = 28117  # PINE, away from the other tools' slots
FPS = 59.94

SYMBOLS = {
    'play': '_ZN14InputRecording4playERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE',
    'run_on_cpu': '_ZN4Host14RunOnCPUThreadESt8functionIFvvEEb',
    'has_vm': '_ZN9VMManager10HasValidVMEv',
    'recording': 'g_InputRecording',
}


def frames(p2m2):
    """The recording's frame count and whether it starts from a savestate
    (InputRecordingFile.h: a 561-byte header, total frames, undo count, the
    savestate flag, then 36 bytes a frame)."""
    with open(p2m2, 'rb') as f:
        head = f.read(570)
    total, undo = struct.unpack_from('<II', head, 561)
    return total, undo, bool(head[569])


def preload(work):
    """play_preload.so, built for the pinned PCSX2, and its offsets."""
    so = os.path.join(work, 'play_preload.so')
    subprocess.run(['g++', '-std=c++20', '-O1', '-shared', '-fPIC', '-o', so,
                    os.path.join(HERE, 'play_preload.cpp'), '-lpthread'], check=True)
    table = {}
    for line in subprocess.run(['nm', QT], capture_output=True, text=True, check=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            table[parts[2]] = parts[0]
    return so, ' '.join(table[SYMBOLS[k]] for k in ('play', 'run_on_cpu', 'has_vm', 'recording'))


def profile(work, mcd, speed, extra):
    """A copy of the PCSX2 profile with PINE on SLOT, the card in slot 1."""
    data = os.path.join(work, 'data', 'PCSX2')
    shutil.copytree(PROFILE, data, symlinks=True,
                    ignore=shutil.ignore_patterns('sstates', 'logs', 'cache', 'snaps', 'covers', 'videos'))
    ini = os.path.join(data, 'inis', 'PCSX2.ini')
    set_to = {'StartPaused': 'false', 'EnablePINE': 'true', 'PINESlot': str(SLOT),
              'Renderer': '14', 'NominalScalar': str(speed), **extra}
    lines = []
    for line in open(ini).read().splitlines():
        key = line.split('=')[0].strip()
        if key in set_to:
            line = f'{key} = {set_to[key]}'
        lines.append(line.replace(PROFILE, data))
    open(ini, 'w').write('\n'.join(lines) + '\n')
    shutil.copy(mcd, os.path.join(data, 'memcards', 'Mcd001.ps2'))
    return os.path.dirname(data)


def main():
    args = sys.argv[1:]
    speed, seconds, extra = 1.0, None, {}
    while any(a.startswith('--') for a in args):
        i = next(i for i, a in enumerate(args) if a.startswith('--'))
        flag, value = args[i], args[i + 1]
        del args[i:i + 2]
        if flag == '--speed':
            speed = float(value)
        elif flag == '--seconds':
            seconds = float(value)
        elif flag == '--set':
            key, _, val = value.partition('=')
            extra[key] = val
        else:
            sys.exit(__doc__)
    if len(args) != 3:
        sys.exit(__doc__)
    p2m2, mcd, out = (os.path.abspath(a) for a in args)
    total, undo, from_state = frames(p2m2)
    if not from_state:
        sys.exit(f'{p2m2}: made from power-on; only recordings made from a savestate are replayed here')
    print(f'{os.path.basename(p2m2)}: {total} frames ({total / FPS / 60:.1f} min), {undo} savestate loads while recording')
    work = tempfile.mkdtemp(prefix='replay-p2m2-')
    so, syms = preload(work)
    for name in (p2m2, p2m2 + '_SaveState.p2s'):
        shutil.copy(name, work)
    datapath = profile(work, mcd, speed, extra)
    xdg = os.path.join(work, 'xdg')
    env = dict(os.environ, PCSX2_XDG=xdg, LD_PRELOAD=so, RLH_P2M2_SYMS=syms,
               RLH_P2M2=os.path.join(work, os.path.basename(p2m2)))
    with open(os.path.join(work, 'pcsx2.log'), 'w') as log:
        emulator = subprocess.Popen([LAUNCHER, '-batch', '-nogui', '-datapath', datapath, ISO],
                                    stdout=log, stderr=subprocess.STDOUT, env=env, start_new_session=True)
    mem = Pine(path=os.path.join(xdg, f'pcsx2.sock.{SLOT}'))
    try:
        started = time.time()
        while True:  # wait for PINE and the recording's state to load
            if emulator.poll() is not None or time.time() - started > 90:
                sys.exit(f'PCSX2 did not start the replay (work folder: {work})')
            emulog = os.path.join(datapath, 'PCSX2', 'logs', 'emulog.txt')
            if os.path.exists(emulog) and 'Replaying input recording' in open(emulog, errors='replace').read():
                break
            time.sleep(0.2)
        seconds = seconds or total / FPS / speed + 5
        rows = rlh_trace.record(mem, seconds, out)
        print(rows, 'rows to', out, f'(work folder: {work})')
    finally:
        mem.close()
        os.killpg(emulator.pid, 15)
        emulator.wait(timeout=30)


if __name__ == '__main__':
    main()
