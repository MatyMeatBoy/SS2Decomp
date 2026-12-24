#include "global.h"
extern void sub_080657C4();
extern void sub_08065264();
extern void sub_08061E44();
extern void sub_0805A66C();
extern void sub_0805A4BC();
extern void sub_08058A18();
extern void sub_080589A0();
extern void sub_080588C0();
extern void sub_08058620();
extern void sub_080576C4();
extern void sub_080576A8();
extern void sub_08057170();
extern void sub_080570DC();
extern void sub_0802996C();
extern void sub_0802704C();
extern void sub_080267DC();
extern void sub_080169C8();
extern void sub_08000990();
extern u32 gTbl084F0AC0[] asm("gUnk_084F0AC0");
extern void sub_080887D4();
extern void sub_08000274_3(u32, u32, u32) asm("sub_08000274");

void sub_08086860(void);
void sub_08087CC0(void);
void sub_08087A5C(void);
void sub_08087788(void);
void sub_080878AC(void);

extern u32 gUnk_084F26E4[];

extern u32 gUnk_084F4818[];

void sub_08087A5C(void);
struct Task87CC0 { u32 f0,f4,f8,fC,f10,f14,f18,f1C,f20,f24; };
extern struct Task87CC0 task87CC0 asm("gUnk_030061B0");
extern u8 bg87CC0[] asm("gUnk_03001250");
extern u8 table084ECF88_090[] asm("gUnk_084ECF88");
extern u8 table084ECFE8_090[] asm("gUnk_084ECFE8");
extern u8 table084ED048_090[] asm("gUnk_084ED048");
extern u8 table084ED180_090[] asm("gUnk_084ED180");
extern u8 table084ED1E0_090[] asm("gUnk_084ED1E0");
extern u8 table084ED318_090[] asm("gUnk_084ED318");
extern u8 table084ED3D8_090[] asm("gUnk_084ED3D8");
extern u8 table084ED438_090[] asm("gUnk_084ED438");
extern u8 table084ED498_090[] asm("gUnk_084ED498");
extern u8 table084ED4F8_090[] asm("gUnk_084ED4F8");
extern u8 table084ED528_090[] asm("gUnk_084ED528");
extern u8 table084ED588_090[] asm("gUnk_084ED588");
extern u8 table084ED5E8_090[] asm("gUnk_084ED5E8");
extern u8 table084ED648_090[] asm("gUnk_084ED648");
extern u8 table084ED6A8_090[] asm("gUnk_084ED6A8");
extern u8 table084ED708_090[] asm("gUnk_084ED708");
extern u8 table084ED828_090[] asm("gUnk_084ED828");
extern u8 table084ED948_090[] asm("gUnk_084ED948");
extern u8 table084ED9A8_090[] asm("gUnk_084ED9A8");
extern u8 table084EDA08_090[] asm("gUnk_084EDA08");
extern u8 table084EDA68_090[] asm("gUnk_084EDA68");
extern u8 table084EDAC8_090[] asm("gUnk_084EDAC8");
extern u8 table084EDB28_090[] asm("gUnk_084EDB28");
extern u8 table084EDB88_090[] asm("gUnk_084EDB88");
extern u8 table084EDC18_090[] asm("gUnk_084EDC18");
extern u8 table084EDCA8_090[] asm("gUnk_084EDCA8");
struct Bits090 { u32 lo:16; u32 hi:16; };
static inline void StartText090(u32 msg, u32 arg) {
    u8 *buf = sub_08001494(0xC00);
    task87CC0.f20 = (u32)buf;
    task87CC0.fC = (u32)sub_08087A5C;
    task87CC0.f10 = (u32)(buf + 0xBFC);
    task87CC0.f8 = 0xA;
    task87CC0.f24 = 0;
    sub_08000274(&task87CC0, msg, arg);
}
/* [TaskPlayCreditsSpriteSequenceAndReset] No conventional arguments. Initializes background/text and music,
 * chooses first message0x504..0x507 by player count1..4, then sequences messages0x508..0x532 with explicit
 * tick waits and sprite-route requests0x08088AA8, synchronizing scheduler mask0xF1FFF111 between route
 * cohorts. Messages use layout2 and variable duration through0x08087A5C. Checks link-error predicate after the
 * explicit message/route waits and returns immediately on error, without guaranteed common cleanup; the final
 * teardown wait120 has no subsequent link-error check before SoftReset. */
void sub_08087CC0(void) {
    struct Bits090 sp0;
    u32 msg;
    u32 i;

    {
        u16 *bg = (u16 *)bg87CC0;
        bg[1] = 0;
        bg[0] = 0;
        bg[3] = 0;
        bg[2] = 0;
        bg[5] = 0;
        bg[4] = 0;
        bg[7] = 0;
        bg[6] = 0;
    }
    sub_080003F0();
    sub_0801A664(0, 0x13);
    sub_080003F0();
    sub_08000990(0, 1);
    sub_080009F8(0xE00, 0, 1);
    sub_080009C0(0x1100, 0, 1);
    sp0.lo = 0x1C08;
    sub_08000AA8(0, (u16 *)&sp0);
    sub_08058688(0x192);
    sub_080576A8();
    switch ((s32)sub_08002164()) {
    case 1:
        msg = 0x504;
        break;
    case 2:
        msg = 0x505;
        break;
    case 3:
        msg = 0x506;
        break;
    case 4:
        msg = 0x507;
        break;
    }
    StartText090(msg, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x508, 0x2012C);
    sub_08057624(301);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x509, 0x201E0);
    sub_08088AA8((u32)table084ECF88_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(481);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x50A, 0x20258);
    sub_08088AA8((u32)table084ECFE8_090);
    sub_08088AA8((u32)table084ED048_090);
    sub_08088AA8((u32)table084ED180_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(601);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x50B, 0x20294);
    sub_08088AA8((u32)table084ED1E0_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(661);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x50C, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x50D, 0x202EE);
    sub_08088AA8((u32)table084ED318_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(751);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x50E, 0x201E0);
    sub_08088AA8((u32)table084ED3D8_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(481);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x50F, 0x200F0);
    sub_08088AA8((u32)table084ED438_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x510, 0x20154);
    sub_08088AA8((u32)table084ED498_090);
    sub_08088AA8((u32)table084ED4F8_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(341);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x511, 0x20258);
    sub_08088AA8((u32)table084ED528_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(601);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x512, 0x201E0);
    sub_08088AA8((u32)table084ED588_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(481);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x513, 0x20258);
    sub_08088AA8((u32)table084ED5E8_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(601);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x514, 0x200FA);
    sub_08088AA8((u32)table084ED648_090);
    sub_08088AA8((u32)table084ED6A8_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(251);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x515, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x516, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x517, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x518, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x519, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x51A, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x51B, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x51C, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x51D, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x51E, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x51F, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x520, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x521, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x522, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x523, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x524, 0x200F0);
    sub_08057624(241);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x525, 0x2012C);
    sub_08088AA8((u32)table084ED708_090);
    sub_08088AA8((u32)table084ED828_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(301);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x526, 0x201E0);
    sub_08088AA8((u32)table084ED948_090);
    sub_08088AA8((u32)table084ED9A8_090);
    sub_08088AA8((u32)table084EDA08_090);
    sub_08088AA8((u32)table084EDA68_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(481);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x527, 0x2012C);
    sub_08088AA8((u32)table084EDAC8_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(301);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x528, 0x201E0);
    sub_08088AA8((u32)table084EDB28_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(481);
    if (sub_080021A8() != 0)
        return;
    for (i = 0; i <= 7; i++) {
        StartText090(i + 0x529, 0x200F0);
        sub_08057624(0xF1);
        if (sub_080021A8() != 0)
            return;
    }
    sub_08057624(0x78);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x531, 0x2021C);
    sub_08088AA8((u32)table084EDB88_090);
    sub_08088AA8((u32)table084EDC18_090);
    sub_08088AA8((u32)table084EDCA8_090);
    sub_08000420(0xF1FFF111);
    sub_08057624(541);
    if (sub_080021A8() != 0)
        return;
    StartText090(0x532, 0x20258);
    sub_08057624(601);
    if (sub_080021A8() != 0)
        return;
    sub_0800D108();
    if (sub_0800CB9C() != 0) {
        while (sub_08067C18() == 0)
            sub_080003F0();
        while (sub_08067C08() == 0)
            sub_080003F0();
        sub_080021D4();
        sub_08067BF8();
        sub_08061E44(2);
    } else {
        sub_08061E44(1);
    }
    sub_080576C4();
    sub_080586D0(0x1E);
    sub_08057624(0x78);
    SoftReset(0);
}


struct Route090 { s16 x, y, endX, endY; s32 resource; u16 tile; u16 pad; u32 flags, duration; };
s32 spriteInit090(void *, s32, s32, s32, s32) asm("sub_08065158");
s32 draw090(s32, s32, s32, u16, s32, void *, u32, u32) asm("sub_08007870");
/* [TaskPlayScriptedSpriteRouteSequence] r0 points to scene slot with u16 index at+0x40; r1 to 24-byte route
 * records. First waits using scheduler value0xF1FFF111 even for empty sequence. Duration word+20=0 terminates.
 * Per record initializes resource word+8, computes unsigned step1024/duration, interpolates signed-halfword
 * x/y start/end at+0/+2/+4/+6 using progress before increment, draws and yields until progress>1023 or global
 * abort predicate. Flags bit0 feeds animation; bit1 selects fixed u16 frame+12 and alternate resource
 * offset0x120. Palette/descriptor fields derive slot index. Advances24 bytes only on ordinary route
 * completion. */
void sub_080887D4(void *arg0, void *arg1)
{
    u32 sprite[13];
    u16 frame;
    u16 frameWait;
    s32 position[2];
    s32 tile;
    u32 step;
    s32 flip;
    u32 progress;
    u32 fixed;
    struct Route090 *route;
    route = arg1;
    sub_080003F4(0xF1FFF111);
    if (route->duration == 0) return;
    do {
        spriteInit090(sprite, route->resource, 1, -1, 0);
        progress = 0;
        frame = 0;
        frameWait = 0;
        step = 1024U / route->duration;
        flip = route->flags & 1;
        fixed = route->flags & 2;
        if (fixed != 0) {
            sub_08000AF0(*(u16 *)((u8 *)arg0 + 0x40) + 20, (u8 *)sprite[3] + 0x120, 1);
            {u32 value=*(u8 *)((u8 *)arg0+0x40)+4;  *((u8 *)sprite+0x25)=value;}
            tile = 0;
            frame = route->tile;
        } else {
            sub_08000AF0(*(u16 *)((u8 *)arg0 + 0x40) + 20, (void *)sprite[3], 1);
            *((u8 *)sprite + 0x1C) = *(u8 *)((u8 *)arg0 + 0x40) + 4;
            tile = route->tile;
            fixed = 0;
        }
        do {
            sub_080659F4(&position[0], route->x, route->endX, progress);
            sub_080659F4(&position[1], route->y, route->endY, progress);
            progress += step;
            if (fixed == 0) sub_08065370(sprite, route->tile, (s32)&frame, (s32)&frameWait, flip);
            draw090(position[0], position[1], tile, frame, 0, (u8 *)sprite + 0x1C, sprite[2], sprite[0]);
            sub_080003F0();
            if (sub_080021A8() != 0) return;
        } while (progress <= 1023U);
        route++;
    } while (route->duration != 0);
}

struct Task6450 { u32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24; };
extern struct Task6450 gTask6450 asm("gUnk_03006450");
/* [StartStoryIntroductionTask] Allocates a 0x1000-byte stack for shared UI task control 03006450, sets stack
 * pointer base+0xFFC, scheduling-order key 0x64, null destructor and story callback 86860, then starts with
 * first callback argument zero. It does not locally check allocation failure or prior membership before
 * reinitializing the control; no semantic second callback argument is established. */
void sub_08088914(void)
{
    gTask6450.f20 = sub_08001494(0x1000);
    gTask6450.f10 = gTask6450.f20 + 0xFFC;
    gTask6450.f8 = 0x64;
    gTask6450.f24 = 0;
    gTask6450.fC = (u32)sub_08086860;
    sub_08000274((u32)&gTask6450, 0);
}
struct Task3480 { u32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24; };
extern struct Task3480 gTask3480 asm("gUnk_03003480");
extern void sub_08087788();
/* [StartPaletteGrayFadeTask] Four register arguments: low16 r0 first bank, low16 r1 bank count, low16 r2 gray
 * argument, low16 r3 duration. Packs these into two words passed to callback 0x08087788; allocates1024-byte
 * stack into fixed task control0x03003480, top+1020, priority word+8=10 and finalizer0, then scheduler start.
 * No allocation/activity check and no wait for fade completion. Complete original configured body audited
 * against ROM, statically equal to copied verified-main ELF; no local build or runtime test. */
void sub_0808894C(u16 a, u32 b, u16 c, u32 d)
{
    u32 p1 = b << 16 | a;
    u32 p2 = d << 16 | c;
    gTask3480.f20 = sub_08001494(0x400);
    gTask3480.fC = (u32)sub_08087788;
    gTask3480.f10 = gTask3480.f20 + 0x3FC;
    gTask3480.f8 = 0xA;
    gTask3480.f24 = 0;
    sub_08000274_3((u32)&gTask3480, p1, p2);
}
/* [StartCreditsSpriteSequenceTask] No arguments or meaningful return. Allocates4096-byte stack into fixed task
 * control0x03006450, sets top+4092, priority100, finalizer0 and callback0x08087CC0, then starts with
 * argument0. No allocation failure/activity check, previous-stack protection, or wait for narrative
 * sequence/reset completion. Complete pinned matching source body and original configured range preserved for
 * independent static audit; original equals copied verified-main ELF, no local build or runtime test. */
void sub_0808899C(void)
{
    gTask6450.f20 = sub_08001494(0x1000);
    gTask6450.f10 = gTask6450.f20 + 0xFFC;
    gTask6450.f8 = 0x64;
    gTask6450.f24 = 0;
    gTask6450.fC = (u32)sub_08087CC0;
    sub_08000274((u32)&gTask6450, 0);
}
struct Task61B0 { u32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24; };
extern struct Task61B0 gTask61B0 asm("gUnk_030061B0");
/* [StartFourLineSceneMessageTask] r0 full message id; low16 r1 iteration limit. Allocates3072-byte stack and
 * registers callback0x08087A5C on fixed task control0x030061B0, stack top+3068, priority10, finalizer0;
 * forwards limit with high layout bits0. Thus callback uses four-line layout. No malloc/activity check or
 * completion wait. Complete original configured body audited against ROM; copied verified-main ELF static
 * equality does not imply a new build or runtime test. */
void sub_080889D4(u32 arg0, u16 arg1)
{
    gTask61B0.f20 = sub_08001494(0xC00);
    gTask61B0.fC = (u32)sub_08087A5C;
    gTask61B0.f10 = gTask61B0.f20 + 0xBFC;
    gTask61B0.f8 = 0xA;
    gTask61B0.f24 = 0;
    sub_08000274_3((u32)&gTask61B0, arg0, arg1);
}
extern void sub_080878AC();
/* [StartEnabledPaletteModulationTask] Three register arguments: low16 r0 first bank, low16 r1 count, full-word
 * r2 enable-pointer forwarded unchanged. Packs bank range for callback0x080878AC and uses same fixed task
 * control0x03003480 as gray-fade starter. Allocates1024-byte stack, sets top+1020, priority10, finalizer0,
 * starts scheduler. No allocation/activity check; request is not completion. Complete original configured body
 * audited against ROM, statically equal to copied verified-main ELF; no local build or runtime test. */
void sub_08088A18(u16 a, u32 b, u32 c)
{
    u32 p1 = b << 16 | a;
    u32 p2 = c;
    gTask3480.f20 = sub_08001494(0x400);
    gTask3480.fC = (u32)sub_080878AC;
    gTask3480.f10 = gTask3480.f20 + 0x3FC;
    gTask3480.f8 = 0xA;
    gTask3480.f24 = 0;
    sub_08000274_3((u32)&gTask3480, p1, p2);
}
/* [StartTwoLineSceneMessageTask] r0 full message id; low16 r1 iteration limit. Allocates3072-byte stack and
 * registers callback0x08087A5C on fixed task control0x030061B0, stack top+3068, priority10, finalizer0;
 * forwards limit|0x10000, selecting two centered lines. No malloc/activity check or completion wait. Complete
 * original configured body audited against ROM; copied verified-main ELF static equality does not imply a new
 * build or runtime test. */
void sub_08088A60(u32 arg0, u16 arg1)
{
    gTask61B0.f20 = sub_08001494(0xC00);
    gTask61B0.fC = (u32)sub_08087A5C;
    gTask61B0.f10 = gTask61B0.f20 + 0xBFC;
    gTask61B0.f8 = 0xA;
    gTask61B0.f24 = 0;
    sub_08000274_3((u32)&gTask61B0, arg0, arg1 | 0x10000);
}
/* [StartScriptedSpriteRouteTask] Full-word r0 route pointer. Scans15 slots of112 bytes at scene-state+0x7A4,
 * testing embedded task control at slot+0x48 rather than a stored pointer. First inactive slot gets u16
 * index+0x40; allocates2048-byte stack into+0x68, callback0x080887D4 at+0x54, top allocation+2044 at+0x58,
 * priority10 at+0x50, finalizer0 at+0x6C. Starts callback with slot pointer and original route pointer, then
 * waits2 ticks and returns; full pool returns immediately. No malloc check or wait for route completion.
 * Repeated callers in0x08087CC0 pass distinct ROM route records. Complete original configured body audited
 * against ROM, statically equal to copied verified-main ELF; no local build or runtime test. */
void sub_08088AA8(u32 arg)
{
    u8 *base = (u8 *)gUnk_03005CF4;
    u8 *e;
    u32 i;
    u8 *t;
    u32 r;
    for (e = base + 0x7A4, i = 0, t = base + 0x7EC; i <= 0xE; i++, e += 0x70, t = e + 0x48) {
        r = sub_08000470((u32)t);
        if (r == 0) {
            *(u16 *)(e + 0x40) = i;
            *(u32 *)(e + 0x68) = sub_08001494(0x800);
            *(u32 *)(e + 0x54) = (u32)sub_080887D4;
            *(u32 *)(e + 0x58) = *(u32 *)(e + 0x68) + 0x7FC;
            *(u32 *)(e + 0x50) = 0xA;
            *(u32 *)(e + 0x6C) = r;
            sub_08000274_3((u32)t, (u32)e, arg);
            sub_08057624(2);
            break;
        }
    }
}
/* [StartEightLineSceneMessageTask] r0 full message id; low16 r1 iteration limit. Allocates3072-byte stack and
 * registers callback0x08087A5C on fixed task control0x030061B0, stack top+3068, priority10, finalizer0;
 * forwards limit|0x20000, selecting eight centered lines. No malloc/activity check or completion wait.
 * Complete original configured body audited against ROM; copied verified-main ELF static equality does not
 * imply a new build or runtime test. */
void sub_08088B24(u32 arg0, u16 arg1)
{
    gTask61B0.f20 = sub_08001494(0xC00);
    gTask61B0.fC = (u32)sub_08087A5C;
    gTask61B0.f10 = gTask61B0.f20 + 0xBFC;
    gTask61B0.f8 = 0xA;
    gTask61B0.f24 = 0;
    sub_08000274_3((u32)&gTask61B0, arg0, arg1 | 0x20000);
}
/* [TryTriggerThreeEntrySceneExit] r0 route table; full-word r1 destination-entry selector written as u16. Gets
 * local player, reads signed32 fixed positions+0x8C/+0x90 shifted11. Tests indices1..3 of8-byte exit records
 * following table+4+u16(scene+0x36)*0x24, requiring horizontal distance<=1 and exact y, both record
 * coordinates unsigned16. First match sets local-player flag22 via0x08015ED4, requests transition mode3
 * through0801ABE8, flushes/awaits transition with yields, then writes destination selector+0x36, destination
 * scene u16+2, resource pointer from table0x084F0AC0[destination] into+0x71C, clears halfwords+0x10/+0x1C and
 * returns1. No match returns0 with no transition. */
u32 sub_08088B6C(u8 *tbl, u32 arg1)
{
    u8 *p = (u8 *)&gUnk_03003CE0[sub_080020F4()];
    u32 i;
    u16 *e;
    s32 d;
    u8 *gs;
    u16 zero;
    for (i = 1, zero = 0; i <= 3; i++) {
        e = (u16 *)(tbl + (*(u16 *)((u8 *)gUnk_03005CF4 + 0x36) * 36 + 4) + i * 8);
        d = (*(s32 *)(p + PLAYER_FIELD(0x8C)) >> 11) - e[0];
        if (d < 0)
            d = -d;
        if (d <= 1 && (*(s32 *)(p + PLAYER_FIELD(0x90)) >> 11) == e[1]) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_0800BB40();
            gs = (u8 *)gUnk_03005CF4;
            *(u16 *)(gs + 0x36) = arg1;
            *(u16 *)(gs + 2) = e[2];
            *(u32 *)(gs + 0x71C) = gTbl084F0AC0[e[2]];
            *(u16 *)(gs + 0x10) = zero;
            *(u16 *)(gs + 0x1C) = zero;
            return 1;
        }
    }
    return 0;
}
struct Pos090 { s32 x, y; };
struct Player090 {
    u8 pad0[PLAYER_FIELD(0x1C)];
    u16 w1C;                /* 0x1C */
    u16 pad1E;
    u16 state;              /* 0x20 */
    u16 w22;                /* 0x22 */
    u8 pad24[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x24)];
    u32 flags;              /* 0x30 */
    u8 pad34[PLAYER_FIELD(0x68) - PLAYER_FIELD(0x34)];
    u8 b68;                 /* 0x68 */
    u8 pad69[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x69)];
    struct Pos090 pos8C;    /* 0x8C */
    struct Pos090 pos94;    /* 0x94 */
    u8 pad9C[PLAYER_SIZE - PLAYER_FIELD(0x9C)];
};
extern struct Player090 players090[] asm("gUnk_03003CE0");
struct Warp090 { u16 x, y; };
struct Warp8_090 { u16 x, y, dest, pad; };
extern u8 playerCoord88C24[] asm("gUnk_03003D6C");
extern u32 sceneTable88C24[] asm("gUnk_084F0AC0");
void callback2B8A4_090(void) asm("sub_0802B8A4");
/* [HandleSplitScenePortalTransitions] On first entry waits for transition idle, places the local player at the
 * selected spawn or alternate fixed coordinates, initializes camera/session state and scene flags and
 * schedules the continuation. Later returns 1 for the shared transition helper, lower-bound exit, or either
 * upper portal near tile x6/x53 y9; those portals select scene10/13 with spawn3 and clear initialization
 * flags. Returns 0 when no transition is selected. */
