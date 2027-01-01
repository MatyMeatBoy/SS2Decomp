#include "global.h"
extern void sub_08065424();
extern void sub_080009F8();

extern u8 gUnk_03005C60[];
extern u32 gUnk_03005CA0[];
void sub_0801A7AC(void);

extern u16 gUnk_03005C94;
extern u16 gUnk_03005C54;
extern u8 gUnk_03005C40[20];
extern u8 gUnk_03005740[];
extern const u8 gUnk_080B9AD0[];

struct T015Rect { u32 x:16; u32 y:16; };
struct T015Pos { u16 x, y; u8 flags:6; u8 rest:2; };
struct T015Player { u8 pad[PLAYER_FIELD(0x148)]; struct T015Pos *pos; };
extern struct T015Player T015Players[] asm("gUnk_03003CE0");
extern s32 T015Test(s32 *, void *, s32 *, u32 *) asm("sub_08021FE0");
/* [IsSpawnPositionInAnyPlayerActivationBox] Tests the supplied Q8 position against the packed positions of all
 * participants reported by 02164. Skips only participants whose packed flags byte+4 includes mask 0x20. Uses a
 * 480x320 box centered on each player and a 32x32 box centered on the supplied position, decoding packet x/y
 * as 12-bit unsigned pixels shifted8. Accumulates a Boolean across the full scan rather than returning on the
 * first match. No health, pose, player+0x68 group or local/remote filter is added; this is not a
 * radial-distance or visible-screen test. */
s32 sub_08017F7C(void *arg0)
{
    s32 pos[2];
    s32 size;
    u32 rect;
    s32 found;
    struct T015Player *p;
    u32 count, i;
    register u32 temp asm("r0");
    u32 mask1 = 0xFFFF0000;
    register u32 mask2 asm("r2") = 0xFFFF;
    
    size = 0x014001E0;
    temp = (rect & mask1) | 0x20;
    
    temp = (temp & mask2) | 0x200000;
    
    rect = temp;
    found = 0;
    count = sub_08002164();
    p = T015Players;
    for (i = 0; i < count; i++, p++) {
        if (!(((u32)(p->pos->flags << 26) >> 26) & 0x20)) {
            pos[0] = (p->pos->x >> 4) << 8;
            pos[1] = ((u32)p->pos->y << 20) >> 12;
            if (T015Test(pos, arg0, &size, &rect)) found = 1;
        }
    }
    return found;
}






struct T015LPollPlayer { u8 pad[PLAYER_FIELD(0x2C)]; u16 field2C; };
extern struct T015LPollPlayer T015L_poll_players[] asm("gUnk_03003CE0");
struct T015LActor { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; u8 padA[0x2]; u16 fC; u16 fE; u8 pad10[0x4]; s32 f14; s32 f18; s32 f1C; s32 f20; u8 pad24[0xC]; s32 f30; s32 f34; u8 pad38[0x4]; s32 f3C; u8 pad40[0x2]; s16 f42; s16 f44; u8 pad46[0x4]; s16 f4A; s32 f4C; s32 f50; s32 f54; u8 pad58[0x2]; u16 f5A; s16 f5C; s16 f5E; s16 f60; u16 f62; u16 f64; u16 f66; u16 f68; s16 f6A; s16 f6C; u16 f6E; u16 f70; u16 f72; u16 f74; u8 pad76[0x6]; u16 f7C; u16 f7E; s16 f80; s16 f82; u8 f84; u8 pad85[0x1]; u8 f86; u8 pad87[0x1]; u16 f88; u8 pad8A[0x14A]; s16 f1D4; s16 f1D6; u8 pad1D8[0x4]; s8 f1DC; u8 pad1DD[0x1F]; u8 f1FC; u8 f1FD; u8 f1FE; u8 pad1FF[0x2]; u8 f201; u8 pad202[ENEMY_FIELD(0x226) - 0x202]; u8 f226; u8 pad227[0x1]; u16 f228; u8 pad22A[0xB6]; };
struct T015LAnim { s32 f0,f4,f8,fC,f10,f14,f18; s8 data[24]; };
struct T015LStack { u32 packet[4]; struct T015LAnim main,auxA,auxB,base; s16 x,y; u16 step; s16 state; u16 phase,phase2; s32 rng; };
#define T015L_FIELD(p,t,o) (*(t)((u8 *)(p)+(o)))
extern s32 T015L_sub_08007870(s16, s16, u16, u16, u32, void *, u32, u32) asm("sub_08007870");
extern u32 T015L_sub_0800BC08(s32, s32, s16 *, void *, s32, void *) asm("sub_0800BC08");
extern void T015L_sub_08015DE0(s32 *, s32) asm("sub_08015DE0");
extern u16 T015L_sub_08016E04(u16, u16) asm("sub_08016E04");
extern void T015L_sub_08016F28(void *) asm("sub_08016F28");
extern void T015L_sub_08017C6C(void *) asm("sub_08017C6C");
extern s32 T015L_sub_08017EC8(void *) asm("sub_08017EC8");
extern u16 T015L_sub_08019CE8(void *) asm("sub_08019CE8");
extern void T015L_sub_0801A120(void *, s32, s16) asm("sub_0801A120");
extern void T015L_sub_0801C8F0(void *) asm("sub_0801C8F0");
extern void T015L_sub_08020680(void *) asm("sub_08020680");
extern void T015L_sub_080571A4(u8, u8, s32) asm("sub_080571A4");
extern s32 T015L_sub_0805C620(void *, u32 *) asm("sub_0805C620");
extern void T015L_sub_0806171C(void *, s32) asm("sub_0806171C");
extern s32 T015L_sub_08065158(s32 *, s32, s32, s32, s32) asm("sub_08065158");
extern s32 T015L_sub_08067CA8(u16) asm("sub_08067CA8");
extern s32 T015L_sub_08067E60(u16) asm("sub_08067E60");
extern void T015L_sub_0807386C(s32, s32, s16, s32, s32) asm("sub_0807386C");
extern void T015L_sub_08077D04(u16, s16) asm("sub_08077D04");
extern void T015L_sub_0807854C(u16, s16) asm("sub_0807854C");
extern void T015L_sub_08078B24(u16, s16) asm("sub_08078B24");
extern u8 T015L_gUnk_08479140[] asm("gUnk_08479140");
extern u8 T015L_gUnk_0848FA0C[] asm("gUnk_0848FA0C");
struct T015LData { u8 pName[ENEMY_DATA_FIELD(0)]; s16 f0; u8 p2[2]; s16 f4; s16 f6; s16 f8; u8 pA[0x16]; u16 f20; u8 p22[4]; u8 f26; u8 p27[0x1D]; u8 f44; s8 f45; s8 f46; u8 p47[0x8D]; u16 fD4; u16 fD6; };
struct T015LAnimDef { u32 a; u8 p4[0x28]; u32 b; u8 p30[0x28]; };
struct T015LScale { u32 a, b, c; };
extern struct T015LAnimDef T015L_anims[] asm("gUnk_08479140");
extern struct T015LScale T015L_scales[] asm("gUnk_0848FA0C");
struct T015LPl { u16 f0; u8 p2[PLAYER_FIELD(0x30) - 2]; u32 f30; u8 p34[0x92]; u16 fC6; u8 pC8[0x84]; };
extern struct T015LPl T015L_players[] asm("gUnk_03003CE0");
#define T015L_DRAW ((void (*)(s32, s32, u16, u16, u32, void *, u32, u32))T015L_sub_08007870)
#define T015L_F7A T015L_FIELD(arg0, u16 *, 0x7A)
#define T015L_STATE (*(u16 *)gUnk_03005CF4)
/* [TaskUpdateAndRenderEnemyActor] Matched enemy constructor 1641C installs 1801C as the task callback in fixed
 * controls 03004220 and starts it with the selected 0x2E0-byte enemy actor from 030056F4. It sets the
 * corresponding 030056FC actor bit and copies a 0xD8-byte definition to actor+0x204 beforehand. This
 * independently anchors the input as an enemy actor pointer rather than relying on the large draft type names. */
