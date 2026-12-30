"""Check zh-CN.ini; optionally compare with a game-generated en.ini."""
import re
import sys
from pathlib import Path


def read(path):
    values = {}
    section = ''
    for number, raw in enumerate(path.read_text(encoding='utf-8-sig').splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith(';'):
            continue
        if line.startswith('[') and line.endswith(']'):
            section = line[1:-1]
            continue
        key, sep, value = line.partition('=')
        name = (section, key.strip())
        if not sep or not name[1] or name in values:
            raise ValueError(f'{path}:{number}: invalid or duplicate entry {name}')
        values[name] = value.strip()
    return values


pack = read(Path(__file__).resolve().parents[1] / 'plugins/VIronMan/lang/zh-CN.ini')
if pack.pop(('', 'Font')) or len(pack) != 158 or not all(pack.values()):
    sys.exit('Expected automatic font selection and 158 non-empty strings')


def placeholders(values):
    return {name: sorted(re.findall(r'\{[0-9]+\}', value))
            for name, value in values.items() if '{' in value or '}' in value}


expected = {('Messages', 'SuitOnline'): ['{0}'], ('Display', 'Mach'): ['{0}'],
            ('Display', 'Ground'): ['{0}'], ('Cars', 'SeatsTaken'): ['{0}'],
            ('Cars', 'SeatsTakenOf'): ['{0}', '{1}']}
if placeholders(pack) != expected:
    sys.exit('Incorrect placeholders in zh-CN.ini')
if len(sys.argv) == 2:
    original = read(Path(sys.argv[1]))
    original.pop(('', 'Font'))
    if pack.keys() != original.keys() or placeholders(pack) != placeholders(original):
        sys.exit('Mismatched keys or placeholders: ' + str(pack.keys() ^ original.keys()))
print('zh-CN: 158 entries, 5 formatted strings')
