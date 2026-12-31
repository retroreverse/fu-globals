"""Paths shared by the whole-DLL build and its verifier."""
import os
from pathlib import Path

HERE = Path(__file__).resolve().parent
DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
BC = DEDOS / 'research/nt-gsbl/toolchain/BC5'    # Borland C++ 5.0: compiler and headers
LINK_BC = DEDOS / 'research/nt-gsbl/toolchain/BC50'   # February 1996 linker, startup object and RTL
BCC32 = BC / 'BIN/BCC32.EXE'
SDK = DEDOS / 'research/elwynor-rebuilds/ezeglobs/build/nt-sdk'   # Worldgroup import libraries
PEFILE = DEDOS / 'reconstructions/lord-nt-decomp/vendor'          # pefile.py, used by the verifier
FAKETIME_LIB = DEDOS / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/'
               'Sysop & Account Tools/FU Globals/FU Globals 0.99a NT.zip')
TARGET = HERE / 'reference/DIALGLO.DLL'      # extracted from ARCHIVE by tools/unisz.py
TARGET_SHA256 = 'b09645d1dd63e695e52d4b97f2254ba6079d2a0260aab0bbd2cfc1dda80467ec'
LINK_NAME = 'dialglo.DLL'                    # name given to TLINK32
OUTPUT = 'DIALGLO.DLL'
SRC = HERE.parent / 'src'
VENDOR_INC = HERE / 'vendor/inc'             # Worldgroup 3.20 SDK headers
CFLAGS = ['-c', '-3', '-Od', '-k-', '-a4', '-d', '-K', '-w-', '-DGCWINNT']
UNITS = ['DIALGLO', 'FUEDIT', 'FUGRAM', 'FURTKS', 'FUTVAR']
# galgsbl.lib and galme.lib as built with the Worldgroup NT server: they name their DLLs in lower case
WGNT = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/_build-kit/'
            'nas-tmp-WGDEV/SRC/server/wgserver/GCBUILD/WNT')
LIBRARIES = [LINK_BC / 'LIB/cw32mti.lib', LINK_BC / 'LIB/import32.lib',
             WGNT / 'galgsbl.lib', WGNT / 'galme.lib', SDK / 'wgserver.lib']
