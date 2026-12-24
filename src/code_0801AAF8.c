#include "global.h"
extern void sub_0807BEA0();
extern void sub_0805CFF8();

/* [HasPositiveScreenTransitionPassedDuration] Returns1 exactly when direction03000026 is1 and unsigned
 * progress03000022 exceeds duration03000020; otherwise0. Does not itself test active request flags. */
s32 sub_0801AAF8(void)
{
    if (gUnk_03000026 == 1 && gUnk_03000022 > gUnk_03000020)
        return 1;
    return 0;
}
/* [GetScreenTransitionMode] Returns1 if flag8 is set, otherwise2 if flag0x20 is set, otherwise0. These are
 * request-selected mode flags; this predicate does not check active request bits or require completion.
 * Controller1A7AC eventually clears active0x16 while preserving these mode flags. */
u32 sub_0801AB24(void)
{
    extern volatile u16 flagBits asm("gUnk_03000028");
    register s32 flags asm("r1") = flagBits;
    s32 result;
    if (!(flags & 8)) result = 2 & (-((s16)(flags & 0x20) != 0));
    else result = 1;
    return result;
}
/* [RequestScreenWindowReveal] Stores direction -1, the low 16-bit argument as duration and progress 0, wakes
 * scheduler signal 0x64 (100), then sets active request bit 0x4 and clears mode bit 0x20. It preserves the
 * other request bits. When the controller selects its window route, this requests the reveal endpoint by
 * restoring window masks and disabling WIN0, with duration overwritten to 2 by that route. It does not wait
 * for transition completion or directly change display registers. Competing active bits can select a different
 * controller route. */
void sub_0801AB50(u16 arg0)
{
    u32 m = 0x21;
    gUnk_03000026 = -1;
    gUnk_03000020 = arg0;
    gUnk_03000022 = 0;
    sub_08000420(100);
    gUnk_03000028 = (gUnk_03000028 | 4) & -m;
}
/* [RequestWindowPreservingBrightnessFadeIn] Returns unchanged when the signed direction is negative and
 * progress has bit 0x8000 set. Otherwise stores direction -1 and the u16 argument into duration and progress,
 * wakes signal 0x64 (100), then sets active bit 0x10 and clears mode bit 0x8, preserving the other bits
 * including active 0x2 and mode 0x20. This requests the brightness-ramp branch that normally decreases its
 * coefficient from 16 toward 0 while retaining window configuration. Higher-priority active 0x2 may select the
 * other brightness path instead; the name describes the requested mode, not an unconditional preservation
 * guarantee under overlapping requests. It does not validate duration or wait for completion. */
void sub_0801AB90(u16 arg0) {
    volatile u16 *p;
    u16 value;
    if (((s32)gUnk_03000026 >= 0) || !(0x8000 & gUnk_03000022)) {
        gUnk_03000026 = -1;
        gUnk_03000020 = arg0;
        gUnk_03000022 = arg0;
        sub_08000420(0x64);
        p = &gUnk_03000028;
        value = *p;
        asm volatile("movs r1, #16\n\t.hword 0x4308\n\tmovs r1, #9\n\t.hword 0x4249\n\t.hword 0x4008" : "+r"(value) : : "r1", "memory");
        *p = value;
    }
}
/* [RequestScreenWindowHide] Stores direction +1, the low 16 bits of the input as duration and progress 0,
 * wakes scheduler signal 0x64 (100), then sets active bit 0x4 plus mode flag0x8 while clearing mode bit 0x20.
 * Other active request bits are preserved. If its window route is selected, the controller configures a
 * full-screen WIN0 with inside layers masked and enables that window, then leaves progress 1/direction 0. The
 * route overwrites duration to 2; the input does not establish its elapsed duration. The helper returns after
 * requesting, and does not promise a particular hidden color or immediate completion. */
void sub_0801ABE8(u32 arg0) {
    int new_var;
    gUnk_03000026 = 1;
    gUnk_03000020 = arg0;
    gUnk_03000022 = 0;
    sub_08000420(0x64);
    new_var = 0x21;
    gUnk_03000028 = (gUnk_03000028 | 0xC) & (-new_var);
}
/* [RequestWindowPreservingBrightnessFadeOut] Returns unchanged when direction equals 1 and unsigned progress
 * already exceeds the current duration. Otherwise stores direction +1, the u16 argument as duration and
 * progress 0, wakes signal 0x64 (100), then sets active bit 0x10 and mode flag0x20 while clearing mode bit
 * 0x8. Other active bits remain. It requests the brightness-ramp branch that normally increases its
 * coefficient from 0 toward 16 without reconfiguring the windows; existing active 0x2 has higher controller
 * priority. This is a request with a concrete guard, not a guarantee that windows remain fixed under other
 * concurrent requests, every duration is valid or completion takes a specified number of frames. */
void sub_0801AC24(u16 arg0) {
    int mask = 9;
    if (gUnk_03000026 != 1 || gUnk_03000022 <= gUnk_03000020) {
        gUnk_03000026 = 1;
        gUnk_03000020 = arg0;
        gUnk_03000022 = 0;
        sub_08000420(0x64);
        gUnk_03000028 = (gUnk_03000028 | 0x30) & -mask;
    }
}
/* [IsScreenTransitionIdleAtZero] Requires active mask0x16 clear, direction-1 and progress0. Returns0
 * otherwise. This is stronger than general idle test1AAE0; no wall-clock timing guarantee. */
s32 sub_0801AC78(void) {
    s32 var_r2;

    var_r2 = 0;
    if (!(0x16 & (u16) gUnk_03000028)) {
        var_r2 = 1;
    }
    if ((var_r2 != 0) && (gUnk_03000026 == -1) && (gUnk_03000022 == 0)) {
        return 1;
    }
    return 0;
}
struct S17Pair { u16 type, id; };
extern struct S17Pair gUnk_0848FB68[];
extern u8 gUnk_0848FB7C[];
extern u8 gUnk_0848FB84[];
extern u8 gUnk_0848FB90[];
extern u8 gUnk_0848FB9C[];
extern u8 gUnk_0848FBA8[];
extern u8 gUnk_0848FBB4[];
extern u8 gUnk_0848FBC0[];
extern u8 gUnk_0848FBCC[];
extern u8 gUnk_0848FBD8[];
extern u8 gUnk_0848FBE4[];
extern u8 gUnk_0848FBF0[];
extern u8 gUnk_0848FBFC[];
extern u8 gUnk_0848FC08[];
extern u8 gUnk_0848FC14[];
extern u8 gUnk_0848FC20[];
extern u8 gUnk_0848FC2C[];
extern u8 gUnk_0848FC38[];
extern u8 gUnk_0848FC44[];
extern u8 gUnk_0848FC50[];
extern u8 gUnk_0848FC5C[];
extern u8 gUnk_0848FC68[];
extern u8 gUnk_0848FC74[];
extern u8 gUnk_0848FC80[];
extern u8 gUnk_0848FC8C[];
extern u8 gUnk_0848FC98[];
extern u8 gUnk_0848FCA4[];
extern u8 gUnk_0848FCB0[];
extern u8 gUnk_0848FCBC[];
extern u8 gUnk_0848FCC8[];
extern u8 gUnk_0848FCD4[];
extern u8 gUnk_0848FCE0[];
extern u8 gUnk_0848FCEC[];
extern u8 gUnk_0848FCF8[];
extern u8 gUnk_0848FD04[];
extern u8 gUnk_0848FD10[];
extern u8 gUnk_0848FD1C[];
extern u8 gUnk_0848FD28[];
extern u8 gUnk_0848FD34[];
extern u8 gUnk_0848FD40[];
extern u8 gUnk_0848FD4C[];
extern u8 gUnk_0848FD58[];
extern u8 gUnk_0848FD64[];
extern u8 gUnk_0848FD70[];
extern u8 gUnk_0848FD7C[];
extern u8 gUnk_0848FD88[];
extern u8 gUnk_0848FD94[];
extern u8 gUnk_0848FDA0[];
extern u8 gUnk_0848FDAC[];
extern u8 gUnk_0848FDB8[];
extern u8 gUnk_0848FDC4[];
extern u8 gUnk_0848FDD0[];
extern u8 gUnk_0848FDDC[];
extern u8 gUnk_0848FDE8[];
extern u8 gUnk_0848FDF4[];
extern u8 gUnk_0848FE00[];
extern u8 gUnk_0848FE0C[];
extern u8 gUnk_0848FE18[];
extern u8 gUnk_0848FE24[];
extern u8 gUnk_0848FE30[];
extern u8 gUnk_0848FE3C[];
extern u8 gUnk_0848FE48[];
extern u8 gUnk_0848FE54[];
extern u8 gUnk_0848FE60[];
extern u8 gUnk_0848FE6C[];
extern u8 gUnk_0848FE78[];
extern u8 gUnk_0848FE84[];
extern u8 gUnk_0848FEA8[];
extern u8 gUnk_0848FEB4[];
extern u8 gUnk_0848FEC0[];
extern u8 gUnk_0848FECC[];
extern u8 gUnk_0848FED8[];
struct S17Stats32 { u32 words[8]; };
struct S17Effect { u16 type, id, value; u8 b6, b7, b8; u8 pad[7]; };
/* [InitializeNewCharacterStatsAndItems] Copies a raw-class-indexed 32-byte stat template into current
 * character +0x10, writes class-dependent weapon/equipment defaults, activates weapon slot 0 and refreshes
 * equipment activation fields. Seeds bag slots 0..4 from table 0848FB68 and slot 24 from 0848FB7C, then
 * applies a 2A9B0-selected stat/item bonus. Finally sets selected weapon index zero, recalculates local
 * runtime stats and upper-clamps current energy/health against their separate maxima. Does not clear the
 * entire character/inventory record, fill health/energy to maximum or write a save sector. Exact class, item
 * and bonus-selector game titles remain unassigned. */
