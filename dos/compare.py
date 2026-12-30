"""Compare the built DLL with the original, segment by segment.

    python3 compare.py [--json=OUT]

For every NE segment: sizes, differing bytes as stored, and differing bytes with every
relocated field blanked in both images (the stored bytes of a relocated field are link-chain
values, so they differ whenever the relocation order differs even if the targets are equal),
plus a comparison of the relocation sets (site, type, target).  Exit 0 only when the two files
are byte-identical.
"""
import io, json, shutil, sys, tempfile, zipfile
from hashlib import sha256
from pathlib import Path
HERE = Path(__file__).resolve().parent
from ne import NE

# The original DLL is read from the distribution archive, for this comparison only.
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/'
               'Sysop & Account Tools/FU Globals/FU Globals 0.93 DOS.zip')
SHA = '8af50938b8565376e187cd96de5a2e23124d41f4f157706fa22fbd7f3f5624da'
BUILT = HERE / 'DIALGLO.DLL'


def original():
    """DIALGLO.DLL from the DIALGLO.ZIP inside the archive, as a temporary file."""
    with zipfile.ZipFile(ARCHIVE) as z:
        inner = next(n for n in z.namelist() if n.upper().endswith('DIALGLO.ZIP'))
        with zipfile.ZipFile(io.BytesIO(z.read(inner))) as y:
            b = y.read(next(n for n in y.namelist() if n.upper() == 'DIALGLO.DLL'))
    if sha256(b).hexdigest() != SHA: sys.exit(f'DIALGLO.DLL in {ARCHIVE.name} has another hash')
    f = Path(tempfile.mkdtemp(prefix='dialglo-')) / 'DIALGLO.DLL'; f.write_bytes(b); return f


def relset(ne, n):
    return {(r['off'], r['type'], r['add'], r['target']) for r in ne.rels if r['seg'] == n}


def blank(seg, ne):
    d = bytearray(seg['data'])
    for r in ne.rels:
        if r['seg'] == seg['n']:
            for i in range(NE.WIDTH[r['type']]):
                if r['off'] + i < len(d): d[r['off'] + i] = 0
    return bytes(d)


def main():
    ORIG = original()
    a, b = ORIG.read_bytes(), BUILT.read_bytes()
    A, B = NE(ORIG), NE(BUILT)
    shutil.rmtree(ORIG.parent)
    print(f'target    {len(a):7} bytes  sha256 {sha256(a).hexdigest()}')
    print(f'candidate {len(b):7} bytes  sha256 {sha256(b).hexdigest()}')
    print(f'identical: {a == b}')
    hdr = min(A.segs[0]['start'], B.segs[0]['start'])
    print(f'header and NE tables (first {hdr} bytes): {sum(x != y for x, y in zip(a[:hdr], b[:hdr]))} differing; '
          f'names equal: {A.names == B.names}; modules equal: {A.mods == B.mods}; entries equal: {A.entries == B.entries}')
    print(f'segments: target {len(A.segs)}, candidate {len(B.segs)}')
    print('seg kind  target  cand   raw-diff  blanked-diff  relocs(t/c)  reloc-set  file-offset(t/c)')
    rows = []
    for i in range(max(len(A.segs), len(B.segs))):
        sa = A.segs[i] if i < len(A.segs) else None; sb = B.segs[i] if i < len(B.segs) else None
        if sa is None or sb is None:
            print(f'{i + 1:3} only in {"target" if sa else "candidate"}'); continue
        n = min(sa['size'], sb['size'])
        raw = sum(x != y for x, y in zip(sa['data'], sb['data'])) + abs(sa['size'] - sb['size'])
        ba, bb = blank(sa, A), blank(sb, B)
        bl = sum(x != y for x, y in zip(ba, bb)) + abs(sa['size'] - sb['size'])
        ra, rb = relset(A, i + 1), relset(B, i + 1)
        rs = 'equal' if ra == rb else f'-{len(ra - rb)} +{len(rb - ra)}'
        kind = 'code' if sa['code'] else 'data'
        print(f'{i + 1:3} {kind} {sa["size"]:7} {sb["size"]:6} {raw:9} {bl:13}   {sa["nrel"]:5}/{sb["nrel"]:<5}  {rs:10} {sa["start"]:#x}/{sb["start"]:#x}  flags {sa["flags"]:#x}/{sb["flags"]:#x}')
        rows.append(dict(segment=i + 1, kind=kind, target=sa['size'], candidate=sb['size'], raw=raw, blanked=bl,
                         relocs_target=sa['nrel'], relocs_candidate=sb['nrel'], reloc_sets_equal=ra == rb))
    for arg in sys.argv:
        if arg.startswith('--json='): Path(arg[7:]).write_text(json.dumps(rows, indent=1))
    return 0 if a == b else 1


if __name__ == '__main__':
    sys.exit(main())
