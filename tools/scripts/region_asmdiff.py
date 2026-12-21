#!/usr/bin/env python3
"""Side-by-side instruction diff of the -DREGION_<REGION> build of an EU C function against the
regional ROM, with the regional function's own extent (it may be longer or shorter than EU).

    python3 tools/scripts/region_asmdiff.py --region jp FUNC [--address 0x0800....] [--size N]

Branch/call targets and pc-relative loads are normalised (only the mnemonic and registers are
compared), so the remaining lines are real code differences. The regional extent ends at the
first `push {.., lr}` after the last return seen (override with --size). Uses the existing variant
build (run region_symbols.py first).
"""
import argparse
import difflib
import re
import subprocess
import tempfile

from rom_regions import ROOT, load_profiles
import region_build
import region_diff
import region_symbols


def disassemble(data, address, prefix='arm-none-eabi-'):
    with tempfile.NamedTemporaryFile(suffix='.bin') as stream:
        stream.write(data)
        stream.flush()
        text = subprocess.run([prefix + 'objdump', '-D', '-b', 'binary', '-marmv4t', '-Mforce-thumb',
                               '--adjust-vma=0x%x' % address, stream.name],
                              capture_output=True, text=True, check=True).stdout
    rows = []
    for line in text.splitlines():
        parts = line.split('\t')
        if len(parts) >= 3 and parts[0].strip().endswith(':'):
            rows.append((int(parts[0].strip()[:-1], 16), parts[1].strip(), ' '.join(parts[2:]).strip()))
    # Word-aligned 0x08xxxxxx words (jump tables, literal pools) are shown as data.
    out, index = [], 0
    while index < len(rows):
        addr, raw, text = rows[index]
        if index + 1 < len(rows) and len(raw) == 4 and len(rows[index + 1][1]) == 4 and not addr & 3 \
                and rows[index + 1][1][:2] in ('08', '03', '02', '06', '04', '05', '07') and rows[index + 1][0] == addr + 2:
            out.append((addr, raw, '.word 0x%s%s' % (rows[index + 1][1], raw)))
            index += 2
            continue
        out.append(rows[index])
        index += 1
    return out


def normalise(text):
    text = re.sub(r'\s*[@;].*$', '', text)
    text = re.sub(r'\b(b[a-z.]*|bl)\s+0x[0-9a-f]+.*$', r'\1 <target>', text)
    text = re.sub(r'\[pc, #\d+\]', '[pc, <lit>]', text)
    text = re.sub(r'add\s+(r\d), pc, #\d+', r'add \1, pc, <lit>', text)
    text = re.sub(r'^\.word 0x0[0-9a-f]+', '.word <addr>', text)
    return text


def regional_extent(rom, start, minimum):
    """Return the size of the function at start: past the last return before the next push-lr."""
    offset = start - region_build.ROM_BASE
    position, seen_return = 0, False
    while offset + position + 2 <= len(rom) and position < 0x4000:
        half = int.from_bytes(rom[offset + position:offset + position + 2], 'little')
        if position and half & 0xFF00 == 0xB500 and seen_return and position >= 4:
            return position
        if half & 0xFF00 == 0xBD00 or half & 0xFF87 == 0x4700:  # pop {.., pc} / bx rN
            seen_return = True
        position += 2
    return max(minimum, position)


def known_extent(region, address):
    """Distance to the next regional function start known from the last regional build report."""
    import json
    report = ROOT / 'build/regions' / region / 'report.json'
    if not report.exists():
        return None
    data = json.loads(report.read_text(encoding='utf-8'))
    starts = sorted(int(item['address'], 16) for key in ('functions', 'relocated_functions', 'region_only_functions')
                    for item in data[key])
    extra = ROOT / 'build/regions' / region / 'starts.txt'  # region_starts.py
    if extra.exists():
        starts = sorted(set(starts) | {int(line, 16) for line in extra.read_text().split()})
    later = [start for start in starts if start > address]
    return later[0] - address if later and later[0] - address < 0x4000 else None