void sub_0801ACB8(void)
{
    struct S17Effect effect;
    struct S17Stats32 *templates;
    u8 *state = (u8 *)gUnk_030034E0;
    u8 *player = (u8 *)&gUnk_03003CE0[sub_080020F4()];
    u8 i;
    s16 *energy;
    s16 *hp;
    s16 *maxHp;
    s16 *maxEnergy;
    u16 *selected;
    templates = (struct S17Stats32 *)gUnk_0848FA48;
    
    *(struct S17Stats32 *)(state + SAVE_FIELD(0x10)) = templates[*(u16 *)(state + SAVE_FIELD(0xA))];
    switch (sub_0801DE60()) {
    case 0:
        sub_0805D064(gUnk_0848FB84, 0);
        sub_0805D064(gUnk_0848FB90, 1);
        sub_0805D064(gUnk_0848FB9C, 2);
        sub_0807BEA0(4, 0, gUnk_0848FBA8);
        sub_0807BEA0(2, 0, gUnk_0848FBB4);
        sub_0807BEA0(3, 0, gUnk_0848FBC0);
        sub_0807BEA0(5, 0, gUnk_0848FBD8);
        sub_0807BEA0(6, 0, gUnk_0848FBCC);
        break;
    case 3:
        sub_0805D064(gUnk_0848FDC4, 0);
        sub_0805D064(gUnk_0848FDD0, 1);
        sub_0805D064(gUnk_0848FDDC, 2);
        sub_0807BEA0(4, 0, gUnk_0848FDE8);
        sub_0807BEA0(2, 0, gUnk_0848FDF4);
        sub_0807BEA0(3, 0, gUnk_0848FE00);
        sub_0807BEA0(5, 0, gUnk_0848FE18);
        sub_0807BEA0(6, 0, gUnk_0848FE0C);
        break;
    case 2:
        sub_0805D064(gUnk_0848FD64, 0);
        sub_0805D064(gUnk_0848FD70, 1);
        sub_0805D064(gUnk_0848FD7C, 2);
        sub_0807BEA0(4, 0, gUnk_0848FD88);
        sub_0807BEA0(2, 0, gUnk_0848FD94);
        sub_0807BEA0(3, 0, gUnk_0848FDA0);
        sub_0807BEA0(5, 0, gUnk_0848FDB8);
        sub_0807BEA0(6, 0, gUnk_0848FDAC);
        break;
    case 1:
        sub_0805D064(gUnk_0848FBE4, 0);
        sub_0805D064(gUnk_0848FBF0, 1);
        sub_0805D064(gUnk_0848FBFC, 2);
        sub_0807BEA0(4, 0, gUnk_0848FC08);
        sub_0807BEA0(2, 0, gUnk_0848FC14);
        sub_0807BEA0(3, 0, gUnk_0848FC20);
        sub_0807BEA0(5, 0, gUnk_0848FC2C);
        sub_0807BEA0(6, 0, gUnk_0848FC38);
        break;
    case 4:
        sub_0805D064(gUnk_0848FC44, 0);
        sub_0805D064(gUnk_0848FC50, 1);
        sub_0805D064(gUnk_0848FC5C, 2);
        sub_0807BEA0(4, 0, gUnk_0848FC68);
        sub_0807BEA0(2, 0, gUnk_0848FC74);
        sub_0807BEA0(3, 0, gUnk_0848FC80);
        sub_0807BEA0(5, 0, gUnk_0848FC8C);
        sub_0807BEA0(6, 0, gUnk_0848FC98);
        break;
    case 6:
        sub_0805D064(gUnk_0848FE24, 0);
        sub_0805D064(gUnk_0848FE30, 1);
        sub_0805D064(gUnk_0848FE3C, 2);
        sub_0807BEA0(4, 0, gUnk_0848FE48);
        sub_0807BEA0(2, 0, gUnk_0848FE54);
        sub_0807BEA0(3, 0, gUnk_0848FE60);
        sub_0807BEA0(5, 0, gUnk_0848FE6C);
        sub_0807BEA0(6, 0, gUnk_0848FE78);
        break;
    case 5:
        sub_0805D064(gUnk_0848FCA4, 0);
        sub_0805D064(gUnk_0848FCB0, 1);
        sub_0805D064(gUnk_0848FCBC, 2);
        sub_0807BEA0(4, 0, gUnk_0848FCC8);
        sub_0807BEA0(2, 0, gUnk_0848FCD4);
        sub_0807BEA0(3, 0, gUnk_0848FCE0);
        sub_0807BEA0(5, 0, gUnk_0848FCF8);
        sub_0807BEA0(6, 0, gUnk_0848FCEC);
        break;
    case 7:
        sub_0805D064(gUnk_0848FD04, 0);
        sub_0805D064(gUnk_0848FD10, 1);
        sub_0805D064(gUnk_0848FD1C, 2);
        sub_0807BEA0(4, 0, gUnk_0848FD28);
        sub_0807BEA0(2, 0, gUnk_0848FD34);
        sub_0807BEA0(3, 0, gUnk_0848FD40);
        sub_0807BEA0(5, 0, gUnk_0848FD58);
        sub_0807BEA0(6, 0, gUnk_0848FD4C);
        break;
    case 8:
        sub_0805D064(gUnk_0848FE84, 0);
        sub_0805D064(gUnk_0848FE84, 1);
        sub_0805D064(gUnk_0848FE84, 2);
        sub_0807BEA0(4, 0, gUnk_0848FEA8);
        sub_0807BEA0(2, 0, gUnk_0848FEB4);
        sub_0807BEA0(3, 0, gUnk_0848FEC0);
        sub_0807BEA0(5, 0, gUnk_0848FED8);
        sub_0807BEA0(6, 0, gUnk_0848FECC);
        break;
    }
    sub_0805AD78(0);
    sub_0805D094();
    sub_0805D0E8();
    sub_0805D13C();
    sub_0805D190();
    sub_0805D1E0();
    i = 0;
    selected = (u16 *)(state + SAVE_FIELD(0x68));
    energy = (s16 *)(player + SAVE_FIELD(0xC2));
    maxEnergy = (s16 *)(player + SAVE_FIELD(0x60));
    hp = (s16 *)(player + SAVE_FIELD(0xC4));
    maxHp = (s16 *)(player + SAVE_FIELD(0x62));
    do {
        *(u32 *)&effect.value = 0;
        effect.id = gUnk_0848FB68[i].id;
        effect.type = gUnk_0848FB68[i].type;
        effect.value = 0;
        effect.b8 = 0;
        sub_0805CFF8(i, &effect);
        i++;
    } while (i <= 4);
    sub_0805CFF8(0x18, gUnk_0848FB7C);
    switch (sub_0802A9B0()) {
    case 0: *(u16 *)(state + SAVE_FIELD(0x12)) += 5; break;
    case 1: *(u16 *)(state + SAVE_FIELD(0x24)) += 30; break;
    case 2:
        effect.type = 6;
        effect.id = 0x5E;
        effect.b8 = 0;
        effect.value = 0;
        effect.b6 = 0;
        effect.b7 = 0;
        sub_0805AB20(&effect);
        break;
    case 3:
        effect.type = 5;
        effect.id = 0x21;
        effect.b8 = 0;
        effect.value = 0;
        effect.b6 = 0;
        effect.b7 = 0;
        sub_0805AB20(&effect);
        break;
    case 4: *(u16 *)(state + SAVE_FIELD(0x10)) += 5; break;
    case 5: *(u16 *)(state + SAVE_FIELD(0x26)) += 30; break;
    case 6: *(u16 *)(state + SAVE_FIELD(0x16)) += 5; break;
    case 7: *(u16 *)(state + SAVE_FIELD(0x2E)) += 30; break;
    case 8:
        effect.type = 4;
        effect.id = 0x95;
        effect.b8 = 0;
        effect.value = 0;
        effect.b6 = 0;
        effect.b7 = 0;
        sub_0805AB20(&effect);
        break;
    case 9: *(u16 *)(state + SAVE_FIELD(0x2A)) += 30; break;
    case 10: *(u16 *)(state + SAVE_FIELD(0x2C)) += 30; break;
    case 11:
        effect.type = 6;
        effect.id = 0x5F;
        effect.b8 = 0;
        effect.value = 0;
        effect.b6 = 0;
        effect.b7 = 0;
        sub_0805AB20(&effect);
        break;
    case 12:
        *(u16 *)(state + SAVE_FIELD(0x14)) += 5;
        *(u16 *)(state + SAVE_FIELD(0x28)) += 30;
        break;
    }
    *selected = 0;
    sub_0801E024(player);
    if (*energy > *maxEnergy)
        *energy = (u16)*maxEnergy;
    if (*hp > *maxHp)
        *hp = (u16)*maxHp;
}


/* [ApplyThreeTypedStatModifiers] Processes exactly three4-byte type/value records, adds or sets selected
 * halfword/byte fields in stats and extra buffers, and returns ORed type bits plus composite flags for
 * types1/3/4. Unknown types still contribute their shifted bit but have no switch effect; no input validation. */
u32 sub_0801B264(void *mods, u16 *stats, u8 *extra)
{
    u32 flags = 0;
    u32 i = 0;
    do {
        u32 type = M2C_FIELD(mods + i * 4, u16 *, 0);
        if (type) flags |= 1 << type;
        switch (type) {
        case 1:
            stats[0] = stats[0] + M2C_FIELD(mods + i * 4, u16 *, 2);
            flags |= 1;
            break;
        case 2:
            stats[1] = stats[1] + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 3:
            stats[2] = stats[2] + M2C_FIELD(mods + i * 4, u16 *, 2);
            flags |= 6;
            break;
        case 4:
            stats[3] = stats[3] + M2C_FIELD(mods + i * 4, u16 *, 2);
            flags |= 5;
            break;
        case 5:
            *(u16 *)(extra + 0xA) = *(u16 *)(extra + 0xA) + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 6:
            *(u16 *)(extra + 0x8) = *(u16 *)(extra + 0x8) + M2C_FIELD(mods + i * 4, u16 *, 2) * 10;
            break;
        case 7:
            stats[4] = stats[4] + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 8:
            stats[10] = stats[10] + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 9:
            stats[11] = stats[11] + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 10:
            stats[12] = stats[12] + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 11:
            stats[13] = stats[13] + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 12:
            stats[14] = stats[14] + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 13:
            stats[15] = stats[15] + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 14:
            *(u16 *)(extra + 0x0) = *(u16 *)(extra + 0x0) + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 15:
            *(u16 *)(extra + 0x2) = *(u16 *)(extra + 0x2) + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 16:
            *(u16 *)(extra + 0x6) = *(u16 *)(extra + 0x6) + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 17:
            extra[0x1D] = extra[0x1D] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 18:
            extra[0x1E] = extra[0x1E] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 19:
            *(u16 *)(extra + 0x4) = *(u16 *)(extra + 0x4) + M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 20:
            extra[0x15] = extra[0x15] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 21:
            extra[0x11] = extra[0x11] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 22: {
            register u32 value asm("r1") = extra[0x11];
            u32 result = 0x80 | value;
            extra[0x11] = result;
            break;
        }
        case 23:
            extra[0x14] = extra[0x14] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 24:
            extra[0x12] = extra[0x12] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 25:
            extra[0x13] = extra[0x13] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 26:
            extra[0x1F] = extra[0x1F] + M2C_FIELD(mods + i * 4, u16 *, 2) * 3;
            break;
        case 27:
            extra[0x20] = extra[0x20] + M2C_FIELD(mods + i * 4, u16 *, 2) * 3;
            break;
        case 28:
            extra[0xF] = 1;
            break;
        case 29:
            extra[0x18] = extra[0x18] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 30:
            extra[0x19] = extra[0x19] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 31:
            extra[0x1A] = extra[0x1A] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 32:
            extra[0x17] = extra[0x17] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 33:
            extra[0x16] = extra[0x16] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 34:
            extra[0x1B] = extra[0x1B] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 35:
            extra[0x1C] = extra[0x1C] + (u8)M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        case 36:
            *(u16 *)(extra + 0xC) = 9;
            break;
        case 37:
            extra[0xE] = 10;
            break;
        case 38:
            extra[0xE] = 11;
            break;
        case 40: {
            u32 value = M2C_FIELD(mods + i * 4, u16 *, 2);
            extra[0x21] = value;
            break;
        }
        case 41:
            extra[0x10] = M2C_FIELD(mods + i * 4, u16 *, 2);
            break;
        }
        i++;
    } while (i <= 2);
    return flags;
}




/* [ScaleItemSkillValue] Selects effective indexed skill level from item byte+0x9B and supplied kind0..8;
 * qualifying combinations add level and scale signed16 input by(level+10)/10, except kind4/item4
 * uses(level*8+100)/100. Arithmetic result narrows to u16 before return; unsupported combinations return
 * original u16. Calls effective-level helper twice per applicable branch; does not mutate item/stats. */
s32 sub_0801B58C(u8 *item, s32 stats, u16 value, u16 kind)
{
    register s32 factor asm("r4");
    switch (kind) {
    case 0:
        switch (ITEM_KIND(item)) {
        case 2:
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1) + ((s16)value * ((u16)factor + 10)) / 10;
            break;
        case 3:
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 2);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 2) + ((s16)value * ((u16)factor + 10)) / 10;
            break;
        case 1:
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0) + ((s16)value * ((u16)factor + 10)) / 10;
            break;
        }
        break;
    case 3:
        if (ITEM_KIND(item) == 2) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0) + ((s16)value * ((u16)factor + 10)) / 10;
        } else if (ITEM_KIND(item) == 4) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1) + ((s16)value * ((u16)factor + 10)) / 10;
        }
        break;
    case 2:
        if (ITEM_KIND(item) != 3) {
            if (ITEM_KIND(item) == 7) {
                factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0);
                value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0) + ((s16)value * ((u16)factor + 10)) / 10;
            }
        } else {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1) + ((s16)value * ((u16)factor + 10)) / 10;
        }
        break;
    case 5:
        if (ITEM_KIND(item) == 6) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0) + ((s16)value * ((u16)factor + 10)) / 10;
        } else if (ITEM_KIND(item) == 8) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1) + ((s16)value * ((u16)factor + 10)) / 10;
        }
        break;
    case 4:
        if (ITEM_KIND(item) == 4) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1) + ((s16)value * ((u16)factor * 8 + 100)) / 100;
        } else if (ITEM_KIND(item) == 5) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0) + ((s16)value * ((u16)factor + 10)) / 10;
        }
        break;
    case 7:
        if (ITEM_KIND(item) == 1) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0) + ((s16)value * ((u16)factor + 10)) / 10;
        } else if (ITEM_KIND(item) == 8) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 1) + ((s16)value * ((u16)factor + 10)) / 10;
        }
        break;
    case 1: case 6: case 8:
        if (ITEM_KIND(item) == 5) {
            factor = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0);
            value = ((s32 (*)(s32, s32))sub_0801E0AC)(stats, 0) + ((s16)value * ((u16)factor + 10)) / 10;
        }
        break;
    }
    return value;
}



/* [AddToSixHalfwordValues] Adds the signed low-halfword delta to six consecutive halfwords at byte offsets 0,
 * 2, 4, 6, 8 and 10, storing each low 16-bit result in ascending order. The buffer needs at least 12 writable
 * bytes. There is no saturation, bounds/null check, heap allocation or external call; negative deltas are
 * allowed by the signed argument. */
void sub_0801B6F4(s16 *p, s16 delta) {
    p[0] = delta + p[0];
    p[1] = delta + p[1];
    p[2] = delta + p[2];
    p[3] = delta + p[3];
    p[4] = delta + p[4];
    p[5] = delta + p[5];
}
/* [SubtractFromSixHalfwordValues] Subtracts the signed low-halfword delta from six consecutive halfwords at
 * byte offsets 0 through 10, storing each low 16-bit result in ascending order. A negative delta therefore
 * adds its magnitude modulo 65536. Does not saturate, validate the 12-byte writable buffer, allocate memory or
 * call another function. */
void sub_0801B720(s16 *p, s16 delta) {
    p[0] = p[0] - delta;
    p[1] = p[1] - delta;
    p[2] = p[2] - delta;
    p[3] = p[3] - delta;
    p[4] = p[4] - delta;
    p[5] = p[5] - delta;
}
struct S17ItemC4 { u8 data[ITEM_FIELD(0xC4)]; };
struct S17ItemB8 { u8 data[EQUIP_FIELD(0xB8)]; };
#if defined(REGION_USA) || defined(REGION_JP)
struct S17ItemGlove { u8 data[EQUIP_FIELD(0xB8) + 4]; }; /* USA glove records are 4 bytes longer */
#define S17_GLOVE_FIELD(o) (EQUIP_FIELD(o) + 4)
#else
#define S17_GLOVE_FIELD(o) (o)
struct S17ItemGlove { u8 data[0xB8]; };
#endif
struct S17ItemB4 { u8 data[ITEM_FIELD(0xB4)]; };
struct S17ItemB0 { u8 data[ITEM_FIELD(0xB0)]; };
#if defined(REGION_USA) || defined(REGION_JP)
struct S17Set { u8 pad[0x174]; u16 slots[6]; }; /* USA set names are halfword text */
#else
struct S17Set { u8 pad[0x136]; u16 slots[6]; };
#endif
/* [MatchesEquipmentSetRequirements] Checks six required resource-index halfwords at set record +0x136. Value
 * 65535 ignores that requirement; otherwise the corresponding supplied resource pointer must be nonnull and
 * its resource-array index must equal the requirement. Returns exactly 1 when every required position matches,
 * otherwise 0. An all-65535 record therefore succeeds even with no supplied resources. It does not load
 * current equipment, require all six positions, validate asset membership or check pointer/table bounds. */