s32 sub_08088C24(u8 *arg0) {
    struct Warp090 *w;
    s32 idx;
    s32 cf;
    s32 r;
    s32 d;
    struct Player090 *p;
    struct Player090 *q2;

    if (*(u16 *)(gUnk_03005CF4 + 0x10) == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        w = (struct Warp090 *)(arg0 + (*(u16 *)(gUnk_03005CF4 + 0x36) * 0x24 + 4));
        idx = sub_080020F4();
        cf = sub_0800CF10();
        if (cf == 0) {
            s32 j = sub_080020F4();
            players090[j].pos8C.x = w->x << 8;
            players090[j].pos8C.y = w->y << 8;
            players090[j].pos94 = players090[j].pos8C;
#ifdef REGION_JP
            (&players090[idx])->state = 0;
            if (players090[idx].flags & 0x2000) {
                players090[idx].flags &= ~0x2000;
                sub_0802996C();
                (&players090[idx])->b68 = 1;
                sub_0806617C();
            }
#else
            p = &players090[idx];
            p->state = 0;
            if (players090[idx].flags & 0x2000) {
                players090[idx].flags &= ~0x2000;
                sub_0802996C();
                p->b68 = 1;
                sub_0806617C();
            }
#endif
        } else {
            sub_0800903C(0, 0, 0, 0, 0, 0);
            players090[idx].pos8C.x = 0xB800 - idx * 0x1800;
            players090[idx].pos8C.y = 0x14000;
            sub_080657C4(idx, 1);
            sub_0800CEFC();
            p = &players090[idx];
            p->state = 0xC;
            p->w22 = 2;
            p->w1C = 0;
        }
        players090[idx].pos94 = players090[idx].pos8C;
        sub_0800CCDC();
        sub_08009930(0, 0);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        {
            u8 *q = (PLAYER_SIZE * idx) + playerCoord88C24;
            sub_0800AD04(q, q + 4, sub_0800CCCC());
        }
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            *(u16 *)(gs + 0x10) = 1;
            *(u16 *)(gs + 0x1C) = 1;
        }
        *(u32 *)((PLAYER_SIZE * idx) + (playerCoord88C24 - 0x5C)) &= 0x2000;
        sub_08067D74();
        sub_08057624(0xA);
        sub_08057328(0, callback2B8A4_090);
        sub_08015EF8();
        sub_08015C38();
        return 0;
    }
    r = sub_08088B6C(arg0, 0);
    if (r != 0)
        return 1;
    if ((players090[sub_080020F4()].pos8C.y >> 11) > 0x39) {
        players090[sub_080020F4()].flags |= 2;
        sub_08067D74();
        sub_0800BB40();
        sub_080586D0(2);
        sub_0801ABE8(3);
        sub_0800D0A8();
        sub_080003F4(0xBBA);
        sub_080570DC(*(u16 *)gUnk_03005CF4);
        *(u16 *)(gUnk_03005CF4 + 0x58) = r;
        return 1;
    }
    q2 = &players090[sub_080020F4()];
    d = (q2->pos8C.x >> 11) - 6;
    if (d < 0)
        d = -d;
    if (d <= 1 && (q2->pos8C.y >> 11) == 9) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            u16 zero = 0;
            *(u16 *)(gs + 0x36) = 3;
            *(u16 *)(gs + 2) = 10;
            *(u32 *)(gs + 0x71C) = sceneTable88C24[10];
            *(u16 *)(gs + 0x10) = zero;
            *(u16 *)(gs + 0x1C) = zero;
        }
        return 1;
    }
    d = (q2->pos8C.x >> 11) - 0x35;
    if (d < 0)
        d = -d;
    if (d <= 1 && (q2->pos8C.y >> 11) == 9) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            u16 zero = 0;
            *(u16 *)(gs + 0x36) = 3;
            *(u16 *)(gs + 2) = 13;
            *(u32 *)(gs + 0x71C) = sceneTable88C24[13];
            *(u16 *)(gs + 0x10) = zero;
            *(u16 *)(gs + 0x1C) = zero;
        }
        return 1;
    }
    return 0;
}


extern u8 playerCoord88F30[] asm("gUnk_03003D6C");
extern u32 sceneTable88F30[] asm("gUnk_084F0AC0");
void callback2C2A0_090(void) asm("sub_0802C2A0");
/* [HandleThreePortalSceneTransitions] On first entry waits for transition idle, places the local player from
 * the selected spawn record, initializes camera and scene flags and schedules the continuation. Otherwise
 * tests three nearby portal records and chooses their destination with special spawn4/5 for records2/3 leading
 * to scene0. Also handles lower exit to scene6 spawn3 and left/right exits to scene10/13 spawn0. Transition
 * paths stop map updates, wait for fade and return1; no match returns0. The left boundary path clears
 * scene+0x10 only, unlike the other boundary paths that also clear +0x1C. */
s32 sub_08088F30(u8 *arg0) {
    s32 idx;
    struct Warp090 *warp;
    struct Player090 *p;
    struct Warp8_090 *w;
    u32 i;
    s32 d;

    if (*(u16 *)(gUnk_03005CF4 + 0x10) == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        i = sub_080020F4();
        w = (struct Warp8_090 *)(arg0 + (*(u16 *)(gUnk_03005CF4 + 0x36) * 0x24 + 4));
        sub_0800CCDC();
        {
            s32 j = sub_080020F4();
            players090[j].pos8C.x = w->x << 8;
            players090[j].pos8C.y = w->y << 8;
            players090[j].pos94 = players090[j].pos8C;
        }
        sub_08009930(0, 1);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        {
            u8 *q = (PLAYER_SIZE * i) + playerCoord88F30;
            sub_0800AD04(q, q + 4, sub_0800CCCC());
        }
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            *(u16 *)(gs + 0x10) = 1;
            *(u16 *)(gs + 0x1C) = 1;
        }
        sub_08015C38();
        sub_08015EF8();
        sub_08057328(0, callback2C2A0_090);
    } else {
        u16 zero;
        p = &players090[sub_080020F4()];
        for (i = 1; i <= 3; i++) {
            w = (struct Warp8_090 *)(arg0 + (*(u16 *)(gUnk_03005CF4 + 0x36) * 0x24 + 4)) + i;
            zero = 0;
            d = (p->pos8C.x >> 11) - w->x;
            if (d < 0)
                d = -d;
            if (d <= 1 && (p->pos8C.y >> 11) == w->y) {
                sub_08015ED4();
                sub_0801ABE8(3);
                sub_0800BB40();
                while (sub_0801AAE0() == 0)
                    sub_080003F0();
                sub_0800BB40();
                if (w->dest == 0) {
                    if (i == 2)
                        *(u16 *)(gUnk_03005CF4 + 0x36) = 4;
                    else if (i == 3)
                        *(u16 *)(gUnk_03005CF4 + 0x36) = 5;
                } else {
                    *(u16 *)(gUnk_03005CF4 + 0x36) = zero;
                }
                {
                    u8 *gs = (u8 *)gUnk_03005CF4;
                    *(u16 *)(gs + 2) = w->dest;
                    *(u32 *)(gs + 0x71C) = sceneTable88F30[w->dest];
                    *(u16 *)(gs + 0x10) = zero;
                    *(u16 *)(gs + 0x1C) = zero;
                }
                return 1;
            }
        }
    }
    if ((players090[sub_080020F4()].pos8C.y >> 11) > 0x23) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            u16 zero = 0;
            *(u16 *)(gs + 0x36) = 3;
            *(u16 *)(gs + 2) = 6;
            *(u32 *)(gs + 0x71C) = sceneTable88F30[6];
            *(u16 *)(gs + 0x10) = zero;
            *(u16 *)(gs + 0x1C) = zero;
        }
        return 1;
    }
    if ((players090[sub_080020F4()].pos8C.x >> 11) <= 2) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            *(u16 *)(gs + 0x36) = 0;
            *(u16 *)(gs + 2) = 10;
            *(u32 *)(gs + 0x71C) = sceneTable88F30[10];
            *(u16 *)(gs + 0x10) = 0;
        }
        return 1;
    }
    if ((players090[sub_080020F4()].pos8C.x >> 11) > 0x57) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            *(u16 *)(gs + 0x36) = 0;
            *(u16 *)(gs + 2) = 13;
            *(u32 *)(gs + 0x71C) = sceneTable88F30[13];
            *(u16 *)(gs + 0x10) = 0;
            *(u16 *)(gs + 0x1C) = 0;
        }
        return 1;
    }
    return 0;
}


extern u8 playerCoord89204[] asm("gUnk_03003D6C");
extern u32 sceneTable89204[] asm("gUnk_084F0AC0");
void callback2AA28_090(void) asm("sub_0802AA28");
/* [UpdateMapZeroArea2Scene] Waits transition idle, places player from input table and marks map-set0. */
s32 sub_08089204(u8 *arg0) {
    s32 idx;
    struct Warp090 *warp;
    u32 *flags;
    struct Player090 *p;

    if (*(u16 *)(gUnk_03005CF4 + 0x10) == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        idx = sub_080020F4();
        warp = (struct Warp090 *)(arg0 + (*(u16 *)(gUnk_03005CF4 + 0x36) * 0x24 + 4));
        sub_0800CCDC();
        if (players090[idx].flags & 0x2000)
            sub_0802996C();
        players090[idx].flags &= ~0x400;
        sub_08067D74();
        p = (struct Player090 *)sub_080020F4();
        players090[(s32)p].pos8C.x = warp->x << 8;
        players090[(s32)p].pos8C.y = warp->y << 8;
        players090[(s32)p].pos94 = players090[(s32)p].pos8C;
        sub_08009930(0, 2);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        gUnk_03003170.pad76 = 0x20;
        {
            u8 *q = (PLAYER_SIZE * idx) + playerCoord89204;
            sub_0800AD04(q, q + 4, sub_0800CCCC());
        }
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            *(u16 *)(gs + 0x10) = 1;
            *(u16 *)(gs + 0x1C) = 1;
        }
        sub_08015C38();
        sub_08015EF8();
        sub_08057328(0, callback2AA28_090);
    }
    if ((players090[sub_080020F4()].pos8C.y >> 11) == 0x1F) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            u16 zero = 0;
            *(u16 *)(gs + 0x36) = 2;
            *(u16 *)(gs + 2) = 8;
            *(u32 *)(gs + 0x71C) = sceneTable89204[8];
            *(u16 *)(gs + 0x10) = zero;
            *(u16 *)(gs + 0x1C) = zero;
        }
        return 1;
    }
    return 0;
}


extern u8 playerCoord89384[] asm("gUnk_03003D6C");
extern u32 sceneTable89384[] asm("gUnk_084F0AC0");
void callback2C674_090(void) asm("sub_0802C674");
/* [UpdateMapZeroArea3Or20] Entry initialization waits transition idle and places current/previous local player
 * position. */
s32 sub_08089384(u8 *arg0) {
    s32 idx;
    struct Warp090 *warp;
    struct Player090 *p;

    if (*(u16 *)(gUnk_03005CF4 + 0x10) == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        idx = sub_080020F4();
        warp = (struct Warp090 *)(arg0 + (*(u16 *)(gUnk_03005CF4 + 0x36) * 0x24 + 4));
        sub_0800CCDC();
        p = (struct Player090 *)sub_080020F4();
        players090[(s32)p].pos8C.x = warp->x << 8;
        players090[(s32)p].pos8C.y = warp->y << 8;
        players090[(s32)p].pos94 = players090[(s32)p].pos8C;
        players090[idx].pos94 = players090[idx].pos8C;
        if (sub_08057B98(0xA) != 0)
            sub_08009930(0, 0x14);
        else
            sub_08009930(0, 3);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        {
            u8 *q = (PLAYER_SIZE * idx) + playerCoord89384;
            sub_0800AD04(q, q + 4, sub_0800CCCC());
        }
        sub_08057328(0, callback2C674_090);
        sub_08015EF8();
        sub_08015C38();
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            *(u16 *)(gs + 0x10) = 1;
            *(u16 *)(gs + 0x1C) = 1;
        }
        return 0;
    }
    if (sub_08088B6C(arg0, 3) != 0)
        return 1;
    if ((players090[sub_080020F4()].pos8C.y >> 11) > 0x37) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        {
            u8 *gs = (u8 *)gUnk_03005CF4;
            u16 zero = 0;
            *(u16 *)(gs + 0x36) = 3;
            *(u16 *)(gs + 2) = zero;
            *(u32 *)(gs + 0x71C) = sceneTable89384[0];
            *(u16 *)(gs + 0x10) = zero;
            *(u16 *)(gs + 0x1C) = zero;
        }
        return 1;
    }
    return 0;
}


extern u8 playerCoord89500[] asm("gUnk_03003D6C");
s32 spriteInit090(void *, s32, s32, s32, s32) asm("sub_08065158");
void callback3D99C_090(void) asm("sub_0803D99C");
void callback2CF84_090(void) asm("sub_0802CF84");
/* [UpdateMapZeroArea4Scene] Normal entry uses supplied position and clears player flag mask0x2026. */
s32 sub_08089500(u8 *arg0) {
    u32 sprite[13];
    u32 idx;
    struct Warp090 *warp;
    struct Player090 *p;

    if (*(u16 *)(gUnk_03005CF4 + 0x10) != 0)
        goto check;
    while (sub_0801AAE0() == 0)
        sub_080003F0();
    idx = sub_080020F4();
    warp = (struct Warp090 *)(arg0 + (*(u16 *)(gUnk_03005CF4 + 0x36) * 0x24 + 4));
    if (sub_0800CF10() == 0) {
        s32 j = sub_080020F4();
        players090[j].pos8C.x = warp->x << 8;
        players090[j].pos8C.y = warp->y << 8;
        players090[j].pos94 = players090[j].pos8C;
        players090[idx].flags &= 0xFFFFDFD9;
    } else {
        if (sub_0800CDC0() != 0) {
            sub_08056F8C();
            sub_0805A66C();
            sub_080169C8();
            sub_0800CDAC();
            sub_080267DC();
            if (gUnk_03003170.curLevel == 0xD)
                sub_080B6360();
        } else {
            sub_080657C4(idx, 1);
        }
        switch (idx) {
        case 0:
            players090[idx].pos8C.x = 0x12C00;
            players090[idx].pos8C.y = 0x5200;
            break;
        case 1:
            players090[1].pos8C.x = 0x12100;
            players090[1].pos8C.y = 0x5200;
            break;
        case 2:
            players090[2].pos8C.x = 0x13700;
            players090[2].pos8C.y = 0x5200;
            break;
        case 3:
            players090[3].pos8C.x = 0x11600;
            players090[3].pos8C.y = 0x5200;
            break;
        }
        p = &players090[idx];
        p->state = 0;
        players090[idx].flags = (players090[idx].flags & 0xFFFFDFDB) | 2;
        sub_0802996C();
        spriteInit090(sprite, RES_ID(0x5008C), 8, -1, 0);
        sub_08000AF0(0x17, (void *)sprite[3], 2);
        p->b68 = 1;
        sub_0806617C();
    }
    sub_0800CCDC();
    sub_0800903C(0, 0, 0, 0, 0, 0);
    players090[idx].pos94 = players090[idx].pos8C;
    sub_08067D74();
    sub_08057624(0xA);
    sub_08009930(0, 4);
    while (sub_0800BA6C() == 0)
        sub_080003F0();
    {
        u8 *q = (PLAYER_SIZE * idx) + playerCoord89500;
        sub_0800AD04(q, q + 4, sub_0800CCCC());
    }
    if (sub_0800CF10() != 0) {
        sub_08057328(0, callback3D99C_090);
        sub_0800CEFC();
    } else {
        sub_08057328(0, callback2CF84_090);
    }
    sub_08015EF8();
    {
        u8 *gs = (u8 *)gUnk_03005CF4;
        *(u16 *)(gs + 0x10) = 1;
        *(u16 *)(gs + 0x1C) = 1;
    }
    sub_08015C38();
    goto ret0;
check:
    if (sub_08088B6C(arg0, 4) != 0)
        return 1;
ret0:
    return 0;
}


/* JP form of the "place the local player at a map entry" block shared by the map-exit scenes: current
 * position from the entry halfwords, previous position copied from it. */
#define JP_PLACE_LOCAL_PLAYER_AT(playerBase, players, position, Pos) { \
    register u32 playerOffset asm("r1"); register u8 *field asm("r2"); \
    u8 *player; \
    playerOffset = sub_080020F4(); \
    playerBase = (players); \
    playerOffset *= PLAYER_SIZE; \
    field = playerBase; field += PLAYER_FIELD(0x8C); field = (u8 *)(playerOffset + (u32)field); \
    *(u32 *)field = (u32)(position)[0] << 8; \
    field = playerBase; field += PLAYER_FIELD(0x90); field = (u8 *)(playerOffset + (u32)field); \
    *(u32 *)field = (u32)(position)[1] << 8; \
    player = (u8 *)(playerOffset + (u32)playerBase); \
    *(Pos *)(player + PLAYER_FIELD(0x94)) = *(Pos *)(player + PLAYER_FIELD(0x8C)); }
#define JP_PLACE_LOCAL_PLAYER(players, position, Pos) { \
    register u8 *playerBase asm("r3"); \
    JP_PLACE_LOCAL_PLAYER_AT(playerBase, players, position, Pos) }
/* [UpdateMapZeroArea5Scene] Selects entry position, writes current/previous player position and marks
 * map-set0. */
s32 sub_08089784(u8 *table)
{
    struct State978491 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct Pos978491 { u32 x, y; };
    const u16 *position;
    u8 *player;
    s32 *coordinates;
    extern struct State978491 *state978491 asm("gUnk_03005CF4");
    extern u8 players978491[] asm("gUnk_03003CE0");
    extern u8 coords978491[] asm("gUnk_03003D6C");
    extern u8 profile978491[] asm("gUnk_03003170");
    extern u32 scripts978491[] asm("gUnk_084F0AC0");
    extern void callback978491(void) asm("sub_0802D050");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId; register s32 offset JP_NOASM("r2");

    if (state978491->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {u32 delta=state978491->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        JP_PLACE_LOCAL_PLAYER(players978491, position, struct Pos978491)
#else
        {u8 *base; register u8 *px asm("r1");
#ifdef REGION_USA
        offset=sub_080020F4();base=players978491;offset*=PLAYER_SIZE;{register u8 *xf asm("r3");u8 *yf;xf=base+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=base+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=base;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct Pos978491 *)offset=*(struct Pos978491 *)xf;}}
#else
        offset=sub_080020F4();base=players978491;offset*=PLAYER_SIZE;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        offset+=(u32)base;player=(u8 *)offset;*(struct Pos978491 *)(player+PLAYER_FIELD(0x94))=*(struct Pos978491 *)(player+PLAYER_FIELD(0x8C));}
#endif
#endif
        sub_08009930(0, 5);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        {u8 *p=profile978491; u32 v; p+=0x76;v=0x20;*(u16 *)p=v;}
        coordinates = (s32 *)(coords978491 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callback978491);
        sub_08015EF8();
        state978491->step = 1;
        state978491->active = 1;
        sub_08015C38();
    }
#ifdef REGION_JP
    {s32 idx; offset=sub_080020F4(); player=players978491; offset*=PLAYER_SIZE; player+=PLAYER_FIELD(0x90); idx=offset+(u32)player;
#else
    {s32 idx=sub_080020F4(); u8 *p=players978491; u32 stride=PLAYER_SIZE; idx*=stride;p+=PLAYER_FIELD(0x90);
    idx+=(u32)p;
#endif
    if ((*(s32 *)idx >> 11) > 0x1E) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        state978491->row = 3;
        state978491->destination = 8;
        state978491->script = scripts978491[8];
        state978491->step = 0;
        state978491->active = 0;
        return 1;
    }
    return 0;
    }
}
/* [UpdateMapZeroArea12Scene] Initial placement/load0/12/readiness/camera and callback2D200 setup. */
s32 sub_080898D4(u8 *input)
{
    struct State98D491 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct Pos98D491 { u32 x, y; };
    struct Exit98D491 { u16 x, y, destination, unused; };
    register u8 *table asm("r8")=input;
    const u16 *position;
    u8 *player;
    s32 *coordinates;
    register const struct Exit98D491 *exit asm(JP_ALT("r5","r4"));
    u32 exitIndex;
    s32 difference;
    extern struct State98D491 *state98D491 asm("gUnk_03005CF4");
    extern u8 players98D491[] asm("gUnk_03003CE0");
    extern u8 coords98D491[] asm("gUnk_03003D6C");
    extern u32 scripts98D491[] asm("gUnk_084F0AC0");
    extern void callback98D491(void) asm("sub_0802D200");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    register s32 myId asm(JP_ALT("r4","r5")); register s32 offset JP_NOASM("r2");

    if (state98D491->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {u32 delta=state98D491->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        JP_PLACE_LOCAL_PLAYER(players98D491, position, struct Pos98D491)
#else
        {u8 *base; register u8 *px asm("r1");
#ifdef REGION_USA
        offset=sub_080020F4();base=players98D491;{register u8 *xf asm("r3");register u8 *yf asm("r1");register u8 *b12 asm("ip")=base;offset*=PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12;yf+=PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct Pos98D491 *)offset=*(struct Pos98D491 *)xf;}}
#else
        offset=sub_080020F4();base=players98D491;offset*=PLAYER_SIZE;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        {u8 *p;offset+=(u32)base;p=(u8 *)offset;*(struct Pos98D491 *)(p+PLAYER_FIELD(0x94))=*(struct Pos98D491 *)(p+PLAYER_FIELD(0x8C));}}
#endif
#endif
        sub_08009930(0, 0xC);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coords98D491 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        state98D491->step = 1;
        state98D491->active = 1;
        sub_08015C38();
        sub_08057328(0, (u32)callback98D491);
        sub_08015EF8();
    } else {
    player = players98D491 + sub_080020F4() * PLAYER_SIZE;
    for (exitIndex = 1; exitIndex <= 3; exitIndex++) {
        {register u32 row asm("r0")=state98D491->row*0x24;register u32 col asm("r1");row+=4;row=(u32)table+row;col=exitIndex*8;exit=(const struct Exit98D491 *)(row+col);}
        difference = (*(s32 *)(player + PLAYER_FIELD(0x8C)) >> 11) - exit->x;
        if (difference < 0)
            difference = -difference;
        if (difference <= 1 && (*(s32 *)(player + PLAYER_FIELD(0x90)) >> 11) == exit->y) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_0800BB40();
            if (exit->destination == 7 && exitIndex != 2) {
                if (exitIndex == 3)
                    state98D491->row = 1;
            } else {
                state98D491->row = 0;
            }
            state98D491->destination = exit->destination;
            state98D491->script = scripts98D491[exit->destination];
            state98D491->step = 0;
            state98D491->active = 0;
            return 1;
        }
    }
    }
