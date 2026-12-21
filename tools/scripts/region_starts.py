#!/usr/bin/env python3
"""Function starts of a regional ROM: known C fragments of the last regional build, BL targets and
Thumb function pointers (aligned words addr|1) into the code area, and push-lr prologues that follow
a return. Writes build/regions/<region>/starts.txt (one hex address per line).

    python3 tools/scripts/region_starts.py --region jp
"""
import argparse
import json
import struct

from rom_regions import ROOT, load_profiles

ROM_BASE = 0x08000000
CODE_END = {'eu': 0x080B9704, 'usa': 0x080B9174, 'jp': 0x080BAC14}


def starts(region):
    rom = (ROOT / load_profiles()[region]['filename']).read_bytes()
    end = CODE_END[region] - ROM_BASE
    found = set()
    report = ROOT / 'build/regions' / region / 'report.json'
    if report.exists():
        data = json.loads(report.read_text(encoding='utf-8'))
        for key in ('functions', 'relocated_functions', 'region_only_functions'):
            found |= {int(item['address'], 16) for item in data[key]}
    halves = struct.unpack_from('<%dH' % (end // 2), rom)
    for index in range(0x23C // 2, len(halves) - 1):
        high, low = halves[index], halves[index + 1]
        if high & 0xF800 == 0xF000 and low & 0xF800 == 0xF800:
            offset = ((high & 0x7FF) << 12 | (low & 0x7FF) << 1)
            if offset & 0x400000:
                offset -= 0x800000
            target = index * 2 + 4 + offset
            if 0x23C <= target < end:
                found.add(ROM_BASE + target)
    for position in range(0, len(rom) - 3, 4):
        word = struct.unpack_from('<I', rom, position)[0]
        if word & 1 and ROM_BASE + 0x23C <= word & ~1 < ROM_BASE + end:
            target = word & ~1
            half = halves[(target - ROM_BASE) // 2]
            if half & 0xFF00 in (0xB500, 0xB400) or half & 0xFE00 == 0xB400:
                found.add(target)
    return sorted(found)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--region', choices=('usa', 'jp'), required=True)
    args = parser.parse_args(argv)
    result = starts(args.region)
    out = ROOT / 'build/regions' / args.region / 'starts.txt'
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(''.join('%08X\n' % address for address in result), encoding='utf-8')
    print('%d function starts -> %s' % (len(result), out.relative_to(ROOT)))


if __name__ == '__main__':
    main()
