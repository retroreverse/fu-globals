"""Audit reconstructed C, compile ABI checks, rebuild cleanly and run cmp -s.

Usage: python3 -B audit_source.py [--source-only]
The default includes the native toolchain and literal whole-file comparison.
Only SRC/ (DOS) or src/ (NT) is audited; vendor SDK headers remain untouched.
"""
from pathlib import Path
import argparse
import hashlib
import io
import json
import re
import shutil
import subprocess
import sys
import zipfile

from source_inventory import LEX, functions, mask, structures
import layout_contract

HERE = Path(__file__).resolve().parent
DOS = (HERE.parent / 'src').exists()
SRC = HERE / ('SRC' if DOS else 'src')
EXPECTED_SHA = ('8af50938b8565376e187cd96de5a2e23124d41f4f157706fa22fbd7f3f5624da' if DOS else
                'b09645d1dd63e695e52d4b97f2254ba6079d2a0260aab0bbd2cfc1dda80467ec')
PLACEHOLDER = re.compile(r'\b(?:sub_\w*|g_\w*|d_\w*|loc_\w*|arg\d+|var\d+|tmp\d+|unk_\w*|pad_\w*)\b')


def digest_tokens(text):
    tokens = [m.group() for m in LEX.finditer(text)
              if not m.group().isspace() and not m.group().startswith(('/*', '//'))]
    return hashlib.sha256('\0'.join(tokens).encode()).hexdigest()


def scope_digest(text):
    for fn in reversed(functions(text)):
        text = text[:fn.start] + text[fn.end:]
    return digest_tokens(text)


def has_extern_definition(text, name):
    """Match declaration tokens, allowing independent column alignment."""
    code = mask(text)
    for declaration in re.finditer(r'\bextern\s+([^;]+\b' + re.escape(name) + r'\b[^;]*);', code):
        following = re.match(r'\s*([^;]+);', code[declaration.end():])
        if following and digest_tokens(declaration[1]) == digest_tokens(following[1]):
            return True
    return False


def validate_text(filename, text, contract, layouts):
    """Validate one source file without executing code or reading a binary."""
    errors = []
    code = mask(text)
    literals = mask(text, strings=False)
    if not text.startswith('/***************************************************************************\n * FU Globals |'):
        errors.append('missing file banner')
    if PLACEHOLDER.search(code):
        errors.append('placeholder identifier')
    if re.search(r'\b(?:asm|__asm|_asm|_emit)\b|#\s*pragma\s+inline', code):
        errors.append('unauthorized instruction source')
    intrinsic_code = code
    if DOS and filename.upper() == 'FUGLOB.H':
        for name, opcode in [('PUSHF', '9C'), ('POPF', '9D')]:
            pattern = r'^#define\s+' + name + r'\(\)\s+__emit__\(0x' + opcode + r'\)[ \t]*$'
            intrinsic_code, count = re.subn(pattern, '', intrinsic_code, flags=re.M)
            if count != 1:
                errors.append('missing approved flag intrinsic')
    if re.search(r'\b__emit__\b', intrinsic_code):
        errors.append('unauthorized instruction intrinsic')
    if re.search(r'(?:\\x[0-9a-fA-F]{1,2}){3}|(?:0x[0-9a-fA-F]{1,2}\s*,\s*){2}0x[0-9a-fA-F]{1,2}\b', literals):
        errors.append('raw hex byte run')
    found = functions(text)
    expected = {name: row for name, row in contract.items() if row['file'] == filename}
    if {fn.name for fn in found} != set(expected):
        errors.append('function inventory changed')
    for fn in found:
        addresses = re.findall(r'Original address:\s*([^\s]+)\.', fn.comment)
        wanted = expected.get(fn.name, {}).get('address')
        if addresses != [wanted]:
            errors.append('missing or incorrect function address: ' + fn.name)
        if not re.search(r'Original address:\s*[^\s]+\.\s*\*/$', fn.comment):
            errors.append('function comment must end with its address: ' + fn.name)
        prose = re.sub(r'Original address:.*', '', fn.comment, flags=re.S)
        if len(re.findall(r'\b\w+\b', prose)) < 5:
            errors.append('missing function purpose: ' + fn.name)
    for match in re.finditer(r'\bgoto\s+\w+\s*;', code):
        tail = text[match.end():text.find('\n', match.end()) if '\n' in text[match.end():] else len(text)]
        if '(sic)' not in tail:
            errors.append('unexplained goto')
    fields = structures(text)
    layout_fields = {(r['struct'], r['field']): r for r in layouts if r['field']}
    if filename.lower() == 'fuglob.h' and {(r['struct'], r['field']) for r in fields} != set(layout_fields):
        errors.append('structure field inventory changed')
    for field in fields:
        annotation = re.match(r'\s*/\*\s*\+0x([0-9A-Fa-f]+)\b', text[field['end']:])
        wanted = layout_fields.get((field['struct'], field['field']), {}).get('value')
        if annotation is None or int(annotation[1], 16) != wanted:
            errors.append('missing or incorrect field offset: ' + field['struct'] + '.' + field['field'])
    return errors