s32 sub_0801B74C(struct S17Set *set, struct S17ItemC4 *a, struct S17ItemB8 *b, struct S17ItemB8 *c, struct S17ItemB8 *d, struct S17ItemB4 *e, struct S17ItemB0 *f)
{
    s32 matched = 0;
    s32 count = 0;
    u32 i = 0;
    do {
        if (set->slots[i] != 0xFFFF) {
            count++;
            switch (i) {
            case 0:
                if (a && a - (struct S17ItemC4 *)sub_08007290(0xB0000) == set->slots[i])
                    matched++;
                break;
            case 2:
                if (b && b - (struct S17ItemB8 *)sub_08007290(0xC0000) == set->slots[i])
                    matched++;
                break;
            case 1:
                if (c && c - (struct S17ItemB8 *)sub_08007290(0xD0000) == set->slots[i])
                    matched++;
                break;
            case 3:
                if (d && (struct S17ItemGlove *)d - (struct S17ItemGlove *)sub_08007290(0xE0000) == set->slots[i])
                    matched++;
                break;
            case 4:
                if (e && e - (struct S17ItemB4 *)sub_08007290(0xF0000) == set->slots[i])
                    matched++;
                break;
            case 5:
                if (f && f - (struct S17ItemB0 *)sub_08007290(0x110000) == set->slots[i])
                    matched++;
                break;
            }
        }
        i++;
    } while (i <= 5);
    if (matched == count) return 1;
    return 0;
}

#if defined(REGION_USA) || defined(REGION_JP)
struct S17SetEntry { u8 data[0x18C]; };
#define S17_SET_BONUS 0x180
#else
struct S17SetEntry { u8 data[0x150]; };
#define S17_SET_BONUS 0x144
#endif
extern struct S17SetEntry gUnk_08490120[];
struct S17State { u8 pad[0x5B4]; struct S17SetEntry *active; };
extern struct S17State *s17_state asm("gUnk_03006440");
/* [FindMatchingEquipmentSetBonusData] Tries candidate set IDs from six supplied resource records in argument
 * order a/b/c/d/e/f. Skips null pointers and zero IDs; ID fields are +0xC2 for a, +0xB4 for b/c/d, +0xB0 for e
 * and +0xAC for f. Each nonzero ID selects a 0x150-byte record from 08490120 and calls the six-position set
 * predicate. Returns the first matching record address +0x144, or zero if none. It does not scan all set
 * records, allocate/copy the bonus data or validate candidate IDs against table length. */
s32 sub_0801B8A8(struct S17ItemC4 *a, struct S17ItemB8 *b, struct S17ItemB8 *c, struct S17ItemB8 *d, struct S17ItemB4 *e, struct S17ItemB0 *f)
{
    struct S17SetEntry *set;

    if (s17_state)
        s17_state->active = 0;
    if (a && *(u16 *)(a->data + ITEM_FIELD(0xC2))) {
        set = &gUnk_08490120[*(u16 *)(a->data + ITEM_FIELD(0xC2))];
        if (sub_0801B74C((struct S17Set *)set, a, b, c, d, e, f)) {
            if (s17_state)
                s17_state->active = set;
            return (s32)(set->data + S17_SET_BONUS);
        }
    }
    if (b && *(u16 *)(b->data + EQUIP_FIELD(0xB4))) {
        set = &gUnk_08490120[*(u16 *)(b->data + EQUIP_FIELD(0xB4))];
        if (sub_0801B74C((struct S17Set *)set, a, b, c, d, e, f)) {
            if (s17_state)
                s17_state->active = set;
            return (s32)(set->data + S17_SET_BONUS);
        }
    }
    if (c && *(u16 *)(c->data + EQUIP_FIELD(0xB4))) {
        set = &gUnk_08490120[*(u16 *)(c->data + EQUIP_FIELD(0xB4))];
        if (sub_0801B74C((struct S17Set *)set, a, b, c, d, e, f)) {
            if (s17_state)
                s17_state->active = set;
            return (s32)(set->data + S17_SET_BONUS);
        }
    }
    if (d && *(u16 *)(d->data + S17_GLOVE_FIELD(0xB4))) {
        set = &gUnk_08490120[*(u16 *)(d->data + S17_GLOVE_FIELD(0xB4))];
        if (sub_0801B74C((struct S17Set *)set, a, b, c, d, e, f)) {
            if (s17_state)
                s17_state->active = set;
            return (s32)(set->data + S17_SET_BONUS);
        }
    }
    if (e && *(u16 *)(e->data + ITEM_FIELD(0xB0))) {
        set = &gUnk_08490120[*(u16 *)(e->data + ITEM_FIELD(0xB0))];
        if (sub_0801B74C((struct S17Set *)set, a, b, c, d, e, f)) {
            if (s17_state)
                s17_state->active = set;
            return (s32)(set->data + S17_SET_BONUS);
        }
    }
    if (f && *(u16 *)(f->data + ITEM_FIELD(0xAC))) {
        set = &gUnk_08490120[*(u16 *)(f->data + ITEM_FIELD(0xAC))];
        if (sub_0801B74C((struct S17Set *)set, a, b, c, d, e, f)) {
            if (s17_state)
                s17_state->active = set;
            return (s32)(set->data + S17_SET_BONUS);
        }
    }
    return 0;
}

struct BA74Res { s16 v[6]; };
struct BA74Stats { s16 f0, f2, f4, f6; s16 f8; u16 fA[5]; struct BA74Res res; };
struct BA74Slot { u16 f0; u16 id; u16 sub; u8 bonus; u8 f7; u8 broken; u8 valid; u8 padA[6]; };
#if defined(REGION_USA) || defined(REGION_JP)
#define T5_FLAG_BA74 (*(u32 *)(t5 + EQUIP_FIELD(0xA0)))
#else
#define T5_FLAG_BA74 (t5[0xA0])
#endif
#if defined(REGION_USA) || defined(REGION_JP)
#define ITEM_LV_BA74(r) (*(s16 *)((u8 *)(r) + ITEM_KIND_OFF + 2))
#else
#define ITEM_LV_BA74(r) (((u8 *)(r))[0x9C])
#endif
#if defined(REGION_USA) || defined(REGION_JP)
#define KIND_S_BA74(r) (*(s16 *)((u8 *)(r) + ITEM_KIND_OFF))
#else
#define KIND_S_BA74(r) ITEM_KIND(r)
#endif
struct BA74Save {
    NameChar pad0[NAME_LENGTH];
    u16 fA;
    u16 fC;
    u8 padE[SAVE_FIELD(0x10) - SAVE_FIELD(0xE)];
    struct BA74Stats stats;
    u8 pad30[0x24];
    u16 f54;
    u8 pad56[0x12];
    u16 f68;
    u8 pad6A[6];
    struct BA74Slot slots[14];
};
struct BA74Sel { u16 type; u16 id; u16 sub; u8 bonus; };
struct BA74Mod {
    s16 f0, f2, f4, f6;
    u16 f8, fA;
    u8 fC, fD, fE, fF, f10, f11, f12, f13, f14;
    s8 f15;
    u8 f16, f17, f18, f19, f1A, f1B, f1C, f1D, f1E, f1F, f20, f21;
    u8 pad22[2];
    s16 f24[6];
};
struct BA74Ent { s16 f0; u16 f2; u16 f4; u16 f6; s16 f8, fA, fC, fE; u16 f10; u8 pad12[0xA]; s16 f1C; u8 pad1E[0xA]; };
struct BA74Pos { u16 f0; u16 f2; };
struct BA74Job {
    u8 pre[ENEMY_DATA_FIELD(0)];
    s16 f0, f2, f4, f6;
    u16 f8;
    u16 fA;
    u8 padC[8];
    struct BA74Res res;
    u8 pad20[8];
    u16 f28;
    u8 pad2A[0xAA];
    u16 fD4;
    u16 fD6;
};
struct BA74Unit {
    u16 f0;
    u8 pad2[PLAYER_FIELD(0xC) - PLAYER_FIELD(0x2)];
    u16 fC;
    u8 padE[PLAYER_FIELD(0x10) - PLAYER_FIELD(0xE)];
    u16 f10;
    u8 pad12[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x12)];
    u32 f30;
    struct BA74Ent *f34;
    u8 pad38[PLAYER_FIELD(0x64) - PLAYER_FIELD(0x38)];
    u16 f64;
    u8 f66;
    u8 pad67;
    u8 f68;
    u8 pad69[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x69)];
    s32 f8C[0x29];
    u8 pad130[PLAYER_FIELD(0x132) - PLAYER_FIELD(0x130)];
    u16 f132;
    u8 pad134[PLAYER_FIELD(0x138) - PLAYER_FIELD(0x134)];
    struct BA74Job *f138;
    u8 pad13C[PLAYER_FIELD(0x148) - PLAYER_FIELD(0x13C)];
    struct BA74Pos *f148;
};
struct BA74Cls { u8 pad0[8]; s16 f8; u8 padA[0x16]; };
extern struct BA74Save *gBA74Save asm("gUnk_030034E0");
extern struct BA74Unit gBA74Units[] asm("gUnk_03003CE0");
extern struct BA74Cls gBA74Cls[] asm("gUnk_0848FA48");
extern struct BA74Job gUnk_0847AD3C[];
extern s32 sub_08021FE0(s32 *, s32 *, u16 *, u16 *);

static __inline__ u16 BA74_def(s16 value, s32 stats, s32 i0, s32 i3)
{
    switch (sub_0801DE60()) {
    case 0:
        value = (value + sub_0801E0AC(stats, i0) * 2) * (sub_0801E0AC(stats, i0) + 10) / 10;
        break;
    case 3:
        value = (value + sub_0801E0AC(stats, i3) * 2) * (sub_0801E0AC(stats, i3) + 10) / 10;
        break;
    }
    return value;
}

static __inline__ u16 BA74_atk(s32 value, s32 stats)
{
    switch (sub_0801DE60()) {
    case 0:
        value = (u16)(sub_0801E0AC(stats, 3) * 8);
        break;
    case 3:
        value = (u16)(sub_0801E0AC(stats, 2) * 8);
        break;
    }
    return value;
}

/* Recomputes a unit's stats from its equipment slots and active effects. Returns void; it is
 * defined through an asm label because functions.h declares sub_0801BA74 with M2C_UNK. */
void BA74_StatsCalc(struct BA74Unit *arg0, struct BA74Sel *arg1, struct BA74Stats *arg2, struct BA74Mod *arg3, s32 arg4) asm("sub_0801BA74");
/* [RecomputeEquippedActorStats] Selects equipped definitions or type-matched candidate overrides for item
 * types2..7. Saved types2..5 require valid and unbroken slots; types6/7 test validity only, with no broken
 * check. Copies saved base stats and initializes the modifier record, applies equipment/subdefinition and
 * combination modifiers, then processes eight active effect records by source actor class/kind, including stat
 * changes, status selection, proximity-dependent changes and transformation definitions. */