def compare(fragment, address, size, rom):
    mine = disassemble(fragment.data, address)
    theirs = disassemble(rom[address - region_build.ROM_BASE:][:size], address)
    a = [normalise(row[2]) for row in mine]
    b = [normalise(row[2]) for row in theirs]
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return mine, theirs, matcher.get_opcodes()


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--region', choices=('usa', 'jp'), default='jp')
    parser.add_argument('func', nargs='?', help='omit to rank every unplaced EU C function')
    parser.add_argument('--address', type=lambda text: int(text, 16))
    parser.add_argument('--size', type=lambda text: int(text, 0))
    parser.add_argument('--context', type=int, default=3)
    parser.add_argument('--all', action='store_true', help='print the whole side-by-side listing')
    args = parser.parse_args(argv)
    rom = (ROOT / load_profiles()[args.region]['filename']).read_bytes()
    symbols, fragments, eu_address, relocations, placed, keys = region_diff.candidates(args.region)

    def locate(fragment):
        relocs = relocations.get(fragment.name, [])
        options = region_diff.guesses(fragment, eu_address[fragment.name], placed, keys, relocs, rom)
        return min(options, key=lambda item: region_diff.difference(fragment, relocs, rom, item))

    if not args.func:
        done = {eu for eu, _ in placed}
        rows = []
        for fragment in fragments:
            eu = eu_address.get(fragment.name)
            if eu is None or eu in done or fragment.name not in relocations:
                continue
            if eu == fragment.address and rom[eu - region_build.ROM_BASE:][:len(fragment.data)] == fragment.data:
                continue
            address = locate(fragment)
            size = known_extent(args.region, address) or regional_extent(rom, address, 2)
            _, _, opcodes = compare(fragment, address, size, rom)
            changes = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in opcodes if tag != 'equal')
            halfwords = region_diff.difference(fragment, relocations[fragment.name], rom, address)
            rows.append((changes, halfwords, fragment.name, fragment.module, len(fragment.data), address, size))
        rows.sort()
        for row in rows:
            print('%4d %4d  %-28s %-16s %5d  0x%08X %5d' % row)
        print('%d unplaced EU C functions' % len(rows))
        return
    fragment = next((item for item in fragments if item.name == args.func), None)
    if fragment is None:
        raise SystemExit('%s is not a C function' % args.func)
    address = args.address or locate(fragment)
    size = args.size or known_extent(args.region, address) or regional_extent(rom, address, 2)
    mine, theirs, opcodes = compare(fragment, address, size, rom)
    print('%s: variant %d bytes, %s 0x%08X %d bytes' % (args.func, len(fragment.data), args.region, address, size))
    changes = 0
    for tag, i1, i2, j1, j2 in opcodes:
        if tag == 'equal':
            if args.all:
                for i, j in zip(range(i1, i2), range(j1, j2)):
                    print('  %06X %-34s  %06X %s' % (mine[i][0] & 0xFFFFFF, mine[i][2][:34], theirs[j][0] & 0xFFFFFF, theirs[j][2]))
            continue
        changes += max(i2 - i1, j2 - j1)
        print('@@ variant +0x%X / %s +0x%X' % ((mine[i1][0] - address) if i1 < len(mine) else len(fragment.data),
                                             args.region, (theirs[j1][0] - address) if j1 < len(theirs) else size))
        for i in range(max(0, i1 - args.context), i1):
            print('  %s' % mine[i][2])
        for i in range(i1, i2):
            print('- %06X %s' % (mine[i][0] & 0xFFFFFF, mine[i][2]))
        for j in range(j1, j2):
            print('+ %06X %s' % (theirs[j][0] & 0xFFFFFF, theirs[j][2]))
    print('%d differing instructions' % changes)


if __name__ == '__main__':
    main()
