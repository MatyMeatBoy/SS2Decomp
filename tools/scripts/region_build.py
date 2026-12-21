#!/usr/bin/env python3
"""Experimental regional rebuild with exact compiler-backed C intervals."""
import argparse
from dataclasses import dataclass
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess

from elftools.elf.elffile import ELFFile
from rom_regions import ROOT, RegionError, load_profiles, verify_rom
import source_index

ROM_BASE = 0x08000000
IDENTIFIER = r'[A-Za-z_.$][A-Za-z0-9_.$]*'
LOCAL_TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|@[^\n]*|(?<![\w.$])\.L[\w.$]+')


@dataclass(frozen=True)
class Fragment:
    name: str
    address: int
    data: bytes
    assembly: str
    module: str


def namespace_locals(text, name):
    if not re.fullmatch(IDENTIFIER, name):
        raise RegionError('Invalid assembler identifier: %s' % name)
    def replace(match):
        token = match.group()
        return '.Lregion_%s_%s' % (name, token[2:]) if token.startswith('.L') else token
    return LOCAL_TOKEN.sub(replace, text)


def extract_functions(text):
    """Only explicit compiler definitions; INCLUDE_ASM directives are excluded."""
    result = {}
    pattern = re.compile(r'^\s*\.type\s+(' + IDENTIFIER + r'),\s*[%@]?function\s*$', re.M)
    matches = list(pattern.finditer(text))
    for index, match in enumerate(matches):
        name = match[1]
        stop = matches[index + 1].start() if index + 1 < len(matches) else len(text)
        span = text[match.start():stop]
        if '.thumb_func' not in span or re.search(r'^\s*\.(?:arm|code\s+32)\b', span, re.M):
            continue
        end = re.search(r'^\s*\.size\s+' + re.escape(name) + r'\s*,[^\n]*',
                        text[match.end():stop], re.M)
        if end is None:
            raise RegionError('Missing compiler function size for %s' % name)
        body = text[match.start():match.end() + end.end()] + '\n'
        if not re.search(r'^' + re.escape(name) + r':', body, re.M):
            raise RegionError('Missing compiler definition for %s' % name)
        if '.thumb_func' not in body or re.search(r'^\s*\.(?:include|arm|code\s+32)\b', body, re.M):
            continue
        result[name] = '.globl %s\n%s' % (name, body)
    return result


def active_c_names(preprocessed, known):
    aliases = source_index.aliases(preprocessed, known)
    return {aliases.get(item['name'], item['name'])
            for item in source_index.functions(preprocessed)} & set(known)


def validate_intervals(fragments, rom_size):
    ordered = sorted(fragments, key=lambda item: (item.address, item.name))
    cursor = ROM_BASE
    for fragment in ordered:
        start = fragment.address
        end = start + len(fragment.data)
        if not fragment.data or start < ROM_BASE or end > ROM_BASE + rom_size or start & 1:
            raise RegionError('Fragment outside ROM bounds: %s' % fragment.name)
        if start < cursor:
            raise RegionError('C fragment overlap: %s' % fragment.name)
        cursor = end
    return ordered


def select_fragments(fragments, eu_rom, target_rom):
    selected = []
    for fragment in fragments:
        offset = fragment.address - ROM_BASE
        end = offset + len(fragment.data)
        if offset < 0 or end > len(eu_rom) or eu_rom[offset:end] != fragment.data:
            raise RegionError('EU compiler fragment does not match the verified ROM: %s' % fragment.name)
        if len(fragment.data) >= 8 and target_rom[offset:end] == fragment.data:
            selected.append(fragment)
    return validate_intervals(selected, len(target_rom))