void BA74_StatsCalc(struct BA74Unit *arg0, struct BA74Sel *arg1, struct BA74Stats *arg2, struct BA74Mod *arg3, s32 arg4)
{
    u16 i;
    u16 bonus;
    u8 *t2;
    u8 *t6;
    u8 *t3;
    u8 *t4;
    u8 *t5;
    u8 *t7;
    s32 halve;
    s32 w;
    struct BA74Save *p;
    u8 *sub;
#if defined(REGION_USA) || defined(REGION_JP)
    s32 v;
#else
    u16 v;
#endif
    s32 x;
    struct BA74Ent *e;
    s32 tmp;
    s32 pos[2];
    s32 size;
    s32 one;

    p = gBA74Save;
    if (arg1 == 0 || arg1->type != 2) {
        if (p->slots[p->f68].valid == 0 || p->slots[p->f68].broken != 0)
            t2 = 0;
        else
            t2 = (u8 *)sub_08007290(p->slots[p->f68].id | 0xB0000);
    } else
        t2 = (u8 *)sub_08007290(arg1->id | 0xB0000);
    if (arg1 == 0 || arg1->type != 3) {
        if (gBA74Save->slots[10].valid == 0 || gBA74Save->slots[10].broken != 0)
            t3 = 0;
        else
            t3 = (u8 *)sub_08007290(p->slots[10].id | 0xC0000);
    } else
        t3 = (u8 *)sub_08007290(arg1->id | 0xC0000);
    if (arg1 == 0 || arg1->type != 4) {
        if (gBA74Save->slots[9].valid == 0 || gBA74Save->slots[9].broken != 0)
            t4 = 0;
        else
            t4 = (u8 *)sub_08007290(p->slots[9].id | 0xD0000);
    } else
        t4 = (u8 *)sub_08007290(arg1->id | 0xD0000);
    if (arg1 == 0 || arg1->type != 5) {
        if (gBA74Save->slots[11].valid == 0 || gBA74Save->slots[11].broken != 0)
            t5 = 0;
        else
            t5 = (u8 *)sub_08007290(p->slots[11].id | 0xE0000);
    } else
        t5 = (u8 *)sub_08007290(arg1->id | 0xE0000);
    if (arg1 == 0 || arg1->type != 6) {
        if (gBA74Save->slots[13].valid == 0)
            t6 = 0;
        else
            t6 = (u8 *)sub_08007290(p->slots[13].id | 0xF0000);
    } else
        t6 = (u8 *)sub_08007290(arg1->id | 0xF0000);
    if (arg1 == 0 || arg1->type != 7) {
        if (gBA74Save->slots[12].valid == 0)
            t7 = 0;
        else
            t7 = (u8 *)sub_08007290(p->slots[12].id | 0x110000);
    } else
        t7 = (u8 *)sub_08007290(arg1->id | 0x110000);

    *arg2 = gBA74Save->stats;
    arg2->f8 = gBA74Cls[gBA74Save->fA].f8;
    arg0->f64 = gBA74Save->fA;
    arg0->f66 = gBA74Save->fC;
    arg3->f0 = 0;
    arg3->f2 = 0;
    arg3->f4 = 0;
    arg3->f6 = 0xFF;
    arg3->f1F = 3;
    arg3->f20 = 3;
    arg3->f1D = 0;
    arg3->f1E = 0;
    arg3->f8 = 0;
    arg3->fA = 0;
    arg3->f12 = 0;
    arg3->f13 = 0;
    arg3->f14 = 0;
    arg3->f15 = 0;
    arg3->f11 = 0;
    arg3->fF = 0;
    arg3->f16 = 0;
    arg3->f17 = 0;
    arg3->f18 = 0;
    arg3->f19 = 10;
    arg3->f1B = 100;
    arg3->f1C = 0;
    arg3->f1A = 0;
    arg3->f21 = 0;
    {
        s16 *res = arg3->f24;
        res[0] = 0;
        res[1] = 0;
        res[2] = 0;
        res[3] = 0;
        res[4] = 0;
        res[5] = 0;
    }
    bonus = 0;

    if (t2 != 0) {
        if (arg1 == 0 || arg1->type != 2) {
            if (gBA74Save->slots[gBA74Save->f68].valid != 0 && gBA74Save->slots[gBA74Save->f68].sub != 0)
                sub = (u8 *)sub_08007290((gBA74Save->slots[gBA74Save->f68].sub - 1) | 0x130000);
            else
                sub = 0;
        } else if (arg1->sub != 0)
            sub = (u8 *)sub_08007290((arg1->sub - 1) | 0x130000);
        else
            sub = 0;
        arg3->f6 = t2[ITEM_FIELD(0xA4)];
        sub_0801B264(t2 + ITEM_FIELD(0xB0), (u16 *)arg2, (u8 *)arg3);
        sub_0801B264(sub + ITEM_FIELD(0xA0), (u16 *)arg2, (u8 *)arg3);
    }
    if (t3 != 0) {
        if (arg1 == 0 || arg1->type != 3) {
            if (gBA74Save->slots[10].valid != 0 && gBA74Save->slots[10].sub != 0)
                sub = (u8 *)sub_08007290((gBA74Save->slots[10].sub - 1) | 0x130000);
            else
                sub = 0;
        } else if (arg1->sub != 0)
            sub = (u8 *)sub_08007290((arg1->sub - 1) | 0x130000);
        else
            sub = 0;
        sub_0801B264(t3 + EQUIP_FIELD(0xA4), (u16 *)arg2, (u8 *)arg3);
        sub_0801B264(sub + ITEM_FIELD(0xA0), (u16 *)arg2, (u8 *)arg3);
    }
    if (t4 != 0) {
        if (arg1 == 0 || arg1->type != 4) {
            if (gBA74Save->slots[9].valid != 0 && gBA74Save->slots[9].sub != 0)
                sub = (u8 *)sub_08007290((gBA74Save->slots[9].sub - 1) | 0x130000);
            else
                sub = 0;
        } else if (arg1->sub != 0)
            sub = (u8 *)sub_08007290((arg1->sub - 1) | 0x130000);
        else
            sub = 0;
        sub_0801B264(t4 + EQUIP_FIELD(0xA4), (u16 *)arg2, (u8 *)arg3);
        sub_0801B264(sub + ITEM_FIELD(0xA0), (u16 *)arg2, (u8 *)arg3);
    }
    if (t5 != 0) {
        if (arg1 == 0 || arg1->type != 5) {
            if (gBA74Save->slots[11].valid != 0 && gBA74Save->slots[11].sub != 0)
                sub = (u8 *)sub_08007290((gBA74Save->slots[11].sub - 1) | 0x130000);
            else
                sub = 0;
        } else if (arg1->sub != 0)
            sub = (u8 *)sub_08007290((arg1->sub - 1) | 0x130000);
        else
            sub = 0;
        sub_0801B264(t5 + EQUIP_E_FIELD(0xA4), (u16 *)arg2, (u8 *)arg3);
        sub_0801B264(sub + ITEM_FIELD(0xA0), (u16 *)arg2, (u8 *)arg3);
        if (T5_FLAG_BA74 != 0) {
            w = arg3->f15;
            sub_0801DE60();
            arg3->f16 += BA74_atk(w, arg4);
        }
    }
    if (t6 != 0)
        sub_0801B264(t6 + ITEM_FIELD(0xA0), (u16 *)arg2, (u8 *)arg3);

    halve = 0;
    arg0->f132 = 0;
    e = arg0->f34;
    for (i = 0; i <= 7; i++, e++) {
        if (e->f0 < 0 && e->f0 != -2)
            continue;
        if (e->f2 <= 3) {
            if (gBA74Units[e->f2].f30 & 0x2000)
                continue;
            switch (gBA74Units[e->f2].fC) {
            case 0:
#ifdef REGION_JP
                if (e->f4 == 7)
#else
                if (e->f4 == 7 && arg0->f68 == gBA74Units[e->f2].f68)
#endif
                    arg3->f0 += (e->f6 << 1) * (e->f6 + 20) / 20;
                break;
            case 1:
                if (e->f4 == 6) {
                    arg3->f2 += e->f6 * 10;
                    arg3->f16 += e->f6 * 8;
                    if (arg0->f132 != 13)
                        arg0->f132 = 1;
                }
                break;
            case 3:
                switch (e->f4) {
                case 4:
                    switch (gBA74Units[e->f2].f10) {
                    case 2:
                        arg3->f2 -= e->f6 * 8;
                        break;
                    case 4:
                        arg3->f2 -= e->f6 * 12;
                        break;
                    }
                    break;
                case 6:
                    if (arg0->f0 != e->f2 && gBA74Units[e->f2].f68 != arg3->f10) {
                        pos[0] = (gBA74Units[e->f2].f148->f0 >> 4) << 8;
                        pos[1] = ((u32)gBA74Units[e->f2].f148->f2 << 20) >> 12;
                        size = 0x00300030;
                        one = 0x00010001;
                        if (sub_08021FE0(pos, arg0->f8C, (u16 *)&size, (u16 *)&one)) {
                            arg3->f0 -= e->f6 * 4;
                            if (arg3->f0 < 0)
                                arg3->f0 = 0;
                        }
                    }
                    break;
                }
                break;
            case 4:
                switch (e->f4) {
                case 4:
                    sub_0801B6F4(arg2->res.v, e->f1C);
                    if (arg0->f132 != 12 && arg0->f132 != 13)
                        arg0->f132 = 4;
                    break;
                case 3:
                    arg3->f2 += e->f10;
                    if (arg0->f132 != 12 && arg0->f132 != 13)
                        arg0->f132 = 2;
                    break;
                case 5:
                    arg2->f0 += e->f8;
                    arg2->f2 += e->fA;
                    arg2->f4 += e->fC;
                    arg2->f6 += e->fE;
                    if (arg0->f132 != 12 && arg0->f132 != 13)
                        arg0->f132 = 3;
                    break;
                }
                break;
            case 6:
            case 8:
                if (e->f4 == 4) {
                    if (e->f0 > 1) {
                        struct BA74Job *job = &gUnk_0847AD3C[e->f6];
                        arg0->f138 = job;
                        arg0->f64 = job->fD4 + 10;
                        arg0->f66 = job->fD6;
                        t2 = (u8 *)sub_08007290(job->f28 | 0xB0000);
                        arg0->f10 = ITEM_KIND(t2);
                        t3 = 0;
                        t4 = 0;
                        t5 = 0;
                        arg3->f6 = t2[ITEM_FIELD(0xA4)];
                        bonus += job->fA;
                        arg2->f0 += job->f0;
                        arg2->f2 += job->f2 >> 1;
                        arg2->f6 += job->f6 >> 1;
                        arg2->f4 += job->f4 >> 1;
                        arg2->res = job->res;
                    } else
                        sub_0805AD78(gBA74Save->f68);
                }
                break;
            case 5:
                if (e->f4 == 5) {
                    arg3->f0 += e->f6 * 20;
                    arg3->f2 += e->f6 * 20;
                    if (arg0->f132 != 12 && arg0->f132 != 13)
                        arg0->f132 = 7;
                }
                break;
            case 7:
                switch (e->f4) {
                case 4:
                    break;
                case 5:
                    if (!(arg0->f30 & 4)) {
                        arg2->f8 += e->f6 * 20;
                        arg0->f132 = 5;
                    }
                    break;
                }
                break;
            }
        } else {
            switch (e->f4) {
            case 1:
                if (e->f0 == 0 && arg0->f132 != 13)
                    arg0->f132 = 14;
                break;
            case 2:
                arg2->f8 = 0;
                e->f0 = e->f0 % 180;
                if (arg0->f132 != 13)
                    arg0->f132 = 9;
                break;
            case 3:
                if (arg0->f132 != 13)
                    arg0->f132 = 10;
                halve = 1;
                break;
            case 4:
                if (e->f0 == 0 && arg0->f132 != 13)
                    arg0->f132 = 11;
                break;
            case 5:
                if (arg0->f132 != 13)
                    arg0->f132 = 12;
                halve = 2;
                break;
            case 6:
            case 7:
                arg0->f132 = 13;
                break;
            }
        }
    }

    tmp = sub_0801B8A8((void *)t2, (void *)t3, (void *)t4, (void *)t5, (void *)t6, (void *)t7);
    if (tmp != 0)
        sub_0801B264((void *)tmp, (u16 *)arg2, (u8 *)arg3);
    if (t2 != 0) {
#if defined(REGION_USA) || defined(REGION_JP)
        arg3->f0 += ((u16 (*)(u8 *, s32, s32, u16))sub_0801B58C)(t2, arg4, ITEM_LV_BA74(t2), sub_0801DE60());
#else
        arg3->f0 += ((u16 (*)(u8 *, s32, u16, u16))sub_0801B58C)(t2, arg4, ITEM_LV_BA74(t2), sub_0801DE60());
#endif
        if (arg1 != 0 && arg1->type == 2)
            arg3->f0 += arg1->bonus;
        else
            arg3->f0 += gBA74Save->slots[gBA74Save->f68].bonus;
    }
    arg3->f0 += arg2->f0;
    if (t3 != 0) {
        v = KIND_S_BA74(t3);
        sub_0801DE60();
        bonus += BA74_def(v, arg4, 4, 3);
        if (arg1 != 0 && arg1->type == 3)
            bonus += arg1->bonus;
        else
            bonus += gBA74Save->slots[10].bonus;
    }
    if (t2 != 0 && ITEM_KIND(t2) == 9) {
        if (arg1 != 0 && arg1->type == 2)
            bonus += arg1->bonus;
        else
            bonus += gBA74Save->slots[gBA74Save->f68].bonus;
    }
    if (t4 != 0) {
        v = KIND_S_BA74(t4);
        sub_0801DE60();
        bonus += BA74_def(v, arg4, 4, 3);
        if (arg1 != 0 && arg1->type == 4)
            bonus += arg1->bonus;
        else
            bonus += gBA74Save->slots[9].bonus;
    }
    if (t5 != 0) {
        if (T5_FLAG_BA74 != 0) {
            v = KIND_S_BA74(t5);
            sub_0801DE60();
            bonus += BA74_def(v, arg4, 3, 2);
        } else {
            v = KIND_S_BA74(t5);
            sub_0801DE60();
            bonus += BA74_def(v, arg4, 4, 3);
        }
        if (arg1 != 0 && arg1->type == 5)
            bonus += arg1->bonus;
        else
            bonus += gBA74Save->slots[11].bonus;
    }
    arg3->f2 += bonus;
    arg3->f24[0] += arg2->res.v[0];
    arg3->f24[1] += arg2->res.v[1];
    arg3->f24[2] += arg2->res.v[2];
    arg3->f24[3] += arg2->res.v[3];
    arg3->f24[4] += arg2->res.v[4];
    arg3->f24[5] += arg2->res.v[5];
    if (arg2->f6 <= 0)
        arg2->f6 = 1;
    if (arg2->f4 <= 0)
        arg2->f4 = 0;
    arg3->fA += arg2->f6 * 3;
#if defined(REGION_USA)
    if ((s16)arg3->fA > 998)
        arg3->fA = 999;
#endif
    {
        s32 t = arg2->f4;
        s32 u = t << 1;
        arg3->f8 += ((t << 3) + u) << 1;
    }
    switch (sub_0801DE60()) {
    case 0:
        x = ((s32 (*)(s32, s32))sub_0801E0AC)(arg4, 7);
        arg3->f0 += ((u16)x << 1) * (sub_0801E0AC(arg4, 7) + 20) / 20;
        break;
    case 2:
        arg3->f4 += sub_0801E0AC(arg4, 6) * 2;
        break;
    case 3:
        sub_0801B6F4(arg3->f24, sub_0801E0AC(arg4, 7) * 8);
        break;
    case 5:
        arg3->f4 += sub_0801E0AC(arg4, 3) * 2;
        break;
    case 7:
        arg3->f4 += sub_0801E0AC(arg4, 2) * 2;
        break;
    }
    if (t2 != 0) {
        arg3->f6 -= arg2->f2 / 20;
        if (arg3->f6 < t2[ITEM_FIELD(0xA4)] >> 1)
            arg3->f6 = t2[ITEM_FIELD(0xA4)] >> 1;
    }
    if (halve & 1) {
        arg3->f2 >>= 1;
        arg2->f8 >>= 1;
    }
    if (halve & 2)
        arg2->f2 >>= 1;
    if (arg3->f0 < 0)
        arg3->f0 = 0;
    if (arg3->f2 < 0)
        arg3->f2 = 0;
    if (arg3->f4 < 0)
        arg3->f4 = 0;
    if (arg1 == 0 || arg1->type != 6) {
        if (arg3->f1F <= gBA74Save->f68)
            gBA74Save->f68 %= arg3->f1F;
    }
    if (arg1 == 0 || arg1->type != 6) {
        if (arg3->f20 <= gBA74Save->f54)
            gBA74Save->f54 %= arg3->f20;
    }
    if (sub_0801DF8C())
        arg2->f8 = gBA74Cls[gBA74Save->fA].f8;
    if (arg3->f24[0] > 200)
        arg3->f24[0] = 200;
    if (arg3->f24[1] > 200)
        arg3->f24[1] = 200;
    if (arg3->f24[2] > 200)
        arg3->f24[2] = 200;
    if (arg3->f24[3] > 200)
        arg3->f24[3] = 200;
    if (arg3->f24[4] > 200)
        arg3->f24[4] = 200;
    if (arg3->f24[5] > 200)
        arg3->f24[5] = 200;
    if (arg3->f24[0] < 0)
        arg3->f24[0] = 0;
    if (arg3->f24[1] < 0)
        arg3->f24[1] = 0;
    if (arg3->f24[2] < 0)
        arg3->f24[2] = 0;
    if (arg3->f24[3] < 0)
        arg3->f24[3] = 0;
    if (arg3->f24[4] < 0)
        arg3->f24[4] = 0;
    if (arg3->f24[5] < 0)
        arg3->f24[5] = 0;
    if (arg2->f0 < 0)
        arg2->f0 = 0;
    if (arg2->f2 < 0)
        arg2->f2 = 0;
}
struct RescueC8F0Entity {
u16 id;
u8 pad2[10];
u16 state;
u8 padE[60];
u16 value4A;
s32 value4C;
u8 pad50[12];
s16 limit5C;
u8 pad5E[4];
u16 status;
u8 pad64[2];
u16 field66;
u8 pad68[356];
u16 field1CC;
u16 field1CE;
u8 pad1D0[45];
u8 field1FD;
u8 pad1FE[3];
u8 field201;
u8 pad202[2 + (ENEMY_FIELD(0x206) - 0x206)];
u16 field204;
u8 pad206[ENEMY_FIELD(0x226) - ENEMY_FIELD(0x206)];
u8 field226;
u8 pad227[ENEMY_FIELD(0x2DC) - ENEMY_FIELD(0x227)];
u16 * link;
};
struct RescueC8F0Slot { s16 timer; u16 source, kind, value; u8 pad[0x10]; s32 scale; u8 tail[0xc]; };