void sub_0801801C(struct T015LActor *arg0) {
    struct T015LStack stack;
    u32 shift;
    u32 zero;
    s32 local104;
    u32 local108;
    u32 local10C;
    s32 local110;
    u16 local114;
    struct T015LData *sp118;
    s32 local11C;
    u16 local120;
    s32 local124;
    u16 local128;
    s32 local12C;
    u32 failureLimit015;
    u32 count;
    s32 dir;
    u8 bg;
    s16 v;
    s32 h;
    struct T015LAnim *anim;
    u16 w;
#if defined(REGION_USA) || defined(REGION_JP)
    u32 nul;
#endif
    register s32 st asm("r2"); /* ROM loads the switch value straight into r2 */

    sp118 = (struct T015LData *)((u8 *)arg0 + 0x204);
    local10C = arg0->fC;
    failureLimit015 = 0xFFFF;
    while ((local114 = T015L_sub_08016E04(sp118->fD4, sp118->fD6)) == failureLimit015) {
        arg0->fC = 0xB;
        if (sub_0800CB78() != 0 || sub_08056E90() != 0) {
            gUnk_030056FC &= ~(1 << arg0->f0);
            T015L_sub_080571A4(arg0->f86, arg0->f84, 1);
            return;
        }
        sub_080003F0();
    }
    arg0->fC = local10C;
    local10C = 0xFFFF;
    {
    struct T015LAnim *pb;
    {
    register u32 blk asm("r6");
    
    T015L_sub_08065158(&stack.base.f0, RES_ID(0x50010), 0, -1, 0);
    T015L_sub_08065158(&stack.auxA.f0, RES_ID(0x5008C), 0, -1, 0);
    pb = &stack.auxB;
    T015L_sub_08065158(&pb->f0, RES_ID(0x5008B), 0, -1, 0);
    asm("" : : "r"(blk));
    }
    if (sub_0800CCCC() == 0 && sub_0800CC98() == 0)
        sub_08000AF0(0x17, (void *)stack.auxA.fC, 2);
    asm("" : : "g"(pb));
    }
    {
        struct T015LAnim *aux = &stack.auxA;
        aux->data[0] = 7;
        aux->data[1] = 8;
        aux = &stack.auxB;
        aux->data[0] = 7;
        aux->data[1] = 8;
    }
    arg0->f68 = arg0->f8;
    arg0->f6C = 0;
    arg0->f6A = 0;
    local108 = 0xFFFF;
    arg0->f64 = 0x1E;
    arg0->f66 = 0;
    switch (arg0->fC) {
    case 14:
        local11C = 1;
        arg0->f1DC = 0;
        break;
    case 15:
        local11C = 0;
        arg0->f1DC = 0;
        break;
    case 0:
        local11C = 0;
        arg0->f1DC = 2;
        break;
    }
    switch (arg0->f226) {
    case 4: case 5: case 6: case 7:
        arg0->f1DC = 0;
    }
    {
    register u32 blk asm("r6");
    asm("" : "=r"(blk));
    local120 = 0xFFFF;
    arg0->f74 = 1;
    arg0->f44 = 0;
    arg0->f6 = 0;
    arg0->f4 = 0;
    arg0->f42 = 0;
    arg0->f44 = 0;
    {
#if defined(REGION_USA) || defined(REGION_JP)
    struct { s16 v; } *p60;
#endif
    u32 off;
    stack.state = 0;
    do { stack.step = 0; } while (0);
#if defined(REGION_USA) || defined(REGION_JP)
    do { p60 = (void *)&arg0->f60; p60->v = 0xFFC4; } while (0);
#else
    do { arg0->f60 = 0xFFC4; } while (0);
#endif
    arg0->f4C = 0;
    local104 = 0;
    arg0->f4A = 0;
    arg0->f54 = local120;
    local12C = 1;
    do { stack.phase2 = local104; } while (0);
    stack.phase = local104;
    do { stack.rng = local104; } while (0);
    do { count = sub_08002164(); } while (0);
    sp118->f6 = (u32)(sp118->f6 * *(u32 *)((u8 *)T015L_scales + (off = count * 3, off <<= 2))) / 100;
    if (count > 1)
        sp118->f0 = (u32)((sp118->f0 + 2) * *(u32 *)(off + (u8 *)&T015L_scales[0].b)) / 100;
    }
    asm("" : : "r"(blk));
    }
#if defined(REGION_USA) || defined(REGION_JP)
    asm("" : "=g"(sp118) : "0"(sp118));
#endif
    arg0->f5C = arg0->f1D6 = sp118->f6 * 3;
    arg0->f5E = arg0->f1D4 = ((sp118->f4 << 1) * 4 + (sp118->f4 << 1)) * 2;
    local124 = 1;

    zero = 0;
    asm("" : : "g"(zero));
    while (sub_0800CB78() == 0 && !(T015L_F7A & 1) && sub_08056E90() == 0) {
        arg0->f74++;
        if (sub_0800CB9C() != 0 && sub_08002204() != 0) {
            if ((s16)arg0->f60++ > 300) {
                sub_080663A4(arg0->f0);
                arg0->f60 = 0;
            }
        }
        if (arg0->f228 == 0xFFFF) {
            T015L_sub_08020680(arg0);
            if (arg0->f74 > sp118->f20)
                arg0->f50++;
        }
        h = sub_08065AE8();
        if (h == 0) {
            T015L_sub_0801C8F0(arg0);
            T015L_sub_08016F28(arg0);
            if ((u16)(arg0->f62 - 9) <= 1) {
                arg0->f4 = h;
                arg0->f6 = h;
            }
        } else {
            arg0->f4 = 0;
            arg0->f6 = 0;
        }
        switch (*(volatile u16 *)&arg0->fC) {
        case 0:
            dir = 0;
            if (arg0->f4 & 0x40)
                dir = 5;
            else if (arg0->f4 & 0x80)
                dir = 1;
            if (arg0->f4 & 0x20) {
                if (dir == 5)
                    dir = 4;
                else if (dir == 1)
                    dir = 2;
                else
                    dir = 3;
            } else if (arg0->f4 & 0x10) {
                if (dir == 5)
                    dir = 6;
                else if (dir == 1)
                    dir = 8;
                else
                    dir = 7;
            }
            if (arg0->f1FD == 0xE)
                if (arg0->f1FE == 2)
                    arg0->f74 = sp118->f20 + 1;
            if ((arg0->f6 & 1) && arg0->f74 > sp118->f20) {
                arg0->fC = 2;
                arg0->f6C = 0;
                arg0->f6A = 0;
            } else if ((arg0->f6 & 2) && arg0->f74 > sp118->f20) {
                arg0->f8 = dir != 0 ? dir - 1 : arg0->f8;
                arg0->fC = 9;
                arg0->f6C = 0;
                arg0->f6A = 0;
            } else if (dir != 0) {
                arg0->fC = 1;
            } else {
                sub_08015DC0(&stack.rng);
            }
            break;
        case 1:
            dir = 0;
            if (arg0->f4 & 0x40)
                dir = 5;
            else if (arg0->f4 & 0x80)
                dir = 1;
            if (arg0->f4 & 0x20) {
                if (dir == 5)
                    dir = 4;
                else if (dir == 1)
                    dir = 2;
                else
                    dir = 3;
            } else if (arg0->f4 & 0x10) {
                if (dir == 5)
                    dir = 6;
                else if (dir == 1)
                    dir = 8;
                else
                    dir = 7;
            }
            if ((arg0->f6 & 1) && arg0->f74 > sp118->f20) {
                arg0->f8 = dir != 0 ? dir - 1 : arg0->f8;
                arg0->fC = 2;
                arg0->f6C = 0;
                arg0->f6A = 0;
                arg0->f74 = 0;
            } else if ((arg0->f6 & 2) && arg0->f74 > sp118->f20) {
                arg0->f8 = dir != 0 ? dir - 1 : arg0->f8;
                arg0->fC = 9;
                arg0->f6C = 0;
                arg0->f6A = 0;
            } else if (dir == 0) {
                arg0->fC = 0;
            } else {
                arg0->f8 = dir - 1;
                if (arg0->f7C == 0)
                    T015L_sub_08015DE0(&stack.rng, sp118->f8 >> shift);
            }
            break;
        case 2:
            sub_08015DC0(&stack.rng);
            if (arg0->f68 == local108 && arg0->f6E != 0) {
                arg0->f50++;
                arg0->fC = 0;
                arg0->f74 = 0;
            }
            break;
        case 9:
            sub_08015DC0(&stack.rng);
            if (arg0->f68 == local108 && arg0->f6E != 0 && local10C == arg0->fC) {
                arg0->fC = 0;
                arg0->f74 = 0;
            }
            break;
        case 10:
            sub_08015DC0(&stack.rng);
            if (arg0->f68 == local108 && arg0->f6E != 0 && local10C == arg0->fC) {
                arg0->f1DC = 2;
                arg0->f66 = T015L_sub_08019CE8(arg0);
                if (arg0->f66 == 0) {
                    arg0->fC = 0;
                } else if (T015L_F7A & 8) {
                    arg0->f64 = 0;
                    arg0->f66 = 0;
                } else {
                    arg0->f64 = 0x1E;
                }
            }
            break;
        case 11:
            sub_08015DC0(&stack.rng);
            break;
        case 15:
            if (arg0->f68 == local108 && arg0->f6E != 0 && local10C == arg0->fC) {
                arg0->fC = 0;
                arg0->f1DC = 2;
            }
            break;
        }
        if (arg0->f7C != 0) {
            sub_08013E90(arg0->f80, &arg0->f14, arg0->f7E, 0, 0);
            if (--arg0->f7C == 0) {
                if (arg0->f82 != 0) {
                    arg0->f7C = arg0->f82 / 2;
                    if (arg0->f7C > 3)
                        arg0->f7C = 4;
                    arg0->f82 = 0;
                    arg0->f80 = 0x200;
                } else {
                    goto halve;
                }
            } else if (arg0->f82 == 0) {
            halve:
                arg0->f80 >>= 1;
                if (arg0->f80 < 0x40)
                    arg0->f80 = 0x40;
            }
        }
        if (stack.rng != 0) {
            {
                struct T015LPair { s32 a, b; };
                *(struct T015LPair *)&arg0->f1C = *(struct T015LPair *)&arg0->f14;
            }
            sub_08013E90(sp118->f8 >> shift, &arg0->f14, arg0->f8, 0, 0);
        }
        if (sub_0800CD8C() == 0)
            T015L_sub_08017C6C(arg0);
        st = *(volatile u16 *)&arg0->fC;
        switch (st) {
        case 0:
            if (local10C != arg0->fC && local10C != 1 && local10C != 10)
                T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].a, local114, -1, 0);
            local10C = arg0->fC;
            local108 = 0xFFFF;
            arg0->f68 = arg0->f8;
            local110 = 1;
            break;
        case 1:
            if (local10C != arg0->fC && local10C != 0 && local10C != 10)
                T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].a, local114, -1, 0);
            local10C = arg0->fC;
            local108 = 0xFFFF;
            arg0->f68 = arg0->f8 + 8;
            local110 = 1;
            break;
        case 2:
            if (arg0->f68 != local108 || local10C != arg0->fC) {
                T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                arg0->f74 = 0;
                local10C = arg0->fC;
                arg0->f68 = arg0->f8;
                if (arg0->f201 & 2)
                    w = (arg0->f1FC >> 4) + 4;
                else
                    w = arg0->f1FC >> 4;
                local108 = arg0->f68;
                arg0->f50++;
            }
            T015L_sub_08020680(arg0);
            local110 = 0;
            break;
        case 9:
            if (arg0->f68 != local108 || local10C != arg0->fC) {
                local10C = st;
                arg0->f68 = arg0->f8 + sp118->f26;
                if (arg0->f201 & 2)
                    v = (arg0->f1FC >> 4) + 4;
                else
                    v = arg0->f1FC >> 4;
                switch (arg0->f1FD - 0x12) {
                case 0x0:
                    T015L_sub_08077D04(arg0->f0, v);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x1:
                    T015L_sub_0807854C(arg0->f0, v);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x2:
                    T015L_sub_08078B24(arg0->f0, v);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x3:
                    T015L_sub_08078B24(arg0->f0, v);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12: case 0x13:
                    w = (u16)(arg0->f1FD + 0xFFE2);
                    T015L_sub_0807386C(arg0->f0 + 4, 1, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A:
                    w = (u16)(arg0->f1FD + 0xFFDB);
                    T015L_sub_0807386C(arg0->f0 + 4, 2, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21:
                    w = (u16)(arg0->f1FD - 0x2D);
                    T015L_sub_0807386C(arg0->f0 + 4, 3, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
                    w = (u16)(arg0->f1FD + 0xFFCD);
                    T015L_sub_0807386C(arg0->f0 + 4, 4, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
                    w = (u16)(arg0->f1FD + 0xFFC6);
                    T015L_sub_0807386C(arg0->f0 + 4, 5, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36:
                    w = (u16)(arg0->f1FD + 0xFFBF);
                    T015L_sub_0807386C(arg0->f0 + 4, 8, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x37: case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D:
                    w = (u16)(arg0->f1FD + 0xFFB8);
                    T015L_sub_0807386C(arg0->f0 + 4, 0xB, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x3E: case 0x3F: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
                    w = (u16)(arg0->f1FD + 0xFFB1);
                    T015L_sub_0807386C(arg0->f0 + 4, 0xD, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x45: case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B:
                    w = (u16)(arg0->f1FD + 0xFFAA);
                    T015L_sub_0807386C(arg0->f0 + 4, 0xE, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51: case 0x52:
                    w = (u16)(arg0->f1FD + 0xFFA3);
                    T015L_sub_0807386C(arg0->f0 + 4, 0xF, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
                    w = (u16)(arg0->f1FD + 0xFF9C);
                    T015L_sub_0807386C(arg0->f0 + 4, 0x11, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60:
                    w = (u16)(arg0->f1FD + 0xFF95);
                    T015L_sub_0807386C(arg0->f0 + 4, 0x12, v, w, w);
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].b, local114, -1, 0);
                    break;
                }
                arg0->f50++;
                local108 = arg0->f68;
            }
            local110 = 0;
            break;
        case 10:
            if (arg0->f68 != local108 || local10C != arg0->fC) {
                if (local10C != arg0->fC && local10C != 0 && local10C != 1)
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].a, local114, -1, 0);
                if (local10C == 2 || local10C == 9)
                    arg0->f74 = 0;
                local10C = arg0->fC;
                arg0->f6C = 0;
                arg0->f6A = 0;
                arg0->f68 = 0x10;
                arg0->f68 = arg0->f8 + 0x10;
                local108 = arg0->f68;
            }
            local110 = 0;
            break;
        case 11:
            if (arg0->f64 == 0x1E) {
                if (local10C != arg0->fC && local10C != 0 && local10C != 10 && local10C != 1)
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].a, local114, -1, 0);
                if (sub_0800CCCC() == 0 && sub_0800CD34() == 0)
                    sub_0805865C(0x3F);
                if (T015L_F7A & 2)
                    arg0->f88 = sp118->f46;
            } else if (arg0->f68 != local108 || local10C != arg0->fC) {
                if (T015L_F7A & 8) {
                    T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].a, local114, -1, 0);
                    local10C = arg0->fC;
                    arg0->f6C = 0;
                    arg0->f6A = 0;
                    arg0->f68 = 0x19;
                    local108 = 0x19;
                }
            }
            local110 = 0;
            break;
        case 12:
            switch (arg0->fE) {
            case 8: {
                register s32 z asm("r0");
                asm("" : "=r"(z));
                if (arg0->f30 != 0) {
                    
                    sub_08057328(arg0->f34, arg0->f30);
                } else {
                    asm("" : : "r"(z));
                    sub_08057390(arg0->f3C, T015L_FIELD(arg0, void (**)(s32), 0x38));
                }
            }
                arg0->fC = 0;
                break;
            case 5:
                T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].a, local114, -1, 0);
                arg0->f68 = arg0->f70 + arg0->f8;
                local108 = arg0->f68;
                local10C = arg0->fC;
                local110 = arg0->f72;
                arg0->fE = 6;
                break;
            case 6:
                arg0->f68 = arg0->f70 + arg0->f8;
                break;
            }
            break;
        case 14:
            T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].a, local114, -1, 0);
            if (arg0->f64 == 0 || (arg0->f64 & 0x8000)) {
                arg0->f1DC = 2;
                arg0->fC = 0;
                local11C = 0;
            }
            break;
        case 15:
            T015L_sub_08065158(&stack.main.f0, T015L_anims[sp118->fD4 + 10].a, local114, -1, 0);
            if (arg0->f68 != local108 || local10C != arg0->fC) {
                arg0->f68 = 0x18;
                local108 = 0x18;
                local10C = arg0->fC;
            }
            local110 = 0;
            break;
        }
        asm("" ::: "r5"); /* no code: the &stack.main PRE reg must not take r5 (ROM r6) */
        if (arg0->fC == 0xB && (T015L_F7A & 8)) {
            bg = sub_0800BC44(arg0->f14 >> 8, arg0->f18 >> 8, 0);
            if (gUnk_03003170.curLevel == 1)
                bg = 3;
        } else {
            bg = sub_0800BC44(arg0->f14 >> 8, arg0->f18 >> 8, 0);
        }
        if (sub_0800CC88() != 0)
            bg = gUnk_030034A8;
        {
#if defined(REGION_USA) || defined(REGION_JP)
        asm("" : "=r"(nul) : "0"(0));
#else
        register u32 nul asm("sl") = 0;
#endif
        anim = &stack.main;
        anim->data[0] = local114;
        anim->data[1] = local114;
        anim->data[2] = local114;
        anim->data[3] = local114;
        arg0->f6E = sub_08065370(&stack.main, arg0->f68, (s32)&arg0->f6A, (s32)&arg0->f6C, local110);
        T015L_sub_0800BC08((arg0->f14 << 8) >> 16, (arg0->f18 << 8) >> 16, &stack.x, &stack.y, 0x30, (void *)nul);
        }
        if (T015L_sub_08017EC8(arg0) == 0 && !(T015L_F7A & 8)) {
            T015L_F7A = T015L_F7A | 1 | zero;
            break;
        }
        if (arg0->f66 != 0) {
            if ((arg0->f64-- & 2) && sub_0800CC98() == 0 && sub_0800CCCC() == 0 && sub_0800CD34() == 0)
                T015L_DRAW(stack.x, stack.y, arg0->f68, arg0->f6A, bg, stack.main.data, anim->f8, stack.main.f0);
            if (arg0->f64 == 0)
                break;
        } else if (local11C != 0) {
            if ((arg0->f64-- & 2) && sub_0800CC98() == 0 && sub_0800CCCC() == 0 && sub_0800CD34() == 0)
                T015L_DRAW(stack.x, stack.y, arg0->f68, arg0->f6A, bg, stack.main.data, anim->f8, stack.main.f0);
        } else if (sub_0800CC98() == 0 && sub_0800CCCC() == 0 && sub_0800CD34() == 0) {
            if (sub_0800CD8C() != 0)
                v = 0;
            else
                v = arg0->f62;
            switch (v) {
            case 8:
                T015L_DRAW(stack.x, stack.y, arg0->f68, arg0->f6A, bg, stack.main.data, anim->f8, stack.main.f0);
                sub_08065370(&stack.auxA, 0, (s32)&stack.step, (s32)&stack.state, 1);
                if ((gUnk_03002344 & 1) == (arg0->f0 & 1))
                    T015L_DRAW(stack.x, stack.y - (s8)sp118->f44, 0, stack.step, bg, stack.auxA.data, stack.auxA.f8, stack.auxA.f0);
                break;
            case 9:
                T015L_DRAW(stack.x, stack.y, arg0->f68, arg0->f6A, bg, stack.main.data, anim->f8, stack.main.f0);
                sub_08065370(&stack.auxA, 0xA, (s32)&stack.step, (s32)&stack.state, 1);
                if ((gUnk_03002344 & 1) == (arg0->f0 & 1))
                    T015L_DRAW(stack.x, stack.y - (s8)sp118->f44, 0xA, stack.step, bg, stack.auxA.data, stack.auxA.f8, stack.auxA.f0);
                break;
            case 7:
                T015L_DRAW(stack.x, stack.y, arg0->f68, arg0->f6A, bg, stack.main.data, anim->f8, stack.main.f0);
                sub_08065370(&stack.auxA, 0xF, (s32)&stack.step, (s32)&stack.state, 1);
                if ((gUnk_03002344 & 1) == (arg0->f0 & 1))
                    T015L_DRAW(stack.x, stack.y - (s8)sp118->f44, 0xF, stack.step, bg, stack.auxA.data, stack.auxA.f8, stack.auxA.f0);
                break;
            case 10:
                switch (sp118->f45) {
                case 0:
                    sub_08065370(&stack.auxA, 9, (s32)&stack.step, (s32)&stack.state, 1);
                    T015L_DRAW(stack.x, stack.y, 9, stack.step, bg, stack.auxA.data, stack.auxA.f8, stack.auxA.f0);
                    break;
                case 1: {
                    struct T015LAnim *b = &stack.auxB;
                    sub_08065370(&stack.auxB, 0xE, (s32)&stack.step, (s32)&stack.state, 1);
                    T015L_DRAW(stack.x, stack.y, 0xE, stack.step, bg, stack.auxB.data, b->f8, stack.auxB.f0);
                    break;
                }
                case 2: {
                    struct T015LAnim *b = &stack.auxB;
                    sub_08065370(&stack.auxB, 0xF, (s32)&stack.step, (s32)&stack.state, 1);
                    T015L_DRAW(stack.x, stack.y, 0xF, stack.step, bg, stack.auxB.data, b->f8, stack.auxB.f0);
                    break;
                }
                }
                break;
            case 12:
                T015L_DRAW(stack.x, stack.y, arg0->f68, arg0->f6A, bg, stack.main.data, anim->f8, stack.main.f0);
                if (sub_08065370(&stack.auxA, 0xC, (s32)&stack.step, (s32)&stack.state, 0) == 0
                    && (gUnk_03002344 & 1) == (arg0->f0 & 1))
                    sub_08065230(&stack.auxA, stack.x, stack.y, 0xC, stack.step);
                break;
            case 4:
                if (sub_0800CC98() == 0) {
                    if (sub_08065370(&stack.auxA, 0xB, (s32)&stack.step, (s32)&stack.state, 0) == 0
                        && (gUnk_03002344 & 1) == (arg0->f0 & 1))
                        sub_08065230(&stack.auxA, stack.x, stack.y, 0xB, stack.step);
                }
                break;
            case 13:
                T015L_DRAW(stack.x, stack.y, arg0->f68, arg0->f6A, bg, stack.main.data, anim->f8, stack.main.f0);
                sub_08065370(&stack.auxA, 0xD, (s32)&stack.step, (s32)&stack.state, 1);
                if ((gUnk_03002344 & 1) == (arg0->f0 & 1))
                    T015L_DRAW(stack.x, stack.y - (s8)sp118->f44, 0xD, stack.step, bg, stack.auxA.data, stack.auxA.f8, stack.auxA.f0);
                break;
            default:
                stack.state = 0;
                stack.step = 0;
                T015L_DRAW(stack.x, stack.y, arg0->f68, arg0->f6A, bg, stack.main.data, anim->f8, stack.main.f0);
                break;
            }
        }
        if (arg0->f4C != 0 && local104 != arg0->f4C) {
            arg0->f66 = T015L_sub_08019CE8(arg0);
            if (arg0->f66 != 0) {
                if (T015L_F7A & 8) {
                    arg0->f64 = 0;
                    arg0->f66 = 0;
                } else {
                    arg0->f64 = 0x1E;
                }
            }
            local104 = arg0->f4C;
            local120 = 10;
            local128 = 0;
        }
        if (!(local120-- & 0x8000)) {
            if (local104 == 0) {
                local120 = 0xFFFF;
            } else {
                if (sub_0800CC98() == 0 && sub_0800CCCC() == 0 && sub_0800CD34() == 0) {
                    if (sub_0800CB9C() != 0) {
                        if ((gUnk_03002344 & 1) == (arg0->f0 & 1))
                            T015L_sub_0801A120(arg0, local104, local128);
                    } else {
                        T015L_sub_0801A120(arg0, local104, local128);
                    }
                }
                if (local120 & 1)
                    local128 = (u32)((local128 << 16) + 0xFFFF0000) >> 16;
            }
        } else {
            local120 = 0xFFFF;
            local104 = 0;
            arg0->f4C = 0;
        }
        if (sub_0800CCCC() == 0 && sub_0800CC98() == 0) {
            switch (arg0->f226) {
            case 4: case 5: case 6: case 7:
                anim->data[1] = local114;
            }
            if (local124 != 0) {
                sub_08000AF0(local114 + 0x10, (void *)(anim->fC + (sp118->fD6 << 5)), 1);
                local124 = 0;
            }
        } else {
            local124 = 1;
        }
        if (arg0->f88 != 0) {
            if (local12C != 0) {
                if ((T015L_F7A & 2) && sub_0800CCCC() == 0 && sub_0800CD34() == 0)
                    sub_0805865C(0x9E);
                local12C = 0;
            }
            if (sub_08065370(&stack.base, arg0->f88, (s32)&stack.phase, (s32)&stack.phase2, 0) != 0) {
                arg0->f88 = 0;
                stack.phase = 0;
                stack.phase2 = 0;
                local12C = 1;
            } else if (sub_0800CCCC() == 0 && sub_0800CC98() == 0) {
                sub_08065230(&stack.base, stack.x, stack.y - 0x20, arg0->f88, stack.phase);
            }
        }
        sub_080003F0();
    }
    if (!(T015L_F7A & 1) && sub_08056E90() == 0) {
        while (T015L_sub_08067CA8(arg0->f2) == 0 && sub_08056E90() == 0)
            sub_080003F0();
        if (T015L_F7A & 2) {
            sub_08056E24();
            while (sub_08068558() == 0)
                sub_080003F0();
        }
        if (sub_08002204() != 0) {
            u16 s = T015L_STATE;
            u8 *a86 = &arg0->f86;
            u8 *a84 = &arg0->f84;
            if (s != 0xB && s != 0xD && T015L_sub_0805C620(arg0, stack.packet) != 0) {
                if (sub_0800CCCC() != 0) {
                    while (sub_08066520(arg0->f14, arg0->f18, T015L_poll_players[0].field2C, stack.packet) == 0 && sub_08056E90() == 0)
                        sub_080003F0();
                } else {
                    while (sub_08066490(arg0->f14, arg0->f18, stack.packet) == 0 && sub_08056E90() == 0)
                        sub_080003F0();
                }
            }
            T015L_sub_080571A4(*a86, *a84, 3);
        }
        if (T015L_STATE != 0xB
            && !(T015L_players[sub_080020F4()].f30 & 0x2000)
            && ((arg0->f5A >> T015L_players[sub_080020F4()].f0) & 1)) {
            s32 obj = sub_0801E46C((void *)gUnk_030034E0, sp118);
            local128 = 30;
            {
            s32 m1 = -1;
            while ((s16)(local128 = (u32)((local128 << 16) + 0xFFFF0000) >> 16) != m1) {
                arg0->f18 -= 0x20;
                T015L_sub_0806171C(arg0, obj);
                if (sub_08056E90() != 0)
                    break;
                sub_080003F0();
            }
            }
            sub_0801E4CC((u8 *)gUnk_030034E0, obj);
            if (T015L_FIELD(gUnk_030034E0, u8 *, SAVE_FIELD(0x13A)) != 0)
                T015L_players[sub_080020F4()].fC6++;
        }
    }
    if (arg0->f201 & 2)
        T015L_FIELD(gUnk_03005CF4, s16 *, 0xC) = 0;
    if (T015L_F7A & 1)
        T015L_sub_080571A4(arg0->f86, arg0->f84, 1);
    T015L_sub_08067E60(arg0->f2);
    arg0->f1C = arg0->f14;
    arg0->f20 = arg0->f18;
    gUnk_030056FC &= ~(1 << arg0->f0);
