#include "global.h"
extern void sub_08057A5C();
extern void sub_080579D8();
extern void sub_080572A4();
extern void sub_08057170();
extern void sub_0802A228();
extern void sub_080169C8();
extern void sub_0800A03C();

extern u32 gUnk_03005CFC;
extern u32 gUnk_03005D00;
extern s32 gUnk_03005CF0;
void sub_08025890(void);
void sub_080263B4(void);
void sub_080226A4(void);
void sub_08021960(void);
void sub_08021AD8(void);
void sub_08021214(void);

extern void sub_08026858(void);

/* [StartActorEffect8Task] Scans32 mask bits for first clear effect control, writes callback sub_08020E08,
 * allocates0x400 stack, and on success sets controlword0x46, null destructor, registers caller argument plus
 * slot index and marks mask bit. Full mask or failed allocation silently skips startup; failure leaves
 * callback/stack fields modified. */
void sub_08021DC4(s32 arg0) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_08020E08;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, arg0, var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [StartSelectedActorEffect] Finds first clear bit in32-slot effect bitmap; writes callback and
 * allocates0x400. Failure or full bitmap returns. Success sets stack top, word0x46, destructor0, registers
 * packed(slot<<16)|actor and animation argument, then sets bit. */
void sub_08021E44(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_080210A8;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, (var_r5 << 0x10) | arg0, arg1);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [AdmitPackedPositionEffectTask] Finds the first free bit among32 shared effect slots, assigns
 * callback08021214, allocates0x400 bytes, and only on success initializes stack/control+8=0x46 and starts with
 * unsigned packed shifted coordinates plus slot-index/high-halfword argument. Sets occupancy bit after
 * startup; full pool or allocation failure returns without admission. */
void sub_08021EC8(u32 arg0, u32 arg1, s32 arg2) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        arg0 >>= 8;
        arg1 >>= 8;
        arg0 |= arg1 << 0x10;
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_08021214;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, arg0, (var_r5 << 0x10) | arg2);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [StartShortWorldSprite] Finds first clear bit in32-slot bitmap, allocates0x400 and returns if none/failure.
 * Packs signed input coordinates shifted8, installs short-effect callback with word0x46 and no destructor,
 * registers and sets bit. */
