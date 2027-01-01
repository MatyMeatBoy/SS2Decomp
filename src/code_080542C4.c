#include "global.h"
extern void sub_08084F9C();
extern void sub_080576A8();
extern void sub_08029CEC();
extern void sub_0801AB90();
extern void sub_0801AB50();

void sub_080290E4();
/* [ShowFirstFlaggedActorDialogue] Sets player flag1/input helper before checking mode-selected byte mask0x2.
 * Already-set bit returns immediately retaining flag1/helper state. First visit sets mask0x2, shows140284/285
 * around actor facing, positions actor2 and hides actor1, then restores player flag/input helper. Dialog waits
 * have no abort path. */
void sub_080542C4(s32 arg0)
{
    u8 *p;
    u8 *q;
    s32 h;
    s32 raw;
    u32 one;
    struct Player *pl2;
    struct Player *pl;
    s32 set;

    pl = &gUnk_03003CE0[sub_080020F4()];
    raw = pl->flags;
    one = 1;
    pl->flags = raw | one;
    sub_0800D0F4();
    if (sub_0800CE30() != 0)
        p = (u8 *)gUnk_03005CF4 + 0x1C7;
    else
        p = (u8 *)gUnk_03005CF4 + 0x1BB;
    raw = *p;
    if ((raw >> 1) & one)
        return;
    if (sub_0800CE30() != 0)
        q = (u8 *)gUnk_03005CF4 + 0x1C7;
    else
        q = (u8 *)gUnk_03005CF4 + 0x1BB;
    set = 2 | *q;
    *q = set;
    while (sub_0805F184() != 0)
        sub_080003F0();
    while (sub_0805EF90() != 0)
        sub_080003F0();
    h = sub_0805DF38(1, 0xF, 2, 0, 0x2D, 0x140284);
    while (sub_0805EEFC((void *)h) == 0)
        sub_080003F0();
    sub_080290E4(arg0, 0);
    while (sub_0805F184() != 0)
        sub_080003F0();
    while (sub_0805EF90() != 0)
        sub_080003F0();
    h = sub_0805DF38(1, 0xF, 2, 0, 0x2D, 0x140285);
    while (sub_0805EEFC((void *)h) == 0)
        sub_080003F0();
    sub_08028AAC(2, 0x138, 0xC8, 0);
    sub_08028AAC(1, 0x270F, 0x270F, 0);
    pl2 = (struct Player *)(sub_080020F4() * sizeof(struct Player));
    pl2 = (struct Player *)((u8 *)pl2 + (u32)gUnk_03003CE0);
    pl2->flags &= ~1;
    sub_0800D108();
}
extern u32 sub_0805990C;
void sub_080290E4();
static inline void spawn54(void (*cb)(void), s32 arg)
{
    u8 *task = (u8 *)gUnk_03005CF4 + 0xE34;
    u32 i;
    u8 *stack;
    for (i = 0; i <= 0x1D; i++, task += 0x28) {
        if (sub_08000470((u32)task) == 0) {
            while ((stack = sub_08001494(0x400), *(u8 **)(task + 0x20) = stack) == NULL)
                sub_080003F0();
            *(u32 *)(task + 8) = 0x3C;
            *(void (**)(void))(task + 0xC) = cb;
            *(u8 **)(task + 0x10) = stack + 0x3FC;
            *(u32 *)(task + 0x24) = 0;
            sub_08000274(task, arg);
            break;
        }
    }
}
/* [RunGuardedEntityAscent] scene+38 mask2 guard;5990C argument5;54514 callback and
 * movement28D98(arg,0,-200,200). */
void sub_0805442C(s32 arg0)
{
    u16 n;
    u32 *flags = (u32 *)(gUnk_03005CF4 + 0x38);
    u32 f;
    u32 m = 2;

    if ((f = *flags) & m)
        return;
    *flags = f | m;
    sub_08068070((u32)&sub_0805990C, 5);
    if (sub_0800CCCC() == 0) {
        spawn54(sub_08054514, 0);
        for (n = 1; n != 0; n--) {
            sub_080003F0();
            if (sub_080021A8() != 0)
                break;
        }
        if ((gUnk_030027D0 & 0x20) == 0)
            sub_08006D08(0x75);
        sub_080290E4(arg0, 0);
        sub_08028D98(arg0, 0, -0xC8, 0xC8);
        sub_08006D5C(0x75);
    } else {
        sub_08028D98(arg0, 0, -0xC8, 0xC8);
    }
}
/* [MoveAndStopPairedActors] Spawns variants0x24/0x10024 and moves first vertically-200 with duration200. */
void sub_08054514(void) {
    u8 *var_r1;
    u8 *var_r1_2;
    s32 temp_r4;
    s32 temp_r5;
    u32 var_r2;
    u32 var_r2_2;

    temp_r5 = sub_080289C0(0x24, 0x138, 0xB0);
    temp_r4 = sub_080289C0(0x10024, 0x138, 0xC8);
    sub_08028D98(temp_r5, 0, -0xC8, 0xC8);
    var_r1 = gUnk_03005CF4 + 0x7A4;
    var_r2 = 0;
loop_1:
    if (*(u32 *)var_r1 != temp_r5) {
        var_r2 += 1;
        var_r1 += 0x70;
        if (var_r2 > 0xEU) {
            sub_080003F0();
            var_r1 = NULL;
        } else {
            goto loop_1;
        }
    }
    if (var_r1 != NULL) {
        M2C_FIELD(var_r1, s16 *, 0x36) = 4;
    }
    var_r1_2 = gUnk_03005CF4 + 0x7A4;
    var_r2_2 = 0;
loop_7:
    if (*(u32 *)var_r1_2 != temp_r4) {
        var_r2_2 += 1;
        var_r1_2 += 0x70;
        if (var_r2_2 > 0xEU) {
            sub_080003F0();
            var_r1_2 = NULL;
        } else {
            goto loop_7;
        }
    }
    if (var_r1_2 != NULL) {
        M2C_FIELD(var_r1_2, s16 *, 0x36) = 4;
    }
}
extern u32 gW03005CF8 asm("gUnk_03005CF8");
extern u32 gW030027D0 asm("gUnk_030027D0");
extern u8 *gP030056F4 asm("gUnk_030056F4");
extern u32 gM030056FC asm("gUnk_030056FC");
struct E2E0a { u8 b[0xC]; u16 hC; u8 r[ENEMY_SIZE - 0xE]; };
static inline void SetMode53A80(u32 m)
{
    gW03005CF8 = m;
    if ((gW030027D0 & 0x20) == 0)
        sub_08006CB4(m);
}
static inline void Clr53A80(u8 *p)
{
    u32 i;
    for (i = 0; i <= 4; i++, p += ENEMY_SIZE)
        if ((gM030056FC & (1 << i)) && *(u16 *)(p + 0xC) == 0xC)
            *(u16 *)(p + 0xC) = 0;
}
/* [ResetEnemiesAfterOptionalReveal] Full-screen-menu predicate gates reveal dispatch and idle wait; all
 * following audio/enemy updates still execute when reveal skipped. */