#if defined(REGION_USA) || defined(REGION_JP)
    /* No code: makes nul a global pseudo whose long live range ranks it below the loop-wide pseudos,
       so it is placed in r9 by the retry pass like the ROM. */
#define PAD8 asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm(""); asm("");
    asm volatile("" : "=r"(nul));
    PAD8 PAD8 PAD8 PAD8
    asm("" : : "r"(nul));
#undef PAD8
#endif
    sub_08016ECC(local114);
}
#undef T015L_F7A
#undef T015L_DRAW
#undef T015L_STATE

#undef T015L_FIELD

/* [FindActiveEnemyBySpawnId] Narrows the identifier to16 bits, snapshots active mask 030056FC and scans the
 * five 0x2E0-byte actors at 030056F4 in ascending order. Returns the first active actor whose halfword+2
 * equals the supplied spawn identifier, or null. Identifier0 is searched normally, unlike existence helper
 * 19D34 which rejects0. Does not require nonzero health, a particular state or targetability, and does not
 * mark/reserve the actor. */
void *sub_08019BF8(u16 id)
{
    u8 *entry = (u8 *)gUnk_030056F4;
    u32 i = 0;
    u32 *flags = (u32 *)&gUnk_030056FC;
    u32 one = 1;
    u32 mask = *flags;
    for (; i < 5; i++, entry += ENEMY_SIZE)
        if ((mask & (one << i)) != 0 && *(u16 *)(entry + 2) == id)
            return entry;
    return 0;
}
/* [HasEnemyWithHealthAboveRawPendingDamage] Snapshots actor mask 030056FC and scans five 0x2E0-byte actors.
 * Returns exactly1 if any active actor has signed 16 health+0x5C minus the entire unsigned 16 pending-damage
 * word+0x4A strictly greater than0, otherwise0. Does not mutate health/damage or check state, targetability,
 * task membership or species. Empty mask returns 0. The raw word includes its high bit; this is not simply an
 * active-mask query or a fully equivalent prediction of applying pending damage. */
