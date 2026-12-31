#!/usr/bin/env python3
"""Build and verify FU Globals v0.99a NT (DIALGLO.DLL) from unified C source.

Usage:
    RETRO_WORKSPACE=/path/to/workspace python3 build.py [--ref /path/to/DIALGLO.DLL] [--no-verify] [--keep-wine]

Environment variables (all optional if RETRO_WORKSPACE is set):
    RETRO_WORKSPACE  Root workspace containing toolchains and SDK libs (default: ../../.. from script)
    BC5_DIR          Borland C++ 5.0 (Aug 1996) compiler + headers + IMPLIB
    BC50_DIR         Borland C++ 5.0 (Feb 1996) TLINK32 + c0d32.obj + RTL/Win32 libs
    WG_INC           Worldgroup 3.20 NT SDK headers directory
    WG_SDK_LIB       Directory containing wgserver.lib, galgsbl.def, galme.def
    FAKETIME_LIB     Path to libfaketime.so.1 for deterministic PE timestamp
    REF_DLL          Optional path to reference DIALGLO.DLL for cmp -s verification
"""
import argparse
import datetime
import hashlib
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT.parent / 'src'
OBJ = ROOT / 'obj'
OUT = ROOT / 'out'
PREFIX = ROOT / '.wine'

EXPECTED_SIZE = 167936
EXPECTED_SHA256 = 'b09645d1dd63e695e52d4b97f2254ba6079d2a0260aab0bbd2cfc1dda80467ec'
LINK_TIMESTAMP = datetime.datetime(1999, 6, 9, 14, 46, 20)  # packed DOS 0x75ca26c9
UNITS = ['DIALGLO', 'FUEDIT', 'FUGRAM', 'FURTKS', 'FUTVAR']
CFLAGS = ['-c', '-3', '-Od', '-k-', '-a4', '-d', '-K', '-w-', '-DGCWINNT']


def win(path: Path) -> str:
    return 'Z:' + str(path.resolve()).replace('/', '\\')