#ifdef REGION_JP
    {s32 idx; offset=sub_080020F4(); player=players98D491; offset*=PLAYER_SIZE; player+=PLAYER_FIELD(0x90); idx=offset+(u32)player;
#else
    {s32 idx=sub_080020F4(); u8 *p=players98D491; u32 stride=PLAYER_SIZE; idx*=stride;p+=PLAYER_FIELD(0x90);
    idx+=(u32)p;
#endif
    if ((*(s32 *)idx >> 11) > 0x11) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        state98D491->row = 1;
        state98D491->destination = 0;
        state98D491->script = scripts98D491[0];
        state98D491->step = 0;
        state98D491->active = 0;
        return 1;
    }
    return 0;
    }
}
/* [UpdateMapZeroArea6Scene] Initial branch uses selected table position for current/previous player
 * coordinates. */
s32 sub_08089AE4(u8 *table)
{
    struct State9AE491 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct Pos9AE491 { u32 x, y; };
    struct Exit9AE491 { u16 x, y, destination, unused; };
    const u16 *position;
    u8 *player;
    s32 *coordinates;
#if defined(REGION_USA) || defined(REGION_JP)
    register const struct Exit9AE491 *exit asm("r5");
#else
    register const struct Exit9AE491 *exit asm("r6");
#endif
    u32 exitIndex;
    u32 zero;
    s32 difference;
    extern struct State9AE491 *state9AE491 asm("gUnk_03005CF4");
    extern u8 players9AE491[] asm("gUnk_03003CE0");
    extern u8 coords9AE491[] asm("gUnk_03003D6C");
    extern u32 scripts9AE491[] asm("gUnk_084F0AC0");
    extern void callback9AE491(void) asm("sub_0802D2C8");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId; register s32 offset asm("r2");

    if (state9AE491->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {register u32 delta asm("r0")=state9AE491->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        {register u8 *base asm("r4");
        JP_PLACE_LOCAL_PLAYER_AT(base, players9AE491, position, struct Pos9AE491)
        sub_0800CCDC();
        {u32 *flags;s32 index=myId*PLAYER_SIZE;base+=PLAYER_FIELD(0x30);index+=(u32)base;flags=(u32 *)index;*flags &= 0x2000;}}
#else
#if defined(REGION_USA)
        {u8 *base; register u8 *px asm("r1"); register u32 stride asm("r4");
#else
        {u8 *base; register u8 *px asm("r1"); register u32 stride asm("r5");
#endif
#ifdef REGION_USA
        offset=sub_080020F4();base=players9AE491;stride=PLAYER_SIZE;{register u8 *xf asm("r3");register u8 *yf asm("r1");u8 *b12=base;offset*=stride;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct Pos9AE491 *)offset=*(struct Pos9AE491 *)xf;}
#else
        offset=sub_080020F4();base=players9AE491;stride=PLAYER_SIZE;offset*=stride;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        {u8 *p;offset+=(u32)base;p=(u8 *)offset;*(struct Pos9AE491 *)(p+PLAYER_FIELD(0x94))=*(struct Pos9AE491 *)(p+PLAYER_FIELD(0x8C));}
#endif
        sub_0800CCDC();
#if defined(REGION_USA)
        {u32 *flags;s32 index=myId;index*=stride;{u8 *fb=base;fb+=PLAYER_FIELD(0x30);index+=(u32)fb;}flags=(u32 *)index;*flags &= 0x2000;}}
#else
        {u32 *flags;s32 index=myId;index*=stride;base+=PLAYER_FIELD(0x30);index+=(u32)base;flags=(u32 *)index;*flags &= 0x2000;}}
#endif
#endif
        sub_08067D74();
        sub_08009930(0, 6);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coords9AE491 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callback9AE491);
        sub_08015EF8();
        state9AE491->step = 1;
        state9AE491->active = 1;
        sub_08015C38();
        return 0;
    }
    player = players9AE491 + sub_080020F4() * PLAYER_SIZE;
#if defined(REGION_USA) || defined(REGION_JP)
    exitIndex=1;
#else
    exitIndex=1;zero=0;
#endif
    for (; exitIndex <= 3; exitIndex++) {
        {register u32 row asm("r0")=state9AE491->row*0x24;register u32 col asm("r1");row+=4;row=(u32)table+row;col=exitIndex*8;exit=(const struct Exit9AE491 *)(row+col);}
        difference = (*(s32 *)(player + PLAYER_FIELD(0x8C)) >> 11) - exit->x;
        if (difference < 0)
            difference = -difference;
        if (difference <= 1 && (*(s32 *)(player + PLAYER_FIELD(0x90)) >> 11) == exit->y) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_0800BB40();
            if (exitIndex == 1)
                state9AE491->row = exitIndex;
            else if (exitIndex == 2)
                state9AE491->row = exitIndex;
            {struct State9AE491 *p=state9AE491;
#if defined(REGION_USA) || defined(REGION_JP)
            p->destination=exit->destination;p->script=scripts9AE491[exit->destination];p->step=0;p->active=0;}
#else
            p->destination=exit->destination;p->script=scripts9AE491[exit->destination];p->step=zero;p->active=zero;}
#endif
            return 1;
        }
    }
    return 0;
}
/* [UpdateMapZeroArea13Scene] Places player from table, masks flags with0x2000 and requests flags update. */
s32 sub_08089CA0(u8 *table)
{
    struct State9CA091 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct Pos9CA091 { u32 x, y; };
    struct Exit9CA091 { u16 x, y, destination, unused; };
    const u16 *position;
#if !defined(REGION_USA) && !defined(REGION_JP)
    u8 *player;
#endif
    s32 *coordinates;
#if defined(REGION_USA) || defined(REGION_JP)
    register const struct Exit9CA091 *exit asm(JP_ALT("r5","r4"));
#else
    register const struct Exit9CA091 *exit asm("r4");
#endif
    u32 exitIndex;
#if defined(REGION_USA) || defined(REGION_JP)
    u8 *player;
#else
    register u32 zero asm("r8");
#endif
    s32 difference;
    extern struct State9CA091 *state9CA091 asm("gUnk_03005CF4");
    extern u8 players9CA091[] asm("gUnk_03003CE0");
    extern u8 coords9CA091[] asm("gUnk_03003D6C");
#if !defined(REGION_USA) && !defined(REGION_JP)
    extern u32 scripts9CA091[] asm("gUnk_084F0AC0");
#endif
    extern void callback9CA091(void) asm("sub_0802D568");
    extern s32 sub_08009930(u32, u32);
#if defined(REGION_USA) || defined(REGION_JP)
    extern u32 scripts9CA091[] asm("gUnk_084F0AC0");
#endif
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId; register s32 offset JP_NOASM("r2");

    if (state9CA091->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {register u32 delta asm("r0")=state9CA091->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        {register u8 *base asm("r3");
        JP_PLACE_LOCAL_PLAYER_AT(base, players9CA091, position, struct Pos9CA091)
        {u32 *flags;s32 index=myId*PLAYER_SIZE;base+=PLAYER_FIELD(0x30);index+=(u32)base;flags=(u32 *)index;*flags &= 0x2000;}}
#else
#if defined(REGION_USA)
        {u8 *base; register u8 *px asm("r1"); register u32 stride asm("r4");
#else
        {u8 *base; register u8 *px asm("r1"); u32 stride;
#endif
#ifdef REGION_USA
        offset=sub_080020F4();base=players9CA091;stride=PLAYER_SIZE;{u8 *xf;u8 *yf;u8 *b12 asm("ip")=base;offset*=stride;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{u8 *dst=b12;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct Pos9CA091 *)offset=*(struct Pos9CA091 *)xf;}
#else
        offset=sub_080020F4();base=players9CA091;stride=PLAYER_SIZE;offset*=stride;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        {u8 *p;struct Pos9CA091 *dest;offset+=(u32)base;p=(u8 *)offset;dest=(struct Pos9CA091 *)(p+PLAYER_FIELD(0x94));*dest=*(struct Pos9CA091 *)(p+PLAYER_FIELD(0x8C));}
#endif
#if defined(REGION_USA)
        {u32 *flags;s32 index=myId;u8 *t;index*=stride;t=base+PLAYER_FIELD(0x30);index+=(u32)t;flags=(u32 *)index;*flags &= 0x2000;}}
#else
        {u32 *flags;s32 index=myId;index*=stride;base+=PLAYER_FIELD(0x30);index+=(u32)base;flags=(u32 *)index;*flags &= 0x2000;}}
#endif
#endif
        sub_08067D74();
        sub_08009930(0, 0xD);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coords9CA091 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08015EF8();
        sub_08057328(0, (u32)callback9CA091);
        state9CA091->step = 1;
        state9CA091->active = 1;
        sub_08015C38();
    } else {
    player = players9CA091 + sub_080020F4() * PLAYER_SIZE;
#if defined(REGION_USA) || defined(REGION_JP)
    exitIndex=1;
#else
    exitIndex=1;{register struct State9CA091 **p asm("r6")=&state9CA091;asm("" : "=r"(zero) : "r"(p), "0"(0));}
#endif
    for (; exitIndex <= 3; exitIndex++) {
        {register u32 row asm("r0")=state9CA091->row*0x24;register u32 col asm("r1");row+=4;row=(u32)table+row;col=exitIndex*8;exit=(const struct Exit9CA091 *)(row+col);}
        difference = (*(s32 *)(player + PLAYER_FIELD(0x8C)) >> 11) - exit->x;
        if (difference < 0)
            difference = -difference;
        if (difference <= 1 && (*(s32 *)(player + PLAYER_FIELD(0x90)) >> 11) == exit->y) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_0800BB40();
            if (exitIndex == 1)
                state9CA091->row = exitIndex;
            else if (exitIndex == 2)
                state9CA091->row = 1;
#if defined(REGION_USA) || defined(REGION_JP)
            else state9CA091->row=0;
            {struct State9CA091 *p=state9CA091;p->destination=exit->destination;p->script=scripts9CA091[exit->destination];p->step=0;p->active=0;}
#else
            else {struct State9CA091 *p=state9CA091;u32 z=zero;p->row=z;}
            {register struct State9CA091 *p asm("r1")=state9CA091;p->destination=exit->destination;p->script=scripts9CA091[exit->destination];p->step=zero;p->active=zero;}
#endif
            return 1;
        }
    }
    }
#ifdef REGION_JP
    {s32 idx; offset=sub_080020F4(); player=players9CA091; offset*=PLAYER_SIZE; player+=PLAYER_FIELD(0x90); idx=offset+(u32)player;
#else
    {s32 idx=sub_080020F4(); u8 *p=players9CA091; u32 stride=PLAYER_SIZE; idx*=stride;p+=PLAYER_FIELD(0x90);
    idx+=(u32)p;
#endif
    if ((*(s32 *)idx >> 11) > 0x11) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        state9CA091->row = 2;
        state9CA091->destination = 1;
        state9CA091->script = scripts9CA091[1];
        state9CA091->step = 0;
        state9CA091->active = 0;
        return 1;
    }
    return 0;
    }
}
/* [UpdateMapZeroArea16Scene] First-call path sets current/previous position from selected table entry. */
s32 sub_08089EC4(u8 *table)
{
    struct State9EC491 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct Pos9EC491 { u32 x, y; };
    const u16 *position;
    u8 *player;
    s32 *coordinates;
    extern struct State9EC491 *state9EC491 asm("gUnk_03005CF4");
    extern u8 players9EC491[] asm("gUnk_03003CE0");
    extern u8 coords9EC491[] asm("gUnk_03003D6C");
    extern u32 scripts9EC491[] asm("gUnk_084F0AC0");
    extern void callback9EC491(void) asm("sub_0802E7AC");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId; register s32 offset JP_NOASM("r2");

    if (state9EC491->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {u32 delta=state9EC491->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        JP_PLACE_LOCAL_PLAYER(players9EC491, position, struct Pos9EC491)
#else
        {u8 *base; register u8 *px asm("r1");
#ifdef REGION_USA
        offset=sub_080020F4();base=players9EC491;offset*=PLAYER_SIZE;{register u8 *xf asm("r3");u8 *yf;xf=base+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=base+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=base;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct Pos9EC491 *)offset=*(struct Pos9EC491 *)xf;}}
#else
        offset=sub_080020F4();base=players9EC491;offset*=PLAYER_SIZE;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        offset+=(u32)base;player=(u8 *)offset;*(struct Pos9EC491 *)(player+PLAYER_FIELD(0x94))=*(struct Pos9EC491 *)(player+PLAYER_FIELD(0x8C));}
#endif
#endif
        sub_08009930(0, 0x10);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coords9EC491 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callback9EC491);
        sub_08015EF8();
        state9EC491->step = 1;
        state9EC491->active = 1;
        sub_08015C38();
    }
#ifdef REGION_JP
    {s32 idx; offset=sub_080020F4(); player=players9EC491; offset*=PLAYER_SIZE; player+=PLAYER_FIELD(0x90); idx=offset+(u32)player;
#else
    { s32 idx=sub_080020F4(); u8 *p=players9EC491; u32 stride=PLAYER_SIZE; idx*=stride;p+=PLAYER_FIELD(0x90);
    idx+=(u32)p;
#endif
    if ((*(s32 *)idx >> 11) > 0x25) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        state9EC491->row = 1;
        state9EC491->destination = 8;
        state9EC491->script = scripts9EC491[8];
        state9EC491->step = 0;
        state9EC491->active = 0;
        return 1;
    }
    return 0;
    }
}
/* [UpdateMapZeroArea8Scene] Initial placement/load0/8/readiness/camera; marks initialized and releases input
 * suppression. */
s32 sub_0808A008(u8 *input)
{
    struct StateA00891 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct PosA00891 { u32 x, y; };
    struct ExitA00891 { u16 x, y, destination, unused; };
    register u8 *table asm("r8")=input;
    const u16 *position;
    u8 *player;
    s32 *coordinates;
    register const struct ExitA00891 *exit asm(JP_ALT("r5","r4"));
    u32 exitIndex;
    s32 difference;
    u8 *laterBase; register u32 laterStride JP_NOASM("r4");
    extern struct StateA00891 *stateA00891 asm("gUnk_03005CF4");
    extern u8 playersA00891[] asm("gUnk_03003CE0");
    extern u8 coordsA00891[] asm("gUnk_03003D6C");
    extern u32 scriptsA00891[] asm("gUnk_084F0AC0");
    extern void callbackA00891(void) asm("sub_0802D73C");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    register s32 myId asm(JP_ALT("r4","r5")); register s32 offset JP_NOASM("r2");

    if (stateA00891->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {u32 delta=stateA00891->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        JP_PLACE_LOCAL_PLAYER(playersA00891, position, struct PosA00891)
#else
        {u8 *base; register u8 *px asm("r1");
#ifdef REGION_USA
        offset=sub_080020F4();base=playersA00891;{register u8 *xf asm("r3");register u8 *yf asm("r1");register u8 *b12 asm("ip")=base;offset*=PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct PosA00891 *)offset=*(struct PosA00891 *)xf;}}
#else
        offset=sub_080020F4();base=playersA00891;offset*=PLAYER_SIZE;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        {u8 *p;offset+=(u32)base;p=(u8 *)offset;*(struct PosA00891 *)(p+PLAYER_FIELD(0x94))=*(struct PosA00891 *)(p+PLAYER_FIELD(0x8C));}}
#endif
#endif
        sub_08009930(0, 8);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsA00891 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        stateA00891->step = 1;
        stateA00891->active = 1;
        sub_08015C38();
        if (sub_0800CB9C() == 0 && sub_08057AE8(0x1A) == 0)
            sub_08058688(0xDB);
        sub_08057328(0, (u32)callbackA00891);
        sub_08015EF8();
        sub_08015C38();
    } else {
    player = playersA00891 + sub_080020F4() * PLAYER_SIZE;
    for (exitIndex = 1; exitIndex <= 3; exitIndex++) {
        {register u32 row asm("r0")=stateA00891->row*0x24;register u32 col asm("r1");row+=4;row=(u32)table+row;col=exitIndex*8;exit=(const struct ExitA00891 *)(row+col);}
        difference = (*(s32 *)(player + PLAYER_FIELD(0x8C)) >> 11) - exit->x;
        if (difference < 0)
            difference = -difference;
        if (difference <= 1 && (*(s32 *)(player + PLAYER_FIELD(0x90)) >> 11) == exit->y) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_0800BB40();
            if (exit->destination == 7 && exitIndex != 2) {
                if (exitIndex == 3)
                    stateA00891->row = 1;
            } else {
                stateA00891->row = 0;
            }
            stateA00891->destination = exit->destination;
            stateA00891->script = scriptsA00891[exit->destination];
            stateA00891->step = 0;
            stateA00891->active = 0;
            return 1;
        }
    }
    }
#ifdef REGION_JP
    {register u32 idx asm("r1"); register u8 *p asm("r0"); idx=sub_080020F4(); laterBase=playersA00891; idx*=PLAYER_SIZE; p=laterBase+PLAYER_FIELD(0x8C); idx+=(u32)p;
#else
    {s32 idx=sub_080020F4(); u8 *p; laterBase=playersA00891;laterStride=PLAYER_SIZE;idx*=JP_VAL(laterStride, PLAYER_SIZE);p=laterBase+PLAYER_FIELD(0x8C);
    idx+=(u32)p;
#endif
    if ((*(s32 *)idx >> 11) > 0x1B) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        stateA00891->row = 3;
        stateA00891->destination = 1;
        stateA00891->script = scriptsA00891[1];
        stateA00891->step = 0;
        stateA00891->active = 0;
        return 1;
    }
#ifdef REGION_JP
    {register u32 idx asm("r1"); register u8 *p asm("r0"); idx=sub_080020F4(); idx*=PLAYER_SIZE; p=laterBase+PLAYER_FIELD(0x90); idx+=(u32)p;
#else
    {s32 idx=sub_080020F4(); u8 *p; idx*=JP_VAL(laterStride, PLAYER_SIZE);p=laterBase+PLAYER_FIELD(0x90);
    idx+=(u32)p;
#endif
    if ((*(s32 *)idx >> 11) > 0x24) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        stateA00891->row = 4;
        stateA00891->destination = 0;
        stateA00891->script = scriptsA00891[0];
        stateA00891->step = 0;
        stateA00891->active = 0;
        return 1;
    }
    return 0;
    }
    }
}
/* [UpdateMapZeroArea14Scene] Initialization waits transition idle, selects entry coordinates at
 * table+4+entry*0x24 and sets current/previous player positions. */
s32 sub_0808A294(u8 *table)
{
    struct StateA29491 { u8 p0[0x10]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; };
    struct PosA29491 { u32 x, y; };
    const u16 *position;
    u8 *player;
#ifdef REGION_JP
    register u8 *playerBase asm("r3");
    register u32 playerOffset asm("r1");
    register u8 *field asm("r2");
#else
    u8 *playerBase;
    register u32 playerOffset asm("r2");
    u8 *field;
#endif
    s32 *coordinates;
    extern struct StateA29491 *stateA29491 asm("gUnk_03005CF4");
    extern u8 playersA29491[] asm("gUnk_03003CE0");
    extern u8 coordsA29491[] asm("gUnk_03003D6C");
    extern void callbackA29491(void) asm("sub_0802D8C4");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId;

    if (stateA29491->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        position = (u16 *)(table + (stateA29491->row * 0x24 + 4));
        sub_0800CCDC();
        playerOffset = sub_080020F4();
        playerBase = playersA29491;
#ifdef REGION_USA
        {register u8 *xf asm("r3");register u8 *yf asm("r1");u8 *b12=playerBase;playerOffset *= PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)playerOffset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)playerOffset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);playerOffset+=(u32)dst;}*(struct PosA29491 *)playerOffset=*(struct PosA29491 *)xf;}
#else
        playerOffset *= PLAYER_SIZE;
        field = playerBase;
        field += PLAYER_FIELD(0x8C);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[0] << 8;
        field = playerBase;
        field += PLAYER_FIELD(0x90);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[1] << 8;
        player = (u8 *)(playerOffset + (u32)playerBase);
        *(struct PosA29491 *)(player + PLAYER_FIELD(0x94)) = *(struct PosA29491 *)(player + PLAYER_FIELD(0x8C));
#endif
        sub_08009930(0, 0xE);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsA29491 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callbackA29491);
        sub_08015EF8();
        sub_08015C38();
        stateA29491->step = 1;
        stateA29491->active = 1;
    } else if (sub_08088B6C(table, 1) != 0) {
        return 1;
    }
    return 0;
}
/* [UpdateMapZeroArea11Scene] Selects entry position, writes player current/previous coordinates and loads0/11. */
s32 sub_0808A380(u8 *table)
{
    struct StateA38091 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct PosA38091 { u32 x, y; };
    const u16 *position;
    u8 *player;
#ifdef REGION_JP
    register u8 *playerBase asm("r3");
    register u32 playerOffset asm("r1");
    register u8 *field asm("r2");
#else
    u8 *playerBase;
    register u32 playerOffset asm("r2");
    u8 *field;
#endif
    u8 *checkBase;
    u32 checkStride;
    u32 checkOffset;
    s32 *coordinates;
    extern struct StateA38091 *stateA38091 asm("gUnk_03005CF4");
    extern u8 playersA38091[] asm("gUnk_03003CE0");
    extern u8 coordsA38091[] asm("gUnk_03003D6C");
    extern u32 scriptsA38091[] asm("gUnk_084F0AC0");
    extern void callbackA38091(void) asm("sub_0802DE0C");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId;

    if (stateA38091->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        position = (u16 *)(table + (stateA38091->row * 0x24 + 4));
        sub_0800CCDC();
        playerOffset = sub_080020F4();
        playerBase = playersA38091;
#ifdef REGION_USA
        {register u8 *xf asm("r3");register u8 *yf asm("r1");u8 *b12=playerBase;playerOffset *= PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)playerOffset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)playerOffset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);playerOffset+=(u32)dst;}*(struct PosA38091 *)playerOffset=*(struct PosA38091 *)xf;}