void sub_08021F58(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_080215E4;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, (arg0 >> 8) | ((arg1 >> 8) << 0x10), var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [TestFixedPointAxisAlignedBoxOverlap] Shifts signed position differences right by 8 before taking absolute
 * values, then compares them inclusively against half the summed width/height values. Touching edges overlap;
 * shifting before absolute value is part of the observed behavior. */
s32 sub_08021FE0(s32 *arg0, s32 *arg1, u16 *arg2, u16 *arg3) {
    s32 var_r2;
    s32 var_r3;

    s32 dx = arg0[0] - arg1[0];
    s32 dy = arg0[1] - arg1[1];
    var_r2 = dy >> 8;
    var_r3 = dx >> 8;
    if (var_r3 < 0) {
        var_r3 = -var_r3;
    }
    if (var_r3 <= ((s32)(arg2[0] + arg3[0]) >> 1)) {
        if (var_r2 < 0) {
            var_r2 = -var_r2;
        }
        if (var_r2 <= ((s32)(arg2[1] + arg3[1]) >> 1)) {
            return 1;
        }
    }
    return 0;
}
/* [QueueDirectPlayerDamage] ABI source-position pointer r0, supplied player pointer r1, amount low16 r2.
 * Computes ArcTan2 from signed truncated coordinate deltas but discards result; clears halfwords
 * playerCC,D0,CE, ADDS amount to pending player88 with halfword wrap and sets player state20=10. No owner,
 * state, invulnerability, amount scaling or authority checks in this helper. Original2204E angle
 * call;22058/5C/60 clears;22066..2206E add pending/setstate. Matched area-hit caller79458 source line3415
 * reaches it after player-active/state/flag checks, scene predicates and inclusive21FE0 overlap on one
 * alternate branch. */
void sub_08022028(u8 *arg0, u8 *arg1, u16 arg2) {
    ArcTan2((s16)((*(s32 *)(arg1 + PLAYER_FIELD(0x8C)) - *(s32 *)(arg0 + 0)) << 8 >> 16),
            (s16)((*(s32 *)(arg1 + PLAYER_FIELD(0x90)) - *(s32 *)(arg0 + 4)) << 8 >> 16));
    *(u16 *)(arg1 + PLAYER_FIELD(0xCC)) = 0;
    *(u16 *)(arg1 + PLAYER_FIELD(0xD0)) = 0;
    *(u16 *)(arg1 + PLAYER_FIELD(0xCE)) = 0;
    *(u16 *)(arg1 + PLAYER_FIELD(0x88)) += arg2;
    *(u16 *)(arg1 + PLAYER_FIELD(0x20)) = PLAYER_FIELD(0xA);
}
/* [StartWorldSprite14Task] Scans32 effect mask bits for first clear slot, allocates0x400 stack, installs
 * world-sprite14 callback, controlword0x46 and null destructor; packs arithmetic-shifted x/y into one
 * scheduler word and passes slot index, then marks active bit. No coordinate masking before OR packing. Full
 * pool or failed allocation skips registration. */
void sub_08022078(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_08020F74;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, (arg0 >> 8) | ((arg1 >> 8) << 0x10), var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [AdmitActorIndexedSpriteTask] Finds first free bit among32 shared effect slots, assigns callback0802133C and
 * allocates0x400 bytes; on success initializes stack/control+8=0x46 and starts with the signed input and slot
 * index, then sets occupancy bit. Full pool or allocation failure returns without startup. */
void sub_08022100(s32 arg0) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_0802133C;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, arg0, var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [StartActorAnimationEleven] Finds first clear bit in32-slot bitmap, allocates0x400 and returns if
 * none/failure. Installs actor-following callback with stack top, word0x46 and destructor0; forwards actor and
 * slot then sets bit. */
void sub_08022180(s32 arg0) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_08021490;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, arg0, var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [StartResistanceIncreaseIndicatorTask] Complete matching body and original read. Scans32-bit
 * occupancy03005CE4 for first free index0..31; task-pool base loaded from pointer03005CE0, stride28hex. Stores
 * callback before one400hex stack allocation; on NULL returns without calling00274 or setting occupancy, while
 * callback+0C and allocationfield+20 have already been written. Success sets top+3FC, priority70, finalizer0,
 * scheduler args((second<<16)|first,index), then ORs occupancy AFTER registration. Full/failed allocation
 * silently returns; no retry/wait, input masking, reservation-before-schedule or completion guarantee. Exact
 * callback217D8; second0 is not rejected. Allocation is NULL-checked, not unchecked. */
void sub_08022200(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_080217D8;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, (arg1 << 0x10) | arg0, var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [StartResistanceDecreaseIndicatorTask] Complete matching body and original read. Scans32-bit
 * occupancy03005CE4 for first free index0..31; task-pool base loaded from pointer03005CE0, stride28hex. Stores
 * callback before one400hex stack allocation; on NULL returns without calling00274 or setting occupancy, while
 * callback+0C and allocationfield+20 have already been written. Success sets top+3FC, priority70, finalizer0,
 * scheduler args((second<<16)|first,index), then ORs occupancy AFTER registration. Full/failed allocation
 * silently returns; no retry/wait, input masking, reservation-before-schedule or completion guarantee. Rejects
 * second argument0 before scan; exact callback21960, with no range check for nonzero values. */
void sub_08022284(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    if (arg1 != 0) {
        var_r5 = 0;
        flags = (volatile u32 *)&gUnk_03005CE4;
        asm volatile("movs %0, #1" : "=r"(firstMask));
        if (*flags & firstMask) {
            one = 1;
            do {
                var_r5 += 1;
                if (var_r5 > 0x1FU) break;
            } while (*flags & (one << var_r5));
        }
        if (var_r5 <= 0x1FU) {
            temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
            M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_08021960;
            temp_r0 = sub_08001494(0x400U);
            M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
            if (temp_r0 != NULL) {
                M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
                M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
                M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
                sub_08000274_(temp_r4, (arg1 << 0x10) | arg0, var_r5);
                gUnk_03005CE4 |= 1 << var_r5;
            }
        }
    }
}
/* [StartWorldAnimationFortyOne] Finds first clear bitmap slot, packs unsigned coordinates shifted8 and
 * normalizes third input toboolean. Allocates0x400; failure/full returns. Installs callback with word0x46,
 * destructor0, passes packed coordinates and(mode<<16)|slot, then sets bit. */
void sub_0802230C(u32 arg0, u32 arg1, s32 arg2) {
    s32 *temp_r4;
    u32 var_r5;
    u32 packed;
    void *temp_r0;
    u32 val0;
    register u32 val1 asm("ip");
    u32 val2;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    asm volatile("movs %0, r0\n\tmov %1, r1\n\tmovs %2, r2" : "=r"(val0), "=r"(val1), "=r"(val2));
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        packed = (val0 >> 8) | ((val1 >> 8) << 0x10);
        if (val2 != 0) val2 = 1;
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_08021AD8;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, packed, (val2 << 0x10) | var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [RollRelativeStatChance] Truncates (a + 10) * 125 / (a + b + 20) to a signed 16-bit threshold and returns
 * whether it is at least the low 16 bits of the RNG result modulo 100. No particular dodge or critical-stat
 * identity is inferred. */
u32 sub_080223A4(s16 a, s16 b) {
    s16 q = (a + 10) * 125 / (a + b + 20);
    u16 r = (u16)sub_080008C8() % 100;
    if (q >= r) {
        return 1;
    }
    return 0;
}
/* [AdmitSignedPositionMissTask] Finds first free bit among32 shared effect slots, assigns callback0802258C and
 * allocates0x400 bytes; on success initializes control/stack and starts with arithmetic-shifted signed x/y
 * packed into one word plus slot index, then marks occupancy. Full pool or allocation failure returns without
 * startup. */
void sub_080223F4(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_0802258C;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, (arg0 >> 8) | ((arg1 >> 8) << 0x10), var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [StartCriticalWorldSprite] Finds first clear bitmap slot, allocates0x400 and returns if none/failure. Packs
 * signed shifted coordinates, installs critical-effect callback with word0x46/no destructor, registers and
 * sets bitmap slot. */
void sub_0802247C(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_08020D40;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, (arg0 >> 8) | ((arg1 >> 8) << 0x10), var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
/* [StartWorldSprite1Task] Scans32 effect mask bits for first clear slot, allocates0x400 stack, installs
 * world-sprite1 callback, controlword0x46 and null destructor; packs arithmetic-shifted x/y into one scheduler
 * word and passes slot index, then marks active bit. No coordinate masking before OR packing. Full pool or
 * failed allocation skips registration. */
void sub_08022504(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    u32 var_r5;
    void *temp_r0;
    volatile u32 *flags;
    u32 one;
    u32 firstMask;
    var_r5 = 0;
    flags = (volatile u32 *)&gUnk_03005CE4;
    asm volatile("movs %0, #1" : "=r"(firstMask));
    if (*flags & firstMask) {
        one = 1;
        do {
            var_r5 += 1;
            if (var_r5 > 0x1FU) break;
        } while (*flags & (one << var_r5));
    }
    if (var_r5 <= 0x1FU) {
        temp_r4 = gUnk_03005CE0 + (var_r5 * 0x28);
        M2C_FIELD(temp_r4, M2C_UNK **, 0xC) = &sub_080216BC;
        temp_r0 = sub_08001494(0x400U);
        M2C_FIELD(temp_r4, void **, 0x20) = temp_r0;
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r4, void **, 0x10) = (void *)(temp_r0 + 0x3FC);
            M2C_FIELD(temp_r4, s32 *, 8) = 0x46;
            M2C_FIELD(temp_r4, s32 *, 0x24) = 0;
            sub_08000274_(temp_r4, (arg0 >> 8) | ((arg1 >> 8) << 0x10), var_r5);
            gUnk_03005CE4 |= 1 << var_r5;
        }
    }
}
extern u32 t22_bc08(s16, s16, s16 *, s16 *, u32, s32) asm("sub_0800BC08");
void t22_2258C(s32, s32) asm("sub_0802258C");
/* [AnimateRisingSprite31] Gets shared animation context, interprets packed argument low16 as signed x and
 * high16 as signed y, loops at most20 iterations unless scene-exit predicate becomes true. When display gates
 * clear, projects coordinates and draws context animation31; moves y upward0x80 fixed-point per iteration and
 * yields. Always clears supplied effect mask bit on exit; no allocation/context validation. */
void t22_2258C(s32 arg0, s32 arg1)
{
  s32 *new_var;
  s16 x;
  s16 y;
  void *ctx;
  s32 dy;
  u32 i;
  s32 z;
  ctx = sub_080653CC();
  if (1)
  {
    dy = 8;
    dy = (arg0 >> 16) << dy;
    i = 0;
    while ((sub_0800CB78() == 0) && ((i++) <= 19))
    {
      if ((sub_0800CC98() == 0) && (sub_0800CD8C() == 0))
      {
        z = sub_0800CCCC();
        if (z == 0)
        {
          t22_bc08((s16) (*(new_var = &arg0)), (s16) (dy >> 8), &x, &y, 16, z);
          sub_08065230(ctx, x, y, 31, z);
        }
      }
      dy -= 128;
      sub_080003F0();
    }

  }
  gUnk_03005CE4 &= ~(1 << arg1);
}
/* [AllocateSceneStateAndStartController] Allocates a 0x1E78-byte scene-state object and publishes it at
 * 03005CF4, then creates its embedded task control at state+0x1794. Registers callback 226A4, allocates an
 * 0x800-byte stack once, sets stack top allocation+0x7FC, task flags 0x46 and null destructor, clears scene
 * flags halfword+4 and active-object mask+0x54, and starts the task. Only these specific fields are
 * initialized here; the callback performs additional scene setup. Neither allocation is null-checked or
 * retried, and this function does not release a prior global state or wait for controller initialization. */
void sub_08022630(void) {
    u8 *p;
    u32 q;
    gUnk_03005CF4 = (s32)sub_08001494(0x1E78);
    p = (u8 *)gUnk_03005CF4;
    *(u32 *)(p + 0x17A0) = (u32)sub_080226A4;
    q = (u32)sub_08001494(0x800);
    p = (u8 *)gUnk_03005CF4;
    *(u32 *)(p + 0x17B4) = q;
    *(u32 *)(p + 0x17A4) = q + 0x7FC;
    *(u32 *)(p + 0x179C) = 0x46;
    *(u32 *)(p + 0x17B8) = 0;
    *(u16 *)(p + 4) = 0;
    *(u32 *)(p + 0x54) = 0;
    sub_08000274(p + 0x1794,
        0x1794);
}
struct T22Copy8 { u32 w[2]; };
struct T22Item226A4 { u32 f0,f4; u16 f8,fA,fC; u8 padE[18]; };
struct T22Save226A4 { u8 pad0[0xDA]; u16 fDA; u16 variants[10]; u8 padF0[0xCC]; u8 bytes[10]; u8 pad1C6[0x16]; struct T22Item226A4 items[16]; };
extern struct T22Save226A4 *t22_save226A4 asm("gUnk_03004210");
extern struct T22Item226A4 *t22_items226A4 asm("gUnk_03005D58");
struct T22Inv226A4 { u32 w[10]; };
struct T22Slot226A4 { u32 f0; u8 pad[108]; };
struct T22State226A4 { u16 f0; u16 f2; u16 f4; u8 pad6[2]; u16 f8; u8 padA[4]; u16 variantsE[10]; u16 variants22[10]; u16 f36; u32 f38; u8 pad3C[4]; u32 f40; u32 f44; u32 f48; u32 f4C; u32 f50; u32 f54; u8 pad58[20]; u32 f6C; u32 f70; u8 pad74[24]; u16 f8C; u16 f8E; u16 f90; u16 f92; u16 f94; u8 pad96[2]; u32 f98; u32 f9C; struct T22Copy8 fA0; u8 padA8[160]; u16 f148; u16 f14A; u8 pad14C[0xE0]; u8 bytes22C[10]; u8 pad236[0x216]; struct T22Inv226A4 inv[8]; u8 pad58C[0x190]; u16 * f71C; u8 pad720[0xC0]; struct T22Slot226A4 slots[15]; };

struct T22Copy32 { u32 w[8]; };
struct T22Copy40 { u32 w[10]; };
struct T22TaskRec { u32 a,b,c; };
extern struct T22State226A4 *t22_gs asm("gUnk_03005CF4");
struct T22Player226A4 { u8 pad0[PLAYER_FIELD(0x2C)]; u16 f2C,f2E; u8 pad30[PLAYER_FIELD(0x34) - (PLAYER_FIELD(0x2F) + 1)]; struct T22Inv226A4 *f34; u8 pad38[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x38)]; s32 f8C,f90; u8 pad94[PLAYER_FIELD(0xA4) - PLAYER_FIELD(0x94)]; struct T22Copy8 fA4; u8 padAC[PLAYER_FIELD(0xC2) - PLAYER_FIELD(0xAC)]; u16 fC2,fC4,fC6; u8 padC8[PLAYER_SIZE - PLAYER_FIELD(0xC8)]; };
extern struct T22Player226A4 t22_players[] asm("gUnk_03003CE0");
extern struct T22TaskRec t22_tasks[] asm("gUnk_03005700");
extern u16 t22_seq asm("gUnk_03005D5C");
extern u16 t22_tiles[] asm("gUnk_03003170");
extern void t22_23274(u32,s32,s32) asm("sub_08023274");
extern void t22_22E60(u32,s32) asm("sub_08022E60");
extern void t22_29A7C(s32,s32,s32) asm("sub_08029A7C");
extern void t22_29CEC(s32,s32,s32) asm("sub_08029CEC");
struct T22Rec226A4;
struct T22CB226A4 { s32 (*fn)(struct T22Rec226A4 *); u8 pad[0x20]; };
struct T22Rec226A4 { u16 id; u8 pad[0x22]; struct T22CB226A4 cb[1]; };
extern u16 t22_variant226A4(u16) asm("sub_0805A4A0");
/* [TaskInitializeSceneAndDispatchMapEvents] Initializes shared scene/actor/task state, synchronizes scene
 * startup, restores saved context or starts scene according to resume mode, restores item/variant state, then
 * loops active0x124-byte map event records until global scene stop. IDs1/7 dispatch variant-specific
 * callbacks; it also probes current player terrain and submits damage through29A7C/29CEC for hazardous tile
 * classes, yielding each loop. Name identifies observed controller role, not all callback semantics. */
#ifdef REGION_JP
void sub_080226A4(void)
{
  u16 x;
  u16 y;
  void *ctx;




    register s32 player asm("r9");
  u32 i;
  u32 off;
  u32 nv;
  s32 result;
  s32 px;
  s32 py;
  u16 mask;
  u32 n;
  struct T22Item226A4 *item;
  u8 *p;
  u8 *q;
  u8 *r;
  struct T22Player226A4 *pl;
  struct T22Rec226A4 *rec;
  s32 (*fn)(struct T22Rec226A4 *);
  ctx = sub_080653CC();
  player = sub_080020F4();
  t22_gs->f0 = 0;
  t22_gs->f2 = 0;
  t22_gs->f8 = 9;
  t22_gs->f38 = 0;
  t22_gs->f48 = 0;
  t22_gs->f4C = 0x100001;
  t22_gs->f36 = 0;
  t22_gs->f4 = 1;
  t22_gs->f44 = 0;
  t22_gs->f54 = 0;
  t22_gs->f6C = 0;
  gUnk_03005CF8 = 0;
  y = 0;
  x = 0;
  i = 0;
  do
  {
    t22_gs->slots[i].f0 = 0;
    i++;
  }
  while (i <= 14);
  {
    struct T22TaskRec *t;



 register u32 zero asm("r1");
    i = 0;
    zero = 0;
    t = t22_tasks;
    do
    {
      t->c = zero;
      t->b = zero;
      t->a = zero;
      t++;
      i++;
    }
    while (i <= 2);
  }
  while (sub_08067C18() == 0)
  {
    sub_080003F0();
  }

  while (sub_08067C08() == 0)
  {
    if (sub_0800CB9C() != 0)
    {
      sub_08065370(ctx, 33, (s32) (&x), (s32) (&y), 1);
      sub_08065230(ctx, 120, 100, 33, x);
    }
    sub_080003F0();
  }

  sub_08067BF8();
  if (sub_08002204() != 0)
  {
    sub_08066624();
  }
  sub_08057624(5);
  while (sub_08067C18() == 0)
  {
    sub_080003F0();
  }

  while (sub_08067C08() == 0)
  {
    sub_080003F0();
  }

  sub_08067BF8();
  if (sub_0800CB9C() != 0)
  {
    if (sub_08057AE8(7) != 0)
    {
      sub_08057A5C(21);
    }
    sub_0805C7B8(sub_08057AE8(21));
    i = 0;
    do
    {
      t22_save226A4->items[i].fA = 0;
      t22_save226A4->items[i].fC = 0;
      i++;
    }
    while (i <= 15);
  }
  else
  {
    memcpy(((u8 *) t22_gs) + 0x70, t22_save226A4, 0x51C);
  }
  t22_gs->f14A = t22_save226A4->fDA;
  switch (t22_gs->f70)
  {
    case 0:

    case 2:
      sub_08057170();
      sub_080572A4();
      if ((sub_0800CE30() != 0) && (sub_08057AE8(39) == 0))
    {
      sub_080579D8(39);
      sub_0805C7B8(0);
    }
      t22_23274(0, 4, 1);
      t22_gs->f36 = 0;
      sub_0800CCDC();
      t22_gs->f50 = sub_08057C0C();
      i = 0;
      do
    {
      t22_items226A4[i] = t22_save226A4->items[i];
      item = (struct T22Item226A4 *) ((i << 5) + ((u32) t22_items226A4));
      mask = item->f8 & 32;
      if (mask == 0)
      {
        item->fA = mask;
      }
      i++;
    }
    while (i <= 15);
    {



 register u16 *seqPtr asm("r4");
      u32 next;
      t22_seq = 1;
      i = 0;
      seqPtr = &t22_seq;
      do
      {
        t22_items226A4[i] = t22_save226A4->items[i];
        item = (struct T22Item226A4 *) ((i << 5) + ((u32) t22_items226A4));
        if (item->fA & 1)
        {
          n = item->fC;
          if (n > t22_seq)
          {
            *seqPtr = n;
          }
        }
        i++;
      }
      while (i <= 15);
      next = (*seqPtr) + 1;
      *seqPtr = next;
      next <<= 16;
      if (next > 0xFFFE0000U)
      {
        *seqPtr = 1;
      }
    }
      break;

    case 1:
      sub_08057170();
      sub_080572A4();
      t22_22E60(12, 1);
      if (sub_0800CE30() != 0)
    {
      if (sub_08057AE8(39) == 0)
      {
        sub_080579D8(39);
        sub_0805C7B8(0);
      }
    }
    else
    {
      sub_0805C7B8(0);
    }
      t22_gs->f36 = 1;
      t22_gs->f70 = 0;
      t22_gs->f50 = sub_08057C0C();
      t22_gs->f8E = 0xFFFF;
      break;

    case 3:
    {
      s32 selected;
      t22_23274(0, 4, 1);
      t22_gs->f36 = 0;
asm("" : : "r"(t22_players));
      selected = player;
      t22_players[selected].fA4 = t22_gs->fA0;
      pl = &t22_players[selected];
      pl->f2E = t22_gs->f8C;
      pl->f2C = t22_gs->f8E;
      pl->fC4 = t22_gs->f90;
      pl->fC2 = t22_gs->f92;
      pl->fC6 = t22_gs->f94;
      i = 0;
      do
      {
        t22_players[selected].f34[i] = t22_gs->inv[i];
        i++;
      }
      while (i <= 7);
      {



 register u16 *seqPtr asm("r4");
        u32 next;
        t22_seq = 1;
        i = 0;
        {



 register struct T22Save226A4 **cache asm("r0")=&t22_save226A4;
asm("" : : "r"(cache));
          {



 register struct T22Save226A4 **c2 asm("ip")=cache;
asm("" : : "r"(c2));
          }
        }
        seqPtr = &t22_seq;
        do
        {
          t22_items226A4[i] = t22_save226A4->items[i];
          item = (struct T22Item226A4 *) ((i << 5) + ((u32) t22_items226A4));
          if (item->fA & 1)
          {
            n = item->fC;
            if (n > t22_seq)
            {
              *seqPtr = n;
            }
          }
          i++;
        }
        while (i <= 15);
        next = (*seqPtr) + 1;
        *seqPtr = next;
        next <<= 16;
        if (next > 0xFFFE0000U)
        {
          *seqPtr = 1;
        }
      }
      i = 0;
      do
      {
        t22_gs->variants22[i] = t22_save226A4->variants[i];
        i++;
      }
      while (i <= 9);
      gUnk_03003478 = t22_gs->f9C;
      t22_gs->f4 = 1 | t22_gs->f148;
      t22_gs->f38 = t22_gs->f98;
      t22_gs->f50 = sub_08057C0C();
      sub_0800CDE4();
      sub_0800CE54();
      if (sub_08057314() != 0)
      {
        sub_080267DC();
        sub_0800CEFC();
      }
      else
      {
        sub_080657C4(player, 1);
      }
      sub_0800CCCC();
      break;
    }

    case 4:
      sub_0802A228(t22_gs->f8C, t22_gs->f8E);
      gUnk_03003478 = t22_gs->f9C;
    {



 register u16 *seqPtr asm("r4");
      u32 next;
      t22_seq = 1;
      i = 0;
      do
      {
        t22_items226A4[i] = t22_save226A4->items[i];
        item = (struct T22Item226A4 *) ((i << 5) + ((u32) t22_items226A4));
        mask = item->fA & 1;
        seqPtr = &t22_seq;
        if (mask)
        {
          n = item->fC;
          {
            u32 read = *seqPtr;
asm("" : "+r"(read));
            if (n > read)
            {
              *seqPtr = n;
            }
          }
        }
        i++;
      }
      while (i <= 15);
      next = (*seqPtr) + 1;
      *seqPtr = next;
      next <<= 16;
      if (next > 0xFFFE0000U)
      {
        *seqPtr = 1;
      }
    }
      i = 0;
      do
    {
      t22_gs->variants22[i] = t22_save226A4->variants[i];
      i++;
    }
    while (i <= 9);
      i = 0;
      do
    {
      t22_gs->bytes22C[i] = t22_save226A4->bytes[i];
      i++;
    }
    while (i <= 9);
      break;

  }

  while (sub_0800CB78() == 0)
  {
    rec = (struct T22Rec226A4 *) t22_gs->f71C;
    while (rec->id != 0)
    {
      switch (rec->id)
      {
        case 2:
          break;

        case 7:

        case 1:
          if (sub_0800CCCC() == 0)
        {
          fn = rec->cb[t22_variant226A4(rec->id)].fn;
          result = fn(rec);
        }
        else
        {
          fn = rec->cb[t22_gs->f36].fn;
          if ((sub_08056E90() != 0) && (t22_gs->f40 != 0x92BC))
          {
            sub_080277E0(rec);
          }
          else
          {
            result = fn(rec);
          }
          if (result != 0)
          {
            sub_080570DC(0);
          }
        }
          break;

      }

      {
        u32 step = 0x124;
        rec = (struct T22Rec226A4 *) (((u8 *) rec) + step);
asm("" : "+r"(step));
      }
    }

    if ((sub_0800BA6C() != 0) && (!((sub_0800CDC0() != 0) && (gUnk_030056FC == 0))))
    {
      s32 current = player;
      px = t22_players[current].f8C;
      py = t22_players[current].f90;
      switch (((u8) sub_0800BCA0(px, py, sub_0800CCCC())) - 2U)
      {
        case 0:
          if (sub_08000440(0x514C8) != 0)
        {
          sub_0800A03C();
        }
          if ((t22_tiles[0x50] == 2) && (t22_tiles[0x54] == 0))
        {
          t22_29A7C(0, 60, 0);
        }
          break;

        case 1:
          if (sub_08000440(0x514C8) != 0)
        {
          sub_0800A03C();
        }
          if ((t22_tiles[0x50] == 2) && (t22_tiles[0x54] == 0))
        {
          t22_29A7C(6, 45, 0);
        }
          break;

        case 2:
          if (sub_08000440(0x514C8) != 0)
        {
          sub_0800A03C();
        }
          if (((t22_tiles[0x50] == 0) || (t22_tiles[0x50] == 2)) && (t22_tiles[0x54] == 0))
        {
          t22_29CEC(1, 10, 0);
        }
          break;

        case 3:
          if (sub_08000440(0x514C8) != 0)
        {
          sub_0800A03C();
        }
          if ((t22_tiles[0x50] == 0) && (t22_tiles[0x54] == 0))
        {
          t22_29CEC(1, 8, 0);
        }
          break;

        case 4:
          if (sub_08000440(0x514C8) != 0)
        {
          sub_0800A03C();
        }
          if ((t22_tiles[0x50] == 2) && (t22_tiles[0x54] == 0))
        {
          t22_29CEC(1, 6, 0);
        }
          break;

      }

    }
    sub_080003F0();
  }

}
#else
void sub_080226A4(void) {
    u16 x,y;
    void *ctx;
    register s32 player asm(JP_ALT("sl", "r9"));
    u32 i, off, nv;
    s32 result;
    s32 px,py;
    u16 mask; u32 n;
    struct T22Item226A4 *item;
    u8 *p,*q,*r;
    struct T22Player226A4 *pl;
    struct T22Rec226A4 *rec;
    s32 (*fn)(struct T22Rec226A4 *);
    ctx=sub_080653CC();
    player=sub_080020F4();
    
    t22_gs->f0=0;
    t22_gs->f2=0;
    t22_gs->f8=9;
    t22_gs->f38=0;
    t22_gs->f48=0;
    t22_gs->f4C=0x100001;
    t22_gs->f36=0;
    t22_gs->f4=1;
    t22_gs->f44=0;
    t22_gs->f54=0;
    t22_gs->f6C=0;
    gUnk_03005CF8=0;
    y=0;
    x=0;
    i=0;
    do { t22_gs->slots[i].f0=0; i++; } while(i<=14);
    { struct T22TaskRec *t; register u32 zero asm("r1");
    i=0; zero=0;  t=t22_tasks;
    do { t->c=zero; t->b=zero; t->a=zero; t++; i++; } while(i<=2); }
    while(sub_08067C18()==0) sub_080003F0();
    while(sub_08067C08()==0) {
        if(sub_0800CB9C()!=0) {
            sub_08065370(ctx,33,(s32)&x,(s32)&y,1);
            sub_08065230(ctx,120,100,33,x);
        }
        sub_080003F0();
    }
    sub_08067BF8();
    if(sub_08002204()!=0) sub_08066624();
    sub_08057624(5);
    while(sub_08067C18()==0) sub_080003F0();
    while(sub_08067C08()==0) sub_080003F0();
    sub_08067BF8();
    if(sub_0800CB9C()!=0) {
        if(sub_08057AE8(7)!=0) sub_08057A5C(21);
        sub_0805C7B8(sub_08057AE8(21));
        i=0;
        do { t22_save226A4->items[i].fA=0; t22_save226A4->items[i].fC=0; i++; } while(i<=15);
    } else memcpy(((u8 *)t22_gs)+0x70,t22_save226A4,0x51C);
    t22_gs->f14A=t22_save226A4->fDA;
    switch(t22_gs->f70) {
    case 0: case 2:
        sub_08057170(); sub_080572A4();
        if(sub_0800CE30()!=0 && sub_08057AE8(39)==0) { sub_080579D8(39); sub_0805C7B8(0); }
        t22_23274(0,4,1);
        t22_gs->f36=0;
        sub_0800CCDC();
        t22_gs->f50=sub_08057C0C();
        i=0;
        do {
            t22_items226A4[i]=t22_save226A4->items[i];
            item=(struct T22Item226A4 *)((i<<5)+(u32)t22_items226A4);
            mask=item->f8&32;
            if(mask==0) item->fA=mask;
            i++;
        } while(i<=15);
        { register u16 *seqPtr asm("r4"); u32 next;
        t22_seq=1; i=0; seqPtr=&t22_seq; 
        do {
            t22_items226A4[i]=t22_save226A4->items[i];
            item=(struct T22Item226A4 *)((i<<5)+(u32)t22_items226A4);
            if(item->fA&1) { n=item->fC;  if(n>t22_seq) *seqPtr=n; }
            i++;
        } while(i<=15);

        next=*seqPtr+1; *seqPtr=next; next<<=16; 
        if(next>0xFFFE0000U) *seqPtr=1;
        }
        break;
    case 1:
        sub_08057170(); sub_080572A4(); t22_22E60(12,1);
        if(sub_0800CE30()!=0) { if(sub_08057AE8(39)==0) { sub_080579D8(39); sub_0805C7B8(0); } }
        else sub_0805C7B8(0);
        t22_gs->f36=1;
        t22_gs->f70=0;
        t22_gs->f50=sub_08057C0C();
        t22_gs->f8E=0xFFFF;
        break;
    case 3: {
        s32 selected;
        t22_23274(0,4,1);
        t22_gs->f36=0;
        asm("" : : "r"(t22_players));
        selected=player;
#if defined(REGION_USA) || defined(REGION_JP)
        t22_players[selected].fA4=t22_gs->fA0;
        pl=&t22_players[selected];
#else
        pl=&t22_players[selected];
        pl->fA4=t22_gs->fA0;
#endif
        pl->f2E=t22_gs->f8C;
        pl->f2C=t22_gs->f8E;
        pl->fC4=t22_gs->f90;
        pl->fC2=t22_gs->f92;
        pl->fC6=t22_gs->f94;
        i=0;
        do { t22_players[selected].f34[i]=t22_gs->inv[i]; i++; } while(i<=7);
        { register u16 *seqPtr asm("r4"); u32 next;
#if defined(REGION_USA) || defined(REGION_JP)
        t22_seq=1; i=0; { register struct T22Save226A4 **cache asm(JP_ALT("r5", "r0"))=&t22_save226A4; asm("" : : "r"(cache)); { register struct T22Save226A4 **c2 asm("ip")=cache; asm("" : : "r"(c2)); } } seqPtr=&t22_seq;
#else
        t22_seq=1; i=0; { register struct T22Save226A4 **savedAddr asm("r7")=&t22_save226A4;  { register struct T22Save226A4 **cache asm("ip")=&t22_save226A4; asm("" : : "r"(cache)); } } seqPtr=&t22_seq; 
#endif
        do {
            t22_items226A4[i]=t22_save226A4->items[i];
            item=(struct T22Item226A4 *)((i<<5)+(u32)t22_items226A4);
            if(item->fA&1) { n=item->fC;  if(n>t22_seq) *seqPtr=n; }
            i++;
        } while(i<=15);

        next=*seqPtr+1; *seqPtr=next; next<<=16; 
        if(next>0xFFFE0000U) *seqPtr=1;
        }
        i=0;
        do { t22_gs->variants22[i]=t22_save226A4->variants[i]; i++; } while(i<=9);
        gUnk_03003478=t22_gs->f9C;
        t22_gs->f4=1|t22_gs->f148;
        t22_gs->f38=t22_gs->f98;
        t22_gs->f50=sub_08057C0C();
        sub_0800CDE4(); sub_0800CE54();
        if(sub_08057314()!=0) { sub_080267DC(); sub_0800CEFC(); } else sub_080657C4(player,1);
        sub_0800CCCC();
        break;
    }
    case 4:
        sub_0802A228(t22_gs->f8C,t22_gs->f8E);
        gUnk_03003478=t22_gs->f9C;
        { register u16 *seqPtr asm("r4"); u32 next;
        t22_seq=1; i=0;
        do {
            t22_items226A4[i]=t22_save226A4->items[i];
            item=(struct T22Item226A4 *)((i<<5)+(u32)t22_items226A4);
            mask=item->fA&1; seqPtr=&t22_seq; 
            if(mask) { n=item->fC;  { u32 read=*seqPtr; asm("" : "+r"(read)); if(n>read) *seqPtr=n; } }
            i++;
        } while(i<=15);

        next=*seqPtr+1; *seqPtr=next; next<<=16; 
        if(next>0xFFFE0000U) *seqPtr=1;
        }
        i=0;
        do { t22_gs->variants22[i]=t22_save226A4->variants[i]; i++; } while(i<=9);
        i=0;
        do { t22_gs->bytes22C[i]=t22_save226A4->bytes[i]; i++; } while(i<=9);
        break;
    }
    while(sub_0800CB78()==0) {
        rec=(struct T22Rec226A4 *)t22_gs->f71C;
        while(rec->id!=0) {
            switch(rec->id) {
            case 2: break;
            case 7: case 1:
                if(sub_0800CCCC()==0) {
                    fn=rec->cb[t22_variant226A4(rec->id)].fn;
                    result=fn(rec);
                } else {
                    fn=rec->cb[t22_gs->f36].fn;
                    if(sub_08056E90()!=0 && t22_gs->f40!=0x92BC) sub_080277E0(rec);
                    else result=fn(rec);
#ifdef REGION_JP
                    if(result!=0) sub_080570DC(0);
#else
                    { register s32 test asm("r7")=result;  if(test!=0) sub_080570DC(0); }
#endif
                }
                break;
            }
            { u32 step=0x124; asm("" : "+r"(step)); rec=(struct T22Rec226A4 *)((u8 *)rec+step); }
        }
        if(sub_0800BA6C()!=0 && !(sub_0800CDC0()!=0 && gUnk_030056FC==0)) {
            s32 current=player;
            px=t22_players[current].f8C;
            py=t22_players[current].f90;
            switch((u8)sub_0800BCA0(px,py,sub_0800CCCC())-2U) {
            case 0:
                if(sub_08000440(0x514C8)!=0) sub_0800A03C();
                if(t22_tiles[0x50]==2 && t22_tiles[0x54]==0) t22_29A7C(0,60,0);
                break;
            case 1:
                if(sub_08000440(0x514C8)!=0) sub_0800A03C();
                if(t22_tiles[0x50]==2 && t22_tiles[0x54]==0) t22_29A7C(6,45,0);
                break;
            case 2:
                if(sub_08000440(0x514C8)!=0) sub_0800A03C();
                if((t22_tiles[0x50]==0 || t22_tiles[0x50]==2) && t22_tiles[0x54]==0) t22_29CEC(1,10,0);
                break;
            case 3:
                if(sub_08000440(0x514C8)!=0) sub_0800A03C();
                if(t22_tiles[0x50]==0 && t22_tiles[0x54]==0) t22_29CEC(1,8,0);
                break;
            case 4:
                if(sub_08000440(0x514C8)!=0) sub_0800A03C();
                if(t22_tiles[0x50]==2 && t22_tiles[0x54]==0) t22_29CEC(1,6,0);
                break;
            }
        }
        sub_080003F0();
    }
}
#endif


struct T22S22E60 { u16 f0,f2; u8 pad4[4]; u16 f8; u8 padA[4]; u16 fE[10]; u16 f22[10]; u16 f36; u8 pad38[8]; s32 f40; u8 pad44[0x6D8]; void *f71C; };
struct T22R22E60 { u16 id, count; u8 pad[0x120]; };
extern struct T22S22E60 *t22_state22E60 asm("gUnk_03005CF4");
extern void *t22_gUnk_084F0AC0[] asm("gUnk_084F0AC0");
extern void *t22_gUnk_084F26E4[] asm("gUnk_084F26E4");
extern void *t22_gUnk_084F4818[] asm("gUnk_084F4818");
extern void *t22_gUnk_084F794C[] asm("gUnk_084F794C");
extern void *t22_gUnk_084FA298[] asm("gUnk_084FA298");
extern void *t22_gUnk_084FD06C[] asm("gUnk_084FD06C");
extern void *t22_gUnk_0850008C[] asm("gUnk_0850008C");
extern void *t22_gUnk_085028BC[] asm("gUnk_085028BC");
extern void *t22_gUnk_085060D4[] asm("gUnk_085060D4");
extern void *t22_gUnk_08508B54[] asm("gUnk_08508B54");
extern void *t22_gUnk_0850C6E8[] asm("gUnk_0850C6E8");
extern void *t22_gUnk_0850D4EC[] asm("gUnk_0850D4EC");
extern void *t22_gUnk_0850DE28[] asm("gUnk_0850DE28");
extern void *t22_gUnk_0850EAC4[] asm("gUnk_0850EAC4");
extern void *t22_gUnk_0850ED20[] asm("gUnk_0850ED20");
extern void *t22_gUnk_0850F894[] asm("gUnk_0850F894");
extern void *t22_gUnk_08510530[] asm("gUnk_08510530");
extern void *t22_gUnk_08511538[] asm("gUnk_08511538");
extern void *t22_gUnk_08512670[] asm("gUnk_08512670");
extern void *t22_gUnk_08513680[] asm("gUnk_08513680");
extern void *t22_gUnk_08514FAC[] asm("gUnk_08514FAC");
extern void *t22_gUnk_08515FCC[] asm("gUnk_08515FCC");
extern void *t22_gUnk_08517220[] asm("gUnk_08517220");
extern void *t22_gUnk_0851810C[] asm("gUnk_0851810C");
void t22_22E60(u32,s32) asm("sub_08022E60");
/* [InitializeSceneVariantSelection] With nonzero reset argument stores scene id, clears current map index and
 * ten route entries, and selects first scene record from literal tables for ids0..23. Authority initializes
 * sequence/route selection, randomizes at most ten nonzero-id record variants and, when linked, waits on
 * enqueue/drain/barrier gates. Non-authority linked nonzero-scene paths wait the barrier; scene0 and unlinked
 * paths return early. Counts/divisors/table domains remain unchecked. */
void t22_22E60(u32 in0,s32 arg2) {
    u32 arg0=in0;
    u32 i;
    u32 rnd;
    u32 off;
    struct T22R22E60 *r;
    u16 *base;
    u16 *p;
    register void **dst asm("r0");
    void **table;
    
    if(arg2 != 0) {
        t22_state22E60->f0=arg0;
        t22_state22E60->f40=0;
        i=0;
        do {
            t22_state22E60->fE[i]=0;
            i++;
        } while(i<=9);
        switch(arg0) {
        case 0:
            sub_0800CCDC();
            t22_state22E60->f71C=t22_gUnk_084F0AC0[0];
            t22_state22E60->f2=0;
            t22_state22E60->f36=0;
            break;
        case 1:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F26E4;
            goto set;
        case 2:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F4818;
            goto set;
        case 3:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F794C;
            goto set;
        case 4:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084FA298;
            goto set;
        case 5:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084FD06C;
            goto set;
        case 6:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850008C;
            goto set;
        case 7:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_085028BC;
            goto set;
        case 8:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_085060D4;
            goto set;
        case 9:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08508B54;
            goto set;
        case 10:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850C6E8;
            goto set;
        case 11:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850D4EC;
            goto set;
        case 12:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850DE28;
            goto set;
        case 13:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850EAC4;
            goto set;
        case 14:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850ED20;
            goto set;
        case 15:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850F894;
            goto set;
        case 16:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08510530;
            goto set;
        case 17:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08511538;
            goto set;
        case 18:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08512670;
            goto set;
        case 19:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08513680;
            goto set;
        case 20:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08514FAC;
            goto set;
        case 21:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08515FCC;
            goto set;
        case 22:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08517220;
            goto set;
        case 23:
            sub_0800CCEC();
            dst=(void **)t22_state22E60;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0851810C;
            goto set;
        set:
            
            *dst=table[0];
            break;
        }
    }
    if(sub_08002204()!=0) {
        t22_state22E60->f8=9;
        r=t22_state22E60->f71C;
        t22_state22E60->f22[0]=1;
        if(arg0==0) return;
        i=0;
again:
        if(r->id!=0) {
            rnd=sub_080008C8();
            base=(u16 *)t22_state22E60;
            off=r->id*2;
            
            base+=17;
            *(u16 *)((u8 *)base+off)=(u16)rnd % r->count;
            p=&base[r->id];
            (*p)++;
            i++;
            r++;
            asm("" : : "r"(r));
            if(i<=9) goto again;
        }
        if(sub_0800CB9C()==0) return;
        while(sub_08065FE8()==0) sub_080003F0();
        while(sub_08067C18()==0) sub_080003F0();
        while(sub_08067C08()==0) sub_080003F0();
        sub_08067BF8();
        return;
    }
    if(arg0==0 || sub_0800CB9C()==0) return;
    while(sub_08067C18()==0) sub_080003F0();
    while(sub_08067C08()==0) sub_080003F0();
    sub_08067BF8();
}
struct T22S23274 { u16 f0,f2; u8 pad4[4]; u16 f8; u8 padA[4]; u16 fE[10]; u16 f22[10]; u16 f36; u8 pad38[8]; s32 f40; u8 pad44[0x6D8]; void *f71C; };
struct T22R23274 { u16 id, count; u8 pad[0x120]; };
extern struct T22S23274 *t22_state23274 asm("gUnk_03005CF4");
extern void *t22_gUnk_084F0AC0[] asm("gUnk_084F0AC0");
extern void *t22_gUnk_084F26E4[] asm("gUnk_084F26E4");
extern void *t22_gUnk_084F4818[] asm("gUnk_084F4818");
extern void *t22_gUnk_084F794C[] asm("gUnk_084F794C");
extern void *t22_gUnk_084FA298[] asm("gUnk_084FA298");
extern void *t22_gUnk_084FD06C[] asm("gUnk_084FD06C");
extern void *t22_gUnk_0850008C[] asm("gUnk_0850008C");
extern void *t22_gUnk_085028BC[] asm("gUnk_085028BC");
extern void *t22_gUnk_085060D4[] asm("gUnk_085060D4");
extern void *t22_gUnk_08508B54[] asm("gUnk_08508B54");
extern void *t22_gUnk_0850C6E8[] asm("gUnk_0850C6E8");
extern void *t22_gUnk_0850D4EC[] asm("gUnk_0850D4EC");
extern void *t22_gUnk_0850DE28[] asm("gUnk_0850DE28");
extern void *t22_gUnk_0850EAC4[] asm("gUnk_0850EAC4");
extern void *t22_gUnk_0850ED20[] asm("gUnk_0850ED20");
extern void *t22_gUnk_0850F894[] asm("gUnk_0850F894");
extern void *t22_gUnk_08510530[] asm("gUnk_08510530");
extern void *t22_gUnk_08511538[] asm("gUnk_08511538");
extern void *t22_gUnk_08512670[] asm("gUnk_08512670");
extern void *t22_gUnk_08513680[] asm("gUnk_08513680");
extern void *t22_gUnk_08514FAC[] asm("gUnk_08514FAC");
extern void *t22_gUnk_08515FCC[] asm("gUnk_08515FCC");
extern void *t22_gUnk_08517220[] asm("gUnk_08517220");
extern void *t22_gUnk_0851810C[] asm("gUnk_0851810C");
void t22_23274(u32,s32,s32) asm("sub_08023274");
/* [PrepareIndexedResourceVariants] When reset input is nonzero stores category/index, clears two ten-entry
 * halfword arrays and selects resource table by category0..23, with category0 using a separate scene flag.
 * Host seeds up to ten id/count variant entries from RNG, then waits for variant transmission and startup
 * handshake; nonhost only waits handshake. No input bounds/count-zero validation. */
void t22_23274(u32 in0,s32 in1,s32 arg2) {
    register u32 arg0 asm("r5")=in0;
    register s32 arg1 asm("r4")=in1;
    u32 i;
    u32 rnd;
    u32 off;
    struct T22R23274 *r;
    u16 *base;
    u16 *p;
    void **dst;
    void **table;
    
    if(arg2 != 0) {
        t22_state23274->f0=arg0;
        t22_state23274->f40=arg1;
        i=0;
        do {
            t22_state23274->f22[i]=0;
            t22_state23274->fE[i]=0;
            i++;
        } while(i<=9);
        switch(arg0) {
        case 0:
            sub_0800CCDC();
            t22_state23274->f71C=t22_gUnk_084F0AC0[arg1];
            t22_state23274->f36=0;
            t22_state23274->f2=arg1;
            break;
        case 1:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F26E4;
            goto set;
        case 2:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F4818;
            goto set;
        case 3:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F794C;
            goto set;
        case 4:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084FA298;
            goto set;
        case 5:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084FD06C;
            goto set;
        case 6:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850008C;
            goto set;
        case 7:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_085028BC;
            goto set;
        case 8:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_085060D4;
            goto set;
        case 9:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08508B54;
            goto set;
        case 10:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850C6E8;
            goto set;
        case 11:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850D4EC;
            goto set;
        case 12:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850DE28;
            goto set;
        case 13:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850EAC4;
            goto set;
        case 14:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850ED20;
            goto set;
        case 15:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850F894;
            goto set;
        case 16:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08510530;
            goto set;
        case 17:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08511538;
            goto set;
        case 18:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08512670;
            goto set;
        case 19:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08513680;
            goto set;
        case 20:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08514FAC;
            goto set;
        case 21:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08515FCC;
            goto set;
        case 22:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08517220;
            goto set;
        case 23:
            sub_0800CCEC();
            dst=(void **)t22_state23274;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0851810C;
            goto set;
        set:
            
            *dst=table[arg1];
            break;
        }
    }
    asm("" : : "r"(arg0), "r"(arg1));
    if(sub_08002204()!=0) {
        t22_state23274->f8=9;
        r=t22_state23274->f71C;
        t22_state23274->f22[0]=1;
        i=0;
again:
        if(r->id!=0) {
            rnd=sub_080008C8();
            base=(u16 *)t22_state23274;
            off=r->id*2;
            
            base+=17;
            *(u16 *)((u8 *)base+off)=(u16)rnd % r->count;
            p=&base[r->id];
            (*p)++;
            i++;
            r++;
            asm("" : : "r"(r));
            if(i<=9) goto again;
        }
        while(sub_08065FE8()==0) sub_080003F0();
        while(sub_08067C18()==0) sub_080003F0();
        while(sub_08067C08()==0) sub_080003F0();
        sub_08067BF8();
        return;
    }
    while(sub_08067C18()==0) sub_080003F0();
    while(sub_08067C08()==0) sub_080003F0();
    sub_08067BF8();
}
struct T22S23684 { u16 f0,f2; u8 pad4[4]; u16 f8; u8 padA[4]; u16 fE[10]; u16 f22[10]; u16 f36; u8 pad38[8]; s32 f40; u8 pad44[0x6D8]; void *f71C; };
struct T22R23684 { u16 id, count; u8 pad[0x120]; };
extern struct T22S23684 *t22_state23684 asm("gUnk_03005CF4");
extern void *t22_gUnk_084F0AC0[] asm("gUnk_084F0AC0");
extern void *t22_gUnk_084F26E4[] asm("gUnk_084F26E4");
extern void *t22_gUnk_084F4818[] asm("gUnk_084F4818");
extern void *t22_gUnk_084F794C[] asm("gUnk_084F794C");
extern void *t22_gUnk_084FA298[] asm("gUnk_084FA298");
extern void *t22_gUnk_084FD06C[] asm("gUnk_084FD06C");
extern void *t22_gUnk_0850008C[] asm("gUnk_0850008C");
extern void *t22_gUnk_085028BC[] asm("gUnk_085028BC");
extern void *t22_gUnk_085060D4[] asm("gUnk_085060D4");
extern void *t22_gUnk_08508B54[] asm("gUnk_08508B54");
extern void *t22_gUnk_0850C6E8[] asm("gUnk_0850C6E8");
extern void *t22_gUnk_0850D4EC[] asm("gUnk_0850D4EC");
extern void *t22_gUnk_0850DE28[] asm("gUnk_0850DE28");
extern void *t22_gUnk_0850EAC4[] asm("gUnk_0850EAC4");
extern void *t22_gUnk_0850ED20[] asm("gUnk_0850ED20");
extern void *t22_gUnk_0850F894[] asm("gUnk_0850F894");
extern void *t22_gUnk_08510530[] asm("gUnk_08510530");
extern void *t22_gUnk_08511538[] asm("gUnk_08511538");
extern void *t22_gUnk_08512670[] asm("gUnk_08512670");
extern void *t22_gUnk_08513680[] asm("gUnk_08513680");
extern void *t22_gUnk_08514FAC[] asm("gUnk_08514FAC");
extern void *t22_gUnk_08515FCC[] asm("gUnk_08515FCC");
extern void *t22_gUnk_08517220[] asm("gUnk_08517220");
extern void *t22_gUnk_0851810C[] asm("gUnk_0851810C");
void t22_23684(u32,s32,s32) asm("sub_08023684");
/* [SelectSceneMapLayoutAndWaitForLinkBarrier] ABI map r0,area r1,reinitialize r2. When reinitialize!=0 writes
 * map0/area40, clears ten selections22 and countersE, chooses active layout table71C for map0..23 (area
 * unchecked; map>23 retains old pointer after writing map/area). Under02204 predicate sets
 * scene8=9,selection22[0]=1, scans up to10 stride124 map records untilid0 and writes1+(RNG low16 % record
 * count) into22[recordid]; no count/id validation. Retries QueueLinkSceneLayoutSelections65FE8 until accepted.
 * Both02204 branches retry67C18, wait67C08 and consume67BF8 default link barrier token. Does not promise
 * reliable peer delivery beyond existing barrier helper contracts. */
void t22_23684(u32 in0,s32 in1,s32 arg2) {
    register u32 arg0 asm("r6")=in0;
    register s32 arg1 asm("r4")=in1;
    u32 i;
    u32 rnd;
    u32 off;
    struct T22R23684 *r;
    u16 *base;
    u16 *p;
    void **dst;
    void **table;
    
    if(arg2 != 0) {
        t22_state23684->f0=arg0;
        t22_state23684->f40=arg1;
        i=0;
        do {
            t22_state23684->f22[i]=0;
            t22_state23684->fE[i]=0;
            i++;
        } while(i<=9);
        switch(arg0) {
        case 0:
            sub_0800CCDC();
            t22_state23684->f71C=t22_gUnk_084F0AC0[arg1];
            t22_state23684->f36=0;
            t22_state23684->f2=arg1;
            break;
        case 1:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F26E4;
            goto set;
        case 2:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F4818;
            goto set;
        case 3:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084F794C;
            goto set;
        case 4:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084FA298;
            goto set;
        case 5:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_084FD06C;
            goto set;
        case 6:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850008C;
            goto set;
        case 7:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_085028BC;
            goto set;
        case 8:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_085060D4;
            goto set;
        case 9:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08508B54;
            goto set;
        case 10:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850C6E8;
            goto set;
        case 11:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850D4EC;
            goto set;
        case 12:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850DE28;
            goto set;
        case 13:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850EAC4;
            goto set;
        case 14:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850ED20;
            goto set;
        case 15:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0850F894;
            goto set;
        case 16:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08510530;
            goto set;
        case 17:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08511538;
            goto set;
        case 18:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08512670;
            goto set;
        case 19:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08513680;
            goto set;
        case 20:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08514FAC;
            goto set;
        case 21:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08515FCC;
            goto set;
        case 22:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_08517220;
            goto set;
        case 23:
            dst=(void **)t22_state23684;
            dst=(void **)((u8 *)dst+0x71C);
            table=t22_gUnk_0851810C;
            goto set;
        set:
            
            *dst=table[arg1];
            break;
        }
    }
    asm("" : : "r"(arg0), "r"(arg1));
    if(sub_08002204()!=0) {
        t22_state23684->f8=9;
        r=t22_state23684->f71C;
        t22_state23684->f22[0]=1;
        i=0;
again:
        if(r->id!=0) {
            rnd=sub_080008C8();
            base=(u16 *)t22_state23684;
            off=r->id*2;
            
            base+=17;
            *(u16 *)((u8 *)base+off)=(u16)rnd % r->count;
            p=&base[r->id];
            (*p)++;
            i++;
            r++;
            if(i<=9) goto again;
        }
        while(sub_08065FE8()==0) sub_080003F0();
        while(sub_08067C18()==0) sub_080003F0();
        while(sub_08067C08()==0) sub_080003F0();
        sub_08067BF8();
        return;
    }
    while(sub_08067C18()==0) sub_080003F0();
    while(sub_08067C08()==0) sub_080003F0();
    sub_08067BF8();
}
/* [CheckZeroTwoGroupEntries] Reads five bytes from scene+0x1C8+group*5 and returns1 exactly when every byte
 * is0 or2, including all-zero group; otherwise0. Group is u8, no index validation. */
s32 sub_080239E0(u8 arg0) {
    s32 a, b, nonzero, two;
    u8 value;
    u32 i;
    u32 group;
    register u8 *base asm("r2");
    two = 0;
    nonzero = 0;
    i = 0;
    base = (u8 *)gUnk_03005CF4;
    group = arg0 * 5;
    base += 0x1C8;
    do {
        value = (u8)i;
        a = 0;
        value = base[value + group];
        if (value == 0) a = 1;
        if (a == 0) nonzero++;
        b = 0;
        if (value == 2) b = 1;
        if (b != 0) two++;
        i++;
    } while (i <= 4);
    if (nonzero == two) return 1;
    return 0;
}
struct Event23A3C { s32 record; u8 index, group; u16 sequence; };
struct Slot23A3C { u16 active; u8 pad[6]; };
struct Area23A3C { s16 x, y; u16 w, h; struct Slot23A3C slots[5]; u16 mode; };
struct State23A3C { u16 mode, pad2, pad4, pad6, sequence, count; u8 padC[0x1BC]; u8 states[0x55C]; s32 entries[32]; };
struct Pos23A3C { u16 x; u16 pad:3, y:9, pad2:4; u8 f4:6; };
struct Unit23A3C { u8 pad[PLAYER_FIELD(0x30)]; u32 flags; u8 pad34[PLAYER_FIELD(0x148) - PLAYER_FIELD(0x34)]; struct Pos23A3C *pos; };
extern struct State23A3C *state23A3C asm("gUnk_03005CF4");
extern struct Unit23A3C units23A3C[] asm("gUnk_03003CE0");
extern u32 gUnk_03002344;
s32 sub_08019FA8();
s32 sub_0806603C(void *);
s32 sub_08067C28(void *);
s32 sub_08067EC8();

static inline s32 SlotIs23A3C(u8 group, u8 slot, u8 val) {
    s32 r = 0;
    if (state23A3C->states[slot + group * 5] == val)
        r = 1;
    return r;
}

static inline void SetSlot23A3C(u8 group, u8 slot, u8 val) {
    if (sub_08002204() != 0)
        state23A3C->states[slot + group * 5] = val;
}

static inline s32 Pending23A3C(u8 group) {
    u32 i;
    for (i = 0; i <= 4; i++) {
        if (SlotIs23A3C(group, i, 2))
            return 1;
    }
    return 0;
}

static inline s32 UnitNear23A3C(struct Area23A3C *area, u16 id) {
    u16 w, h;
    u32 n, i;
    s32 found;
    s32 d;
    struct Unit23A3C *u;
    struct Pos23A3C *p;

    if ((gUnk_03002344 & 1) == (id & 1)) {
        w = area->w;
        h = area->h;
        n = sub_08002164();
        found = 0;
        if (sub_08019FA8() == 0)
            return found;
        for (i = 0; i < n; i++) {
            u = &units23A3C[i];
            p = u->pos;
            {
            u32 fl = p->f4;
            if (!(fl & 0x20) && !(u->flags & 0x2000)) {
                s32 px = p->x >> 7;
                s32 py = p->y;
                s32 dx = area->x - px;
                s32 dy;
                if (dx < 0)
                    dx = -dx;
                if (dx < w) {
                    dy = area->y - py;
                    if (dy < 0)
                        dy = -dy;
                    if (dy < h) {
                        found = 1;
                        break;
                    }
                }
            }
            }
        }
        return found;
    }
    return 0;
}

/* [TaskManageEnemySpawnGroup] Task callback for one enemy-spawn group record and group index. Scans five
 * 8-byte slot records, builds 8-byte enemy request descriptors carrying the stored source-record pointer,
 * slot/group bytes and sequence, and advances scene sequence by 5 with the observed wrap-to-9 rule. Initial
 * noncompleted slot-state writes occur only when LinkIsParentOrLoopback (02204) is true. This does not imply
 * local ID 0 or a universal host-only rule. */
void sub_08023A3C(struct Area23A3C *area, u16 id) {
    struct Event23A3C ev[5];
    u8 padding[12];
    s32 done;
    u32 count;
    u32 i;

    count = 0;
    done = 0;
    i = 0;
    do {
        if (area->slots[i].active != 0) {
            count++;
            ev[i].record = state23A3C->entries[id];
            ev[i].sequence = state23A3C->sequence;
            ev[i].group = id;
            if (!SlotIs23A3C(id, i, 3))
                SetSlot23A3C(id, i, 1);
        }
        i++;
    } while (i <= 4);

    for (i = 0; i < count; i++) {
        ev[i].index = i;
        if ((sub_080008C8() & 0xFF) == 0x80)
            ev[i].index |= 0x80;
    }

    state23A3C->sequence += 5;
    if (state23A3C->sequence > 0xFA)
        state23A3C->sequence = 9;

    for (;;) {
        if (state23A3C->mode != 0xB) {
            do {
                sub_080003F0();
                if (sub_08056E90() != 0)
                    break;
            } while (!UnitNear23A3C(area, id));
        }
        if (sub_08056E90() != 0)
            break;
        switch (area->mode) {
        case 0:
            /* do/while (0) and the jump into the wait loop keep the retry
               path inside the loop nest like the original. */
            do {
                goto retry;
                do {
                    sub_080003F0();
                retry:;
                } while (sub_08019FA8() == 0 && sub_08056E90() == 0);
                if (sub_08056E90() == 0) {
                    for (i = 0; i < count; i++) {
                        if (SlotIs23A3C(id, i, 1)) {
                            if (sub_0806603C(&ev[i]) != 0)
                                SetSlot23A3C(id, i, 2);
                        }
                    }
                }
                if (sub_08056E90() != 0) {
                    while (sub_08067C28(&state23A3C->entries[id]) == 0)
                        sub_080003F0();
                } else if (Pending23A3C(id)) {
                    sub_080003F0();
                    goto retry;
                }
            } while (0);
            {
                u8 g = id;
                u32 j;

                for (j = 0; j <= 4; j++) {
                    if (SlotIs23A3C(g, j, 2))
                        goto notclear;
                    if (SlotIs23A3C(g, j, 1))
                        goto notclear;
                }
            }
            done = 1;
            goto next;
        notclear:
            done = 0;
            break;
        case 1:
            for (i = 0; i < count; i++) {
                while (sub_08019FA8() == 0 && sub_08056E90() == 0)
                    sub_080003F0();
                if (sub_08056E90() == 0) {
                    if (!SlotIs23A3C(id, i, 3)) {
                        while (sub_0806603C(&ev[i]) == 0 && sub_08056E90() == 0)
                            sub_080003F0();
                        if (sub_08056E90() == 0)
                            SetSlot23A3C(id, i, 2);
                    }
                }
                for (;;) {
                    if (sub_08056E90() != 0) {
                        while (sub_08067C28(&state23A3C->entries[id]) == 0)
                            sub_080003F0();
                        i = count;
                        break;
                    }
                    if (SlotIs23A3C(id, i, 1)) {
                        i = count;
                        done = 0;
                        break;
                    }
                    if (SlotIs23A3C(id, i, 3)) {
                        done = 1;
                        break;
                    }
                    sub_080003F0();
                }
            }
            break;
        }
    next:
        sub_080003F0();
        if (done == 1)
            break;
    }

    {
        u32 c = state23A3C->count - 1;
        state23A3C->count = c;
        if (c & 0x8000)
            state23A3C->count = 0;
    }
    if (state23A3C->count == 0 && sub_08056E50() == 0 && sub_08056FF8() == 0 && state23A3C->mode != 0xB) {
        while (sub_08067EC8() == 0)
            sub_080003F0();
    }
}
struct Task23ED8 { u32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24; };
struct State23ED8 { u8 pad[0x1834]; struct Task23ED8 tasks[32]; };
extern struct State23ED8 *state23ED8 asm("gUnk_03005CF4");
/* [RestartEnemySpawnGroupTask] Selects scene task control+0x1834+index*0x28. Cancels it if scheduled, installs
 * callback 23A3C, then retries a 0x200-byte stack allocation with signal 1 waits. Sets stack pointer
 * base+0x1FC, task+8 key 0x46 and null destructor, and schedules with the supplied group-record pointer and
 * full input index. Does not validate the index, initialize group state/count or wait for the callback to
 * finish. */
void sub_08023ED8(s32 arg0, u32 arg1) {
    struct State23ED8 **global;
    u32 four;
    register u32 offset asm("r8");
    register u32 taskOffset asm("r5");
    register u8 *callbackBase asm("r0");
    struct State23ED8 *base;
    u32 offset2;
    s32 sum;
    void *memory;
    global = &state23ED8;
    four = arg1 * 4;
    offset = (four + arg1) * 8;
    taskOffset = 0x1834 + offset;
    if (sub_08000470((s32)*global + taskOffset) != 0)
        sub_080003A8((s32)*global + taskOffset);
    callbackBase = (u8 *)&(*global)->tasks[0].fC;
    *(u32 *)(callbackBase + offset) = (u32)sub_08023A3C;
    goto allocate;
retry:
    sub_080003F0();
allocate:
    memory = sub_08001494(0x200);
    base = state23ED8;
    asm("" : "+r"(four));
    sum = four + arg1;
    offset2 = sum * 8;
    callbackBase = (u8 *)&base->tasks[0].f20;
    *(u32 *)(callbackBase + offset2) = (u32)memory;
    if (memory == 0) goto retry;
    callbackBase = (u8 *)&base->tasks[0].f10;
    *(u32 *)(callbackBase + offset2) = (u32)memory + 0x1FC;
    callbackBase = (u8 *)&base->tasks[0].f8;
    *(u32 *)(callbackBase + offset2) = 0x46;
    callbackBase = (u8 *)&base->tasks[0].f24;
    *(u32 *)(callbackBase + offset2) = 0;
    callbackBase = (u8 *)(offset2 + 0x1834);
    callbackBase = (u8 *)base + (u32)callbackBase;
    sub_08000274(callbackBase, arg0, arg1);
}
struct Entry23F98 { s16 id; u8 data[54]; };
struct State23F98 { u8 pad0[10]; u16 count; u8 padC[0x718]; struct Entry23F98 *entries[32]; };
extern struct State23F98 *state23F98 asm("gUnk_03005CF4");
extern void sub_08023ED8(s32, u32);
extern struct Entry23F98 **gUnk_084B139C[];
extern struct Entry23F98 **gUnk_084B13BC[];
extern struct Entry23F98 **gUnk_084B13E4[];
extern struct Entry23F98 **gUnk_084B1420[];
extern struct Entry23F98 **gUnk_084B1454[];
extern struct Entry23F98 **gUnk_084B148C[];
extern struct Entry23F98 **gUnk_084B14D0[];
extern struct Entry23F98 **gUnk_084B1504[];
extern struct Entry23F98 **gUnk_084B154C[];
extern struct Entry23F98 **gUnk_084B1590[];
extern struct Entry23F98 **gUnk_084B15E4[];
extern struct Entry23F98 **gUnk_084B15E8[];
extern struct Entry23F98 **gUnk_084B15F8[];
extern struct Entry23F98 **gUnk_084B160C[];
extern struct Entry23F98 **gUnk_084B1610[];
extern struct Entry23F98 **gUnk_084B1620[];
extern struct Entry23F98 **gUnk_084B1630[];
extern struct Entry23F98 **gUnk_084B164C[];
extern struct Entry23F98 **gUnk_084B1664[];
extern struct Entry23F98 **gUnk_084B1678[];
extern struct Entry23F98 **gUnk_084B16A0[];
extern struct Entry23F98 **gUnk_084B16B4[];
extern struct Entry23F98 **gUnk_084B16CC[];
/* [StartEnemySpawnGroupsForMapArea] Narrows both inputs to u16. Map-set values 1..23 select one of the fixed
 * per-area tables; it dereferences table[area] and then its first pointer to obtain contiguous 0x38-byte
 * enemy-spawn group records. This resource selection occurs before the parent-or-loopback check. It performs
 * no decompression or record copy. */
void sub_08023F98(u16 arg0, u16 arg1) {
    register struct Entry23F98 ***table asm("r0");
    struct Entry23F98 *entry;
    u32 i;
    u16 count;
    switch (arg0) {
    case 1: table = gUnk_084B139C; break;
    case 2: table = gUnk_084B13BC; break;
    case 3: table = gUnk_084B13E4; break;
    case 4: table = gUnk_084B1420; break;
    case 5: table = gUnk_084B1454; break;
    case 6: table = gUnk_084B148C; break;
    case 7: table = gUnk_084B14D0; break;
    case 8: table = gUnk_084B1504; break;
    case 9: table = gUnk_084B154C; break;
    case 10: table = gUnk_084B1590; break;
    case 11: table = gUnk_084B15E4; break;
    case 12: table = gUnk_084B15E8; break;
    case 13: table = gUnk_084B15F8; break;
    case 14: table = gUnk_084B160C; break;
    case 15: table = gUnk_084B1610; break;
    case 16: table = gUnk_084B1620; break;
    case 17: table = gUnk_084B1630; break;
    case 18: table = gUnk_084B164C; break;
    case 19: table = gUnk_084B1664; break;
    case 20: table = gUnk_084B1678; break;
    case 21: table = gUnk_084B16A0; break;
    case 22: table = gUnk_084B16B4; break;
    case 23: table = gUnk_084B16CC; break;
    default: goto selected;
    }
    entry = *table[arg1];
selected:
    if (sub_08002204() != 0) {
        state23F98->count = 0;
        if (arg0 != 0 && arg0 != 11) {
            i = 0;
            while (entry->id != 0) {
                count = state23F98->count;
                if ((u16)entry->id != 0) {
                    state23F98->entries[count] = entry;
                    sub_08023ED8((s32)entry, count);
                    state23F98->count++;
                }
                i++;
                entry++;
                if (i > 31) break;
            }
        }
    }
}
struct Input2413C { u16 x, y, destination, flags; };
struct Ent2413C {
    u32 kind:4;
    u32 x:12;
    u32 y:12;
    u32 hi:4;
    u32 b4:6;
    u32 b4hi:2;
    u32 b5:8;
    u32 b6:8;
    u32 b7lo:4;
    u32 b7:1;
    u32 b7hi:3;
};
struct Player2413C {
    u8 pad0[PLAYER_FIELD(0x20)];
    u16 state;
    u8 pad22[PLAYER_FIELD(0x24) - PLAYER_FIELD(0x22)];
    s16 w24;
    s16 w26;
    u8 pad28[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x28)];
    u32 flags;
    u8 pad34[PLAYER_FIELD(0x68) - PLAYER_FIELD(0x34)];
    u8 b68;
    u8 pad69[PLAYER_FIELD(0x148) - PLAYER_FIELD(0x69)];
    struct Ent2413C *ent;
};
extern struct Player2413C gPlayers2413C[] asm("gUnk_03003CE0");
extern u16 inputFlags2413C asm("gUnk_03001324");
struct State2413C { u16 mode, pad2, flags; };
extern struct State2413C *gState2413C asm("gUnk_03005CF4");
extern s16 gUnk_0849E730[];
extern s32 sub_08015F20(void);

void sub_0802413C_void(struct Input2413C *, s32) asm("sub_0802413C");
/* [ApproachAndWaitAtAreaExit] Area-exit callback body that requests movement of the local player to a
 * directional approach point, marks player flags with 0x403 and waits while examining player/entity gathering
 * conditions. The input supplies coordinate halfwords and flags; the second argument indexes the unchecked
 * direction table 0849E730. Forward target uses coordinate halfwords shifted left 11 plus a signed table
 * vector times distance 32, or 24 for manager mode 3 and world-map halfword +0x90 equal to 12, and clamps
 * negative components to zero. Movement requests receive each component arithmetic-shifted right8. This
 * routine does not itself store the destination area or commit the transition. */
void sub_0802413C_void(struct Input2413C *arg0, s32 dir) {
    s32 y;
    s32 x;
    s32 by;
    s32 bx;
    s32 w;
    s32 cnt2;
    s32 stable;
    s32 kind;
    u32 i;
    s32 flag4;
    struct Player2413C *p;
    s32 dist;
    s32 h;
    s32 cnt;
    s32 cnt3;
    s32 ax, ay, c, s, t;
    struct Ent2413C *ent;
    struct Ent2413C *other;

    p = &gPlayers2413C[sub_080020F4()];
    if (sub_0800CCCC() != 0)
        return;
    kind = arg0->flags;
    flag4 = (u32)-(kind & 4) >> 31;
    kind &= 3;
    if (gState2413C->mode == 3 && gUnk_03003170.f90 == 0xC)
        dist = 0x18;
    else
        dist = 0x20;
    if (sub_0800CF80() != 0) {
        w = 0xF0;
        h = 0x10;
    } else {
        w = 0x18;
        h = 0x10;
    }
    ax = arg0->x << 11;
    c = gUnk_080B9704[(gUnk_0849E730[dir] << 4) + 0x40];
    x = ax + c * dist;
    ay = arg0->y << 11;
    s = gUnk_080B9704[gUnk_0849E730[dir] << 4];
    y = ay + s * dist;
    t = -(dist + 8);
    bx = ax + c * t;
    by = ay + s * t;
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    p->w26 = 0;
    p->w24 = 0;
    p->b68 = 0;
    while (p->state == 0xE || sub_0800CD8C() != 0 || p->state == 5) {
        if (sub_0800CCCC() != 0)
            return;
        sub_08057624(1);
    }
    sub_08015C5C(x >> 8, y >> 8);
    while (sub_08015F20() != 0 && !((gState2413C->flags >> 4) & 1)) {
        if (sub_0800CCCC() != 0)
            return;
        sub_08057624(1);
    }
    p->flags |= 0x403;
    sub_08067D74();
    if ((gState2413C->flags >> 4) & 1)
        return;
    do {
        cnt3 = 0;
        cnt2 = 0;
        cnt = 0;
        for (i = 0; i < sub_08002164(); i++) {
            u32 ex, ey;
            ent = gPlayers2413C[i].ent;
            ex = ent->x;
            ey = ent->y;
            if (sub_0800CB9C() != 0) {
                if (sub_0800CF80() != 0) {
                    ent = gPlayers2413C[i].ent;
                    if (ent->b7 || ent->b4 == 0)
                        cnt++;
                } else {
                    s32 d;
                    d = ex - x;
                    if (d < 0)
                        d = -d;
                    if (d < w + 0x20) {
                        d = ey - y;
                        if (d < 0)
                            d = -d;
                        if (d < h + 0x20)
                            goto near;
                    }
                    if (!(gPlayers2413C[i].ent->b4 & 0x20))
                        goto skip;
                    {
                    near:
                        other = gPlayers2413C[i].ent;
                        if (other->b7)
                            cnt++;
                        else if (!(other->b4 & 0x20))
                            goto skip;
                        else if (other->kind != 0xC)
                            cnt++;
                    }
                }
            } else {
                s32 d;
                d = ex - x;
                if (d < 0)
                    d = -d;
                if (d < w + 0x20) {
                    d = ey - y;
                    if (d < 0)
                        d = -d;
                    if (d < h + 0x20 && (gPlayers2413C[i].flags & 0x400))
                        cnt++;
                }
            }
            other = gPlayers2413C[i].ent;
            if ((other->b4 & 0x20) && other->kind != 0xC)
                cnt2++;
        skip:
            if (gPlayers2413C[i].flags & 0x2000)
                cnt3++;
            if (sub_0800CF80() != 0)
                cnt3 = 0;
        }
        if (cnt == sub_08002164() && cnt2 != sub_08002164()) {
            if (kind == 0 || flag4 != 0) {
                if (cnt2 == 0 && cnt3 != sub_08002164())
                    stable++;
            } else {
                stable++;
            }
        } else {
            stable = 0;
        }
        if (stable == 0 && sub_08058DB0() == 0 && (inputFlags2413C & 2)) {
            p->flags &= ~0x400;
            sub_08067D74();
            sub_08057624(0x3C);
            p->flags &= 0xFFFFFBFC;
            sub_08067D74();
            sub_08015C5C(bx >> 8, by >> 8);
            while (sub_08015F20() != 0 && !((gState2413C->flags >> 4) & 1))
                sub_08057624(1);
            if (sub_0800CF80() == 0)
                p->b68 = 1;
            p->flags &= 0xFFFFFBDA;
            sub_0806617C();
            sub_08067D74();
            gUnk_03005CF0 = 0;
            return;
        }
        sub_08057624(1);
    } while (!((gState2413C->flags >> 4) & 1));
}
/* [SynchronizePlayerExitFlagSelection] Clears player flag0x400 and sets bit0; retries enqueueing player flags
 * with signal waits, waits60 signals, clears bits0/1, retries flags again, sets player+0x68=1 unless battle
 * rules enabled, retries enqueueing attributes, then ORs0x1000000 for nonzero argument or0x800000 otherwise.
 * Does not yield directly inside enqueue loops beyond retry-wait helper; no bounded retry or cleanup path. */
void sub_08024538(s32 arg0) {
    struct Player *p;

    p = &gUnk_03003CE0[sub_080020F4()];
    p->flags = (p->flags & ~0x400) | 1;
    while (sub_08067D74() == 0) {
        (void)sub_08057624(1);
    }
    (void)sub_08057624(0x3C);
    p->flags &= ~3;
    while (sub_08067D74() == 0) {
        (void)sub_08057624(1);
    }
    if (sub_0800CF80() == 0) {
        *((u8 *)p + PLAYER_FIELD(0x68)) = 1;
    }
    while (sub_0806617C() == 0) {
        (void)sub_08057624(1);
    }
    if (arg0 != 0) {
        p->flags |= 0x1000000;
    } else {
        p->flags |= 0x800000;
    }
}
/* Transition trigger: waits for the players to gather at the exit, then fires the area transition. */
struct Task245CC { u8 bytes[0x28]; };
struct Remote245CC { u16 x,y; u8 flags,p5,p6,flags7; };
struct Input245CC { u16 x,y,destination,flags; };
struct Player245CC { u8 pad0[PLAYER_FIELD(0x14)]; u16 w14; u8 pad16[PLAYER_FIELD(0x20) - PLAYER_FIELD(0x16)]; u16 state; s16 w22,w24,w26; u8 pad28[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x28)]; u32 flags; u8 pad34[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x34)]; s32 x,y; u8 pad94[PLAYER_FIELD(0xCE) - PLAYER_FIELD(0x94)]; s16 wCE; u8 padD0[PLAYER_FIELD(0xD8) - PLAYER_FIELD(0xD0)]; s32 wD8; u8 padDC[PLAYER_FIELD(0x148) - PLAYER_FIELD(0xDC)]; struct Remote245CC *remote; };
struct State245CC { u16 mode,p2,flags; u8 p6[0x3a]; s32 destination; u32 transition; u8 p48[0x180]; u8 states[100]; };
struct Map245CC { u8 p0[14]; u16 wE; };
struct Level245CC { u8 p0[0x8c]; u16 curLevel; u8 p8e[2]; u16 f90; u8 p92[0x1e]; struct Map245CC *map; };
struct Anim245CC { s32 w0,w4,w8; u8 *graphics; u8 p10[12]; u8 data[24]; };
extern struct Player245CC local245CC_gUnk_03003CE0[] asm("gUnk_03003CE0");
extern struct State245CC *local245CC_gUnk_03005CF4 asm("gUnk_03005CF4");
extern struct Level245CC local245CC_gUnk_03003170 asm("gUnk_03003170");
extern u32 local245CC_gUnk_084B16E0[] asm("gUnk_084B16E0");
extern u32 local245CC_gUnk_03005CF0 asm("gUnk_03005CF0");
extern u32 local245CC_gUnk_030056FC asm("gUnk_030056FC");
extern u16 local245CC_gUnk_03001324 asm("gUnk_03001324");
extern u32 local245CC_gUnk_03002344 asm("gUnk_03002344");
s32 local245CC_sub_0800CCCC(void) asm("sub_0800CCCC"); s32 local245CC_sub_0800CD8C(void) asm("sub_0800CD8C");