extern u8 rescueC8F0Records[] asm("gUnk_03003CE0");
extern s32 rescueC8F0Test(s32 *, void *, s32 *, s32 *) asm("sub_08021FE0");
/* [UpdateActorTimedStatusSlots] Applies resource modifier triplet and rebuilds derived halfwords/status. Actor
 * byte at +0x226 equal to 3 returns before slot processing. Processes eight0x28-byte timed slots:
 * player-sourced kinds alter derived values/status; other sources set status or periodic pending damage.
 * Timers below0 except-2 are skipped; active timers decrement unless-2. */
void sub_0801C8F0(struct RescueC8F0Entity *arg0) {
    s32 zero;
    s32 pos[2];
    s32 sp8;
    s32 spC;
    s16 *var_r1;
    s16 temp_r1;
    s32 var_r0_2;
#if defined(REGION_USA) || defined(REGION_JP)
    s32 temp_r0;
    register s32 value4A asm("r4");
#define VALUE4A_C8F0 value4A
#else
#define VALUE4A_C8F0 temp_r0
    register s32 temp_r0 asm("r4");
#endif
    s32 temp_r0_5;
    s32 temp_r2;
    u32 baseAddress;
    s32 var_r0;
    register s32 var_r1_2 asm("r1");
    u16 *var_r2;
    register u32 temp_r0_3 JP_NOASM("r0");
    u16 temp_r0_6;
    u16 temp_r0_7;
    u16 temp_r0_8;
    u32 temp_r0_9;
    register u32 clampZero18 asm("r1");
    u32 temp_r0_4;
#if defined(REGION_USA) || defined(REGION_JP)
    register u32 var_r6 asm("r7");
#else
    u32 var_r6;
#endif
    ItemKind temp_r0_2;
    u8 **temp_r1_3;
    u8 *temp_r1_2;
    u8 *temp_r6;
#if defined(REGION_USA) || defined(REGION_JP)
    register struct RescueC8F0Slot *var_r5 asm("r5");
#else
    struct RescueC8F0Slot *var_r5;
#endif

#if defined(REGION_USA) || defined(REGION_JP)
    temp_r0 = sub_08007290((*(u16 *)((u8 *)&arg0->field204 + 0x28)) | 0xB0000);
    sub_0801B264((void *)(temp_r0 + ITEM_FIELD(0xB0)), &arg0->field204, (void *)((u8 *)arg0 + 0x1CC));
#else
    temp_r6 = (u8 *)&arg0->field204;
    temp_r0 = sub_08007290((*(u16 *)(temp_r6 + 0x28)) | 0xB0000);
    sub_0801B264((void *)(temp_r0 + ITEM_FIELD(0xB0)), temp_r6, (void *)((u8 *)arg0 + 0x1CC));
#endif
    temp_r0_2 = (*(ItemKind *)(temp_r0 + ITEM_KIND_OFF + sizeof(ItemKind)));
    zero = 0;
    arg0->field1CC = (u16) temp_r0_2;
    arg0->field1CC += arg0->field204;
#if defined(REGION_USA) || defined(REGION_JP)
    arg0->field1CE = (u16) (*(u16 *)((u8 *)&arg0->field204 + 0xA));
#else
    arg0->field1CE = (u16) (*(u16 *)(temp_r6 + 0xA));
#endif
    arg0->status = zero;
    if (2 & arg0->field201) {
        arg0->status = 8;
    }
    if (arg0->field226 == 3) {
        return;
    }
    var_r5 = (struct RescueC8F0Slot *)((u8 *)arg0 + 0x8c);
    var_r6 = 0;
loop_5:
    temp_r1 = var_r5->timer;
    if (((s32) temp_r1 < 0) && (temp_r1 != -2)) {

    } else {
        temp_r0_3 = var_r5->source;
        if ((u32) temp_r0_3 <= 3U) {
            register u32 srcEdge18 asm(JP_ALT("r1", "r0"));
            baseAddress = (u32)rescueC8F0Records;
            srcEdge18 = temp_r0_3;
            asm("" : : "r"(srcEdge18));
            temp_r2 = PLAYER_SIZE * srcEdge18;
            temp_r1_2 = (u8 *)(temp_r2 + baseAddress);
            temp_r0_6 = (*(u16 *)(temp_r1_2 + PLAYER_FIELD(0xC)));
            switch (temp_r0_6) {                    /* switch 1; irregular */
            case 3:                                 /* switch 1 */
                temp_r0_7 = var_r5->kind;
                switch (temp_r0_7) {                /* switch 2; irregular */
                case 4:                             /* switch 2 */
                    temp_r0_8 = (*(u16 *)(temp_r1_2 + PLAYER_FIELD(0x10)));
                    switch (temp_r0_8) {            /* switch 3; irregular */
                    case 2:                         /* switch 3 */
                        var_r2 = &arg0->field1CE;
                        var_r1_2 = var_r5->value * 8;
*var_r2 -= var_r1_2; break;
                        break;
                    case 4:                         /* switch 3 */
                        var_r2 = &arg0->field1CE;
                        var_r1_2 = var_r5->value * 0xC;
                        *var_r2 -= var_r1_2; break;
                    }
                    var_r1 = (s16 *)&arg0->field1CE;
                    if ((s32) (s16) arg0->field1CE >= 0) {

                    } else {
                        var_r0 = 0;
                        *var_r1 = (s16) var_r0;
                    }
                    break;
                case 6:                             /* switch 2 */
                    temp_r1_3 = (u8 **)(baseAddress + PLAYER_FIELD(0x148));
                    temp_r1_3 = (u8 **)(temp_r2 + (u32)temp_r1_3);
                    pos[0] = ((u16) (*(u16 *)(*temp_r1_3)) >> 4) << 8;
                    pos[1] = (u32) ((*(u16 *)(*temp_r1_3 + 2)) << 0x14) >> 0xC;
                    sp8 = 0x300030;
                    spC = 0x10001;
                    if (rescueC8F0Test(&pos[0], (u8 *)arg0 + 0x14, &sp8, &spC) == 0) {

                    } else {
                        var_r2 = &arg0->field1CC;
                        var_r1_2 = var_r5->value * 4;
                        temp_r0_9 = *var_r2 - var_r1_2;
                        clampZero18 = 0;
                        *var_r2 = temp_r0_9;
                        if ((s32)(temp_r0_9 << 16) < 0) *var_r2 = clampZero18;
                    }
                    break;
                }
                break;
            case 5:                                 /* switch 1 */
                if (sub_0800CDC0() != 0) {

                } else if (var_r5->kind != 6) {

                } else {
                    var_r1 = (s16 *)&arg0->status;
                    var_r0 = 9;
                    *var_r1 = (s16)var_r0; goto processed;
                }
                break;
            case 7:                                 /* switch 1 */
                if (var_r5->kind != 4) {

                } else if ((sub_0800CDC0() == 0) && (arg0->field1FD = 1, (arg0->state != 0xA))) {

                } else {
                    var_r5->timer = -1;
                }
                break;
            }
        } else {
            temp_r0_4 = var_r5->kind - 1;
            switch (temp_r0_4) {                    /* switch 4; irregular */
            case 1:                                 /* switch 4 */
                var_r1 = (s16 *)&arg0->status;
                var_r0 = 9;
                *var_r1 = (s16)var_r0; goto processed;
            case 2:                                 /* switch 4 */
                arg0->status = 0xA;
                arg0->field1FD = 1;
                arg0->field201 = 0U;
                break;
            case 4:                                 /* switch 4 */
                arg0->status = 0xC;
                var_r0 = (s32) (*(u16 *)((u8 *)arg0->link + ENEMY_DATA_FIELD(2)) << 0x10) >> 0x11;
                var_r1 = (s16 *)((u8 *)arg0 + ENEMY_FIELD(0x206));
                *var_r1 = (s16)var_r0; goto processed;
            case 5:
                arg0->status = 0xD;
                var_r0_2 = var_r5->timer;
                goto block_52;
            case 6:
                arg0->status = 0xD;
                var_r0_2 = var_r5->timer;
block_52:
                if (((var_r0_2 % 60) << 0x10) == 0) {
                    var_r1_2 = var_r5->scale;
                    temp_r0_5 = var_r1_2 * 5;
                    temp_r0_5 <<= 1;
                    var_r1_2 = temp_r0_5 + 100;
                    temp_r0_5 = var_r5->value;
                    temp_r0_5 = temp_r0_5 * var_r1_2 / 100;
                    arg0->value4C = temp_r0_5;
                    arg0->value4A = (u16) (arg0->value4A + temp_r0_5);
                }
                break;
            case 0:                                 /* switch 4 */
                if ((var_r5->timer == 0) && ((var_r1_2 = arg0->limit5C), (VALUE4A_C8F0 = (s32)&arg0->value4A), (var_r1_2 -= *(u16 *)VALUE4A_C8F0) > 0) && (arg0->state != 0xB) && (arg0->field66 == 0)) {
                    sub_08021DC4(arg0->id + 4);
                    *(u16 *)VALUE4A_C8F0 += var_r5->value;
                    arg0->value4C = (s32) var_r5->value;
                }
                break;
            case 3:                                 /* switch 4 */
                if ((var_r5->timer == 0) && ((var_r1_2 = arg0->limit5C), (VALUE4A_C8F0 = (s32)&arg0->value4A), (var_r1_2 -= *(u16 *)VALUE4A_C8F0) > 0) && (arg0->state != 0xB) && (arg0->field66 == 0)) {
                    sub_08022180(arg0->id + 4);
                    *(u16 *)VALUE4A_C8F0 += var_r5->value;
                    arg0->value4C = (s32) var_r5->value;
                    var_r1 = (s16 *)&arg0->status;
                    var_r0 = 0xB;
                    *var_r1 = (s16)var_r0; goto processed;
                }
                break;
            }
        }
processed:
#if defined(REGION_USA) || defined(REGION_JP)
        {
            u16 previousTimer = var_r5->timer;
            if (var_r5->timer != -2) {
                var_r5->timer = (s16) (previousTimer - 1);
            }
        }
#else
        if (var_r5->timer != -2) {
            var_r5->timer = (s16) ((u16) var_r5->timer - 1);
        }
#endif
    }
    var_r6 += 1;
    var_r5++;
    if (var_r6 <= 7U) {
        goto loop_5;
    }
}