void sub_080545A0(void)
{
    struct E2E0a *p;
    u32 i;
    u32 one;
    u32 z;
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
    SetMode53A80(0xB);
    Clr53A80(gP030056F4);
    sub_08019F04();
}
void sub_0805664C(s32);
/* [StartRegionTriggers14And15] spawn54/spawn56 launches5664C with literals14/15; callback936 indexes spots56
 * rectangle/destination table, waits for local activation and runs movement outside mapset0. */
void sub_08054644(void)
{
    spawn54((void (*)(void))sub_0805664C, 0xE);
    spawn54((void (*)(void))sub_0805664C, 0xF);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
/* [StartFourSequentialSceneTasks] Attempts four5664C callback tasks with arguments16..19, then restores screen
 * by transition mode and waits idle when permitted. Shared helper searches30 slots, retries0x400 stack
 * allocation, initializes control+8=60 and starts task; full pool skips an argument. No task-completion wait. */
void sub_08054748(void)
{
    spawn54((void (*)(void))sub_0805664C, 0x10);
    spawn54((void (*)(void))sub_0805664C, 0x11);
    spawn54((void (*)(void))sub_0805664C, 0x12);
    spawn54((void (*)(void))sub_0805664C, 0x13);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
/* [StartTenSequentialSceneTasks] Attempts ten5664C callback tasks with arguments20..29 and then restores
 * screen by transition mode and waits idle when permitted. Inline helper searches30 slots, retries0x400
 * allocation, initializes task control and starts each task; full pool skips an argument. No completion wait. */
void sub_08054904(void)
{
    spawn54((void (*)(void))sub_0805664C, 0x14);
    spawn54((void (*)(void))sub_0805664C, 0x15);
    spawn54((void (*)(void))sub_0805664C, 0x16);
    spawn54((void (*)(void))sub_0805664C, 0x17);
    spawn54((void (*)(void))sub_0805664C, 0x18);
    spawn54((void (*)(void))sub_0805664C, 0x19);
    spawn54((void (*)(void))sub_0805664C, 0x1A);
    spawn54((void (*)(void))sub_0805664C, 0x1B);
    spawn54((void (*)(void))sub_0805664C, 0x1C);
    spawn54((void (*)(void))sub_0805664C, 0x1D);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
/* [StartSevenSequentialSceneTasks] Attempts seven5664C callback tasks with arguments30..36 and then restores
 * screen by transition mode and waits idle when permitted. Inline helper searches30 slots, retries0x400
 * allocation, initializes task control and starts each task; full pool skips an argument. No completion wait. */
void sub_08054CE8(void)
{
    spawn54((void (*)(void))sub_0805664C, 0x1E);
    spawn54((void (*)(void))sub_0805664C, 0x1F);
    spawn54((void (*)(void))sub_0805664C, 0x20);
    spawn54((void (*)(void))sub_0805664C, 0x21);
    spawn54((void (*)(void))sub_0805664C, 0x22);
    spawn54((void (*)(void))sub_0805664C, 0x23);
    spawn54((void (*)(void))sub_0805664C, 0x24);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
/* [StartFourFollowingSceneTasks] Independently attempts callback sub_0805664C selectors0x25..0x28, each
 * using30 task slots and retrying0x400 stack allocation, with full-pool skip. Restores transition and waits
 * idle. No callback readiness/completion wait or input-lock mutation. */
void sub_08054FB8(void)
{
    spawn54((void (*)(void))sub_0805664C, 0x25);
    spawn54((void (*)(void))sub_0805664C, 0x26);
    spawn54((void (*)(void))sub_0805664C, 0x27);
    spawn54((void (*)(void))sub_0805664C, 0x28);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
/* [StartTenRegionTransferTasks] Starts ten5664C tasks for table indices0x29..0x32 using30-slot scene task
 * pool,0x400 allocation retry, word0x3C and destructor0. Fullpool silently skips each unavailable start. After
 * attempts, clear scene gate selects screen transition route and waits idle; does not wait for transfer-task
 * completion. */
void sub_08055174(void)
{
    spawn54((void (*)(void))sub_0805664C, 0x29);
    spawn54((void (*)(void))sub_0805664C, 0x2A);
    spawn54((void (*)(void))sub_0805664C, 0x2B);
    spawn54((void (*)(void))sub_0805664C, 0x2C);
    spawn54((void (*)(void))sub_0805664C, 0x2D);
    spawn54((void (*)(void))sub_0805664C, 0x2E);
    spawn54((void (*)(void))sub_0805664C, 0x2F);
    spawn54((void (*)(void))sub_0805664C, 0x30);
    spawn54((void (*)(void))sub_0805664C, 0x31);
    spawn54((void (*)(void))sub_0805664C, 0x32);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
void sub_0805664C(s32);
static inline void spawn56(void (*cb)(s32), s32 arg)
{
    u8 *task = gUnk_03005CF4 + 0xE34;
    u32 i;
    u8 *stack;
    for (i = 0; i <= 0x1D; i++, task += 0x28) {
        if (sub_08000470(task) == 0) {
            while ((stack = sub_08001494(0x400), *(u8 **)(task + 0x20) = stack) == NULL)
                sub_080003F0();
            *(u32 *)(task + 8) = 0x3C;
            *(void (**)(s32))(task + 0xC) = cb;
            *(u8 **)(task + 0x10) = stack + 0x3FC;
            *(u32 *)(task + 0x24) = 0;
            sub_08000274(task, arg);
            break;
        }
    }
}
/* [StartSixFollowingSceneTasks] Independently attempts callback sub_0805664C selectors0x33..0x38, each using30
 * task slots and retrying0x400 stack allocation, with full-pool skip. Restores transition and waits idle. No
 * callback readiness/completion wait or input-lock mutation. */
void sub_08055558(void)
{
    spawn56(sub_0805664C, 0x33);
    spawn56(sub_0805664C, 0x34);
    spawn56(sub_0805664C, 0x35);
    spawn56(sub_0805664C, 0x36);
    spawn56(sub_0805664C, 0x37);
    spawn56(sub_0805664C, 0x38);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
void sub_0805664C(s32);
/* [StartRegionTriggers57And58] spawn54/spawn56 launches5664C with literals57/58; callback936 indexes spots56
 * rectangle/destination table, waits for local activation and runs movement outside mapset0. */
void sub_080557CC(void)
{
    spawn56(sub_0805664C, 0x39);
    spawn56(sub_0805664C, 0x3A);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
/* [ResetEnemiesWithOptionalReveal] Full-screen-menu predicate gates reveal dispatch and idle wait; all
 * following audio/enemy updates still execute when reveal skipped. */
void sub_080558D0(void)
{
    struct E2E0a *p;
    u32 i;
    u32 one;
    u32 z;
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
    SetMode53A80(0xB);
    Clr53A80(gP030056F4);
    sub_08019F04();
}
void sub_08055A60(void);
/* [InitializeEvent24ObjectScene] Pool30 task setup precedes byte+1BA/+1C6 bit0 test and28AAC selector8;
 * optional reveal follows. */
void sub_08055974(void)
{
    void (*cb)(void) = sub_08055A60;
    u8 *task = gUnk_03005CF4 + 0xE34;
    u32 i;
    u8 *stack;
    u8 *flag;
    for (i = 0; i <= 0x1D; i++, task += 0x28) {
        if (sub_08000470(task) == 0) {
            while ((stack = sub_08001494(0x400), *(u8 **)(task + 0x20) = stack) == NULL)
                sub_080003F0();
            *(u32 *)(task + 8) = 0x3C;
            *(void (**)(void))(task + 0xC) = cb;
            *(u8 **)(task + 0x10) = stack + 0x3FC;
            *(u32 *)(task + 0x24) = 0;
            sub_08000274(task, 0);
            break;
        }
    }
    {
        u32 v;
        register u32 one asm("r0");
        if (sub_0800CE30() != 0)
            flag = gUnk_03005CF4 + 0x1C6;
        else
            flag = gUnk_03005CF4 + 0x1BA;
        v = *flag;
        one = 1;
        v &= one;
        if (v)
            sub_08028AAC(8, 9999, 9999, 0);
    }
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
struct T56Task { u32 f0,f4,f8,fC,f10,f14,f18,f1C,f20,f24; };
void sub_08055BA4(void);
void sub_0805A384(s32);
void sub_0805A350(s32);
/* [StartLinkedSceneTriggerTasks] Attempts a55BA4 task with retry allocation, then separately attempts two2A104
 * trigger-wrapper tasks configured for callbacks5A384/5A350 and modes6/8; first receives the saved task
 * pointer, second zero. Pool-full skips admissions; trigger allocations are unchecked and some argument fields
 * remain unspecified. If initial task pool is full, the saved pointer used by the first trigger is unspecified
 * in C. No completion wait. */
void sub_08055A60(void)
{
    u32 args[6];
    void (*cb)(void) = sub_08055BA4;
    struct T56Task *task = (struct T56Task *)(gUnk_03005CF4 + 0xE34);
    u32 i;
    void (*cb2)(s32);
    u8 *stack;
    struct T56Task *last;
    for (i = 0; i <= 0x1D; i++, task++) {
        if (sub_08000470(task) == 0) {
            while ((stack = sub_08001494(0x400), task->f20 = (u32)stack) == 0)
                sub_080003F0();
            task->f8 = 0x3C;
            task->fC = (u32)cb;
            task->f10 = (u32)(stack + 0x3FC);
            task->f24 = 0;
            sub_08000274(task, 0);
            last = task;
            break;
        }
    }
    {
    u32 j;
    register u32 f asm("r5");
    cb2 = sub_0805A384;
    task = (struct T56Task *)(gUnk_03005CF4 + 0xE34);
    j = 0;
    goto check;
next:
    j++;
    task++;
check:
    if (j > 29) goto third;
    f = sub_08000470(task);
    if (f != 0) goto next;
    args[3] = (u32)cb2;
    args[4] = (u32)last;
    task->f8 = 0x3C;
    task->f20 = sub_08001494(0x400);
    task->fC = (u32)sub_0802A104;
    task->f10 = task->f20 + 0x3FC;
    task->f24 = f;
    sub_08000274(task, args, 6);
    sub_080003F0();
    sub_080003F0();
third:
    cb2 = sub_0805A350;
    task = (struct T56Task *)(gUnk_03005CF4 + 0xE34);
    j = 0;
    goto check2;
next2:
    j++;
    task++;
check2:
    if (j > 29) return;
    f = sub_08000470(task);
    if (f != 0) goto next2;
    args[3] = (u32)cb2;
    args[4] = 0;
    task->f8 = 0x3C;
    task->f20 = sub_08001494(0x400);
    task->fC = (u32)sub_0802A104;
    task->f10 = task->f20 + 0x3FC;
    task->f24 = f;
    sub_08000274(task, args, 8);
    sub_080003F0();
    sub_080003F0();
    }
}
struct PositionTable56 { u32 value[5]; };
extern struct PositionTable56 positions56 asm("gUnk_080BB6D0");
extern u8 routes56[256] asm("gUnk_080BB6E4");
/* [CycleMapObjectVerticalRoute] Copies positions and256-byte route table. */
void sub_08055BA4(void)
{
    struct PositionTable56 positions = positions56;
    u8 routes[256];
    s32 i;
    u16 wait;
    u8 *p; s32 off;

    memcpy(routes, routes56, sizeof(routes));

    i = 0;
    p = routes;
    for (;;) {
        off = i * 8;
        sub_08028AAC(6, 120, (u16)positions.value[*(u32 *)(p + off)], 0);
        sub_08028D98(6, 0, -28, 10);
        wait = *(u16 *)(routes + 4 + off);
        while (wait != 0) {
            sub_080003F0();
            if (sub_080021A8() != 0) break;
            wait--;
        }
        sub_08028D98(6, 0, 28, 10);
        sub_08028AAC(6, 9999, 9999, 0);
        wait = 30;
        goto body;
        do {
            wait--;
            if (wait == 0) break;
        body:
            sub_080003F0();
        } while (sub_080021A8() == 0);
        i = (i + 1) & 31;
    }
}
void sub_08055D1C(void);
static inline u8 *find56(s32 id)
{
    u8 *p = gUnk_03005CF4 + 0x7A4;
    u32 i = 0;
    do {
        if (*(s32 *)p == id)
            return p;
        i++;
        p += 0x70;
    } while (i <= 14);
    sub_080003F0();
    return NULL;
}
/* [CreateActorType62Interaction] Actor creation and handle lookup configure+18/+1A,+3C and callback+44;
 * callback662 performs mode-dependent interaction under input/event locks. */
void sub_08055C58(void)
{
    s32 id = sub_080289C0(0x3E, 0x78, 0x60);
    u8 *p;
    u8 *q;
    void (*cb)(void);
    p = find56(id);
    if (p != NULL) {
        *(u16 *)(p + 0x18) = 8;
        *(u16 *)(p + 0x1A) = 0x1E;
        *(u32 *)(p + 0x3C) |= 0x10;
    }
    cb = sub_08055D1C;
    q = find56(id);
    if (q != NULL)
        *(void (**)(void))(q + 0x44) = cb;
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
extern u8 gS03003170_56[] asm("gUnk_03003170");
static inline void Keep55D1C(u8 *b, u32 n)
{
    s16 *px = (s16 *)(b + 0x7C);
    s32 x = *px;
    s16 *py = (s16 *)(b + 0x7E);
    s32 y = *py;
    sub_08084F9C(n);
    sub_080003F4(0x11201100);
    *px = x;
    *py = y;
}
static inline void Fade55D1C(u32 n)
{
    sub_0800CE40();
    sub_0801ABE8(6);
    while (sub_0801AAE0() == 0)
        sub_080003F0();
    sub_0800BB54();
    sub_080003F0();
    sub_080003F0();
    sub_080003F0();
    sub_080003F0();
    sub_0800CCA8();
    Keep55D1C(gS03003170_56, n);
    sub_0800CCB8();
    sub_08000420(0x514C8);
    sub_0800CE54();
    while (sub_0801AAE0() == 0)
        sub_080003F0();
}
/* [OpenModeSelectedCollectionMenu] Locks player/input and opens collection-interaction selector4 in nonzero
 * mode or3 otherwise via a fade/task-group transition preserving signed scroll coordinates. Waits transition
 * idle, temporarily changes menu/map task gates, then restores camera/task state, clears player flagbit0 and
 * ends input lock. */
void sub_08055D1C(void)
{
    {
    struct Player *p = &gUnk_03003CE0[sub_080020F4()];
    p->flags |= 1;
    }
    sub_0800D0F4();
    if (sub_0800CE30() != 0)
        Fade55D1C(4);
    else
        Fade55D1C(3);
    {
    struct Player *p = &gUnk_03003CE0[sub_080020F4()];
    p->flags &= ~1;
    }
    sub_0800D108();
}
void sub_080560D0(u32);
static inline void SpawnArgs56(u8 *state, u32 value, u32 n)
{
    u32 args[6];
    void (*cb)(u32) = sub_080560D0;
    struct T56Task *task = (struct T56Task *)(state + 0xE34);
    u32 i = 0;
    register u32 free asm("r5");
    goto check;
next:
    i++;
    task++;
check:
    if (i > 29) return;
    free = sub_08000470(task);
    if (free != 0) goto next;
    args[3] = (u32)cb;
    args[4] = value;
    task->f8 = 0x3C;
    task->f20 = sub_08001494(0x400);
    task->fC = (u32)sub_0802A104;
    task->f10 = task->f20 + 0x3FC;
    task->f24 = free;
    sub_08000274(task, args, n);
    sub_080003F0();
    sub_080003F0();
}
/* [StartFlagSelectedSceneTrigger] Reads scene+38 bits0..3 in sequence to choose value0/2/4/6/8 and trigger
 * mode6/7/8/9/10 for callback560D0. Attempts a2A104 wrapper from30 slots with unchecked0x400 stack allocation,
 * yields twice after startup, then restores screen and waits idle when permitted. Full pool skips admission;
 * no callback completion wait. */
void sub_08055E74(void)
{
    u8 *state = (u8 *)gUnk_03005CF4;
    u32 bits;
    u32 a, b, c, d;
    a = 1; bits = *(u32 *)(state + 0x38); a &= bits; if (a) a = 1;
    b = bits & 2; if (b) b = 1;
    c = bits & 4; if (c) c = 1;
    d = bits & 8; if (d) d = 1;
    if (!a)
        SpawnArgs56(state, 0, 6);
    else if (!b)
        SpawnArgs56(state, 2, 7);
    else if (!c)
        SpawnArgs56(state, 4, 8);
    else if (!d)
        SpawnArgs56(state, 6, 9);
    else
        SpawnArgs56(state, 8, 10);
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
}
static inline void SpawnArgsG56(u32 value, u32 n)
{
    u32 args[6];
    void (*cb)(u32) = sub_080560D0;
    struct T56Task *task = (struct T56Task *)((u8 *)gUnk_03005CF4 + 0xE34);
    u32 i = 0;
    register u32 free asm("r5");
    goto check;
next:
    i++;
    task++;
check:
    if (i > 29) return;
    free = sub_08000470(task);
    if (free != 0) goto next;
    args[3] = (u32)cb;
    args[4] = value;
    task->f8 = 0x3C;
    task->f20 = sub_08001494(0x400);
    task->fC = (u32)sub_0802A104;
    task->f10 = task->f20 + 0x3FC;
    task->f24 = free;
    sub_08000274(task, args, n);
    sub_080003F0();
    sub_080003F0();
}
/* [AdvanceFourActorPlacementTriggers] Selectors0/2/4/6 attempt spatial-monitor tasks with own callback next
 * even selector and progression mode7/8/9/10, then enqueue selectors1/3/5/7. Odd selectors place actors7..10
 * at x256/384/512/608,y216 and set scene+0x38 bits0..3. Selector8 queues9; selector9 requests three effect0x29
 * spawns near(672,296), plays0x17B and positions actor11. Monitor pool30 full skips;0x400 stack allocation
 * unchecked, request record contains unspecified fields. Queue admission does not guarantee callbacks. Other
 * selectors return. */
void sub_080560D0(u32 arg0)
{
    u8 *state;
    register u32 bit asm("r1");
    switch (arg0) {
    case 0:
        SpawnArgsG56(2, 7);
        sub_08068820(sub_080560D0, 1, 0);
        break;
    case 1:
        sub_08028AAC(7, 0x100, 0xD8, 0);
        state = (u8 *)gUnk_03005CF4;
        bit = 1;
        goto set;
    case 2:
        SpawnArgsG56(4, 8);
        sub_08068820(sub_080560D0, 3, 1);
        break;
    case 3:
        sub_08028AAC(8, 0x180, 0xD8, 0);
        state = (u8 *)gUnk_03005CF4;
        bit = 2;
        goto set;
    case 4:
        SpawnArgsG56(6, 9);
        sub_08068820(sub_080560D0, 5, 2);
        break;
    case 5:
        sub_08028AAC(9, 0x200, 0xD8, 0);
        state = (u8 *)gUnk_03005CF4;
        bit = 4;
        goto set;
    case 6:
        SpawnArgsG56(8, 10);
        sub_08068820(sub_080560D0, 7, 3);
        break;
    case 7:
        sub_08028AAC(10, 0x260, 0xD8, 0);
        state = (u8 *)gUnk_03005CF4;
        bit = 8;
    set:
        *(u32 *)(state + 0x38) |= bit;
        break;
    case 8:
        sub_08068820(sub_080560D0, 9, 4);
        break;
    case 9: {
        u16 wait;
        sub_08073E2C(0x2A000, 0x12800, 0x29, 1);
        wait = 4;
        goto body;
        do {
            wait--;
            if (wait == 0) break;
        body:
            sub_080003F0();
        } while (sub_080021A8() == 0);
        { s32 x = 0x29800; s32 y = 0x12800; asm("" : "+r"(x), "+r"(y)); sub_08073E2C(x, y, 0x29, 1); }
        sub_08073E2C(0x2A800, 0x12800, 0x29, 1);
        if (!(gUnk_030027D0 & 0x20))
            sub_08006D08(0x17B);
        sub_08028AAC(11, 0x2A0, 0x128, 0);
        break;
    }
        }
}
/* [ResetEnemiesFollowingOptionalReveal] Full-screen-menu predicate gates reveal dispatch and idle wait; all
 * following audio/enemy updates still execute when reveal skipped. */
void sub_080563F0(void)
{
    struct E2E0a *p;
    u32 i;
    u32 one;
    u32 z;
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
    SetMode53A80(0xB);
    Clr53A80(gP030056F4);
    sub_08019F04();
}
/* [RestoreEnemiesAfterOptionalReveal] Full-screen-menu predicate gates reveal dispatch and idle wait; all
 * following audio/enemy updates still execute when reveal skipped. */
void sub_08056494(void)
{
    struct E2E0a *p;
    u32 i;
    u32 one;
    u32 z;
    if (sub_0800CC98() == 0) {
        switch (sub_0801AB24()) {
        case 0:
            sub_080576A8();
            break;
        case 1:
            sub_0801AB50(6);
            break;
        case 2:
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0)
            sub_080003F0();
    }
    SetMode53A80(0xB);
    Clr53A80(gP030056F4);
    sub_08019F04();
}
struct Scene56 { s32 x; s32 y; u32 lo; u32 hi; s32 a; s32 b; u32 wait; };
extern struct Scene56 scenes56[] asm("gUnk_084B1D40");
s32 sub_08021FE0(void *, s32 *, s32 *, s32 *);
static inline void Walk56(u32 x, u32 y, u32 a, u32 b)
{
    u32 pos[2];
    u32 result;
    u32 packed;
    u8 *entry;
    a <<= 16;
    result = 0;
    pos[0] = x << 8;
    pos[1] = y << 8;
    b <<= 16;
    packed = (a >> 16) | b;
    entry = (u8 *)&gUnk_03003CE0[sub_080020F4()];
    while (sub_08021FE0(entry + PLAYER_FIELD(0x8C), pos, &result, &packed) == 0)
        sub_080003F0();
}
/* [RunRepeatingRegionDamage] Waits until local player intersects table-selected rectangle, calls29CEC with
 * table damage/action and setup1, waits table count with21A8 earlybreak, then attempts to start another
 * instance for same index. New task allocation retries; full30-slot pool ends repetition. No table-index
 * bounds validation or guaranteed damage application. */
void sub_08056538(s32 arg0)
{
    u16 wait;
    Walk56(scenes56[arg0].x, scenes56[arg0].y, (u16)scenes56[arg0].lo, (u16)scenes56[arg0].hi);
    sub_08029CEC(scenes56[arg0].a, scenes56[arg0].b, 1);
    for (wait = scenes56[arg0].wait; wait != 0; wait--) {
        sub_080003F0();
        if (sub_080021A8() != 0)
            break;
    }
    spawn56(sub_08056538, arg0);
}
struct Spot56 { s32 x; s32 y; u32 lo; u32 hi; u32 dx; u32 dy; };
extern struct Spot56 spots56[] asm("gUnk_084B1D78");
static inline s32 Walk98(u32 x, u32 y, u32 a, u32 b)
{
    u32 pos[2];
    u32 result;
    u32 packed;
    u8 *entry;
    a <<= 16;
    result = 0;
    pos[0] = x << 8;
    pos[1] = y << 8;
    b <<= 16;
    packed = (a >> 16) | b;
    entry = (u8 *)&gUnk_03003CE0[sub_080020F4()];
    while (sub_08021FE0(entry + PLAYER_FIELD(0x8C), pos, &result, &packed) == 0 ||
           !(*(u16 *)(entry + PLAYER_FIELD(0x14)) & 1)) {
        if (sub_08058608()) return 0;
        sub_080003F0();
    }
    return 0;
}
/* [RunRegionPlayerTransfer] Waits table-selected player intersection plus player+0x14 mask0x1, with58608 break
 * from wait. If CCCC()!=1, sets player flags1/2, moves local player to tabledestination over90 frames, clears
 * flags and restarts same indexed task. CCCC()==1 exits without transfer/restart; helper return itself does
 * not prove intersection if break predicate fired. */
void sub_0805664C(s32 arg0)
{
    Walk98(spots56[arg0].x, spots56[arg0].y, (u16)spots56[arg0].lo, (u16)spots56[arg0].hi);
    if (sub_0800CCCC() != 1) {
    { struct Player *p = &gUnk_03003CE0[sub_080020F4()]; p->flags |= 1; }
    sub_0800D0F4();
    { struct Player *p = &gUnk_03003CE0[sub_080020F4()]; p->flags |= 2; }
    sub_08067D74();
    if (!(gUnk_030027D0 & 0x20))
        sub_08006D08(0x24);
    sub_08028AAC(0, (u16)spots56[arg0].dx, (u16)spots56[arg0].dy, 0x5A);
    { struct Player *p = &gUnk_03003CE0[sub_080020F4()]; p->flags &= ~2; }
    sub_08067D74();
    { struct Player *p = &gUnk_03003CE0[sub_080020F4()]; p->flags &= ~1; }
    sub_0800D108();
    spawn56(sub_0805664C, arg0);
    }
}
struct StatePlayer567D4 { u8 pad[PLAYER_FIELD(0x11E)]; u16 state; u8 tail[PLAYER_SIZE - PLAYER_FIELD(0x120)]; };
extern struct StatePlayer567D4 statePlayers567D4[] asm("gUnk_03003CE0");
struct Item567D4 { u16 item, kind; u8 rest[12]; };
struct Inv567D4 { u8 pad[SAVE_FIELD(0x150)]; struct Item567D4 slots[25]; };
extern struct Inv567D4 *inv567D4 asm("gUnk_030034E0");
struct Gate567D4 { u32 x, y, w, h, item, kind, need, flag, bitflag, param, event; };
extern struct Gate567D4 gates567D4[] asm("gUnk_084B23A8");
extern u8 playerX567D4[] asm("gUnk_03003D6C");
extern u8 playerY567D4[] asm("gUnk_03003D70");
void callback56CB4(u32) asm("sub_08056CB4");
void callback5990C56(u32) asm("sub_0805990C");
static inline s32 TestBit567D4(u32 key)
{
    u32 byte;
    u8 *flags;
    byte = key >> 3;
    key &= 7;
    if (sub_0800CE30() != 0)
        flags = gUnk_03005CF4 + 0x1C3;
    else
        flags = gUnk_03005CF4 + 0x1B7;
    return (flags[byte] >> key) & 1;
}
static inline s32 TestFlag567D4(u32 key)
{
    return (*(u32 *)(gUnk_03005CF4 + 0x38) & (1 << key)) != 0;
}
static inline s32 Done567D4(s32 id)
{
    if (gates567D4[id].bitflag != 0)
        return TestBit567D4(gates567D4[id].flag);
    else
        return TestFlag567D4(gates567D4[id].flag);
}
/* Both arms load into the inline return value, so the gUnk_03005CF4 PRE load lands between the
   byte load and the copy into hh, like ROM. */
static inline u8 Status567D4(void)
{
    if (sub_0800CE30() != 0)
        return *(u8 *)(gUnk_03005CF4 + 0x1C1);
    else
        return *(u8 *)(gUnk_03005CF4 + 0x1B5);
}
/* Inline arguments compute the item and need addresses before any of the loads. */
static inline void Remove567D4(u32 item, u32 kind, u32 count)
{
    u32 i;
    for (i = 0; i <= 24; i++) {
        if (inv567D4->slots[i].item == item && inv567D4->slots[i].kind == kind) {
            /* Extra pre-combine operations keep loop.c from hoisting 0x150. */
            count = -(-count + 1);
            /* This grouping preserves the store weights for register allocation. */
            do {
                inv567D4->slots[i].item = 0;
                inv567D4->slots[i].kind = 0;
            } while (0);
            if (count == 0)
                break;
        }
    }
}
static inline void Wait567D4(void)
{
    u16 wait;
    for (wait = 1; wait != 0; wait--) {
        sub_080003F0();
        if (sub_080021A8() != 0)
            break;
    }
}
/* [RunInventoryGateTrigger] Waits for local player to leave and re-enter configured rectangle, counts required
 * item ID/kind across25inventory slots, arbitrates activation through link callback56CB4, consumes matching
 * inventory entries, sets configured completion flag and dispatches configured event. Exact map/quest identity
 * is not claimed. This C remains a NONMATCHING draft; the role is independently anchored by original ASM. */
void sub_080567D4(s32 id)
{
    u32 hw, hh, x, y, n;
    s32 ret;
    u8 *flags;
    struct StatePlayer567D4 *players = statePlayers567D4;
    if (gates567D4[id].bitflag != 0) {
        u32 key = gates567D4[id].flag;
        u32 byte = key >> 3;
        u8 *fl;
        key &= 7;
        if (sub_0800CE30() != 0) {
            fl = gUnk_03005CF4 + 0x1C3;
            ret = (fl[byte] >> key) & 1;
        } else {
            fl = gUnk_03005CF4 + 0x1B7;
            ret = (fl[byte] >> key) & 1;
        }
    } else
        ret = TestFlag567D4(gates567D4[id].flag);
    if (ret)
        goto already;
    for (;;) {
        hw = gates567D4[id].w >> 1;
        hh = gates567D4[id].h >> 1;
        {
            u8 *xbase = playerX567D4;
            u32 ybase = (u32)playerY567D4;
#ifndef REGION_JP
            /* Keep the address live before the wait; combine removes this identity. */
            ybase = -(-ybase + 1) + 1;
#endif
            do {
                Wait567D4();
                x = *(s32 *)(xbase + sub_080020F4() * PLAYER_SIZE) >> 8;
                y = *(s32 *)(ybase + sub_080020F4() * PLAYER_SIZE) >> 8;
            } while (x >= gates567D4[id].x - hw && x <= gates567D4[id].x + hw
                  && y >= gates567D4[id].y - hh && y <= gates567D4[id].y + hh);
        }
        do {
            Wait567D4();
            x = *(s32 *)(playerX567D4 + sub_080020F4() * PLAYER_SIZE) >> 8;
            /* The Y base goes through a pointer local, which puts it in r7 like ROM. */
            flags = playerY567D4;
            y = *(s32 *)(flags + sub_080020F4() * PLAYER_SIZE) >> 8;
        } while (x < gates567D4[id].x - hw || x > gates567D4[id].x + hw
              || y < gates567D4[id].y - hh || y > gates567D4[id].y + hh);
        ret = sub_0800CCCC();
        if (ret == 1)
            return;
        ret = Done567D4(id);
        if (ret)
            return;
        {
            /* Count-only locals; the removal below uses its own inline parameters. */
            u32 item = gates567D4[id].item;
            u32 kind = gates567D4[id].kind;
            u32 j;
            n = 0;
            for (j = 0; j <= 24; j++) {
                struct Item567D4 *s = &inv567D4->slots[j];
                if (s->item == item && s->kind == kind)
                    n++;
            }
        }
        if (n >= gates567D4[id].need) {
            /* The player index reuses hw, which keeps it in r8. */
            hw = sub_080020F4();
            sub_08068070((u32)callback56CB4, hw);
            do {
                Wait567D4();
                hh = Status567D4();
            } while ((s32)hh <= 7);
            if ((hh & 3) != hw)
                return;
            ret = Done567D4(id);
            if (ret) {
                if (sub_0800CE30() != 0)
                    *(u8 *)(gUnk_03005CF4 + 0x1C1) = 0;
                else
                    *(u8 *)(gUnk_03005CF4 + 0x1B5) = 0;
                return;
            }
            sub_08068070((u32)sub_0805A43C, 0);
            ret = 5;
            players[sub_080020F4()].state = ret;
            Remove567D4(gates567D4[id].item, gates567D4[id].kind, gates567D4[id].need);
            ret = gates567D4[id].flag;
            if (gates567D4[id].bitflag != 0)
                sub_08068070((u32)callback5990C56, ret);
            else
                sub_08068070((u32)sub_08059954, ret);
            sub_08068820(sub_0805A474, gates567D4[id].event + 5, gates567D4[id].param);
            return;
        }
        if (!(gUnk_030027D0 & 0x20))
            sub_08006D08(0x61);
        ret = 6;
        players[sub_080020F4()].state = ret;
    }
already:
    sub_08028AAC(gates567D4[id].event + 5, 0x270F, 0x270F, 0);
}


/* [ArbitrateInventoryGateActivation] Returns for nonzero local player ID; status>7 guard follows. */
void sub_08056CB4(u32 value)
{
    u8 *base;
    if (sub_080020F4() != 0)
        return;
    if (sub_0800CE30())
        base = (u8 *)gUnk_03005CF4 + 0x1C1;
    else
        base = (u8 *)gUnk_03005CF4 + 0x1B5;
    {
        s32 check = *base;
        if (check > 7)
            return;
    }
    value += 8;
    sub_08068070(sub_0805A43C, value);
    value = (u8)value;
    if (sub_0800CE30())
        base = (u8 *)gUnk_03005CF4 + 0x1C1;
    else
        base = (u8 *)gUnk_03005CF4 + 0x1B5;
    *base = value;
}
/* [StopSceneControllerAndFreeState] Queries the task at current scene state+0x1794. If scheduled, requests
 * termination with 003A8, then waits on scheduler signal 1 until that control is no longer scheduled. Frees
 * the current global scene-state pointer and clears 03005CF4 to zero. The global pointer is reloaded after
 * waits and again for the free; this is not a captured-pointer cleanup routine. It does not cancel the scene
 * callback/object pools or independently free all other scene-owned allocations, and it assumes the
 * scene-state pointer is valid when computing the embedded control. */
void sub_08056D2C(void)
{
    if (sub_08000470(gUnk_03005CF4 + 0x1794) != 0) {
        sub_080003A8(gUnk_03005CF4 + 0x1794);
        while (sub_08000470(gUnk_03005CF4 + 0x1794) != 0)
            sub_080003F0();
    }
    sub_08001538(gUnk_03005CF4);
    gUnk_03005CF4 = 0;
}
extern s32 sub_08019FA8();
struct Bits56D80 { u16 x0 : 7, x : 9; u16 y0 : 3, y : 9, y1 : 4; u8 f : 6; };
/* [IsPlayerWithinRangeWithFreeSpawnSlot] Returns 0 unless HasFreeEnemySpawnRequestSlot. Then, for each
 * connected player (LinkCountConnectedPlayers), skips players whose +0x148 record byte has 0x20 or whose flags
 * +0x30 have 0x2000, and returns 1 when |pos.x - x| < rx and |pos.y - y| < ry for that record's coordinates;
 * otherwise 0. */
u32 sub_08056D80(s16 *pos, u16 rx, u16 ry)
{
    u32 n = sub_08002164();
    u32 found = 0;
    u32 i;
    u8 f;
    if (sub_08019FA8() == 0)
        return 0;
    for (i = 0; i < n; i++) {
        u8 *p = (u8 *)&gUnk_03003CE0[i];
        struct Bits56D80 *b = *(struct Bits56D80 **)(p + PLAYER_FIELD(0x148));
        s32 d;
        s32 e;
        f = b->f;
        if (f & 0x20)
            continue;
        if (*(u32 *)(p + PLAYER_FIELD(0x30)) & 0x2000)
            continue;
        {
            u32 bx = b->x;
            u32 by = b->y;
            d = pos[0] - bx;
            if (d < 0)
                d = -d;
            if (d >= rx)
                continue;
            e = pos[1] - by;
            if (e < 0)
                e = -e;
            if (e < ry) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
/* [MarkSceneEncounterFinished] ORs 0x8 into scene-state flags halfword +4.
 * TryEnqueueSingleChunkSceneEncounterFinishedNotification documents that the link receiver calls this for tags
 * 0x93 and 0xAF, and the enemy-task normal-exit branch in sub_0801801C calls it directly. sub_0808F088 calls
 * it instead of spawning its encounter actors when the encounter's event flag is already set. */
void sub_08056E24(void)
{
    gGameState->flags |= 8;
}
/* [ClearSceneEncounterFinished] Clears bit 3 (mask 0xFFF7) of scene-state flags halfword +4, preserving other
 * bits. Inverse of MarkSceneEncounterFinished. */
void sub_08056E38(void) {
    M2C_FIELD(gUnk_03005CF4, u16 *, 4) = (u16) (0xFFF7 & M2C_FIELD(gUnk_03005CF4, u16 *, 4));
}
/* [IsSceneEncounterFinished] Returns bit 3 of scene-state flags halfword +4 as 0 or 1 (the bit
 * MarkSceneEncounterFinished sets). src/code_08021DC4.c encounter loops run `while (!((flags >> 3) & 1))` on
 * the same bit. */
s32 sub_08056E50(void) {
    return ((u16) M2C_FIELD(gUnk_03005CF4, u16 *, 4) >> 3) & 1;
}
/* [MarkSceneAreaChangeRequested] Sets bit 4 in scene flags halfword +4. */
void sub_08056E64(void)
{
    gGameState->flags |= 0x10;
}
/* [ClearSceneAreaChangeRequest] Applies 0xFFEF to the scene flags halfword, clearing bit 4. */
void sub_08056E78(void) {
    M2C_FIELD(gUnk_03005CF4, u16 *, 4) = (u16) (0xFFEF & M2C_FIELD(gUnk_03005CF4, u16 *, 4));
}
/* [IsSceneAreaChangeRequested] Extracts bit 4 of the scene flags halfword at +4. */
s32 sub_08056E90(void) {
    return ((u16) M2C_FIELD(gUnk_03005CF4, u16 *, 4) >> 4) & 1;
}
/* [CancelChaosDomainPortalTask] Tests scheduling of the embedded scene task control at +0x17E4 and cancels it
 * at line 1221 only when scheduled. */
void sub_08056EA4(void) {
    if (sub_08000470(gUnk_03005CF4 + 0x17E4) != 0) {
        sub_080003A8(gUnk_03005CF4 + 0x17E4);
    }
}
struct Ent6ED0 { u32 a, b, c, d; u32 task[2]; u32 f18; void (*f1C)(); u32 f20; u32 pad[3]; u32 f30; u32 f34; };
struct GS6ED0 { u8 pad[0x1D34]; struct Ent6ED0 ents[5]; };
extern struct GS6ED0 *gs6ED0 asm("gUnk_03005CF4");
extern void sub_0805A6B8();
/* [StartDelayedTwoArgumentCallback] Finds an unscheduled slot among five 0x38-byte callback records at scene
 * state +0x1D34. Stores the callback address, two arguments and wait-count threshold in fields +0/+4/+8/+0xC,
 * configures the embedded task at +0x10 for sub_0805A6B8 with a 0x400-byte stack and scheduling-order key
 * 0x46, then starts it with the record pointer. Returns without scheduling if all five slots are busy.
 * Stack-allocation failure and callback-pointer validity are not checked. */
void sub_08056ED0(u32 a, u32 b, u32 c, u32 d)
{
    u32 i;
    u32 r;
    struct Ent6ED0 *e;
    u32 mem;
    i = 0;
    while (1) {
        if (i > 4) return;
        r = sub_08000470((u32)gs6ED0->ents[i].task);
        if (r == 0) break;
        i++;
    }
    e = &gs6ED0->ents[i];
    e->a = a;
    e->b = b;
    e->c = c;
    e->d = d;
    e->f1C = sub_0805A6B8;
    mem = (u32)sub_08001494(0x400);
    e->f30 = mem;
    e->f20 = mem + 0x3FC;
    e->f18 = 0x46;
    e->f34 = r;
    sub_08000274(e->task, e);
}
/* [IsEnemyActivationGateSet] Returns bit 5 as 0 or 1 in the scene flags halfword +4. */
s32 sub_08056F78(void) {
    return ((u16) M2C_FIELD(gUnk_03005CF4, u16 *, 4) >> 5) & 1;
}
/* [ClearSceneEnemyActivationGate] Clears bit 5 with mask 0xFFDF in the scene flags halfword +4. */
void sub_08056F8C(void) {
    M2C_FIELD(gUnk_03005CF4, u16 *, 4) = (u16) (0xFFDF & M2C_FIELD(gUnk_03005CF4, u16 *, 4));
}
/* [SetSceneEnemyActivationGate] Sets bit 5 with mask 0x20 in the scene flags halfword +4. */
void sub_08056FA4(void)
{
    gGameState->flags |= 0x20;
}
/* [SelectSceneMapAreaDestinationWithWindowHide] u16/u16 wrapper calls 26CD0 with third argument 0. That mode
 * requests map-update stop and window-hide/wait 5768C before selecting the scene destination record and
 * storing map-set/area fields. It inherits the selector unchecked table/index domains and does not itself load
 * map graphics. WindowHide describes the requested transition mode; competing controller requests can affect
 * the rendered route. */
void sub_08056FB8(u16 arg0, u16 arg1) {
    sub_08026CD0(arg0, arg1, 0);
}
/* [SetSceneObjectCompletionGate] Sets bit 6 with mask 0x40 in scene flags halfword +4. */
void sub_08056FCC(void)
{
    gGameState->flags |= 0x40;
}
/* [ClearSceneObjectCompletionGate] Clears bit 6 with mask 0xFFBF in scene flags halfword +4. */
void sub_08056FE0(void) {
    M2C_FIELD(gUnk_03005CF4, u16 *, 4) = (u16) (0xFFBF & M2C_FIELD(gUnk_03005CF4, u16 *, 4));
}
/* [IsSceneObjectCompletionGated] Returns bit 6 as 0 or 1 in scene flags halfword +4. */
s32 sub_08056FF8(void) {
    return ((u16) M2C_FIELD(gUnk_03005CF4, u16 *, 4) >> 6) & 1;
}
/* [CountSavedNormalLevelClears] Reads the saved-data word at +4 and counts its bits 0..22 at lines 1288-1295. */
s32 sub_0805700C(void)
{
  s32 var_r2;
  s8 *new_var2;
  s8 *new_var;
  u32 var_r1;
  var_r2 = 0;
  var_r1 = 0;
  new_var2 = (new_var = ((s8 *) gUnk_03004210) + 4);
  do
  {
    if (((1 << var_r1) & (*((s32 *) new_var2))) != 0U)
    {
      var_r2 += 1;
    }
    var_r1 += 1;
  }
  while (var_r1 <= 0x16U);
  return var_r2;
}
/* [CountAdvancedLevelRangeClears] Reads saved-data word +0xC and counts only bits 10..19 at lines 1304-1307. */
u16 sub_08057038(void)
{
    u32 count = 0;
    u32 i = 10;
    u32 *p = (u32 *)gUnk_03004210;
    u32 one = 1;
    u32 bits = p[3];
    for (; i <= 19; i++)
        if ((one << i) & bits)
            count++;
    return count;
}
/* [DoesBoxOverlapCollidableSceneObject] Returns 0 when the active-object mask scene state +0x54 is empty.
 * Otherwise, for each of the 15 scene object records at +0x7A4 whose mask bit is set and whose record flags
 * +0x3C contain 0x10, calls TestFixedPointAxisAlignedBoxOverlap(arg, record+8, size 0x80010, record+0x18), and
 * returns 1 on the first overlap, else 0. */
u32 sub_08057068(void *arg)
{
    u8 *entry;
    u32 data;
    u32 i;
    if (*(u32 *)((u8 *)gUnk_03005CF4 + 0x54) == 0)
        return 0;
    entry = (u8 *)gUnk_03005CF4 + 0x7A4;
    data = 0x80010;
    for (i = 0; i <= 14; i++, entry += 0x70) {
        u8 *state = (u8 *)gUnk_03005CF4;
        u32 flag = 1 << i;
        if ((*(u32 *)(state + 0x54) & flag) && (*(u32 *)(entry + 0x3C) & 0x10)) {
            if (sub_08021FE0(arg, entry + 8, &data, entry + 0x18))
                return 1;
        }
    }
    return 0;
}
/* [CancelSceneCallbackAndObjectTasks] Visits 30 scene callback controls at state+0xE34 and requests
 * termination for each scheduled record. A nonzero argument additionally visits 30 controls at state+0x12E4;
 * it always visits 15 object records at state+0x7A4 with 0x70-byte stride and cancels their embedded task
 * at+0x48. Finally clears 03005CF0. There is no scheduler wait, state-object free or exclusion of the current
 * task in these loops. Other embedded controls, including the scene controller at+0x1794, the 32-record pool
 * at+0x1834 and delayed callbacks at+0x1D34, are outside the traversed ranges. The argument therefore expands
 * one specific bank rather than promising all scene tasks are stopped. */
void sub_080570DC(u32 all)
{
    extern u32 gUnk_03005CF0;
    u8 *entry = (u8 *)gUnk_03005CF4 + 0xE34;
    u32 i;
    i = 0;
    do {
        if (sub_08000470((u32)entry))
            sub_080003A8((u32)entry);
        i++;
        entry += 0x28;
    } while (i <= 29);
    if (all) {
        entry = (u8 *)gUnk_03005CF4 + 0x12E4;
        i = 0;
    do {
            if (sub_08000470((u32)entry))
                sub_080003A8((u32)entry);
            i++;
            entry += 0x28;
        } while (i <= 29);
    }
    {
    u8 *objects = (u8 *)gUnk_03005CF4 + 0x7A4;
    i = 0;
    do {
        u8 *task = objects + 0x48;
        if (sub_08000470((u32)task))
            sub_080003A8((u32)task);
        i++;
        objects += 0x70;
    } while (i <= 14);
    }
    gUnk_03005CF0 = 0;
}
/* [ClearEnemySpawnSlotStates] Loops through 20 groups and five slots, zeroing scene+0x1C8+j+i*5 at lines
 * 1367-1372. */
void sub_08057170(void)
{
    u32 i, j;
    for (i = 0; i < 20; i++)
        for (j = 0; j < 5; j++) {
            u8 *base = (u8 *)gUnk_03005CF4;
            u32 index = j + i * 5;
            base += 0x1C8;
            base += index;
            *base = 0;
        }
}