void local245CC_sub_08024538(s32) asm("sub_08024538");
void local245CC_sub_0805A60C(s32) asm("sub_0805A60C");
u8 *local245CC_sub_08007290(u32) asm("sub_08007290");
s32 local245CC_sub_08065158(struct Anim245CC *,u32,s32,s32,s32) asm("sub_08065158");
s32 local245CC_sub_08007870(s32,s16,u32,u16,u32,void *,s32,s32) asm("sub_08007870");
struct DrawNode005 *local245CC_sub_08008E74(s16,s16,u32,u16,u32,void *,s32,s32) asm("sub_08008E74");
u32 local245CC_sub_0800BC08(s16,s16,s16 *,s16 *,u32,s32) asm("sub_0800BC08");
void local245CC_sub_08057DD0(u32,u32,u16,u16,void (*)(s32),struct Input245CC *) asm("sub_08057DD0");
s32 local245CC_sub_08065370(struct Anim245CC *,u32,u16 *,u16 *,u32) asm("sub_08065370");
void local245CC_sub_080003F0() asm("sub_080003F0");                             /* extern */
s32 local245CC_sub_0800048C() asm("sub_0800048C");                                 /* extern */
void local245CC_sub_08000AF0(s32, void *, s32) asm("sub_08000AF0");             /* extern */
s32 local245CC_sub_080020F4() asm("sub_080020F4");                                 /* extern */
u32 local245CC_sub_08002164() asm("sub_08002164");                                 /* extern */
s32 local245CC_sub_080021A8() asm("sub_080021A8");                                 /* extern */
s32 local245CC_sub_08002204() asm("sub_08002204");                                 /* extern */
void local245CC_sub_0800A34C(u16, s32, s32) asm("sub_0800A34C");                /* extern */
s32 local245CC_sub_0800BA6C() asm("sub_0800BA6C");                                 /* extern */
u32 local245CC_sub_0800BC44(u32, u32, s32) asm("sub_0800BC44");                     /* extern */
s32 local245CC_sub_0800CB9C() asm("sub_0800CB9C");                                 /* extern */
s32 local245CC_sub_0800CC98() asm("sub_0800CC98");                                 /* extern */
s32 local245CC_sub_0800CD34() asm("sub_0800CD34");                                 /* extern */
void local245CC_sub_0800CD9C() asm("sub_0800CD9C");                             /* extern */
void local245CC_sub_0800CDAC() asm("sub_0800CDAC");                             /* extern */
s32 local245CC_sub_0800CDC0() asm("sub_0800CDC0");                                 /* extern */
s32 local245CC_sub_0800CDF8() asm("sub_0800CDF8");                                 /* extern */
s32 local245CC_sub_0800CE30() asm("sub_0800CE30");                                 /* extern */
s32 local245CC_sub_0800CF80() asm("sub_0800CF80");                                 /* extern */
void local245CC_sub_0800D000() asm("sub_0800D000");                             /* extern */
void local245CC_sub_0800D014() asm("sub_0800D014");                             /* extern */
void local245CC_sub_0801A3D0(u8 *, u16, s32) asm("sub_0801A3D0");               /* extern */
u32 local245CC_sub_0801A638(u8 *) asm("sub_0801A638");                             /* extern */
s32 local245CC_sub_0801A664(s32, s32) asm("sub_0801A664");                     /* extern */
void local245CC_sub_0801E278(u8 *, s32) asm("sub_0801E278");                    /* extern */
s32 local245CC_sub_08057328(s32, void (*)(s32)) asm("sub_08057328");           /* extern */
void local245CC_sub_08057624(s32) asm("sub_08057624");                          /* extern */
void local245CC_sub_0805865C(s32) asm("sub_0805865C");                          /* extern */
void local245CC_sub_08058B74(s32, s32, s32) asm("sub_08058B74");                /* extern */
s32 local245CC_sub_08058DB0() asm("sub_08058DB0");                                 /* extern */
void local245CC_sub_0805A618(s32) asm("sub_0805A618");                             /* extern */
void local245CC_sub_0805A624(s32) asm("sub_0805A624");                             /* extern */
void local245CC_sub_0805A630(s32) asm("sub_0805A630");                             /* extern */
void local245CC_sub_0805A63C(s32) asm("sub_0805A63C");                             /* extern */
void local245CC_sub_0805A648(s32) asm("sub_0805A648");                             /* extern */
void local245CC_sub_0805A654(s32) asm("sub_0805A654");                             /* extern */
void local245CC_sub_0805A660(s32) asm("sub_0805A660");                             /* extern */
s32 local245CC_sub_0805D37C(s32, s32, u32) asm("sub_0805D37C");                    /* extern */
s32 local245CC_sub_0805F184() asm("sub_0805F184");                                 /* extern */
s32 local245CC_sub_0806569C() asm("sub_0806569C");                                 /* extern */
u32 local245CC_sub_08067D74() asm("sub_08067D74");                             /* extern */
s32 local245CC_sub_08067DC8() asm("sub_08067DC8");                                 /* extern */

/* [RunLevelExitTransition] Consumes map exit descriptor XY/destination/flags, displays English resource1403D1
 * To the next level, animates exit marker, polls local/replicated player proximity/readiness, then writes
 * destination and transition mode to scene state, waits for enemies to clear and triggers area state update.
 * Original descriptor layout is four unsigned halfwords: +0 X tiles, +2 Y tiles, +4 destination scalar, +6
 * packed flags; X/Y multiply8 (24608..14). Flags low2 select marker animation, bit2 changes marker resource,
 * bit3 selects alternate exit flow, bits4..6 select direction, bit7 selects proximity flow, high byte becomes
 * WORD game+44 transition mode (256F8..25708). */