/* [AdjustLocalHealthNearPlayer] Converts local coordinates and indexed player snapshot coordinates to tile
 * units. */
void sub_0801CC10(u32 arg0, s32 arg1)
{
  u8 *p = (u8 *) (&gUnk_03003CE0[sub_080020F4()]);
  u8 *q = (u8 *) (&gUnk_03003CE0[arg0]);
  s32 x;
  u32 y;
  u32 t1;
  u32 t0;
  u16 *t;
  s32 d;
  u16 dx;
  u16 dy;
  s16 *c;
  s16 *c1;
  x = (*((s32 *) (p + PLAYER_FIELD(0x8C)))) << 5;
  y = ((u32) ((*((s32 *) (p + PLAYER_FIELD(0x90)))) << 5)) >> 16;
  t = *((u16 **) (q + PLAYER_FIELD(0x148)));
  t0 = t[0];
  dy = ((u32) (t[1] << 20)) >> 23;
  d = (x >> 16) - (t0 >> 7);
  if (d < 0)
  {
    d = -d;
  }
  dx = d;
  d = ((s16) y) - ((s16) dy);
  if (d < 0)
  {
    d = -d;
  }
  dy = d;
  if (p == q)
  {
    c1 = (s16 *) (p + PLAYER_FIELD(0xC4));
    c = c1;
    dx = *((u16 *) c1);
    if (((s16) dx) > 0)
    {
      *((u16 *) c1) = dx + arg1;
    }
  }
  else
  {
    ;
    if (((((s16) dx) <= 13) && (((s16) dy) <= 9)) && ((*((s16 *) (p + PLAYER_FIELD(0xC4)))) > 0))
    {
      *((u16 *) ((s16 *) (p + PLAYER_FIELD(0xC4)))) = (*((u16 *) ((s16 *) (p + PLAYER_FIELD(0xC4))))) + arg1;
    }
  }
  if ((*((s16 *) (p + PLAYER_FIELD(0xC4)))) > (*((s16 *) (p + PLAYER_FIELD(0x62)))))
  {
    *((u16 *) ((s16 *) (p + PLAYER_FIELD(0xC4)))) = *((u16 *) (p + PLAYER_FIELD(0x62)));
  }
}
struct RescueCCC8Record { u8 pad[PLAYER_FIELD(0x10)]; u16 kind; u8 tail[PLAYER_SIZE - PLAYER_FIELD(0x12)]; };
extern struct RescueCCC8Record rescueCCC8Records[] asm("gUnk_03003CE0");
extern u8 *rescueCCC8Current asm("gUnk_030034E0");
/* [ReadLocalPlayerActionSkillLevel] Reads a class-mapped raw skill-level halfword from the current character
 * save. Selects the local player record and its halfword +0x10 action selector; saved class 8 maps to 6 before
 * narrowing the class to u8. Recognized class/action combinations return save halfwords +0x34 through +0x4C.
 * For selected action 9 paths, resource byte +0xA7 selects the skill slot when resource byte +0x9B equals 9.
 * Unrecognized dispatch keys take the explicit zero result. It does not map stored level 7 to 8, spend energy,
 * modify a skill or identify an exact skill title. */
s32 sub_0801CCC8(void) {
 struct RescueCCC8Record *p;
 u16 kind;
 u8 cls, v;
 u8 *q, *item;
 p = &rescueCCC8Records[sub_080020F4()];
 kind = *(u16 *)(rescueCCC8Current + SAVE_FIELD(0xa));
 if (kind == 8) kind = 6;
 cls = kind;
 switch (cls) {
case 0:
 switch (p->kind) {
case 1: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(52));
case 2: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(56));
case 3: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(60));
}
break;
case 2:
 switch (p->kind) {
case 7: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(52));
case 3: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(56));
case 9:
q = rescueCCC8Current + *(u16 *)(rescueCCC8Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
if (v == 7) return *(u16 *)(rescueCCC8Current + SAVE_FIELD(0x48));
break;
}
break;
case 3:
 switch (p->kind) {
case 2: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(52));
case 4: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(56));
}
break;
case 1:
 switch (p->kind) {
case 5: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(52));
case 9:
q = rescueCCC8Current + *(u16 *)(rescueCCC8Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 1: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(56));
case 2: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(60));
case 3: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(64));
case 4: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(68));
case 5: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(72));
case 6: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(76));
}
break;
}
break;
case 6:
 switch (p->kind) {
case 5: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(52));
case 9:
q = rescueCCC8Current + *(u16 *)(rescueCCC8Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 13: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(56));
case 14: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(60));
case 15: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(64));
case 16: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(68));
case 17: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(72));
case 18: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(76));
}
break;
}
break;
case 4:
 switch (p->kind) {
case 5: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(52));
case 4: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(56));
case 9:
q = rescueCCC8Current + *(u16 *)(rescueCCC8Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 8: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(60));
case 9: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(64));
case 10: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(68));
case 11: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(72));
case 12: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(76));
}
break;
}
break;
case 5:
 switch (p->kind) {
case 6: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(52));
case 8: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(56));
}
break;
case 7:
 switch (p->kind) {
case 1: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(52));
case 8: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(56));
case 9:
q = rescueCCC8Current + *(u16 *)(rescueCCC8Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 19: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(64));
case 21: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(68));
case 20: return *(u16 *)(rescueCCC8Current + SAVE_FIELD(72));
}
break;
}
break;
}
return 0;
}

extern u8 *rescueD028Current asm("gUnk_030034E0");
/* [ReadCharacterActionSkillLevelBySelector] Uses the low 16 bits of the supplied action selector and the
 * current saved character class to choose a raw skill-level halfword at save +0x34 through +0x4C. Class 8 maps
 * to 6 before u8 class dispatch. Unlike 1CCC8, it does not query local player ID or load Player+0x10; the
 * selector comes from the argument. Unrecognized dispatch keys return zero. It does not apply the effective
 * mapping of level 7 to 8, spend energy, change a skill or identify a particular action title. */
s32 sub_0801D028(u16 arg0) {
 u16 kind;
 u8 cls, v;
 u8 *q, *item;
 kind = *(u16 *)(rescueD028Current + SAVE_FIELD(0xa));
 if (kind == 8) kind = 6;
 cls = kind;
 switch (cls) {
case 0:
 switch (arg0) {
case 1: return *(u16 *)(rescueD028Current + SAVE_FIELD(52));
case 2: return *(u16 *)(rescueD028Current + SAVE_FIELD(56));
case 3: return *(u16 *)(rescueD028Current + SAVE_FIELD(60));
}
break;
case 2:
 switch (arg0) {
case 7: return *(u16 *)(rescueD028Current + SAVE_FIELD(52));
case 3: return *(u16 *)(rescueD028Current + SAVE_FIELD(56));
case 9:
q = rescueD028Current + *(u16 *)(rescueD028Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
if (v == 7) return *(u16 *)(rescueD028Current + SAVE_FIELD(0x48));
break;
}
break;
case 3:
 switch (arg0) {
case 2: return *(u16 *)(rescueD028Current + SAVE_FIELD(52));
case 4: return *(u16 *)(rescueD028Current + SAVE_FIELD(56));
}
break;
case 1:
 switch (arg0) {
case 5: return *(u16 *)(rescueD028Current + SAVE_FIELD(52));
case 9:
q = rescueD028Current + *(u16 *)(rescueD028Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 1: return *(u16 *)(rescueD028Current + SAVE_FIELD(56));
case 2: return *(u16 *)(rescueD028Current + SAVE_FIELD(60));
case 3: return *(u16 *)(rescueD028Current + SAVE_FIELD(64));
case 4: return *(u16 *)(rescueD028Current + SAVE_FIELD(68));
case 5: return *(u16 *)(rescueD028Current + SAVE_FIELD(72));
case 6: return *(u16 *)(rescueD028Current + SAVE_FIELD(76));
}
break;
}
break;
case 6:
 switch (arg0) {
case 5: return *(u16 *)(rescueD028Current + SAVE_FIELD(52));
case 9:
q = rescueD028Current + *(u16 *)(rescueD028Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 13: return *(u16 *)(rescueD028Current + SAVE_FIELD(56));
case 14: return *(u16 *)(rescueD028Current + SAVE_FIELD(60));
case 15: return *(u16 *)(rescueD028Current + SAVE_FIELD(64));
case 16: return *(u16 *)(rescueD028Current + SAVE_FIELD(68));
case 17: return *(u16 *)(rescueD028Current + SAVE_FIELD(72));
case 18: return *(u16 *)(rescueD028Current + SAVE_FIELD(76));
}
break;
}
break;
case 4:
 switch (arg0) {
case 5: return *(u16 *)(rescueD028Current + SAVE_FIELD(52));
case 4: return *(u16 *)(rescueD028Current + SAVE_FIELD(56));
case 9:
q = rescueD028Current + *(u16 *)(rescueD028Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 8: return *(u16 *)(rescueD028Current + SAVE_FIELD(60));
case 9: return *(u16 *)(rescueD028Current + SAVE_FIELD(64));
case 10: return *(u16 *)(rescueD028Current + SAVE_FIELD(68));
case 11: return *(u16 *)(rescueD028Current + SAVE_FIELD(72));
case 12: return *(u16 *)(rescueD028Current + SAVE_FIELD(76));
}
break;
}
break;
case 5:
 switch (arg0) {
case 6: return *(u16 *)(rescueD028Current + SAVE_FIELD(52));
case 8: return *(u16 *)(rescueD028Current + SAVE_FIELD(56));
}
break;
case 7:
 switch (arg0) {
case 1: return *(u16 *)(rescueD028Current + SAVE_FIELD(52));
case 8: return *(u16 *)(rescueD028Current + SAVE_FIELD(56));
case 9:
q = rescueD028Current + *(u16 *)(rescueD028Current + SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 19: return *(u16 *)(rescueD028Current + SAVE_FIELD(64));
case 21: return *(u16 *)(rescueD028Current + SAVE_FIELD(68));
case 20: return *(u16 *)(rescueD028Current + SAVE_FIELD(72));
}
break;
}
break;
}
return 0;
}

struct RescueD34CRecord { u8 pad[PLAYER_FIELD(0x10)]; u16 kind; u8 tail[PLAYER_SIZE - PLAYER_FIELD(0x12)]; };
extern struct RescueD34CRecord rescueD34CRecords[] asm("gUnk_03003CE0");
extern u8 *rescueD34CCurrent asm("gUnk_030034E0");
/* [GetClassActionCappedValue] Maps saved class8 to6, switches local runtime action kind and class to selected
 * saved halfwords, and for weapon-dependent kinds caps against active weapon resource+0xAC. Unmatched
 * combinations return0. Some weapon paths assign null for empty slot then read it; no safe arbitrary
 * empty-slot contract is claimed. */
s32 sub_0801D34C(void) {
 struct RescueD34CRecord *p;
 u8 *cap;
 u16 kind;
 u8 cls, v;
 u8 *q, *item;
 p = &rescueD34CRecords[sub_080020F4()];
 cap = (u8 *)sub_0805AD18();
 kind = *(u16 *)(rescueD34CCurrent+SAVE_FIELD(0xa));
 if (kind == 8) kind = 6;
 cls = kind;
 switch (cls) {
case 0:
 switch (p->kind) {
case 1: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(52));
case 2: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56));
case 3: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(60));
}
break;
case 2:
 switch (p->kind) {
case 7: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(52));
case 3: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56));
case 9:
q = rescueD34CCurrent + *(u16 *)(rescueD34CCurrent+SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
if (v == 7) return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(0x48)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(0x48));
break;
}
break;
case 3:
 switch (p->kind) {
case 2: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(52));
case 4: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56));
}
break;
case 1:
 switch (p->kind) {
case 5: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(52));
case 9:
q = rescueD34CCurrent + *(u16 *)(rescueD34CCurrent+SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 1: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56));
case 2: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(60)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(60));
case 3: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(64)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(64));
case 4: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(68)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(68));
case 5: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(72)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(72));
case 6: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(76)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(76));
}
break;
}
break;
case 6:
 switch (p->kind) {
case 5: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(52));
case 9:
q = rescueD34CCurrent + *(u16 *)(rescueD34CCurrent+SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 13: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56));
case 14: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(60)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(60));
case 15: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(64)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(64));
case 16: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(68)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(68));
case 17: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(72)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(72));
case 18: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(76)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(76));
}
break;
}
break;
case 4:
 switch (p->kind) {
case 5: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(52));
case 4: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56));
case 9:
q = rescueD34CCurrent + *(u16 *)(rescueD34CCurrent+SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 8: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(60)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(60));
case 9: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(64)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(64));
case 10: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(68)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(68));
case 11: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(72)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(72));
case 12: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(76)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(76));
}
break;
}
break;
case 5:
 switch (p->kind) {
case 6: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(52));
case 8: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56));
}
break;
case 7:
 switch (p->kind) {
case 1: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(52));
case 8: return *(u16 *)(rescueD34CCurrent+SAVE_FIELD(56));
case 9:
q = rescueD34CCurrent + *(u16 *)(rescueD34CCurrent+SAVE_FIELD(0x68)) * 0x10;
 if (q[SAVE_FIELD(0x79)] == 0) item = 0;
 else item = (u8 *)sub_08007290(*(u16 *)(q + SAVE_FIELD(0x72)) | 0xb0000);
 if (ITEM_KIND(item) == 9) v = item[ITEM_FIELD(0xa7)]; else v = 0;