u32 sub_08019C3C(void)
{
    if (gUnk_030056FC != 0) {
        u8 *base = gUnk_030056F4;
        u32 i = 0;
        u32 one = 1;
        u32 mask = gUnk_030056FC;
        u32 step = ENEMY_SIZE;
        u8 *entry = base + 0x4A;
        do {
            if ((mask & (one << i)) && *(s16 *)(entry + 0x12) - *(u16 *)entry > 0)
                goto yes;
            i++;
            entry += step;
        } while (i <= 4);
    }
    goto no;
yes:
    return 1;
no:
    return 0;
}
/* [FindFreeEnemyActorSlot] Queries the five bits of actor mask 030056FC. Returns the lowest clear index 0..4
 * normally, the highest clear index 4..0 whenCDC0 is nonzero, or-1 when all five slots are occupied. It only
 * queries: no mask write, stack allocation, task creation or reservation occurs. */
s32 sub_08019C8C(void)
{
    s32 i;
    s32 *flags;
    s32 one;
    s32 active;
    if (sub_0800CDC0()) {
        i = 4;
        flags = &gUnk_030056FC;
        one = 1;
        active = *flags;
        for (; i >= 0; i--)
            if (!(active & (one << i))) return i;
    } else {
        i = 0;
        flags = &gUnk_030056FC;
        one = 1;
        active = *flags;
        for (; i <= 4; i++)
            if (!(active & (one << i))) return i;
    }
    return -1;
}
/* [ReturnFive] Initializes unsigned counter zero, increments until greater than four and returns five at line
 * 881. */
u32 sub_08019CDC(void)
{
    u32 i = 0;
    do {
        i++;
    } while (i <= 4);
    return i;
}
/* [ApplyPendingActorDamageAndCheckDeath] Subtracts the low 15 bits of actor halfword +0x4A from health +0x5C,
 * then clears pending damage. A zero or high-bit halfword result sets state +0xC to 11, clears health and
 * returns 1; otherwise returns 0. */
u32 sub_08019CE8(u8 *obj)
{
    struct State { u8 pad[0x4A]; u16 timer; u8 pad2[0x10]; s16 health; };
    struct State *state = (struct State *)obj;
    state->health = state->health - (0x7FFF & state->timer);
    state->timer = 0;
    if ((state->health & 0x8000) || state->health == 0) {
        *(u16 *)(obj + 0xC) = 0xB;
        state->health = 0;
        return 1;
    }
    return 0;
}
u32 hasActor19D34(u16 value) asm("sub_08019D34");
u32 hasActor19D34(u16 value)
{
    u8 *entry;
    u32 i;
    u32 *flags;
    u32 one;
    u32 active;
    if (value == 0) return 0;
    entry = gUnk_030056F4;
    i = 0;
    flags = (u32 *)&gUnk_030056FC;
    one = 1;
    active = *flags;
    for (; i <= 4; i++, entry += ENEMY_SIZE) {
        if ((active & (one << i)) && *(u16 *)(entry + 2) == value) return 1;
    }
    return 0;
}
/* [FindSharedEnemyPaletteSlot] Searches three 12-byte records at 03005700 with active mask 030056F8 in
 * ascending order. Requires the active bit, matching full 32-bit first key, second key matching the low 16
 * input bits and nonzero 32-bit reference count. Returns handle 4..6 for the first match or 0xFFFF. Does not
 * acquire, increment or allocate a slot. This is the enemy registry, separate from object registry
 * 03005CFC/03005D00. */
