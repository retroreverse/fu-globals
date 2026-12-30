"""Build the byte-exact FU Globals NT v0.99a DIALGLO.DLL from C.

BCC32 5.0 compiles the five units of src/ with one set of flags; TLINK32 links
them with the genuine startup object, runtime import library and the Worldgroup
SDK import libraries on a private Wine session clock, so the linker itself
stamps the archived PE time.  Nothing is patched after the link.
"""
import hashlib
import shutil
import sys

from config import (BC, CFLAGS, HERE, LIBRARIES, LINK_BC, LINK_NAME, OUTPUT, SRC,
                    TARGET, TARGET_SHA256, UNITS, VENDOR_INC)
import borland
import check_source
import verify_exact
import layout_contract


def clean():
    shutil.rmtree(HERE / 'OBJ', ignore_errors=True)
    for name in (OUTPUT, LINK_NAME, 'DIALGLO.MAP', 'DIALGLO.DEF', 'EXACT.RSP',
                 'EXACT.LOG', 'UNITS.LOG', 'exact-result.json'):
        (HERE / name).unlink(missing_ok=True)


def main():
    assert hashlib.sha256(TARGET.read_bytes()).hexdigest() == TARGET_SHA256
    clean()
    check_source.main()
    (HERE / 'OBJ').mkdir(exist_ok=True)
    probe = HERE / 'OBJ' / 'LAYOUT.C'
    probe.write_text(layout_contract.probe())
    borland.bcc32([SRC / (u + '.C') for u in UNITS] + [probe], HERE / 'OBJ', CFLAGS,
                  [SRC, VENDOR_INC, BC / 'INCLUDE'], 'UNITS.LOG')
    layout_contract.verify(HERE / 'OBJ' / 'LAYOUT.obj')
    names = (SRC / 'EXPORTS.TXT').read_text().split()
    (HERE / 'DIALGLO.DEF').write_text('LIBRARY DIALGLO\nEXPORTS\n' + ''.join(
        '    %s @%d\n' % (n, i) for i, n in enumerate(names, 1)))
    objects = [LINK_BC / 'LIB/c0d32.obj'] + [HERE / 'OBJ' / (u + '.obj') for u in UNITS]
    (HERE / 'EXACT.RSP').write_text(
        '-V3.10 -Tpd -ap -m -s -L' + borland.win(LINK_BC / 'LIB') + ' ' +
        '+'.join(map(borland.win, objects)) + ',' + borland.win(HERE / LINK_NAME) + ',' +
        borland.win(HERE / 'DIALGLO.MAP') + ',' +
        '+'.join(map(borland.win, LIBRARIES)) + ',' +
        borland.win(HERE / 'DIALGLO.DEF') + '\n')
    # the export directory records the output name given to TLINK32 (dialglo.DLL)
    borland.tlink32(HERE / 'EXACT.RSP', HERE / LINK_NAME, 'EXACT.LOG')
    (HERE / LINK_NAME).rename(HERE / OUTPUT)
    return verify_exact.main()


if __name__ == '__main__':
    raise SystemExit(main())
