"""Build DIALGLO.DLL (FU Globals v0.93, DOS) from SRC/, headless.

    python3 build.py            Borland C++ 3.1 BCC + IMPLIB + TLINK 5.1 under dosbox-staging
    python3 compare.py          compare with the original; exit 0 only if identical

Everything is compiled and linked in work/, which is deleted first; the DLL is exactly what
TLINK wrote.  Exit 0 only if every tool succeeded.
"""
import os, shutil, subprocess, sys
from pathlib import Path
import layout_contract

HERE = Path(__file__).resolve().parent
SRC, WORK = HERE.parent / 'src', HERE / 'work'
TOOLS = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research/mbbs-62-td/toolchain'
MOUNTS = {
    'b': TOOLS / 'BC31',                # Borland C++ 3.1: BCC, IMPLIB, TLINK, INCLUDE
    's': TOOLS / 'kit/SRC',             # host SDK headers
    'k': TOOLS / 'kit/DLIB',            # host SDK import libraries: GSBLIMP, MSGIMP
    'q': TOOLS / 'RUN286/INC',          # Phar Lap 286|DOS-Extender headers
    'p': TOOLS / 'RUN286/BC3/LIB',      # Phar Lap C0PHDLL, PHAPI, BCH286
    'w': WORK,
}
UNITS = ['DIALGLO', 'FUEDIT', 'FUGRAM', 'FURTKS', 'FUTVAR']    # link order
FLAGS = ['-2 -P-c -d -mh! -h -Tt', '-O -DTSC_C -DPHARLAP -K -c', '-O -Ob -Oe -Os -k- -Ol -Op',
         '-weas -wpin -wamb -wamp -wdef -wnod -w-pro', '-wstv -wuse -wcln -wsig -wucp -g255 -j255',
         r'-IW:\;S:\;Q:\;B:\INCLUDE']


def put(name, lines):
    (WORK / name).write_text('\r\n'.join(lines) + '\r\n', newline='')


def main():
    if WORK.exists(): shutil.rmtree(WORK)
    WORK.mkdir()
    for n in ('DIALGLO.DLL', 'DIALGLO.MAP'): (HERE / n).unlink(missing_ok=True)
    for p in SRC.iterdir():
        (WORK / p.name).write_bytes(p.read_bytes().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n'))
    put('COMPILE.CFG', FLAGS)
    put('LAYOUT.C', layout_contract.probe().splitlines())
    # GALIMP is made from the host's own export list, so that UL2AS is known to it.
    put('BUILD.LNK', [r'P:\C0PHDLL +'] + [u + ' +' for u in UNITS[:-1]]
        + [UNITS[-1], 'DIALGLO.DLL', 'DIALGLO.MAP /m',
           r'P:\PHAPI GALIMP K:\GSBLIMP K:\MSGIMP P:\BCH286 /Twd /s /n', 'DIALGLO.DEF'])
    bat = ['@echo off', r'set PATH=B:\BIN']
    bat += [f'BCC @COMPILE.CFG {u}.C > {u}.LOG' for u in UNITS + ['LAYOUT']]
    bat += ['IMPLIB GALIMP.LIB MAJORBBS.DEF > IMPLIB.LOG']
    bat += ['TLINK @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto end', 'echo ok > LINK.OK', ':end']
    put('RUN.BAT', bat)

    xdg = WORK / 'xdg'; xdg.mkdir()
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy',
               **{f'XDG_{k}_HOME': str(xdg) for k in ('CONFIG', 'STATE', 'CACHE', 'DATA')})
    for k in ('DISPLAY', 'WAYLAND_DISPLAY'): env.pop(k, None)
    args = ['timeout', '900', 'dosbox-staging', '--noprimaryconf', '--nolocalconf']
    for s in ('output=surface', 'nosound=true', 'cpu_cycles=max', 'memsize=32'): args += ['-set', s]
    for d, p in MOUNTS.items(): args += ['-c', f'mount {d} {p}' + (' -ro' if d != 'w' else '')]
    args += ['-c', 'w:', '-c', 'call RUN.BAT', '-c', 'exit']
    with (WORK / 'dosbox.log').open('w') as f:
        rc = subprocess.run(args, env=env, stdout=f, stderr=subprocess.STDOUT).returncode

    linked = (WORK / 'LINK.OK').exists()
    ok = rc == 0 and linked
    for n in UNITS + ['LAYOUT', 'IMPLIB', 'LINK']:
        p = WORK / (n + '.LOG')
        if not p.exists(): print(f'{n}: not run'); ok = False; continue
        t = p.read_text('cp437').splitlines()
        bad = [l for l in t if l.startswith(('Error', 'Fatal', 'Undefined'))]
        print(f'{n}: {len(bad)} errors, {sum(l.startswith("Warning") for l in t)} warnings')
        if bad: print('\n'.join('    ' + l for l in bad[:30]))
        ok = ok and not bad
    print(f'dosbox exit {rc}; TLINK {"ok" if linked else "FAILED"}')
    if ok:
        layout_contract.verify(WORK / 'LAYOUT.OBJ')
        for n in ('DIALGLO.DLL', 'DIALGLO.MAP'): shutil.copyfile(WORK / n, HERE / n)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