#else
        playerOffset *= PLAYER_SIZE;
        field = playerBase;
        field += PLAYER_FIELD(0x8C);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[0] << 8;
        field = playerBase;
        field += PLAYER_FIELD(0x90);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[1] << 8;
        player = (u8 *)(playerOffset + (u32)playerBase);
        *(struct PosA38091 *)(player + PLAYER_FIELD(0x94)) = *(struct PosA38091 *)(player + PLAYER_FIELD(0x8C));
#endif
        sub_08009930(0, 0xB);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsA38091 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callbackA38091);
        sub_08015EF8();
        sub_08015C38();
        stateA38091->step = 1;
        stateA38091->active = 1;
    } else if (sub_08088B6C(table, 0) != 0) {
        return 1;
    }
    checkOffset = sub_080020F4();
    checkBase = playersA38091;
#ifdef REGION_JP
    checkOffset *= PLAYER_SIZE;
#else
    checkStride = PLAYER_SIZE;
    checkOffset *= checkStride;
#endif
    checkBase += PLAYER_FIELD(0x90);
    if ((*(s32 *)(checkOffset + (u32)checkBase) >> 11) > 0x25) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        stateA38091->row = 2;
        stateA38091->destination = 0xA;
        stateA38091->script = scriptsA38091[10];
        stateA38091->step = 0;
        stateA38091->active = 0;
        return 1;
    }
    return 0;
}
/* [UpdateMapZeroArea7Scene] Initial placement/load0/7/readiness/camera; sets flags and starts2D800, allowing
 * input/menu. */
s32 sub_0808A4D4(u8 *input)
{
    struct StateA4D491 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct PosA4D491 { u32 x, y; };
    struct ExitA4D491 { u16 x, y, destination, unused; };
    register u8 *table asm("r8")=input;
    const u16 *position;
    u8 *player;
    s32 *coordinates;
    register const struct ExitA4D491 *exit asm(JP_ALT("r5","r4"));
    u32 exitIndex;
    s32 difference;
    u8 *laterBase; register u32 laterStride JP_NOASM("r4");
    extern struct StateA4D491 *stateA4D491 asm("gUnk_03005CF4");
    extern u8 playersA4D491[] asm("gUnk_03003CE0");
    extern u8 coordsA4D491[] asm("gUnk_03003D6C");
    extern u32 scriptsA4D491[] asm("gUnk_084F0AC0");
    extern void callbackA4D491(void) asm("sub_0802D800");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    register s32 myId asm(JP_ALT("r4","r5")); register s32 offset JP_NOASM("r2");

    if (stateA4D491->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {u32 delta=stateA4D491->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        JP_PLACE_LOCAL_PLAYER(playersA4D491, position, struct PosA4D491)
#else
        {u8 *base; register u8 *px asm("r1");
#ifdef REGION_USA
        offset=sub_080020F4();base=playersA4D491;{register u8 *xf asm("r3");register u8 *yf asm("r1");register u8 *b12 asm("ip")=base;offset*=PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct PosA4D491 *)offset=*(struct PosA4D491 *)xf;}}
#else
        offset=sub_080020F4();base=playersA4D491;offset*=PLAYER_SIZE;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        {u8 *p;offset+=(u32)base;p=(u8 *)offset;*(struct PosA4D491 *)(p+PLAYER_FIELD(0x94))=*(struct PosA4D491 *)(p+PLAYER_FIELD(0x8C));}}
#endif
#endif
        sub_08009930(0, 7);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsA4D491 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        stateA4D491->step = 1;
        stateA4D491->active = 1;
        sub_08015C38();
        sub_08057328(0, (u32)callbackA4D491);
        sub_08015EF8();
    } else {
    player = playersA4D491 + sub_080020F4() * PLAYER_SIZE;
    for (exitIndex = 1; exitIndex <= 3; exitIndex++) {
        {register u32 row asm("r0")=stateA4D491->row*0x24;register u32 col asm("r1");row+=4;row=(u32)table+row;col=exitIndex*8;exit=(const struct ExitA4D491 *)(row+col);}
        difference = (*(s32 *)(player + PLAYER_FIELD(0x8C)) >> 11) - exit->x;
        if (difference < 0)
            difference = -difference;
        if (difference <= 1 && (*(s32 *)(player + PLAYER_FIELD(0x90)) >> 11) == exit->y) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_0800BB40();
            if (exit->destination == 7 && exitIndex != 2) {
                if (exitIndex == 3)
                    stateA4D491->row = 1;
            } else {
                stateA4D491->row = 0;
            }
            stateA4D491->destination = exit->destination;
            stateA4D491->script = scriptsA4D491[exit->destination];
            stateA4D491->step = 0;
            stateA4D491->active = 0;
            return 1;
        }
    }
    }
#ifdef REGION_JP
    {register u32 idx asm("r1"); register u8 *p asm("r0"); idx=sub_080020F4(); laterBase=playersA4D491; idx*=PLAYER_SIZE; p=laterBase+PLAYER_FIELD(0x8C); idx+=(u32)p;
#else
    {s32 idx=sub_080020F4(); u8 *p; laterBase=playersA4D491;laterStride=PLAYER_SIZE;idx*=JP_VAL(laterStride, PLAYER_SIZE);p=laterBase+PLAYER_FIELD(0x8C);
    idx+=(u32)p;
#endif
    if ((*(s32 *)idx >> 11) <= 1) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        stateA4D491->row = 4;
        stateA4D491->destination = 1;
        stateA4D491->script = scriptsA4D491[1];
        stateA4D491->step = 0;
        stateA4D491->active = 0;
        return 1;
    }
#ifdef REGION_JP
    {register u32 idx asm("r1"); register u8 *p asm("r0"); idx=sub_080020F4(); idx*=PLAYER_SIZE; p=laterBase+PLAYER_FIELD(0x90); idx+=(u32)p;
#else
    {s32 idx=sub_080020F4(); u8 *p; idx*=JP_VAL(laterStride, PLAYER_SIZE);p=laterBase+PLAYER_FIELD(0x90);
    idx+=(u32)p;
#endif
    if ((*(s32 *)idx >> 11) > 0x24) {
        sub_08015ED4();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        stateA4D491->row = 5;
        stateA4D491->destination = 0;
        stateA4D491->script = scriptsA4D491[0];
        stateA4D491->step = 0;
        stateA4D491->active = 0;
        return 1;
    }
    return 0;
    }
    }
}
/* [HandleKnightsGuildRoom] Machine ABI r0 is the room record/table pointer. When the scene halfword at +0x10
 * is zero, waits for sub_0801AAE0, selects input+4+u16(scene+0x36)*0x24, stores the unsigned entry coordinate
 * halfwords shifted left8 into local player words +0x8C/+0x90 and copies these to +0x94/+0x98. Initializes
 * display through sub_08009930, waits for sub_0800BA6C, calls sub_0800AD04 with position pointers and
 * sub_0800CCCC result, schedules the room NPC population callback and sets scene halfwords +0x10/+0x1C to1. */
s32 sub_0808A744(u8 *table)
{
    struct StateA74491 { u8 p0[0x10]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; };
    struct PosA74491 { u32 x, y; };
    const u16 *position;
    u8 *player;
#ifdef REGION_JP
    register u8 *playerBase asm("r3");
    register u32 playerOffset asm("r1");
    register u8 *field asm("r2");
#else
    u8 *playerBase;
    register u32 playerOffset asm("r2");
    u8 *field;
#endif
    s32 *coordinates;
    extern struct StateA74491 *stateA74491 asm("gUnk_03005CF4");
    extern u8 playersA74491[] asm("gUnk_03003CE0");
    extern u8 coordsA74491[] asm("gUnk_03003D6C");
    extern void callbackA74491(void) asm("sub_0802DAF0");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId;

    if (stateA74491->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        position = (u16 *)(table + (stateA74491->row * 0x24 + 4));
        sub_0800CCDC();
        playerOffset = sub_080020F4();
        playerBase = playersA74491;
#ifdef REGION_USA
        {register u8 *xf asm("r3");register u8 *yf asm("r1");u8 *b12=playerBase;playerOffset *= PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)playerOffset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)playerOffset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);playerOffset+=(u32)dst;}*(struct PosA74491 *)playerOffset=*(struct PosA74491 *)xf;}
#else
        playerOffset *= PLAYER_SIZE;
        field = playerBase;
        field += PLAYER_FIELD(0x8C);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[0] << 8;
        field = playerBase;
        field += PLAYER_FIELD(0x90);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[1] << 8;
        player = (u8 *)(playerOffset + (u32)playerBase);
        *(struct PosA74491 *)(player + PLAYER_FIELD(0x94)) = *(struct PosA74491 *)(player + PLAYER_FIELD(0x8C));
#endif
        sub_08009930(0, 0xA);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsA74491 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callbackA74491);
        sub_08015EF8();
        sub_08015C38();
        stateA74491->step = 1;
        stateA74491->active = 1;
    } else if (sub_08088B6C(table, 1) != 0) {
        return 1;
    }
    return 0;
}
/* [UpdateMapZeroArea9Scene] Places player from selected entry and loads0/9, waits map readiness and updates
 * camera. */
s32 sub_0808A830(u8 *table)
{
    struct StateA83091 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct PosA83091 { u32 x, y; };
    const u16 *position;
    u8 *player;
#ifdef REGION_JP
    register u8 *playerBase asm("r3");
    register u32 playerOffset asm("r1");
    register u8 *field asm("r2");
#else
    u8 *playerBase;
    register u32 playerOffset asm("r2");
    u8 *field;
#endif
    u8 *checkBase;
    u32 checkStride;
    u32 checkOffset;
    s32 *coordinates;
    extern struct StateA83091 *stateA83091 asm("gUnk_03005CF4");
    extern u8 playersA83091[] asm("gUnk_03003CE0");
    extern u8 coordsA83091[] asm("gUnk_03003D6C");
    extern u32 scriptsA83091[] asm("gUnk_084F0AC0");
    extern void callbackA83091(void) asm("sub_0802E110");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId;

    if (stateA83091->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        position = (u16 *)(table + (stateA83091->row * 0x24 + 4));
        sub_0800CCDC();
        playerOffset = sub_080020F4();
        playerBase = playersA83091;
#ifdef REGION_USA
        {register u8 *xf asm("r3");register u8 *yf asm("r1");u8 *b12=playerBase;playerOffset *= PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)playerOffset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)playerOffset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);playerOffset+=(u32)dst;}*(struct PosA83091 *)playerOffset=*(struct PosA83091 *)xf;}
#else
        playerOffset *= PLAYER_SIZE;
        field = playerBase;
        field += PLAYER_FIELD(0x8C);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[0] << 8;
        field = playerBase;
        field += PLAYER_FIELD(0x90);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[1] << 8;
        player = (u8 *)(playerOffset + (u32)playerBase);
        *(struct PosA83091 *)(player + PLAYER_FIELD(0x94)) = *(struct PosA83091 *)(player + PLAYER_FIELD(0x8C));
#endif
        sub_08009930(0, 9);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsA83091 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callbackA83091);
        sub_08015EF8();
        sub_08015C38();
        stateA83091->step = 1;
        stateA83091->active = 1;
    } else if (sub_08088B6C(table, 1) != 0) {
        return 1;
    }
    checkOffset = sub_080020F4();
    checkBase = playersA83091;
#ifdef REGION_JP
    checkOffset *= PLAYER_SIZE;
#else
    checkStride = PLAYER_SIZE;
    checkOffset *= checkStride;
#endif
    checkBase += PLAYER_FIELD(0x90);
    if ((*(s32 *)(checkOffset + (u32)checkBase) >> 11) > 0x25) {
        sub_08015EF8();
        sub_0801ABE8(3);
        sub_0800BB40();
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        sub_0800BB40();
        stateA83091->row = 2;
        stateA83091->destination = 0xD;
        stateA83091->script = scriptsA83091[13];
        stateA83091->step = 0;
        stateA83091->active = 0;
        return 1;
    }
    return 0;
}
/* [HandleKlantolTimesEditingRoom] Machine ABI r0 is the room record/table pointer. When the scene halfword at
 * +0x10 is zero, waits for sub_0801AAE0, selects input+4+u16(scene+0x36)*0x24, stores the unsigned entry
 * coordinate halfwords shifted left8 into local player words +0x8C/+0x90 and copies these to +0x94/+0x98.
 * Initializes display through sub_08009930, waits for sub_0800BA6C, calls sub_0800AD04 with position pointers
 * and sub_0800CCCC result, schedules the room NPC population callback and sets scene halfwords +0x10/+0x1C
 * to1. */
s32 sub_0808A984(u8 *table)
{
    struct StateA98491 { u8 p0[0x10]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; };
    struct PosA98491 { u32 x, y; };
    const u16 *position;
    u8 *player;
#ifdef REGION_JP
    register u8 *playerBase asm("r3");
    register u32 playerOffset asm("r1");
    register u8 *field asm("r2");
#else
    u8 *playerBase;
    register u32 playerOffset asm("r2");
    u8 *field;
#endif
    s32 *coordinates;
    extern struct StateA98491 *stateA98491 asm("gUnk_03005CF4");
    extern u8 playersA98491[] asm("gUnk_03003CE0");
    extern u8 coordsA98491[] asm("gUnk_03003D6C");
    extern void callbackA98491(void) asm("sub_0802E444");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId;

    if (stateA98491->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        position = (u16 *)(table + (stateA98491->row * 0x24 + 4));
        sub_0800CCDC();
        playerOffset = sub_080020F4();
        playerBase = playersA98491;
#ifdef REGION_USA
        {register u8 *xf asm("r3");register u8 *yf asm("r1");u8 *b12=playerBase;playerOffset *= PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)playerOffset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)playerOffset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);playerOffset+=(u32)dst;}*(struct PosA98491 *)playerOffset=*(struct PosA98491 *)xf;}
#else
        playerOffset *= PLAYER_SIZE;
        field = playerBase;
        field += PLAYER_FIELD(0x8C);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[0] << 8;
        field = playerBase;
        field += PLAYER_FIELD(0x90);
        field = (u8 *)(playerOffset + (u32)field);
        *(u32 *)field = (u32)position[1] << 8;
        player = (u8 *)(playerOffset + (u32)playerBase);
        *(struct PosA98491 *)(player + PLAYER_FIELD(0x94)) = *(struct PosA98491 *)(player + PLAYER_FIELD(0x8C));
#endif
        sub_08009930(0, 0xF);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsA98491 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callbackA98491);
        sub_08015EF8();
        sub_08015C38();
        stateA98491->step = 1;
        stateA98491->active = 1;
    } else if (sub_08088B6C(table, 1) != 0) {
        return 1;
    }
    return 0;
}
/* [UpdateMapZeroArea17Scene] Waits transition idle and positions local player using table entry. */
s32 sub_0808AA70(u8 *table)
{
    struct StateAA7091 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct PosAA7091 { u32 x, y; };
    struct ExitAA7091 { u16 x, y, destination, unused; };
    const u16 *position;
    u8 *player;
    s32 *coordinates;
    register const struct ExitAA7091 *exit asm(JP_ALT("r5","r4"));
    u32 exitIndex;
    s32 difference;
    register u32 zero asm("r8");
    extern struct StateAA7091 *stateAA7091 asm("gUnk_03005CF4");
    extern u8 playersAA7091[] asm("gUnk_03003CE0");
    extern u8 coordsAA7091[] asm("gUnk_03003D6C");
    extern u32 scriptsAA7091[] asm("gUnk_084F0AC0");
    extern void callbackAA7091(void) asm("sub_08059FBC");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    register s32 myId asm(JP_ALT("r4","r5")); register s32 offset JP_NOASM("r2");

    if (stateAA7091->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {register u32 delta asm("r0")=stateAA7091->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        JP_PLACE_LOCAL_PLAYER(playersAA7091, position, struct PosAA7091)
#else
        {u8 *base; register u8 *px asm("r1");
#ifdef REGION_USA
        offset=sub_080020F4();base=playersAA7091;{register u8 *xf asm("r3");register u8 *yf asm("r1");register u8 *b12 asm("ip")=base;offset*=PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct PosAA7091 *)offset=*(struct PosAA7091 *)xf;}}
#else
        offset=sub_080020F4();base=playersAA7091;offset*=PLAYER_SIZE;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        {u8 *p;offset+=(u32)base;p=(u8 *)offset;*(struct PosAA7091 *)(p+PLAYER_FIELD(0x94))=*(struct PosAA7091 *)(p+PLAYER_FIELD(0x8C));}}
#endif
#endif
        sub_08009930(0, 0x11);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsAA7091 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callbackAA7091);
        sub_08015EF8();
        stateAA7091->step = 1;
        stateAA7091->active = 1;
        return 0;
    }
    player = playersAA7091 + sub_080020F4() * PLAYER_SIZE;
    exitIndex=1;{register struct StateAA7091 **p asm("r6")=&stateAA7091;asm("" : "=r"(zero) : "r"(p), "0"(0));}
    for (; exitIndex <= 3; exitIndex++) {
        {register u32 row asm("r0")=stateAA7091->row*0x24;register u32 col asm("r1");row+=4;row=(u32)table+row;col=exitIndex*8;exit=(const struct ExitAA7091 *)(row+col);}
        difference = (*(s32 *)(player + PLAYER_FIELD(0x8C)) >> 11) - exit->x;
        if (difference < 0)
            difference = -difference;
        if (difference <= 1 && (*(s32 *)(player + PLAYER_FIELD(0x90)) >> 11) == exit->y) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_0800BB40();
            if (exitIndex == 1)
                stateAA7091->row = exitIndex;
            else {
                struct StateAA7091 *p=stateAA7091;
                u32 z=zero;
                p->row=z;
            }
            {register struct StateAA7091 *p asm("r1")=stateAA7091;
            p->destination=exit->destination;
            p->script=scriptsAA7091[exit->destination];
            p->step=zero;p->active=zero;}
            return 1;
        }
    }
    return 0;
}
/* [UpdateMapZeroArea18Scene] Initial entry positioning/load0/18/map readiness and camera update. */
s32 sub_0808AC08(u8 *input)
{
    struct StateAC0891 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct PosAC0891 { u32 x, y; };
    struct ExitAC0891 { u16 x, y, destination, unused; };
    register u8 *table asm(JP_ALT("r4","r5"))=input;
    register const u16 *position asm(JP_ALT("r5","r4"));
    u8 *player;
    s32 *coordinates;
    const struct ExitAC0891 *exit;
    u32 exitIndex;
    s32 difference;
    extern struct StateAC0891 *stateAC0891 asm("gUnk_03005CF4");
    extern u8 playersAC0891[] asm("gUnk_03003CE0");
    extern u8 coordsAC0891[] asm("gUnk_03003D6C");
    extern u32 scriptsAC0891[] asm("gUnk_084F0AC0");
    extern void callbackAC0891(void) asm("sub_08059FBC");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    s32 myId; register s32 offset JP_NOASM("r2");

    if (stateAC0891->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {register u32 delta asm("r0")=stateAC0891->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        JP_PLACE_LOCAL_PLAYER(playersAC0891, position, struct PosAC0891)
#else
        {u8 *base; register u8 *px asm("r1");
#ifdef REGION_USA
        offset=sub_080020F4();base=playersAC0891;{register u8 *xf asm("r3");register u8 *yf asm("r1");register u8 *b12 asm("ip")=base;offset*=PLAYER_SIZE;xf=b12+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=b12+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=b12;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct PosAC0891 *)offset=*(struct PosAC0891 *)xf;}}
#else
        offset=sub_080020F4();base=playersAC0891;offset*=PLAYER_SIZE;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        {u8 *p;offset+=(u32)base;p=(u8 *)offset;*(struct PosAC0891 *)(p+PLAYER_FIELD(0x94))=*(struct PosAC0891 *)(p+PLAYER_FIELD(0x8C));}}
#endif
#endif
        sub_08009930(0, 0x12);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsAC0891 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callbackAC0891);
        sub_08015EF8();
        sub_08015C38();
        stateAC0891->step = 1;
        stateAC0891->active = 1;
        return 0;
    }
    player = playersAC0891 + sub_080020F4() * PLAYER_SIZE;
    for (exitIndex = 1; exitIndex <= 3; exitIndex++) {
        {register u32 row asm("r0")=stateAC0891->row*0x24;u32 col;row+=4;row=(u32)table+row;col=exitIndex*8;exit=(const struct ExitAC0891 *)(row+col);}
        difference = (*(s32 *)(player + PLAYER_FIELD(0x8C)) >> 11) - exit->x;
        if (difference < 0)
            difference = -difference;
        if (difference <= 1 && (*(s32 *)(player + PLAYER_FIELD(0x90)) >> 11) == exit->y) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_0800BB40();
            stateAC0891->row = 1;
            stateAC0891->destination = exit->destination;
            stateAC0891->script = scriptsAC0891[exit->destination];
            stateAC0891->step = 0;
            stateAC0891->active = 0;
            return 1;
        }
    }
    return 0;
}
/* [UpdateMapZeroArea19Scene] Initial player entry/load0/19/readiness/camera; starts2E6E0 actor callback
 * and26C54 portal task, permits input/menu and marks initialized. */
