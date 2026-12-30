def _dos_only(s):
    out, skip, depth = [], 0, []
    for ln in s.splitlines(keepends=True):
        st = ln.strip()
        if st.startswith('#ifdef GCWINNT'): depth.append('nt'); skip += 1; continue
        if st.startswith('#ifndef GCWINNT'): depth.append('dos'); continue
        if st.startswith('#else') and depth:
            if depth[-1] == 'nt': depth[-1] = 'dos'; skip -= 1
            else: depth[-1] = 'nt'; skip += 1
            continue
        if st.startswith('#endif') and depth:
            if depth.pop() == 'nt': skip -= 1
            continue
        if skip == 0: out.append(ln)
    return ''.join(out)
"""Read actual Borland structure layouts and compile their assertions.

The probe is compiled with the DLL's headers, memory model and compiler flags.
It is deliberately never linked into the DLL. OMF initialized data supplies
the compiler's own offsetof/sizeof values; no host ABI assumptions are used.
"""
from pathlib import Path
import json
import struct

from source_inventory import structures

HERE = Path(__file__).resolve().parent
DOS = True
SOURCE = HERE.parent / 'src/FUGLOB.H'
CONTRACT = HERE / 'structure-layouts.json'
MAGIC = struct.pack('<HH', 0x4c59, 0x4154)


def entries():
    fields = structures(_dos_only(SOURCE.read_text('cp437', errors='ignore')))
    result = []
    seen = set()
    for field in fields:
        tag = field['struct']
        if tag not in seen:
            seen.add(tag)
            result.append(dict(struct=tag, field='', base='', expression='sizeof(struct %s)' % tag))
        expression = 'offsetof(struct %s, %s)' % (tag, field['field'])
        if field['base']:
            expression += ' - offsetof(struct %s, %s)' % (tag, field['base'])
        result.append(dict(struct=tag, field=field['field'], base=field['base'], expression=expression))
    return result


def probe():
    unit = _dos_only((SOURCE.parent / 'FUEDIT.C').read_text('cp437', errors='ignore'))
    includes = [line for line in unit.splitlines() if line.startswith('#include')]
    lines = ['/* FU Globals: compiler-only record layout verification. */'] + includes
    lines += ['#include <stddef.h>', 'unsigned short layout_values[] = {',
              '    0x4c59, 0x4154,']
    lines += ['    %s,' % e['expression'] for e in entries()]
    lines += ['};']
    if CONTRACT.exists():
        for index, row in enumerate(json.loads(CONTRACT.read_text())):
            lines.append('typedef char layout_check_%d[(%s == %d) ? 1 : -1];' %
                         (index, row['expression'], row['value']))
    return '\n'.join(lines) + '\n'


def values(object_path):
    """Reassemble OMF LEDATA records, then find our sole initialized array."""
    blob = Path(object_path).read_bytes()
    segments = {}
    pos = 0
    while pos < len(blob):
        kind, length = struct.unpack_from('<BH', blob, pos)
        record = blob[pos:pos + length + 3]
        # OMF permits a zero checksum byte to mean "checksum omitted".
        if len(record) != length + 3 or (record[-1] and sum(record) & 255):
            raise ValueError('Invalid OMF record')
        data = record[3:-1]
        if kind in (0xa0, 0xa1):
            first = data[0]
            width = 2 if first & 128 else 1
            segment = ((first & 127) << 8 | data[1]) if width == 2 else first
            address_bytes = 4 if kind == 0xa1 else 2
            offset = int.from_bytes(data[width:width + address_bytes], 'little')
            payload = data[width + address_bytes:]
            output = segments.setdefault(segment, bytearray())
            if len(output) < offset + len(payload):
                output.extend(b'\0' * (offset + len(payload) - len(output)))
            output[offset:offset + len(payload)] = payload
        pos += length + 3
    count = len(entries())
    matches = []
    for data in segments.values():
        start = data.find(MAGIC)
        if start >= 0:
            matches.append(struct.unpack_from('<%dH' % count, data, start + len(MAGIC)))
    if len(matches) != 1:
        raise ValueError('Expected one compiler layout array')
    return [dict(row, value=value) for row, value in zip(entries(), matches[0])]


def verify(object_path):
    actual = values(object_path)
    if CONTRACT.exists():
        if actual != json.loads(CONTRACT.read_text()):
            raise ValueError('Compiler layout differs from structure-layouts.json')
        print('Borland record layout:', len(actual), 'field/size checks passed')
    return actual
