"""Mutation tests for the source audit's failure modes; no DLL execution."""
from pathlib import Path
import json
import re
import struct
import unittest
from unittest.mock import patch

import audit_source as audit
from source_inventory import functions, structures
import layout_contract

HERE = Path(__file__).resolve().parent
CONTRACT = json.loads((HERE / 'source-contract.json').read_text())
LAYOUTS = json.loads((HERE / 'structure-layouts.json').read_text())
HEADER = 'FUGLOB.H' if audit.DOS else 'fuglob.h'


class SourceAuditTests(unittest.TestCase):
    def source(self, name='FUEDIT.C'):
        return (audit.SRC / name).read_text()

    def errors(self, text, name='FUEDIT.C'):
        return audit.validate_text(name, text, CONTRACT, LAYOUTS)

    def rejects(self, text, reason, name='FUEDIT.C'):
        self.assertTrue(any(reason in e for e in self.errors(text, name)), reason)

    def test_current_sources(self):
        for path in audit.SRC.iterdir():
            if path.suffix.lower() in ('.c', '.h'):
                with self.subTest(file=path.name):
                    self.assertEqual(self.errors(path.read_text(), path.name), [])

    def test_all_placeholder_families(self):
        for identifier in ('sub_test', 'g_test', 'd_test', 'loc_test', 'arg1', 'var20',
                           'tmp3', 'unk_test', 'pad_test'):
            with self.subTest(identifier=identifier):
                self.rejects(self.source() + '\nint ' + identifier + ';\n', 'placeholder')

    def test_comment_and_string_are_not_identifiers(self):
        text = self.source() + '\n/* arg1 { } */\nchar *example = "tmp2 { }";\n'
        self.assertFalse(any('placeholder' in e for e in self.errors(text)))

    def test_removed_header(self):
        self.rejects(re.sub(r'^/\*.*?\*/\s*', '', self.source(), count=1, flags=re.S), 'banner')

    def test_removed_function_address(self):
        text = re.sub(r'Original address: [^\n]+', 'Address intentionally omitted.', self.source(), count=1)
        self.rejects(text, 'function address')

    def test_incorrect_function_address(self):
        text = re.sub(r'Original address: [^\n]+', 'Original address: 00:0000.', self.source(), count=1)
        self.rejects(text, 'function address')

    def test_address_not_last(self):
        text = re.sub(r'(Original address: [^\n]+)', r'\1\n * Unexpected trailing text.', self.source(), count=1)
        self.rejects(text, 'must end with its address')

    def test_new_function_cannot_escape_coverage(self):
        self.rejects(self.source() + '\nint undocumented(void)\n{\nreturn 0;\n}\n', 'inventory')

    def test_missing_field_offset(self):
        self.rejects(re.sub(r'\+0x[0-9A-F]+', 'offset omitted', self.source(HEADER), count=1),
                     'field offset', HEADER)

    def test_wrong_field_offset(self):
        self.rejects(re.sub(r'\+0x[0-9A-F]+', '+0xFFFF', self.source(HEADER), count=1),
                     'field offset', HEADER)

    def test_new_field_cannot_escape_coverage(self):
        text = self.source(HEADER).replace('struct fu_config {', 'struct fu_config {\nchar surprise;', 1)
        self.rejects(text, 'field inventory', HEADER)

    def test_nested_fields_are_inventoried(self):
        example = 'struct outer { int a; struct { char b; long c; } inner[2]; };'
        self.assertEqual([f['field'] for f in structures(example)], ['a', 'inner', 'inner[0].b', 'inner[0].c'])

    def test_missing_goto_explanation(self):
        # Cover the rule on both editions, including NT where there are no
        # present-day jumps to mutate.
        self.rejects(self.source() + '\nvoid extra(void) { goto exit; exit: return; }\n', 'unexplained goto')

    def test_explained_goto(self):
        text = self.source() + '\nvoid extra(void) { goto exit; /* (sic) compiler exit */\nexit: return; }\n'
        self.assertFalse(any('unexplained goto' in e for e in self.errors(text)))

    def test_unauthorized_instructions(self):
        for instruction in ('asm', '__asm', '_asm', '_emit', '__emit__(1);', '#pragma inline'):
            with self.subTest(instruction=instruction):
                self.rejects(self.source() + '\n' + instruction + '\n', 'instruction')

    def test_raw_hex_byte_runs(self):
        for addition in (r'char *bytes = "\x01\x02\x03";', 'int bytes[] = {0x01, 0x02, 0x03};'):
            self.rejects(self.source() + '\n' + addition + '\n', 'hex byte run')

    def test_multiline_pointer_definition_with_literal_braces(self):
        text = '/* heading */\nchar *sample(int a,\n int b)\n{\nreturn "{;}";\n}\n'
        self.assertEqual([f.name for f in functions(text)], ['sample'])

    def test_scope_order_fingerprint(self):
        original = 'int first;\nint second;\nvoid f(void) { first++; }\n'
        reordered = 'int second;\nint first;\nvoid f(void) { first++; }\n'
        self.assertNotEqual(audit.scope_digest(original), audit.scope_digest(reordered))
        self.assertEqual(audit.scope_digest(original), audit.scope_digest(original.replace('first++', 'first--')))

    def test_extern_pairs_allow_alignment_but_not_intervening_declarations(self):
        aligned = 'extern struct hook item;\n/* retained pair */\nstruct hook        item;'
        self.assertTrue(audit.has_extern_definition(aligned, 'item'))
        self.assertFalse(audit.has_extern_definition('extern int item;\nint other;\nint item;', 'item'))
        self.assertFalse(audit.has_extern_definition('extern int item;\nlong item;', 'item'))

    def test_compiler_probe_covers_every_field_and_size(self):
        expressions = [e['expression'] for e in layout_contract.entries()]
        self.assertEqual(expressions, [r['expression'] for r in LAYOUTS])
        self.assertEqual(len(expressions), len(set(expressions)))
        probe = layout_contract.probe()
        self.assertEqual(probe.count('typedef char layout_check_'), len(expressions))

    def test_omf_zero_checksum_and_split_records(self):
        values = list(range(len(layout_contract.entries())))
        raw = layout_contract.MAGIC + struct.pack('<%dH' % len(values), *values)
        records = []
        for offset in range(0, len(raw), 80):
            payload = b'\x01' + struct.pack('<I', offset) + raw[offset:offset + 80]
            records.append(b'\xa1' + struct.pack('<H', len(payload) + 1) + payload + b'\0')
        with patch.object(Path, 'read_bytes', return_value=b''.join(records)):
            result = layout_contract.values('compiler.obj')
        self.assertEqual([r['value'] for r in result], values)

    def test_link_map_addresses(self):
        audit.check_map(CONTRACT)


if __name__ == '__main__':
    unittest.main()