def render_layout(rom_path, rom_size, fragments):
    path = str(Path(rom_path).resolve().as_posix())
    if any(char in path for char in ('\n', '\r', '\x00')):
        raise RegionError('Invalid reference ROM path')
    path = path.replace('\\', '\\\\').replace('"', '\\"')
    lines = ['.code 16', '.section .rom,"ax",%progbits',
             '.global __region_rom_start', '__region_rom_start:']
    gaps = []
    cursor = 0
    for fragment in validate_intervals(fragments, rom_size):
        offset = fragment.address - ROM_BASE
        if offset > cursor:
            gaps.append((cursor, offset - cursor))
            lines.append('.incbin "%s", %s, %s' % (path, cursor, offset - cursor))
        lines.append(namespace_locals(fragment.assembly, fragment.name))
        cursor = offset + len(fragment.data)
    if cursor < rom_size:
        gaps.append((cursor, rom_size - cursor))
        lines.append('.incbin "%s", %s, %s' % (path, cursor, rom_size - cursor))
    lines += ['.global __region_rom_end', '__region_rom_end:']
    return '\n'.join(lines) + '\n', gaps


def render_linker(symbols, definitions, rom_size):
    lines = ['ENTRY(__region_rom_start)', 'SECTIONS { . = 0x08000000; .rom : { *(.rom) } }',
             'ASSERT(SIZEOF(.rom) == %s, "Regional ROM size changed")' % rom_size]
    for name, value in sorted(symbols.items()):
        if name in definitions or name in ('__region_rom_start', '__region_rom_end'):
            continue
        if not re.fullmatch(IDENTIFIER, name):
            raise RegionError('Invalid linked symbol: %s' % name)
        lines.append('PROVIDE(%s = 0x%08x);' % (name, value))
    return '\n'.join(lines) + '\n'


def run(command, log):
    result = subprocess.run([str(arg) for arg in command], cwd=ROOT,
                            capture_output=True, text=True)
    Path(log).write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        raise RegionError('Command failed; see %s\n%s' % (log, (result.stdout + result.stderr)[-2000:]))


def link_layout(layout, script, elf, binary, prefix='arm-none-eabi-'):
    obj = Path(elf).with_suffix('.o')
    run([prefix + 'as', '-mcpu=arm7tdmi', '-I', ROOT, '-o', obj, layout],
        Path(elf).with_suffix('.as.log'))
    run([prefix + 'ld', '-T', script, '-o', elf, obj], Path(elf).with_suffix('.ld.log'))
    run([prefix + 'objcopy', '-O', 'binary', '-j', '.rom', elf, binary],
        Path(elf).with_suffix('.objcopy.log'))


def linked_symbols_and_fragments(elf_path, assembly_dir):
    definitions = {}
    for source in sorted(Path(assembly_dir).glob('*.s')):
        assembly_functions = extract_functions(source.read_text(encoding='utf-8'))
        preprocessed = source.with_suffix('.i')
        if not preprocessed.exists():
            raise RegionError('Missing normal preprocessed C source: %s' % preprocessed)
        active = active_c_names(preprocessed.read_text(encoding='utf-8'), assembly_functions)
        for name, assembly in assembly_functions.items():
            if name not in active:
                continue
            if name in definitions:
                raise RegionError('Duplicate compiler definition: %s' % name)
            definitions[name] = (assembly, source.stem)
    symbols = {}
    fragments = []
    with Path(elf_path).open('rb') as stream:
        elf = ELFFile(stream)
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            name = symbol.name
            if name and symbol['st_info']['bind'] in ('STB_GLOBAL', 'STB_WEAK') and symbol['st_shndx'] != 'SHN_UNDEF':
                symbols[name] = int(symbol['st_value'])
            if name not in definitions or symbol['st_info']['type'] != 'STT_FUNC':
                continue
            if not isinstance(symbol['st_shndx'], int) or not int(symbol['st_value']) & 1:
                continue
            address = int(symbol['st_value']) & ~1
            size = int(symbol['st_size'])
            if size <= 0:
                continue
            section = elf.get_section(symbol['st_shndx'])
            offset = address - int(section['sh_addr'])
            data = section.data()[offset:offset + size]
            if len(data) != size:
                raise RegionError('Truncated linked function: %s' % name)
            assembly, module = definitions[name]
            fragments.append(Fragment(name, address, data, assembly, module))
    return symbols, fragments