s32 sub_0808AD90(u8 *input)
{
    struct StateAD9091 { u8 p0[2]; u16 destination; u8 p4[0xC]; u16 step; u8 p12[0xA]; u16 active; u8 p1E[0x18]; u16 row; u8 p38[0x6E4]; u32 script; };
    struct PosAD9091 { u32 x, y; };
    struct ExitAD9091 { u16 x, y, destination, unused; };
    JP_ALT(,register) u8 *table JP_ALT(,asm("r5"))=input;
    JP_ALT(,register) const u16 *position JP_ALT(,asm("r4"));
    u8 *player;
    s32 *coordinates;
    register const struct ExitAD9091 *exit asm(JP_ALT("r5","r4"));
    u32 exitIndex;
    u32 zero;
    s32 difference;
    extern struct StateAD9091 *stateAD9091 asm("gUnk_03005CF4");
    extern u8 playersAD9091[] asm("gUnk_03003CE0");
    extern u8 coordsAD9091[] asm("gUnk_03003D6C");
    extern u32 scriptsAD9091[] asm("gUnk_084F0AC0");
    extern void callbackAD9091(void) asm("sub_0802E6E0");
    extern s32 sub_08009930(u32, u32);
    extern s32 sub_0800AD04(s32 *, s32 *, s32);
    extern void eventAD9091(void) asm("sub_080444C0");
    extern void sub_08026C54(void);
    register s32 myId asm(JP_ALT("r4","r6")); register s32 offset JP_NOASM("r2"); s32 eventId, result;

    if (stateAD9091->step == 0) {
        while (sub_0801AAE0() == 0)
            sub_080003F0();
        myId = sub_080020F4();
        {register u32 delta asm("r0")=stateAD9091->row*0x24;delta+=4;position=(u16 *)(table+delta);}
        sub_0800CCDC();
#ifdef REGION_JP
        JP_PLACE_LOCAL_PLAYER(playersAD9091, position, struct PosAD9091)
#else
        {u8 *base; register u8 *px asm("r1");
#ifdef REGION_USA
        offset=sub_080020F4();base=playersAD9091;offset*=PLAYER_SIZE;{register u8 *xf asm("r3");u8 *yf;xf=base+PLAYER_FIELD(0x8C);xf=(u8 *)((u32)offset+(u32)xf);*(u32 *)xf=(u32)position[0]<<8;yf=base+PLAYER_FIELD(0x90);yf=(u8 *)((u32)offset+(u32)yf);*(u32 *)yf=(u32)position[1]<<8;{register u8 *dst asm("r0")=base;dst+=PLAYER_FIELD(0x94);offset+=(u32)dst;}*(struct PosAD9091 *)offset=*(struct PosAD9091 *)xf;}}
#else
        offset=sub_080020F4();base=playersAD9091;offset*=PLAYER_SIZE;px=base+PLAYER_FIELD(0x8C);px=(u8 *)((u32)offset+(u32)px);
        *(u32 *)px=(u32)position[0]<<8;
        px=base+PLAYER_FIELD(0x90);px=(u8 *)((u32)offset+(u32)px);*(u32 *)px=(u32)position[1]<<8;
        {u8 *p;offset+=(u32)base;p=(u8 *)offset;*(struct PosAD9091 *)(p+PLAYER_FIELD(0x94))=*(struct PosAD9091 *)(p+PLAYER_FIELD(0x8C));}}
#endif
#endif
        sub_08009930(0, 0x13);
        while (sub_0800BA6C() == 0)
            sub_080003F0();
        coordinates = (s32 *)(coordsAD9091 + myId * PLAYER_SIZE);
        sub_0800AD04(coordinates, coordinates + 1, sub_0800CCCC());
        sub_08057328(0, (u32)callbackAD9091);
        sub_08015EF8();
        sub_08015C38();
        sub_08026C54();
        stateAD9091->step = 1;
        stateAD9091->active = 1;
    } else {
    player = playersAD9091 + sub_080020F4() * PLAYER_SIZE;
    exitIndex=1;zero=0;
    do {
        {register u32 row asm("r0")=stateAD9091->row*0x24;register u32 col asm("r1");row+=4;row=(u32)table+row;col=exitIndex*8;exit=(const struct ExitAD9091 *)(row+col);}
        difference = (*(s32 *)(player + PLAYER_FIELD(0x8C)) >> 11) - exit->x;
        if (difference < 0)
            difference = -difference;
        if (difference <= 1 && (*(s32 *)(player + PLAYER_FIELD(0x90)) >> 11) == exit->y) {
            sub_08015ED4();
            sub_0801ABE8(3);
            sub_0800BB40();
            while (sub_0801AAE0() == 0)
                sub_080003F0();
            sub_08056EA4();
            sub_0800BB40();
            {struct StateAD9091 *p=stateAD9091;p->row=2;
            p->destination=exit->destination;p->script=scriptsAD9091[exit->destination];p->step=zero;p->active=zero;}
            return 1;
        }
    } while (++exitIndex <= 3);
    }
    if (sub_08056E90() != 0) {
        eventId = sub_08057328(0, (u32)eventAD9091);
        while ((result = sub_08057424(eventId)) != 0)
            sub_08057624(1);
        sub_08056FB8(0xD, 0);
        sub_08056E78();
#ifdef REGION_JP
        {struct StateAD9091 **r=&stateAD9091;struct StateAD9091 *q=*r;u32 one;u8 *base;one=1;q->row=one;
         {register u32 idx asm("r1");register u8 *p asm("r0");idx=sub_080020F4();base=playersAD9091;idx*=PLAYER_SIZE;p=base+PLAYER_FIELD(0x30);idx+=(u32)p;*(u32 *)idx &= ~2;}
         {register u32 idx asm("r1");idx=sub_080020F4();idx*=PLAYER_SIZE;idx+=(u32)base;*(u16 *)(idx+PLAYER_FIELD(0x20))=result;}
         {struct StateAD9091 *p=*r;*(u16 *)((u8 *)p+0x30)=one;*(u16 *)((u8 *)p+0x24)=one;}}
#else
        {struct StateAD9091 **st;struct StateAD9091 **r=&stateAD9091;struct StateAD9091 *p;
         u32 one;u8 *base;u32 stride;st=r;p=*r;one=1;p->row=one;
         {register s32 idx asm("r2")=sub_080020F4();u8 *p;base=playersAD9091;stride=PLAYER_SIZE;idx*=stride;p=base+PLAYER_FIELD(0x30);idx+=(u32)p;*(u32 *)idx &= ~2;}
         {s32 idx=sub_080020F4();idx*=stride;idx+=(u32)base;*(u16 *)(idx+PLAYER_FIELD(0x20))=result;}
         {struct StateAD9091 **r=st;struct StateAD9091 *p=*r;*(u16 *)((u8 *)p+0x30)=one;*(u16 *)((u8 *)p+0x24)=one;}}
#endif
        return 1;
    }
    return 0;
}
/* [SetLocalPlayerPositionFromUnsignedPixelPair] r0 points to two unsigned16 pixel coordinates. Selects local
 * player in0x14C-byte runtime array, shifts each input left8 and writes32-bit world positions+0x8C/+0x90, then
 * copies both words to+0x94/+0x98. No motion request, camera update, flags, collision, source/null checks or
 * return value. Inputs65535 remain positive0x00FFFF00 rather than signed16 coordinates. Complete original
 * configured body audited against ROM; copied verified-main ELF static equality, no local build or runtime
 * test. */
void sub_0808AFA4(const u16 *pos)
{
    struct PositionPairAFA4 { u32 x, y; };
#ifdef REGION_JP
    register u8 *base asm("r3");
    register u32 offset asm("r1");
    register u8 *field asm("r2");
#else
    u8 *base;
    register u32 offset asm("r2");
    u8 *field;
#endif
    u8 *state;
    offset = sub_080020F4();
    base = (u8 *)gUnk_03003CE0;
    offset *= PLAYER_SIZE;
#ifdef REGION_USA
    {
    register u8 *state asm("r3");
    state = base;
    state += PLAYER_FIELD(0x8C);
    state = (u8 *)(offset + (u32)state);
    *(u32 *)state = (u32)pos[0] << 8;
    field = base;
    field += PLAYER_FIELD(0x90);
    field = (u8 *)(offset + (u32)field);
    *(u32 *)field = (u32)pos[1] << 8;
    {
    register u8 *dst asm("r0") = base;
    dst += PLAYER_FIELD(0x94);
    offset += (u32)dst;
    }
    *(struct PositionPairAFA4 *)offset = *(struct PositionPairAFA4 *)state;
    }
#else
    field = base;
    field += PLAYER_FIELD(0x8C);
    field = (u8 *)(offset + (u32)field);
    *(u32 *)field = (u32)pos[0] << 8;
    field = base;
    field += PLAYER_FIELD(0x90);
    field = (u8 *)(offset + (u32)field);
    *(u32 *)field = (u32)pos[1] << 8;
    state = (u8 *)(offset + (u32)base);
    *(struct PositionPairAFA4 *)(state + PLAYER_FIELD(0x94)) = *(struct PositionPairAFA4 *)(state + PLAYER_FIELD(0x8C));
#endif
}
struct SprAF91 { u8 p0[0xC]; u8 *data; u8 p10[0xC]; u8 flags; u8 p1D[0x17]; };
struct RecAF91 { u16 type; u16 val; u32 time; u8 b8; u8 b9; u8 pad[6]; };
struct TypeAF91 { u16 a; u16 b; };
struct EntryAF91 { u8 pad[ENEMY_DATA_FIELD(0xD4)]; u16 obj; u16 pal; };
struct ObjAF91 { u32 gfx[22]; };
struct PlayerAF91 { u8 p0[PLAYER_FIELD(0x10)]; u16 h10; u8 p12[PLAYER_FIELD(0x64) - PLAYER_FIELD(0x12)]; u16 h64; u8 b66; u8 p67[PLAYER_SIZE - PLAYER_FIELD(0x67)]; };
struct StateAF91 { u8 p0[0x36]; u16 h36; u8 p38[8]; u32 w40; u8 p44[0x18]; struct RecAF91 rec; };

extern u16 heldAF91 asm("gUnk_03001308");
extern u16 trigAF91 asm("gUnk_03001324");
extern u16 keysAF91[] asm("gUnk_03001250");
extern struct StateAF91 *stateAF91 asm("gUnk_03005CF4");
extern struct PlayerAF91 playersAF91[] asm("gUnk_03003CE0");
extern u8 saveAF91[] asm("gUnk_03001F40");
extern u16 stagesAF91[] asm("gUnk_084EBD38");
extern struct ObjAF91 objectsAF91[] asm("gUnk_08479140");
extern struct EntryAF91 tableAAF91[] asm("gUnk_0847AC64");
extern struct EntryAF91 tableBAF91[] asm("gUnk_0848529C");
extern struct TypeAF91 recordTypesAF91[][3] asm("gUnk_084F0B10");
extern struct TypeAF91 recordVals0AF91[][3] asm("gUnk_084F0B12");
extern u16 timesAF91[] asm("gUnk_084F0C00");
extern u16 data084AA9E8AF91[] asm("gUnk_084AA9E8");
extern u16 data084AAB38AF91[] asm("gUnk_084AAB38");
extern u16 data084AAC88AF91[] asm("gUnk_084AAC88");
extern u16 data084AADD8AF91[] asm("gUnk_084AADD8");
extern u16 data084AAF28AF91[] asm("gUnk_084AAF28");
extern u16 data084AB078AF91[] asm("gUnk_084AB078");
extern u16 data084AB1C8AF91[] asm("gUnk_084AB1C8");
extern u16 data084AB318AF91[] asm("gUnk_084AB318");
extern u16 data084AB468AF91[] asm("gUnk_084AB468");
extern u16 data084AB5B8AF91[] asm("gUnk_084AB5B8");
extern void sub_0808AFE8_v(void) asm("sub_0808AFE8");

/* [RunTimedStageSelectionMenu] Runs a selection UI for up to ten sequentially eligible stage rows, each with
 * three 16-byte item records. Shows target and recorded time fields, per-row text and item icons; a separate
 * detail mode invokes item label 5FFBC and detail renderer 815F4. This NONMATCHING body is a reading aid; the
 * narrow UI role is independently corroborated by original call paths, not a claim of draft equivalence or an
 * exact in-game mode title. */
void sub_0808AFE8_v(void)
{
    extern u32 sub_08058878(u32, u32);
    extern u32 sub_08058900(u32);
    extern u32 sub_08058934(u32);
    extern u32 sub_08065158(void *, u32, u32, s32, s32);
    extern void sub_080009F8(u32, u32, u32);
    extern void sub_0801A3D0(u8 *, u16, s32);
    extern s32 sub_0801A664(s32, s32);
    extern void sub_0801AA8C(s32);
    extern void sub_0801AB50(s32);
    extern void sub_0805FB7C(s32, s32, u32, u8);
    extern void sub_0805FC80(s32, s32, void *, s32);
    extern void sub_0805FFBC(s32, s32, void *, u32);
    extern void sub_080815F4(void *);
    struct SprAF91 anim;
    u8 unk3C[0xC];
    struct RecAF91 records[10][3];
    struct SprAF91 icon;
    struct SprAF91 face;
    struct { u16 lo; u16 hi; } bg;
    u32 sel;
    u32 selectionStride;
    u32 max;
    u32 off10;
    void *sprite;
    s32 mode;
    s32 flag;
    u32 col;
    u16 *tbl;
    u32 a9;
    u8 aa;
    u32 i;
    u32 j;
    u32 x;
    u32 lx;
    struct RecAF91 *rec;
    struct EntryAF91 *e;
    u8 *text;
    struct TypeAF91 (*va)[3], (*vb)[3];

    keysAF91[0] = 0;
    keysAF91[1] = 0xFFFD;
    keysAF91[3] = 0;
    keysAF91[2] = 0;
    keysAF91[4] = 0;
    keysAF91[5] = 0;
    keysAF91[7] = 0;
    keysAF91[6] = 0;
    sub_0800B974(0x36, 0x1E);
    sub_0800B974(0x3C, 0x1F);
    sub_0800B650(0x35, 0x1D, 0x06000000, 0, 0xF);
    {
        struct StageSaveViewAF91 { u8 prefix[0x1FA]; u16 stage; };
        struct StageStateViewAF91 { u8 prefix[0x14A]; u16 stage; };
        ((struct StageSaveViewAF91 *)saveAF91)->stage = stagesAF91[((struct StageStateViewAF91 *)stateAF91)->stage];
    }
    sub_08065158(&anim, RES_ID(0x50067), 9, -1, 0);
    sprite = (void *)sub_080653CC();
    sub_080009F8(0x200, 0, 1);
    sub_080009C0(0x1D00, 0, 1);
    bg.lo = 0x5E0A;
    sub_08000AA8(2, (u16 *)&bg);
    bg.lo = 0x1D03;
    sub_08000AA8(3, (u16 *)&bg);
    {
        u32 zero, t;
        sel = 0;
        asm("" : "=r"(zero) : "0"(sel));
        t = sub_0800CE30();
        off10 = zero;
        if (t != 0)
            off10 = 10;
    }
    for (i = 0; i <= 9; i++) {
        for (j = 0; j <= 2; j++) {
            records[i][j].time = 0;
            /* The second halfword column starts two bytes into each four-byte table entry. */
            va = recordTypesAF91;
            vb = (struct TypeAF91 (*)[3])((u8 *)va + 2);
            if (sub_08058878(i, j) != 0) {
                records[i][j].type = 1;
                records[i][j].val = 0;
            } else {
                records[i][j].b8 = 0;
                records[i][j].b9 = 0;
                records[i][j].type = ((struct TypeAF91 *)((u8 *)va + ((off10 + i) * 12 + j * 4)))->a;
                records[i][j].val = vb[off10 + i][j].a;
            }
        }
    }
    col = 0;
    flag = 0;
    mode = 0;
    sub_080003F0();
    sub_080003F0();
    sub_0800CF90();
    sub_080003F0();
    sub_0801A664(0, 0x13);
    sub_080003F0();
    aa = (u8)sub_08001108(0x88);
    a9 = sub_0800115C((u32)sub_0808528C);
    sub_08000D8C();
    sub_0801AB50(6);
    while (sub_0801AAE0() == 0)
        sub_080003F0();
    for (;;) {
        if (mode == 0) {
            i = 0;
            lx = 0x30;
        list:
            if (i <= 9 && sub_080589D8(i) != 0) {
                sub_080659BC(&anim, lx, 0x10, 0, 0, 1);
                lx += 0x10;
                i++;
                goto list;
            }
            if (flag != 0) {
                sub_08065230(sprite, col * 24 + 0xA8, 0x72, 0xB, 0);
            } else {
                max = i - 1;
                sub_08065230(sprite, sel * 16 + 0x30, 0x10, 0xB, 0);
            }
        }
        if (mode == 1)
            heldAF91 &= 0xFF0F;
        if (heldAF91 & 0x20) {
            if (flag != 0) {
                if (col != 0) {
                    col--;
                    sub_0805865C(0xE);
                }
            } else if (sel != 0) {
                sel--;
                sub_0805865C(0xE);
            }
        } else if (heldAF91 & 0x10) {
            if (flag != 0) {
                if (col <= 1) {
                    col++;
                    sub_0805865C(0xE);
                }
            } else if (sel < max) {
                sel++;
                sub_0805865C(0xE);
            }
        } else if (heldAF91 & 0x80) {
            if (flag == 0) {
                flag = 1;
                sub_0805865C(0xE);
            }
        } else if (heldAF91 & 0x40) {
            if (flag != 0) {
                flag = 0;
                sub_0805865C(0xE);
            }
        } else if (trigAF91 & 4) {
            if (flag != 0) {
                switch (mode) {
                case 0:
                    mode = 1;
                    break;
                case 1:
                    mode = 0;
                    break;
                }
                sub_0801A664(0, 0x14);
                sub_0805865C(0x62);
            }
        } else if (trigAF91 == 1) {
            if (flag == 0) {
                if (mode == 0) {
                    sub_0805865C(0xF);
                    sub_0801AA8C(0x1E);
                    selectionStride = sel << 1;
                    goto done;
                }
            } else {
                if (mode == 0)
                    mode = 1;
                else
                    mode = 0;
                sub_0801A664(0, 0x14);
                sub_0805865C(0x62);
            }
        } else if (trigAF91 & 2) {
            if (mode == 0) {
                if (flag != 0) {
                    flag = 0;
                    sub_0805865C(0x10);
                }
            } else {
                mode = 0;
                sub_0801A664(0, 0x14);
                sub_0805865C(0x10);
            }
        }
        switch (mode) {
        case 0:
            j = 0;
            selectionStride = sel << 1;
            for (rec = (struct RecAF91 *)((u8 *)records + ((sel + selectionStride) << 4)), x = 0xA8; j <= 2; j++) {
                sub_0805FC80(x, 0x6E, rec, 0);
                rec++;
                x += 0x18;
            }
            sub_0805FB7C(2, 5, (u16)(*(u16 *)((u8 *)timesAF91 + selectionStride) / 3600), 0);
            sub_0805FB7C(5, 5, (u16)((u16)(*(u16 *)((u8 *)timesAF91 + selectionStride) % 3600) / 60), 0);

            sub_0805FB7C(8, 5, 0, 0);
            sub_0805FB7C(2, 8, sub_08058900(sel) / 3600, 0);
            sub_0805FB7C(5, 8, sub_08058900(sel) % 3600 / 60, 0);
            sub_0805FB7C(8, 8, sub_08058934(sel), 0);
            if (flag != 0) {
                struct RecAF91 *detailRow;
                detailRow = (struct RecAF91 *)((u8 *)records + ((sel + selectionStride) << 4));
                sub_0805FFBC(0xF, 0x12, &detailRow[col], 0x80000000);
            } else {
                text = (u8 *)sub_08007290((sel + 0x49F) | 0x140000) + TEXT_HEADER;
                sub_0801A3D0(text, 0xF - ((u32)sub_0801A638(text) >> JP_VAL(1, 0)), 0x12);
            }
            switch (sel) {
            case 0: tbl = data084AA9E8AF91; break;
            case 1: tbl = data084AAB38AF91; break;
            case 2: tbl = data084AAC88AF91; break;
            case 3: tbl = data084AADD8AF91; break;
            case 4: tbl = data084AAF28AF91; break;
            case 5: tbl = data084AB078AF91; break;
            case 6: tbl = data084AB1C8AF91; break;
            case 7: tbl = data084AB318AF91; break;
            case 8: tbl = data084AB468AF91; break;
            case 9: tbl = data084AB5B8AF91; break;
            }
            if (sub_0800CE30() != 0)
                e = &tableBAF91[*tbl & 0xFFF];
            else
                e = &tableAAF91[*tbl & 0xFFF];
            sub_08065158(&icon, objectsAF91[e->obj + 10].gfx[0], 4, -1, 0);
            icon.flags = 4;
            sub_08000AF0(0x14, icon.data + (e->pal << 5), 1);
            sub_08065230(&icon, 0x90, 0x38, 1, 0);
            sub_08065158(&face, objectsAF91[playersAF91[sub_080020F4()].h64].gfx[playersAF91[sub_080020F4()].h10], 0, -1, 0);
            sub_08065230(&face, 0x60, 0x68, 5, 0);
            sub_08000AF0(0x10, face.data + (playersAF91[sub_080020F4()].b66 << 5), 1);
            keysAF91[4] = 0;
            break;
        case 1: {
            struct RecAF91 *mode1Record;
            keysAF91[4] = 0x100;
            mode1Record = &records[sel][0];
            mode1Record += col;
            sub_0805FFBC(0xF, 0x12, mode1Record, 0x80000000);
            sub_080815F4(mode1Record);
            break;
        }
        }
        sub_080003F0();
    }
done:
    while (sub_0801AAE0() == 0) {
        for (j = 0, rec = (struct RecAF91 *)((u8 *)records + ((sel + selectionStride) << 4)), x = 0xA8; j <= 2; j++) {
            sub_0805FC80(x, 0x6E, rec, 0);
            rec++;
            x += 0x18;
        }
        sub_0805FB7C(2, 5, (u16)(*(u16 *)((u8 *)timesAF91 + selectionStride) / 3600), 0);
        sub_0805FB7C(5, 5, (u16)((u16)(*(u16 *)((u8 *)timesAF91 + selectionStride) % 3600) / 60), 0);

        sub_0805FB7C(8, 5, 0, 0);
        sub_0805FB7C(2, 8, sub_08058900(sel) / 3600, 0);
        sub_0805FB7C(5, 8, sub_08058900(sel) % 3600 / 60, 0);
        sub_0805FB7C(8, 8, sub_08058934(sel), 0);
        text = (u8 *)sub_08007290((sel + 0x49F) | 0x140000) + TEXT_HEADER;
        sub_0801A3D0(text, 0xF - ((u32)sub_0801A638(text) >> JP_VAL(1, 0)), 0x12);
        switch (sel) {
        case 0: tbl = data084AA9E8AF91; break;
        case 1: tbl = data084AAB38AF91; break;
        case 2: tbl = data084AAC88AF91; break;
        case 3: tbl = data084AADD8AF91; break;
        case 4: tbl = data084AAF28AF91; break;
        case 5: tbl = data084AB078AF91; break;
        case 6: tbl = data084AB1C8AF91; break;
        case 7: tbl = data084AB318AF91; break;
        case 8: tbl = data084AB468AF91; break;
        case 9: tbl = data084AB5B8AF91; break;
        }
        e = &tableAAF91[*tbl & 0xFFF];
        sub_08065158(&icon, objectsAF91[e->obj + 10].gfx[0], 4, -1, 0);
        icon.flags = 4;
        sub_08000AF0(0x14, icon.data + (e->pal << 5), 1);
        sub_08065230(&icon, 0x90, 0x38, 1, 0);
        sub_08065158(&face, objectsAF91[playersAF91[sub_080020F4()].h64].gfx[playersAF91[sub_080020F4()].h10], 0, -1, 0);
        sub_08065230(&face, 0x60, 0x68, 5, 0);
        sub_080003F0();
    }
    sub_08000E48();
    sub_0800115C(a9);
    sub_08001108(aa);
    keysAF91[0] = 0;
    keysAF91[1] = 0;
    keysAF91[3] = 0;
    keysAF91[2] = 0;
    keysAF91[4] = 0;
    keysAF91[5] = 0;
    keysAF91[7] = 0;
    keysAF91[6] = 0;
    sub_0801A664(0, 0x14);
    sub_0800CFA4();
    i = sub_080008C8() % 3;
    stateAF91->w40 = 1;
    stateAF91->h36 = (i << 8) | sel | 0x8000;
    {
        register u32 selectedRow091 asm("r0") = sel + selectionStride;
        
        stateAF91->rec = *(struct RecAF91 *)((u8 *)records + ((selectedRow091 + i) << 4));
    }
    sub_08000420(0x02688420);
    asm("" : : "g"(off10));
}
extern void B978SetTime(u32,u32) asm("sub_0805896C");
extern u8 *gStateB978 asm("gUnk_03005CF4");
extern s16 gUnk_084AA9E0, gUnk_084AAB30, gUnk_084AAC80, gUnk_084AADD0, gUnk_084AAF20, gUnk_084AB070, gUnk_084AB1C0, gUnk_084AB310, gUnk_084AB460, gUnk_084AB5B0;
extern u16 gTimeB978[] asm("gUnk_084F0C00");
extern u8 gUnk_084F0C28[], gUnk_0850CAA8[];
extern s32 B978PlayerTime[] asm("gUnk_03003D70");
extern void sub_0802F208(void);
/* [TaskRunTimedScriptedStageChallenge] No conventional argument handling. Uses low8 scene halfword+0x36 as
 * stage index0..9 for countdown table0x084F0C00 and one of ten scripts; out-of-range leaves script pointer
 * inherited/undefined. Preserved incoming r8 participates in early best-time comparison before later
 * fractional display computation; no zero ABI invented. Initializes title/UI/local-player callback,
 * executes56-byte script entries, waits script completion while drawing countdown minutes/seconds/hundredths
 * and decrementing remaining/incrementing elapsed only when scene halfword+0x5A is nonzero. */