void sub_080245CC(struct Input245CC *arg0) {
    struct Anim245CC sp10;
    struct Anim245CC sp44;
    u16 sp78;
    u16 sp7A;
    s16 sp7C;
    s16 sp7E;
    u16 sp80;
    u16 sp82;
    struct Input245CC *sp84;
    u8 *sp88;
    u32 sp8C;
    u32 sp90;
    s32 sp94;
    s32 sp98;
    u32 sp9C;
    u32 spA0;
    u16 spA4;
    u32 spA8;
    u32 spAC;
    s32 spB0;
    s32 spB4;
    u32 spB8;
    s32 spBC;
    s32 spC0;
    s32 spC4;
    u32 spC8;
    struct Map245CC *spCC;
    u32 shiftedFlags;
    s32 temp_r0_10;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_7;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r1_4;
    s32 var_r1_5;
    s32 var_r1_6;
    s32 var_r1_7;
    s32 var_r1_8;
    s32 var_r5;
    s32 matchedPlayers;
    s32 flaggedPlayers;
    s32 activePlayers;
    struct Player245CC *temp_r8;
    struct Remote245CC *temp_r1_4;
    struct Remote245CC *temp_r1_8;
    struct Remote245CC *temp_r2;
    struct Remote245CC *temp_r2_2;
    struct Remote245CC *temp_r2_3;
    u32 temp_r0_11;
    u16 temp_r1_11;
    u16 temp_r3;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r1;
    u32 temp_r1_2;
    u32 temp_r1_5;
    u32 temp_r1_9;
    u32 var_r1_9;
    u32 var_r2_3;
    u32 flagsTmp;
    u32 row;
    u32 t4;
    u32 inext;
    struct State245CC **pp;
    u8 zz;
    u32 playerIndex;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 temp_r6;

    sp84 = arg0;
    spB0 = (struct Task245CC *)local245CC_sub_0800048C() - (struct Task245CC *)((u8 *)local245CC_gUnk_03005CF4 + 0x17BC);
    spCC = local245CC_gUnk_03003170.map;
    sp8C = sp84->x * 8;
    sp90 = sp84->y * 8;
    var_r5 = sp84->flags;
    shiftedFlags = (u32)var_r5 << 16;
    temp_r3 = shiftedFlags >> 16;
    spA4 = (u32) temp_r3;
    if (8 & temp_r3) {
        var_r5 = 0;
    } else {
        var_r5 = 1;
    }
    if (0x80 & spA4) {
        spC4 = 1;
        spB8 = 8;
    } else {
        spC4 = 0;
        spB8 = (shiftedFlags >> 20) & 7;
        sp9C = sp8C;
        spA0 = sp90;
    }
    spC8 = (u32) (0 - (u16) (4 & spA4)) >> 0x1F;
    spA4 &= 3;
    sp78 = 0;
    sp7A = 0;
    spB4 = 0;
    spBC = 1;
    spA8 = 0;
    spC0 = 0;
    local245CC_gUnk_03005CF0 = 0;
    if ((spC8 == 0) && (spA4 != 0)) {
        local245CC_sub_08065158(&sp44, RES_ID(0x5014FU), 0xC, -1, 0);
    } else {
        local245CC_sub_08065158(&sp44, RES_ID(0x50150U), 0xC, -1, 0);
    }
    sp88 = local245CC_sub_08007290(0x1403D1U);
    temp_r8 = &local245CC_gUnk_03003CE0[local245CC_sub_080020F4()];
    local245CC_sub_08065158(&sp10, local245CC_gUnk_084B16E0[local245CC_gUnk_03005CF4->mode], 0xE, -1, 0);
    if (local245CC_sub_0800CCCC() == 0) {
        local245CC_sub_08000AF0(0x1E, sp10.graphics + (spA4 << 5), 1);
    }
    sp10.data[spA4] = 0xE;
    if (local245CC_sub_0800CF80() != 0) {
        sp94 = 0xF0;
        sp98 = 0x10;
    } else {
        sp94 = 0x18;
        sp98 = 0x10;
    }
    while (local245CC_sub_0800BA6C() == 0)
        local245CC_sub_080003F0();
    if (var_r5 != 0) {
        while (!(((u16) local245CC_gUnk_03005CF4->flags >> 4) & 1)) {
        while (local245CC_sub_0800CDF8() != 0)
            local245CC_sub_080003F0();
        if (local245CC_sub_080021A8() != 0) return;
        {
            if ((flagsTmp = local245CC_gUnk_03005CF4->flags, !((flagsTmp >> 3) & 1))) {
                local245CC_sub_08065370(&sp10, spA4, &sp78, &sp7A, 1);
                if ((local245CC_sub_0800CC98() == 0) && (local245CC_sub_0800CCCC() == 0) && (temp_r0_4 = local245CC_sub_0800CD8C(), (temp_r0_4 == 0))) {
                    if (spBC != 0) {
                        local245CC_sub_08000AF0(0x1E, sp10.graphics + (spA4 << 5), 1);
                        spBC = 0;
                    }
                    temp_r6 = (u8)local245CC_sub_0800BC44(sp8C, sp90, 0);
                    local245CC_sub_0800BC08((s16) sp8C, (s16) sp90, &sp7C, &sp7E, 0x30, temp_r0_4);
                    if (spCC->wE != 0) {
                        local245CC_sub_08008E74(sp7C, sp7E, spA4, sp78, temp_r6, &sp10.data[0], sp10.w8, sp10.w0);
                    } else {
                        local245CC_sub_08007870(sp7C, sp7E, spA4, sp78, temp_r6, &sp10.data[0], sp10.w8, sp10.w0);
                    }
                } else {
                    spBC = 1;
                }
                if (local245CC_sub_0800CDC0() != 0) {
                    matchedPlayers = 0;
                    for (playerIndex = 0; playerIndex < local245CC_sub_08002164(); playerIndex++) {
                        if (local245CC_gUnk_03003CE0[playerIndex].flags & 0x2000)
                            matchedPlayers += 1;
                    }
                    if (matchedPlayers != local245CC_sub_08002164()) {
                        goto block_39;
                    }
                    temp_r8->state = 0xC;
                    temp_r8->w22 = 0;
                    return;
                }
block_39:
                local245CC_gUnk_03005CF0 = 0;
                goto block_186;
            }

            if ((spC0 == 0) && (local245CC_sub_0800CCCC() == 0)) {
                if (spA4 == 0) {
                    if (spC8 != 0) {
                        local245CC_sub_0805865C(0x3E);
                    } else {
                        local245CC_sub_08058B74(0x3E, 0x63, 0x40);
                        local245CC_sub_0800D000();
                    }
                } else {
                    local245CC_sub_0805865C(0x5D);
                    if (local245CC_sub_0800CDC0() != 0) {
                        local245CC_sub_0800CDAC();
                        local245CC_sub_0800A34C(local245CC_gUnk_03003170.curLevel, 0, 1);
                        local245CC_sub_0800CD9C();
                    } else {
                        local245CC_sub_0800A34C(local245CC_gUnk_03003170.curLevel, 0, 1);
                    }
                }
                spC0 = 1;
            }
            if (spC4 != 0) {
                sp7C = (s16) ((s32) temp_r8->x >> 8);
                sp7E = (s16) ((s32) temp_r8->y >> 8);
                if (local245CC_sub_0800CCCC() != 0) {
                    goto block_89;
                }
                if (local245CC_sub_0806569C() != 0) {
                    goto block_89;
                }
                if (temp_r8->state == 0xE) {
                    goto block_89;
                }
                var_r0_2 = sp7C - sp8C;
                if (var_r0_2 < 0) {
                    var_r0_2 = 0 - var_r0_2;
                }
                if (var_r0_2 >= sp94) {
                    goto block_89;
                }
                var_r0_3 = sp7E - sp90;
                if (var_r0_3 < 0) {
                    var_r0_3 = 0 - var_r0_3;
                }
                if (var_r0_3 >= sp98) goto block_89;
                if (local245CC_sub_0805D37C(temp_r8->x, temp_r8->y, (u32) (temp_r8->remote->flags << 0x1A) >> 0x1A) != 0) {

                } else {
                    temp_r0 = temp_r8->state - 2;
                    switch (temp_r0) {          /* switch 1 */
                    case 0:                     /* switch 1 */
                    case 2:                     /* switch 1 */
                    case 3:                     /* switch 1 */
                    case 5:                     /* switch 1 */
                    case 6:                     /* switch 1 */
                    case 7:                     /* switch 1 */
                    case 8:                     /* switch 1 */
                    case 9:                     /* switch 1 */
                    case 10:                    /* switch 1 */
                    case 12:                    /* switch 1 */
                        break;
                    default:                    /* switch 1 */
                    case 1:                     /* switch 1 */
                    case 4:                     /* switch 1 */
                    case 11:                    /* switch 1 */
                        temp_r1 = temp_r8->flags;
                        if (!(0x400 & temp_r1)) {
                            if (spB0 != 0) {
                                temp_r8->flags = temp_r1 | 0x01000000;
                            } else {
                                temp_r8->flags = temp_r1 | 0x800000;
                            }
                            if (local245CC_sub_0805F184() == 0) {
                                temp_r4 = sp88 + TEXT_HEADER;
                                local245CC_sub_0801A3D0(temp_r4, (u16) (0xF - (local245CC_sub_0801A638(temp_r4) >> JP_VAL(1, 0))), 0x12);
                            }
                            if (1 & temp_r8->w14) {
                                temp_r1_2 = temp_r8->flags | 0x403;
                                temp_r8->flags = temp_r1_2;
                                if (spB0 != 0) {
                                    temp_r8->flags = temp_r1_2 & 0xFEFFFFFF;
                                } else {
                                    temp_r8->flags = temp_r1_2 & 0xFF7FFFFF;
                                }
                                local245CC_sub_08067D74();
                                temp_r8->wD8 = 0;
                                temp_r8->w26 = 0;
                                temp_r8->w24 = 0;
                                temp_r8->wCE = 0;
                                temp_r8->state = 0;
                            }
                            spB4 = 1;
                            spAC = 0;
                        } else {
                            temp_r0_2 = spAC;
                            spAC = temp_r0_2 + 1;
                            if (temp_r0_2 <= 0x3CU) {

                            } else if (local245CC_sub_08058DB0() != 0) {

                            } else if (!(2 & local245CC_gUnk_03001324)) {

                            } else {
                                temp_r8->flags = temp_r8->flags & 0xFFFFFBFF;
                                local245CC_sub_08057328(spB0, local245CC_sub_08024538);
                            }
                        }
                        break;
                    }
                }
                goto afterPlayerBounds245CC;
block_89:

                if (spB4 != 0) {
                    spB4 = 0;
                    local245CC_sub_0801A664(0x12, 2);
                }
                if (spB0 != 0) {
                    temp_r8->flags = temp_r8->flags & 0xFEFFFFFF;
                } else {
                    temp_r8->flags &= 0xFF7FFFFF;
                }

afterPlayerBounds245CC: ;

            } else {
                if (local245CC_gUnk_03005CF0 == 0 && local245CC_gUnk_03003170.curLevel != 0 && local245CC_sub_0800CCCC() == 0) {
                    switch (spB8) {
                    case 0:
                        local245CC_sub_08057DD0(sp9C, spA0, sp94, 0x10, local245CC_sub_0805A60C, sp84);
                        break;
                    case 1:
                        local245CC_sub_08057DD0(sp9C, spA0, 0x10, 0x10, local245CC_sub_0805A618, sp84);
                        break;
                    case 2:
                        local245CC_sub_08057DD0(sp9C, spA0, 0x10, 0x40, local245CC_sub_0805A624, sp84);
                        break;
                    case 3:
                        local245CC_sub_08057DD0(sp9C, spA0, 0x10, 0x10, local245CC_sub_0805A630, sp84);
                        break;
                    case 4:
                        local245CC_sub_08057DD0(sp9C, spA0, 0x10, 0x10, local245CC_sub_0805A63C, sp84);
                        break;
                    case 5:
                        local245CC_sub_08057DD0(sp9C, spA0, 0x10, 0x10, local245CC_sub_0805A648, sp84);
                        break;
                    case 6:
                        local245CC_sub_08057DD0(sp9C, spA0, 0x10, 0x40, local245CC_sub_0805A654, sp84);
                        break;
                    case 7:
                        local245CC_sub_08057DD0(sp9C, spA0, 0x10, 0x10, local245CC_sub_0805A660, sp84);
                        break;
                    }
                    local245CC_gUnk_03005CF0 = 1;
                } else if (local245CC_sub_0800CCCC() != 0) {
                    local245CC_gUnk_03005CF0 = 0;
                }
            }
            if (local245CC_sub_08002204() == 0) {
                goto block_175;
            }
            flaggedPlayers = 0;
            activePlayers = 0;
            matchedPlayers = 0;
            for (playerIndex = 0; playerIndex < local245CC_sub_08002164(); playerIndex++) {
                sp7C = (s16) ((u16) local245CC_gUnk_03003CE0[playerIndex].remote->x >> 4);
                sp7E = (s16) ((u32) (local245CC_gUnk_03003CE0[playerIndex].remote->y << 0x14) >> 0x14);
                if ((s32) sp7C < 0) {
                    sp7C = 0;
                }
                if ((s32) sp7E < 0) {
                    sp7E = 0;
                }

                asm("" : : "r"(matchedPlayers));
                if (local245CC_sub_0800CB9C() != 0) {
                    if (local245CC_sub_0800CF80() != 0) {
                        temp_r1_4 = local245CC_gUnk_03003CE0[playerIndex].remote;
                        if (((s32) (temp_r1_4->flags7 << 0x1B) < 0) || ((temp_r1_4->flags << 0x1A) == 0)) {
                            matchedPlayers += 1;
                        }
                        goto block_148;
                    }
                    var_r1 = sp7C - sp8C;
                    if (var_r1 < 0) {
                        var_r1 = 0 - var_r1;
                    }
                    if (var_r1 < (s32) (sp94 + 0x20)) {
                        var_r1_2 = sp7E - sp90;
                        if (var_r1_2 < 0) {
                            var_r1_2 = 0 - var_r1_2;
                        }
                        if (var_r1_2 >= (s32) (sp98 + 0x20)) {
                            goto block_135;
                        }
                        goto block_136;
                    }
block_135:
                    if (((u32) ((local245CC_gUnk_03003CE0[playerIndex].remote)->flags << 0x1A) >> 0x1A) & 0x20) {
block_136:
                        temp_r2 = local245CC_gUnk_03003CE0[playerIndex].remote;
                        if ((s32) (temp_r2->flags7 << 0x1B) >= 0) {
                            if (((u32) (temp_r2->flags << 0x1A) >> 0x1A) & 0x20) {
                                if (((u32) ((u8) temp_r2->x << 0x1C) >> 0x1C) == 0xC) {
                                    goto block_148;
                                }
                                goto block_147;
                            }
                        } else {
                            goto block_147;
                        }
                    }
                } else {
                    var_r1_3 = sp7C - sp8C;
                    if (var_r1_3 < 0) {
                        var_r1_3 = 0 - var_r1_3;
                    }
                    if (var_r1_3 < (s32) (sp94 + 0x20)) {
                        var_r1_4 = sp7E - sp90;
                        if (var_r1_4 < 0) {
                            var_r1_4 = 0 - var_r1_4;
                        }
                        if ((var_r1_4 < (s32) (sp98 + 0x20)) && (local245CC_gUnk_03003CE0[playerIndex].flags & 0x400)) {
block_147:
                            matchedPlayers += 1;
                        }
                    }
block_148:
                    temp_r2_2 = local245CC_gUnk_03003CE0[playerIndex].remote;
                    if ((((u32) (temp_r2_2->flags << 0x1A) >> 0x1A) & 0x20) && (((u32) ((u8) temp_r2_2->x << 0x1C) >> 0x1C) != 0xC)) {
                        activePlayers += 1;
                    }
                }
                if (local245CC_gUnk_03003CE0[playerIndex].flags & 0x2000) {
                    flaggedPlayers += 1;
                }
                if (local245CC_sub_0800CF80() != 0) {
                    flaggedPlayers = 0;
                }
            }
            if ((matchedPlayers == local245CC_sub_08002164()) && (activePlayers != local245CC_sub_08002164())) {
                if ((spA4 == 0) || (spC8 != 0)) {
                    if ((activePlayers == 0) && (flaggedPlayers != local245CC_sub_08002164())) {
                        spA8 += 1;
                    }
                } else {
                    spA8 += 1;
                }
            } else {
                spA8 = 0;
            }
            if (spA8 > 2U) {
                local245CC_gUnk_03005CF4->destination = (s32) sp84->destination;
                if ((local245CC_gUnk_03003170.curLevel == 0xA) && (local245CC_gUnk_03003170.f90 == 0x10) && (local245CC_sub_0800CE30() != 0)) {
                    local245CC_gUnk_03005CF4->destination = 0x12;
                }
                while (local245CC_sub_08067DC8() == 0)
                    local245CC_sub_080003F0();
                goto block_188;
            }
block_175:
            {
            u8 a = spB8;
            local245CC_sub_08065370(&sp44, a, &sp78, &sp7A, 1);
            if ((local245CC_sub_0800CD34() == 0) && (local245CC_sub_0800CC98() == 0) && (local245CC_sub_0800CCCC() == 0)) {
                temp_r0_3 = local245CC_sub_0800CD8C();
                if (temp_r0_3 == 0) {
                    temp_r6 = (u8)local245CC_sub_0800BC44(sp8C, sp90, 0);
                    local245CC_sub_0800BC08((s16) sp8C, (s16) sp90, &sp7C, &sp7E, 0x30, temp_r0_3);
                    if (local245CC_gUnk_03002344 & 1) {
                        switch (spB8) {
                        case 2:
                            local245CC_sub_08007870(sp7C + 0x10, sp7E, 2, sp78, temp_r6, &sp44.data[0], sp44.w8, sp44.w0);
                            break;
                        case 6:
                            local245CC_sub_08007870(sp7C - 0x10, sp7E, 6, sp78, temp_r6, &sp44.data[0], sp44.w8, sp44.w0);
                            break;
                        default:
                            local245CC_sub_08007870(sp7C, sp7E, a, sp78, temp_r6, &sp44.data[0], sp44.w8, sp44.w0);
                            break;
                        }
                    }
                }
            }
            }
block_186:
            local245CC_sub_080003F0();
        }
        }
block_188:
            if (!(((u16) local245CC_gUnk_03005CF4->flags >> 3) & 1)) {

            } else {
                local245CC_sub_0805865C(0x24);
            }
            goto block_344;
    } else {
        while (temp_r1_5 = local245CC_gUnk_03005CF4->flags << 0x10, !((temp_r1_5 >> 0x13) & 1) && !((temp_r1_5 >> 0x14) & 1)) {
            while (local245CC_sub_0800CDF8() != 0)
                local245CC_sub_080003F0();
            if (local245CC_sub_080021A8() != 0) return;
            if (local245CC_sub_0800CDC0() != 0) {
                matchedPlayers = 0;
                for (playerIndex = 0; playerIndex < local245CC_sub_08002164(); playerIndex++) {
                    if (local245CC_gUnk_03003CE0[playerIndex].flags & 0x2000)
                        matchedPlayers += 1;
                }
                if (matchedPlayers == local245CC_sub_08002164()) {
                    temp_r8->state = 0xC;
                    temp_r8->w22 = 0;
                    return;
                }
            }
            local245CC_sub_080003F0();
        }
        {
            sp94 = 0x10;
            sp98 = 0xC;
            if (!(((u16) local245CC_gUnk_03005CF4->flags >> 4) & 1)) {
            if (local245CC_sub_0800CCCC() != 0) {

            } else if (spA4 == 0) {
                if (spC8 != 0) {
                    local245CC_sub_0805865C(0x3E);
                } else {
                    local245CC_sub_08058B74(0x3E, 0x63, 0x40);
                    local245CC_sub_0800D000();
                }
            } else {
                local245CC_sub_0805865C(0x5D);
                if (local245CC_sub_0800CDC0() != 0) {
                    local245CC_sub_0800CDAC();
                    local245CC_sub_0800A34C(local245CC_gUnk_03003170.curLevel, 0, 1);
                    local245CC_sub_0800CD9C();
                } else {
                    local245CC_sub_0800A34C(local245CC_gUnk_03003170.curLevel, 0, 1);
                }
            }
            while (!(((u16) local245CC_gUnk_03005CF4->flags >> 4) & 1)) {
                while (local245CC_sub_0800CDF8() != 0)
                    local245CC_sub_080003F0();
                if (local245CC_sub_080021A8() != 0) {
                    return;
                }
                if (local245CC_sub_08002204() == 0) {
                    goto block_276;
                }
                flaggedPlayers = 0;
                activePlayers = 0;
                matchedPlayers = 0;
                for (playerIndex = 0; playerIndex < local245CC_sub_08002164(); playerIndex++) {
                    sp7C = (s16) ((u16) local245CC_gUnk_03003CE0[playerIndex].remote->x >> 4);
                    sp7E = (s16) ((u32) (local245CC_gUnk_03003CE0[playerIndex].remote->y << 0x14) >> 0x14);
                    if ((s32) sp7C < 0) {
                        sp7C = 0;
                    }
                    if ((s32) sp7E < 0) {
                        sp7E = 0;
                    }

                    if (local245CC_sub_0800CB9C() != 0) {
                        if (local245CC_sub_0800CF80() != 0) {
                            temp_r1_8 = local245CC_gUnk_03003CE0[playerIndex].remote;
                            if (((s32) (temp_r1_8->flags7 << 0x1B) < 0) || ((temp_r1_8->flags << 0x1A) == 0)) {
                                matchedPlayers += 1;
                            }
                            goto block_253;
                        }
                        var_r1_5 = sp7C - sp8C;
                        if (var_r1_5 < 0) {
                            var_r1_5 = 0 - var_r1_5;
                        }
                        if (var_r1_5 < (s32) (sp94 + 0x20)) {
                            var_r1_6 = sp7E - sp90;
                            if (var_r1_6 < 0) {
                                var_r1_6 = 0 - var_r1_6;
                            }
                            if (var_r1_6 >= (s32) (sp98 + 0x20)) {
                                goto block_240;
                            }
                            goto block_241;
                        }
block_240:
                        if (((u32) ((local245CC_gUnk_03003CE0[playerIndex].remote)->flags << 0x1A) >> 0x1A) & 0x20) {
block_241:
                            temp_r2_3 = local245CC_gUnk_03003CE0[playerIndex].remote;
                            if ((s32) (temp_r2_3->flags7 << 0x1B) >= 0) {
                                if (((u32) (temp_r2_3->flags << 0x1A) >> 0x1A) & 0x20) {
                                    if (((u32) ((u8) temp_r2_3->x << 0x1C) >> 0x1C) == 0xC) {
                                        goto block_253;
                                    }
                                    goto block_252;
                                }
                            } else {
                                goto block_252;
                            }
                        }
                    } else {
                        var_r1_7 = sp7C - sp8C;
                        if (var_r1_7 < 0) {
                            var_r1_7 = 0 - var_r1_7;
                        }
                        if (var_r1_7 < (s32) (sp94 + 0x20)) {
                            var_r1_8 = sp7E - sp90;
                            if (var_r1_8 < 0) {
                                var_r1_8 = 0 - var_r1_8;
                            }
                            if ((var_r1_8 < (s32) (sp98 + 0x20)) && (local245CC_gUnk_03003CE0[playerIndex].flags & 0x400)) {
block_252:
                                matchedPlayers += 1;
                            }
                        }
block_253:
                        if (((u32) ((local245CC_gUnk_03003CE0[playerIndex].remote)->flags << 0x1A) >> 0x1A) & 0x20) {
                            activePlayers += 1;
                        }
                    }
                    if (local245CC_gUnk_03003CE0[playerIndex].flags & 0x2000) {
                        flaggedPlayers += 1;
                    }
                    if (local245CC_sub_0800CF80() != 0) {
                        flaggedPlayers = 0;
                    }
                }
                if ((matchedPlayers == local245CC_sub_08002164()) && (activePlayers != local245CC_sub_08002164())) {
                    if ((spA4 == 0) || (spC8 != 0)) {
                        if ((activePlayers == 0) && (flaggedPlayers != local245CC_sub_08002164())) {
                            spA8 += 1;
                        }
                    } else {
                        spA8 += 1;
                    }
                } else {
                    spA8 = 0;
                }
                if (spA8 > 2U) {
                    local245CC_gUnk_03005CF4->destination = (s32) sp84->destination;
                    while (local245CC_sub_08067DC8() == 0)
                        local245CC_sub_080003F0();
                    goto block_332;
                }
block_276:
                sp7C = (s16) ((s32) temp_r8->x >> 8);
                sp7E = (s16) ((s32) temp_r8->y >> 8);
                if (local245CC_sub_08058DB0() != 0) {
                    goto block_310;
                }
                if (local245CC_sub_0800CCCC() != 0) {
                    goto block_310;
                }
                if (local245CC_sub_0806569C() != 0) {
                    goto block_310;
                }
                if (temp_r8->state == 0xE) {
                    goto block_310;
                }
                var_r0_5 = sp7C - sp8C;
                if (var_r0_5 < 0) {
                    var_r0_5 = 0 - var_r0_5;
                }
                if (var_r0_5 >= sp94) {
                    goto block_310;
                }
                var_r0_6 = sp7E - sp90;
                if (var_r0_6 < 0) {
                    var_r0_6 = 0 - var_r0_6;
                }
                if (var_r0_6 >= sp98) goto block_310;
                if (local245CC_sub_0805D37C(temp_r8->x, temp_r8->y, (u32) (temp_r8->remote->flags << 0x1A) >> 0x1A) != 0) {

                } else {
                    temp_r0_5 = temp_r8->state - 2;
                    switch (temp_r0_5) {            /* switch 3 */
                    case 0:                         /* switch 3 */
                    case 2:                         /* switch 3 */
                    case 3:                         /* switch 3 */
                    case 5:                         /* switch 3 */
                    case 6:                         /* switch 3 */
                    case 7:                         /* switch 3 */
                    case 8:                         /* switch 3 */
                    case 9:                         /* switch 3 */
                    case 10:                        /* switch 3 */
                    case 12:                        /* switch 3 */
                        break;
                    default:                        /* switch 3 */
                    case 1:                         /* switch 3 */
                    case 4:                         /* switch 3 */
                    case 11:                        /* switch 3 */
                        temp_r1_9 = temp_r8->flags;
                        if (!(0x400 & temp_r1_9)) {
                            if (spB0 != 0) {
                                temp_r8->flags = temp_r1_9 | 0x01000000;
                            } else {
                                temp_r8->flags = temp_r1_9 | 0x800000;
                            }
                            if (local245CC_sub_0805F184() == 0) {
                                temp_r4_2 = sp88 + TEXT_HEADER;
                                local245CC_sub_0801A3D0(temp_r4_2, (u16) (0xF - (local245CC_sub_0801A638(temp_r4_2) >> JP_VAL(1, 0))), 0x12);
                            }
                            if (1 & temp_r8->w14) {
                                temp_r8->flags |= 0x403;
                                local245CC_sub_08067D74();
                                temp_r8->wD8 = 0;
                                temp_r8->state = 0;
                                temp_r8->w26 = 0;
                                temp_r8->w24 = 0;
                                temp_r8->wCE = 0;
                            }
                            spB4 = 1;
                            spAC = 0;
                        } else {
                            temp_r8->flags = temp_r1_9 | 1;
                            temp_r8->state = 0;
                            temp_r0_6 = spAC;
                            spAC = temp_r0_6 + 1;
                            if ((temp_r0_6 > 0x3CU) && (spA8 == 0) && (local245CC_sub_08058DB0() == 0) && (2 & local245CC_gUnk_03001324)) {
                                temp_r8->flags &= 0xFFFFFBFF;
                                local245CC_sub_08057328(spB0, local245CC_sub_08024538);
                            }
                        }
                        break;
                    }
                }
                goto afterPlayerBounds245CC2;
block_310:

                if (spB4 != 0) {
                    spB4 = 0;
                    local245CC_sub_0801A664(0x12, 2);
                }
                if (spB0 != 0) {
                    temp_r8->flags &= 0xFEFFFFFF;
                } else {
                    temp_r8->flags &= 0xFF7FFFFF;
                }

afterPlayerBounds245CC2: ;

                local245CC_sub_08065370(&sp10, spA4, &sp78, &sp7A, 1);
                local245CC_sub_08065370(&sp44, 8U, &sp80, &sp82, 1);
                if (local245CC_sub_0800CD34() != 0) {
                    goto block_328;
                }
                if (local245CC_sub_0800CC98() != 0) {
                    goto block_328;
                }
                if ((local245CC_sub_0800CCCC() == 0) && (temp_r0_7 = local245CC_sub_0800CD8C(), (temp_r0_7 == 0))) {
                    local245CC_sub_0800BC44(sp8C, sp90, 0);
                    local245CC_sub_0800BC08((s16) sp8C, (s16) sp90, &sp7C, &sp7E, 0x30, temp_r0_7);
                    if (local245CC_gUnk_03002344 & 1) {
                        local245CC_sub_08007870(sp7C, sp7E, 8U, sp80, temp_r0_7, &sp44.data[0], sp44.w8, sp44.w0);
                    }
                    if (spBC != 0) {
                        local245CC_sub_08000AF0(0x1E, sp10.graphics + (spA4 << 5), 1);
                        spBC = 0;
                    }
                    temp_r6 = (u8)local245CC_sub_0800BC44(sp8C, sp90, 0);
                    local245CC_sub_0800BC08((s16) sp8C, (s16) sp90, &sp7C, &sp7E, 0x30, temp_r0_7);
                    if (spCC->wE != 0) {
                        local245CC_sub_08008E74(sp7C, sp7E, spA4, sp78, temp_r6, &sp10.data[0], sp10.w8, sp10.w0);
                    } else {
                        local245CC_sub_08007870(sp7C, sp7E, spA4, sp78, temp_r6, &sp10.data[0], sp10.w8, sp10.w0);
                    }
                } else {
block_328:
                    spBC = 1;
                }
                local245CC_sub_080003F0();
            }
            }
block_332:
            if (((u16) local245CC_gUnk_03005CF4->flags >> 3) & 1) {
                local245CC_sub_0805865C(0x24);
            }
            local245CC_sub_0801A664(0x12, 2);
            spA8 = 9;
            do {
                local245CC_sub_08065370(&sp10, spA4, &sp78, &sp7A, 1);
                if ((local245CC_sub_0800CC98() == 0) && (temp_r0_10 = local245CC_sub_0800CCCC(), (temp_r0_10 == 0))) {
                    if (spBC != 0) {
                        local245CC_sub_08000AF0(0x1E, sp10.graphics + (spA4 << 5), 1);
                        spBC = 0;
                    }
                    local245CC_sub_0800BC08((s16) sp8C, (s16) sp90, &sp7C, &sp7E, 0x30, temp_r0_10);
                    temp_r6 = (u8)local245CC_sub_0800BC44(sp8C, sp90, 0);
                    if (spCC->wE != 0) {
                        local245CC_sub_08008E74(sp7C, sp7E, spA4, sp78, temp_r6, &sp10.data[0], sp10.w8, sp10.w0);
                    } else {
                        local245CC_sub_08007870(sp7C, sp7E, spA4, sp78, temp_r6, &sp10.data[0], sp10.w8, sp10.w0);
                    }
                } else {
                    spBC = 1;
                }
                local245CC_sub_080003F0();
            } while (--spA8 != -1U);
block_344:
            temp_r0_11 = sp84->flags;
            temp_r1_11 = temp_r0_11;
            if (temp_r1_11 != 0) {
                local245CC_gUnk_03005CF4->transition = (u32) (temp_r0_11 << 0x10) >> 0x18;
            } else {
                local245CC_gUnk_03005CF4->transition = (u32) temp_r1_11;
            }
            if (spA4 == 0) {
                local245CC_sub_0801E278((u8 *)&local245CC_gUnk_03003CE0[local245CC_sub_080020F4()], 6);
                local245CC_sub_0801E278((u8 *)&local245CC_gUnk_03003CE0[local245CC_sub_080020F4()], 7);
            }
            temp_r8->flags = temp_r8->flags & 0xFF7FFFFF;
            if (local245CC_gUnk_030056FC != 0) {
                do {
                    local245CC_sub_080003F0();
                } while (local245CC_gUnk_030056FC != 0);
            }
            local245CC_sub_0800D014();
            var_r1_9 = 0;
            pp = &local245CC_gUnk_03005CF4;
            zz = 0;
loop_355:
                var_r2_3 = 0;
                t4 = var_r1_9 << 2;
                inext = var_r1_9 + 1;
                row = t4 + var_r1_9;
loop_356:
                (*pp)->states[var_r2_3 + row] = zz;
                var_r2_3 += 1;
                if (var_r2_3 <= 4U) goto loop_356;
                var_r1_9 = inext;
            if (var_r1_9 <= 0x13U) goto loop_355;
            local245CC_sub_080003F0();
            local245CC_sub_0801A664(0x12, 2);
            local245CC_sub_08057624(3);
        }
    }
}