s32 sub_08019D7C(u32 arg0, u32 arg1)
{
    extern u32 activeFlags asm("gUnk_030056F8");
    extern u8 records[] asm("gUnk_03005700");
    u16 key = arg1;
    u32 i = 0;
    u32 active = activeFlags;
    u32 result = 0x40000;
    u32 offset = 0;
    for (; i <= 2; result += 0x10000, offset += 12, i++) {
        if ((active & (1 << i)) && *(u32 *)(records + offset) == arg0 &&
            *(u32 *)(records + 4 + offset) == key && *(u32 *)(records + 8 + offset))
            return result >> 16;
    }
    return 0xFFFF;
}
/* [HasActiveActorWithRecordKey] Scans five active actor slots for a word at +0x2C equal to the supplied record
 * key. Returns 1 for the first match, otherwise 0. No particular spawn-group or script identity is assigned to
 * that key. */
u32 sub_08019DE0(u32 value)
{
    u8 *entry = gUnk_030056F4;
    u32 i = 0;
    u32 *pf = (u32 *)&gUnk_030056FC;
    u32 one = 1;
    s32 flags = *pf;
    for (; i <= 4; i++, entry += ENEMY_SIZE) {
        if (((one << i) & flags) && *(u32 *)(entry + 0x2C) == value) return 1;
    }
    return 0;
}
/* [ReturnArgumentAfterSceneQuery] Calls scene flag query and returns original argument at line 945. */
s32 sub_08019E20(s32 arg0) {
    sub_0800CE30();
    return arg0;
}
/* [GetActiveActorMaskByRecordKey] Returns a bitmap of all active actor slots whose word at +0x2C equals the
 * supplied record key. The search covers five slots and preserves every match. */
s32 sub_08019E30(s32 arg0)
{
  s32 temp_r1;
  s32 var_r4;
  u32 var_r2;
  void *var_r3;
  s32 *new_var;
  var_r3 = gUnk_030056F4;
  var_r4 = 0;
  var_r2 = 0;
  new_var = &gUnk_030056FC;
  do
  {
    temp_r1 = 1 << var_r2;
    if (((*new_var) & temp_r1) && ((*((s32 *) (((s8 *) var_r3) + 0x2C))) == arg0))
    {
      var_r4 |= temp_r1;
    }
    var_r2 += 1;
    var_r3 += ENEMY_SIZE;
  }
  while (var_r2 <= 4U);
  return var_r4;
}
/* [GetEnemySpawnRequestMaskByRecord] Snapshots the 16-bit request mask 03005724 and scans only slots0..1. For
 * each active slot, compares the full 32-bit first descriptor word in 030042E8 to the input value and ORs that
 * slot into the result. Returns0..3 as a mask of active requests sharing that record pointer; no nested
 * spawn-point comparison, actor-pool test, key narrowing or mutation occurs. */
u32 sub_08019E74(u32 value)
{
    u32 result = 0;
    u32 i = 0;
    s32 active = gUnk_03005724;
    s32 one = 1;
    u8 **table = (u8 **)&gUnk_030042E8;
    for (; i <= 1; i++) {
        if (((active >> i) & one) && *(u32 *)(*table + i * 8) == value)
            result |= one << i;
    }
    return result;
}
/* [SetActorOverlayByKey] Finds first active actor matching key and stores halfword +0x88 on line 1002. */
void sub_08019EB8(u16 key, u16 value)
{
    s32 bit;
    u32 i;
    u8 *entry;
    register s32 *flags asm("r2");
    entry = gUnk_030056F4;
    i = 0;
    flags = &gUnk_030056FC;
    bit = 1;
    goto test;
loop:
    i++;
    entry += ENEMY_SIZE;
    if (i > 4) goto end;
    bit = 1 << i;
test:
    if (!(*flags & bit) || *(u16 *)(entry + 2) != key) goto loop;
    *(u16 *)(entry + 0x88) = value;
    
end:
    return;
}
/* [RequestActorActionReselection] Sets scene halfword +0x5A to 1. */
void sub_08019F04(void)
{
    u8 *player;
    u32 i;
    s32 *flags;
    u32 one;
    u32 test;
    u32 offset;
    register u32 field asm("r1");
    *(u16 *)((u8 *)gUnk_03005CF4 + 0x5A) = 1;
    player = gUnk_030056F4;
    i = 0;
    flags = &gUnk_030056FC;
    one = 1;
    test = 4;
    offset = 0x201;
loop:
    {
        s32 bit = one << i;
        if (*flags & bit) {
            field = *(u16 *)(player + 0x7A);
            if (test & field) player[offset] = one;
        }
    }
    i++;
    player += ENEMY_SIZE;
    if (i <= 4) goto loop;
}
/* [ScaleActorStatPairForPlayerCount] Uses the connected-player count from sub_08002164 to index three-word
 * rate records at 0x0848FA0C. Always scales signed input halfword +6 by rate A / 100; when the count exceeds
 * 1, also scales halfword +0 as (value + 2) * rate B / 100. Products use low 32 bits and unsigned division. A
 * matched caller identifies the +6 value as an input to actor health initialization. */
void sub_08019F60(s16 *data)
{
    struct Rate { u32 a, b, c; };
    extern const struct Rate rates[] asm("gUnk_0848FA0C");
    u32 index = sub_08002164();
#if defined(REGION_USA) || defined(REGION_JP)
    s16 *third = (s16 *)((u8 *)data + ENEMY_DATA_FIELD(6));
    *third = *third * rates[index].a / 100;
    if (index > 1) {
        s16 *first = (s16 *)((u8 *)data + ENEMY_DATA_FIELD(0));
        *first = (*first + 2) * rates[index].b / 100;
    }
#else
    data[3] = data[3] * rates[index].a / 100;
    if (index > 1) data[0] = (data[0] + 2) * rates[index].b / 100;
#endif
}
/* [HasFreeEnemySpawnRequestSlot] Checks only bits 0 and 1 of request mask 03005724 and returns exactly 1 when
 * either is clear, otherwise 0. It does not reserve a slot or inspect the separate five-enemy actor mask
 * 030056FC. */
u32 sub_08019FA8(void)
{
    u16 i;
    for (i = 0; i <= 1; i++)
        if (!((gUnk_03005724 >> i) & 1)) break;
    if (i > 1) return 0;
    else return 1;
}
/* [RequestEnemySpawnWithSequence] Builds an eight-byte descriptor: table + full index * 0x38 in word0, low
 * eight bits of value at byte 4, low eight bits of index at byte 5 and old scene+8 sequence at halfword6.
 * Updates the scene sequence to old + 1 + value modulo 65536 before attempting 6603C. Ignores enqueue
 * success/failure and returns old sequence + descriptor byte 4 modulo 65536; this is not the updated counter
 * or a success indication. No index/value bounds check occurs. */
u16 sub_08019FD8(const void *table, u32 index, u32 value)
{
    struct Descriptor { u32 resource; u32 value:8; u32 index:8; u32 sequence:16; } descriptor;
    u16 *sequence;
    extern u32 sub_0806603C(void *);
    descriptor.resource = (u32)table + index * 0x38;
    sequence = (u16 *)((u8 *)gUnk_03005CF4 + 8);
    descriptor.sequence = *sequence;
    descriptor.index = index;
    descriptor.value = value;
    *sequence = (u16)(*sequence + 1) + value;
    sub_0806603C(&descriptor);
    return descriptor.sequence + descriptor.value;
}
/* [QueryActiveActorIdPresence] Forwards a 16-bit ID to sub_08019D34 and returns its active-actor presence
 * result without additional filtering. */
s32 sub_0801A040(u16 arg0) {
    return sub_08019D34(arg0);
}
/* [RequestActorRemovalByKey] First active matching nonzero key receives +0x7A bit0. */
void sub_0801A050(u16 key)
{
    u8 *entry;
    u32 i;
    volatile s32 *flags;
    u32 one;
    register u32 zero asm("ip");
    if (key == 0) return;
    entry = gUnk_030056F4;
    i = 0;
    flags = &gUnk_030056FC;
    one = 1;
    { register u32 z asm("r0") = 0;
    asm("" : "+r"(z));
    zero = z; }
    asm("" : : "r"(zero));
    for (; i <= 4; i++, entry += ENEMY_SIZE) {
        s32 bit = one << i;
        if ((*flags & bit) && *(u16 *)(entry + 2) == key) {
            *(u16 *)(entry + 0x7A) |= one;
            return;
        }
    }
}
/* [SetActorCombatTeamTwo] Stores signed byte value 2 at actor offset 0x1DC. */
void sub_0801A0A4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x1DC) = 2;
}
/* [DisableActorCombatTargeting] Clears actor team byte +0x1DC. */
void sub_0801A0B0(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x1DC) = 0;
}
/* [SetActorTeamByKey] Returns for zero key; loops five active slots and matches +2 key. */
void sub_0801A0BC(u16 key, u16 value)
{
    u8 *entry;
    u32 i;
    s32 *flags;
    u32 one;
    if (key == 0) return;
    entry = gUnk_030056F4;
    i = 0;
    flags = &gUnk_030056FC;
    one = 1;
    for (; i <= 4; i++, entry += ENEMY_SIZE) {
        s32 bit = one << i;
        if ((*flags & bit) && *(u16 *)(entry + 2) == key) {
            entry[0x1DC] = value;
            return;
        }
    }
}
/* [DrawFloatingNumberAtActorPosition] Extracts flag 0x8000 as a style selector, clamps the remaining value to
 * 999, projects actor coordinates at +0x14/+0x18 through sub_0800BC08 and draws a four-digit sprite number
 * through sub_08065424. The screen X coordinate is reduced by 8; the caller supplies a vertical offset. The
 * special style is 3, otherwise 0. */
void sub_0801A120(u8 *obj, u32 value, u16 offset)
{
    s16 x, y;
    u32 special;
    if (value & 0x8000) {
        special = 1;
        value &= ~0x8000;
    } else special = 0;
    if (value > 999) value = 999;
    sub_0800BC08((s32)(*(u32 *)(obj + 0x14) << 8) >> 16,
                 (s32)(*(u32 *)(obj + 0x18) << 8) >> 16,
                 &x, &y, 0x30, 0);
    x -= 8;
    if (special)
        sub_08065424(x, y + (s16)offset, value & 0x0FFFFFFF, 3, 4);
    else
        sub_08065424(x, y + (s16)offset, value, 0, 4);
}
/* [FindNearestOtherActiveActor] Scans five active actors other than the supplied pointer. It shifts signed
 * coordinate differences right by 8, computes integer Sqrt distance, truncates it to u16 and selects the first
 * strictly smallest distance below 65535. Returns the slot and writes distance, or returns 0xFF without
 * writing distance when none qualifies. */