void sub_0808B978(void) {
    s32 hours83, minutes83, hours91, minutes91;
    u8 sp4[0x34];
    volatile u32 sp38;
    volatile u32 sp3C;
    register s16 *var_r1_2 asm("r1");
    s16 *var_r9;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r1;
    s32 var_r1;
    register s32 var_r8 asm("r8");
    u16 temp_r1_2;
    s32 var_r6;
    u32 temp_r2;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    register u32 var_r1_3 asm("r1");
    register u32 temp_r5 asm("r5");
    register u32 temp_r5_2 asm("r5");
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 var_r7;
    u32 entry_r7;
    register u32 saved_reg_r8 asm("r8");
    s32 divisor;

    asm("" : "=r"(var_r9), "=r"(entry_r7), "=r"(saved_reg_r8));

    var_r7 = entry_r7;
#if defined(REGION_USA) || defined(REGION_JP)
    sub_08065158(&sp4, 0x50006, 0, -1, 0); /* single language */
#else
    switch (gUnk_03003470) {                        /* switch 1 */
    case 0:                                         /* switch 1 */
        var_r1 = 0x50006;
        goto block_6;
    case 1:                                         /* switch 1 */
        var_r1 = 0x50007;
        goto block_6;
    case 2:                                         /* switch 1 */
        var_r1 = 0x50008;
        goto block_6;
    case 3:                                         /* switch 1 */
        var_r1 = 0x50009;
block_6:
        sub_08065158(&sp4, var_r1, 0, -1, 0);
        break;
    case 4:                                         /* switch 1 */
        sub_08065158(&sp4, 0x5000A, 0, -1, 0);
        break;
    }
#endif
    sub_0800CF58();
    sub_08057934();
    sub_08028AAC(0, 0x79, 0x1BE, 0);
    sub_080290E4(0, 4);
    sub_08057328(0, &sub_0802F208);
    (*(u16 *)(gStateB978 + 0x5A)) = 0U;
    sub_080003F4(0x09999000);
    {
        u16 *times = gTimeB978;
        
        temp_r2 = 0xFF & (*(u16 *)(gStateB978 + 0x36));
        var_r6 = times[temp_r2];
    }
    
#if defined(REGION_USA) || defined(REGION_JP)
    { register u32 zero asm("r0") = 0; asm("" : "+r"(zero)); sp38 = zero; }
#else
    sp38 = 0;
#endif
    switch (temp_r2) {                              /* switch 2 */
    case 0:                                         /* switch 2 */
        var_r1_2 = &gUnk_084AA9E0;
        goto block_20;
    case 1:                                         /* switch 2 */
        {
            register s16 *selected asm("r2") = &gUnk_084AAB30;
            asm("" : "+r"(selected));
            var_r9 = selected;
        }
        break;
    case 2:                                         /* switch 2 */
        {
            s16 *selected = &gUnk_084AAC80;
            
            var_r9 = selected;
        }
        break;
    case 3:                                         /* switch 2 */
        var_r1_2 = &gUnk_084AADD0;
        goto block_20;
    case 4:                                         /* switch 2 */
        {
            register s16 *selected asm("r2") = &gUnk_084AAF20;
            asm("" : "+r"(selected));
            var_r9 = selected;
        }
        break;
    case 5:                                         /* switch 2 */
        {
            register s16 *selected asm("r0") = &gUnk_084AB070;
            asm("" : "+r"(selected));
            var_r9 = selected;
        }
        break;
    case 6:                                         /* switch 2 */
        var_r1_2 = &gUnk_084AB1C0;
        goto block_20;
    case 7:                                         /* switch 2 */
        {
            register s16 *selected asm("r2") = &gUnk_084AB310;
            asm("" : "+r"(selected));
            var_r9 = selected;
        }
        break;
    case 8:                                         /* switch 2 */
        {
            register s16 *selected asm("r0") = &gUnk_084AB460;
            asm("" : "+r"(selected));
            var_r9 = selected;
        }
        break;
    case 9:                                         /* switch 2 */
        var_r1_2 = &gUnk_084AB5B0;
block_20:
        
        var_r9 = var_r1_2;
        break;
    }
#ifdef REGION_JP
    goto scripts_test;
#else
scripts_test:
    {
        register s16 *script asm("r2") = var_r9;
        asm("" : "+r"(script));
        if (*script == 0) goto block_67;
    }
#endif
loop_23:
    sub_08057170();
    (*(u16 *)(gStateB978 + 0xA)) = 0U;
    sub_08058620(var_r9);
    goto scriptwait;
loop_42:
    {
        temp_r4 = 0xFF & (*(u16 *)(gStateB978 + 0x36));
        {
            u32 best;
            if ((s32)var_r6 < (s32)(gTimeB978[temp_r4] >> 1)) {
                var_r7 = 1;
                goto category_done_29;
            }
            if (sub_08058900(temp_r4) > (u32)var_r6) goto category_two_29;
            if (sub_08058900(temp_r4) != var_r6) goto category_zero_29;
            best = sub_08058934(temp_r4);
            var_r7 = 0;
            
            if (best <= (u32)saved_reg_r8) goto category_done_29;
category_two_29:
            var_r7 = 2;
            goto category_done_29;
category_zero_29:
            var_r7 = 0;
category_done_29: ;
        }
        if (sub_0800CC98() == 0) {
            temp_r0 = sub_0800CD8C();
            if (temp_r0 == 0) {
                if (sub_08000440(0x18A92) != 0) {
                    sub_08065230(&sp4, 0, 0x20, 0x22U, temp_r0);
                    sub_08065230(&sp4, 0, 0x28, 0x17U, temp_r0);
                }
                {
                register s32 numerator asm("r0") = var_r6;
                s32 denominator = 3600;
                s32 quotient;
                asm("" : "+r"(numerator), "+r"(denominator));
                quotient = numerator / denominator;
                
                temp_r5 = (u8)var_r7;
                sub_0805FB7C(1, 4, quotient, temp_r5);
                }
                {
                register s32 numerator asm("r0") = var_r6;
                s32 denominator = 3600;
                
                temp_r0_2 = numerator % denominator;
                }
                sub_0805FB7C(4, 4, temp_r0_2 / 60, temp_r5);
                sub_0805FB7C(7, 4, (s32) (0x64 * (temp_r0_2 % 60)) / 60, temp_r5);
            }
        }
        if ((*(u16 *)(gStateB978 + 0x5A)) != 0) {
            var_r6 -= 1;
            {
                register u32 elapsed asm("r2") = sp38;
                
                elapsed += 1;
                
                sp38 = elapsed;
            }
        }
        sub_08057624(1U);
        if ((s32) var_r6 <= 0) {
            var_r6 = 0;
            goto block_44;
        }
        if (JP_ALT(gUnk_03003CE0[sub_080020F4()].state, ({ s32 k = sub_080020F4(); ((struct Player *)(k * PLAYER_SIZE + (u8 *)gUnk_03003CE0))->state; })) == 0xB) {
            goto finish;
        } else {
            goto scriptwait;
        }
scriptwait:
        if (sub_08058420() == 0) goto loop_42;
    }
    {
block_44:
        {
            register s32 initial asm(JP_ALT("r0", "r1")) = 3600;
            asm("" : "+r"(initial));
            divisor = initial;
        }
        
        goto second_body;
loop_48:
        if (JP_ALT(gUnk_03003CE0[sub_080020F4()].state, ({ s32 k = sub_080020F4(); register u8 *bp asm("r2"); register s32 kk asm("r1") = k * PLAYER_SIZE; bp = (u8 *)gUnk_03003CE0; kk += (s32)bp; ((struct Player *)kk)->state; })) == 0xB) goto finish;
        if ((*(u16 *)(gStateB978 + 0xA)) != 1) goto block_64;
second_body:
        temp_r4_2 = 0xFF & (*(u16 *)(gStateB978 + 0x36));
        {
            u32 best;
            if ((s32)var_r6 < (s32)(gTimeB978[temp_r4_2] >> 1)) {
                var_r7 = 1;
                goto category_done_53;
            }
            if (sub_08058900(temp_r4_2) > (u32)var_r6) goto category_two_53;
            if (sub_08058900(temp_r4_2) != var_r6) goto category_zero_53;
            best = sub_08058934(temp_r4_2);
            var_r7 = 0;
            if (best <= (u32)saved_reg_r8) goto category_done_53;
category_two_53:
            var_r7 = 2;
            goto category_done_53;
category_zero_53:
            var_r7 = 0;
category_done_53: ;
        }
        if (sub_0800CC98() == 0) {
            temp_r0_3 = sub_0800CD8C();
            if (temp_r0_3 == 0) {
                if (sub_08000440(0x18A92) != 0) {
                    sub_08065230(&sp4, 0, 0x20, 0x22U, temp_r0_3);
                    sub_08065230(&sp4, 0, 0x28, 0x17U, temp_r0_3);
                }
                {
                s32 quotient = var_r6 / divisor;
                temp_r5_2 = (u8)var_r7;
                sub_0805FB7C(1, 4, quotient, temp_r5_2);
                }
                temp_r0_4 = (s32) var_r6 % divisor;
                sub_0805FB7C(4, 4, temp_r0_4 / 60, temp_r5_2);
                sub_0805FB7C(7, 4, (s32) (0x64 * (temp_r0_4 % 60)) / 60, temp_r5_2);
            }
        }
        if ((*(u16 *)(gStateB978 + 0x5A)) != 0) {
            var_r6 -= 1;
            {
                register u32 elapsed asm(JP_ALT("r1", "r0")) = sp38;
                elapsed += 1;
                
                sp38 = elapsed;
            }
        }
        sub_08057624(1U);
        if (var_r6 > 0) goto loop_48;
        goto block_64;
        {
block_64:
            if ((s32) var_r6 > 0) {
                sub_08057624(3U);
                {
                    register u32 step asm("r2") = 0x38;
                    
                    var_r9 = (s16 *)((u8 *)var_r9 + step);
                }
#ifdef REGION_JP
scripts_test:
                {
                    register s16 *script asm("r2") = var_r9;
                    asm("" : "+r"(script));
                    if (*script != 0) goto loop_23;
                }
#else
                {
                    register s16 *script asm("r1") = var_r9;
                    
                    if (*script != 0) goto loop_23;
                }
#endif
block_67:
                if ((s32) var_r6 > 0) {
                    sub_0805A4BC(&gUnk_0850CAA8);
                    {
                    s32 cutoff = 3600;
                    s32 hundred;
                    s32 remainder;
                    
                    remainder = (var_r6 % cutoff) % 60;
                    hundred = 100;
                    
                    var_r8 = (hundred * remainder) / 60;
                    
                    if (var_r6 == 1) {
                        register s32 three asm("r4") = 3;
                        
                        {
                            u32 random = sub_080008C8() % (u32)(three - var_r8);
                            temp_r1 = var_r8;
                            asm("" : "+r"(temp_r1));
                            temp_r1 -= random;
                        }
                        
                        var_r8 = temp_r1;
                        var_r1_3 = hundred - temp_r1;
                    } else {
                        register s32 previous asm("r4") = ((s32) (hundred * ((s32) ((s32) (var_r6 - 1) % cutoff) % 60)) / 60);
                        asm("" : "+r"(previous));
                        {
                            register s32 current asm("r2") = var_r8;
                            asm("" : "+r"(current));
                            temp_r4_3 = current - previous;
                        }
                        if (temp_r4_3 <= 0x63U) {
                            var_r8 = var_r8 + (sub_080008C8() % temp_r4_3);
                        } else {
                            register s32 full asm("r0") = 100;
                            
                            var_r8 = full;
                        }
                        {
                            s32 full = 100;
                            s32 current = var_r8;
                            asm("" : "+r"(full), "+r"(current));
                            var_r1_3 = full - current;
                        }
                    }
                    }
                    
                    sp3C = var_r1_3;
                    (*(u16 *)(gStateB978 + 0x58)) = 1;
                } else {
                    goto block_75;
                }
                goto block_76;
            }
block_75:
            var_r6 = 0;
            var_r8 = 0;
            (*(u16 *)(gStateB978 + 0x58)) = 2;
            sub_080169C8();
block_76:
            
            hours83 = var_r6 / 3600;
            
            {
                u32 shifted = var_r7 << 24;
                
                temp_r5_3 = shifted >> 24;
                
            }
            minutes83 = (var_r6 % 3600) / 60;
goto test_83;
loop_83:
{
                if (sub_0800CC98() == 0) {
                    temp_r0_6 = sub_0800CD8C();
                    if (temp_r0_6 == 0) {
                        if (sub_08000440(0x18A92) != 0) {
                            sub_08065230(&sp4, 0, 0x20, 0x22U, temp_r0_6);
                            sub_08065230(&sp4, 0, 0x28, 0x17U, temp_r0_6);
                        }
                        sub_0805FB7C(1, 4, hours83, temp_r5_3);
                        sub_0805FB7C(4, 4, minutes83, temp_r5_3);
                        sub_0805FB7C(7, 4, var_r8, temp_r5_3);
                    }
                }
                sub_08057624(1U);
                test_83:
{
    u32 offset = sub_080020F4() * PLAYER_SIZE;
    register s32 *base asm("r2");
    
    base = B978PlayerTime;
    
    offset += (u32)base;
    if (*(s32 *)offset > 0x1C1FF) goto loop_83;
}
            }
            sub_080257D4(&gUnk_084F0C28, 0);
            sub_08056E24();
            hours91 = var_r6 / 3600;
            asm("" : "+r"(var_r7));
            {
                u32 shifted = var_r7 << 24;
                
                temp_r5_4 = shifted >> 24;
                
            }
            minutes91 = (var_r6 % 3600) / 60;
goto test_91;
loop_91:
{
                if (sub_0800CC98() == 0) {
                    temp_r0_7 = sub_0800CD8C();
                    if (temp_r0_7 == 0) {
                        if (sub_08000440(0x18A92) != 0) {
                            sub_08065230(&sp4, 0, 0x20, 0x22U, temp_r0_7);
                            sub_08065230(&sp4, 0, 0x28, 0x17U, temp_r0_7);
                        }
                        sub_0805FB7C(1, 4, hours91, temp_r5_4);
                        sub_0805FB7C(4, 4, minutes91, temp_r5_4);
                        sub_0805FB7C(7, 4, var_r8, temp_r5_4);
                    }
                }
                sub_08057624(1U);
                test_91:
if (sub_08056E90() == 0) goto loop_91;
            }
            if ((s32) var_r6 > 0) {
                u32 previous, elapsed;
                temp_r4_4 = 0xFF & (*(u16 *)(gStateB978 + 0x36));
                previous = sub_08058900(temp_r4_4);
                elapsed = sp38;
                if (previous > elapsed) {
                    B978SetTime(temp_r4_4, elapsed);
                    {
                        u32 index = temp_r4_4;
                        asm("" : "+r"(index));
                        sub_080589A0(index, sp3C);
                    }
                } else {
                    u32 old;
                    register u32 elapsed asm("r2");
                    old = sub_08058900(temp_r4_4);
                    elapsed = sp38;
                    
                    if ((old == elapsed) && (sub_08058934(temp_r4_4) > sp3C)) {
                    {
                        u32 index = temp_r4_4;
                        asm("" : "+r"(index));
                        B978SetTime(index, sp38);
                    }
                    {
                        u32 index = temp_r4_4;
                        asm("" : "+r"(index));
                        sub_080589A0(index, sp3C);
                    }
                }
                }
                sub_08058A18(temp_r4_4 + 1);
                if (temp_r4_4 <= 9U) {
                    {
                        register u32 flags asm("r1") = *(u16 *)(gStateB978 + 0x36);
                        register u32 masked asm("r0");
                        register u32 upper asm("r4");
                        
                        masked = 0x7FFF & flags;
                        
                        upper = masked >> 8;
                        
                        sub_080588C0(0xFF & flags, upper);
                    }
                }
            }
        }
    }
finish:
    {
        u8 *finished = gStateB978;
        (*(u32 *)(finished + 0x40)) = 0;
        (*(u16 *)(finished + 0x36)) = 1U;
    }
    sub_0801A664(0, 0x14);
}













extern u16 gFlagC020 asm("gUnk_03001324");
extern u32 sub_08058260(void);
void sub_0808C020_v(void) asm("sub_0808C020");

extern void C020Launch(s32,s32,s32,s32,void (*)(void),u32) asm("sub_08057DD0");
static inline __attribute__((always_inline)) void C020Forward(s32 a,s32 b,s32 c,s32 d,void (*e)(void),u32 f) { C020Launch(a,b,c,d,e,f); }
/* [RunAreaEntryInputPrompt] No input arguments or meaningful return. Selects local player and text0x1403D1,
 * repeatedly draws text+2 at(9,18). Reads entire input halfword0x03001324: any nonzero input requests movement
 * to(current pixel x,364), waits while movement pending and scene flags-halfword+4 bit4 remains0, then ORs
 * player flags0x403 and returns. With zero input, unsigned comparison pixelY<=329 re-registers this callback
 * through area-entry task at(120,330), extent(240,80), argument0, and returns; otherwise waits1tick and
 * repeats. Negative pixelY fails unsigned bound. No input mask/debounce; movement wait can end because scene
 * flag set, not proven arrival. */
void sub_0808C020_v(void)
{
    s32 text;
    struct Player *player;
    u16 flag;
    player = &gUnk_03003CE0[sub_080020F4()];
    text = sub_08007290(0x1403D1);
    goto test;
loop:
    if (sub_08058260() <= 0x149U) {
        C020Forward(0x78, 0x14A, 0xF0, 0x50, sub_0808C020_v, flag);
        return;
    }
    sub_08057624(1);
test:
    sub_0801A3D0(text + TEXT_HEADER, 9, 0x12);
    flag = gFlagC020;
    if (flag == 0) goto loop;
    sub_08015C5C(sub_08058240(), 0x16C);
    while (sub_08015F20() != 0 && sub_08056E90() == 0) {
        sub_08057624(1);
    }
    player->flags |= 0x403;
}
struct C0Anim { s32 res; s32 f4; s32 f8; u8 pad[0x10]; u8 id; u8 pad2[0x17]; };
struct C0Item {u16 unk0;u8 unk2;u8 unk3;};
struct C0Player {u8 p0[PLAYER_FIELD(0x10)];u16 unk10;u8 p12[PLAYER_FIELD(0x1C) - PLAYER_FIELD(0x12)];s16 unk1C;u8 p1e[PLAYER_FIELD(0x20) - PLAYER_FIELD(0x1E)];u16 state;u8 p22[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x22)];u32 flags;u8 p34[PLAYER_FIELD(0x64) - PLAYER_FIELD(0x34)];u16 unk64;u8 p66[PLAYER_FIELD(0x68) - PLAYER_FIELD(0x66)];u8 unk68;u8 p69[PLAYER_FIELD(0x8C) - PLAYER_FIELD(0x69)];s32 unk8C;s32 unk90;u8 p94[PLAYER_FIELD(0x148) - PLAYER_FIELD(0x94)];struct C0Item *unk148;};