switch (v) {
case 19: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(64)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(64));
case 21: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(68)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(68));
case 20: return *(u16 *)(cap + ITEM_FIELD(0xac)) < *(u16 *)(rescueD34CCurrent+SAVE_FIELD(72)) ? *(u16 *)(cap + ITEM_FIELD(0xac)) : *(u16 *)(rescueD34CCurrent+SAVE_FIELD(72));
}
break;
}
break;
}
return 0;
}

struct RescueD7ACSlot { s16 timer; u16 source, kind, value; u8 pad[0x20]; };
struct RescueD7ACRecord { u8 pad0[PLAYER_FIELD(0xC)]; u16 state; u8 padE[PLAYER_FIELD(0x34) - PLAYER_FIELD(0xE)]; struct RescueD7ACSlot *slots; u8 pad38[PLAYER_FIELD(0x68) - PLAYER_FIELD(0x38)]; u8 team; u8 tail[PLAYER_SIZE - PLAYER_FIELD(0x69)]; };
extern struct RescueD7ACRecord rescueD7ACRecords[] asm("gUnk_03003CE0");
extern u32 rescueD7ACEntities asm("gUnk_030056F4");
extern u32 rescueD7ACMask asm("gUnk_030056FC");
/* [ApplyLinkedClassSkillEffect] Matched routine switches on source Player+0xC, which is the class ID, despite
 * its local struct calling the field state. Classes 0/2/5 accept key 7 and require matching byte+0x68; class 0
 * also excludes self. Updates existing persistent record {counter=-2, source, key 7} or initializes a free one
 * with amount=value. Class 3 handles key 6 and encoded key 4 target effects with counter 120. Detailed skill
 * titles are unproved. Player+0x68 is treated only as an observed group/participation selector here; exact
 * team/alive/ready semantics are not established by equality alone. */
void sub_0801D7AC(s32 source, s32 target, u32 kind, s32 value) {
 struct RescueD7ACRecord *p;
 u32 baseAddress = (u32)rescueD7ACRecords;
 struct RescueD7ACSlot *slot, *slot5;
 u32 i, j;
 s32 found;
 volatile u16 zero;
 u32 subtype, mask;
 u8 *entity;
 p = (struct RescueD7ACRecord *)(baseAddress + source * PLAYER_SIZE);
 switch (p->state) {
case 0:
if (rescueD7ACRecords[target].team != p->team) return;
if (kind != 7) return;
if (source == target) return;
found = 0;
slot = rescueD7ACRecords[target].slots;
for (i = 0; i < 8; i++, slot++) {
 if (slot->timer == -2 && slot->kind == 7 && slot->source == source) { slot->value = value; found = 1; break; }
 }
 if (!found) {
 slot = rescueD7ACRecords[target].slots;
 for (i = 0; i < 8; i++, slot++) {
 if (slot->timer == -1) { slot->source = source; slot->timer = -2; slot->kind = 7; slot->value = value; break; }
 }
 }
break;
case 2:
if (kind != 7) return;
if (rescueD7ACRecords[target].team != p->team) return;
found = 0;
slot = rescueD7ACRecords[target].slots;
for (i = 0; i < 8; i++, slot++) {
 if (slot->timer == -2 && slot->kind == 7 && slot->source == source) { slot->value = value; found = 1; break; }
 }
 if (!found) {
 slot = rescueD7ACRecords[target].slots;
 for (i = 0; i < 8; i++, slot++) {
 if (slot->timer == -1) { slot->source = source; slot->timer = -2; slot->kind = 7; slot->value = value; break; }
 }
 }
break;
case 5:
if (kind != 7) return;
found = 0;
if (rescueD7ACRecords[target].team != p->team) return;
slot5 = rescueD7ACRecords[target].slots;
for (i = 0; i < 8; i++, slot5++) {
 if (slot5->timer == -2 && slot5->kind == 7 && slot5->source == source) { slot5->value = value; found = 1; break; }
 }
 if (!found) {
 slot5 = rescueD7ACRecords[target].slots;
 for (i = 0; i < 8; i++, slot5++) {
 if (slot5->timer == -1) { slot5->source = source; slot5->timer = -2; slot5->kind = 7; slot5->value = value; break; }
 }
 }
break;
case 3:
mask = 0xff;
if ((kind & mask) == 4) {
 subtype = (kind >> 8) & mask;
 if (subtype <= 3) {
 if (rescueD7ACRecords[target].team == p->team) return;
 slot = rescueD7ACRecords[subtype].slots;
 for (i = 0; i < 8; i++, slot++) {
 if (slot->timer == -1) { zero = 0; CpuSet(&zero, slot, 0x1000014); slot->source = source; slot->timer = 120; slot->kind = 4; slot->value = value; }
 }
 } else {
 for (j = 0; j < 5; j++) {
 if (rescueD7ACMask & (1 << j)) {
#if defined(REGION_USA) || defined(REGION_JP)
 { u8 *base = (u8 *)rescueD7ACEntities; entity = (u8 *)(j * ENEMY_SIZE + (u32)base); }
#else
 entity = (u8 *)(j * ENEMY_SIZE + rescueD7ACEntities);
#endif
 if (subtype == *(u16 *)(entity + 2)) {
 slot = (struct RescueD7ACSlot *)(entity + 0x8c);
 for (i = 0; i < 8; i++, slot++) {
 if (slot->timer == -1) { zero = 0; CpuSet(&zero, slot, 0x1000014); slot->source = source; slot->timer = 120; slot->kind = 4; slot->value = value; }
 }
 return;
 }
 }
 }
 }
 return;
} else if ((kind & 0xff) == 6) {
found = 0;
slot = rescueD7ACRecords[target].slots;
for (i = 0; i < 8; i++, slot++) {
 if (slot->timer == -2 && slot->kind == 6 && slot->source == source) { slot->value = value; found = 1; break; }
 }
 if (!found) {
 slot = rescueD7ACRecords[target].slots;
 for (i = 0; i < 8; i++, slot++) {
 if (slot->timer == -1) { slot->source = source; slot->timer = -2; slot->kind = 6; slot->value = value; break; }
 }
 }
}
break;
}
}

struct StatusRecord019 { s16 counter; u16 category,key; s16 amount; u8 pad8[16]; u32 active; u8 tail[12]; };
/* [InitializeActorStatusEffectRecord] Sets record category to100; status selector configures key, duration,
 * sounds and sometimes health-derived damage amount. Owner0..3 selects player and larger IDs select0x2E0-byte
 * actor records. Default selector sets key0 and counter0xFFFF, marking slot free. Individual poison/freeze/etc
 * identities are not assigned here. */
void sub_0801DB94(s32 owner,void *record,s32 status)
{
    struct StatusRecord019 *entry=record;
    u8 *player,*monster;
    s32 amount;
    register u32 random;
    u32 duration;
    s32 hp;
    if((u32)owner<=3) player=(u8 *)gUnk_03003CE0+(u32)owner*PLAYER_SIZE;
    else monster=(u8 *)gUnk_030056F4+((u32)owner*ENEMY_SIZE-(4 * ENEMY_SIZE));
    entry->category=100;
    switch((u32)status-1) {
    case 0:
        entry->key=1;
        duration=4;
        goto finish;
    case 1:
        if(!sub_0800CCCC() && !sub_0800CD34()) sub_0805865C(0x182);
        entry->key=3;
        random=sub_080008C8()%60;
        duration=random+240;
        goto finish;
    case 2:
        sub_08021E44(owner,1);
        if(!sub_0800CCCC() && !sub_0800CD34()) sub_0805865C(0x184);
        entry->key=2;
        random=sub_080008C8()%80;
        if((u32)owner<=3) entry->counter=random+120;
        else entry->counter=random+100;
        return;
    case 4:
        if(!sub_0800CCCC() && !sub_0800CD34()) sub_0805865C(0x181);
        entry->key=5;
        random=sub_080008C8()%300;
        duration=random+600;
        goto finish;
    case 3:
        if(!sub_0800CCCC() && !sub_0800CD34()) sub_0805865C(0x185);
        entry->key=4;
        duration=4;
        goto finish;
    case 5:
        if((u32)owner<=3) hp=*(s16 *)(player+PLAYER_FIELD(0x62));
        else hp=*(s16 *)(monster+0x1D6);
        amount=hp/25;
        if(!sub_0800CCCC() && !sub_0800CD34()) sub_0805865C(0x183);
        entry->amount=amount;
        entry->active=1;
        entry->key=6;
        random=sub_080008C8()%6+10;
        duration=random*60-1;
        goto finish;
    case 6:
        if((u32)owner<=3) hp=*(s16 *)(player+PLAYER_FIELD(0x62));
        else hp=*(s16 *)(monster+0x1D6);
        amount=hp*8/100;
        if(!sub_0800CCCC() && !sub_0800CD34()) sub_0805865C(0x183);
        entry->amount=amount;
        entry->key=7;
        random=sub_080008C8()%6+10;
        entry->counter=random*60-1;
        entry->active=1;
        return;
    default:
        entry->key=0;
        duration=0xFFFF;
        goto finish;
    }
finish:
    entry->counter=duration;
}
/* [RecalculateLocalPlayerStats] Calls1E024 on local player selected by020F4.1E024 invokes existing stats
 * calculator1BA74, clamps current health and enqueues updates when appearance fields change. */
void sub_0801DD9C(void) {
    sub_0801E024(&gUnk_03003CE0[sub_080020F4()]);
}
/* [CopyCharacterBaseStatsToBuffer] Copies 32 bytes from current character save +0x10 to the supplied buffer
 * via CpuSet, eight 32-bit units. Does not recalculate effective player stats, validate the pointer or
 * synchronize any appearance changes. */
void sub_0801DDB8(s32 arg0) {
    CpuSet(gUnk_030034E0 + SAVE_FIELD(0x10), arg0, 0x04000008);
}
/* [CopyCharacterBaseStatsFromBuffer] Copies 32 bytes from the supplied buffer into current character save
 * +0x10 via CpuSet, eight 32-bit units. Does not validate field values, recalculate the runtime player or
 * update the save storage on its own. */
void sub_0801DDD4(s32 arg0) {
    CpuSet(arg0, gUnk_030034E0 + SAVE_FIELD(0x10), 0x04000008);
}
/* [CopyLocalPlayerEffectiveAttributesToBuffer] Copies the local runtime player 32-byte effective attribute
 * block at player +0x38 to the caller buffer. Selects player using 020F4 and stride 0x14C; CpuSet uses eight
 * words. Does not fetch the save base block or recalculate attributes before copying them. */
void sub_0801DDF0(void *arg0) {
    CpuSet(gUnk_03003D18 + sub_080020F4() * PLAYER_SIZE, arg0, 0x04000008);
}
/* [CopyLocalPlayerDerivedStatsToBuffer] Copies the entire local runtime player 48-byte derived-parameter block
 * at player +0x58 to the supplied buffer. Selects player using 020F4 and stride 0x14C; CpuSet uses 24
 * halfwords. Performs no recalculation or field filtering before the transfer. */
void sub_0801DE18(void *arg0) {
    CpuSet(gUnk_03003D38 + sub_080020F4() * PLAYER_SIZE, arg0, 0x18);
}
/* [CopyLocalPlayerDerivedStatsFromBuffer] Copies 48 bytes from the supplied buffer into the local runtime
 * player derived-parameter block at +0x58. Selects player using 020F4 and stride 0x14C; CpuSet uses 24
 * halfwords. Does not validate individual values, clamp current energy/health against new maxima, recalculate
 * attributes or enqueue appearance synchronization. */
void sub_0801DE3C(void *arg0) {
    CpuSet(arg0, gUnk_03003D38 + sub_080020F4() * PLAYER_SIZE, 0x18);
}
/* [GetNormalizedCharacterClassIndex] Reads character save halfword+0xA and maps8 to6, returning other values
 * truncated tou8. Consumers5D210/5D278/5D2E0 use result to select class bit in equipment-permission mask,
 * anchoring class-index role. No particular numeric class names are assigned. */
u8 sub_0801DE60(void)
{
  u16 temp_r0;
  temp_r0 = *((u16 *) (((s8 *) gUnk_030034E0) + SAVE_FIELD(0xA)));
  if (temp_r0 != 8)
  {
    return (u8) temp_r0;
  }
  if (temp_r0)
  {
    return 6U;
  }
  else
  {
    return 6U;
  }
}
/* [CopyCharacterSkillTableToBuffer] Copies36 bytes from current character save+0x30 to caller buffer using
 * by-value nine-word structure. Stats calculator1BA74 receives this same block and indexed skill reader1E0AC
 * consumes its entries. */