def variant_build(region):
    """Build the EU sources once more with -DREGION_USA / -DREGION_JP, in the EU link order.

    Shared C can describe a regional layout difference under #ifdef REGION_<REGION> (for example
    the 0x158-byte USA player record). Relocated functions are taken from this build; without such
    blocks it is byte-identical to EU. Returns (elf, assembly dir, linked symbols, fragments).
    """
    work = 'build/regions/%s/variant' % region
    run(['make', 'REGION=eu', 'BUILD=' + work, 'NAME=%s/shiningsoul2' % work, 'NM_FLAGS=',
         'REGION_CPPFLAGS=-DREGION_%s' % region.upper(), '-j%d' % (os.cpu_count() or 1), 'all'],
        ROOT / ('build/regions/%s/variant.log' % region))
    elf, assembly = ROOT / work / 'shiningsoul2.elf', ROOT / work / 'src'
    symbols, fragments = linked_symbols_and_fragments(elf, assembly)
    return elf, assembly, symbols, fragments


REGION_SYMBOL = re.compile(r'(?P<region>usa|jp)_(?P<kind>sub|gUnk)_(?P<address>[0-9A-F]{8})')
GAME_CC1 = ['tools/agbcc/bin/agbcc', '-mthumb-interwork', '-Wimplicit', '-Wparentheses', '-O2',
            '-fhex-asm', '-fprologue-bugfix']
GAME_CPP = ['-nostdinc', '-I', 'tools/agbcc/include', '-iquote', 'include', '-undef', '-std=gnu17']


def region_symbol_address(name, region):
    """usa_sub_0801A1C8 / usa_gUnk_03005EBC name a regional address; functions get the Thumb bit."""
    match = REGION_SYMBOL.fullmatch(name)
    if not match or match['region'] != region:
        return None
    address = int(match['address'], 16)
    return address | 1 if match['kind'] == 'sub' else address


def region_only_fragments(region, target_rom, out, prefix='arm-none-eabi-'):
    """Compile src/regions/<region>/*.c with the game compiler.

    Every definition must be named <region>_sub_<ADDRESS>; it is placed at that address and must
    reproduce the regional ROM bytes there. References to <region>_sub_/<region>_gUnk_ symbols are
    resolved from their names; any other symbol resolves through the normal EU build.
    """
    sources = sorted((ROOT / 'src/regions' / region).glob('*.c'))
    fragments, references, called = [], set(), set()
    work = Path(out) / 'region_only'
    work.mkdir(parents=True, exist_ok=True)
    for source in sources:
        stem = work / source.stem
        run([prefix + 'cpp', *GAME_CPP, source, '-o', stem.with_suffix('.i')], stem.with_suffix('.cpp.log'))
        run([*GAME_CC1, stem.with_suffix('.i'), '-o', stem.with_suffix('.s')], stem.with_suffix('.cc1.log'))
        text = stem.with_suffix('.s').read_text(encoding='utf-8')
        called |= set(re.findall(r'^\s*bl\s+(' + IDENTIFIER + r')\s*$', text, re.M))
        run([prefix + 'as', '-mcpu=arm7tdmi', '-o', stem.with_suffix('.o'), stem.with_suffix('.s')],
            stem.with_suffix('.as.log'))
        with stem.with_suffix('.o').open('rb') as stream:
            elf = ELFFile(stream)
            table = elf.get_section_by_name('.symtab')
            sizes = {sym.name: int(sym['st_size']) for sym in table.iter_symbols()
                     if sym['st_info']['type'] == 'STT_FUNC'}
            references |= {sym.name for sym in table.iter_symbols()
                           if sym.name and sym['st_shndx'] == 'SHN_UNDEF'}
        for name, assembly in extract_functions(text).items():
            address = region_symbol_address(name, region)
            if address is None or not address & 1:
                raise RegionError('%s: regional definition %s must be named %s_sub_<ADDRESS>'
                                  % (source.name, name, region))
            address &= ~1
            size = sizes.get(name, 0)
            offset = address - ROM_BASE
            if size <= 0 or offset < 0 or offset + size > len(target_rom):
                raise RegionError('Regional function outside the ROM: %s' % name)
            fragments.append(Fragment(name, address, target_rom[offset:offset + size], assembly,
                                      'regions/%s/%s' % (region, source.stem)))
    symbols = {}
    for name in references:
        address = region_symbol_address(name, region)
        if address is not None:
            symbols[name] = address
    return fragments, symbols, references & called