#if defined(REGION_USA) || defined(REGION_JP)
u32 sub_0801A1C8(u8 *obj, s32 *distance)
{
    s32 nearest = 0xFFFF;
    s32 selected = -1;
    u32 i = 0;
    s32 *flags = &gUnk_030056FC;
    u8 **base = (u8 **)&gUnk_030056F4;
    for (; i <= 4; i++) {
        s32 bit = 1 << i;
        if (*flags & bit) {
            u8 *other = *base + i * ENEMY_SIZE;
            if (other != obj) {
                s32 dx = (*(s32 *)(other + 0x14) - *(s32 *)(obj + 0x14)) >> 8;
                s32 dy = (*(s32 *)(other + 0x18) - *(s32 *)(obj + 0x18)) >> 8;
                u32 length = (u16)Sqrt(dx * dx + dy * dy);
                if (nearest > (s32)length) {
                    nearest = length;
                    selected = i;
                }
            }
        }
    }
    {
        u32 result;
        if (selected != -1) { *distance = nearest; result = (u16)selected; }
        else result = 0xFF;
        return result;
    }
}
#else
u32 sub_0801A1C8(u8 *obj, s32 *distance)
{
    s32 nearest = 0xFFFF;
    s32 selected = -1;
    u32 i = 0;
    u8 **base = (u8 **)&gUnk_030056F4;
    u32 offset = 0;
    s32 *flags = &gUnk_030056FC;
    for (; i <= 4; offset += ENEMY_SIZE, i++) {
        s32 bit = 1 << i;
        if (*flags & bit) {
            u8 *other = *base + offset;
            if (other != obj) {
                s32 dx = (*(s32 *)(other + 0x14) - *(s32 *)(obj + 0x14)) >> 8;
                s32 dy = (*(s32 *)(other + 0x18) - *(s32 *)(obj + 0x18)) >> 8;
                u32 length = (u16)Sqrt(dx * dx + dy * dy);
                if (nearest > (s32)length) {
                    nearest = length;
                    selected = i;
                }
            }
        }
    }
    {
        u32 result;
        if (selected != -1) { *distance = nearest; result = (u16)selected; }
        else result = 0xFF;
        return result;
    }
}
#endif
/* [FindFreeActorSlot] Returns the first clear bit index from 0 through 4 in actor activity bitmap 0x030056FC,
 * or -1 if all slots are occupied. It does not allocate or initialize the slot. */
s32 sub_0801A270(void)
{
  int new_var;
  int i;
  for (i = 0; i <= 4; i++)
  {
    new_var = gUnk_030056FC & (1 << i);
    if (!new_var)
    {
      return i;
    }
  }

  return -1;
}
/* [UpdateEnemyMovementKeysTowardStoredTarget] Uses existing target pixels at actor+0x24/+0x28 and current Q8
 * position+0x14/+0x18. Calls 16C88 and updates input halfword+4 only when 03002344%25 equals actor slot+0
 * times5; radius is the low 16 signed second argument. Unlike 16D40, it does not refresh a player/enemy
 * tracking target. Increments unsigned 16 counter+0x44 each invocation and clears counter/input when the
 * wrapped result>180. No slot, target, pointer or radius validation and no elapsed-frame guarantee. No source
 * caller was found in the pinned src tree; role is anchored by exact common actor fields and the matched
 * tracking sibling. */
void sub_0801A298(u8 *obj, u16 value)
{
    u32 zero;
    if (gUnk_03002344 % 0x19 == *(u16 *)obj * 5) {
        *(u16 *)(obj + 4) = ((s32 (*)(s32, s32, s32, s32, s32))sub_08016C88)(*(s32 *)(obj + 0x14),
                                          *(s32 *)(obj + 0x18),
                                          *(s32 *)(obj + 0x24),
                                          *(s32 *)(obj + 0x28),
                                          (s16)value);
    }
    { u32 next = *(u16 *)(obj + 0x44) + 1;
    zero = 0;
    *(u16 *)(obj + 0x44) = next; }
    if (*(u16 *)(obj + 0x44) > 0xB4) {
        *(u16 *)(obj + 0x44) = zero;
        *(u16 *)(obj + 4) = zero;
    }
}
/* [RollThreeEntryWeightedChoice] Rolls the 32-bit RNG result modulo 100 and scans at most three four-byte
 * records. It accumulates weight byte +1 with 8-bit wrap and returns the first record byte when roll < sum;
 * otherwise returns 0xFF. */
s32 sub_0801A2F0(u8 *arg0)
{
    u32 i;
    u8 *table;
    register u32 roll asm("r2");
    u8 sum;
    u8 result;
    table = arg0;
    roll = (u8)(sub_080008C8() % 100U);
    result = 0xFF;
    i = 0;
    sum = table[1];
    goto test;
loop:
    i++;
    table += 4;
    if (i > 2) goto end;
    sum += table[1];
test:
    if (roll >= sum) goto loop;
    result = *table;
end:
    return result;
}
/* [OffsetPointUsingDirectionLookup] Uses a 16-bit direction to index angle table 0x0847AD0A, combines
 * sine/cosine with unsigned 16-bit input coordinates and speed, then stores output X/Y after shifting right by
 * 8. Speed with bit 0x8000 becomes zero. The volatile Y output also receives an intermediate unshifted value. */
void sub_0801A328(u16 x, u16 y, u16 speed, u32 direction, volatile s32 *out)
{
    volatile s32 *output = out;
    s32 velocity = speed;
    u32 angleIndex = (u16)direction;
    register s32 posX asm("r4") = (u32)x << 8;
    register s32 posY asm("r5") = (u32)y << 8;
    s32 tempX;
    s32 tempY;
    s16 *sine;
    u16 *angle;
    u16 *angleBase;
    if (0x8000 & velocity) velocity = 0;
    sine = gUnk_080B9704;
    angleBase = gUnk_0847AD0A;
    angle = (u16 *)(angleIndex * 2 + (u32)angleBase);
    tempY = sine[*angle] * velocity + posY;
    output[1] = tempY;
    tempX = gUnk_080B9704[*angle + 0x40] * velocity + posX;
    output[1] = tempY >> 8;
    output[0] = tempX >> 8;
}
/* [ResetActorActionSelection] Indexes actor slot without active-mask or bounds validation. */
void sub_0801A388(u32 index)
{
    struct Entity {
        u8 pad[0x7A];
        u16 flags;
        u8 pad2[0x181];
        u8 state1FD;
        u8 pad3[3];
        u8 state201;
        u8 pad4[ENEMY_SIZE - 0x202];
    };
    extern struct Entity *entities asm("gUnk_030056F4");
    struct Entity *base = entities;
    struct Entity *entry = (struct Entity *)(index * ENEMY_SIZE + (u32)base);
    entry->flags |= 4;
    entry->state201 = 0;
    entities[index].state1FD = 0xFF;
}
static inline void FlushRows16(u32 index, u32 count)
{
    u32 pending = 0;
    u32 i;
    u32 value;
    void *destination;

    for (i = 0; i < count; i++) {
        value = gUnk_03005C40[index + i];
        if (value == 0) {
            gUnk_03005C40[index + i] = 1;
            pending++;
        } else {
            if (pending != 0) {
                destination = (void *)(0x0600E000 + index * 0x40);
                sub_08001348(gUnk_03005740 + index * 0x40, destination, pending * 0x40);
                index += pending;
                pending = 0;
            }
            index++;
        }
    }
    if (pending != 0) {
        destination = (void *)(0x0600E000 + index * 0x40);
        sub_08001348(gUnk_03005740 + index * 0x40, destination, pending * 0x40);
    }
}
/* [QueueTextGlyphTiles] Reads scriptbytes until0xFD or>0xF1; glyph=((byte-1)&255), font=03005CA0[0],
 * queues64bytes fromfont+glyph*128 toVRAM0600B000+uploadcursor via01348, writes two consecutive maptiles and
 * advancescursor64. This proves256slotstride128 and used64B per glyph; byte0 maps255, not a Cstring
 * terminator. No full script encoding map claimed. */