extern struct C0Player gPlayersC0[] asm("gUnk_03003CE0");
extern u16 gKeysC0[] asm("gUnk_03001250");
extern u16 gFlagC0 asm("gUnk_03001324");
extern u16 gHeldC0 asm("gUnk_03001308");
extern u8 *gStateC0 asm("gUnk_03005CF4");
extern u8 gPortraitC0[] asm("gUnk_08479140");
extern u8 gCoordsC0[] asm("gUnk_084F0C30");
extern u8 gCoordsThirdC0[] asm("gUnk_084F0C34");
struct C0Slot { struct C0Item *item; u8 pad[PLAYER_SIZE - 4]; };
extern struct C0Slot gSlotsC0[] asm("gUnk_03003E28");
/* Seat coordinates: [category][seat in category][x, y, z]. */
extern u16 gSeatPosC0[][3][3] asm("gUnk_084F0C30");
extern s32 C0Draw(u32, u32, u32, u32, u32, void *, s32, s32) asm("sub_08007870");
extern u8 C0Vc(u32) asm("sub_08001108");
#define C0_CENTER_TEXT(id) do { temp_r4_15 = sub_08007290(id) + TEXT_HEADER; sub_0801A3D0(temp_r4_15, (u16)(0xF - ((u32)sub_0801A638(temp_r4_15) >> JP_VAL(1, 0))), 0x12); } while (0)
#ifdef REGION_JP
#define C0_SLOT(i) (gPlayersC0[i].unk148)
#else
#define C0_SLOT(i) (slotsC0[i].item)
#endif
/* Clear the per-category counters, then draw every free portrait at its seat. */
#define C0_DRAW_ALL() \
    for (loopCounterC0 = 0; loopCounterC0 < 5; loopCounterC0++) \
        sp150[loopCounterC0] = 0; \
    for (loopCounterC0 = 0; loopCounterC0 < sub_08002164(); loopCounterC0++) { \
        struct C0Item *it = C0_SLOT(loopCounterC0); \
        u32 kind = it->unk0 >> 4; \
        if (kind == 0) { \
            u32 cat = it->unk3 >> 4; \
            C0Draw(gSeatPosC0[cat][sp150[cat]][0], gSeatPosC0[cat][sp150[cat]][1], gSeatPosC0[cat][sp150[cat]][2], 0, kind, \
                   &portraitsC0[loopCounterC0].id, portraitsC0[loopCounterC0].f8, portraitsC0[loopCounterC0].res); \
            sp150[C0_SLOT(loopCounterC0)->unk3 >> 4]++; \
        } \
    }
extern void sub_0808C0C4_v(void) asm("sub_0808C0C4");
/* [TaskBattleTeamSetup] Original text operand 0x1401F6 resolves through matched 6EE0/7290 language 0 pointer
 * table 0x0838AFF0 to ROM 0x0837E84A. Static rendering with ROM font 0 reads Please choose a team. Same
 * operand appears at line 522. EU ROM SHA1 aa1288be9257337abdfe3034898cf6c7aa778fbc. No runtime UI trace. */
void sub_0808C0C4_v(void) {
    u16 sp10[2];
    u16 sp14[2];
    u8 sp18[0x34];
    u8 sp4C[0x34];
    struct C0Anim portraitsC0[4];
    u16 sp150[6];

    /* Persistent menu words occupy original stack offsets 0x15C..0x16C. */
    u32 sp15C;
    u32 sp160;
    u32 sp164;
    u32 sp168;
    u32 loopCounterC0;
    u32 bgMaskC0;
    u16 *bgHalfC0;
    u32 bgValueC0;
    u32 portraitLookupC0;
    u32 portraitRowC0;
    u32 countTripletC0;
    u8 *portraitBaseC0;
    u8 *portraitTableC0;
    struct C0Player *playerTableC0;
    u16 *countsC0;
    u8 *temp_r4;
#ifndef REGION_JP
    struct C0Slot *slotsC0;
#endif
    u8 *playerBaseC0;
    s32 temp_r1_4;
    s32 temp_r1_5;
    s32 temp_r2;
    s32 temp_r4_14;
    register s32 temp_r6 asm("r6");
    s32 var_r9;
    struct C0Player *temp_r0;
    u16 *temp_r0_3;
    u16 *temp_r1_3;
    u16 temp_r0_4;
    u16 selectedValueC0;
    /* These values expire before the selected player fields are loaded. */
    /* sizeof(struct C0Player), set once per menu pass and hoisted. */
    u32 playerStrideC0;
    register u16 temp_r0_7 asm("r1");
    register u32 confirmFlagsC0 asm("r0");
    u16 temp_r2_2;
    /* Keep raw bits for halfword arithmetic and derive both comparison views. */
    u32 downShiftedC0;
    s32 downResultC0;
    u16 temp_r3;
    u16 temp_r4_9;
    u32 temp_r1_2;
    u32 temp_r3_2;
    u32 temp_r4_11;
    u32 temp_r4_3;
    u32 var_r5_2;
    register u8 *temp_r4_10 asm("r4");
    u8 *temp_r4_15;
    struct C0Item **temp_r0_2;
    struct C0Item *temp_r1;
    struct C0Item *temp_r1_7;
    /* Shared by the title text and the selected player: callee-saved r4. */
    struct C0Player *selPlayerC0;

#ifndef REGION_JP
    slotsC0 = gSlotsC0;
#endif
    gKeysC0[0x2 / 2] = 0;
    gKeysC0[0x0 / 2] = 0;
    gKeysC0[0x6 / 2] = 0;
    gKeysC0[0x4 / 2] = 0;
    gKeysC0[0xA / 2] = 0;
    gKeysC0[0x8 / 2] = 0;
    gKeysC0[0xE / 2] = 0;
    gKeysC0[0xC / 2] = 0;
    sub_0800B974(0x38U, 0x1EU);
    sub_0800B650(0x35, 0x1F, 0x06000000, 0U, 0xF);
    sub_08065158(&sp18, RES_ID(0x50067), 9, -1, 0);
    sub_080653CC();
    sub_080009F8(0x200, 0, 1);
    sub_080009C0(0x1D00, 0, 1);
    /* The BG API consumes the low half of this preserved word. */
    bgMaskC0 = 0xFFFF0000;
    bgValueC0 = sp15C;
    bgValueC0 &= bgMaskC0;
    bgMaskC0 = 0x1E0A;
    bgValueC0 |= bgMaskC0;
    sp15C = bgValueC0;
    bgHalfC0 = (u16 *)&sp15C;
    sub_08000AA8(2U, bgHalfC0);
    bgValueC0 = 0x1F03;
    *(u16 *)&sp15C = bgValueC0;
    sub_08000AA8(3U, bgHalfC0);
    for (loopCounterC0 = 0; loopCounterC0 < sub_08002164(); loopCounterC0++) {
        portraitBaseC0 = ((u8 *)portraitsC0);
#if defined(REGION_USA) || defined(REGION_JP)
        temp_r4 = portraitBaseC0 + (0x34 * loopCounterC0);
#endif
        portraitTableC0 = gPortraitC0;
        playerTableC0 = gPlayersC0;
#if !defined(REGION_USA) && !defined(REGION_JP)
        temp_r4 = portraitBaseC0 + (0x34 * loopCounterC0);
#endif
        temp_r0 = (struct C0Player *)(loopCounterC0 * PLAYER_SIZE + (u32)playerTableC0);
        portraitLookupC0 = temp_r0->unk10 * 4;
        portraitRowC0 = temp_r0->unk64 * 0x58;
        portraitLookupC0 += portraitRowC0;
        portraitLookupC0 += (u32)portraitTableC0;
        portraitLookupC0 = *(u32 *)portraitLookupC0;
        sub_08065158(temp_r4, portraitLookupC0, 0, -1, 0);
        temp_r4[0x1C] = (s8) loopCounterC0;
    }
#if defined(REGION_USA) || defined(REGION_JP)
    sub_08065158(&sp4C, 0x50002, 0, -1, 0);
#else
    switch (gUnk_03003470) {
    case 0:
        sub_08065158(&sp4C, 0x50002, 0, 0x80000000, 0);
        break;
    case 1:
        sub_08065158(&sp4C, 0x5015B, 0, 0x80000000, 0);
        break;
    case 2:
        sub_08065158(&sp4C, 0x5015C, 0, 0x80000000, 0);
        break;
    case 3:
        sub_08065158(&sp4C, 0x5015D, 0, 0x80000000, 0);
        break;
block_10:
        sub_0805865C(0x10);
        goto loop_15;
    case 4:
        sub_08065158(&sp4C, 0x5015E, 0, 0x80000000, 0);
        break;
    }
#endif
    sp160 = 0;
    sub_080003F0();
    sub_080003F0();
    sub_0800CF90();
    sub_080003F0();
    sub_0801A664(0, 0x13);
    sub_080003F0();
    sub_0801AB50(6);
    gPlayersC0[sub_080020F4()].unk1C = (u16) sp160;
    sp168 = C0Vc(0x88);
    sp164 = sub_0800115C((u32) sub_0808528C);
    sub_08000D8C();
    goto loop_14CheckC0;
loop_14:
    sub_080003F0();
loop_14CheckC0:
    if (sub_0801AAE0() == 0)
        goto loop_14;
loop_15:
    {
        gPlayersC0[sub_080020F4()].unk90 = 0;
        gPlayersC0[sub_080020F4()].unk8C = 0;
        gFlagC0 = 0;
    }
    /* Main menu loop: invariants (player table, stride) are hoisted out of it. */
    for (;;) {
        playerStrideC0 = PLAYER_SIZE;
        selPlayerC0 = (struct C0Player *)(sub_08007290(0x1401F6) + TEXT_HEADER);
        sub_0801A3D0((u8 *)selPlayerC0, (u16) (0xF - ((u32) sub_0801A638((u8 *)selPlayerC0) >> JP_VAL(1, 0))), 0x12);
        for (loopCounterC0 = 0; loopCounterC0 < 5; loopCounterC0++)
            sp150[loopCounterC0] = 0;
        /* FAKE: one empty loop level (inside the menu loop) gives this draw the ROM register weights. */
        do {
        loopCounterC0 = 0;
        var_r9 = 0;
        goto loop_24CheckC0;
loop_24BodyC0:
        playerBaseC0 = (u8 *)gPlayersC0;
        {
            u8 *b148 = playerBaseC0 + PLAYER_FIELD(0x148);
            temp_r0_2 = (struct C0Item **)(b148 + var_r9);
        }
        temp_r1 = *temp_r0_2;
        temp_r4_3 = (u16) temp_r1->unk0 >> 4;
        if (temp_r4_3 == 0) {
            countsC0 = sp150;
            temp_r1_2 = (u8) temp_r1->unk3 >> 4;
            {
                u16 *q = &countsC0[temp_r1_2];
                countTripletC0 = *q * 3;
            }
            temp_r2 = ((temp_r1_2 * 9) + countTripletC0) * 2;
            sub_08007870(*(u16 *)(gCoordsC0 + temp_r2), *(u16 *)(gCoordsC0 + temp_r2 + 2), *(u16 *)(gCoordsThirdC0 + temp_r2), 0, temp_r4_3, &portraitsC0[loopCounterC0].id, portraitsC0[loopCounterC0].f8, portraitsC0[loopCounterC0].res);
            if (sub_080020F4() == loopCounterC0) {
                temp_r1_3 = &countsC0[((struct C0Player *)(playerBaseC0 + var_r9))->unk1C];
                *temp_r1_3 += 1;
            } else {
                /* FAKE: weights the item pointer above the running offset. */
                do { temp_r0_3 = &countsC0[(u8) (*temp_r0_2)->unk3 >> 4]; } while (0);
                *temp_r0_3 += 1;
            }
        }
        var_r9 += PLAYER_SIZE;
        loopCounterC0 += 1;
loop_24CheckC0:
        if (loopCounterC0 < sub_08002164())
            goto loop_24BodyC0;
        } while (0);
        temp_r6 = sub_080020F4();
        if (0x20 & gHeldC0) {
            {
                u32 playerBaseAddrC0 = (u32)gPlayersC0;
                selPlayerC0 = (struct C0Player *)(temp_r6 * JP_ALT(playerStrideC0, PLAYER_SIZE) + playerBaseAddrC0);
            }
            selectedValueC0 = (u16)selPlayerC0->unk1C;
            temp_r1_4 = (s16) selPlayerC0->unk1C;
            if ((temp_r1_4 != 1) && (temp_r1_4 != 3)) {

            } else {
                selPlayerC0->unk1C = (u16) (selectedValueC0 - 1);
                goto block_47;
            }
            goto block_81;
        }
        if (0x10 & gHeldC0) {
            {
                u32 playerBaseAddrC0 = (u32)gPlayersC0;
                selPlayerC0 = (struct C0Player *)(temp_r6 * JP_ALT(playerStrideC0, PLAYER_SIZE) + playerBaseAddrC0);
            }
            selectedValueC0 = (u16)selPlayerC0->unk1C;
            temp_r1_5 = (s16) selPlayerC0->unk1C;
            if ((temp_r1_5 != 0) && (temp_r1_5 != 2)) {

            } else {
                selPlayerC0->unk1C = (u16) (selectedValueC0 + 1);
                goto block_47;
            }
            goto block_81;
        }
        temp_r3 = 0x40 & gHeldC0;
        if (temp_r3 != 0) {
            {
                u32 playerBaseAddrC0 = (u32)gPlayersC0;
                selPlayerC0 = (struct C0Player *)(temp_r6 * JP_ALT(playerStrideC0, PLAYER_SIZE) + playerBaseAddrC0);
            }
            temp_r0_4 = selPlayerC0->unk1C;
            if ((u32) temp_r0_4 <= 1U) {
                selPlayerC0->unk1C = 4U;
                goto block_47;
            }
            temp_r1_4 = temp_r0_4 - 2;
            if ((u16) temp_r1_4 > 1U) {

            } else {
                selPlayerC0->unk1C = temp_r1_4;
                goto block_47;
            }
            goto block_81;
        }
        if (0x80 & gHeldC0) {
            {
                u32 playerBaseAddrC0 = (u32)gPlayersC0;
                selPlayerC0 = (struct C0Player *)(temp_r6 * JP_ALT(playerStrideC0, PLAYER_SIZE) + playerBaseAddrC0);
            }
            temp_r2_2 = selPlayerC0->unk1C;
            downShiftedC0 = (u32)temp_r2_2 << 16;
            if ((downShiftedC0 >> 16) <= 1U) {
                downResultC0 = temp_r2_2 + 2;
                selPlayerC0->unk1C = (u16)downResultC0;
                goto block_47;
            }
            downResultC0 = (s32)downShiftedC0 >> 16;
            if (downResultC0 != 4) {

            } else {
                selPlayerC0->unk1C = temp_r3;
                goto block_47;
            }
            goto block_81;
        }
        goto selectionCheckC0;
block_47:
        sub_0805865C(0xE);
        goto block_81;
selectionCheckC0:
        if (gFlagC0 != 1) {
            goto block_81;
        }
        temp_r4_9 = sp150[((struct C0Player *)(temp_r6 * JP_ALT(playerStrideC0, PLAYER_SIZE) + (u32)gPlayersC0))->unk1C];
        if ((s32) temp_r4_9 >= (s32) sub_08002164()) {
            goto errorFullC0;
        }
        loopCounterC0 = 0;
        do {
            u32 k;
            u16 *cn;
            temp_r4_10 = sub_08007290(0x1401F6) + TEXT_HEADER;
            sub_0801A3D0(temp_r4_10, (u16) (0xF - ((u32) sub_0801A638(temp_r4_10) >> JP_VAL(1, 0))), 0x12);
            for (var_r5_2 = 0, k = loopCounterC0 + 1; var_r5_2 < 5; var_r5_2++)
                sp150[var_r5_2] = 0;
            for (loopCounterC0 = 0; loopCounterC0 < sub_08002164(); loopCounterC0++) {
                temp_r1_7 = gPlayersC0[loopCounterC0].unk148;
                temp_r4_11 = (u16) temp_r1_7->unk0 >> 4;
                if (temp_r4_11 == 0) {
                    /* Set here so loop.c hoists it after the gCoords load. */
                    cn = sp150;
                    temp_r3_2 = (u8) temp_r1_7->unk3 >> 4;
                    sub_08007870(gSeatPosC0[temp_r3_2][cn[temp_r3_2]][0], gSeatPosC0[temp_r3_2][cn[temp_r3_2]][1], gSeatPosC0[temp_r3_2][cn[temp_r3_2]][2], 0, temp_r4_11, &portraitsC0[loopCounterC0].id, portraitsC0[loopCounterC0].f8, portraitsC0[loopCounterC0].res);
                }
            }
            loopCounterC0 = k;
            sub_080003F0();
        } while (loopCounterC0 <= 7U);
        for (var_r5_2 = 0; var_r5_2 < 5; var_r5_2++) sp150[var_r5_2] = 0;
        {
            u32 off;
            u16 *cnt;
            for (var_r5_2 = 0, cnt = sp150, off = 0; var_r5_2 < sub_08002164(); off += PLAYER_SIZE, var_r5_2++) {
                u8 *base = (u8 *)gPlayersC0;
                u8 *b148 = base + PLAYER_FIELD(0x148);
                struct C0Item **pit = (struct C0Item **)(b148 + off);
                if (((*pit)->unk0 >> 4) == 0) {
                    if (var_r5_2 == sub_080020F4()) {
                        s32 ix = ((struct C0Player *)(off + base))->unk1C;
                        /* FAKE: the extra cnt weight leaves off to caller-saved r2. */
                        do { u16 *q = &cnt[ix]; *q += 1; } while (0);
                    } else {
                        u16 *q;
                        do { q = &cnt[(*pit)->unk3 >> 4]; } while (0);
                        *q += 1;
                    }
                }
            }
        }
        loopCounterC0 = 0;
        for (var_r5_2 = 0; var_r5_2 < 4; var_r5_2++)
            if (sp150[var_r5_2] != 0)
                loopCounterC0++;
        if (loopCounterC0 <= 1U) {
            goto errorSingleC0;
        }
        gPlayersC0[sub_080020F4()].unk90 = 0x100;
        if (gPlayersC0[sub_080020F4()].unk1C != 4) {
            temp_r4_14 = sub_080020F4();
            gPlayersC0[temp_r4_14].unk68 = (s8) (gPlayersC0[sub_080020F4()].unk1C + 3);
        } else {
            gPlayersC0[sub_080020F4()].unk68 = 0;
        }
        sub_0805865C(0xF);
        gFlagC0 = 0;
        goto loop_82;
errorSingleC0:
        sub_0805865C(0x61);
        goto block_81;
errorFullC0:
        sub_0805865C(0x61);
block_81:
        sub_080003F0();
    }
loop_82:
    temp_r0_7 = gFlagC0;
    if (0x20 & temp_r0_7) {
        if (sp160 == 1) {
            sp160 = 0;
            sub_0805865C(0xC6);
        }
        goto block_94;
    }
    if (0x10 & temp_r0_7) {
        if (sp160 == 0) {
            sp160 = 1;
            sub_0805865C(0xC7);
        }
        goto block_94;
    }
    confirmFlagsC0 = temp_r0_7;
#if defined(REGION_USA) || defined(REGION_JP)
    if (confirmFlagsC0 == 1) {
        if (sp160 == 0) {
            sub_0805865C(0xF);
            goto loop_113CheckC0;
        }
#else
    switch (confirmFlagsC0) {
    case 1:
        if (sp160 != 0)
            goto block_10;
        sub_0805865C(0xF);
        goto loop_113CheckC0;
    case 2:
#endif
        goto block_10;
#if defined(REGION_USA) || defined(REGION_JP)
    }
    if (confirmFlagsC0 == 2) {
block_10:
        sub_0805865C(0x10);
        goto loop_15;
#else
    default:
        goto block_94;
#endif
    }
block_94:
    temp_r4_15 = sub_08007290(0x1401F7) + TEXT_HEADER;
    sub_0801A3D0(temp_r4_15, (u16) (0xF - ((u32) sub_0801A638(temp_r4_15) >> JP_VAL(1, 0))), 0x12);
    sub_08065370(&sp4C, 4U, (s32)&sp10[1], (s32)&sp14[1], 1);
    sub_08065370(&sp4C, 5U, (s32) &sp10, (s32) &sp14, 1);
    if (sp160 != 0) {
        sub_08065230(&sp4C, 0x78, 0x78, 9U, 0);
        sub_08065264(&sp4C, 0x88, 0x78, 5, (u32) sp10[1]);
        sub_08065230(&sp4C, 0x68, 0x78, 4U, (u32) sp10[0]);
    } else {
        sub_08065230(&sp4C, 0x78, 0x78, 8U, sp160);
        sub_08065230(&sp4C, 0x88, 0x78, 5U, (u32) sp10[1]);
        sub_08065264(&sp4C, 0x68, 0x78, 4, (u32) sp10[0]);
    }
    /* FAKE: one more loop level, as for the other tail draws. */
    do { C0_DRAW_ALL(); } while (0);
    sub_080003F0();
    goto loop_82;
loop_113CheckC0:
    while (sub_08067C18() == 0) {
        C0_DRAW_ALL();
        C0_CENTER_TEXT(0x1401F8);
        sub_080003F0();
    }
    while (sub_08067C08() == 0) {
        C0_DRAW_ALL();
        C0_CENTER_TEXT(0x1401F8);
        sub_080003F0();
    }
    sub_08067BF8();
    if (sub_08002204() != 0)
        gPlayersC0[0].unk90 = 0x200;
    sub_0806617C();
    sub_08066220();
    sub_0801AA8C(0x1E);
    while (sub_0801AAE0() == 0) {
        C0_DRAW_ALL();
        sub_080003F0();
    }
    sub_0801A664(0, 0x14);
    sub_0800CFA4();
    {
        u8 *st = gStateC0;
        *(u32 *)(st + 0x40) = 1;
        *(u16 *)(st + 0x36) = 0;
    }
    sub_08000E48();
    sub_0800115C(sp164);
    C0Vc(sp168);
    sub_08000420(0x02688420);
}
#undef C0_CENTER_TEXT
#undef C0_SLOT
#undef C0_DRAW_ALL
extern u8 gUnk_084F0C28[];
extern u8 gUnk_084F0C8A[];
extern void sub_080003F4(s32);
extern u32 sub_08065158(void *, u32, u32, s32, s32);
extern void sub_080290E4(s32, s32);
extern void sub_080257D4(void *, s32);
extern s32 sub_0801A664(s32, s32);
/* [TaskBattleTeamWinnerAndResults] Matched task uses link barrier 67C18/67C08/67BF8, positions participants by
 * byte+0x68 minus3, counts non-eliminated players into four group slots at 3634-3643, waits until at most one
 * occupied group remains stable, then identifies winner and displays result text. */
void sub_0808CB58(void) {
    u32 anim[13];
    s32 counts[4];
    s32 teams[4];
    u32 textId;
    s32 *sp5C;
    s16 *var_r0_3;
    s32 *temp_r0_2;
    s32 *temp_r2_3;
    s32 *var_r0;
    s32 *var_r1;
    s32 *var_r5_4;
    s32 *var_r6_2;
    s32 temp_r1;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 var_r0_2;
    s32 var_r1_2;
    s32 var_r6;
    u16 temp_r0_4;
    u16 temp_r5;
    u32 temp_r0_3;
    u32 var_r2;
    register u32 var_r4 JP_NOASM("r4");
    u32 var_r5_3;
    u32 var_r6_3;
    u32 var_sl;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 temp_r0;
    u8 *players;
    u32 stride;
    s32 tableIndex;
    s32 tableOffset;
    u16 tableY;
    u8 *current;
    u8 *players2;
    register u8 *table asm("r4");
    register s32 *countBase asm("r8");


#if defined(REGION_USA) || defined(REGION_JP)
    sub_08065158(anim, 0x50006, 0, -1, 0); /* single language */
#else
    switch ((u32)gUnk_03003470) {
    case 0: sub_08065158(anim, 0x50006, 0, -1, 0); break;
    case 1: sub_08065158(anim, 0x50007, 0, -1, 0); break;
    case 2: sub_08065158(anim, 0x50008, 0, -1, 0); break;
    case 3: sub_08065158(anim, 0x50009, 0, -1, 0); break;
    case 4: sub_08065158(anim, 0x5000A, 0, -1, 0); break;
    }
#endif
    sub_0800CF58();
    sub_08028AAC(0, 0x79, 0x1BE, 0);
    sub_080290E4(0, 4);
    sp5C = teams;
    countBase = counts;
    while (sub_08067C18() == 0) sub_080003F0();
    while (sub_08067C08() == 0) sub_080003F0();
    sub_08067BF8();
    var_r6 = 0;
    var_r4 = 0;
    players = (u8 *)gUnk_03003CE0;
    stride = PLAYER_SIZE;
    var_r5 = players + PLAYER_FIELD(0x68);
    while ((var_r4 < sub_08002164()) && (sub_080020F4() != var_r4)) {
        {
            u32 off = JP_ALT(stride, PLAYER_SIZE) * sub_080020F4();
            JP_ALT(asm("" : "+r"(off));,)
            if (*((u8 *)(off + (u32)players) + PLAYER_FIELD(0x68)) == *var_r5) {
                var_r6 += 1;
            }
        }
        var_r5 += PLAYER_SIZE;
        var_r4 += 1;
    }
    players2 = (u8 *)gUnk_03003CE0;
    if (*((players2 + PLAYER_SIZE * sub_080020F4()) + PLAYER_FIELD(0x68)) != 0) {
        table = gUnk_084F0C8A;
        {
            register s32 idx asm("r1") = *((players2 + PLAYER_SIZE * sub_080020F4()) + PLAYER_FIELD(0x68));
            
            tableIndex = idx - 3;
        }
        tableOffset = (s32)((((u32)tableIndex << 1) + (u32)tableIndex) << 1);
        {
            u32 addr = tableOffset;
            
            addr += (u32)table;
            
            temp_r5 = *(u16 *)addr;
        }
        {
            s32 idx = *((players2 + PLAYER_SIZE * sub_080020F4()) + PLAYER_FIELD(0x68));
            
            idx -= 3;
            
            tableOffset = (s32)((((u32)idx << 1) + (u32)idx) << 1);
        }
        {
            u32 addr = tableOffset;
            u8 *base;
            asm("" : "+r"(addr));
            base = table + 2;
            asm("" : "+r"(base), "+r"(addr));
            addr += (u32)base;
            
            tableY = (var_r6 * 10) + *(u16 *)addr;
        }
        sub_08028AAC(0, temp_r5, tableY, 0);
        {
            register s32 idx asm("r1") = *((players2 + PLAYER_SIZE * sub_080020F4()) + PLAYER_FIELD(0x68));
            
            tableIndex = idx - 3;
        }
        tableOffset = (s32)((((u32)tableIndex << 1) + (u32)tableIndex) << 1);
        {
            u32 addr = tableOffset;
            asm("" : "+r"(addr));
            table += 4;
            
            addr += (u32)table;
            
            sub_080290E4(0, *(s16 *)addr);
        }
    } else {
        table = gUnk_084F0C8A;
        sub_08028AAC(0, (s32) (u16) ((var_r6 << 5) + *(u16 *)(table + 0x18)), (s32) *(u16 *)(table + 0x1A), 0);
        sub_080290E4(0, *(s16 *)(table + 0x1C));
    }
    var_r4 = 0;
    
    {
        u8 *base = (u8 *)gUnk_03003CE0;
        
#ifdef REGION_JP
        var_r5_2 = base + PLAYER_FIELD(0x68);
        var_r6_2 = sp5C;
#else
        var_r6_2 = sp5C;
        var_r5_2 = base + PLAYER_FIELD(0x68);
#endif
    }
    while (var_r4 < sub_08002164()) {
        *var_r6_2 = (s32) *var_r5_2;
        var_r6_2 += 1;
        var_r5_2 += PLAYER_SIZE;
        var_r4 += 1;
    }
    sub_08057328(0, &sub_0802F208);
    (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x5A)) = 0U;
    sub_08057934();
    sub_080003F4(0x09999000);
    var_r5_3 = 0;
loop_27:
    {
        u32 index = sub_080020F4();
        register s32 *base asm("r1");
        register u32 address asm("r0");
        
        index <<= 2;
        
        base = sp5C;
        
        address = (u32)base + index;
        
        if (*(s32 *)address == 0) sub_08015C14();
    }
    {
        u32 zero;
        u8 *state = *(u8 **)&gUnk_03005CF4 + 0x5A;
        
        zero = 0;
        
        *(u16 *)state = zero;
        var_r4 = 0;
        var_r0 = countBase;
        do {
            *var_r0 = zero;
            var_r0 += 1;
            var_r4 += 1;
        } while (var_r4 <= 3U);
    }
    var_r4 = 0;
    while (var_r4 < sub_08002164()) {
        {
            u8 *base = (u8 *)gUnk_03003CE0;
            u32 offset;
            register u8 *ptr asm("r0");
            
            offset = PLAYER_SIZE * var_r4;
            
            ptr = base + PLAYER_FIELD(0x148);
            
            ptr = (u8 *)(offset + (u32)ptr);
            
            if (((u32) (**(u8 **)ptr << 0x1C) >> 0x1C) != 0xB) {
                ptr = base + PLAYER_FIELD(0x30);
                
                ptr = (u8 *)(offset + (u32)ptr);
                
                if (!(*(u32 *)ptr & 0x2000)) {
                    {
                        register u32 address asm("r0") = offset + (u32)base;
                        register u8 *team asm("r1");
                        asm("" : "+r"(address));
                        team = (u8 *)address;
                        
                        team += PLAYER_FIELD(0x68);
                        temp_r0 = *team;
                    }
                    if (temp_r0 != 0) {
                        s32 index = temp_r0 - 3;
                        s32 *counter;
                        register s32 value asm("r1");
                        
                        counter = &countBase[index];
                        
                        value = *counter;
                        
                        *counter = value + 1;
                    }
                }
            }
        }
        var_r4 += 1;
    }
    {
        u8 **state;
        var_r2 = 0;
        var_r4 = 0;
        
        state = (u8 **)&gUnk_03005CF4;
        
        var_r1 = countBase;
        do {
            if (*var_r1 != 0) {
                var_r2 += 1;
                *(u16 *)(*state + 0x5A) = var_r4;
            }
            var_r1 += 1;
            var_r4 += 1;
        } while ((u32) var_r4 <= 3U);
    }
    if (var_r2 <= 1U) {
        temp_r0_3 = var_r5_3;
        var_r5_3 += 1;
        if (temp_r0_3 > 2U) goto stable;
    } else {
        var_r5_3 = 0;
    }
    sub_08057624(1U);
    goto loop_27;
stable:
    if (var_r2 != 1) {

    } else {
        var_r6_3 = 0;
        var_r4 = 0;
        var_r5_4 = sp5C;
        while (var_r4 < sub_08002164()) {
            temp_r1 = *var_r5_4;
            if ((temp_r1 != 0) && ((temp_r1 - 3) == (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x5A)))) {
                var_r6_3 += 1;
            }
            var_r5_4 += 1;
            var_r4 += 1;
            }
        while (sub_0805EF90() != 0) sub_080003F0();
        if (var_r6_3 <= 1U) {
#ifdef REGION_JP
            for (var_r4 = 0; var_r4 < sub_08002164(); var_r4++) {
                u8 *base = (u8 *)gUnk_03003CE0;
                register u8 *ptr asm("r0");
                asm volatile("" : "+r"(base));
                ptr = base;
                ptr += PLAYER_FIELD(0x30);
                ptr = (u8 *)(PLAYER_SIZE * var_r4 + (u32)ptr);
                if (*(u32 *)ptr & 0x2000) continue;
                ptr = (u8 *)(PLAYER_SIZE * var_r4 + (u32)base);
                ptr += PLAYER_FIELD(0x68);
                if (*ptr != 0) break;
            }
#else
            var_r4 = 0;
            goto check_player;
next_player:
            var_r4 += 1;
check_player:
            if (var_r4 >= sub_08002164()) goto found_player;
            {
                u8 *base = (u8 *)gUnk_03003CE0;
                u32 offset;
                register u8 *ptr asm("r0");
                
                offset = PLAYER_SIZE * var_r4;
                
                ptr = base;
                
                ptr += PLAYER_FIELD(0x30);
                
                ptr = (u8 *)(offset + (u32)ptr);
                
                if (*(u32 *)ptr & 0x2000) goto next_player;
                ptr = (u8 *)(offset + (u32)base);
                
                ptr += PLAYER_FIELD(0x68);
                if (*ptr == 0) goto next_player;
            }
#endif
found_player:
            switch (var_r4) {
            case 0: var_sl = sub_0805DF38(1, 0xE, 0x19, 2, -1, 0x1401FB); break;
            case 1: var_sl = sub_0805DF38(1, 0xE, 0x19, 2, -1, 0x1401FC); break;
            case 2: var_sl = sub_0805DF38(1, 0xE, 0x19, 2, -1, 0x1401FD); break;
            case 3: var_sl = sub_0805DF38(1, 0xE, 0x19, 2, -1, 0x1401FE); break;
            }
        } else {
            temp_r0_4 = *(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x5A);
            switch (temp_r0_4) {
            case 0: var_sl = sub_0805DF38(1, 0xE, 0x19, 2, -1, 0x1401FF); break;
            case 1: var_sl = sub_0805DF38(1, 0xE, 0x19, 2, -1, 0x140200); break;
            case 2: var_sl = sub_0805DF38(1, 0xE, 0x19, 2, -1, 0x140201); break;
            case 3: var_sl = sub_0805DF38(1, 0xE, 0x19, 2, -1, 0x140202); break;
            }
        }
        {
            u32 index = sub_080020F4();
            u8 *base;
            
            base = (u8 *)gUnk_03003CE0;
            
            *(base + index * PLAYER_SIZE + PLAYER_FIELD(0x68)) = 0;
        }
        sub_0806617C();
        while (sub_0805EEFC((void *)var_sl) == 0) sub_080003F0();
    }
    sub_080257D4(&gUnk_084F0C28, 0);
    sub_08056E24();
    {
        u32 index = sub_080020F4();
        register s32 *base asm("r2");
        register u32 address asm("r0");
        
        index <<= 2;
        
        base = sp5C;
        
        address = (u32)base + index;
        
        var_r0_2 = *(s32 *)address;
    }
    if (var_r0_2 == 0) {
        {
            u32 index = sub_080020F4();
            u8 *base;
            register u32 offset asm(JP_ALT("r2", "r1"));
            s32 *target;
            
            base = (u8 *)gUnk_03003CE0;
            
            offset = index * PLAYER_SIZE;
            
            base += PLAYER_FIELD(0x30);
            
            target = (s32 *)(offset + (u32)base);
            
            *target |= 0x400;
        }
        sub_08067D74();
    }
    while (sub_08056E90() == 0) sub_08057624(1U);
    {
        u32 index = sub_080020F4();
        register s32 *base asm("r1");
        register u32 address asm("r0");
        
        index <<= 2;
        
        base = sp5C;
        
        address = (u32)base + index;
        
        var_r0_2 = *(s32 *)address;
    }
    if ((var_r0_2 - 3) == (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x5A))) {
        (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x58)) = 0;
    } else {
        {
            u32 index = sub_080020F4();
            s32 *base;
            u32 address;
            
            index <<= 2;
            
            base = sp5C;
            
            address = (u32)base + index;
            
            var_r1_2 = *(s32 *)address;
        }
        if (var_r1_2 == 0) {
            var_r0_3 = (s16 *)(*(u8 **)&gUnk_03005CF4 + 0x58);
        } else {
            var_r0_3 = (s16 *)(*(u8 **)&gUnk_03005CF4 + 0x58);
            var_r1_2 = 2;
        }
        *var_r0_3 = (s16) var_r1_2;
    }
    (*(u32 *)(*(u8 **)&gUnk_03005CF4 + 0x40)) = 0;
    (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x36)) = 1;
    sub_0801A664(0, 0x14);
}