extern void t24_callback257D4(void) asm("sub_080245CC");
extern u32 t24_state asm("gUnk_03005CF4");
void t24_start257D4(u32 arg0, s32 param1) asm("sub_080257D4");
/* [RestartIndexedSceneActorTask] Uses the signed slot argument directly to address scene+0x17BC+slot*40. Stops
 * an active task there, installs callback0x080245CC, retries0x400 stack allocation with signal1 waits until
 * nonzero, writes stack top+0x3FC, control+8=0x46 and null destructor, then starts it with the caller record
 * pointer/value. Returns after startup, without waiting for callback completion. */
void t24_start257D4(u32 arg0, s32 param1) {
    s32 arg1 = param1;
    register s32 temp_r0 asm("r8");
    register s32 step asm("r4");
    s32 temp_r2;
    s32 temp_r5;
    u32 mem;
    char *base;
    register u32 addr asm("r0");
    asm("" : "+r"(arg1) : "r"(&t24_state));
    step = arg1 * 4;
    
    temp_r0 = (step + arg1) * 8;
    
    temp_r5 = temp_r0 + 0x17BC;
    if (sub_08000470(t24_state + temp_r5) != 0) {
        sub_080003A8(t24_state + temp_r5);
    }
    addr = t24_state + 0x17C8;
    
    
    *(u32 *)(addr + temp_r0) = (u32)t24_callback257D4;
goto alloc;
retry: sub_080003F0();
alloc:
    mem = sub_08001494(0x400);
    
    base = (char *)t24_state;
    asm("" : "+r"(step) : "r"(arg1));
    addr = step + arg1;
    
    temp_r2 = addr * 8;
    
    addr = (u32)(base + 0x17DC);
    
    *(u32 *)(addr + temp_r2) = mem;
    if (mem == 0) {
        goto retry;
    }
    addr = (u32)(base + 0x17CC);
    
    *(u32 *)(addr + temp_r2) = mem + 0x3FC;
    addr = (u32)(base + 0x17C4);
    
    *(u32 *)(addr + temp_r2) = 0x46;
    addr = (u32)(base + 0x17E0);
    
    *(u32 *)(addr + temp_r2) = 0;
    addr = temp_r2 + 0x17BC;
    
    sub_08000274(base + addr, arg0);
}









struct T24Net25890 { u16 unk0, unk2; u8 unk4:6; u8 pad5[2]; u8 unk7; };
struct T24Player25890 { u8 pad0[PLAYER_FIELD(0x14)]; u16 unk14; u8 pad16[PLAYER_FIELD(0x20) - PLAYER_FIELD(0x16)]; u16 state; s16 unk22; u16 unk24; s16 unk26; u8 pad28[PLAYER_FIELD(0x2E) - PLAYER_FIELD(0x28)]; s16 unk2E; u8 gap30[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x2F) - 1]; u32 flags; u8 pad34[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x34)]; s32 unk8C, unk90; u8 pad94[PLAYER_FIELD(0xD8) - PLAYER_FIELD(0x94)]; u32 unkD8; u8 padDC[PLAYER_FIELD(0x148) - PLAYER_FIELD(0xDC)]; struct T24Net25890 *net; };
struct T24Sprite25890 { u32 f0,f4,f8,fC; u8 pad10[12]; u8 payload[5]; u8 byte21,byte22,byte23; u8 pad24[16]; };
struct T24State25890 { u16 unk0,pad2,unk4; u8 pad6[0x3A]; u32 unk40; u8 pad44[0x184]; u8 grid[20][5]; u8 pad22C[0x4F0]; u32 unk71C; };
extern struct T24Player25890 t24_players25890[] asm("gUnk_03003CE0");
#ifdef REGION_JP
extern struct { u8 pre[PLAYER_FIELD(0x30)]; u32 flags; u8 pad[PLAYER_SIZE - PLAYER_FIELD(0x30) - 4]; } t24_playerFlags25890[] asm("gUnk_03003CE0");
#else
extern struct { u32 flags; u8 pad[PLAYER_SIZE - 4]; } t24_playerFlags25890[] asm("gUnk_03003D10");
#endif
#ifdef REGION_JP
extern struct { u8 pre[PLAYER_FIELD(0x148)]; struct T24Net25890 *net; u8 pad[PLAYER_SIZE - PLAYER_FIELD(0x148) - 4]; } t24_playerNets25890[] asm("gUnk_03003CE0");
#else
extern struct { struct T24Net25890 *net; u8 pad[PLAYER_SIZE - 4]; } t24_playerNets25890[] asm("gUnk_03003E28");
#endif
extern struct T24State25890 *t24_state25890 asm("gUnk_03005CF4");
extern struct { u8 pad[0x8C]; u16 curLevel; } t24_scene25890 asm("gUnk_03003170");
extern u16 t24_keys25890 asm("gUnk_03001324");
extern u32 t24_frame25890 asm("gUnk_03002344");
extern void t24_callback25890(void) asm("sub_08024538");
extern s16 t24_rand25890(void) asm("sub_0800086C");
int abs(int);
extern u8 *t24_text25890(u32) asm("sub_08007290");
extern u32 sub_08002164(void);
extern u32 t24_width25890(void *) asm("sub_0801A638");
extern s32 sub_08065158(void *,u32,u32,s32,u32);
extern s32 t24_anim25890(void *,u32,u16 *,u16 *,u32) asm("sub_08065370");
extern struct DrawNode005 *sub_08008E74(s16,s16,u32,u16,u32,void *,u32,u32);
extern u32 t24_project25890(s16,s16,s16 *,s16 *,u32,u32) asm("sub_0800BC08");
void t24_gate25890(u16 *arg0) asm("sub_08025890");
/* [RunCooperativeExitPortal] Builds a sprite at record coordinates times8 and waits for scene flag8, with
 * session and player-removal exits. While scene flag16 remains clear, renders the portal/particles, displays
 * resource0x1403D2 near eligible local players, sets selection flags on input and permits delayed cancellation
 * through callback0x08024538. Host counts packed participant ready bits over three consecutive iterations,
 * writes record destination to scene+0x40 and retries its broadcast admission. On completion runs60 further
 * render/wait iterations, clears100 grid bytes and selection flag0x800000, updates progression helpers, resets
 * player field+0x2E, clears prompt and calls exit helper. */
void t24_gate25890(u16 *arg0) {
    struct T24Sprite25890 sprite;
    s32 dxA[3], dxB[3];
    s32 dyA[3], dyB[3];
    s32 vyA[3], vyB[3];
    u16 ph[3][3];
    u16 fr[3][3];
    u16 frame, phase;
    s16 x, y;
    struct T24Player25890 *player;
    u8 *text;
    u32 x0, y0;
    s16 color;
    u32 count;
    u32 timer;
    JP_ALT(s16, u8) active;
    u32 ready;
    u32 i;

    x0 = arg0[0] * 8;
    y0 = arg0[1] * 8;
    { u16 z; asm("" : "=r"(z) : "0"(0)); frame = z; phase = z; }
    active = 0;
    ready = 0;
    text = t24_text25890(0x1403D2);
    player = &t24_players25890[sub_080020F4()];
    sub_08065158(&sprite, RES_ID(0x500D1), 0xE, -1, ready);
    if (t24_state25890->unk0 == 0x15) {
        sub_08000AF0(0x14, (void *)(sprite.fC + 0xC0), 2);
        sprite.byte22 = 4;
        sprite.byte23 = 5;
    } else {
        sub_08000AF0(0x14, (void *)(sprite.fC + 0xA0), 3);
        sprite.byte21 = 4;
        sprite.byte22 = 5;
        sprite.byte23 = 6;
    }
    color = (u8)sub_0800BC44(x0, y0, 0);
    for (i = 0; i < 3; i++) {
        dyA[i] = (s16)(t24_rand25890() % 32) + 130;
        dxA[i] = sub_080008C8() % 200 - 100;
        vyA[i] = sub_080008C8() % 3 + 1;
        dyB[i] = (s16)(t24_rand25890() % 32) + 130;
        dxB[i] = sub_080008C8() % 200 - 100;
        vyB[i] = abs((s16)(t24_rand25890() % 3)) + 1;
        dyA[i] <<= 8;
        dyB[i] <<= 8;
        vyA[i] <<= 7;
        vyB[i] <<= 7;
    }
    while (!((t24_state25890->unk4 >> 3) & 1)) {
        while (sub_0800CDF8() != 0)
            sub_080003F0();
        if (sub_080021A8() != 0)
            return;
        if (sub_0800CB9C() == 0) {
            if (player->flags & 0x2000)
                return;
        } else {
            count = 0;
            for (i = 0; i < sub_08002164(); i++) {
                if (t24_playerFlags25890[i].flags & 0x2000)
                    count++;
            }
            if (count == sub_08002164()) {
                player->state = 0xC;
                player->unk22 = 0;
                return;
            }
        }
        sub_080003F0();
    }
    if (t24_scene25890.curLevel > 0xE) {
        sub_08057624(0xA);
        sub_080169C8();
        sub_08058688(0xD);
    }
    sub_0805A4BC(t24_state25890->unk71C);
    while (!((t24_state25890->unk4 >> 4) & 1)) {
        s32 px, py;

        while (sub_0800CDF8() != 0)
            sub_080003F0();
        if (sub_080021A8() != 0)
            return;
        if (sub_0800CC98() == 0 && sub_0800CD8C() == 0 && sub_0800CCCC() == 0) {
            if (t24_state25890->unk0 == 0x15) {
                sub_08000AF0(0x14, (void *)(sprite.fC + 0xC0), 2);
                sprite.byte22 = 4;
                sprite.byte23 = 5;
            } else {
                sub_08000AF0(0x14, (void *)(sprite.fC + 0xA0), 3);
                sprite.byte21 = 4;
                sprite.byte22 = 5;
                sprite.byte23 = 6;
            }
        }
        px = player->unk8C >> 8;
        py = player->unk90 >> 8;
        if (sub_08058DB0() != 0 || sub_0806569C() != 0 || player->state == 0xE)
            goto far;
        {
            s32 d = px - x0;
            if (d < 0)
                d = -d;
            if (d > 0x17)
                goto far;
        }
        {
            s32 d = py - y0;
            if (d < 0)
                d = -d;
            if (d > 0xF)
                goto far;
        }
        {
            if (sub_0805D37C(player->unk8C, player->unk90, player->net->unk4) == NULL) {
                switch (player->state) {
                case 2:
                case 4:
                case 5:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 14:
                    break;
                default: {
                    u32 flags = player->flags;
                    if (!(flags & 0x400)) {
                        u8 *s;

                        player->flags = flags | 0x800000;
                        s = text + TEXT_HEADER;
                        sub_0801A3D0(s, (u16)(0xF - (t24_width25890(s) >> JP_VAL(1, 0))), 0x12);
                        if (player->unk14 & 1) {
                            player->flags = (player->flags | 0x403) & 0xFF7FFFFF;
                            sub_08067D74();
                            timer = 0;
                            player->unkD8 = 0;
                            player->unk26 = 0;
                            player->unk24 = timer;
                        }
                        active = 1;
                    } else if (sub_08058DB0() == 0) {
                        if (timer++ > 0x3C && (t24_keys25890 & 2)) {
                            player->flags &= 0xFFFFFBFF;
                            sub_08057328(0, t24_callback25890);
                        }
                    }
                    break;
                }
                }
            }
            goto near;
        }
    far:
        if (active != 0) {
            active = 0;
            sub_0801A664(0x12, 2);
        }
        player->flags &= 0xFF7FFFFF;
    near:
        if (sub_08002204() != 0) {
            count = 0;
            for (i = 0; i < sub_08002164(); i++) {
                if ((s32)(t24_playerNets25890[i].net->unk7 << 0x1B) < 0)
                    count++;
            }
            if (count == sub_08002164())
                ready = (u16)(ready + 1);
            else
                ready = 0;
            if (ready > 2) {
                t24_state25890->unk40 = arg0[2];
                while (sub_08067DC8() == 0)
                    sub_080003F0();
                break;
            }
        }
        t24_anim25890(&sprite, 0, &frame, &phase, 1);
        for (i = 0; i < 3; i++) {
            t24_anim25890(&sprite, 1, &fr[0][i], &ph[0][i], 1);
            t24_anim25890(&sprite, 2, &fr[1][i], &ph[1][i], 1);
        }
        t24_anim25890(&sprite, 3, &fr[2][0], &ph[2][0], 1);
        if (sub_0800CC98() == 0 && sub_0800CCCC() == 0) {
          s32 t = sub_0800CD8C();
          if (t == 0) {
            t24_project25890(x0, y0, &x, &y, 0x30, t);
            color = (u8)sub_0800BC44(x0, y0, 0);
            if (!(t24_frame25890 & 1)) {
                if (t24_state25890->unk0 != 0x15)
                    sub_08007CF0(x, y, 0, frame, 0, (s32)sprite.payload, sprite.f8, sprite.f0);
                sub_08008E74(x, y, 3, fr[2][0], color, sprite.payload, sprite.f8, sprite.f0);
            }
            if (t24_state25890->unk0 != 0x15) {
                for (i = 0; i < 3; i++) {
                    dyA[i] -= vyA[i];
                    if ((s32)(y0 + (dyA[i] >> 8)) < -0x40) {
                        dyA[i] = y0 + (sub_080008C8() & 0x1F);
                        dxA[i] = (s16)(t24_rand25890() % 100);
                        dyA[i] <<= 8;
                    }
                    dyB[i] -= vyB[i];
                    if ((s32)(y0 + (dyB[i] >> 8)) < -0x40) {
                        dyB[i] = y0 + (sub_080008C8() & 0x1F);
                        dxB[i] = (s16)(t24_rand25890() % 100);
                        dyB[i] <<= 8;
                    }
                    if (!(t24_frame25890 & 1)) {
                        sub_08007CF0(x + dxA[i], y + (dyA[i] >> 8), 1, fr[0][i], 0, (s32)sprite.payload, sprite.f8, sprite.f0);
                        sub_08007CF0(x + dxB[i], y + (dyB[i] >> 8), 2, fr[1][i], 0, (s32)sprite.payload, sprite.f8, sprite.f0);
                    }
                }
            }
          }
        }
        sub_080003F0();
    }
    sub_0805865C(0x24);
    count = 1;
    do {
        while (sub_0800CDF8() != 0)
            sub_080003F0();
        if (sub_080021A8() != 0)
            return;
        t24_anim25890(&sprite, 0, &frame, &phase, 1);
        for (i = 0; i < 3; i++) {
            t24_anim25890(&sprite, 1, &fr[0][i], &ph[0][i], 1);
            t24_anim25890(&sprite, 2, &fr[1][i], &ph[1][i], 1);
        }
        t24_anim25890(&sprite, 3, &fr[2][0], &ph[2][0], 1);
        if (sub_0800CC98() == 0 && sub_0800CCCC() == 0) {
          s32 t = sub_0800CD8C();
          if (t == 0) {
            t24_project25890(x0, y0, &x, &y, 0x30, t);
            if (!(t24_frame25890 & 1)) {
                if (t24_state25890->unk0 != 0x15)
                    sub_08007CF0(x, y, 0, frame, 0, (s32)sprite.payload, sprite.f8, sprite.f0);
                sub_08008E74(x, y, 3, fr[2][0], color, sprite.payload, sprite.f8, sprite.f0);
            }
            if (t24_state25890->unk0 != 0x15) {
                for (i = 0; i < 3; i++) {
                    dyA[i] -= vyA[i];
                    if ((s32)(y0 + (dyA[i] >> 8)) < -0x40) {
                        dyA[i] = y0 + (sub_080008C8() & 0x1F);
                        dxA[i] = (s16)(t24_rand25890() % 100);
                        dyA[i] <<= 8;
                    }
                    dyB[i] -= vyB[i];
                    if ((s32)(y0 + (dyB[i] >> 8)) < -0x40) {
                        dyB[i] = y0 + (sub_080008C8() & 0x1F);
                        dxB[i] = (s16)(t24_rand25890() % 100);
                        dyB[i] <<= 8;
                    }
                    if (!(t24_frame25890 & 1)) {
                        sub_08007CF0(x + dxA[i], y + (dyA[i] >> 8), 1, fr[0][i], 0, (s32)sprite.payload, sprite.f8, sprite.f0);
                        sub_08007CF0(x + dxB[i], y + (dyB[i] >> 8), 2, fr[1][i], 0, (s32)sprite.payload, sprite.f8, sprite.f0);
                    }
                }
            }
          }
        }
        sub_080003F0();
    } while (count++ <= 0x3B);
    {
        u32 row = 0;
        struct T24State25890 **state = &t24_state25890;
        u32 zero = 0;

    outer:
        {
            u32 col = 0;
            u32 four = row << 2;
            u32 next = row + 1;
            u32 rowOffset;

            rowOffset = four + row;
        inner:
            {
                struct T24State25890 *base = *state;
                u32 idx = col + rowOffset;

                base->grid[0][idx] = zero;
                col++;
            }
            if (col <= 4)
                goto inner;
            row = next;
        }
        if (row <= 0x13)
            goto outer;
    }
    player->flags &= 0xFF7FFFFF;
    if (sub_08057AE8(7) != 0)
        sub_08057A5C(0x15);
    sub_0805C7B8(sub_08057AE8(0x15));
    player->unk2E = 0;
    sub_080003F0();
    sub_0801A664(0x12, 2);
    sub_08057624(3);
    sub_0800CDAC();
}
/* [StartReturnToCastlePortalTask] Replaces scene task17BC and installs callback08025890. Callback loads1403D2
 * To Klantol Castle and polls/animates its return portal. Existing alias t24_gate25890 already identifies the
 * callback in inventory, so no duplicate callback proposal is submitted. Original wrapper preserves incoming
 * r0 across scheduler setup, installs Thumb pointer25891 into game+17C8, replaces active17BC task,
 * allocates1024 once without NULL retry, stores allocation+17DC/stacktop+17CC, priority46 and cleanup0, then
 * passes original argument to00274. */
void sub_08026338(void *arg) {
    s32 *gp;
    s32 off;
    s32 base;
    void *temp_r0;

    gp = &gUnk_03005CF4;
    off = 0x17BC;
    if (sub_08000470(*gp + off) != 0) {
        sub_080003A8(*gp + off);
    }
    *(void **)(*gp + 0x17C8) = sub_08025890;
    temp_r0 = sub_08001494(0x400);
    base = *gp;
    *(void **)(base + 0x17DC) = temp_r0;
    *(void **)(base + 0x17CC) = (void *) (temp_r0 + 0x3FC);
    *(s32 *)(base + 0x17C4) = 0x46;
    *(s32 *)(base + 0x17E0) = 0;
    sub_08000274((M2C_UNK *) (base + off), (s32) arg);
}
struct T24Net080263B4 { u16 unk0, unk2; u8 pad4[3]; u8 unk7; };
struct T24Player080263B4 { u8 pad0[PLAYER_FIELD(0x14)]; u16 unk14; u8 pad16[PLAYER_FIELD(0x20) - PLAYER_FIELD(0x16)]; u16 state; u8 pad22[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x22)]; u32 flags; u8 pad34[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x34)]; u32 unk8C, unk90; u8 pad94[PLAYER_FIELD(0xD8) - PLAYER_FIELD(0x94)]; u32 unkD8; u8 padDC[PLAYER_FIELD(0x148) - PLAYER_FIELD(0xDC)]; struct T24Net080263B4 *net; };
struct T24Sprite080263B4 { u32 f0, f4, f8, fC; u8 pad10[12]; u8 payload[15]; u8 f2B; u8 pad2C[8]; };
struct T24State080263B4 { u32 f0; u16 unk4; u8 pad6[0x3A]; u32 unk40; u8 pad44[0x184]; u8 grid[100]; };
extern struct T24Player080263B4 t24_players080263B4[] asm("gUnk_03003CE0");
extern struct T24State080263B4 *t24_state080263B4 asm("gUnk_03005CF4");
extern struct { u8 pad[0x90]; u16 scene; } t24_scene080263B4 asm("gUnk_03003170");
extern u16 t24_keys080263B4 asm("gUnk_03001324");
extern void t24_callback080263B4(void) asm("sub_08024538");
extern u8 *t24_call08007290_080263B4(u32) asm("sub_08007290");
extern u32 sub_08002164(void);
extern u32 t24_call0801A638_080263B4(void *) asm("sub_0801A638");
extern s32 sub_08065158(void *, u32, u32, s32, u32);
extern s32 t24_call08065370_080263B4(void *, u32, u16 *, u16 *, u32) asm("sub_08065370");
extern struct DrawNode005 *sub_08008E74(s16, s16, u32, u16, u32, void *, u32, u32);
extern u32 sub_0800BC08(s32, s32, s16 *, s16 *, u32, u32);
/* [RunBossRetryPortal] Loads text resource1403D3 (English To boss lair retry), animates portal sprite5000D
 * animation0 at (120,320) on map0. Tests local and replicated player proximity/readiness; all participants
 * ready with the original counter greater than2 triggers sub_080687E8, then clears transient state.
 * Original26576 computes preservedr7+1 BEFORE anyestablishedzero initialization;265DE reloads candidate
 * andresets0onmismatch.
 * ThereforedoNOTpromiseexactlythreeinitialscans:onlyafteramismatchresetscounterdoes>2requirethreeconsecutivematches.
 * Scan gatedspecifically02204()!=0,notassumedlocalID0/hostcontract.
 * RectinclusiveabsX<=23,Y<=15;packetXY12bits,+7bit4ready. */
void sub_080263B4(void) {
    struct T24Sprite080263B4 sprite;
    u16 frame, phase;
    s16 x, y;
    u8 *text;
    s32 active;
    u32 timer;
    u32 nextCount;
    s32 temp_r4_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r5;
    struct T24Player080263B4 *temp_r6;
    u16 temp_r4_3;
    u16 temp_r4_4;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r1;
    u32 temp_r2;
    u32 var_r1;
    u32 var_r2;
    u32 var_r4;
    u32 var_r5_2;
    u32 var_r7;
    register u32 zero asm("r10");
    u8 *temp_r4;
    struct T24Net080263B4 *temp_r2_2;
    s32 cx = 0x78, cy = 0x140;

    zero = 0;
    asm("" : "+r"(zero));

    frame = zero;
    phase = zero;
    active = 0;
    text = t24_call08007290_080263B4(0x1403D3);
    {
        u32 index = sub_080020F4();
#ifdef REGION_JP
        u32 stride = index * PLAYER_SIZE;
#else
        u32 stride = PLAYER_SIZE;
        
        stride *= index;
#endif
        {
            u8 *base = (u8 *)t24_players080263B4;
            
            temp_r6 = (struct T24Player080263B4 *)(stride + (u32)base);
        }
    }

    sub_08065158(&sprite, RES_ID(0x5000D), 0xE, -1, zero);
    sub_08000AF0(0x1EU, sprite.fC + 0x1E0, 1U);
    sprite.f2B = 0xE;
    t24_state080263B4->unk4 = (u16) (0x100 | t24_state080263B4->unk4);
    while (!(((u16)t24_state080263B4->unk4 >> 4) & 1) && sub_0800D154() == 0) {
    goto loop_2;
retry_2:
    sub_080003F0();
loop_2:
    if (sub_0800CDF8() != 0) goto retry_2;
        if (sub_080021A8() != 0) {
            return;
        }
        x = (s16) ((u32) temp_r6->unk8C >> 8);
        y = (s16) ((u32) temp_r6->unk90 >> 8);
        if ((sub_0806569C() == 0) && (temp_r6->state != 0xE)) {
            var_r0 = x - cx;
            if (var_r0 < 0) {
                var_r0 = 0 - var_r0;
            }
            if (var_r0 <= 0x17) {
                var_r0_2 = y - cy;
                if (var_r0_2 < 0) {
                    var_r0_2 = 0 - var_r0_2;
                }
                if (var_r0_2 <= 0xF) {
                    if ((sub_0800CCCC() != 0) && (t24_scene080263B4.scene == 0)) {
                        temp_r6->flags |= 0x800000;
                        temp_r4 = text + TEXT_HEADER;
                        sub_0801A3D0(temp_r4, (u16) (0xF - ((u32) t24_call0801A638_080263B4(temp_r4) >> JP_VAL(1, 0))), 0x12);
                        temp_r2 = temp_r6->flags;
                        temp_r4_2 = 0x400 & temp_r2;
                        if (temp_r4_2 == 0) {
                            if (1 & temp_r6->unk14) {
                                temp_r6->flags = (temp_r2 | 0x403) & 0xFF7FFFFF;
                                sub_08067D74();
                                temp_r6->unkD8 = temp_r4_2;
                            }
                            timer = 0;
                        } else {
                            temp_r0 = timer;
                            timer = temp_r0 + 1;
                            if ((temp_r0 > 0x3CU) && (2 & t24_keys080263B4)) {
                                temp_r6->flags = temp_r2 & 0xFFFFFBFF;
                                sub_08057328(0, &t24_callback080263B4);
                            }
                        }
                    }
                    active = 1;
                } else {
                    goto block_23;
                }
            } else {
                goto block_23;
            }
        } else {
block_23:
            if (active != 0) {
                active = 0;
                sub_0801A664(0x12, 2);
            }
            temp_r6->flags &= 0xFF7FFFFF;
        }
        if (sub_08002204() != 0) {
            var_r5 = 0;
            var_r4 = 0;
            nextCount = var_r7 + 1;
            goto scan_check;
scan_body:
            {
                temp_r2_2 = t24_players080263B4[var_r4].net;
                x = (s16) ((u16) temp_r2_2->unk0 >> 4);
                temp_r1 = (u32) (temp_r2_2->unk2 << 0x14) >> 0x14;
                y = (s16) temp_r1;
                var_r0_3 = x - cx;
                if (var_r0_3 < 0) {
                    var_r0_3 = 0 - var_r0_3;
                }
                if (var_r0_3 <= 0x17) {
                    var_r0_4 = temp_r1 - cy;
                    if (var_r0_4 < 0) {
                        var_r0_4 = 0 - var_r0_4;
                    }
                    if ((var_r0_4 <= 0xF) && ((s32) (temp_r2_2->unk7 << 0x1B) < 0)) {
                        var_r5 += 1;
                    }
                }
                var_r4 += 1;
            }
scan_check:
            if (var_r4 < sub_08002164()) goto scan_body;
            {
                u32 total = sub_08002164();
                var_r7 = nextCount;
                if (var_r5 != total) {
                    var_r7 = 0;
                }
            }
            if (var_r7 > 2U) {
                sub_080687E8();
                goto block_51;
            }
            goto block_42;
        }
block_42:
        t24_call08065370_080263B4(&sprite, zero, &frame, &phase, 1);
        if ((sub_0800CC98() == 0) && (sub_0800CCCC() != 0) && (sub_0800CD34() == 0)) {
            temp_r4_3 = t24_scene080263B4.scene;
            if (temp_r4_3 == 0) {
                sub_08000AF0(0x1EU, sprite.fC + 0x1E0, 1U);
                sub_0800BC08((s16)cx, (s16)cy, &x, &y, 0x30, 0);
                sub_08008E74(x, y, zero, frame, 3, sprite.payload, sprite.f8, sprite.f0);
            }
        }
        sub_080003F0();
    }
block_51:
    sub_0801A664(0x12, 2);
    if (!(((u16) t24_state080263B4->unk4 >> 4) & 1) && (sub_0800D154() == 0)) {
        register u32 cnt asm("r5") = 1;
        s16 *endX = &x;
        s16 *endY = &y;
        u32 xpos = 0x780000;

        for (;;) {
        goto end_poll;
end_yield:
        sub_080003F0();
end_poll:
        if (sub_0800CDF8() != 0) goto end_yield;
        if (sub_080021A8() == 0) {
            t24_call08065370_080263B4(&sprite, zero, &frame, &phase, 1);
            if ((sub_0800CC98() == 0) && (sub_0800CCCC() != 0)) {
                temp_r4_4 = t24_scene080263B4.scene;
                if (temp_r4_4 == 0) {
                    sub_08000AF0(0x1EU, sprite.fC + 0x1E0, 1U);
                    sub_0800BC08((s16)cx, (s16)cy, endX, endY, 0x30, 0);
                    sub_08008E74(*endX, *endY, zero, frame, 3, sprite.payload, sprite.f8, sprite.f0);
                }
            }
            sub_0801A664(0x12, 2);
            sub_080003F0();
            temp_r0_2 = cnt;
            cnt += 1;
            if (temp_r0_2 > 5U) {
                goto block_62;
            }
        } else break;
        }
    } else {
block_62:
        temp_r6->flags &= 0xFF7FFFFF;
        t24_state080263B4->unk4 = (u16) (0xFEFF & t24_state080263B4->unk4);
        {
            u32 row = 0;
            struct T24State080263B4 **state = &t24_state080263B4;
            register u32 zero asm("r6") = 0;
            
            do {
                u32 col = 0;
                register u32 four asm("r0") = row << 2;
                register u32 next asm("r5") = row + 1;
                u32 rowOffset;
                
                rowOffset = four + row;
                do {
                    struct T24State080263B4 *base = *state;
                    u32 idx = col + rowOffset;
                    register u32 gridOffset asm("r7") = ((size_t)&((struct T24State080263B4 *)0)->grid);
                    
                    *((u8 *)base + gridOffset + idx) = zero;
                    col++;
                } while (col <= 4);
                row = next;
            } while (row <= 0x13);
        }
        sub_080003F0();
        sub_0801A664(0x12, 2);
        sub_08057624(3U);
    }
}
/* [StartBossRetryPortalTask] Replaces scene task+17BC, installs RunBossRetryPortal callback080263B4, allocates
 * 0x400 stack and sets termination callback0805A6A0. Semantic purpose is established by callback resource and
 * proximity/readiness behavior, not task wiring alone. Original267E6/F2
 * replacesactive17BCtaskbeforeallocating1024once;noNULLguard/retry;storeswordstack+17DC,stacktop+17CC=allocation+1020,priority46,+17E0callback5A6A0
 * then00274. Thumbfunctionpointer263B5verified.
 * Same-semanticcallbackpurposeclosedbyliteral3D3,notwiringalone;notguaranteedstartsafelyonallocationfailure. */
