"""Lexical C inventory used by the source audit; never preprocesses vendor code."""
from dataclasses import dataclass
import re

LEX = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|\d+(?:[A-Za-z0-9_.])*|\s+|.', re.S)


def mask(text, strings=True):
    def replace(match):
        token = match.group()
        if token.startswith(('/*', '//')) or (strings and token.startswith(('"', "'"))):
            return re.sub(r'[^\n]', ' ', token)
        return token
    return LEX.sub(replace, text)


@dataclass
class Function:
    name: str
    start: int
    brace: int
    end: int
    signature: str
    comment: str


def functions(text):
    code = mask(text)
    found = []
    depth = 0
    start = 0
    active = None
    for match in re.finditer(r'[{};]', code):
        symbol = match.group()
        if symbol == '{':
            if depth == 0:
                prefix = code[start:match.start()]
                # A definition's signature ends at this opening brace. Includes,
                # comments and earlier preprocessor lines are not declarations.
                signature = re.search(r'([^;{}\n]+?\b([A-Za-z_]\w*)\s*\([^;{}]*\))\s*$', prefix)
                if signature:
                    pos = start + signature.start(1)
                    line = text.rfind('\n', 0, pos) + 1
                    preceding = text[:line].rstrip()
                    comment = re.search(r'/\*([^*]|\*(?!/))*\*/$', preceding, re.S)
                    active = (signature.group(2), line, match.start(), text[line:match.start()].strip(), comment.group() if comment else '')
            depth += 1
        elif symbol == '}':
            depth -= 1
            if depth == 0:
                if active:
                    name, pos, brace, signature, comment = active
                    found.append(Function(name, pos, brace, match.end(), signature, comment))
                    active = None
                start = match.end()
        elif depth == 0:
            start = match.end()
    return found


def rename(text, mapping):
    return LEX.sub(lambda m: mapping.get(m.group(), m.group()) if re.fullmatch(r'[A-Za-z_]\w*', m.group()) else m.group(), text)


def structures(text):
    """Return each field with its header position and enclosing record path.

    Anonymous nested records use paths such as swm[0].cmd. A nested field's
    displayed offset is relative to that nested record, rather than the outer
    configuration record. The compiler checks both forms in the layout probe.
    """
    code = mask(text)
    result = []

    def fields(tag, begin, end, prefix='', base=''):
        cursor = begin
        depth = 0
        nested = None
        for m in re.finditer(r'[{};]', code[begin:end]):
            pos = begin + m.start()
            ch = m.group()
            if ch == '{':
                if depth == 0:
                    nested = pos
                depth += 1
            elif ch == '}':
                depth -= 1
            elif depth == 0:
                declaration = code[cursor:pos].strip()
                if not declaration:
                    cursor = pos + 1
                    continue
                if nested is not None:
                    close = code.rfind('}', nested, pos)
                    tail = code[close + 1:pos]
                    member = re.search(r'(\w+)\s*((?:\[[^]]+\]\s*)*)$', tail)
                else:
                    member = re.search(r'\(\s*\*\s*(\w+)\s*\)', declaration)
                    if not member:
                        member = re.search(r'(\w+)\s*((?:\[[^]]+\]\s*)*)$', declaration)
                if not member:
                    raise ValueError('Unsupported field declaration in ' + tag)
                name = member[1]
                field_start = cursor + len(code[cursor:pos]) - len(code[cursor:pos].lstrip())
                entry = dict(struct=tag, field=prefix + name, base=base,
                             start=field_start, end=pos + 1,
                             declaration=declaration, nested=nested is not None)
                result.append(entry)
                if nested is not None:
                    suffix = '[0]' if '[' in tail else ''
                    fields(tag, nested + 1, close, prefix + name + suffix + '.', prefix + name)
                nested = None
                cursor = pos + 1

    for match in re.finditer(r'^struct\s+(\w+)\s*\{', code, re.M):
        begin = match.end()
        depth = 1
        for m in re.finditer(r'[{}]', code[begin:]):
            depth += 1 if m.group() == '{' else -1
            if depth == 0:
                fields(match[1], begin, begin + m.start())
                break
        else:
            raise ValueError('Unterminated structure: ' + match[1])
    return result