def relocated_fragments(region, fragments, selected, target_rom, eu_symbols, variant=()):
    """EU C functions that a regional ROM keeps with identical code at another address.

    tools/config/region_symbols_<region>.json (written by region_symbols.py) maps the EU address
    of each such function to its regional address, and the EU value of every symbol it references
    to the regional value. The EU compiler assembly is reused unchanged except that those references
    (and the function's own label) are renamed into a __<region>_ namespace, so the EU values stay
    available to same-address fragments. The assembly comes from the -DREGION_<REGION> build
    (variant_build) when one is given. Returns (fragments, symbols, called names).
    """
    path = ROOT / 'tools/config' / ('region_symbols_%s.json' % region)
    if not path.exists():
        return [], {}, set()
    table = json.loads(path.read_text(encoding='utf-8'))
    if table.get('region') != region:
        raise RegionError('%s is not the %s symbol table' % (path.name, region))
    functions = {int(eu, 16): int(value, 16) for eu, value in table['functions'].items()}
    values = {int(eu, 16): int(value, 16) for eu, value in table['symbols'].items()}
    by_address = {fragment.address: fragment for fragment in fragments}
    regional_form = {fragment.name: fragment for fragment in variant}
    taken = {fragment.name for fragment in selected}
    prefix = '__%s_' % region
    result, symbols, called = [], {}, set()
    for eu, address in functions.items():
        fragment = by_address.get(eu)
        if fragment is None:
            raise RegionError('%s places 0x%08X, which is not an EU C function' % (path.name, eu))
        if fragment.name in taken:
            continue
        fragment = regional_form.get(fragment.name, fragment)
        tokens = set(re.findall(r'(?<![\w.$])' + IDENTIFIER, fragment.assembly))
        renamed = {name for name in tokens if name in eu_symbols}
        for name in renamed - {fragment.name}:
            if eu_symbols[name] not in values:
                raise RegionError('%s: no %s value for %s' % (fragment.name, region, name))
            symbols[prefix + name] = values[eu_symbols[name]]
        assembly = re.sub(r'(?<![\w.$])(' + IDENTIFIER + r')',
                          lambda match: prefix + match[1] if match[1] in renamed else match[1],
                          fragment.assembly)
        # Thumb PC-relative loads cannot reach an external symbol; pin those labels (pool words the
        # assembler resolved inside the EU object) relative to the start of the layout section.
        pinned = set(re.findall(r'^\s*(?:ldr\s+\w+,|adr\s+\w+,)\s*(' + re.escape(prefix) + IDENTIFIER + r')\b',
                                assembly, re.M))
        pinned &= {prefix + name for name in renamed - {fragment.name}}
        for name in sorted(pinned):
            local = '.Lpin_' + name
            assembly = re.sub(r'(?<![\w.$])' + re.escape(name) + r'(?![\w$])', local, assembly)
            assembly = '.set %s, __region_rom_start + 0x%X\n' % (local, symbols[name] - ROM_BASE) + assembly
        called |= set(re.findall(r'^\s*bl\s+(' + IDENTIFIER + r')\s*$', assembly, re.M))
        offset = address - ROM_BASE
        result.append(Fragment(prefix + fragment.name, address,
                               target_rom[offset:offset + len(fragment.data)], assembly, fragment.module))
    return result, symbols, called


def thumb_call_targets(references, symbols):
    """Absolute Thumb entries for BL targets of region-only code (BL needs a Thumb symbol, not an ABS value).

    Names that are only used as data (function pointers) keep their linker value with the Thumb bit."""
    lines = []
    for name in sorted(references):
        value = symbols.get(name)
        if value is None:
            raise RegionError('Unresolved regional reference: %s' % name)
        if value & 1 and re.fullmatch(IDENTIFIER, name):
            lines.append('.thumb_set %s, 0x%08x' % (name, value & ~1))
    return '\n'.join(lines) + '\n' if lines else ''