void sub_080267DC(void) {
    s32 *gp;
    s32 off;
    s32 base;
    void *temp_r0;

    gp = &gUnk_03005CF4;
    off = 0x17BC;
    if (sub_08000470(*gp + off) != 0) {
        sub_080003A8(*gp + off);
    }
    *(void **)(*gp + 0x17C8) = sub_080263B4;
    temp_r0 = sub_08001494(0x400);
    base = *gp;
    *(void **)(base + 0x17DC) = temp_r0;
    *(void **)(base + 0x17CC) = (void *) (temp_r0 + 0x3FC);
    *(s32 *)(base + 0x17C4) = 0x46;
    *(void **)(base + 0x17E0) = sub_0805A6A0;
    sub_08000274((M2C_UNK *) (base + off), (s32) sub_0805A6A0);
}
struct T24Net08026858 { u16 unk0, unk2; u8 pad4[3]; u8 unk7; };
struct T24Player08026858 { u8 pad0[PLAYER_FIELD(0x14)]; u16 unk14; u8 pad16[PLAYER_FIELD(0x20) - PLAYER_FIELD(0x16)]; u16 state; u8 pad22[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x22)]; u32 flags; u8 pad34[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x34)]; u32 unk8C, unk90; u8 pad94[PLAYER_FIELD(0xD8) - PLAYER_FIELD(0x94)]; u32 unkD8; u8 padDC[PLAYER_FIELD(0x148) - PLAYER_FIELD(0xDC)]; struct T24Net08026858 *net; };
struct T24Sprite08026858 { u32 f0, f4, f8, fC; u8 pad10[12]; u8 payload[15]; u8 f2B; u8 pad2C[8]; };
struct T24State08026858 { u32 f0; u16 unk4; u8 pad6[0x3A]; u32 unk40; u8 pad44[0x184]; u8 grid[100]; };
extern struct T24Player08026858 t24_players08026858[] asm("gUnk_03003CE0");
extern struct T24State08026858 *t24_state08026858 asm("gUnk_03005CF4");
extern struct { u8 pad[0x90]; u16 scene; } t24_scene08026858 asm("gUnk_03003170");
extern u16 t24_keys08026858 asm("gUnk_03001324");
extern void t24_callback08026858(void) asm("sub_08024538");
extern u8 *t24_call08007290_08026858(u32) asm("sub_08007290");
extern u32 sub_08002164(void);
extern u32 t24_call0801A638_08026858(void *) asm("sub_0801A638");
extern s32 sub_08065158(void *, u32, u32, s32, u32);
extern s32 t24_call08065370_08026858(void *, u32, u16 *, u16 *, u32) asm("sub_08065370");
extern struct DrawNode005 *sub_08008E74(s16, s16, u32, u16, u32, void *, u32, u32);
extern u32 sub_0800BC08(s32, s32, s16 *, s16 *, u32, u32);
/* [RunChaosDomainPortal] Loads text resource1403D4 (English To Chaos domain), animates portal sprite5000D
 * animation1 at (240,136) on map19. Tests proximity and replicated player readiness; after all participants
 * ready sets scene+40=0x92BC, waits08067DC8, then runs its completion path and clears transient state on
 * normal exit. Original26A16hasthesameuninitializedinitialpreservedcounterissue;26A7C/82resetafter
 * mismatch,soexactthree-scanscontractrequirespriorreset.02204()!=0
 * gatesreadinessscan;scene19ONLYgatesprompt/draw,notallpolling.
 * CF48nonzero/game+4mask100returnearly;mask10canentercompletionwithoutreadiness. */
void sub_08026858(void) {
    struct T24Sprite08026858 sprite;
    u16 frame, phase;
    s16 x, y;
    u8 *text;
    s32 active;
    u32 timer, nextCount;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r4_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r5;
    JP_ALT(s32 var_sl;, register s32 var_sl asm("sl");)
    struct T24Player08026858 *temp_r6;
    u32 temp_r0;
    u32 temp_r0_4;
    u32 temp_r1;
    u32 temp_r1_2;
    u32 temp_r2;
    u32 var_r4;
    u32 var_r5_2;
    u32 var_r7;
    u8 *temp_r4;
    struct T24Net08026858 *temp_r2_2;
    s32 cx = 0xF0, cy = 0x88;

    frame = 0;
    phase = 0;
    var_sl = 0;

    text = t24_call08007290_08026858(0x1403D4);
#ifdef REGION_JP
    temp_r6 = (struct T24Player08026858 *)(sub_080020F4() * PLAYER_SIZE + (u32)t24_players08026858);
#else
    {
        u32 index = sub_080020F4();
        u32 stride = PLAYER_SIZE;

        stride *= index;
        {
            u8 *base = (u8 *)t24_players08026858;

            temp_r6 = (struct T24Player08026858 *)(stride + (u32)base);
        }
    }
#endif

    sub_08065158(&sprite, RES_ID(0x5000D), 0xE, -1, var_sl);
    sub_08000AF0(0x1EU, sprite.fC + 0x1E0, 1U);
    sprite.f2B = 0xE;
    if (sub_0800CF48() != 0) {
        return;
    }
    temp_r1 = t24_state08026858->unk4 << 0x10;
    {
        u32 first = temp_r1 >> 0x18;
        register u32 one asm("r3");

        one = 1;

        if (first & one) {
            return;
        }
        if ((temp_r1 >> 0x14) & one) {
            goto block_57;
        }
    }

    
    do {
    goto poll_input;
retry_input:
    sub_080003F0();
poll_input:
    if (sub_0800CDF8() != 0) goto retry_input;
    if (sub_080021A8() != 0) {
        return;
    }
    x = (s16) ((u32) temp_r6->unk8C >> 8);
    y = (s16) ((u32) temp_r6->unk90 >> 8);
    if ((sub_0806569C() == 0) && (temp_r6->state != 0xE)) {
        {
            register s32 scratch asm("r3");
            s32 value;
            register s32 limit asm("r2");
            
            value = x;
            asm("" : "+r"(value), "+r"(scratch));
            limit = 0xF0;
            asm("" : "+r"(limit));
            var_r0 = value - limit;
        }
        if (var_r0 < 0) {
            var_r0 = 0 - var_r0;
        }
        if (var_r0 <= 0x17) {
            {
                register s32 scratch asm("r2");
                register s32 limit asm("r2");
                s32 value;
                
                value = y;
                asm("" : "+r"(value), "+r"(scratch));
                limit = 0x88;
                asm("" : "+r"(limit));
                var_r0_2 = value - limit;
            }
            if (var_r0_2 < 0) {
                var_r0_2 = 0 - var_r0_2;
            }
            if (var_r0_2 <= 0xF) {
                if ((sub_0800CCCC() != 0) && (t24_scene08026858.scene == 0x13)) {
                    temp_r4 = text + TEXT_HEADER;
                    sub_0801A3D0(temp_r4, (u16) (0xF - ((u32) t24_call0801A638_08026858(temp_r4) >> JP_VAL(1, 0))), 0x12);
                    temp_r2 = temp_r6->flags;
                    temp_r4_2 = 0x400 & temp_r2;
                    if (temp_r4_2 == 0) {
                        if (1 & temp_r6->unk14) {
                            temp_r6->flags = temp_r2 | 0x403;
                            sub_08067D74();
                            temp_r6->unkD8 = temp_r4_2;
                        }
                        {
                            register u32 reset asm("r3") = 0;
                            asm("" : "+r"(reset));
                            timer = reset;
                        }
                    } else {
                        temp_r0 = timer;
                        {
                            register u32 next asm("r1") = temp_r0;
                            asm("" : "+r"(next));
                            timer = next + 1;
                        }
                        if ((temp_r0 > 0x3CU) && (2 & t24_keys08026858)) {
                            temp_r6->flags = temp_r2 & 0xFFFFFBFF;
                            {
                                s32 zero = 0;

                                sub_08057328(zero, &t24_callback08026858);
                            }
                        }
                    }
                }
                var_sl = 1;
            } else {
                goto block_29;
            }
        } else {
            goto block_29;
        }
    } else {
block_29:
        if (var_sl != 0) {
            var_sl = 0;

            sub_0801A664(0x12, 2);
        }
        temp_r6->flags &= 0xFF7FFFFF;
    }
    if (sub_08002204() != 0) {
        var_r5 = 0;
        var_r4 = 0;
        nextCount = var_r7 + 1;
        goto scan_check;
scan_body:
        {
#ifdef REGION_JP
            asm("" : "+r"(var_r4)); temp_r2_2 = t24_players08026858[var_r4].net;
#else
            temp_r2_2 = t24_players08026858[var_r4].net;
#endif

            x = (s16) ((u16) temp_r2_2->unk0 >> 4);
            temp_r1_2 = (u32) (temp_r2_2->unk2 << 0x14) >> 0x14;
            y = (s16) temp_r1_2;
            var_r0_3 = x - cx;
            if (var_r0_3 < 0) {
                var_r0_3 = 0 - var_r0_3;
            }
            if (var_r0_3 <= 0x17) {
                var_r0_4 = temp_r1_2 - cy;
                if (var_r0_4 < 0) {
                    var_r0_4 = 0 - var_r0_4;
                }
                if ((var_r0_4 <= 0xF) && ((s32) (temp_r2_2->unk7 << 0x1B) < 0)) {
                    var_r5 += 1;
                }
            }
            var_r4 += 1;
        }
scan_check:
        if (var_r4 < sub_08002164()) goto scan_body;
        {
            u32 total = sub_08002164();

            var_r7 = nextCount;
            if (var_r5 != total) {
                var_r7 = 0;
            }
        }
        if (var_r7 > 2U) {
            t24_state08026858->unk40 = 0x92BC;
            goto ready_check;
ready_yield:
            sub_080003F0();
ready_check:
            if (sub_08067DC8() == 0) goto ready_yield;
            goto block_57;
        }
        goto block_51;
    }
block_51:
    t24_call08065370_08026858(&sprite, 1, &frame, &phase, 1);
    temp_r0_2 = sub_0800CC98();
    if ((temp_r0_2 == 0) && (sub_0800CCCC() != 0) && (t24_scene08026858.scene == 0x13)) {
        sub_08000AF0(0x1EU, sprite.fC + 0x1E0, 1U);
        sub_0800BC08((s16)cx, (s16)cy, &x, &y, 0x30, temp_r0_2);
        sub_08008E74(x, y, 1, frame, 3, sprite.payload, sprite.f8, sprite.f0);
    }
    sub_080003F0();
    } while (!(((u16) t24_state08026858->unk4 >> 4) & 1));
block_57:
    sub_0805865C(0x24);
    {
        register u32 cnt asm("r5") = 1;
        s16 *endX = &x;
        s16 *endY = &y;
        u32 xpos = 0xF00000;

        for (;;) {
        goto end_poll;
end_yield:
        sub_080003F0();
end_poll:
        if (sub_0800CDF8() != 0) goto end_yield;
        if (sub_080021A8() == 0) {
            t24_call08065370_08026858(&sprite, 1, &frame, &phase, 1);
            temp_r0_3 = sub_0800CC98();

            if ((temp_r0_3 == 0) && (sub_0800CCCC() != 0) && (t24_scene08026858.scene == 0x13)) {
                sub_08000AF0(0x1EU, sprite.fC + 0x1E0, 1U);
                sub_0800BC08((s16)(xpos >> 16), (s16)cy, endX, endY, 0x30, temp_r0_3);
                sub_08008E74(*endX, *endY, 1, frame, 3, sprite.payload, sprite.f8, sprite.f0);
            }
            sub_080003F0();
            temp_r0_4 = cnt;
            cnt += 1;
            if (temp_r0_4 > 0x63U) {
                sub_0800D014();
                {
                    u32 row = 0;
                    struct T24State08026858 **state = &t24_state08026858;
                    u32 zero = 0;

                    do {
                        u32 col = 0;
                        u32 four = row << 2;
                        u32 next = row + 1;
                        u32 rowOffset;

                        rowOffset = four + row;
                        do {
                            struct T24State08026858 *base = *state;
                            u32 idx = col + rowOffset;
                            register u32 gridOffset asm("r7") = ((size_t)&((struct T24State08026858 *)0)->grid);

                            *((u8 *)base + gridOffset + idx) = zero;
                            col++;
                        } while (col <= 4);
                        row = next;
                    } while (row <= 0x13);
                }
                sub_080003F0();
                sub_0801A664(0x12, 2);
                sub_0800CDAC();
                sub_08057624(3U);
                return;
            }
        } else return;
        }
    }
}
/* [StartChaosDomainPortalTask] Replaces scene task+17E4 with callback08026858 and allocated 0x400 stack.
 * Semantic role comes from callback Chaos domain prompt and map19 portal at (240,136), independently of
 * scheduler initialization. Original26C54 replaces17E4active
 * task;single1024allocationwithoutNULLguard,stores+1804allocation,+17F4stacktop+3FC,+17ECpriority46,+1808zero
 * cleanup;callback+17F0=26859Thumb. Unlike267DCnorequested5A6A0cleanup.
 * Literal3D4closesChaosdomainpurpose;noallocation-successguarantee. */
void sub_08026C54(void) {
    s32 *new_var2;
    s32 base;
    s32 p;
    int new_var;
    if (sub_08000470(gUnk_03005CF4 + 0x17E4) != 0) {
        sub_080003A8(gUnk_03005CF4 + 0x17E4);
    }
    base = gUnk_03005CF4;
    *((s32 *)(base + 0x17F0)) = (s32)sub_08026858;
    p = (s32)sub_08001494(0x400);
    new_var = 0x1804;
    base = gUnk_03005CF4;
    *((s32 *)(base + new_var)) = p;
    *((s32 *)(base + 0x17F4)) = p + 0x3FC;
    *((s32 *)(base + 0x17EC)) = 0x46;
    *((s32 *)(base + 0x1808)) = 0;
    new_var2 = &base;
    sub_08000274((*new_var2) + 0x17E4, 0);
}
struct T025SelectState { u16 f0; u8 p2[14]; u16 f10; u8 p12[36]; u16 f36; u8 p38[8]; s32 f40; u8 p44[0x71C-0x44]; s32 f71C; };
extern struct T025SelectState *t025SelectState asm("gUnk_03005CF4");
extern void t025Select(s32, s32, s32) asm("sub_08026CD0");
extern void sub_080570DC(s32);
extern void sub_0805768C();
extern void sub_080576C4();
extern s32 t025_gUnk_084F0AC0[] asm("gUnk_084F0AC0");
extern s32 t025_gUnk_084F26E4[] asm("gUnk_084F26E4");
extern s32 t025_gUnk_084F4818[] asm("gUnk_084F4818");
extern s32 t025_gUnk_084F794C[] asm("gUnk_084F794C");
extern s32 t025_gUnk_084FA298[] asm("gUnk_084FA298");
extern s32 t025_gUnk_084FD06C[] asm("gUnk_084FD06C");
extern s32 t025_gUnk_0850008C[] asm("gUnk_0850008C");
extern s32 t025_gUnk_085028BC[] asm("gUnk_085028BC");
extern s32 t025_gUnk_085060D4[] asm("gUnk_085060D4");
extern s32 t025_gUnk_08508B54[] asm("gUnk_08508B54");
extern s32 t025_gUnk_0850C6E8[] asm("gUnk_0850C6E8");
extern s32 t025_gUnk_0850D4EC[] asm("gUnk_0850D4EC");
extern s32 t025_gUnk_0850DE28[] asm("gUnk_0850DE28");
extern s32 t025_gUnk_0850EAC4[] asm("gUnk_0850EAC4");
extern s32 t025_gUnk_0850ED20[] asm("gUnk_0850ED20");
extern s32 t025_gUnk_0850F894[] asm("gUnk_0850F894");
extern s32 t025_gUnk_08510530[] asm("gUnk_08510530");
extern s32 t025_gUnk_08511538[] asm("gUnk_08511538");
extern s32 t025_gUnk_08512670[] asm("gUnk_08512670");
extern s32 t025_gUnk_08513680[] asm("gUnk_08513680");
extern s32 t025_gUnk_08514FAC[] asm("gUnk_08514FAC");
extern s32 t025_gUnk_08515FCC[] asm("gUnk_08515FCC");
extern s32 t025_gUnk_08517220[] asm("gUnk_08517220");
extern s32 t025_gUnk_0851810C[] asm("gUnk_0851810C");
/* [SelectSceneMapAreaDestination] Actual ordinary C definition is t025Select, declared at line 4270 with asm
 * alias sub_08026CD0. Narrows all three arguments to u16. Map-set 0 chooses a word from table 084F0AC0 indexed
 * by area and clears scene halfword+0x36; map-sets 1..23 choose their respective table through a shared join.
 * Stores the selected word at scene+0x71C. Calls 570DC with the zero/nonzero inverse of 0CF10, clears scene
 * halfword+0x10, then stores area as word+0x40 and map-set as halfword+0. It selects a destination, rather
 * than loading map graphics itself. */
void t025Select(s32 arg0, s32 arg1, s32 arg2) {
    s32 *var_r2;
    s32 *var_r1;
    s32 var_r1_2;
    s32 result;
    u16 temp_r2;
    u16 temp_r4;
    u16 temp_r5;

    temp_r5 = arg0;
    temp_r4 = arg1;
    temp_r2 = (u16) arg2;
    switch (temp_r2) {
    case 0:
        sub_0800BB40();
        sub_0805768C();
        break;
    case 1:
        sub_080576C4();
        sub_0800BB40();
        sub_08057624(5U);
        break;
    }
    switch ((u32) temp_r5) {
    case 0:
        sub_0800CCDC();
        t025SelectState->f71C = (s32) t025_gUnk_084F0AC0[temp_r4];
        t025SelectState->f36 = 0;
        break;
    case 1:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_084F26E4;
        goto block_32;
    case 2:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_084F4818;
        goto block_32;
    case 3:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_084F794C;
        goto block_32;
    case 4:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_084FA298;
        goto block_32;
    case 5:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_084FD06C;
        goto block_32;
    case 6:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_0850008C;
        goto block_32;
    case 7:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_085028BC;
        goto block_32;
    case 8:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_085060D4;
        goto block_32;
    case 9:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_08508B54;
        goto block_32;
    case 10:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_0850C6E8;
        goto block_32;
    case 11:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_0850D4EC;
        goto block_32;
    case 12:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_0850DE28;
        goto block_32;
    case 13:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_0850EAC4;
        goto block_32;
    case 14:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_0850ED20;
        goto block_32;
    case 15:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_0850F894;
        goto block_32;
    case 16:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_08510530;
        goto block_32;
    case 17:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_08511538;
        goto block_32;
    case 18:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_08512670;
        goto block_32;
    case 19:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_08513680;
        goto block_32;
    case 20:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_08514FAC;
        goto block_32;
    case 21:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_08515FCC;
        goto block_32;
    case 22:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_08517220;
        goto block_32;
    case 23:
        sub_0800CCEC();
        var_r1 = (s32 *)t025SelectState;
        var_r1 = (s32 *)((u32)var_r1 + 0x71C);
        var_r2 = t025_gUnk_0851810C;
block_32:
        *var_r1 = var_r2[temp_r4];
        break;
    }
    result = sub_0800CF10();
    var_r1_2 = 0;
    if (result == 0) {
        var_r1_2 = 1;
    }
    sub_080570DC(var_r1_2);
    t025SelectState->f10 = 0;
    t025SelectState->f40 = (s32) temp_r4;
    t025SelectState->f0 = temp_r5;
}
struct T025Block270 { u32 w[10]; };
struct T025Packet270 { u16 f0, f2; s32 f4; u8 p8[8]; };
struct T025Player270 { u16 unk0; u8 p2[PLAYER_FIELD(0x1C) - 2]; u16 unk1C; u8 p1E[2]; u16 unk20, unk22; u8 p24[6]; u16 unk2A; u8 p2C[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x2C)]; u32 flags; void *unk34; u8 p38[0x30]; u8 unk68; u8 p69[0x23]; struct V2W12 pos8C,pos94; u8 p9C[8]; struct V2W12 posA4; u8 pAC[0x16]; u16 unkC2,unkC4,unkC6; u8 pC8[0x80]; void *unk148; };
struct T025State270 { u16 f0,f2,f4; u8 p6[6]; u16 fC; u8 pE[2]; u16 f10; u8 p12[0x10]; u16 f22[11]; s32 f38,f3C,f40,f44,f48; u8 p4C[4]; s32 f50; u8 p54[0x18]; s32 f6C,f70; u8 p74[0x1C]; u16 f90,f92,f94; u8 p96[2]; s32 f98,f9C,fA0,fA4; u8 pA8[0xA0]; u16 f148; u8 p14A[0x5D2]; u16 *f71C; };
extern struct T025State270 *t025State270 asm("gUnk_03005CF4");
extern struct T025Player270 t025Players270[] asm("gUnk_03003CE0");
s32 sub_08009930(u16, s32);
extern void sub_08022E60(u16, s32);
extern void sub_08023F98(u16, u16);
extern void sub_080257D4(void *, s32);
extern void sub_08026338(void *);
extern void sub_080570DC(s32);
extern void sub_0805A4BC(u16 *);
extern void sub_08065838(u16, s32);
s32 sub_08068558();
struct T025Rows270 { s32 x[25]; };
extern struct T025Rows270 t025Rows270[] asm("gUnk_084B0AA0");

/* [InitializeSceneRecordAndPlayer] Waits transition idle and conditional link synchronization; selects record
 * row from scene progression counters, restores saved player/map state or installs row position/direction,
 * clears movement flags and stops map updates. Creates up to3 record-defined actors, retries map startup and
 * readiness, installs scene callbacks and waits120 signal1 waits where enabled. Host additionally walks
 * zero-terminated0x124-byte scene records and emits type4/5 items without retrying insertion. Finally sets
 * scene+0x10=1/current area, masks player flags to0x2000, synchronizes flags/attributes and resets peer
 * records. Input/index/record sentinels are not validated; waits can be unbounded. */
