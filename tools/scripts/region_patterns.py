#!/usr/bin/env python3
"""Try recurring regional source rewrites on unplaced EU C functions (JP first).

Each rewrite is the identity in the EU build (JP_VAL(other, jp) is `other` outside REGION_JP), so EU
output cannot change. For every unplaced function the rewrites are tried greedily, one occurrence at
a time, and kept only while the -DREGION_<REGION> object of the module gets closer to the regional
ROM; the final result is kept only when the function matches exactly (or with --keep-better).

Rewrites:
  shift   `>> 1` -> `>> JP_VAL(1, 0)`              (JP does not halve text lengths when centering)
  stride  `s = PLAYER_SIZE; ... s *= i;`  -> JP: `s = i * PLAYER_SIZE;` (multiply by constant)
  size    `* PLAYER_SIZE` / `*= PLAYER_SIZE` operand order swaps under JP
  reg     `register T v asm("rN")` -> JP_NOASM("rN") or asm(JP_ALT("rN", "rM"))

    python3 tools/scripts/region_patterns.py --region jp [FUNC ...] [--max-size N]
"""
import argparse
import re

from rom_regions import ROOT, load_profiles
import region_autofix
import region_build
import region_diff


def occurrences(body):
    """[(start, end, replacement)] candidate rewrites inside body (several may share a span)."""
    found = []
    masked = re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: ' ' * len(m[0]), body, flags=re.S)
    for match in re.finditer(r'>>\s*1(?![\w.])', masked):
        found.append((match.start(), match.end(), '>> JP_VAL(1, 0)'))
    for match in re.finditer(r'(?m)^(?P<indent>[ \t]*)(?P<decl>(?:u32|s32|int|u16|s16)\s+)?(?P<var>\w+)\s*=\s*PLAYER_SIZE\s*;'
                             r'(?P<mid>(?:\s*\n)*?[ \t]*)(?P=var)\s*\*=\s*(?P<index>\w+)\s*;', masked):
        indent, decl, var, index = match['indent'], match['decl'] or '', match['var'], match['index']
        text = ('#ifdef REGION_JP\n%s%s%s = %s * PLAYER_SIZE;\n#else\n%s\n#endif'
                % (indent, decl, var, index, body[match.start():match.end()]))
        found.append((match.start(), match.end(), text))
    for match in re.finditer(r'\b(\w+)\s*\*\s*PLAYER_SIZE\b', masked):
        found.append((match.start(), match.end(), 'JP_VAL(%s * PLAYER_SIZE, PLAYER_SIZE * %s)' % (match[1], match[1])))
    for match in re.finditer(r'\basm\s*\(\s*"(r\d+|ip|sl|fp|r1[0-2])"\s*\)', masked):
        if not re.search(r'\bregister\b[^;{}()]*$', masked[max(0, match.start() - 120):match.start()]):
            continue
        reg = match[1]
        found.append((match.start(), match.end(), 'JP_NOASM("%s")' % reg))
        for other in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'):
            if other != reg:
                found.append((match.start(), match.end(), 'asm(JP_ALT("%s", "%s"))' % (reg, other)))
    return found


def apply(body, items, chosen):
    out, cursor = [], 0
    for index, (start, end, text) in sorted(enumerate(items), key=lambda item: item[1][0]):
        if index in chosen:
            out.append(body[cursor:start])
            out.append(text)
            cursor = end
    out.append(body[cursor:])
    return ''.join(out)


def search(checker, module, name, address, keep_better=False):
    path = ROOT / 'src' / (module + '.c')
    original = path.read_text(encoding='utf-8')
    span = region_autofix.function_span(original, name)
    if span is None:
        return None, 'definition not found'
    head, body, tail = original[:span[0]], original[span[0]:span[1]], original[span[1]:]
    items = occurrences(body)
    if not items:
        return None, 'no candidate'

    def score(chosen):
        path.write_text(head + apply(body, items, chosen) + tail, encoding='utf-8')
        return checker.score(module, name, address)

    keep = False
    try:
        chosen = set()
        best = start = score(chosen)
        if best is None or best == 0:
            return None, 'no build' if best is None else 'already equal'
        improved = True
        while improved and best:
            improved = False
            for index in range(len(items)):
                span = items[index][:2]
                trial = {other for other in chosen if items[other][:2] != span} ^ ({index} - chosen)
                value = score(trial)
                if value is not None and value < best:
                    best, chosen, improved = value, trial, True
                    if not best:
                        break
        if best == 0 or (keep_better and best < start):
            path.write_text(head + apply(body, items, chosen) + tail, encoding='utf-8')
            keep = True
        return best, '%d -> %d with %d rewrites' % (start, best, len(chosen))
    finally:
        if not keep:
            path.write_text(original, encoding='utf-8')
        checker.compile(module)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--region', choices=('usa', 'jp'), default='jp')
    parser.add_argument('--max-size', type=int, default=6000)
    parser.add_argument('--keep-better', action='store_true')
    parser.add_argument('funcs', nargs='*')
    args = parser.parse_args(argv)
    rom = (ROOT / load_profiles()[args.region]['filename']).read_bytes()
    symbols, fragments, eu_address, relocations, placed, keys = region_diff.candidates(args.region)
    done = {eu for eu, _ in placed}
    checker = region_autofix.Checker(args.region)
    fixed = 0
    for fragment in fragments:
        eu = eu_address.get(fragment.name)
        if eu is None or eu in done or fragment.name not in relocations:
            continue
        if args.funcs and fragment.name not in args.funcs:
            continue
        if len(fragment.data) > args.max_size:
            continue
        relocs = relocations[fragment.name]
        address = min(region_diff.guesses(fragment, eu, placed, keys, relocs, rom),
                      key=lambda item: region_diff.difference(fragment, relocs, rom, item))
        best, message = search(checker, fragment.module, fragment.name, address, args.keep_better)
        if best is not None:
            print('%s: %s' % (fragment.name, message), flush=True)
            fixed += best == 0
    print('%d functions fixed' % fixed)


if __name__ == '__main__':
    main()
