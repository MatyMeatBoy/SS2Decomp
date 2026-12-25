#ifndef GUARD_REGION_H
#define GUARD_REGION_H

// Regional layout differences of shared EU sources (docs/agents/REGIONS.md).
// The EU build defines neither REGION_USA nor REGION_JP; make REGION=usa compare additionally
// compiles every src/*.c with -DREGION_USA and takes relocated functions from that build.

// Player record (array gUnk_03003CE0): EU 0x14C bytes, USA 0x158. USA inserts 10 bytes
// before EU +0x0C and 2 more before the u32 flags word (EU +0x2E -> USA +0x38, EU +0x30 -> +0x3C).
// PLAYER_FIELD(o) maps an EU offset to the regional one; a pad that starts right after a member
// ending at such a boundary starts at PLAYER_FIELD(boundary - 1) + 1, not PLAYER_FIELD(boundary).
// Enemy actor records (array at *gUnk_030056F4): EU 0x2E0 bytes, USA 0x454 (ENEMY_SIZE). USA inserts
// 0x174 bytes at EU +0x206 (inside the block at +0x204); ENEMY_FIELD(o) maps EU offsets.
// Character save record (pointer gUnk_030034E0): USA inserts 10 bytes before EU +0x0A and
// keeps the word-aligned block at EU +0x10 (USA +0x1C) aligned. SAVE_FIELD(o) maps EU offsets.
// Resource ids (archive << 16 | entry): many USA archive 5/6/8 entries are numbered 4 lower
// (EU 0x5008C = USA 0x50088), but not all of them; RES_ID(id) marks the uses verified per function.
// Item data records (archive 0xB, sub_08007290): the USA name area is longer; fields from EU +0x9C
// move by 0xD8 (ITEM_FIELD) and the EU u8 kind at +0x9B is a u16 at USA +0x174 (ITEM_KIND).
// Character names (save +0, ten characters) are NameChar strings: bytes in EU, halfwords in USA,
// which is where SAVE_FIELD's 10-byte shift comes from. NAME_LENGTH: 10 characters (EU, USA), 8 (JP).
// Encoded text strings are TextChar (u8 EU, u16 USA); control codes are TEXT_CTRL(0xFD) etc.
// (EU 0xFD, USA 0xFFFD).
// Enemy data records (stats such as level/experience): ENEMY_DATA_FIELD (USA +0x174, the same
// insertion as ENEMY_FIELD's block).
// Equipment records of archives 0xC/0xD/0xE: EQUIP_FIELD (USA +0xDC); the level requirement
// at EQUIP_FIELD(0xA0) is an EquipLevel (u8 EU, u16 USA).
// Text records (sub_08007290): the string starts after a 2-byte EU, 4-byte USA header (TEXT_HEADER).
#ifdef REGION_USA
#define PLAYER_SIZE 0x158
#define PLAYER_FIELD(o) ((o) < 0x0C ? (o) : (o) < 0x30 ? (o) + 10 : (o) + 12)
#define SAVE_FIELD(o) ((o) < 0x0A ? (o) : (o) < 0x10 ? (o) + 10 : (o) + 12)
#define ENEMY_SIZE 0x454
#define ENEMY_FIELD(o) ((o) < 0x206 ? (o) : (o) + 0x174)
#define RES_ID(id) ((id) - 4)
#define TEXT_HEADER 4
#define ITEM_FIELD(o) ((o) + 0xD8)
#define ITEM_KIND_OFF 0x174
typedef u16 ItemKind;
#define ITEM_KIND(r) (*(ItemKind *)((u8 *)(r) + ITEM_KIND_OFF))
typedef u16 NameChar;
#define NAME_LENGTH 10
typedef u16 TextChar;
#define TEXT_CTRL(c) (0xFF00 | (c))
#define EQUIP_FIELD(o) ((o) + 0xDC)
/* Archive 0xE records: fields from 0xA4 on sit 0xE0 later (0xA0 widens to a word at +0xDC). */
#define EQUIP_E_FIELD(o) ((o) + 0xE0)
#define GLOVE_SIZE (EQUIP_FIELD(0xB8) + 4)
#define ENEMY_DATA_FIELD(o) ((o) + 0x174)
typedef u16 EquipLevel;
#elif defined(REGION_JP)
/* Japan (AU2J): player record 0x154 bytes (flags EU +0x30 -> JP +0x38), the ten-byte EU name
 * becomes eight halfwords (save +0x0C -> +0x12, the aligned block at +0x10 -> +0x18).
 * Other values start from the USA layout and are kept only where JP bytes confirm them. */