void sub_0801DE78(void *arg0) {
    struct S36 { u32 w[9]; } *dst = arg0;
    struct S36 *src = (struct S36 *) ((u8 *) gUnk_030034E0 + SAVE_FIELD(0x30));
    *dst = *src;
}
/* [CopyCharacterSkillTableFromBuffer] Copies36 bytes from caller buffer to current character save+0x30;
 * inverse data transfer of1DE78. Does not recalculate derived stats or validate individual skill values. */
void sub_0801DE98(void *arg0) {
    struct S36 { u32 w[9]; } *src = arg0;
    struct S36 *dst = (struct S36 *) ((u8 *) gUnk_030034E0 + SAVE_FIELD(0x30));
    *dst = *src;
}
/* [GetEquippedItemAbilityId] Uses selected equipment slot at save offset 0x68 and item stride 16. */
u32 sub_0801DEB8(void)
{
    u8 *table = (u8 *)gUnk_030034E0;
    u8 *item = table + *(u16 *)(table + SAVE_FIELD(0x68)) * 0x10;
    u8 *resource;
    if (item[SAVE_FIELD(0x79)] == 0)
        resource = 0;
    else
        resource = (u8 *)sub_08007290(*(u16 *)(item + SAVE_FIELD(0x72)) | 0xB0000);
    if (ITEM_KIND(resource) == 9)
        return resource[ITEM_FIELD(0xA7)];
    return 0;
}
/* [RestoreLocalPlayerVitalState] Copies maximum health 0x62 to current health 0xC4. */
void sub_0801DF08(void) {
    u8 *p = (u8 *) &gUnk_03003CE0[sub_080020F4()];

    u16 v = *(u16 *) (p + PLAYER_FIELD(0x62));
    *(u16 *) (p + PLAYER_FIELD(0xC4)) = v;
    if (sub_0801DE60() == 1) {
        u16 w = *(u16 *) (p + PLAYER_FIELD(0x60));
        *(u16 *) (p + PLAYER_FIELD(0xC2)) = w;
    }
    *(u16 *) (p + PLAYER_FIELD(0x20)) = 0;
    *(u32 *) (p + PLAYER_FIELD(0x30)) = 0x40;
}
struct MonDF4C { u16 f0; u16 id; u8 pad[ENEMY_SIZE - 0x4]; };
extern struct MonDF4C *monstersDF4C asm("gUnk_030056F4");
/* [ScanActorIds] Searches five records using u32 loop index. */
void sub_0801DF4C(u32 id)
{
    struct MonDF4C *monster;
    u32 i;
    for (i = 0; i <= 4; i++) {
        monster = &monstersDF4C[i];
        if (monster->id == id)
            break;
    }
}
/* [GetCurrentCharacterSaveRecord] Returns global pointer030034E0 unchanged. Character-selection load/store
 * code and inventory/skill consumers anchor this as current character save record, not runtime Player
 * record03003CE0. */
s32 sub_0801DF80(void) {
    return gUnk_030034E0;
}
/* [IsLocalPlayerDefeatConditionMet] Queries the local player and returns 0 immediately if flags+0x30 has bit
 * 0x100000. Otherwise returns 1 if state+0x20 is 11, current HP+C4 is zero, the signed low-halfword result of
 * HP minus pending damage+0x88 is nonpositive, or flags has bit 0x2000. Returns0 on the remaining path. It
 * does not subtract damage, clear flags or transition the player state. */
s32 sub_0801DF8C(void) {
    u8 *p = (u8 *) &gUnk_03003CE0[sub_080020F4()];
    u32 flags = *(u32 *) (p + PLAYER_FIELD(0x30));
    s32 r4;

    if (!(flags & 0x100000)) {
        r4 = 0;
        if (*(u16 *) (p + PLAYER_FIELD(0x20)) == PLAYER_FIELD(0xB)) {
            r4 = 1;
        } else if (*(s16 *) (p + PLAYER_FIELD(0xC4)) == 0) {
            r4 = 1;
        } else if ((s16) (*(u16 *) (p + PLAYER_FIELD(0xC4)) - *(u16 *) (p + PLAYER_FIELD(0x88))) <= 0) {
            r4 = 1;
        } else if (flags & 0x2000) {
            r4 = 1;
        }
        return r4;
    }
    return 0;
}
/* [CopyClassStatTemplates] Copies two raw class-indexed ROM records to separate output buffers: 32 bytes from
 * 0848FA48 + index*32 and 48 bytes from 0849E580 + index*48. Uses inline word loads/stores and performs no
 * equipment/effect calculation. The index is unchecked and is not normalized from class 8 to 6 by this
 * function. */
void sub_0801DFE8(s32 arg0, void *arg1, void *arg2) {
    struct S32 { u32 w[8]; } *d1 = arg1;
    struct S48 { u32 w[12]; } *d2 = arg2;
    struct S32 *s1 = (struct S32 *) gUnk_0848FA48;
    struct S48 *s2;

    *d1 = s1[arg0];
    s2 = (struct S48 *) gUnk_0849E580;
    *d2 = s2[arg0];
}
/* [RecalculatePlayerStatsAndSyncAppearance] Preserves appearance/resource fields+0x64/+0x66, runs1BA74 with
 * current character skill table, clamps signed current health+0xC4 to maximum+0x62, then queues6617C and
 * updates equipment via5AD78 if either preserved appearance field changed. */
void sub_0801E024(void *arg0) {
    u16 temp_r7;
    u8 temp_r8;

    temp_r7 = M2C_FIELD(arg0, u16 *, SAVE_FIELD(0x64));
    temp_r8 = M2C_FIELD(arg0, u8 *, SAVE_FIELD(0x66));
    sub_0801BA74(arg0, 0, arg0 + SAVE_FIELD(0x38), arg0 + SAVE_FIELD(0x58), gUnk_030034E0 + SAVE_FIELD(0x30));
    if ((s32) M2C_FIELD(arg0, s16 *, SAVE_FIELD(0xC4)) > (s32) (s16) M2C_FIELD(arg0, u16 *, SAVE_FIELD(0x62))) {
        M2C_FIELD(arg0, s16 *, SAVE_FIELD(0xC4)) = (s16) M2C_FIELD(arg0, u16 *, SAVE_FIELD(0x62));
    }
    if ((temp_r7 != M2C_FIELD(arg0, u16 *, SAVE_FIELD(0x64))) || (temp_r8 != M2C_FIELD(arg0, u8 *, SAVE_FIELD(0x66)))) {
        sub_0806617C();
        sub_0805AD78(M2C_FIELD(gUnk_030034E0, u16 *, SAVE_FIELD(0x68)));
    }
}
/* [GetSavedPlayerPaletteIndex] Reads save-record halfword 0xC. */
u16 sub_0801E0A0(void) {
    return M2C_FIELD(gUnk_030034E0, u16 *, SAVE_FIELD(0xC));
}
/* [ReadEffectiveIndexedSkillLevel] Reads halfword at skill-table base+4+((u16)index)*4 and maps stored7 to8.
 * Numerous class-specific attack/defense calculations in1BA74 and1E378/1E3D8 consume it as skill level. No
 * general cap or monotonic mapping beyond7->8 is claimed. */
u16 sub_0801E0AC(s32 arg0, s32 arg1) {
    u16 var_r0;

    var_r0 = M2C_FIELD((arg0 + ((u32) (arg1 << 0x10) >> 0xE)), u16 *, 4);
    if (var_r0 == 7) {
        var_r0 = 8;
    }
    return var_r0;
}
/* [FillSixHalfwordStatValues] Stores same16-bit input into six consecutive halfwords. Nearby callers operate
 * on six-channel attribute/resistance values; no particular element order is inferred. */
void sub_0801E0BC(void *arg0, u16 arg1) {
    u16 temp_r1;

    temp_r1 = arg1;
    M2C_FIELD(arg0, u16 *, 0) = temp_r1;
    M2C_FIELD(arg0, u16 *, 2) = temp_r1;
    M2C_FIELD(arg0, u16 *, 4) = temp_r1;
    M2C_FIELD(arg0, u16 *, 6) = temp_r1;
    M2C_FIELD(arg0, u16 *, 8) = temp_r1;
    M2C_FIELD(arg0, u16 *, 0xA) = temp_r1;
}
/* [AddSixHalfwordStatValues] Adds six source halfwords independently into corresponding destination halfwords,
 * truncating each sum tou16. No saturation or overflow detection. */
void sub_0801E0D0(u16 *dst, const u16 *src)
{
    dst[0] = dst[0] + src[0];
    dst[1] = dst[1] + src[1];
    dst[2] = dst[2] + src[2];
    dst[3] = dst[3] + src[3];
    dst[4] = dst[4] + src[4];
    dst[5] = dst[5] + src[5];
}
/* [FindFreeInlineActorEffectRecord] Scans eight40-byte effect records embedded at actor+0x8C and returns first
 * whose signed counter is-1; null when full. Does not reserve or initialize result. */
void *sub_0801E104(u8 *arg0) {
    u8 *p = arg0 + 0x8c;
    u32 i = 0;

    do {
        if (*(s16 *) p != -1) {
            i++;
            p += 0x28;
        } else {
            return p;
        }
    } while (i <= 7);
    return 0;
}
/* [FindFreeOrMatchingInlineActorEffect] Scans same eight embedded records and returns first either
 * free(counter-1) OR matching type halfword+2 and key halfword+4. A free record earlier in array wins over a
 * later match. */
s32 sub_0801E12C(s32 arg0, s32 arg1, s32 arg2)
{
  u32 var_r1;
  void *var_r3;
  int new_var;
  var_r3 = arg0 + 0x8C;
  var_r1 = 0;
  new_var = -1;
  loop_1:
  if (((*((s16 *) (((s8 *) var_r3) + 0))) == new_var) || (((*((u16 *) (((s8 *) var_r3) + 4))) == arg1) && ((*((u16 *) (((s8 *) var_r3) + 2))) == arg2)))
  {
    return (s32) var_r3;
  }

  var_r1 += 1;
  var_r3 += 0x28;
  if (var_r1 > 7U)
  {
    return 0;
  }
  goto loop_1;
}
/* [FindFreeOrMatchingPlayerEffect] Scans eight40-byte records through player+0x34 pointer; accepts first
 * counter-1, or counter-2 with supplied key+4 and owner/player ID+0 matching record+2. No search priority for
 * existing match over earlier free slot. */
s32 sub_0801E164(void *arg0, s32 arg1)
{
  s16 temp_r0;
  u32 var_r1;
  void *var_r2;
  var_r2 = *((void **) (((s8 *) arg0) + PLAYER_FIELD(0x34)));
  var_r1 = 0;
 do { loop_1: temp_r0 = *((s16 *) (((s8 *) var_r2) + 0)); if ((temp_r0 == (-1)) || (((temp_r0 == (-2)) && ((*((u16 *) (((s8 *) var_r2) + 4))) == arg1)) && ((*((u16 *) (((s8 *) arg0) + 0))) == (*((u16 *) (((s8 *) var_r2) + 2)))))) { return (s32) var_r2; } var_r1 += 1; var_r2 += 0x28; if (var_r1 > 7U) { return 0; } } while (0);
  goto loop_1;
}
/* [FindPlayerStatusEffectByKey] Scans eight records through actor+0x34; requires counter not-1, supplied key
 * at+4 and status category100 at+2. Returns first match or null. */
void *sub_0801E1A4(u8 *arg0, s32 arg1) {
    u8 *p = *(u8 **) (arg0 + PLAYER_FIELD(0x34));
    u32 i = 0;

    do {
        if (*(s16 *) p != -1 && *(u16 *) (p + 4) == arg1 && *(u16 *) (p + 2) == 100) {
            return p;
        }
        i++;
        p += 0x28;
    } while (i <= 7);
    return 0;
}
/* [FindPlayerEffectByTypeAndKey] Scans eight records through actor+0x34 for counter not-1, supplied key+4 and
 * supplied type+2; returns first pointer or null. */
s32 sub_0801E1D8(void *arg0, s32 arg1, s32 arg2)
{
  u32 var_r1;
  int new_var;
  void *var_r3;
  var_r3 = *((void **) (((s8 *) arg0) + PLAYER_FIELD(0x34)));
  var_r1 = 0;
  new_var = -1;
  loop_1:
  if ((((*((s16 *) (((s8 *) var_r3) + 0))) != new_var) && ((*((u16 *) (((s8 *) var_r3) + 4))) == arg1)) && (arg2 == (*((u16 *) (((s8 *) var_r3) + 2)))))
  {
    return (s32) var_r3;
  }

  var_r1 += 1;
  var_r3 += 0x28;
  if (var_r1 > 7U)
  {
    return 0;
  }
  goto loop_1;
}
/* [FindInlineActorEffectByTypeAndKey] Scans eight records at actor+0x8C for counter not-1, supplied key+4 and
 * supplied type+2; returns first pointer or null. */
void *sub_0801E20C(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p = arg0 + 0x8c;
    u32 i = 0;

    do {
        if (*(s16 *) p != -1 && *(u16 *) (p + 4) == arg1 && arg2 == *(u16 *) (p + 2)) {
            return p;
        }
        i++;
        p += 0x28;
    } while (i <= 7);
    return 0;
}