void sub_0802704C(s32 input) {
    u8 *flagBase;
    s32 flagOffset;
    s32 flagIndex;
    s32 *flagTarget;
    struct T025Player270 *endBase;
    s32 *endFlags;
    s32 endMask;
    struct T025Player270 *restoreBase;
    s32 restoreId;
    s32 restoreStride;
    struct T025Packet270 sp0;
    u16 *arg0;
    register s32 *temp_r1_9 asm("r1");
    s32 *temp_r2_7;
    s32 temp_r0;
    s32 temp_r0_13;
    s32 temp_r0_2;
    s32 temp_r0_5;
    s32 temp_r1;
    s32 temp_r1_5;
    s32 temp_r1_6;
    u32 entryIndex;
    u32 rowIndex;
    s32 temp_r2;
    s32 temp_r2_9;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 restoreIndex;
    s32 temp_r6;
    s32 temp_sl;
    s32 var_r6;
    u16 *var_r6_2;
    u16 temp_r0_12;
    u16 temp_r0_14;
    u16 temp_r1_7;
    u16 temp_r1_8;
    u32 var_r1;
    u32 spawnCount;
    u32 waitCount;
    u32 sendCount;
    u32 sendCount2;
    u32 playerCount;
    u32 var_r4;
    void *temp_r0_10;
    void *temp_r0_11;
    void *temp_r0_3;
    void *temp_r0_4;
    void *temp_r0_6;
    void *temp_r0_7;
    void *temp_r0_8;
    void *temp_r0_9;
    void *temp_r1_2;
    void *temp_r1_3;
    void *temp_r1_4;
    void *temp_r2_2;
    void *temp_r2_3;
    void *temp_r2_4;
    void *temp_r2_5;
    void *temp_r2_6;
    void *temp_r2_8;
    void *var_r5;

    arg0 = (u16 *)input;
    goto check_loop_2;
loop_2:
    sub_080003F0();
check_loop_2:
    if (sub_0801AAE0() == 0) goto loop_2;
    temp_sl = t025State270->f70;
    if ((sub_0800CF10() == 0) && (t025State270->f70 != 4)) {
        if (sub_0800CB9C() != 0) {
            goto check_loop_8;
loop_8:
            sub_080003F0();
check_loop_8:
            if (sub_08067C18() == 0) goto loop_8;
            goto check_loop_11;
loop_11:
            sub_080003F0();
check_loop_11:
            if (sub_08067C08() == 0) goto loop_11;
            sub_08067BF8();
            sub_08002298(0x12C);
        }
        if (sub_08002204() != 0) {
            sub_08057624(5U);
        }
        sub_08022E60(t025State270->f0, 0);
    }
#ifdef REGION_JP
    {
        s32 jpF40 = t025State270->f40;
        if (jpF40 == 0) {
            t025State270->f44 = jpF40;
        }
    }
#else
    temp_r0 = t025State270->f40;
    if (temp_r0 == 0) {
        t025State270->f44 = temp_r0;
    }
#endif
    temp_r2 = t025State270->f44;
    if (temp_r2 != 0) {
        t025State270->f22[*arg0] = (s16) temp_r2;
    }
    entryIndex = *arg0;
    var_r5 = (u8 *)arg0 + (((u16) (t025State270->f22[entryIndex] - 1) * 0x24) + 4);
    sub_08056F8C();
    t025State270->f4 = (u16) (0xFFEF & t025State270->f4);
    sub_0800CCEC();
    temp_r0_2 = sub_0800CF10();
    if (temp_r0_2 == 0) {
        temp_r1 = t025State270->f70;
        if (temp_r1 == 4) {
            t025State270->f38 = (s32) t025State270->f98;
            t025State270->f3C = (s32) t025State270->f98;
#if defined(REGION_USA) || defined(REGION_JP)
            t025Players270[sub_080020F4()].posA4 = M2C_FIELD(t025State270, struct V2W12 *, 0xA0);
#else
            restoreId = sub_080020F4();
            restoreBase = t025Players270;
            restoreStride = PLAYER_SIZE;
            temp_r2_4 = (u8 *)restoreBase + restoreId * restoreStride;
            M2C_FIELD(temp_r2_4, struct V2W12 *, 0xA4) = M2C_FIELD(t025State270, struct V2W12 *, 0xA0);
#endif
            temp_r4_3 = sub_080020F4();
            t025Players270[temp_r4_3].pos8C = t025Players270[sub_080020F4()].posA4;
            restoreIndex = sub_080020F4();
            t025Players270[restoreIndex].pos94 = t025Players270[sub_080020F4()].posA4;
            t025Players270[sub_080020F4()].unkC4 = (u16) t025State270->f90;
            t025Players270[sub_080020F4()].unkC2 = (u16) t025State270->f92;
            t025Players270[sub_080020F4()].unkC6 = (u16) t025State270->f94;
            t025Players270[sub_080020F4()].unk20 = (s16) temp_r0_2;
            restoreIndex = 0;
            do {
                var_r6 = restoreIndex * 40;
                temp_r1_2 = (void *)(var_r6 + (u32)t025Players270[sub_080020F4()].unk34);
                temp_r0_8 = (void *)t025State270 + var_r6;
                M2C_FIELD(temp_r1_2, struct T025Block270 *, 0) = M2C_FIELD(temp_r0_8, struct T025Block270 *, 0x44C);
                restoreIndex += 1;
            } while (restoreIndex <= 7U);
            t025State270->f50 = sub_08057C0C();
            t025State270->f70 = 0;
            gUnk_03003478 = t025State270->f9C;
            t025State270->f4 = (u16) t025State270->f148;
            t025State270->f38 = (s32) t025State270->f98;
            sub_0800CDE4();
            sub_0800CE54();
        } else {
            if ((t025State270->f0 == 0xD) || (temp_r1 != 3)) {
                sub_0805D518();
            }
            if (*arg0 == 7) {
                t025State270->f4 = (u16) (8 | t025State270->f4);
                goto check_loop_33;
loop_33:
                sub_080003F0();
check_loop_33:
                if (sub_08068558() == 0) goto loop_33;
            } else {
                t025State270->f4 = (u16) (0xFFF7 & t025State270->f4);
            }
            temp_r0_5 = sub_0800D154();
            if (temp_r0_5 == 0) {
                t025State270->f38 = temp_r0_5;
                t025State270->f3C = temp_r0_5;
            } else {
                sub_0800D140();
            }
            sub_0800D140();
            t025Players270[sub_080020F4()].pos8C.x = M2C_FIELD(var_r5, u16 *, 0x0) << 0xB;
            t025Players270[sub_080020F4()].pos8C.y = M2C_FIELD(var_r5, u16 *, 0x2) << 0xB;
            t025Players270[sub_080020F4()].pos94.x = M2C_FIELD(var_r5, u16 *, 0x0) << 0xB;
            t025Players270[sub_080020F4()].pos94.y = M2C_FIELD(var_r5, u16 *, 0x2) << 0xB;
            t025Players270[sub_080020F4()].unk1C = (u16) M2C_FIELD(var_r5, u16 *, 0x4);
        }
        sub_080570DC(1);
        sub_080583EC();
        temp_r1_5 = t025State270->f40;
        if (temp_r1_5 == 0) {
            t025State270->f6C = temp_r1_5;
        }
        t025Players270[sub_080020F4()].unk20 = 0;
    } else {
        temp_r6 = t025Players270[sub_080020F4()].posA4.x;
        if ((temp_r6 == -1) && (t025Players270[sub_080020F4()].posA4.y == temp_r6)) {
            t025Players270[sub_080020F4()].pos8C.x = M2C_FIELD(var_r5, u16 *, 0x0) << 0xB;
            t025Players270[sub_080020F4()].pos8C.y = M2C_FIELD(var_r5, u16 *, 0x2) << 0xB;
            t025Players270[sub_080020F4()].pos94.x = M2C_FIELD(var_r5, u16 *, 0x0) << 0xB;
            t025Players270[sub_080020F4()].pos94.y = M2C_FIELD(var_r5, u16 *, 0x2) << 0xB;
            t025Players270[sub_080020F4()].unk1C = (u16) M2C_FIELD(var_r5, u16 *, 0x4);
        } else {
            temp_r4 = sub_080020F4();
            t025Players270[temp_r4].pos8C = t025Players270[sub_080020F4()].posA4;
            temp_r4_2 = sub_080020F4();
            t025Players270[temp_r4_2].pos94 = t025Players270[sub_080020F4()].posA4;
        }
        t025Players270[sub_080020F4()].unk1C = 0;
        t025Players270[sub_080020F4()].unk20 = 0xC;
        t025Players270[sub_080020F4()].unk22 = 2;
        sub_080570DC(0);
    }
#ifdef REGION_JP
    { u32 jpI = sub_080020F4(); u8 *jpB = (u8 *)t025Players270; jpI *= PLAYER_SIZE; jpB += PLAYER_FIELD(0x30); flagTarget = (s32 *)(jpI + (u32)jpB); }
#else
    flagIndex = sub_080020F4();
    flagBase = (u8 *)t025Players270;
    flagOffset = PLAYER_SIZE;
    flagOffset *= flagIndex;
    flagBase += PLAYER_FIELD(0x30);
    flagTarget = (s32 *)(flagOffset + (u32)flagBase);
#endif
    *flagTarget &= 0xFFFFFBFF;
    sub_0800BB40();
    if (((sub_0800CF10() == 0) && (temp_r0_12 = t025State270->f0, (temp_r0_12 != 0xB)) && (temp_r0_12 != 0xC)) || (t025State270->f70 == 3)) {
        spawnCount = 1;
        do {
            entryIndex = *arg0;
            rowIndex = (u16)(t025State270->f22[entryIndex] - 1);
            temp_r3 = spawnCount * 8;
            temp_r1_6 = rowIndex * 0x24;
            temp_r2_8 = (u8 *)arg0 + (temp_r3 + temp_r1_6);
            if (M2C_FIELD(temp_r2_8, u16 *, 0x8) == 0xFFFF) {
                sub_08026338(temp_r1_6 + 4 + (u8 *)arg0 + temp_r3);
                sub_0800CD9C();
            } else if (M2C_FIELD(temp_r2_8, u16 *, 0x4) != 0) {
                sub_080257D4((u8 *)arg0 + ((u16)(t025State270->f22[*arg0] - 1) * 0x24 + 4) + spawnCount * 8, spawnCount - 1);
            }
            spawnCount += 1;
        } while (spawnCount <= 3U);
    }
    while (sub_08009930(t025State270->f0, t025State270->f40) == 0) {
        sub_080003F0();
    }
    goto check_loop_63;
loop_63:
    sub_080003F0();
check_loop_63:
    if (sub_0800BA6C() == 0) goto loop_63;
    if ((sub_0800CF10() == 0) || (t025State270->f70 == 3)) {
        if ((sub_0800CDC0() == 0) && (M2C_FIELD(t025State270, u32 *, 0) != 0x1000B)) {
            sub_0805A4BC(arg0);
        } else {
            t025State270->f48 = 0;
        }
    }
    if ((sub_0800CF10() == 0) || (t025State270->f70 == 3)) {
        if (((sub_0800CDC0() == 0) && (t025State270->f0 != 0xB)) || ((u32) t025State270->f0 > 0xEU)) {
            t025State270->fC = 0;
            sub_08023F98(t025State270->f0, (u16) t025State270->f40);
            waitCount = 0;
            do {
                sub_080003F0();
                waitCount += 1;
            } while (waitCount <= 0x77U);
        }
        t025State270->f70 = 0;
    }
    if ((sub_0800CF10() == 0) && (sub_0800CB9C() != 0)) {
        goto check_loop_82;
loop_82:
        sub_080003F0();
check_loop_82:
        if (sub_08067C18() == 0) goto loop_82;
        goto check_loop_85;
loop_85:
        sub_080003F0();
check_loop_85:
        if (sub_08067C08() == 0) goto loop_85;
        sub_08067BF8();
    }
    if ((sub_08002204() != 0) && (temp_sl != 3) && (temp_sl != 4)) {
        temp_r0_13 = sub_0800CF10();
        if (temp_r0_13 == 0) {
            sp0.f4 = temp_r0_13;
            sp0.f0 = 1;
            var_r6_2 = t025State270->f71C;
            if (*var_r6_2 != 0) {
                do {
                    temp_r0_14 = *var_r6_2;
                    switch (temp_r0_14) {
                    case 4:
                        var_r1 = 0;
                        do {
                            var_r5 = (u8 *)var_r6_2 + ((var_r1 * 0x24) + 4);
                            for (sendCount = 0; sendCount <= 3U; sendCount++, var_r5 += 8) {
                            temp_r1_7 = M2C_FIELD(var_r5, u16 *, 0x4);
                            if (temp_r1_7 != 0) {
                                sp0.f2 = temp_r1_7;
                                sub_08066520(M2C_FIELD(var_r5, u16 *, 0x0) << 0xB, M2C_FIELD(var_r5, u16 *, 0x2) << 0xB, (u16) t025State270->f40, (u32 *)&sp0);
                            }
                            }
                            var_r1 += 1;
                        } while (var_r1 <= 7U);
                        break;
                    case 5:
                        var_r5 = (u8 *)var_r6_2 + (((u16) (t025State270->f22[5] - 1) * 0x24) + 4);
                        for (sendCount2 = 0; sendCount2 <= 3U; sendCount2++, var_r5 += 8) {
                            temp_r1_8 = M2C_FIELD(var_r5, u16 *, 0x4);
                            if (temp_r1_8 != 0) {
                                sp0.f2 = temp_r1_8;
                                sub_08066520(M2C_FIELD(var_r5, u16 *, 0x0) << 0xB, M2C_FIELD(var_r5, u16 *, 0x2) << 0xB, (u16) t025State270->f40, (u32 *)&sp0);
                            }
                        }

                        break;
                    }
                    var_r6_2 = (u16 *)((u8 *)var_r6_2 + 0x124);
                } while (*var_r6_2 != 0);
            }
        }
    }
    var_r1 = t025Rows270[t025State270->f0 - 1].x[t025State270->f40];
    if (var_r1 != 0) {
        sub_08057328(0, var_r1);
    }
    sub_0800CEFC();
    sub_0800D108();
    t025State270->f10 = 1;
    t025State270->f2 = (s16) t025State270->f40;
#ifdef REGION_JP
    { u32 jpI = sub_080020F4(); endBase = t025Players270; jpI *= PLAYER_SIZE; endFlags = (s32 *)&endBase->flags; temp_r1_9 = (s32 *)(jpI + (u32)endFlags); }
#else
    temp_r0 = sub_080020F4();
    endBase = t025Players270;
    temp_r1 = temp_r0 * PLAYER_SIZE;
    endFlags = (s32 *)&endBase->flags;
    temp_r1_9 = (s32 *)(temp_r1 + (u32)endFlags);
#endif
    temp_r0 = *temp_r1_9;
    endMask = 0x2000;
    *temp_r1_9 = temp_r0 & endMask;
    endBase[sub_080020F4()].unk2A = (s16) t025State270->f40;
    if (!(*(s32 *)((u32)endFlags + sub_080020F4() * PLAYER_SIZE) & endMask)) {
        endBase[sub_080020F4()].unk68 = 1;
    }
    sub_08015C38();
    sub_0806617C();
    sub_08067D74();
#ifdef REGION_JP
    {
    for (waitCount = 0; waitCount < sub_08002164(); waitCount++) {
        if (!(((u32) (M2C_FIELD(t025Players270[waitCount].unk148, u8 *, 4) << 0x1A) >> 0x1A) & 0x20))
            sub_08065838(t025Players270[waitCount].unk0, 0x78);
    } }
#else
    playerCount = 0;
    goto check_loop_115;
loop_115:
    {
        if (!(((u32) (M2C_FIELD(t025Players270[playerCount].unk148, u8 *, 4) << 0x1A) >> 0x1A) & 0x20)) {

            sub_08065838(t025Players270[playerCount].unk0, 0x78);
        }
        playerCount += 1;
    }
check_loop_115:
    if (playerCount < sub_08002164()) goto loop_115;
#endif
    if (sub_0800CB9C() != 0) {
        sub_08002298(0x50);
    }
    sub_08068384();
}

struct T025Packet277 { u16 f0, f2; s32 f4; u8 p8[8]; };
struct T025Player277 { u8 p0[PLAYER_FIELD(0x2C)]; u16 unk2C, unk2E; u8 p30[PLAYER_FIELD(0xA4) - (PLAYER_FIELD(0x2F) + 1)]; s32 unkA4, unkA8; u8 pAC[PLAYER_SIZE - PLAYER_FIELD(0xAC)]; };
extern struct T025Player277 t025Players277[] asm("gUnk_03003CE0");
struct T025State277 { u16 f0; u8 p2[2]; u16 f4; u8 p6[6]; u16 fC; u8 pE[2]; u16 f10; u8 p12[10]; u16 f1C; u8 p1E[4]; u16 f22[11]; s32 f38, f3C, f40, f44, f48; u8 p4C[0x71C-0x4C]; u16 *f71C; };
extern struct T025State277 *t025State277 asm("gUnk_03005CF4");
extern void sub_08023684(u16, s32, s32);
extern void sub_08023F98(u16, u16);
extern void sub_080257D4(void *, s32);
extern void sub_08026338(void *);
extern void sub_0805A4BC(u16 *);
struct T025Rows277 { s32 x[25]; };
extern struct T025Rows277 t025Rows277[] asm("gUnk_084B0AA0");
extern s32 t025Table277[] asm("gUnk_084B0AA0");
/* [ReloadPeerSceneRecordActors] Locks peer-scene update, waits two link barriers, preserves scene record-list
 * pointer, updates peer map/area, chooses last type1/7 record if present, deactivates non-retained field
 * items, clears scene flags/progress and player saved position, and creates3 row-defined actors when allowed.
 * Retries peer map loading/readiness, initializes scene callbacks, optional120 signal1 waits, repeats link
 * barriers, and host emits type4/5 record items without retry. Restores saved record pointer and unlocks peer
 * update on normal completion. No timeout/failure cleanup. */
void sub_080277E0(u16 *arg0) {
    struct T025Packet277 sp0;
    u16 *sp10;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 temp_r2;
    s32 temp_r3;
    s32 var_r5;
    struct T025Player277 *temp_r9;
    u16 *var_r5_2;
    u16 *var_r6;
    u16 temp_r0;
    u16 temp_r0_3;
    u16 temp_r1_2;
    u16 temp_r1_3;
    u32 var_r1;
    u32 tableBase;
    u32 entryIndex;
    u32 rowIndex;
    u32 var_r4;
    u32 var_r6_2;
    u32 var_r6_3;
    void *temp_r2_2;
    void *var_r4_3;
    void *var_r4_4;

    var_r6 = arg0;
    temp_r9 = &t025Players277[sub_080020F4()];
    sub_0800D070();
    goto check_loop_2;
loop_2:
    sub_080003F0();
check_loop_2:
    if (sub_08067C18() == 0) goto loop_2;
    goto check_loop_5;
loop_5:
    sub_080003F0();
check_loop_5:
    if (sub_08067C08() == 0) goto loop_5;
    sub_08067BF8();
    sub_08002298(0x12C);
    if (sub_08002204() != 0) {
        sub_08057624(5U);
    }
    sp10 = t025State277->f71C;
    if ((t025State277->f10 == 0) || (t025State277->f1C == 0)) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    sub_08023684(temp_r9->unk2E, t025State277->f40, 1);
    if (var_r5 == 0) {
        t025State277->f10 = 1U;
        t025State277->f1C = 1U;
    }
    var_r5_2 = t025State277->f71C;
    if (*var_r5_2 != 0) {
        do {
            temp_r0 = *var_r5_2;
            if ((temp_r0 == 1) || (temp_r0 == 7)) {
                var_r6 = var_r5_2;
            }
            var_r5_2 = (u16 *)((u8 *)var_r5_2 + 0x124);
        } while (*var_r5_2 != 0);
    }
    sub_0805D518();
    temp_r2 = t025State277->f44;
    if (temp_r2 != 0) {
        t025State277->f22[*var_r6] = (s16) temp_r2;
    }
    sub_08056F8C();
    t025State277->f4 &= 0xFFEF;
    t025State277->f4 &= 0xFFF7;
    t025State277->f38 = 0;
    t025State277->f3C = 0;
    temp_r9->unkA4 = -1;
    temp_r9->unkA8 = -1;
    temp_r9->unk2C = (u16) t025State277->f40;
    sub_0800CCDC();
    if (*var_r6 == 7) {
        t025State277->f4 = (u16) (t025State277->f4 | 8);
        goto check_loop_25;
loop_25:
        sub_080003F0();
check_loop_25:
        if (sub_08068558() == 0) goto loop_25;
    } else {
        t025State277->f4 = (u16) (0xFFF7 & t025State277->f4);
    }
    if (t025State277->f0 != 0xB) {
        var_r4 = 1;
        do {
            entryIndex = *var_r6;
            rowIndex = (u16)(t025State277->f22[entryIndex] - 1);
            temp_r3 = var_r4 * 8;
            temp_r1 = rowIndex * 0x24;
            temp_r2_2 = (u8 *)var_r6 + (temp_r3 + temp_r1);
            if (M2C_FIELD(temp_r2_2, u16 *, 0x8) == 0xFFFF) {
                sub_08026338((u8 *)var_r6 + (temp_r1 + 4) + temp_r3);
                sub_0800CD9C();
            } else if (M2C_FIELD(temp_r2_2, u16 *, 0x4) != 0) {
                sub_080257D4((u8 *)var_r6 + ((u16)(t025State277->f22[*var_r6] - 1) * 0x24 + 4) + var_r4 * 8, var_r4 - 1);
            }
            var_r4 += 1;
        } while (var_r4 <= 3U);
    }
    goto check_loop_37;
loop_37:
    sub_080003F0();
check_loop_37:
    if (sub_0800BAC4(temp_r9->unk2E, temp_r9->unk2C) == 0) goto loop_37;
    goto check_loop_40;
loop_40:
    sub_080003F0();
check_loop_40:
    if (sub_0800BA6C() == 0) goto loop_40;
    if ((sub_0800CDC0() == 0) && (temp_r9->unk2E != 0xB)) {
        sub_0805A4BC(var_r6);
    } else {
        t025State277->f48 = 0;
    }
    temp_r0_2 = sub_0800CDC0();
    if ((temp_r0_2 == 0) && (t025State277->f0 != 0xB)) {
        t025State277->fC = (s16) temp_r0_2;
        sub_08023F98(temp_r9->unk2E, temp_r9->unk2C);
        var_r4 = 0;
        do {
            sub_080003F0();
            var_r4 += 1;
        } while (var_r4 <= 0x77U);
    }
    goto check_loop_51;
loop_51:
    sub_080003F0();
check_loop_51:
    if (sub_08067C18() == 0) goto loop_51;
    goto check_loop_54;
loop_54:
    sub_080003F0();
check_loop_54:
    if (sub_08067C08() == 0) goto loop_54;
    sub_08067BF8();
    if (sub_08002204() != 0) {
        sp0.f4 = 0;
        sp0.f0 = 1;
        var_r5_2 = t025State277->f71C;
        if (*var_r5_2 != 0) {
            do {
                temp_r0_3 = *var_r5_2;
                switch (temp_r0_3) {
                case 4:
                    var_r1 = 0;
                    do {
                        var_r4_3 = (u8 *)var_r5_2 + ((var_r1 * 0x24) + 4);
                        var_r6_2 = 0;
loop_63:
                        temp_r1_2 = M2C_FIELD(var_r4_3, u16 *, 0x4);
                        if (temp_r1_2 != 0) {
                            sp0.f2 = temp_r1_2;
                            sub_08066520(M2C_FIELD(var_r4_3, u16 *, 0x0) << 0xB, M2C_FIELD(var_r4_3, u16 *, 0x2) << 0xB, (u16) t025State277->f40, (u32 *)&sp0);
                        }
                        var_r6_2 += 1;
                        var_r4_3 += 8;
                        if (var_r6_2 <= 3U) {
                            goto loop_63;
                        }
                        var_r1 += 1;
                    } while (var_r1 <= 7U);
                    break;
                case 5:
                    var_r4_4 = (u8 *)var_r5_2 + (((u16) (t025State277->f22[5] - 1) * 0x24) + 4);
                    var_r6_3 = 0;
                    do {
                        temp_r1_3 = M2C_FIELD(var_r4_4, u16 *, 0x4);
                        if (temp_r1_3 != 0) {
                            sp0.f2 = temp_r1_3;
                            sub_08066520(M2C_FIELD(var_r4_4, u16 *, 0x0) << 0xB, M2C_FIELD(var_r4_4, u16 *, 0x2) << 0xB, (u16) t025State277->f40, (u32 *)&sp0);
                        }
                        var_r6_3 += 1;
                        var_r4_4 += 8;
                    } while (var_r6_3 <= 3U);
                    break;
                }
                var_r5_2 = (u16 *)((u8 *)var_r5_2 + 0x124);
            } while (*var_r5_2 != 0);
        }
    }
    tableBase = (u32)t025Table277;
    var_r1 = t025Rows277[temp_r9->unk2E - 1].x[temp_r9->unk2C];
    if (var_r1 != 0) {
        sub_08057328(0, var_r1);
    }
    if (sub_0800CB9C() != 0) {
        sub_08002298(0x50);
    }
    t025State277->f71C = sp10;
    sub_0800D084();
}


struct T025State { u8 pad0[4]; u16 flags; u8 pad6[10]; u16 f10; u8 pad12[18]; u16 f24; u8 pad26[10]; u16 f30; u8 pad32[4]; u16 f36; };
extern struct T025State *t025State asm("gUnk_03005CF4");
extern void sub_0802704C(s32);
extern u32 sub_08057BD0();
extern u32 sub_08057C6C(s32);
extern u32 sub_08057CAC(s32);
/* [HandlePairedLevelEncounterExit] Initial scene state invokes scene setup and marks encounter active; scene
 * flagbit4 then triggers destination selection, clears encounter activity/flagbit4, sets exit mode3 and marks
 * progression. Levels15/16 additionally enable the opposite world-map destination and call57CAC for current
 * level; default invokes57BD0 with its live input unspecified by the C prototype. Clears player flagbit1/state
 * and schedules scene reinitialization, always returning zero. */
s32 sub_08027B50(s32 arg0) {
    s32 *p;
    s32 level;
    s32 *flags;
    s32 offset;
    struct Player *base;
    if (t025State->f10 == 0) {
        sub_0802704C(arg0);
        sub_0800CD9C();
    } else if ((t025State->flags >> 4) & 1) {
        sub_08026CD0(0, 2, 0);
        sub_0800CDAC();
        t025State->flags &= 0xFFEF;
        t025State->f36 = 3;
        switch (gUnk_03003170.curLevel) {
        case 15:
            sub_08057BD0(15);
            sub_08057C6C(16);
            level = 15;
            break;
        case 16:
            sub_08057BD0(16);
            sub_08057C6C(15);
            level = 16;
            break;
        default:
            sub_08057BD0();
            goto skip;
        }
        sub_08057CAC(level);
skip:
#ifdef REGION_JP
        {register u32 idx asm("r1"); register u8 *pp asm("r0");
        idx = sub_080020F4();
        base = gUnk_03003CE0;
        idx *= PLAYER_SIZE;
        pp = (u8 *)&base->flags;
        idx += (u32)pp;
        *(s32 *)idx &= ~2;}
#else
        level = sub_080020F4();
        base = gUnk_03003CE0;
        offset = PLAYER_SIZE * level;
        flags = (s32 *)&base->flags;
        p = (s32 *)(offset + (u32)flags);
        *p &= ~2;
#endif
        base[sub_080020F4()].state = 0;
        t025State->f10 = 0;
        t025State->f30 = 1;
        t025State->f24 = 1;
    }
    return 0;
}
struct T025Packet27C { u16 f0, f2; u32 rest[3]; };
struct T025Resource27C {
#if defined(REGION_USA) || defined(REGION_JP)
    u8 names[0x174];
#endif
    u16 f0; u8 p2[4]; u8 f6, f7; u16 f8; u8 pA[6]; u16 f10; u8 p12[14]; };
struct T025Effect27C { struct V2W12 pos; u16 f8, fA, fC, fE, f10, f12, f14, f16, f18, f1A, f1C; u8 p1E[2]; struct T025Resource27C *res; };
struct T025Entry27C { u16 x, y, kind, spawn; };
struct T025Group27C { struct T025Entry27C e[4]; u32 tail; };
struct T025Config27C { s32 f0, f4, f8, fC; };
struct T025Slot27C { u16 h; u8 b; u8 c; };
struct T025World27C {
    u16 f0; u16 f2; u16 f4; u8 p6[0x2E]; u16 f34; u8 p36[0x12]; u32 f48; u8 p4C[0x10]; u8 f5C[0x104];
    struct V2W12 pos160[10]; u8 p1B0[0x7C]; u8 active22C[10]; u8 p236[0x356];
    struct T025Effect27C effects[10]; u8 p6F4[0x1E4C - 0x6F4]; u32 f1E4C; struct T025Slot27C f1E50[4];
};
struct T025Sprite27C { u32 f0; u32 f4; u8 *f8; u32 fC; u8 p10[0xC]; u8 f1C[0x18]; };
struct T025Player27C { u8 p0[PLAYER_FIELD(0x2C)]; u16 f2C; u8 p2E[PLAYER_SIZE - PLAYER_FIELD(0x2D) - 1]; };
extern struct T025World27C *t025World27C asm("gUnk_03005CF4");
/* Records indexed from 1: the table proper starts 0x10 after gUnk_0849E770. */
extern u8 t025ResourceData27C[] asm("gUnk_0849E770");
#define t025Resources27C ((struct T025Resource27C *)(t025ResourceData27C + 0x10) - 1)
extern struct T025Config27C t025Configs27C[] asm("gUnk_084B1860");
extern struct T025Player27C t025Players27C[] asm("gUnk_03003CE0");
extern s32 t025Init27C(void *, s32, s32, s32, s32) asm("sub_08065158");
extern void t025Hide27C(u32, u32, u32, u32, s32) asm("sub_0800AEF4");
extern u32 t025Position27C(s32, s32, s16 *, s16 *, s32, s32) asm("sub_0800BC08");
extern s32 t025Draw27C(s32, s32, u32, u32, u32, void *, u8 *, u32) asm("sub_08007870");
extern u32 t025Item27C(void *, u32, u32) asm("sub_0805C4FC");
extern void t025Effects27C(u16 *) asm("sub_08027C1C");

/* [RunRecordDefinedDestructibleSprites] Scans zero-terminated0x124-byte scene records for type8 groups and
 * type9 row groups. Initializes sprite/effect records from nonzero entries, restoring saved positions/states
 * when present and choosing the selected type9 row. Runs their state0/10/12/11 animation and visibility
 * lifecycle, changing to destruction animation when depleted, invoking map-region visibility changes and
 * authority-gated item spawn requests with admission retries. Saves positions/states each iteration, processes
 * and clears effect event records, and yields until scene flag16 or no records. Final cleanup clears ten saved
 * states/positions and invokes the lifecycle-end helper. */