def validate_output_paths(rom, out, output):
    references = {Path(rom).resolve(), (ROOT / 'baserom.gba').resolve(),
                  (ROOT / 'baserom_usa.gba').resolve(), (ROOT / 'baserom_jp.gba').resolve()}
    eu_outputs = {(ROOT / (name + '.' + suffix)).resolve()
                  for name in ('shiningsoul2_eu', 'shiningsoul2_nm')
                  for suffix in ('gba', 'elf', 'map')}
    scratch = {(Path(out) / name).resolve() for name in
               ('layout.s', 'layout.ld', 'linked.o', 'linked.elf', 'linked.gba', 'report.json',
                'eu-compare.log', 'linked.as.log', 'linked.ld.log', 'linked.objcopy.log')}
    published = {Path(output).resolve(), Path(output).with_suffix('.elf').resolve()}
    if scratch & (references | eu_outputs) or published & (references | eu_outputs | scratch):
        raise RegionError('Regional output paths must not overwrite reference ROMs, EU outputs or scratch files')
    if Path(output).suffix != '.gba':
        raise RegionError('Regional output must use the .gba extension')


def raw_data_ranges(sources):
    """Fail closed if a reference include no longer has explicit numeric bounds."""
    for source in sources:
        for line in source.splitlines():
            directive = line.split('@', 1)[0].strip()
            if not directive.startswith('.incbin'):
                continue
            match = re.fullmatch(r'\.incbin\s+"baserom\.gba",\s*(0x\w+),\s*(0x\w+)', directive)
            if not match:
                raise RegionError('Unrecognized reference data: ' + directive)
            offset, length = (int(value, 16) for value in match.groups())
            yield offset, offset + length


def check_usa_gaps(gaps):
    for start, size in gaps:
        if start < 0xB9174 and (start, size) != (4, 156):
            raise RegionError('USA code still needs reference bytes at 0x%X' % start)


def usa_data_words(eu_build, start, end, callbacks):
    """Relocate table entries, preserving null slots and Thumb function symbols."""
    words = []
    for value, in struct.iter_unpack('<I', eu_build[start:end]):
        if not value:
            words.append('0')
        elif value in callbacks:
            words.append(callbacks[value])
        elif 0x0849EF80 <= value < 0x084B0AA0 and value % 4 == 0:
            words.append('0x%08X' % (value + 0x54E30))
        else:
            raise RegionError('Unknown USA table target: 0x%08X' % value)
    return '.4byte ' + ', '.join(words)