def check_map(contract):
    symbols = {}
    for segment, offset, name in re.findall(
            r'^\s*([0-9A-Fa-f]{4}):([0-9A-Fa-f]{4,8})\s+(?:[Ii]dle\s+)?_(\w+)\s*$',
            (HERE / 'DIALGLO.MAP').read_text(), re.M):
        if int(segment, 16):
            address = ('%02X:%04X' % (int(segment, 16), int(offset, 16)) if DOS else
                       '0x%08X' % (0x401000 + int(offset, 16)))
            symbols[name.upper() if DOS else name] = address
    for name, row in contract.items():
        if symbols.get(name.upper() if DOS else name) != row['address']:
            raise ValueError('Link-map function address changed: ' + name)


def audit_sources(check_link_map=False):
    contract = json.loads((HERE / 'source-contract.json').read_text())
    layouts = json.loads((HERE / 'structure-layouts.json').read_text())
    invariants = json.loads((HERE / 'source-invariants.json').read_text())
    names = json.loads((HERE / 'source-names.json').read_text())
    texts = {p.name: p.read_text() for p in sorted(SRC.iterdir()) if p.suffix.lower() in ('.c', '.h')}
    errors = []
    exported = set()
    for filename, text in texts.items():
        errors.extend(filename + ': ' + message for message in validate_text(filename, text, contract, layouts))
        if filename in invariants['file_scope'] and scope_digest(text) != invariants['file_scope'][filename]:
            errors.append(filename + ': file-scope tokens/order changed')
        for fn in functions(text):
            if 'EXPORT' in fn.signature:
                exported.add(fn.name)
            if fn.name in invariants['retained_routines']:
                if digest_tokens(text[fn.start:fn.end]) != invariants['retained_routines'][fn.name]:
                    errors.append(filename + ': retained routine changed')
    expected_exports = set(names['exports']) - {'_DebuggerHookData'}
    if exported != expected_exports:
        errors.append('exported source symbols changed')
    if not DOS:
        actual = hashlib.sha256((SRC / 'EXPORTS.TXT').read_bytes()).hexdigest()
        if actual != invariants['exports_sha256']:
            errors.append('exported symbol order/ordinals changed')
    else:
        code = mask(texts['DIALGLO.C'])
        for name in ('thunk1', 'thunk2', 'command_name', 'previous_input', 'current_time', 'current_date'):
            if not has_extern_definition(code, name):
                errors.append('missing extern-before-definition: ' + name)
        if code.index('int dispatch_global_command(') >= code.index('int fuglob('):
            errors.append('command dispatch must precede fuglob')
    if errors:
        raise ValueError('\n'.join(errors))
    if check_link_map:
        check_map(contract)
    return dict(files=len(texts), placeholders=0, functions=len(contract),
                function_addresses=len(contract), structure_fields=sum(bool(r['field']) for r in layouts),
                structure_size_checks=sum(not r['field'] for r in layouts),
                gotos=sum(len(re.findall(r'\bgoto\b', mask(t))) for t in texts.values()),
                explained_gotos=sum(len(re.findall(r'\bgoto\b', mask(t))) for t in texts.values()),
                unauthorized_instructions=0, unauthorized_hex_runs=0,
                sic_notes=sum(t.count('(sic)') for t in texts.values()))


def full_build():
    commands = (['build.py', 'compare.py'] if DOS else ['build_exact.py', 'verify_exact.py'])
    log = HERE / 'audit-build.log'
    with log.open('w') as output:
        for command in commands:
            result = subprocess.run([sys.executable, '-B', str(HERE / command)], cwd=HERE,
                                    stdout=output, stderr=subprocess.STDOUT)
            if result.returncode:
                raise RuntimeError(command + ' failed; see audit-build.log')
    built = HERE / 'DIALGLO.DLL'
    actual_sha = hashlib.sha256(built.read_bytes()).hexdigest()
    if actual_sha != EXPECTED_SHA:
        raise ValueError('Rebuilt DLL hash mismatch')
    temporary = HERE / '.audit-reference'
    try:
        if DOS:
            from compare import ARCHIVE
            with zipfile.ZipFile(ARCHIVE) as archive:
                inner = next(n for n in archive.namelist() if n.upper().endswith('DIALGLO.ZIP'))
                with zipfile.ZipFile(io.BytesIO(archive.read(inner))) as nested:
                    data = nested.read(next(n for n in nested.namelist() if n.upper() == 'DIALGLO.DLL'))
            temporary.mkdir(exist_ok=True)
            reference = temporary / 'DIALGLO.DLL'
            reference.write_bytes(data)
        else:
            reference = HERE / 'reference/DIALGLO.DLL'
        if hashlib.sha256(reference.read_bytes()).hexdigest() != EXPECTED_SHA:
            raise ValueError('Reference DLL hash mismatch')
        result = subprocess.run(['cmp', '-s', str(built), str(reference)])
        if result.returncode:
            raise ValueError('cmp -s failed with exit %d' % result.returncode)
    finally:
        if temporary.exists():
            shutil.rmtree(temporary)
    layout_contract.verify(HERE / ('work/LAYOUT.OBJ' if DOS else 'OBJ/LAYOUT.obj'))
    return dict(clean_build=True, cmp_exit=0, sha256=actual_sha, bytes=built.stat().st_size)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source-only', action='store_true', help='skip the compiler and DLL comparison')
    options = parser.parse_args()
    result = audit_sources()
    if not options.source_only:
        result.update(full_build())
        # The rebuilt map and object are fresh; never report a stale success.
        audit_sources(check_link_map=True)
    (HERE / 'audit-result.json').write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