#ifdef REGION_JP
void sub_0801A3D0(const TextChar *script, u16 x, u32 row)
{
    s32 off1;
    register u32 column asm("sl") = x;
    u32 y = (u16)row;
    u16 tile;
    FlushRows16(y, 2);
    tile = (gUnk_03005C54 >> 5) + 0x180;
    while (*script != TEXT_CTRL(0xFD) && !(*script & 0x8000)) {
        u32 scratch = (u32)(*script - 1) << 16;
        u32 page = scratch >> 24;
        u8 *font = (u8 *)gUnk_03005CA0[page];
        u32 glyph = 0xFF0000;
        u32 c0, c1, y1;
        glyph &= scratch;
        c0 = column * 2;
        ((u16 *)gUnk_03005740)[(c0 + y * 64) / 2] = tile++ | 0xF000;
        c1 = (column + 1) * 2;
        off1 = c1 + y * 64;
        ((u16 *)gUnk_03005740)[off1 / 2] = tile++ | 0xF000;
        y1 = y + 1;
        ((u16 *)gUnk_03005740)[(c0 + y1 * 64) / 2] = tile++ | 0xF000;
        ((u16 *)gUnk_03005740)[(c1 + y1 * 64) / 2] = tile++ | 0xF000;
        {
            u8 *src = font + (glyph >> 9);
            register u16 *cursor asm("r4") = &gUnk_03005C54;
            asm("" : "+r"(cursor));
            sub_08001348(src, (void *)(0x0600B000 + *cursor), 128);
            *cursor += 128;
        }
        column = (u16)(column + 2);
        script++;
    }
}
#elif defined(REGION_USA)
void sub_0801A3D0(const TextChar *script, u16 x, u32 row)
{
    register u32 column asm("sl") = x;
    volatile u32 savedRow = (u16)row;
    u16 tile;
    FlushRows16((u16)row, 2);
    tile = (gUnk_03005C54 >> 5) + 0x180;
    while (1) {
        register u32 scratch asm("r1");
        u32 xOffset;
        register u32 rowOffset asm("r3");
        register u32 rowLoad asm("r2");
        u16 *map;
        register u32 mapBaseNext asm("r2");
        u32 glyph;
        u8 *font;
        if (*script == TEXT_CTRL(0xFD)) break;
        if (*script & 0x8000) break;
        scratch = (u32)(*script - 1) << 16;
        { u32 page = scratch >> 24; font = (u8 *)gUnk_03005CA0[page]; }
        glyph = 0xFF0000;
        glyph &= scratch;
        xOffset = column * 2;
        rowLoad = savedRow;
        rowOffset = rowLoad * 64;
        rowOffset = xOffset + rowOffset;
        scratch = (u32)gUnk_03005740;
        map = (u16 *)(rowOffset + scratch);
        {
            u16 oldTile = tile++;
            scratch = 0xF000;
            *map = oldTile | scratch;
        }
        scratch = savedRow + 1;
        scratch *= 64;
        xOffset += scratch;
        mapBaseNext = (u32)gUnk_03005740;
        xOffset += mapBaseNext;
        {
            u16 oldTile = tile++;
            scratch = 0xF000;
            *(u16 *)xOffset = oldTile | scratch;
        }
        sub_08001348(font + (glyph >> 9), (void *)(0x0600B000 + gUnk_03005C54), 64);
        gUnk_03005C54 += 64;
        column = (u16)(column + 1);
        script++;
    }
}
#else
void sub_0801A3D0(const u8 *script, u16 x, u32 row)
{
    register u32 column asm("sl") = x;
    volatile u32 savedRow = (u16)row;
    u16 tile;
    FlushRows16((u16)row, 2);
    tile = (gUnk_03005C54 >> 5) + 0x180;
    while (1) {
        register u32 scratch asm("r1");
        u32 xOffset;
        register u32 rowOffset asm("r3");
        register u32 rowLoad asm("r2");
        u16 *map;
        register u32 mapBaseNext asm("r2");
        u32 glyph;
        u8 *font;
        if (*script == 0xFD) break;
        if (*script > 0xF1) break;
        scratch = (u32)(*script - 1) << 16;
        font = (u8 *)gUnk_03005CA0[0];
        glyph = 0xFF0000;
        glyph &= scratch;
        xOffset = column * 2;
        rowLoad = savedRow;
        rowOffset = rowLoad * 64;
        rowOffset = xOffset + rowOffset;
        scratch = (u32)gUnk_03005740;
        map = (u16 *)(rowOffset + scratch);
        {
            u16 oldTile = tile++;
            scratch = 0xF000;
            *map = oldTile | scratch;
        }
        scratch = savedRow + 1;
        scratch *= 64;
        xOffset += scratch;
        mapBaseNext = (u32)gUnk_03005740;
        xOffset += mapBaseNext;
        {
            u16 oldTile = tile++;
            scratch = 0xF000;
            *(u16 *)xOffset = oldTile | scratch;
        }
        sub_08001348(font + (glyph >> 9), (void *)(0x0600B000 + gUnk_03005C54), 64);
        gUnk_03005C54 += 64;
        column = (u16)(column + 1);
        script++;
    }
}
#endif
/* [UnusedNoOpStub4] Lines 1338-1340 define an empty variadic function between glyph tile queuing and text
 * initialization. */
void sub_0801A500(u32 a, u32 b, u32 c, ...)
{
}
/* [InitializeTextTilemapStateAndCommonTiles] Resets text state, clears flagged rows through 1A558, copies
 * common tiles from 080B9AD0 to VRAM 0600C000 with CpuFastSet, and marks all 20 text rows. Font resource
 * descriptors are initialized separately by 1A70C. */
void sub_0801A508(void)
{
    u32 i;
    gUnk_03005C98 = 0;
    gUnk_03005C94 = 0;
    gUnk_03005730 = 0x12;
    sub_0801A558();
    CpuFastSet(gUnk_080B9AD0, (void *)0x0600C000, 0xE0 << 3);
    for (i = 0; i <= 0x13; i++)
        gUnk_03005C40[i] = 1;
}
/* [ClearFlaggedTextTilemapRows] Clears 64 bytes for each flagged row of RAM tilemap 03005740 with CpuFastSet
 * fill, clears each row flag, and resets 03005C54 and 03005C98. It does not directly clear VRAM. */
void sub_0801A558(void)
{
    u8 *flag = gUnk_03005C40;
    u32 i = 0;
    u32 zero;
    for (; i <= 0x13; i++, flag++) {
        if (*flag) {
            zero = 0;
            CpuFastSet(&zero, gUnk_03005740 + i * 0x40, 0x01000010);
            *flag = 0;
        }
    }
    gUnk_03005C54 = 0;
    gUnk_03005C98 = 0;
}
/* [WriteZeroTerminatedUiTileString] Writes bytes as tile indices plus 0x200 and palette bits into the RAM
 * tilemap, queues rows through 1A664, and stops at zero. The newline comparison follows tile/palette
 * composition; conventional newline behavior is not established. */
void sub_0801A5A8(const u8 *script, u8 x, u8 row, u8 palette)
{
    u32 offset = row * 64;
    u16 *start = (u16 *)(x * 2 + (u32)gUnk_03005740);
    u16 *dst = (u16 *)(offset + (u32)start);
    u32 bits;
    palette += 0xF;
    if (*script) {
        u16 *base;
        bits = palette << 12;
        base = start;
        do {
            u16 tile = (*script++ + 0x200) | bits;
            if (tile == 0xA) {
                sub_0801A664(row, 1);
                row++;
                tile = *script++ | bits;
                dst = (u16 *)(row * 64 + (u32)base);
            }
            *dst++ = tile;
        } while (*script);
    }
    sub_0801A664(row, 1);
    gUnk_03005C94 = 1;
}
/* [UnusedNoOpStub5] Lines 1392-1394 define an empty leaf function. */
void sub_0801A628(void) {

}
/* [SetSharedHalfwordToOne] Exact leaf assigns1 to gUnk_03005C98; no arguments, calls, reads or return-value
 * contract. */
void sub_0801A62C(void) {
    gUnk_03005C98 = 1;
}
/* [CountRenderableScriptGlyphs] Counts bytes until 0xFD or a value above 0xF1. Zero counts as a glyph; this is
 * not a zero-terminated string length. */
#if defined(REGION_USA) || defined(REGION_JP)
/* USA 16-bit text: stops at 0xFFFD or any control halfword (bit 15 set). */
s32 sub_0801A638(u8 *text)
{
    TextChar *p = (TextChar *)text;
    u32 n = 0;
    while (*p != TEXT_CTRL(0xFD) && !(*p & 0x8000)) {
        n++;
        p++;
    }
    return n;
}
#else
s32 sub_0801A638(u8 *p)
{
    s32 n = 0;
    while (1) {
        u8 c = *p;
        if (c == 0xFD) break;
        if (c > 0xF1) break;
        n++;
        p++;
    }
    return n;
}
#endif
/* [UpdateSharedHalfwordMinimum] Body compares (u32)global > arg0, then conditionally stores(u16)arg0. This is
 * unsigned minimum update, not signed clamp or unconditional truncation. */
void sub_0801A650(u32 arg0)
{
  if (((u32) gUnk_03005730) > arg0)
  {
    gUnk_03005730 = (u16) arg0;
  }
}
/* [MarkAndQueueTextTilemapRows] Marks previously unflagged rows in 03005C40 and queues RAM tilemap spans from
 * 03005740 to VRAM 0600E000 through 01348 in 64-byte row units. The original index progression does not
 * establish arbitrary-range bounds safety. */
s32 sub_0801A664(u32 index, u32 count)
{
    u32 pending = 0;
    u32 i;
    u32 value;
    void *destination;

    for (i = 0; i < count; i++) {
        value = gUnk_03005C40[index + i];
        if (value == 0) {
            gUnk_03005C40[index + i] = 1;
            pending++;
        } else {
            if (pending != 0) {
                destination = (void *)(0x0600E000 + index * 0x40);
                sub_08001348(gUnk_03005740 + index * 0x40, destination, pending * 0x40);
                index += pending;
                pending = 0;
            }
            index++;
        }
    }
    if (pending != 0) {
        destination = (void *)(0x0600E000 + index * 0x40);
        sub_08001348(gUnk_03005740 + index * 0x40, destination, pending * 0x40);
    }
}
/* [LoadMenuSpritePaletteVariant] For mode 0 resolves resource 0x80006; for mode 1 resolves 0x8004A, both
 * through 06EE0 with resource table 08518938. Passes the resolved address plus 0x120 to palette-shadow loader
 * 00AF0 at palette group 25 with count 1. The mode is compared as a full word. Does not validate the resource
 * pointer, create sprites or wait for palette transfer. No safe default is established for other mode values. */
void sub_0801A6D4(u32 mode)
{
    u8 *base;
    u32 resource;
    switch (mode) {
    case 0: resource = 0x80006; goto load;
    case 1: resource = RES_ID(0x8004A);
load:
        base = (u8 *)sub_08006EE0(resource, (void *)&gUnk_08518938);
    }
    sub_08000AF0(0x19, base + 0x120, 1);
}
/* [InitializeTextFontResources] Resets glyph upload cursor03005C54; asks count07164(4), resolves each
 * i|0x40000 through07290 into03005CA0; initializes additional spriteglyphresource5004A. Class4 count1 and
 * offset table resolve resource40000 to glyphbank92C028 in ownEUdump. */
void sub_0801A70C(void)
{
    u32 count, i;
    gUnk_03005C54 = 0;
    count = sub_08007164(4);
    for (i = 0; i < count; i++)
        gUnk_03005CA0[i] = sub_08007290(i | 0x40000);
    sub_08065158(gUnk_03005C60, RES_ID(0x5004A), 0, -1, 0);
}
/* [DrawScriptGlyphStringAsSprites] Walks bytes until 0xFD or a value above 0xF1, passes frame (u16)(byte - 1)
 * to 65230 using descriptor 03005C60, and advances X by 8 with 16-bit wrap. Byte zero passes frame 65535
 * rather than terminating the string. */