#define PLAYER_SIZE 0x154
#define PLAYER_FIELD(o) ((o) < 0x0C ? (o) : (o) < 0x30 ? (o) + 6 : (o) + 8)
#define SAVE_FIELD(o) ((o) < 0x0A ? (o) : (o) < 0x10 ? (o) + 6 : (o) + 8)
#define ENEMY_SIZE 0x454
#define ENEMY_FIELD(o) ((o) < 0x206 ? (o) : (o) + 0x174)
#define RES_ID(id) ((id) - 4)
#define TEXT_HEADER 4
#define ITEM_FIELD(o) ((o) + 0xD8)
#define ITEM_KIND_OFF 0x174
typedef u16 ItemKind;
#define ITEM_KIND(r) (*(ItemKind *)((u8 *)(r) + ITEM_KIND_OFF))
typedef u16 NameChar;
#define NAME_LENGTH 8
typedef u16 TextChar;
#define TEXT_CTRL(c) (0xFF00 | (c))
#define EQUIP_FIELD(o) ((o) + 0xDC)
#define EQUIP_E_FIELD(o) ((o) + 0xE0)
#define GLOVE_SIZE (EQUIP_FIELD(0xB8) + 4)
#define ENEMY_DATA_FIELD(o) ((o) + 0x174)
typedef u16 EquipLevel;
#else
#define PLAYER_SIZE 0x14C
#define PLAYER_FIELD(o) (o)
#define SAVE_FIELD(o) (o)
#define ENEMY_SIZE 0x2E0
#define ENEMY_FIELD(o) (o)
#define RES_ID(id) (id)
#define TEXT_HEADER 2
#define ITEM_FIELD(o) (o)
#define ITEM_KIND_OFF 0x9B
typedef u8 ItemKind;
#define ITEM_KIND(r) (*(ItemKind *)((u8 *)(r) + ITEM_KIND_OFF))
typedef u8 NameChar;
#define NAME_LENGTH 10
typedef u8 TextChar;
#define TEXT_CTRL(c) (c)
#define EQUIP_FIELD(o) (o)
#define EQUIP_E_FIELD(o) (o)
#define GLOVE_SIZE 0xB8
#define ENEMY_DATA_FIELD(o) (o)
typedef u8 EquipLevel;
#endif

// JP_VAL(other, jp): a constant that only the Japanese build changes (EU and USA share `other`).
// JP_ALT(other, jp): the same without parentheses, for tokens such as register names in asm("rN").
// JP_NOASM("rN"): register variable pinned to rN outside JP; JP allocates it freely.
#ifdef REGION_JP
#define JP_VAL(other, jp) (jp)
#define JP_ALT(other, jp) jp
#define JP_NOASM(reg)
#else
#define JP_VAL(other, jp) (other)
#define JP_ALT(other, jp) other
#define JP_NOASM(reg) asm(reg)
#endif

// JP_LOOP_PAD8: eight empty asm statements, only in the JP build. They emit no code, but each one is
// an insn in the RTL that loop.c counts, so a loop body looks bigger and fewer invariants pass the
// hoisting threshold (threshold * savings * lifetime >= insn_count). Some JP loops keep constants
// and addresses inside the loop where the shared C would otherwise hoist them.
#ifdef REGION_JP
#define JP_LOOP_PAD8 do { asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); } while (0)
#else
#define JP_LOOP_PAD8 do { } while (0)
#endif

// Glyph of the digit 0 in encoded text (EU/USA 0x41, JP 0xEF).
#define DIGIT_GLYPH JP_VAL(0x41, 0xEF)
/* JP form of "store a halfword to a field of the local player" (index multiply, then an aliased pointer). */
#define JP_SET_LOCAL_PLAYER_U16(players, field, value) { \
    u32 jpIndex_ = sub_080020F4() * PLAYER_SIZE; u16 *jpField_, *jpAlias_; \
    jpAlias_ = (u16 *)(jpIndex_ + (u32)(players)); jpField_ = jpAlias_; \
    jpField_ = (u16 *)((u8 *)jpField_ + (field)); jpAlias_ = jpField_; *jpAlias_ = (value); }

#endif // GUARD_REGION_H