def usa_support(out, prefix, compiled, symbols):
    """Relink startup and reuse audited EU object ranges, never counting them as C."""
    script = out / 'startup.ld'
    script.write_text("""SECTIONS {
  .startup 0x080000C0 : { *(.text) }
  /DISCARD/ : { *(*) }
}
AgbMain = 0x08000619;
gUnk_0300123C = 0x03001354;
gUnk_03001240 = 0x03001358;
gUnk_03001244 = 0x0300135C;
gUnk_03001248 = 0x03001360;
gUnk_030012A0 = 0x030013C0;
gUnk_030024B0 = 0x030025D0;
ASSERT(SIZEOF(.startup) == 0x558, "Unexpected startup size")
""", encoding='ascii')
    calls = out / 'calls.s'
    calls.write_text('''.global Div, sub_08001204, sub_08001538
.thumb_set Div, 0x080B7FEC
.thumb_set sub_08001204, 0x08001204
.thumb_set sub_08001538, 0x08001538
''', encoding='ascii')
    run([prefix + 'as', '-mcpu=arm7tdmi', '-o', out / 'calls.o', calls], out / 'calls.log')
    startup = out / 'startup.bin'
    run([prefix + 'ld', '-T', script, '-o', out / 'startup.elf',
         'build/asm/crt0.o', 'build/asm/sched.o', out / 'calls.o'], out / 'startup.log')
    run([prefix + 'objcopy', '-O', 'binary', '-j', '.startup', out / 'startup.elf', startup],
        out / 'startup.objcopy.log')
    blocks = []

    def add(start, end, kind, source):
        name = '__usa_support_%06X' % start
        blocks.append(Fragment(name, ROM_BASE + start, bytes(end - start),
                               name + ':\n' + source, kind))

    raw = list(raw_data_ranges((ROOT / 'data' / filename).read_text(encoding='utf-8')
                               for filename in ('rodata.s', 'rodata_libgcc_end.s')))

    def check_data(start, end):
        if any(start < high and end > low for low, high in raw):
            raise RegionError('Raw EU bytes in shared data at 0x%X' % start)

    def shared(start, end, eu, kind):
        # Only fully source-backed ranges of the verified EU build are eligible.
        if kind == 'rodata':
            check_data(eu, eu + end - start)
        add(start, end, kind, '.incbin "shiningsoul2_eu.gba", %d, %d' % (eu, end - start))

    shared(0, 4, 0, 'entry')
    add(0xA0, 0xC0, 'header', '.ascii "SHININGSOUL2", "AU2E", "EB"\n.byte 0x96\n.zero 10\n.byte 0x38, 0, 0')
    add(0xC0, 0x618, 'startup', '.incbin "%s"' % startup.as_posix())
    # Sound driver assembly, including literal pools between C intervals.
    shared(0xB5F48, 0xB5F58, 0xB64D8, 'm4a')
    shared(0xB5FC4, 0xB5FCC, 0xB6554, 'm4a')
    add(0xB5FCC, 0xB5FD0, 'm4a', '.4byte 0x03000F55')
    shared(0xB5FD0, 0xB6380, 0xB6560, 'm4a')
    add(0xB6394, 0xB6398, 'm4a', 'bx lr\n.zero 2')
    add(0xB6416, 0xB641C, 'm4a', 'bx lr\n.4byte 0x080BB278')
    shared(0xB65D8, 0xB6840, 0xB6B68, 'm4a')
    add(0xB6844, 0xB6848, 'm4a', '.4byte 0x080BB4EC')
    shared(0xB6848, 0xB6850, 0xB6DD8, 'm4a')
    shared(0xB7FE0, 0xB8024, 0xB8570, 'bios')
    shared(0xB8994, 0xB89D0, 0xB8F24, 'libgcc')
    shared(0xB8E04, 0xB9174, 0xB9394, 'libgcc/libc')
    # Trig, MultiSio, map and audio tables in data/rodata.s.
    shared(0xB9174, 0xB93FC, 0xB9704, 'rodata')
    add(0xB93FC, 0xB9400, 'rodata', '.4byte 0x030024B0')
    shared(0xB9400, 0xB9444, 0xB9990, 'rodata')
    add(0xB9444, 0xB9448, 'rodata', '.byte 0xFF, 0, 0xFD, 0xFF')
    shared(0xB9448, 0xBB254, 0xB99D8, 'rodata')
    # Shared, source-defined tables from data/rodata_libgcc_end.s.
    for eu, end, usa in (
        (0x477F3C, 0x47838C, 0x484F34),
        (0x48FB7C, 0x48FEF0, 0x4DC420),
        (0x49F878, 0x4AA9E0, 0x4F46A8),
        (0x4AB5B8, 0x4B03C8, 0x5003E8),
        (0x4B24B0, 0x4E6DD8, 0x5072E0),
        (0x4EB8D8, 0x4EBCE8, 0x540708),
        (0x4EC1C0, 0x4ECBE0, 0x540FF0),
        (0x630F2C, 0x6312B8, 0x62DD9C),
        (0xE92594, 0xE927D8, 0xE6D5D8),
    ):
        shared(usa, usa + end - eu, eu, 'rodata')
    eu_build = (ROOT / 'shiningsoul2_eu.gba').read_bytes()
    callbacks = {symbols[item.name[6:]]: item.name for item in compiled
                 if item.name.startswith('__usa_') and item.name[6:] in symbols}
    for start, end in ((0x4B03C8, 0x4B0AA0), (0x4B0AA0, 0x4B139C), (0x4B139C, 0x4B16E0)):
        check_data(start, end)
        add(start + 0x54E30, end + 0x54E30, 'pointers',
            usa_data_words(eu_build, start, end, callbacks))
    ordered = sorted(compiled + blocks, key=lambda fragment: fragment.address)
    for left, right in zip(ordered, ordered[1:]):
        end = left.address + len(left.data)
        if end < ROM_BASE + 0xB9174 and end % 4 == 2 and right.address == end + 2:
            add(end - ROM_BASE, right.address - ROM_BASE, 'alignment', '.zero 2')
    return blocks