#if defined(REGION_USA) || defined(REGION_JP)
/* USA text is halfword characters: 0xFFFD ends the string, codes with bit 15 set are controls. */
void sub_0801A764(const TextChar *script, u16 x, u16 y)
{
    u32 count;
    while (*script != 0xFFFD && !(*script & 0x8000)) {
        /* The ROM reloads the character after the control test. */
        count = (u16)(*(volatile const TextChar *)script - 1);
        sub_08065230(gUnk_03005C60, x, y, 0, count);
        x = (u16)(x + 8);
        script++;
    }
}
#else
void sub_0801A764(const TextChar *script, u16 x, u16 y)
{
    u32 count;
    while (1) {
        if (*script == 0xFD) break;
        if (*script > 0xF1) break;
        count = (u16)(*script - 1);
        sub_08065230(gUnk_03005C60, x, y, 0, count);
        x = (u16)(x + 8);
        script++;
    }
}
#endif
/* Preserve the blend-call argument evaluation order of the original inlines. */
static inline void blendA16(s32 a, s32 b, s32 c)
{
    sub_080009F8(a, b, c);
}
static inline void blendB16(s32 a, s32 b, s32 c)
{
    sub_080009C0(a, b, c);
}
/* [TaskScreenBrightnessAndWindowTransitions] Waits on signal100; handles requested transitions through shadow
 * BLDCNT at03001290 and BLDY at03001294 plus window IN/OUT and boundary registers. Advances signed direction
 * against duration, yields during ramps, clears active request mask0x16 and waits again. Does not name a
 * particular game screen or color. */
void sub_0801A7AC(void)
{
    struct Transition16Display {
        u8 pad[0x30];
        u16 f30, f32, f34, f36, f38, f3A;
        u8 pad3C[4];
        u16 f40, f42, f44;
    };
    extern struct Transition16Display display16 asm("gUnk_03001250");
    extern s16 flags16 asm("gUnk_03000028");
    extern s16 level16 asm("gUnk_03001294");
    extern s16 displayLevel16 asm("gUnk_03001F40");

    register s16 *step asm("r9");
    struct Transition16Display *screen;
    s16 *savedStep;
    /* These addresses remain live across the yields in both fade loops. */
    register u16 *progress asm("r4");
    s16 *fadeLevel;
    s32 flag2;
    s32 flag16;
    register u32 delta asm("r0");
    u32 total;
    register s32 signedDelta asm("r3");
    flags16 = 1;
    step = &gUnk_03000026;
    screen = &display16;
again:
    sub_080003F4(100);
    {
        register u32 rawFlags asm("r1") = (u16)flags16;
        
        flag2 = (s16)(rawFlags & 2);
        if (flag2 != 0) {
            register u16 *period asm("r5");
            {
                u16 *destination = (u16 *)&display16;
                
                destination = (u16 *)((u8 *)destination + 0x40);
                
                flag2 = 0;
                
                *destination = 255;
            }
            {
                register s16 *testStep asm("r1") = step;
                
                if (*testStep > 0) {
                    progress = (u16 *)&level16;
                    
                    *progress = flag2;
                } else {
                    delta = 16;
                    level16 = delta;
                }
            }
            sub_080003F0();
            blendA16(0, 0x2000, 1);
            progress = &gUnk_03000022;
            period = &gUnk_03000020;
            fadeLevel = &level16;
            {
                register s16 *save asm("r2") = &gUnk_03000026;
                asm("" : "+r"(save));
                savedStep = save;
            }
        fade:
            *fadeLevel = ((s32)(*progress << 4)) / *period;
            {
                register s16 *deltaStep asm("r3") = step;
                
                delta = *(u16 *)deltaStep;
            }
            total = delta + *progress;
            *progress = total;
            signedDelta = (s16)delta;
            if (signedDelta > 0 && *period < (u16)total)
                goto finished;
            if (signedDelta < 0) {
                register u32 mask asm("r3") = 0x8000;
                
                {
                    u32 testMask = mask;
                    asm("" : "+r"(testMask));
                    if (total &= testMask)
                        goto finished;
                }
            }
            sub_080003F0();
            goto fade;
        }
        signedDelta = 16;
        
        delta = signedDelta;
        
        delta &= rawFlags;
        flag16 = (s16)delta;
    }
    if (flag16 != 0) {
        struct Transition16Display *inner;
        register u16 *period asm("r6");
        /* Original blend loop retains display+0x44 independently of its base. */
        register u16 *blendRegister asm("r8");
        progress = (u16 *)step;
        
        if (*(s16 *)progress > 0) {
            register s16 *destination asm("r3") = &level16;
            
            *destination = flag2;
        } else {
            progress = (u16 *)&level16;
            
            *progress = signedDelta;
        }
        inner = &display16;
        progress = &gUnk_03000022;
        period = &gUnk_03000020;
        delta = 0x44;
        asm("" : "+r"(delta));
        delta += (u32)inner;
        
        blendRegister = (u16 *)delta;
        
        {
            register s16 *save asm("r1") = &gUnk_03000026;
            asm("" : "+r"(save));
            savedStep = save;
        }
    blend:
        inner->f40 = 255;
        delta = ((s32)(*progress << 4)) / *period;
        {
            register u16 *destination asm("r2") = blendRegister;
            
            *destination = delta;
        }
        {
            register s16 *deltaStep asm("r3") = step;
            
            delta = *(u16 *)deltaStep;
        }
        total = delta + *progress;
        *progress = total;
        signedDelta = (s16)delta;
        if (signedDelta > 0 && *period < (u16)total)
            goto finished;
        if (signedDelta < 0) {
            register u32 mask asm("r3") = 0x8000;
            
            {
                u32 testMask = mask;
                asm("" : "+r"(testMask));
                if (total &= testMask)
                    goto finished;
            }
        }
        sub_080003F0();
        goto blend;
    finished:
        progress = (u16 *)savedStep;
        
        {
            u32 savedTotal = total;
            s32 readStep = *(s16 *)progress;
            asm("" : "+r"(readStep) : "r"(signedDelta), "r"(savedTotal));
            if (readStep < 0) {
                register u32 zero asm("r3") = 0;
                register u16 *destination asm("r2") = &gUnk_03000022;
                
                *destination = zero;
            }
        }
    } else {
        {
            s32 readStep;
            u16 *period2 = &gUnk_03000020;
            u16 n;
            
            n = 2;
            asm("" : "+r"(n));
            *period2 = n;
            readStep = gUnk_03000026;
            asm("" : "+r"(readStep) : "r"(n), "r"(signedDelta));
            if (readStep > 0) {
                screen->f3A = 0x3F3F;
                screen->f38 = flag16;
                screen->f30 = 0xF0;
                screen->f34 = 0xA0;
                sub_080003F0();
                displayLevel16 = flag16;
                sub_08000B38();
                blendB16(0, 0x2000, 1);
                gUnk_03000022 = 1;
                gUnk_03000026 = flag16;
                sub_080003F0();
            } else {
                screen->f3A = flag16;
                screen->f38 = 0x3F3F;
                screen->f30 = flag16;
                screen->f34 = flag16;
                blendA16(0, 0x2000, 1);
                gUnk_03000022 = flag16;
                {
                    register s32 negative asm("r3") = -1;
                    asm("" : "+r"(negative));
                    delta = negative;
                    gUnk_03000026 = delta;
                }
                sub_080003F0();
            }
        }
    }
    {
        u16 *p = (u16 *)&flags16;
        register u32 value asm("r1") = *p;
        register s32 mask asm("r4") = -23;
        register s32 bits asm("r2");
        asm("" : "+r"(p), "+r"(value), "+r"(mask));
        bits = mask;
        asm("" : "+r"(bits));
        value &= bits;
        *p = value;
    }
    goto again;
}
/* [StartScreenTransitionControllerTask] Initializes screen blend/window transition controls03000020..28,
 * writes BLDCNT0xBF and BLDY0x10, flushes video shadow then allocates0x400-byte stack and starts1A7AC on
 * task03000030. No allocation-failure guard or task priority is inferred. */
void sub_0801A9BC(void)
{
    u8 *base = (u8 *)gUnk_03001250;
    u16 *field = (u16 *)(base + 0x40);
    u32 zero = 0;
    u8 *obj;
    u32 *task;
    *field = 0xBF;
    *(u16 *)(base + 0x44) = 0x10;
    gUnk_03000024 = zero;
    gUnk_03000020 = zero;
    gUnk_03000022 = zero;
    gUnk_03000026 = zero;
    gUnk_03000028 = zero;
    sub_08000B50();
    obj = sub_08001494(0x400);
    task = &gUnk_03000030;
    task[3] = (u32)sub_0801A7AC;
    task[4] = (u32)obj + 0x3FC;
    task[8] = (u32)obj;
    task[2] = 1;
    task[9] = zero;
    sub_08000274(task, 0);
}
/* [RequestScreenBrightnessFadeIn] Requests mode mask0x2, signed direction-1 and progress=duration; wakes
 * signal100. Controller1A7AC maps progress/duration*16 to BLDY, so brightness fade parameter decreases
 * toward0. Existing already-finished-negative guard may return without request; no color/elapsed-millisecond
 * guarantee. */
void sub_0801AA34(u16 value)
{
    s32 mask;
    if (gUnk_03000026 < 0 && (gUnk_03000022 & 0x8000) != 0)
        return;
    gUnk_03000026 = -1;
    gUnk_03000020 = value;
    gUnk_03000022 = value;
    sub_08000420(100);
    mask = 0x29;
    gUnk_03000028 = (gUnk_03000028 | 2) & -mask;
}
/* [RequestScreenBrightnessFadeOut] Requests mode mask0x2, direction+1 and progress0; wakes signal100.
 * Controller1A7AC drives BLDY toward16. Existing positive-completed guard may skip request; exact color
 * depends on BLDCNT configuration. */
void sub_0801AA8C(u16 value)
{
    s32 mask;
    if (gUnk_03000026 == 1 && gUnk_03000022 > gUnk_03000020)
        return;
    gUnk_03000026 = 1;
    gUnk_03000020 = value;
    gUnk_03000022 = 0;
    sub_08000420(100);
    mask = 0x29;
    gUnk_03000028 = (gUnk_03000028 | 2) & -mask;
}
/* [IsScreenTransitionIdle] Returns1 exactly when active transition request mask0x16 in03000028 is clear.
 * Completion mode masks0x8/0x20 and controller marker mask0x1 are excluded from this test. */
s32 sub_0801AAE0(void)
{
  s32 var_r2;
  var_r2 = 0;
  if (!(0x16 & gUnk_03000028))
  {
    var_r2 = 1;
  }
  return var_r2;
}
