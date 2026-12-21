#!/usr/bin/env python3
"""Remove region-only C definitions that a relocated EU function now covers.

When a shared-source layout macro lets region_symbols.py place an EU function at the address of a
src/regions/<region>/*.c definition, the regional build would get two fragments for one interval
("C fragment overlap"). This deletes each such <region>_sub_<ADDRESS> definition together with the
comment block right above it. Run it after region_symbols.py, then make REGION=<region> compare.

    python3 tools/scripts/region_prune.py --region jp [--dry-run]
"""
import argparse
import json
import re

from rom_regions import ROOT
import region_autofix


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--region', choices=('usa', 'jp'), required=True)
    parser.add_argument('--dry-run', action='store_true')
    args = parser.parse_args(argv)
    table = json.loads((ROOT / 'tools/config' / ('region_symbols_%s.json' % args.region)).read_text())
    placed = {int(value, 16) & ~1 for value in table['functions'].values()}
    removed = 0
    for path in sorted((ROOT / 'src/regions' / args.region).glob('*.c')):
        text = path.read_text(encoding='utf-8')
        names = [m[0] for m in re.finditer(r'\b%s_sub_([0-9A-F]{8})(?=\s*\()' % args.region, text)
                 if int(m[1], 16) in placed]
        for name in dict.fromkeys(names):
            span = region_autofix.definition_span(text, name)
            if span is None:
                continue
            start, end = span
            # Take the comment block (and blank lines) directly above the definition.
            head = text[:start]
            match = re.search(r'(?:\n[ \t]*/\*(?:(?!\*/).)*\*/[ \t]*)?\n*$', head, re.S)
            if match:
                start = match.start() + 1 if match.group(0).startswith('\n') else match.start()
            print('%s: remove %s' % (path.name, name))
            text = text[:start] + text[end:].lstrip('\n')
            if not text[:start].endswith('\n\n'):
                text = text[:start].rstrip('\n') + '\n\n' + text[start:]
            removed += 1
        if not args.dry_run:
            path.write_text(text, encoding='utf-8')
    print('%d definitions %s' % (removed, 'would be removed' if args.dry_run else 'removed'))


if __name__ == '__main__':
    main()