def build(region, rom, out, output, prefix='arm-none-eabi-'):
    if region not in ('usa', 'jp'):
        raise RegionError('Use the standard make compare target for EU')
    rom, out, output = Path(rom).resolve(), Path(out).resolve(), Path(output).resolve()
    eu_path = ROOT / 'baserom.gba'
    validate_output_paths(rom, out, output)
    identity = verify_rom(rom, region)
    eu_identity = verify_rom(eu_path, 'eu')
    out.mkdir(parents=True, exist_ok=True)
    run(['make', 'REGION=eu', 'BUILD=build', 'NAME=shiningsoul2_eu', 'NM_FLAGS=', 'compare'], out / 'eu-compare.log')
    symbols, fragments = linked_symbols_and_fragments(ROOT / 'shiningsoul2_eu.elf', ROOT / 'build/src')
    eu_data, target_data = eu_path.read_bytes(), rom.read_bytes()
    selected = select_fragments(fragments, eu_data, target_data)
    if not selected:
        raise RegionError('No verified shared C intervals; refusing a reference-only output')
    variant = variant_build(region)[3]
    relocated, relocated_symbols, relocated_calls = relocated_fragments(region, fragments, selected,
                                                                       target_data, symbols, variant)
    regional, regional_symbols, regional_refs = region_only_fragments(region, target_data, out, prefix)
    regional_symbols = {**relocated_symbols, **regional_symbols}
    for name, value in regional_symbols.items():
        if name in symbols and symbols[name] != value:
            raise RegionError('Regional symbol conflicts with the EU build: %s' % name)
        symbols[name] = value
    shared_count = len(selected)
    selected = validate_intervals(selected + relocated + regional, len(target_data))
    support = usa_support(out, prefix, selected, symbols) if region == 'usa' else []
    layout, gaps = render_layout(rom, identity['size'], selected + support)
    if region == 'usa':
        check_usa_gaps(gaps)
    defined = {item.name for item in selected}
    calls = (regional_refs | relocated_calls) - defined
    # A .thumb_set symbol is a Thumb entry for BL but a .word of it loses the Thumb bit, so BL
    # targets that are also used as data are called through a separate <name>__bl alias.
    data_refs = set(re.findall(r'^\s*\.word\s+(' + IDENTIFIER + r')\s*$', layout, re.M))
    for name in sorted(calls & data_refs):
        layout = re.sub(r'(?m)^(\s*bl\s+)%s(\s*)$' % re.escape(name), r'\g<1>%s__bl\g<2>' % name, layout)
        symbols[name + '__bl'] = symbols[name]
    calls = {name + '__bl' if name in data_refs else name for name in calls}
    thumb_targets = thumb_call_targets(calls, symbols)
    layout += thumb_targets
    set_names = set(re.findall(r'^\.thumb_set (\S+),', thumb_targets, re.M))
    assembly_path, script_path = out / 'layout.s', out / 'layout.ld'
    assembly_path.write_text(layout, encoding='utf-8', newline='\n')
    script_path.write_text(render_linker(symbols, {item.name for item in selected} | set_names,
                                         identity['size']),
                           encoding='utf-8', newline='\n')
    elf_path, binary_path = out / 'linked.elf', out / 'linked.gba'
    link_layout(assembly_path, script_path, elf_path, binary_path, prefix)
    result = binary_path.read_bytes()
    if result != target_data:
        first = next((index for index, pair in enumerate(zip(result, target_data)) if pair[0] != pair[1]),
                     min(len(result), len(target_data)))
        raise RegionError('Regional result differs at ROM offset 0x%X; output not published' % first)
    verify_rom(binary_path, region)
    with elf_path.open('rb') as stream:
        elf = ELFFile(stream)
        table = elf.get_section_by_name('.symtab')
        for fragment in selected:
            linked = table.get_symbol_by_name(fragment.name)
            if not linked or int(linked[0]['st_value']) & ~1 != fragment.address:
                raise RegionError('C interval moved: %s' % fragment.name)
            offset = fragment.address - ROM_BASE
            if result[offset:offset + len(fragment.data)] != fragment.data:
                raise RegionError('C interval changed: %s' % fragment.name)
    compiled_bytes = sum(len(item.data) for item in selected)
    regional_names = {item.name for item in regional}
    relocated_names = {item.name for item in relocated}
    relocated_prefix = '__%s_' % region
    report = {
        'schema_version': 1, 'region': region, 'identity': identity,
        'method': 'exact normal C intervals (same-address and relocated EU, region-only) with separately accounted support and reference-byte gaps',
        'eu_source_rom_sha256': eu_identity['sha256'],
        'compiled_intervals': len(selected), 'compiled_interval_bytes': compiled_bytes,
        'support_bytes': sum(len(item.data) for item in support),
        'support_intervals': [{'kind': item.module, 'address': '0x%08X' % item.address,
                               'bytes': len(item.data)} for item in sorted(support, key=lambda x: x.address)],
        'reference_bytes': sum(length for _, length in gaps), 'rom_bytes': len(result),
        'whole_rom_hash_matches': True,
        'limitation': 'This is not full regional C coverage or the EU matching/name percentage. Unchanged addresses do not establish a general regional relocation map.',
        'functions': [{'canonical_eu_symbol': item.name, 'address': '0x%08X' % item.address,
                       'bytes': len(item.data), 'module': item.module,
                       'sha256': hashlib.sha256(item.data).hexdigest()}
                      for item in selected if item.name not in regional_names | relocated_names],
        'relocated_functions': [{'canonical_eu_symbol': item.name[len(relocated_prefix):],
                                 'address': '0x%08X' % item.address, 'bytes': len(item.data),
                                 'module': item.module, 'sha256': hashlib.sha256(item.data).hexdigest()}
                                for item in selected if item.name in relocated_names],
        'region_only_functions': [{'symbol': item.name, 'address': '0x%08X' % item.address,
                                   'bytes': len(item.data), 'module': item.module,
                                   'sha256': hashlib.sha256(item.data).hexdigest()}
                                  for item in selected if item.name in regional_names],
    }
    (out / 'report.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    output.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(binary_path, output)
    shutil.copyfile(elf_path, output.with_suffix('.elf'))
    print('%s: OK (%s)' % (output.name, identity['sha1']))
    print('%s compiled C intervals (%s same-address EU, %s relocated EU, %s region-only), %s bytes; '
          '%s support bytes; %s reference bytes. Regional C coverage is incomplete.' %
          (len(selected), shared_count, len(relocated), len(regional), compiled_bytes,
           report['support_bytes'], report['reference_bytes']))
    return report


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--region', choices=('usa', 'jp'), required=True)
    parser.add_argument('--rom', type=Path)
    parser.add_argument('--out', type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--prefix', default='arm-none-eabi-')
    args = parser.parse_args(argv)
    profile = load_profiles()[args.region]
    try:
        build(args.region, args.rom or ROOT / profile['filename'],
              args.out or ROOT / 'build/regions' / args.region,
              args.output or ROOT / ('shiningsoul2_%s.gba' % args.region), args.prefix)
    except (RegionError, OSError) as exc:
        parser.exit(1, '%s\n' % exc)


if __name__ == '__main__':
    main()
