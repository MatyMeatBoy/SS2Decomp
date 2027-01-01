/*
 * Japanese (AU2J) functions with no same-shaped, same-position EU counterpart.
 *
 * Built only by the regional reconstruction (make REGION=jp compare); the EU
 * build never compiles this directory. Symbols named jp_sub_XXXXXXXX and
 * jp_gUnk_XXXXXXXX are Japanese ROM/RAM addresses: the regional builder places
 * each jp_sub_ definition at its address and resolves the references. Plain EU
 * names are used only for helpers at the same address with the same code in both
 * ROMs (StartTask, TaskWaitForSignal1, ExtractQuotientAndStoreRemainder,
 * HeapAllocate, LinkGetLocalPlayerId).
 *
 * Japanese player records are 0x154 bytes with the flags word at +0x38 (EU 0x14C
 * and +0x30); enemy records are 0x454 bytes (EU 0x2E0).
 */
#include "global.h"

struct JpPlayer { u8 pad0[0x38]; u32 flags; u8 pad3C[0x154 - 0x3C]; };

extern u8 jpPlayers[] asm("jp_gUnk_03003D80");
extern struct JpPlayer jpPlayerArray[] asm("jp_gUnk_03003D80");
extern u8 jpDialogueTaskUsed asm("jp_gUnk_03005E2C");
extern u8 *jpDialogueTaskPool asm("jp_gUnk_03005E28");
extern u32 jpDialogueRowIndex asm("jp_gUnk_03003510");
extern u32 jpLinkQueueCount asm("jp_gUnk_030063F8");
extern u8 *jpLinkQueue asm("jp_gUnk_030063C0");
extern u8 *jpEnemies asm("jp_gUnk_030057B4");
extern u32 jpDigitDivisors[] asm("jp_gUnk_084F98D8");

extern void jpBeginLocalPlayerEventLock(void) asm("jp_sub_0800CA44");
extern void jpEndLocalPlayerEventLock(void) asm("jp_sub_0800CA58");
extern u32 jpIsWorldTaskSuspendRequested(void) asm("jp_sub_0800C748");
extern void jpTurnSceneEntityTowardEntity(u32, u32) asm("jp_sub_08029548");
extern void jpRestoreSceneEntityFacingGradually(u32) asm("jp_sub_0802983C");
extern u32 jpStartTextWindowTask(u32, u32, u32, u32) asm("jp_sub_0805DDF0");
extern u32 jpStartFixedLayoutDialogueTask(u32, u32, u32, u32, s32, u32) asm("jp_sub_0805E608");
extern void jpTaskDialogueScriptWindow(void) asm("jp_sub_0805E8E4");
extern u32 jpDialogueStateIsComplete(u32) asm("jp_sub_0805F820");
extern u32 jpIsAnyTextWindowSlotUsed(void) asm("jp_sub_0805F8B4");
extern void jpCloseUsedDialogueWindowsAndWait(void) asm("jp_sub_0805F8E0");
extern u32 jpIsAnyDialogueTaskSlotUsed(void) asm("jp_sub_0805FA94");
extern void jpInitSpriteResourceDescriptor(void *, u32, u32, u32, u32) asm("jp_sub_08065784");
extern u32 jpResolveMainResourceById(u32) asm("jp_sub_08006D98");
extern u32 jpExperienceTable[] asm("jp_gUnk_08495544");
extern void jpPlayPlayerLevelUpEffect(void *) asm("jp_sub_08061FB0");
extern u32 jpPlayerPosition asm("jp_gUnk_03003E14");
extern s32 jpSceneState asm("jp_gUnk_03005DB4");
extern s32 jpTestFixedPointAxisAlignedBoxOverlap(void *, void *, void *, void *) asm("jp_sub_08021EF0");
extern void sub_0800035C(void);
extern u32 sub_08000498(s32 *, u32);

/* [StartDialogueTaskAtLayout] Unreferenced in the Japanese ROM; same code as USA usa_sub_0805E02C. Like EU
 * StartFixedLayoutDialogueTask, but the window position and size are arguments (height scaled by 13/8) and
 * the stack is 0x1000 bytes without a retry loop. The row-table pointer stored at task+0x64 for modes
 * 2/3/4/7 is computed from four locals that the original never initialises; other modes leave task+0x64
 * unwritten. */
u8 *jp_sub_0805E734(u8 x, u8 y, u8 width, u8 height, s32 duration, u32 resource, u16 *mode)
{
    u8 *task;
    u8 *rows2, *rows3, *rows4, *rows7;
    u32 index;
    u32 counter;
    u32 flags;
    u32 bit;
    register s32 found asm("r0");
    void *memory;
    u32 zero;
    u32 two;
    u8 *address;
    u16 *cursor;

    counter = 0;
    flags = jpDialogueTaskUsed;
    bit = 1;
    do {
        if (((s32)flags >> counter & bit) == 0) { found = counter; goto slot_found; }
        found = counter + 1;
        counter = (u8)found;
    } while (counter <= 3);
    found = 255;
slot_found:
    index = (u8)found;
    if (index == 0xFF)
        return 0;
    task = jpDialogueTaskPool + index * 0x88;
    {
        u8 *slot = task + 0x70;
        zero = 0;
        *slot = index;
    }
    *(u32 *)(task + 0x28) = jpStartTextWindowTask(x, y, width, (u8)(height * 13 >> 3));
    if (duration == -2)
        jpInitSpriteResourceDescriptor(task + 0x2C, 0x50002, 0, 0x80000000, zero);
    if (*(u32 *)(task + 0x28) == 0)
        return 0;
    address = task + 0x69;
    two = 2;
    *address = two;
    {
        u8 next = y + 1;
        task[0x6A] = next;
    }
    task[0x68] = two;
    *(u32 *)(task + 0x60) = jpResolveMainResourceById(resource);
    cursor = (u16 *)(task + 0x6C);
    *cursor++ = zero;
    *cursor = zero;
    *(u32 *)(task + 0x74) = 1;
    cursor += 11;
    *(s32 *)cursor = duration;
    cursor -= 2;
    *cursor = zero;
    cursor -= 4;
    *cursor++ = zero;
    *cursor++ = zero;
    *cursor++ = zero;
    *cursor = zero;
    switch (*mode) {
    case 2: *(u8 **)(task + 0x64) = rows2 + jpDialogueRowIndex * 62; break;
    case 4: *(u8 **)(task + 0x64) = rows4 + jpDialogueRowIndex * 62; break;
    case 3: *(u8 **)(task + 0x64) = rows3 + jpDialogueRowIndex * 62; break;
    case 7: *(u8 **)(task + 0x64) = rows7 + jpDialogueRowIndex * 62; break;
    }
    *(void **)(task + 0xC) = jpTaskDialogueScriptWindow;
    *(u32 *)(task + 0x24) = 0;
    memory = sub_08001494(0x1000);
    *(void **)(task + 0x20) = memory;
    *(void **)(task + 0x10) = (u8 *)memory + 0xFFC;
    *(u32 *)(task + 8) = 0x15;
    *(u32 *)(task + 0) = 0;
    *(u32 *)(task + 0x18) = 0;
    sub_08000274(task, task);
    jpDialogueTaskUsed |= 1 << task[0x70];
    return task;
}