def resolve_paths():
    ws = Path(os.environ['RETRO_WORKSPACE']) if 'RETRO_WORKSPACE' in os.environ else ROOT.parents[2]
    bc5 = Path(os.environ.get('BC5_DIR', ws / 'research/nt-gsbl/toolchain/BC5'))
    bc50 = Path(os.environ.get('BC50_DIR', ws / 'research/nt-gsbl/toolchain/BC50'))
    wg_inc = Path(os.environ.get('WG_INC', ROOT / 'vendor/inc'))
    sdk_lib = Path(os.environ.get('WG_SDK_LIB', ws / 'research/elwynor-rebuilds/ezeglobs/build/nt-sdk'))
    faketime = Path(os.environ.get('FAKETIME_LIB', ws / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'))
    return bc5, bc50, wg_inc, sdk_lib, faketime


def base_env():
    return dict(
        os.environ,
        DISPLAY='',
        SDL_VIDEODRIVER='dummy',
        SDL_AUDIODRIVER='dummy',
        WINEDEBUG='-all',
        WINEDLLOVERRIDES='winedbg.exe=d;winemenubuilder.exe=d',
        TZ='UTC',
        WINEPREFIX=str(PREFIX),
    )


def run_cmd(args, log_path: Path, env, timeout=300):
    with log_path.open('wb') as f:
        res = subprocess.run(
            [str(a) for a in args],
            cwd=ROOT,
            env=env,
            stdin=subprocess.DEVNULL,
            stdout=f,
            stderr=subprocess.STDOUT,
            timeout=timeout,
        )
    text = log_path.read_bytes().decode('latin1', errors='replace')
    if res.returncode or re.search(r'^\s*(?:Error|Fatal)\b', text, re.M):
        raise SystemExit(f'{log_path.name}: exit {res.returncode}\n{text[-3000:]}')
    return text


def stop_wineserver(env):
    subprocess.run(['wineserver', '-k'], env=env, stderr=subprocess.DEVNULL)
    subprocess.run(['wineserver', '-w'], env=env, stderr=subprocess.DEVNULL, timeout=30)


def ensure_wine_prefix(env):
    if not (PREFIX / 'system.reg').exists():
        PREFIX.mkdir(parents=True, exist_ok=True)
        run_cmd(['wineboot', '-u'], OUT / 'WINEBOOT.LOG', env)
        stop_wineserver(env)


def check_source_purity():
    for path in sorted(SRC.iterdir()):
        if path.suffix.upper() not in ('.C', '.H'):
            continue
        lines = [
            ln for ln in path.read_text('latin1').splitlines()
            if not re.match(r'^#define\s+(?:PUSHF|POPF)\(\)\s+__emit__\(0x9[CD]\)', ln)
        ]
        text = '\n'.join(lines)
        assert not re.search(r'\b(asm|__asm|_asm|__emit__)\b', text), f'{path.name}: inline asm forbidden'
        assert not re.search(r'(\\x[0-9a-fA-F]{2}){4}', text), f'{path.name}: raw hex string run forbidden'


def make_lowercase_implib(bc5: Path, def_src: Path, dll_lower: str, lib_out: Path, env):
    def_text = def_src.read_text('latin1')
    def_text = re.sub(r'^LIBRARY\s+\S+', f'LIBRARY {dll_lower}', def_text, count=1, flags=re.M | re.I)
    def_tmp = OBJ / f'{lib_out.stem}.def'
    def_tmp.write_text(def_text, 'latin1')
    run_cmd(['wine', bc5 / 'BIN/IMPLIB.EXE', '-c', win(lib_out), win(def_tmp)],
            OBJ / f'IMPLIB_{lib_out.stem}.LOG', env)


def find_tlink32(bc50: Path) -> Path:
    for p in (bc50 / 'BIN').iterdir():
        if p.name.lower() == 'tlink32.exe':
            return p
    raise FileNotFoundError(f'TLINK32.EXE not found in {bc50 / "BIN"}')


def main():
    parser = argparse.ArgumentParser(description='Build and verify FU Globals v0.99a NT (DIALGLO.DLL)')
    parser.add_argument('--ref', default=os.environ.get('REF_DLL', ''), help='Reference DIALGLO.DLL for cmp -s')
    parser.add_argument('--no-verify', action='store_true', help='Skip SHA-256 and cmp -s verification')
    parser.add_argument('--keep-wine', action='store_true', help='Reuse existing .wine prefix')
    args = parser.parse_args()

    bc5, bc50, wg_inc, sdk_lib, faketime = resolve_paths()
    check_source_purity()

    env = base_env()
    stop_wineserver(env)
    for d in (OBJ, OUT):
        shutil.rmtree(d, ignore_errors=True)
        d.mkdir(parents=True)
    if not args.keep_wine:
        shutil.rmtree(PREFIX, ignore_errors=True)
    ensure_wine_prefix(env)

    # 1. Generate lowercase-DLL import libraries for galgsbl.dll and galme.dll
    galgsbl_lib = OBJ / 'galgsbl.lib'
    galme_lib = OBJ / 'galme.lib'
    make_lowercase_implib(bc5, sdk_lib / 'galgsbl.def', 'galgsbl.dll', galgsbl_lib, env)
    make_lowercase_implib(bc5, sdk_lib / 'galme.def', 'galme.dll', galme_lib, env)

    # 2. Compile all 5 translation units with BCC32 5.0 (Aug 1996)
    rsp_cc = OBJ / 'UNITS.RSP'
    includes = ';'.join(map(win, [SRC, wg_inc, bc5 / 'INCLUDE']))
    rsp_cc.write_text(' '.join(CFLAGS) + f' -I{includes} -n{win(OBJ)}\n'
                      + '\n'.join(win(SRC / f'{u}.C') for u in UNITS) + '\n')
    cc_env = dict(env, TMP=win(OBJ), TEMP=win(OBJ))
    run_cmd(['wine', bc5 / 'BIN/BCC32.EXE', '@' + win(rsp_cc)], OUT / 'UNITS.LOG', cc_env)
    print(f'BCC32: compiled {len(UNITS)} units')

    # 3. Generate module definition file with 161 exports in exact ordinal order
    export_names = (SRC / 'EXPORTS.TXT').read_text().split()
    def_path = OBJ / 'DIALGLO.DEF'
    def_path.write_text(
        'LIBRARY DIALGLO\nEXPORTS\n'
        + ''.join(f'    {name} @{idx}\n' for idx, name in enumerate(export_names, 1))
    )

    # 4. Link with TLINK32 1.6.71 (Feb 1996) under libfaketime for exact PE timestamp
    objects = [bc50 / 'LIB/c0d32.obj'] + [OBJ / f'{u}.obj' for u in UNITS]
    libraries = [
        bc50 / 'LIB/cw32mti.lib',
        bc50 / 'LIB/import32.lib',
        galgsbl_lib,
        galme_lib,
        sdk_lib / 'wgserver.lib',
    ]
    link_out = OUT / 'dialglo.DLL'  # export directory records lowercase dialglo.DLL
    final_out = OUT / 'DIALGLO.DLL'
    rsp_link = OUT / 'LINK.RSP'
    rsp_link.write_text(
        f'-V3.10 -Tpd -ap -m -s -L{win(bc50 / "LIB")} '
        + '+'.join(map(win, objects))
        + f',{win(link_out)},{win(OUT / "DIALGLO.MAP")},'
        + '+'.join(map(win, libraries))
        + f',{win(def_path)}\n'
    )

    stop_wineserver(env)
    link_env = dict(
        env,
        LD_PRELOAD=str(faketime),
        FAKETIME=LINK_TIMESTAMP.strftime('%Y-%m-%d %H:%M:%S'),
        FAKETIME_DONT_FAKE_MONOTONIC='1',
    )
    subprocess.Popen(
        ['wineserver', '-p'],
        cwd=ROOT,
        env=link_env,
        stdin=subprocess.DEVNULL,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        start_new_session=True,
    )
    time.sleep(1)
    try:
        run_cmd(['wine', find_tlink32(bc50), '@' + win(rsp_link)], OUT / 'LINK.LOG', link_env, timeout=180)
    finally:
        stop_wineserver(link_env)

    link_out.rename(final_out)
    built = final_out.read_bytes()
    digest = hashlib.sha256(built).hexdigest()
    print(f'Built: {final_out} ({len(built)} bytes, SHA-256: {digest})')

    if args.no_verify:
        return 0

    ok = True
    if len(built) != EXPECTED_SIZE:
        print(f'FAIL: size mismatch: got {len(built)}, expected {EXPECTED_SIZE}')
        ok = False
    if digest != EXPECTED_SHA256:
        print(f'FAIL: SHA-256 mismatch:\n  got:      {digest}\n  expected: {EXPECTED_SHA256}')
        ok = False

    if args.ref:
        ref_path = Path(args.ref)
        cmp_res = subprocess.run(['cmp', '-s', str(final_out), str(ref_path)])
        if cmp_res.returncode == 0:
            print(f'PASS: cmp -s exit 0 against {ref_path}')
        else:
            print(f'FAIL: cmp -s exit {cmp_res.returncode} against {ref_path}')
            ok = False

    if ok:
        print('PASS: Tier 1 Whole-File Exact match verified.')
        return 0
    return 1


if __name__ == '__main__':
    sys.exit(main())
