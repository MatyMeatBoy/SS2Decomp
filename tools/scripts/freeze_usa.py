"""Freeze ROM-free coverage and symbols only after both exact builds."""
import csv
import hashlib
import json
from pathlib import Path
from rom_regions import verify_rom

ROOT = Path(__file__).resolve().parents[2]
FILE = 'tools/config/usa_exact.json'
BASE = 0x08000000


def inputs(root):
    paths = [p for folder in ('src', 'asm', 'include', 'data') for p in (root / folder).rglob('*')
             if p.suffix in ('.h', '.inc', '.s', '.c')]
    paths.extend(root / name for name in ('Makefile', 'ld_script.ld', 'tools/scripts/region_build.py',
                                          'tools/config/region_symbols_usa.json'))
    h = hashlib.sha256()
    for p in sorted(paths, key=lambda x: x.relative_to(root).as_posix()):
        h.update(p.relative_to(root).as_posix().encode() + b'\0')
        h.update(hashlib.sha256(p.read_bytes().replace(b'\r\n', b'\n')).digest())
    return h.hexdigest()


def freeze():
    from region_build import build
    out = ROOT / 'build/regions/usa'
    report = build('usa', ROOT / 'baserom_usa.gba', out, ROOT / 'shiningsoul2_usa.gba')
    verify_rom(ROOT / 'shiningsoul2_eu.gba', 'eu')
    verify_rom(ROOT / 'shiningsoul2_usa.gba', 'usa')
    rows = sorted((int(f['address'], 16) - BASE, f['bytes'], f.get('canonical_eu_symbol') or f['symbol'])
                  for group in ('functions', 'relocated_functions', 'region_only_functions') for f in report[group])
    support = [(int(f['address'], 16) - BASE, f['bytes'], f['kind']) for f in report['support_intervals']]
    snapshot = dict(inputs=inputs(ROOT), sha1=report['identity']['sha1'], functions=rows,
                    support=support, reference=report['reference_bytes'])
    (ROOT / FILE).write_text(json.dumps(snapshot, separators=(',', ':')).replace('],[', '],\n[') + '\n',
                             encoding='utf-8', newline='\n')


def apply(root, report, raw):
    path = root / FILE
    if not path.exists():
        return
    eu, usa = (report['regions'][key] for key in ('eu', 'usa'))
    lo, hi = eu['data_rom_offsets']
    copied = sum(max(0, min(hi, x['rom_offset'] + x['size']) - max(lo, x['rom_offset']))
                 for x in raw if x['file'] == 'baserom.gba')
    eu['data'].update(done=hi-lo-copied, percent=100*(hi-lo-copied)/(hi-lo))
    receipt = json.loads(path.read_text(encoding='utf-8'))
    if receipt['inputs'] != inputs(root) or receipt['sha1'] != usa['rom_sha1']:
        usa['excluded_receipts'].append({'reason': 'Rebuild with freeze_usa.py to refresh the USA receipt'})
        return
    low, split = usa['code_rom_offsets']
    end = usa['data_rom_offsets'][1]
    cursor = code = data = 0
    for start, size, label in sorted(receipt['functions'] + receipt['support']):
        if start < cursor or size <= 0 or start + size > end:
            raise ValueError('Invalid USA placement: ' + label)
        cursor = start + size
        code += max(0, min(cursor, split) - max(low, start))
        data += max(0, cursor - max(split, start))
    if sum(row[1] for row in receipt['functions'] + receipt['support']) + receipt['reference'] != end:
        raise ValueError('Incomplete USA accounting')
    usa['code'].update(matching=code, percent=100*code/(split-low))
    usa['data'].update(done=data, percent=100*data/(end-split))
    usa['admitted_c_functions'] = [f[2] for f in receipt['functions']]
    usa['placements'] = receipt['functions']
    usa['evidence_revision'] = receipt['inputs']


def names(report, out, modules):
    placements = report['regions']['usa'].get('placements')
    if not placements:
        return
    lookup = {f['name']: f.get('display_name', f['name']) for m in modules for f in m['funcs']}
    # usa_only.c installs the dialogue callback and enqueues tag 0x92 respectively.
    # m4a_1_rest.c increments repN or branches indefinitely for a zero repeat count.
    lookup.update(usa_sub_0805E02C='StartDialogueTaskAtLayout',
                  usa_sub_08067CA4='EnqueueLinkEntityPosition', sub_080B6A08='ply_rept')
    with (out / 'usa_functions.csv').open('w', encoding='utf-8', newline='') as stream:
        writer = csv.writer(stream, lineterminator='\n')
        writer.writerow(['usa_address', 'bytes', 'source_symbol', 'display_name'])
        for start, size, symbol in placements:
            writer.writerow(['0x%08X' % (BASE + start), size, symbol, lookup.get(symbol, symbol)])


if __name__ == '__main__':
    freeze()