void t025Effects27C(u16 *arg0)
{
    struct T025Sprite27C sprites[10];
    struct T025Packet27C packet;
    s16 screenX, screenY;
    s32 sound;
    u32 groups;
    u32 rows;
    u32 count;
    s32 spawns;
    struct T025Group27C *rowGroup;
    s32 mode;
    struct T025Group27C *nextGroup;
    u16 *rec;
    struct T025Group27C *group;
    struct T025Entry27C *entry;
    struct T025Effect27C *eff;
    struct T025Effect27C *next;
    struct T025Resource27C *res;
    u32 i;
    u32 g;
    u32 j;
    u32 v;
    s32 t;
    u16 state;
    u8 z;
    u8 shade;
    u32 k;
    u32 w;
    s32 x, y;
    u32 zr;
    struct T025Group27C *end;

    asm("" ::: "r5");
    rec = arg0;
    groups = 0;
    rows = 0;
    spawns = 0;
    while (rec[0] != 0) {
        switch (rec[0]) {
        case 8:
            group = (struct T025Group27C *)(rec + 2);
            groups = rec[1];
            break;
        case 9:
            rowGroup = (struct T025Group27C *)(rec + 2);
            rows = rec[1];
            break;
        }
        rec = (u16 *)((u8 *)rec + 0x124);
    }

    eff = t025World27C->effects;
    i = 0;
    for (g = 0; g < groups; ) {
        j = 0;
        g++;
        nextGroup = group + 1;
        do {
            entry = &group->e[j];
            if (entry->kind != 0) {
                if (t025World27C->pos160[i].x == 0) {
                    eff->pos.x = entry->x << 11;
                    eff->pos.y = entry->y << 11;
                } else {
                    eff->pos = t025World27C->pos160[i];
                }
#if defined(REGION_USA) || defined(REGION_JP)
                eff->res = &t025Resources27C[entry->kind];
                eff->f10 = eff->res->f0 * 3;
#else
                res = &t025Resources27C[entry->kind];
                eff->res = res;
                eff->f10 = res->f0 * 3;
#endif
                eff->f16 = entry->spawn;
#if defined(REGION_USA) || defined(REGION_JP)
                if (eff->res->f8 > 1)
                    t025Init27C(&sprites[i], t025Configs27C[eff->res->f8].f0, 0xD, 1, 0);
#else
                if (res->f8 > 1)
                    t025Init27C(&sprites[i], t025Configs27C[res->f8].f0, 0xD, 1, 0);
#endif
                else
#if defined(REGION_USA) || defined(REGION_JP)
                    t025Init27C(&sprites[i], t025Configs27C[eff->res->f8].f0, 0xD, -1, 0);
#else
                    t025Init27C(&sprites[i], t025Configs27C[res->f8].f0, 0xD, -1, 0);
#endif
                eff->f14 = t025World27C->active22C[i];
                eff->f8 = t025Configs27C[eff->res->f8].f4;
                eff->fA = 0;
                eff->fC = 0;
                eff->fE = 0;
                eff->f18 = 1;
                eff->f1A = t025Configs27C[eff->res->f8].f8;
                eff->f1C = t025Configs27C[eff->res->f8].fC;
                if (eff->f16 != 0)
                    spawns++;
                eff++;
                i++;
                if (sub_0800CDC0() != 0 && i == sub_08002164())
                    goto group_done;
            }
            j++;
        } while (j <= 3);
    group_done:
        group = nextGroup;
    }

    if (rows != 0) {
        rowGroup += (u16)(t025World27C->f34 - 1);
        
        /* Outer region with a back-edge that cse2 folds away: loop.c hoists
           the config-table invariants out of it, so they land before
           `entry = rowGroup->e` and the zero (zr) like in the ROM. */
        do {
        row_outer:
            entry = rowGroup->e;
            zr = 0;
        row_loop:
            if (entry->kind != 0) {
                if (t025World27C->pos160[i].x == 0) {
                    eff->pos.x = entry->x << 11;
                    eff->pos.y = entry->y << 11;
                } else {
                    eff->pos = t025World27C->pos160[i];
                }
#if defined(REGION_USA) || defined(REGION_JP)
                eff->res = &t025Resources27C[entry->kind];
                eff->f10 = eff->res->f0 * 3;
#else
                res = &t025Resources27C[entry->kind];
                eff->res = res;
                eff->f10 = res->f0 * 3;
#endif
                eff->f16 = entry->spawn;
#if defined(REGION_USA) || defined(REGION_JP)
                if (eff->res->f8 > 1)
                    t025Init27C(&sprites[i], t025Configs27C[eff->res->f8].f0, 0xD, 1, 0);
#else
                if (res->f8 > 1)
                    t025Init27C(&sprites[i], t025Configs27C[res->f8].f0, 0xD, 1, 0);
#endif
                else
#if defined(REGION_USA) || defined(REGION_JP)
                    t025Init27C(&sprites[i], t025Configs27C[eff->res->f8].f0, 0xD, -1, 0);
#else
                    t025Init27C(&sprites[i], t025Configs27C[res->f8].f0, 0xD, -1, 0);
#endif
                eff->f14 = t025World27C->active22C[i];
                eff->f8 = t025Configs27C[eff->res->f8].f4;
#if defined(REGION_USA) || defined(REGION_JP)
                eff->fA = 0;
                eff->fC = 0;
                eff->fE = 0;
#else
                eff->fA = zr;
                eff->fC = zr;
                eff->fE = zr;
#endif
                eff->f18 = 1;
                eff->f1A = t025Configs27C[eff->res->f8].f8;
                eff->f1C = t025Configs27C[eff->res->f8].fC;
                if (eff->f16 != 0)
                    spawns++;
                eff++;
                i++;
            }
            entry++;
            /* Opaque copy keeps GCSE from hoisting rowGroup + 24. */
            end = rowGroup;
            asm("" : "+r"(end));
            if (entry <= &end->e[3])
                goto row_loop;
            /* Loop notes stop cse1 from folding the test below; cse2 does. */
            do {  } while (0);
            if (entry <= &end->e[3]) {
                asm("" : "+r"(zr));
                goto row_outer;
            }
        } while (0);
    }

    t025World27C->f48 = count = i;
    t025World27C->f1E4C = 0;
    g = 0;
    do {
        t025World27C->f1E50[g].b = 0;
        t025World27C->f1E50[g].h = 0;
        g++;
    } while (g <= 3);
    if (spawns != 0)
        sub_08056FCC();

    if (!((t025World27C->f4 >> 4) & 1) && count != 0) {
        for (;;) {
            eff = t025World27C->effects;
            sound = 0;
            g = 0;
            goto effect_test;
        effect_loop:
            /* r0 live across the World load moves its reload to r1, like the ROM. */
            {
                register u32 q asm("r0");
                struct T025World27C *w;
                asm("" : "=r"(q));
                w = t025World27C;
                asm("" : : "r"(q));
                w->pos160[g] = eff->pos;
            }
            {
                u8 *act = t025World27C->active22C;
                act[g] = eff->f14;
            }
            state = eff->f14;
            if (state != 0)
                next = eff + 1;
            switch (state) {
            case 0:
                eff->f8 = t025Configs27C[eff->res->f8].f4;
                mode = 1;
                next = eff + 1;
                break;
            case 10:
                *(&eff->f8) = t025Configs27C[eff->res->f8].f4 + 1;
                mode = 0;
                if (eff->fE == 0)
                    break;
                if (eff->f10 == 0) {
                    if (eff->f16 != 0) {
                        while (sub_08068558() == 0)
                            sub_080003F0();
                        {
                            register struct T025World27C *wp asm("r0") = t025World27C;
                            register u16 v asm("r2") = wp->f4;
                            wp->f4 = v | 8;
                        }
                    }
                    t025Hide27C((u32)(eff->pos.x << 8) >> 16, (u32)(eff->pos.y << 8) >> 16, eff->f1A, eff->f1C, 0);
                    eff->f18 = 0;
                    eff->f14 = 0xC;
                    eff->fA = 0;
                    eff->fC = 0;
                    if (sub_0800CCCC() == 0) {
                        switch (eff->res->f7) {
                        case 0:
                            sub_0805865C(0x22);
                            break;
                        case 1:
                            sub_0805865C(0x23);
                            break;
                        case 2:
                            sub_0805865C(0x2B);
                            break;
                        }
                    }
                    if (sub_08002204() == 0)
                        break;
                    if (t025World27C->f0 != 0xB) {
                        if (sub_0800CE30() != 0)
                            v = eff->res->f10 + 0x32;
                        else
                            v = eff->res->f10;
                        if (eff->res->f10 == 0)
                            v = 0;
                        if (t025Item27C(&packet, v, eff->f12) != 0) {
                        if (gUnk_03003170.curLevel > 10 && packet.f0 == 9) {
                            packet.f0 = 1;
                            packet.f2 = 1;
                        }
                        if (sub_0800CCCC() != 0) {
                            while (x = eff->pos.x, y = eff->pos.y,
                                   sub_08066520(x, y, t025Players27C[sub_080020F4()].f2C, (u32 *)&packet) == 0)
                                sub_080003F0();
                        } else {
                            while (sub_08066520(eff->pos.x, eff->pos.y, gUnk_03003170.f90, (u32 *)&packet) == 0)
                                sub_080003F0();
                        }
                        }
                    } else {
                        while (sub_08066490(eff->pos.x, eff->pos.y, (u32 *)t025World27C->f5C) == 0)
                            sub_080003F0();
                    }
                } else {
                    eff->f14 = mode;
                }
                break;
            case 12:
                res = eff->res;
                z = res->f6 & 0x80;
                if (z != 0) {
                    eff->f8 = t025Configs27C[res->f8].f4 + 2;
                } else {
#if defined(REGION_USA) || defined(REGION_JP)
                    t025Init27C(&sprites[g], RES_ID(0x50053), 0xD, -1, z);
#else
                    t025Init27C(&sprites[g], 0x50053, 0xD, -1, z);
#endif
                    eff->f8 = 6;
                }
                mode = 0;
                state = eff->fE;
                asm("" : "+r"(eff));
                next = eff + 1;
                asm("" : : "r"(next));
                if (state != 0)
                    eff->f14 = 0xB;
                break;
            case 11:
                if ((w = eff->f18) != 0)
                    goto effect_next;
                t025Hide27C((u32)(eff->pos.x << 8) >> 16, (u32)(eff->pos.y << 8) >> 16, eff->f1A, eff->f1C, w);
                goto effect_idle;
            }
            eff->fE = sub_08065370(&sprites[g], eff->f8, (s32)&eff->fA, (s32)&eff->fC, (s16)mode);
            if (sub_0800CC98() == 0 && sub_0800CCCC() == 0 && (t = sub_0800CD8C()) == 0 && sub_0800BA6C() != 0) {
                if (eff->f18 != 0) {
                    t025Hide27C((u32)(eff->pos.x << 8) >> 16, (u32)(eff->pos.y << 8) >> 16, eff->f1A, eff->f1C, 1);
                    eff->f18 = t;
                }
                if (sound == 0 && eff->res->f8 > 5) {
                    sound = 1;
                    sub_08000AF0(0x1D, (void *)(sprites[g].fC + 0x1A0), 1);
                } else {
                    sound = 0;
                }
                shade = sub_0800BC44(eff->pos.x >> 8, eff->pos.y >> 8, 0);
                t025Position27C((eff->pos.x << 8) >> 16, (eff->pos.y << 8) >> 16, &screenX, &screenY, 0x30, 0);
                t025Draw27C(screenX, screenY, eff->f8, eff->fA, shade, sprites[g].f1C, sprites[g].f8, sprites[g].f0);
            } else {
            effect_idle:
                eff->f18 = 1;
            }
        effect_next:
            g++;
            eff = next;
        effect_test:
            if (g < count)
                goto effect_loop;
            sub_08066404();
            t025World27C->f1E4C = 0;
            g = 0;
            do {
                t025World27C->f1E50[g].b = 0;
                t025World27C->f1E50[g].h = 0;
                g++;
            } while (g <= 3);
            sub_080003F0();
            if (((t025World27C->f4 >> 4) & 1) || count == 0)
                goto main_done;
        }
    }

main_done:
    k = 0;
    do {
    reset_loop:
        t025World27C->active22C[k] = 0;
        t025World27C->pos160[k].x = 0;
        t025World27C->pos160[k].y = 0;
        if (++k <= 9)
            goto reset_loop;
        sub_08056FE0();
    } while (0);
}

struct E8368 { u16 h; u8 a; u8 c; };
struct GS8368 { u8 pad[0x1E4C]; u32 cnt; struct E8368 e[11]; };
extern struct GS8368 *gGS8368 asm("gUnk_03005CF4");
/* [AppendSceneObjectDamageRecord] Complete matching body and original28368..283C4 read. If unsigned
 * scene-state count+1E4C exceeds10 returns silently. Otherwise appends one four-byte record at+1E50+count*4:
 * low16 second argument at+0, low8 first argument at+2, low8 third argument at+3; increments count. Capacity
 * is11 records. Does not apply damage itself, clear the queue, validate object index or acknowledge
 * transmission. */
void sub_08028368(u32 a, u32 b, u32 c)
{
    if (gGS8368->cnt > 10)
        return;
    gGS8368->e[gGS8368->cnt].a = a;
    gGS8368->e[gGS8368->cnt].c = c;
    gGS8368->e[gGS8368->cnt].h = b;
    gGS8368->cnt++;
}
struct Ent0283C4 { s32 key; s32 sub; s32 count; };
extern struct Ent0283C4 ents0283C4[3] asm("gUnk_03005D00");
extern u32 mask0283C4 asm("gUnk_03005CFC");
/* Find the slot holding (key, sub) and bump its count, else claim a free slot; ids are 4..6. */
/* [AcquireSharedObjectPaletteSlot] Searches the three active 12-byte registry records at 03005D00, from index
 * 2 down to 0, for a matching full 32-bit key and zero-extended u16 secondary selector. A match increments its
 * 32-bit reference count with wrapping and returns index+4. Otherwise searches inactive slots in the same
 * descending order, writes key/selector/count 1, sets the corresponding bit in 03005CFC and returns handle
 * 4..6; exhaustion returns 65535. It neither uploads palette data nor validates the key against resources. A
 * wrapped zero count remains associated with an active bitmap bit; the separate lookup helper rejects such a
 * zero count. */
u16 sub_080283C4(s32 key, u16 sub)
{
    s32 i;

    for (i = 2; i >= 0; i--) {
        if ((mask0283C4 & (1 << i)) && ents0283C4[i].key == key && ents0283C4[i].sub == sub) {
            ents0283C4[i].count++;
            return i + 4;
        }
    }
    for (i = 2; i >= 0; i--) {
        if (!(mask0283C4 & (1 << i))) {
            ents0283C4[i].key = key;
            ents0283C4[i].sub = sub;
            ents0283C4[i].count = 1;
            mask0283C4 |= 1 << i;
            return i + 4;
        }
    }
    return 0xFFFF;
}
/* [ReleaseSharedObjectPaletteSlot] Narrows the handle calculation to u16(handle-4), forms a bitmap bit and
 * acts only when that bit is set. For the corresponding registry record, an unsigned count greater than 1 is
 * decremented; a count 0 or 1 clears all three words and the active bit. It does not erase uploaded palette
 * colors or free a heap allocation. No explicit handle 4..6 range check precedes the shift/index calculation,
 * so this contract does not promise a general invalid-handle validator. */
void sub_08028498(u16 arg0)
{
  u32 *flagp;
  u32 mask;
  u32 flags;
  u32 *tbl;
  u32 off;
  u16 idx;
  idx = arg0 - 4;
  flagp = &gUnk_03005CFC;
  mask = 1 << idx;
  flags = *flagp;
  if (flags & mask)
  {
    tbl = &gUnk_03005D00;
    off = (idx * 3) * 4;
    if ((*((u32 *) ((((u8 *) (&gUnk_03005D00)) + off) + 8))) <= 1)
    {
      *((u32 *) (((u8 *) tbl) + off)) = 0;
      *((u32 *) ((((u8 *) (&gUnk_03005D00)) + off) + 4)) = 0;
      *((u32 *) ((((u8 *) (&gUnk_03005D00)) + off) + 8)) = 0;
      *flagp = flags & (~mask);
    }
    else
    {
      *((u32 *) ((((u8 *) (&gUnk_03005D00)) + off) + 8)) = (*((u32 *) ((((u8 *) (&gUnk_03005D00)) + off) + 8))) - 1;
    }
  }
}
struct Anim0284F4 { s32 w0, w4, w8; u8 *graphics; u8 p10[12]; u8 data[24]; };
struct Size0284F4 { u16 w, h; };
struct Pt0284F4 { s32 x, y; };
struct Ent0284F4 {
    u32 id;
    u32 f4;
    s32 pos[2];
    u8 p10[8];
    u32 f18[3];
    u16 f24, f26, f28, f2A, f2C, f2E, f30, f32, f34, f36, f38, f3A;
    u32 f3C;
    u16 f40, f42;
    u32 f44;
};
struct Kind0284F4 { u32 res; u32 kind; };
struct Ply0284F4 { u8 p0[PLAYER_FIELD(0x14)]; u16 f14; u8 p16[PLAYER_FIELD(0x1C) - PLAYER_FIELD(0x16)]; s16 dir; u8 p1E[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x1E)]; u32 f30; u8 p34[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x34)]; struct Pt0284F4 pos; u8 p94[PLAYER_SIZE - PLAYER_FIELD(0x94)]; };
struct State0284F4 { u8 p0[4]; u16 f4; };
struct Loc0284F4 { s16 sx, sy; u16 u, v; struct Pt0284F4 pos; struct Size0284F4 size; s32 done; };
extern struct Kind0284F4 kinds0284F4[] asm("gUnk_084B19F0");
extern struct Ply0284F4 players0284F4[] asm("gUnk_03003CE0");
extern struct State0284F4 *state0284F4 asm("gUnk_03005CF4");
extern s16 dirs0284F4[] asm("gUnk_0849E730");
extern s16 offs0284F4[] asm("gUnk_080B9704");
extern s32 animInit0284F4(struct Anim0284F4 *, u32, s32, s32, s32) asm("sub_08065158");
extern s32 animStep0284F4(struct Anim0284F4 *, u32, u16 *, u16 *, u32) asm("sub_08065370");
extern void animDraw0284F4(struct Anim0284F4 *, s32, s32, u32, u32) asm("sub_08065230");
extern u16 slot0284F4(s32, u32) asm("sub_080283C4");
extern s32 overlap0284F4(s32 *, struct Pt0284F4 *, u32 *, struct Size0284F4 *) asm("sub_08021FE0");
extern void *hit0284F4(u32, u32) asm("sub_0805A58C");
extern u32 toScreen0284F4(s16, s16, s16 *, s16 *, u32, s32) asm("sub_0800BC08");
extern s32 draw0284F4(s32, s32, u32, u32, u32, void *, s32, s32) asm("sub_08007870");
extern void pal0284F4(u32, const void *, u32) asm("sub_08000AF0");
extern u32 prio0284F4(s32, s32, s32) asm("sub_0800BC44");

/* Run an animated map object until its state reaches 4: player overlap
 * triggers its callback, it is drawn every frame with an optional overlay. */
void sub_080284F4_v(struct Ent0284F4 *e) asm("sub_080284F4");
/* [TaskAnimateInteractiveSceneObject] Runs the animated scene-object task installed by the object
 * constructors. At entry, changes startup word+0x3C to 2, splits the kind word into a low 16 resource-table
 * index and high 16 initial animation, initializes animation resources and obtains a shared palette handle
 * where required. Each loop can start the object callback when the local player presses A, the forward-offset
 * player hitbox overlaps, the callback pointer is nonzero, scene interaction bit 7 is clear and the player
 * flags permit it. It advances the main animation unless scene bit 9 is set and computes world draw
 * coordinates/order. */
void sub_080284F4_v(struct Ent0284F4 *e)
{
    struct Anim0284F4 animA;
    struct Anim0284F4 animB;
    s16 sx, sy;
    u16 u, v;
    struct Pt0284F4 pos;
    struct Size0284F4 size;
    s32 done;
    struct Ply0284F4 *p;
    u32 kind;
    u8 pr;

    e->f3C = 2;
    e->f44 = 0;
    e->f36 = 0;
    e->f38 = 0;
    e->f2E = 0;
    e->f30 = 0;
    e->f2C = e->f24 = e->f4 >> 16;
    e->f34 = 1;
    e->f4 &= 0xFFFF;
    e->f28 = 0;
    e->f26 = 0;
    e->f42 = 0;
    size.w = 16;
    size.h = 16;
    p = &players0284F4[sub_080020F4()];
    done = 0;
    v = 0;
    u = done;
    animInit0284F4(&animA, kinds0284F4[e->f4].res, 4, -1, done);
    if (kinds0284F4[e->f4].kind != 3) {
        while ((e->f40 = slot0284F4(100, (u16)kinds0284F4[e->f4].kind)) == 0xFFFF)
            sub_080003F0();
    } else {
        e->f40 = done;
    }
    animA.data[kinds0284F4[e->f4].kind] = e->f40;
    animInit0284F4(&animB, RES_ID(0x50010), e->f40, -1, 0);
    while (e->f36 != 4) {
        if (!(p->f30 & 0x2000) && (p->f14 & 1) && !(u8)((state0284F4->f4 >> 7) & 1) && e->f44 != 0) {
            pos = p->pos;
            pos.x += offs0284F4[dirs0284F4[p->dir] * 16 + 64] << 4;
            pos.y += offs0284F4[dirs0284F4[p->dir] * 16] << 4;
            if (overlap0284F4(e->pos, &pos, e->f18, &size))
                hit0284F4(e->id, e->f44);
        }
        switch (e->f36) {
        case 0:
            break;
        case 2:
            break;
        case 3:
            e->f36 = 0;
            e->f2C = e->f38 + e->f24;
            break;
        }
        if (!(state0284F4->f4 & 0x200))
            e->f32 = animStep0284F4(&animA, e->f2C, &e->f2E, &e->f30, e->f34);
        pr = prio0284F4(e->pos[0] >> 8, e->pos[1] >> 8, sub_0800CCCC());
        toScreen0284F4(e->pos[0] >> 8, e->pos[1] >> 8, &sx, &sy, 0x30, sub_0800CCCC());
        if (sub_0800CC98() == 0 && sub_0800CD34() == 0) {
            kind = kinds0284F4[e->f4].kind;
            if (kind != 3 && !(state0284F4->f4 & 0x200))
                pal0284F4(e->f40 + 0x10, animA.graphics + kind * 32, 1);
            draw0284F4(sx, sy, e->f2C, e->f2E, pr, animA.data, animA.w8, animA.w0);
            if (e->f42 != 0) {
                if (done)
                    done = 0;
                if (animStep0284F4(&animB, e->f42, &u, &v, 0)) {
                    e->f42 = 0;
                    u = 0;
                    v = 0;
                    done = 1;
                } else {
                    animDraw0284F4(&animB, sx, sy - 0x20, e->f42, u);
                }
            }
        }
        sub_080003F0();
    }
    e->id = 0;
}
struct Pos028830 { u16 x; u16 y; };
struct Ply028830 { u8 pad0[PLAYER_FIELD(0x148)]; struct Pos028830 *pos; };
struct Box028830 { s32 a, b; };
struct Arg028830 { struct Box028830 box; u32 c; s32 d, e; };
extern struct Ply028830 players028830[] asm("gUnk_03003CE0");
extern s32 overlap028830(s32 *, struct Box028830 *, s32 *, u32 *) asm("sub_08021FE0");
extern s32 done028830(s32, s32) asm("sub_08057328");
/* Optionally wait until no player overlaps the area, then wait until one
 * does and fire the area's callback. */
void sub_08028830_v(struct Arg028830 *arg, s32 waitClear) asm("sub_08028830");
/* [TaskStartSceneCallbackOnAnyPlayerAreaEntry] Copies target Q8 x/y, packed u16 box dimensions, callback and
 * callback argument before waiting. For indices below the repeatedly queried participant count 02164, follows
 * each runtime player record+0x148 (base 03003E28, stride 0x14C) and forms point coordinates
 * x=(load16(state)>>4)<<8 and y=(load16(state+2)&0xFFF)<<8. With nonzero mode, completes whole scans without
 * short-circuiting, always yields after a scan and repeats while any overlap was seen. It then scans for any
 * overlapping participant, starts 57328(argument, callback) on the first hit and returns; otherwise yields and
 * restarts. Mode0 can dispatch without an initial wait. */
void sub_08028830_v(struct Arg028830 *arg, s32 waitClear)
{
    s32 pos[2];
    struct Box028830 box;
    s32 zero;
    u32 c;
    s32 d, e;
    u32 i;
    s32 hit;

    zero = 0;
    box = arg->box;
    c = arg->c;
    d = arg->d;
    e = arg->e;
    if (waitClear) {
        do {
            hit = 0;
            for (i = 0; i < sub_08002164(); i++) {
                pos[0] = (players028830[i].pos->x >> 4) << 8;
                pos[1] = (u32)(players028830[i].pos->y << 20) >> 12;
                if (overlap028830(pos, &box, &zero, &c))
                    hit = 1;
            }
            sub_080003F0();
        } while (hit);
    }
    for (;;) {
        for (i = 0; i < sub_08002164(); i++) {
            struct Pos028830 *p = players028830[i].pos;
            pos[0] = (p->x >> 4) << 8;
            pos[1] = (u32)(p->y << 20) >> 12;
            if (overlap028830(pos, &box, &zero, &c))
                goto found;
        }
        sub_080003F0();
    }
found:
    done028830(e, d);
}
/* [CancelSceneTaskPools] Complete matching body and original28918..289C0 read. Captures current scheduler task
 * via0048C. For scene task pools at scene-state+E34 and+12E4, each30 controls with stride28hex, skips the
 * captured current task and calls003A8 for scheduled controls. Then scans15 actor slots at+7A4, stride70hex,
 * querying/cancelling embedded task+48. Clears03005CF0 after the loops. Third loop compares stale R4, left at
 * previous pool end+1794, against current task instead of comparing the actor task; no universal
 * except-current protection, finite return or full cleanup guarantee is claimed. */
void sub_08028918(void) {
    s32 keep;
    s32 p;
    s32 q;
    u32 i;

    keep = sub_0800048C();
    p = gUnk_03005CF4 + 0xE34;
    i = 0;
    do {
        if (p != keep) {
            if (sub_08000470(p)) {
                sub_080003A8(p);
            }
        }
        i++;
        p += 0x28;
    } while (i <= 0x1D);
    p = gUnk_03005CF4 + 0x12E4;
    i = 0;
    do {
        if (p != keep) {
            if (sub_08000470(p)) {
                sub_080003A8(p);
            }
        }
        i++;
        p += 0x28;
    } while (i <= 0x1D);
    q = gUnk_03005CF4 + 0x7A4;
    i = 0;
    do {
        if (p != keep) {
            if (sub_08000470(q + 0x48)) {
                sub_080003A8(q + 0x48);
            }
        }
        i++;
        q += 0x70;
    } while (i <= 0xE);
    gUnk_03005CF0 = 0;
}
struct Task0289C0 { u32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24; };
struct Actor0289C0 { u32 id; s32 kind; s32 x, y; u8 p10[0x2C]; u32 state; u8 p40[8]; struct Task0289C0 task; };
struct State0289C0 { u8 p0[0x4C]; u32 nextId; u8 p50[4]; u32 mask; u8 p58[0x74C]; struct Actor0289C0 actors[15]; };
extern struct State0289C0 *state0289C0 asm("gUnk_03005CF4");
extern void actorMain0289C0(void) asm("sub_080284F4");
extern void actorEnd0289C0(void) asm("sub_0805A780");
/* Spawn an actor of the given kind at (x, y) and wait for it to leave state 1. */
/* [SpawnSceneObjectAndWaitForStartupStateChange] Performs the same lowest-free-slot construction for callback
 * 284F4 and destructor 5A780, with a one-shot unchecked 0x400-byte stack allocation. Saves the object ID after
 * starting the task, then searches the 15 records for that ID and waits on scheduler signal 1 while the
 * matched record word+0x3C equals 1. This does not establish completed resource/palette initialization:
 * callback 284F4 changes that word to 2 at task entry before setup. A full pool selects ID 0 for the lookup
 * instead of returning immediately. If the ID search finds no record, it yields once, sets the record base to
 * zero and still reads through that base at+0x3C; it does not rescan or provide a clean checked-failure
 * return. */
s32 sub_080289C0(s32 kind, s32 x, s32 y)
{
    struct Actor0289C0 *a;
    struct Task0289C0 *t;
    struct Actor0289C0 *p;
    u32 j;
    u32 i;
    u32 id;
    u32 mem;

    a = state0289C0->actors;
    i = 0;
    t = &state0289C0->actors[0].task;
    goto test;
next:
    i++;
    a++;
    t = &a->task;
test:
    if (i > 14)
        goto none;
    if (sub_08000470((u32)t))
        goto next;
    state0289C0->mask |= 1 << i;
    a->id = state0289C0->nextId;
    state0289C0->nextId++;
    a->kind = kind;
    a->state = 1;
    a->x = x << 8;
    a->y = y << 8;
    a->task.f8 = 0x3C;
    mem = (u32)sub_08001494(0x400);
    a->task.f20 = mem;
    a->task.fC = (u32)actorMain0289C0;
    a->task.f10 = mem + 0x3FC;
    a->task.f24 = (u32)actorEnd0289C0;
    sub_08000274(t, a);
    id = a->id;
    goto find;
none:
    id = 0;
    goto find;
found:
    a = p;
    goto wait;
find:
    p = state0289C0->actors;
    j = 0;
    do {
        if (p->id == id)
            goto found;
        j++;
        p++;
    } while (j <= 14);
    sub_080003F0();
    a = NULL;
wait:
    while (a->state == 1)
        sub_080003F0();
    return id;
}
