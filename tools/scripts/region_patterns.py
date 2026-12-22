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
  usa     a shared `#if defined(REGION_USA) || defined(REGION_JP)` block (also in inline helpers)
          back to USA only, so JP takes the EU branch
  flags   local-player lock `... sub_080020F4() ...; p->flags |= 1;` (or &= ~1) -> JP:
          `((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;`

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
    flag = re.compile(r'(?:[^;{}]*\bsub_080020F4\(\)[^;{}]*;)(?:[^;{}]*;){0,3}?[^;{}]*'
                      r'(?:->\s*flags|\.flags|PLAYER_FIELD\(0x30\)\)|\+\s*0x30\))\s*(?P<op>\|=\s*1|&=\s*~\s*1u?)\s*;')
    for match in flag.finditer(masked):
        start = match.start()
        while start < match.end() and body[start] in ' \t\n':
            start += 1
        op = '|= 1' if match['op'].startswith('|') else '&= ~1'
        original = body[start:match.end()]
        for form in ('((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags %s;',
                     'gUnk_03003CE0[sub_080020F4()].flags %s;'):
            found.append((start, match.end(), '\n#ifdef REGION_JP\n' + form % op + '\n#else\n' + original + '\n#endif\n'))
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


KINDS = None


def kind(text):
    if text in ('#ifdef REGION_USA', '#ifndef REGION_USA'):
        return 'usa'
    if text.startswith('>>'):
        return 'shift'
    if 'struct Player *' in text or '].flags' in text:
        return 'flags'
    if text.startswith('#ifdef REGION_JP') or '\n#ifdef REGION_JP' in text:
        return 'stride'
    if 'asm' in text:
        return 'reg'
    return 'size'


def search(checker, module, name, address, keep_better=False):
    path = ROOT / 'src' / (module + '.c')
    original = path.read_text(encoding='utf-8')
    span = region_autofix.function_span(original, name)
    if span is None:
        return None, 'definition not found'
    spans = [span] + [item for item in region_autofix.helper_spans(original, original[span[0]:span[1]])
                      if item[1] <= span[0] or item[0] >= span[1]]
    items = []
    for low, high in spans:
        items += [(low + a, low + b, text) for a, b, text in occurrences(original[low:high])]
        for match in re.finditer(r'(?m)^#if defined\(REGION_USA\) \|\| defined\(REGION_JP\)$', original[low:high]):
            items.append((low + match.start(), low + match.end(), '#ifdef REGION_USA'))
        for match in re.finditer(r'(?m)^#if !defined\(REGION_USA\) && !defined\(REGION_JP\)$', original[low:high]):
            items.append((low + match.start(), low + match.end(), '#ifndef REGION_USA'))
    items = [item for item in items if KINDS is None or kind(item[2]) in KINDS]
    if not items:
        return None, 'no candidate'

    def score(chosen):
        path.write_text(apply(original, items, chosen), encoding='utf-8')
        return checker.score(module, name, address)

    keep = False
    try:
        chosen = set()
        best = initial = score(chosen)
        if best is None or best == 0:
            return None, 'no build' if best is None else 'already equal'
        improved = True
        while improved and best:
            improved = False
            for index in range(len(items)):
                low, high = items[index][:2]
                trial = {other for other in chosen
                         if items[other][1] <= low or items[other][0] >= high} | ({index} - chosen)
                value = score(trial)
                if value is not None and value < best:
                    best, chosen, improved = value, trial, True
                    if not best:
                        break
        if best == 0 or (keep_better and best < initial):
            path.write_text(apply(original, items, chosen), encoding='utf-8')
            keep = True
        return best, '%d -> %d with %d rewrites' % (initial, best, len(chosen))
    finally:
        if not keep:
            path.write_text(original, encoding='utf-8')
        checker.compile(module)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--region', choices=('usa', 'jp'), default='jp')
    parser.add_argument('--max-size', type=int, default=6000)
    parser.add_argument('--keep-better', action='store_true')
    parser.add_argument('--modules', help='comma-separated module names to restrict the run to')
    parser.add_argument('--only', help='comma-separated rewrite kinds (shift,stride,size,reg,flags,usa)')
    parser.add_argument('funcs', nargs='*')
    args = parser.parse_args(argv)
    global KINDS
    KINDS = set(args.only.split(',')) if args.only else None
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
        if args.modules and fragment.module not in args.modules.split(','):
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