extern void sub_0808D118(void);
/* [StartStageSelectionOrBattleTeamSetupTask] No arguments or meaningful return. Allocates4096-byte stack on
 * fixed task control0x03006450, stack top+4092, priority100 and no-op finalizer0x0808D118. If scene flag
 * multiplayer predicate0x0800CB9C returns nonzero, selects confirmed TaskBattleTeamSetup0x0808C0C4; otherwise
 * confirmed RunTimedStageSelectionMenu0x0808AFE8. Starts selected task with argument0; no allocation/activity
 * check or completion wait. Complete original configured body audited against ROM; copied verified-main ELF
 * static equality does not imply a new build or runtime test. */
void sub_0808D05C(void)
{
    gTask6450.f20 = sub_08001494(0x1000);
    gTask6450.f10 = gTask6450.f20 + 0xFFC;
    gTask6450.f8 = 0x64;
    gTask6450.f24 = (u32)sub_0808D118;
    if (sub_0800CB9C())
        gTask6450.fC = (u32)sub_0808C0C4;
    else
        gTask6450.fC = (u32)sub_0808AFE8;
    sub_08000274((u32)&gTask6450, 0);
}
/* [EndLocalPlayerSceneEvent] Calls57934 then57984, clearing local-player masks2 and1 plus scene event-lock
 * bit11. */
void sub_0808D0B0(void) {
    sub_08057934();
    sub_08057984();
    sub_080587E4();
}
/* [WaitForPlayerFlagAndStartAreaEntryPrompt] No input arguments or meaningful return. Selects local player
 * once; waits1tick repeatedly until player flags-word+0x30 mask0x4000 becomes nonzero, with no timeout or
 * abort check. Then starts area-entry callback0x0808C020 at(120,330), extent(120,80), argument0 and returns.
 * Does not clear0x4000, execute prompt inline or wait for prompt completion; unknown gameplay meaning of flag
 * remains unclaimed. Complete original configured body audited against ROM; copied verified-main ELF static
 * equality, no local build or runtime test. */
void sub_0808D0C4(void)
{
    u8 *state = (u8 *)gUnk_03003CE0 + sub_080020F4() * PLAYER_SIZE;
    if ((*(u32 *)(state + PLAYER_FIELD(0x30)) & 0x4000) == 0) {
        do {
            sub_08057624(1);
        } while ((*(u32 *)(state + PLAYER_FIELD(0x30)) & 0x4000) == 0);
    }
    sub_08057DD0(0x78, 0x14A, 0x78, 0x50, (u32)sub_0808C020, 0);
}
/* [NoOpSceneTaskFinalizer] Empty routine with original BX LR plus unreachable zero padding. Matched
 * initializer 8D05C installs it as task+0x24 of fixed control 03006450; this establishes a real finalizer
 * role, without assigning an exact menu/class identity to its possible callbacks. */
void sub_0808D118(void) {

}
/* [UpdateMap1SceneExit] Checks scene+0x10; zero calls common scene initialization and returns0. */
u32 sub_0808D11C(u32 arg)
{
    u8 *base;
    u8 *dest;
    u32 *table;
    u32 one;
    if (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x10) == 0) {
        sub_0802704C(arg);
        goto fail;
    }
    if (sub_08056E90() == 0)
        goto fail;
    sub_0801ABE8(3);
    sub_0800BB40();
    while (sub_0801AAE0() == 0)
        sub_080003F0();
    sub_0800BB40();
    base = *(u8 **)&gUnk_03005CF4;
    dest = base + 0x71C;
    table = gUnk_084F26E4;
    * (u32 *)dest = table[*(u32 *)(base + 0x40)];
    *(u16 *)(base + 0x10) = 0;
    one = 1;
    *(u16 *)(base + 0x30) = one;
    *(u16 *)(base + 0x24) = one;
    return one;
fail:
    return 0;
}
/* [HandleMap1SceneExit] Checks scene+0x10; zero calls common scene initialization and returns0. */
u32 sub_0808D190(u32 arg)
{
    u8 *base;
    u8 *dest;
    u32 *table;
    u32 one;
    if (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x10) == 0) {
        sub_0802704C(arg);
        goto fail;
    }
    if (sub_08056E90() == 0)
        goto fail;
    sub_0801ABE8(3);
    sub_0800BB40();
    while (sub_0801AAE0() == 0)
        sub_080003F0();
    sub_0800BB40();
    base = *(u8 **)&gUnk_03005CF4;
    dest = base + 0x71C;
    table = gUnk_084F26E4;
    * (u32 *)dest = table[*(u32 *)(base + 0x40)];
    *(u16 *)(base + 0x10) = 0;
    one = 1;
    *(u16 *)(base + 0x30) = one;
    *(u16 *)(base + 0x24) = one;
    return one;
fail:
    return 0;
}
/* [ProcessMap1SceneExit] Checks scene+0x10; zero calls common scene initialization and returns0. */
u32 sub_0808D204(u32 arg)
{
    u8 *base;
    u8 *dest;
    u32 *table;
    u32 one;
    if (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x10) == 0) {
        sub_0802704C(arg);
        goto fail;
    }
    if (sub_08056E90() == 0)
        goto fail;
    sub_0801ABE8(3);
    sub_0800BB40();
    while (sub_0801AAE0() == 0)
        sub_080003F0();
    sub_0800BB40();
    base = *(u8 **)&gUnk_03005CF4;
    dest = base + 0x71C;
    table = gUnk_084F26E4;
    * (u32 *)dest = table[*(u32 *)(base + 0x40)];
    *(u16 *)(base + 0x10) = 0;
    one = 1;
    *(u16 *)(base + 0x30) = one;
    *(u16 *)(base + 0x24) = one;
    return one;
fail:
    return 0;
}
extern void sub_08098108(void);
/* [UpdateEncounterActorSceneExit] Checks scene initialization; exit branch selects0/2, clears flags and sets
 * scene+0x36=3. */
s32 sub_0808D278(s32 arg)
{
    u32 zero;
    u8 *base;
    u32 one;
    if (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x10)) {
        if (sub_08056E90()) {
            sub_08056FB8(0, 2);
            sub_0800CDAC();
            sub_08056E78();
            base = *(u8 **)&gUnk_03005CF4;
            zero = 0;
            *(u16 *)(base + 0x36) = 3;
            sub_0805D518();
            sub_08057BD0(gUnk_03003170.curLevel);
            gUnk_03003CE0[sub_080020F4()].flags &= ~2;
            gUnk_03003CE0[sub_080020F4()].state = zero;
            base = *(u8 **)&gUnk_03005CF4;
            one = 1;
            *(u16 *)(base + 0x30) = one;
            *(u16 *)(base + 0x24) = one;
            return one;
        }
        goto fail;
    }
    sub_0800CD9C();
    sub_0802704C(arg);
    sub_0801674C((u32)sub_08098108, (u32)sub_08099720);
    sub_0800CD9C();
fail:
    return 0;
}
/* [UpdateMap2SceneExit] Checks scene+0x10; zero calls common scene initialization and returns0. */
u32 sub_0808D31C(u32 arg)
{
    u8 *base;
    u8 *dest;
    u32 *table;
    u32 one;
    if (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x10) == 0) {
        sub_0802704C(arg);
        goto fail;
    }
    if (sub_08056E90() == 0)
        goto fail;
    sub_0801ABE8(3);
    sub_0800BB40();
    while (sub_0801AAE0() == 0)
        sub_080003F0();
    sub_0800BB40();
    base = *(u8 **)&gUnk_03005CF4;
    dest = base + 0x71C;
    table = gUnk_084F4818;
    * (u32 *)dest = table[*(u32 *)(base + 0x40)];
    *(u16 *)(base + 0x10) = 0;
    one = 1;
    *(u16 *)(base + 0x30) = one;
    *(u16 *)(base + 0x24) = one;
    return one;
fail:
    return 0;
}
/* [HandleMap2SceneExit] Initialization branch calls2704C and returns0. */
u32 sub_0808D390(u32 arg)
{
    u8 *base;
    u8 *dest;
    u32 *table;
    u32 one;
    if (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x10) == 0) {
        sub_0802704C(arg);
        goto fail;
    }
    if (sub_08056E90() == 0)
        goto fail;
    sub_0801ABE8(3);
    sub_0800BB40();
    while (sub_0801AAE0() == 0)
        sub_080003F0();
    sub_0800BB40();
    base = *(u8 **)&gUnk_03005CF4;
    dest = base + 0x71C;
    table = gUnk_084F4818;
    * (u32 *)dest = table[*(u32 *)(base + 0x40)];
    *(u16 *)(base + 0x10) = 0;
    one = 1;
    *(u16 *)(base + 0x30) = one;
    *(u16 *)(base + 0x24) = one;
    return one;
fail:
    return 0;
}
extern void sub_08099838(void);
/* [HandleEncounterActorSceneExit] Checks scene initialization; exit branch selects0/2, clears flags and sets
 * scene+0x36=3. */
s32 sub_0808D404(s32 arg)
{
    u32 zero;
    u8 *base;
    u32 one;
    if (*(u16 *)(*(u8 **)&gUnk_03005CF4 + 0x10)) {
        if (sub_08056E90()) {
            sub_08056FB8(0, 2);
            sub_0800CDAC();
            sub_08056E78();
            base = *(u8 **)&gUnk_03005CF4;
            zero = 0;
            *(u16 *)(base + 0x36) = 3;
            sub_0805D518();
            sub_08057BD0(gUnk_03003170.curLevel);
            gUnk_03003CE0[sub_080020F4()].flags &= ~2;
            gUnk_03003CE0[sub_080020F4()].state = zero;
            base = *(u8 **)&gUnk_03005CF4;
            one = 1;
            *(u16 *)(base + 0x30) = one;
            *(u16 *)(base + 0x24) = one;
            return one;
        }
        goto fail;
    }
    sub_0800CD9C();
    sub_0802704C(arg);
    sub_0801674C((u32)sub_08099838, (u32)sub_0809ADE8);
    sub_0800CD9C();
fail:
    return 0;
}
