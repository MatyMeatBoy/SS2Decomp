#include "global.h"
extern void sub_0800224C();

void sub_08066898(void);
void sub_08067AFC(void);
extern void sub_08066720();
extern u8 *sub_08002118();
void sub_08064E14(void);
void sub_0806690C(u32 peer);
void sub_08065A1C(u32 a, s32 frames);
extern u32 sub_08001638(u32 size);
extern void sub_0806335C(void);
extern M2C_UNK sub_08000274_task(void *) __asm__("sub_08000274");

extern s32 gUnk_03006030;

/* [SetFixedSpriteScale] Stores the low-halfword supplied sprite scale at descriptor +0x2C and clears signed
 * pulse step +0x2E plus upper/lower scale bounds +0x30/+0x32. With step zero, existing pulse-draw helpers
 * retain this scale instead of advancing the oscillator. Does not draw, alter palette/remap data or initialize
 * a new sprite resource. */
void sub_080659B0(void *arg0, s16 arg1)
{
  s8 *new_var;
  s8 *new_var2;
  int new_var3;
  new_var3 = 0;
  new_var = (s8 *) arg0;
  *((s16 *) (new_var + 0x2C)) = arg1;
 do { new_var2 = new_var + 0x30; } while (0);
  if (1)
  {
    *((s16 *) new_var2) = 0;
  }
  *((s16 *) (new_var + 0x32)) = 0;
  *((s16 *) (new_var + 0x2E)) = new_var3;
}
/* [DrawSpriteDescriptorWithMode] Calls07CF0 with x/y, animation/frame, low-byte mode and descriptor
 * remap+0x1C, metadata+8, pixel data+0. Unlike65230, caller supplies mode. */
void sub_080659BC(void *arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4, s32 arg5) {
    sub_08007CF0(arg1, arg2, arg3, (u16) arg4, (s32) (u8) arg5, arg0 + 0x1C, M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0));
}
/* [InterpolateSignedValuesQ10] If endpoints equal stores endpoint; otherwise stores arithmetic-shifted right
 * endpoint*weight>>10 plus left endpoint*(0x400-weight)>>10. Each term shifts separately, so this is not one
 * combined higher-precision interpolation. */
void sub_080659F4(s32 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  if (arg1 == arg2)
  {
    *arg0 = arg1;
    if (1)
    {
      return;
    }
  }
  *arg0 = (((s32) (arg2 * arg3)) >> 0xA) + (((s32) (arg1 * (0x400 - arg3))) >> 0xA);
}
extern void sub_0801A3D0(s32, u16, u16);
extern s32 sub_0801A664(u16, s32);
/* [TaskDisplayTimedCenteredText] Resolves text resource0x140000|id, centers by text length/2, conditionally
 * draws for supplied frame count while yielding signal1 each iteration, then clears text row15. Zero count
 * skips loop; signed negative counts have no general safety guarantee. */
void sub_08065A1C(u32 a, s32 frames)
{
    s32 color = 15;
    s32 text = sub_08007290(0x140000 | a);
    s32 offset = -((u32)sub_0801A638((u8 *)(text + TEXT_HEADER)) >> JP_VAL(1, 0)); /* JP does not halve the length */
    frames--;
    if (frames != -1) {
        do {
            if (sub_0805F184() == 0 && sub_0800CC98() == 0)
                sub_0801A3D0(text + TEXT_HEADER, offset + 15, color);
            sub_080003F0();
            frames--;
        } while (frames != -1);
    }
    sub_0801A664(color, 2);
}
extern u32 sub_08001638(u32);
struct Task6A90 { u32 f0, f4, f8; void (*fC)(); u8 *f10; u32 f14, f18, f1C; u8 *f20; u32 f24; };
extern struct Task6A90 task6A90 asm("gUnk_030061B0");
/* [StartTimedCenteredTextTask] If task030061B0 inactive, obtains0x200-byte stack from allocator01638 while
 * yielding on failure and starts65A1C with id/frame arguments. Task field+8 is0x3C; no priority interpretation
 * inferred. */
void sub_08065A90(u32 a, u32 b)
{
    u8 *mem;
    if (sub_08000470((u32)&task6A90) == 0) {
        task6A90.f8 = 0x3C;
        while ((mem = (u8 *)sub_08001638(0x200), task6A90.f20 = mem) == 0)
            sub_080003F0();
        task6A90.fC = sub_08065A1C;
        task6A90.f10 = task6A90.f20 + 0x1FC;
        task6A90.f24 = 0;
        sub_08000274(&task6A90, a, b);
    }
}
/* [IsCoordinatedAttackActive] Calls58DB0; zero maps0, nonzero maps1. Approved predicate role is coordinated
 * attack state. */
s32 sub_08065AE8(void)
{
  int new_var;
 do { if (sub_08058DB0() == 0) { return 0; } return 1; } while (0); new_var = 0; do { } while (new_var);
}
/* [StartAreaTitleTask] Checks061E0 scheduled status, sets local flag0x80, allocates0x400 via01638 without
 * explicit null guard, binds6335C and starts task. */
void sub_08065AFC(void)
{
    struct Unk030061E0 *task = &gUnk_030061E0;
    u32 index;
    u32 memory;

    if (sub_08000470((u32)task) != 0)
        return;
    index = sub_080020F4();
    gUnk_03003CE0[index].flags |= 0x80;
    task->f8 = 0x3C;
    memory = sub_08001638(0x400);
    task->f20 = (void *)memory;
    task->fC = sub_0806335C;
    task->f10 = (u8 *)memory + 0x3FC;
    task->f24 = 0;
    sub_08000274_task(task);
}
/* [AllocateFourActorEffectTaskSlots] Allocates0xA0 bytes for four0x28-byte task slots at03006030 and zeros
 * each slot field+8.657C4 uses these slots for callbacks636B0/63B80, which render player sprite effects in
 * projected world coordinates. Allocation failure is not guarded. These are distinct from player-name
 * slots03006208. */
void sub_08065B58(void)
{
    u32 i;
    gUnk_03006030 = sub_08001494(0xA0);
    for (i = 0; i < 4; i++)
        M2C_FIELD((u8 *)gUnk_03006030 + i * 0x28, s32 *, 8) = 0;
}
/* [WaitAndFreeActorEffectTaskSlots] Yields until each of four actor effect task slots03006030 is inactive,
 * frees allocated task array and stores zero returned by final activity test to global. Does not cancel active
 * tasks. */
void sub_08065B84(void)
{
    s32 base = gUnk_03006030;
    u32 i = 0;
    u32 result;
    do {
        while ((result = sub_08000470(i * 0x28 + base)) != 0)
            sub_080003F0();
        i++;
    } while (i <= 3);
    sub_08001538(gUnk_03006030);
    gUnk_03006030 = result;
}
extern u32 sub_0800BC08(u32, u32, s16 *, s16 *, s32, s32);
extern void draw66(const u8 *, s32, s32) asm("sub_0801A764");
void ss2_08065BD0(s32 index, s32 frames) asm("sub_08065BD0");
/* [TaskDisplayPlayerNameAboveActor] For given player index, reads network-position record at player+0x148,
 * projects coordinates with0BC08, horizontally centers name bytes player+2 via1A638 and draws at
 * projectedY-0x30 for supplied count while yielding. */
void ss2_08065BD0(s32 index, s32 frames)
{
    s16 x;
    s16 y;
    u8 *player = (u8 *)&gUnk_03003CE0[index];
    u8 *text;
    u16 *data;
    frames--;
    if (frames != -1) {
        do {
            if (sub_0800CC98() == 0) {
                data = *(u16 **)(player + PLAYER_FIELD(0x148));
                sub_0800BC08(data[0] >> 4, (u32)(data[1] << 20) >> 20, &x, &y, 0x30, 1);
                draw66(player + 2, x - sub_0801A638(player + 2) * 4, y - 0x30);
            }
            sub_080003F0();
            frames--;
        } while (frames != -1);
    }
}
struct TaskC50 { u32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24; };
extern struct TaskC50 gTaskC50 asm("gUnk_03002840");
/* [StartCharacterFlashSaveTask] If task control 03002840 is not already scheduled, sets its flags word to 0x3C
 * and retries allocating a 0xC00-byte stack, waiting on scheduler signal 1 between null results. Registers
 * callback 64E14, stack top allocation +0xBFC, null destructor and the original argument. Returns without
 * starting another copy when already scheduled. Does not perform the flash save or wait for its result; the
 * task argument controls failure-path reset behavior, not a menu index or explicit priority. */
void sub_08065C50(u32 arg)
{
    if (sub_08000470((u32)&gTaskC50) == 0) {
        gTaskC50.f8 = 0x3C;
        while ((gTaskC50.f20 = sub_08001494(0xC00)) == 0)
            sub_080003F0();
        gTaskC50.fC = (u32)sub_08064E14;
        gTaskC50.f10 = gTaskC50.f20 + 0xBFC;
        gTaskC50.f24 = 0;
        sub_08000274((u32)&gTaskC50, arg);
    }
}
extern u8 gLinkFlagByte asm("gUnk_03006220");
extern u32 gRingIdx[] asm("gUnk_03006210");
extern u32 gRingBuf[] asm("gUnk_03006260");
/* [InitializeLinkMessageQueuesAndTasks] Allocates sender task0x28, four peer tasks0xA0 and fifty0x88-byte
 * messages0x1A90; resets active fields, ring counters/sentinel words and control bytes; calls67AFC to start
 * sender/receiver tasks. */
void sub_08065CA8(void)
{
    register u32 clear asm("r2");
    u32 i;
    register u32 j asm("r2");
    register u8 *e asm("r0");
    u32 *rp;
    u32 offset;
    u32 next;
    register u32 fill asm("r4");
    register u32 zero asm("r5");
    u32 *idxBase;
    u32 *ringBase;

    
    gUnk_03006368 = (s32)sub_08001494(0x28);
    gUnk_03006258 = (s32)sub_08001494(0xA0);
    gUnk_03006300 = (s32)(e = sub_08001494(0x1A90));
    gUnk_03006338 = 0;
    gUnk_0300636C = 0xFF;
    gUnk_03006224 = 0xFF;
    gUnk_03006228 = 0xFF;
    gLinkFlagByte = 0;
    clear = 0;
    do {
        *(u32 *)(e + 4) = 0;
        *(u16 *)(e + 2) = 0;
        clear++;
        e += 0x88;
    } while (clear < 0x32);
    i = 0;
    idxBase = gRingIdx;
    ringBase = gRingBuf;
    
    fill = -1;
    zero = 0;
    do {
        offset = i << 2;
        *(u32 *)(offset + (u32)idxBase) = zero;
        j = 0;
        next = i + 1;
        rp = (u32 *)((offset + i) * 8 + (u32)ringBase);
        do {
            *rp++ = fill;
            j++;
        } while (j < 10);
        i = next;
    } while (i < 4);
    sub_08067AFC();
}
/* [EnqueueLinkPlayerName] Matched producer sub_08065D50 enqueues tag 0x81 in the 0x88-byte link queue; 2
 * eight-byte chunks. Payload: bytes+0..9 = current save record+0..9. */
#if defined(REGION_USA) || defined(REGION_JP)
u32 sub_08065D50(void)
{
    u8 *entry;
    if (gUnk_03006338 <= 0x31) {
        entry = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
        *(u32 *)(entry + 4) = 1;
        entry[0] = 0x81;
        /* USA/JP names are halfword characters (ten/eight), copied as words in eight-byte chunks. */
        CpuSet((void *)gUnk_030034E0, entry + 8, 0x04000000 | NAME_LENGTH / 2);
        entry[1] = (NAME_LENGTH * 2 + 7) / 8;
        gUnk_03006338++;
        return 1;
    }
    return 0;
}
#else
u32 sub_08065D50(void)
{
    u8 *entry;
    u8 *dst;
    u32 i;
    if (gUnk_03006338 > 0x31)
        return 0;
    entry = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
    *(u32 *)(entry + 4) = 1;
    entry[0] = 0x81;
    dst = entry + 8;
    for (i = 0; i <= 9; i++, dst++)
        *dst = ((u8 *)gUnk_030034E0)[i];
    entry[1] = 2;
    gUnk_03006338++;
    return 1;
}
#endif
struct Root67Player10 {u8 pad[PLAYER_FIELD(0x10)];u16 w10;u8 pad2[PLAYER_SIZE - PLAYER_FIELD(0x12)];};
/* [TryEnqueueLocalWeaponSubtypeUpdate] Rejects outgoing count greater than 49 before searching existing
 * records. Otherwise scans the current count of 0x88-byte entries for the first whose word+4 is exactly 1 and
 * tag is 0x83. If found, overwrites only entry+8 (payload word 0) with the zero-extended local player
 * halfword+0x10 and returns 1; it does not increment count or reset that record's chunk count. It does not
 * rewrite every duplicate tag. */
u32 sub_08065DAC(void)
{
    u8 *p;
    register u32 n asm("r2");
    u32 i;
    u32 r;
    n = gUnk_03006338;
    if (n > 0x31) {
        r = 0;
    } else {
        p = (u8 *)(uintptr_t)gUnk_03006300;
        i = 0;
        if (i < n) {
          register u32 limit asm("r1") = n;
          do {
            if (*(u32 *)(p + 4) == 1 && p[0] == 0x83) {
                *(u32 *)(p + 8) = ({ u32 id = sub_080020F4(); struct Root67Player10 *base = (struct Root67Player10 *)gUnk_03003CE0; base[id].w10; });
                goto done;
            }
          i++; p += 0x88;
          } while (i < limit);
        }
        p = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
        *(u32 *)(p + 4) = 1;
        *p = 0x83;
        *(u32 *)(p + 8) = ({ u32 id = sub_080020F4(); struct Root67Player10 *base = (struct Root67Player10 *)gUnk_03003CE0; base[id].w10; });
        p[1] = 1;
        gUnk_03006338++;
    done:
        r = 1;
    }
    return r;
}

struct PeerRingE38 { s32 values[10]; };
extern struct PeerRingE38 peerRingsE38[] asm("gUnk_03006260");
void removeRingMessage67(s32 needle) asm("sub_08065E38");
/* [RemoveFirstLinkRingValuePerParticipant] Captures participant count 02164, then scans each participant
 * ten-word value array at 03006260 with an inclusive j<=cursor bound from 03006210. On its first equal 32-bit
 * value, shifts later words through the old cursor one slot left, writes 0xFFFFFFFF at the final slot,
 * decrements that cursor and stops scanning that participant. It changes only local ring state: no outgoing
 * packet, wait, callback invocation or global queue removal occurs. Count/cursor bounds and the sentinel value
 * are not validated. Searching 0xFFFFFFFF can match an empty sentinel and underflow a zero cursor. */
void removeRingMessage67(s32 needle)
{
    u32 peer, count, j, k;
    count = sub_08002164();
    for (peer = 0; peer < count; peer++) {
        for (j = 0; j <= gRingIdx[peer]; j++) {
            if (peerRingsE38[peer].values[j] == needle) {
                for (k = j; k < gRingIdx[peer]; k++)
                    peerRingsE38[peer].values[k] = peerRingsE38[peer].values[k + 1];
                peerRingsE38[peer].values[k] = -1;
                gRingIdx[peer]--;
                break;
            }
        }
    }
}
void removeAllRingMessages67(s32 needle) asm("sub_08065F08");
/* [RemoveLinkRingValueMatchesPerParticipant] Uses the same local participant rings, inclusive cursor bound,
 * shift/fill and cursor decrement as 65E38, but continues its forward scan rather than breaking after a match.
 * The next index is old j+1 even after shifting, so an adjacent matching value shifted into j is skipped; this
 * does not guarantee all occurrences are removed. Does not transmit, wait or clear the full ring. Neither
 * participant/cursor bounds nor 0xFFFFFFFF sentinel input is validated; a zero-cursor sentinel match can
 * underflow the cursor and invalidate later scan bounds. */
void removeAllRingMessages67(s32 needle)
{
    u32 peer, count, j, k;
    count = sub_08002164();
    for (peer = 0; peer < count; peer++) {
        for (j = 0; j <= gRingIdx[peer]; j++) {
            if (peerRingsE38[peer].values[j] == needle) {
                for (k = j; k < gRingIdx[peer]; k++)
                    peerRingsE38[peer].values[k] = peerRingsE38[peer].values[k + 1];
                peerRingsE38[peer].values[k] = -1;
                gRingIdx[peer]--;

            }
        }
    }
}
/* [QueueLinkSceneLayoutSelections] Queues message 0x85 by CpuSet of ten halfwords (20 bytes) from game-state
 * pointer +0x22; receiver copies the same 20-byte block to its game-state +0x22. The block is the scene
 * layout-selection array: element zero is initialized to 1 and scene-record ids index one-based row
 * selections. The producer does not validate record ids, row counts or selection values. Complete producer
 * body: unsigned queue count >49 returns 0 without modifying the queue; accepted path uses 0x88-byte entry,
 * stores word 1 at +4, message byte at +0, payload at +8, chunk-count byte at +1, increments count, returns 1.
 * Profile pair and entity IDs use one 8-byte chunk; state block uses three. */
u32 sub_08065FE8(void)
{
    u32 *n = (u32 *)&gUnk_03006338;
    u8 *entry;
    if (*n <= 0x31) {
        entry =  *(u8 **)&gUnk_03006300 + *n * 0x88;
        *(u32 *)(entry + 4) = 1;
        entry[0] = 0x85;
        CpuSet((u8 *)gUnk_03005CF4 + 0x22, entry + 8, 0xA);
        entry[1] = 3;
        (*n)++;
        return 1;
    }
    return 0;
}
extern u8 gLinkFlagByte asm("gUnk_03006220");
extern s32 sub_08017F7C(s32 *);
extern u32 root67QueueCountCheck asm("gUnk_03006338");
/* [TryEnqueueEnemySpawnRequest] Returns 0 when outgoing queue count exceeds49, the selected point fails 17F7C
 * without flags 0x4000, or pending byte 03006220 is nonzero. Selection is descriptor byte 4 &0x7F. Reads
 * signed 16-bit point coordinates at record+0xA/+0xC and shifts them left11 for proximity testing. On success
 * sets the pending byte, writes tag 0x86, copies exactly eight payload bytes with CpuSet control 0x04000002,
 * sets chunk count 1, increments the queue count and returns1. Queue records are 0x88 bytes; the request does
 * not directly reserve an actor or request-task slot. */
u32 sub_0806603C(s32 *src)
{
    s32 pos[2];
    int stride;
    u8 *base;
    u8 *p;
    stride = 8;
    if (root67QueueCountCheck > 0x31 ||
        ((base = (u8 *)*src,
          pos[0] = *(s16 *)(((*(u8 *)(src + 1) & ~0x80) * stride) + base + 10) << 11,
          pos[1] = *(s16 *)(((*(u8 *)(src + 1) & ~0x80) * stride) + base + 12) << 11,
          (*(u16 *)((base += ((*(u8 *)(src + 1) & ~0x80) * stride)) + 8) & 0x4000) == 0) && sub_08017F7C(pos) == 0) || gLinkFlagByte != 0) {
        return 0;
    }
    gLinkFlagByte++;
    p = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
    *(u32 *)(p + 4) = 1;
    *p = 0x86;
    CpuSet(src, p + 8, 0x04000002);
    p[1] = 1;
    gUnk_03006338++;
    return 1;
}
/* [EnqueueOrMergeLinkHit] Matched producer sub_080660EC enqueues tag 0x8A in the 0x88-byte link queue; 1
 * eight-byte chunks. Payload: byte+0 target ID; byte+1 effect key; bytes+2/+3 auxiliary hit fields; u16+4
 * damage/flag. */
u32 sub_080660EC(u8 *src)
{
    u8 *p;
    u8 *payload;
    u32 i;
    register u32 n asm("r2");
    u32 r;
    n = gUnk_03006338;
    if (n > 0x31) {
        r = 0;
    } else {
        p = (u8 *)(uintptr_t)gUnk_03006300;
        for (i = 0; i < n; i++, p += 0x88) {
            if (*(u32 *)(p + 4) == 1 && p[0] == 0x8A && (payload = p + 8)[0] == src[0]) {
                *(u16 *)(payload + 4) += *(u16 *)(src + 4);
                payload[3] = src[3];
                payload[2] = src[2];
                goto done;
            }
        }
        p = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
        *(u32 *)(p + 4) = 1;
        *p = 0x8A;
        CpuSet(src, p + 8, 0x04000002);
        p[1] = 1;
        gUnk_03006338++;
    done:
        r = 1;
    }
    return r;
}
u32 queuePlayerBlob067(void) asm("sub_0806617C");
extern u8 root67Payload[] asm("gUnk_03003D38");
/* [EnqueueLinkPlayerAttributes] Matched producer sub_0806617C enqueues tag 0x8E in the 0x88-byte link queue; 6
 * eight-byte chunks. Payload: 48 bytes from local Player+58. */
u32 queuePlayerBlob067(void)
{
    u8 *p;
    register u32 n asm("r2");
    u32 i;
    u32 r;
    n = gUnk_03006338;
    if (n > 0x31) {
        r = 0;
    } else {
        p = (u8 *)(uintptr_t)gUnk_03006300;
        i = 0;
        if (i < n) {
          register u32 limit asm("r1") = n;
          do {
            if (*(u32 *)(p + 4) == 1 && p[0] == 0x8E) {
                CpuSet(root67Payload + sub_080020F4() * PLAYER_SIZE, p + 8, 0x0400000C);
                goto done;
            }
          i++; p += 0x88;
          } while (i < limit);
        }
        p = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
        *(u32 *)(p + 4) = 1;
        *p = 0x8E;
        CpuSet(root67Payload + sub_080020F4() * PLAYER_SIZE, p + 8, 0x0400000C);
        p[1] = 6;
        gUnk_03006338++;
    done:
        r = 1;
    }
    return r;
}
u32 queuePlayerState067(void) asm("sub_08066220");
extern u8 root67Player38Payload[] asm("gUnk_03003D18");
/* [EnqueueLinkPlayerDerivedStats] Matched producer sub_08066220 enqueues tag 0x8F in the 0x88-byte link queue;
 * 4 eight-byte chunks. Payload: 32 bytes from local Player+38. */
u32 queuePlayerState067(void)
{
    u8 *p;
    register u32 n asm("r2");
    u32 i;
    u32 r;
    n = gUnk_03006338;
    if (n > 0x31) {
        r = 0;
    } else {
        p = (u8 *)(uintptr_t)gUnk_03006300;
        i = 0;
        if (i < n) {
          register u32 limit asm("r1") = n;
          do {
            if (*(u32 *)(p + 4) == 1 && p[0] == 0x8F) {
                CpuSet(root67Player38Payload + sub_080020F4() * PLAYER_SIZE, p + 8, 0x04000008);
                goto done;
            }
          i++; p += 0x88;
          } while (i < limit);
        }
        p = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
        *(u32 *)(p + 4) = 1;
        *p = 0x8F;
        CpuSet(root67Player38Payload + sub_080020F4() * PLAYER_SIZE, p + 8, 0x04000008);
        p[1] = 4;
        gUnk_03006338++;
    done:
        r = 1;
    }
    return r;
}
struct PacketC467 { u8 tag,length; u16 unused; u32 active; struct { u32 first; u16 second,id; u8 rest[120]; } payload; };
struct EntityC467 {u16 unused,id;u8 pad[0x1F8];u32 velocity[2];u8 tail[0xDC];};
extern struct PacketC467 *packetsC467 asm("gUnk_03006300");
extern struct EntityC467 *entitiesC467 asm("gUnk_030056F4");
/* [TryEnqueueLinkEnemyActionState] Queues or coalesces an eight-byte action-state snapshot from enemy slot
 * index *0x2E0 at actor+0x1FC. Immediately returns 0 when outgoing count exceeds 49, even if an existing
 * pending update could otherwise match. With available capacity, scans current records for status word 1/tag
 * 0x91/payload halfword+6 equal to actor+2; the first match gets only its eight payload bytes refreshed and
 * returns 1 without count growth. Otherwise appends a status 1/tag 0x91/one-chunk record, copies
 * actor+0x1FC..0x203, increments count and returns 1. It does not update status 2 records, validate the
 * signed/full-width slot index or copy world coordinates. */
#if defined(REGION_USA) || defined(REGION_JP)
u32 sub_080662C4(s32 index)
{
    register s32 idx asm("r9") = index;
    register struct PacketC467 *p asm("r5");
    register u32 n asm("r2");
    register u32 i asm("r4");
    register void *payload asm("r1");
    struct EntityC467 *ent;
    register u32 rawOffset asm("r0");
    register u32 *countAddr asm("r8");
    register struct EntityC467 **entityAddr asm("sl");
    { u32 *c=(u32 *)&gUnk_03006338; n=*c; countAddr=c; }
    if(n>49)return 0;
    p=packetsC467;
    i=0;
    { register struct EntityC467 **t asm("r3"); t=&entitiesC467; asm("" : "+r"(t)); entityAddr=t; }
    if(i<n) {
    u32 offset;

    register u32 limit asm("r6");
    register struct PacketC467 *scan asm("r2");
    register struct EntityC467 **loopAddr asm("ip");
    { register u32 o asm("r7")=idx*ENEMY_SIZE; offset=o; }
    limit=n;scan=p;
    loopAddr=entityAddr;
    
    do {
        u32 t;
        if(scan->active==1 && scan->tag==0x91) {
            payload=&p->payload;
            { register struct EntityC467 **addr asm("r3")=loopAddr;
              register u32 base asm("r0")=(u32)*addr; t=offset; ent=(struct EntityC467 *)(t+base); }
            { register u32 a asm("r0")=scan->payload.id; t=ent->id; if(a==t) {
            CpuSet(ent->velocity,payload,0x04000002);
            return 1;
            } }
        }
        i++;scan++;p++;
    }while(i<limit);
    }
    rawOffset=*countAddr*0x88;
    { register struct PacketC467 **qaddr asm("r2")=&packetsC467;
      register u32 qbase asm("r1")=(u32)*qaddr; p=(struct PacketC467 *)(qbase+rawOffset); }
    p->active=1;p->tag=0x91;
    {
        u32 entityOffset;
        register u32 payloadOffset asm("r7");
        entityOffset=idx*ENEMY_SIZE;
        { register struct EntityC467 **a2 asm("r3")=entityAddr; rawOffset=(u32)*a2+entityOffset; }
        payloadOffset=0x1FC;asm("" : "+r"(payloadOffset));rawOffset+=payloadOffset;
        payload=&p->payload;
        CpuSet((void *)rawOffset,payload,0x04000002);
    }
    p->length=1;
    { register u32 *c asm("r1") = countAddr; (*c)++; }
    return 1;
}
#else
u32 sub_080662C4(s32 idx)
{
    struct PacketC467 *p;
    register u32 n asm("r2");
    u32 i;
    register u32 twice asm("r3");
    register u32 savedTwice asm("r8");
    register void *payload asm("r1");
    struct EntityC467 *ent;
    register u32 rawOffset asm("r0");
    n=gUnk_03006338;
    if(n>49)return 0;
    p=packetsC467;
    i=0;
    twice=idx*2; savedTwice=twice;
    if(i<n) {
    u32 offset;

    u32 limit;
    register struct EntityC467 **entityAddr asm("r9");
    register struct PacketC467 *scan asm("r2");
    rawOffset=twice+idx;rawOffset*=8;rawOffset-=idx;rawOffset*=32;offset=rawOffset;
    limit=n;scan=p;
    entityAddr=&entitiesC467;
    
    do {
        if(scan->active==1 && scan->tag==0x91) {
            payload=&p->payload;
            { register struct EntityC467 **addr asm("r3")=entityAddr;
              ent=(struct EntityC467 *)(offset+(u32)*addr); }
            if(scan->payload.id==({ register u32 eid asm("r7") = ent->id; eid; })) {
            CpuSet(ent->velocity,payload,0x04000002);
            return 1;
            }
        }
        i++;scan++;p++;
    }while(i<limit);
    }
    rawOffset=gUnk_03006338*0x88;
    { register struct PacketC467 **qaddr asm("r3")=&packetsC467;
      p=(struct PacketC467 *)((u32)*qaddr+rawOffset); }
    p->active=1;p->tag=0x91;
    {
        u32 entityOffset;
        register struct EntityC467 **entityAddress asm("r2");
        register u32 payloadOffset asm("r3");
        entityOffset=((savedTwice+idx)*8-idx)*32;
        entityAddress=&entitiesC467;
        rawOffset=(u32)*entityAddress+entityOffset;
        payloadOffset=0x1FC;asm("" : "+r"(payloadOffset));rawOffset+=payloadOffset;
        payload=&p->payload;
        CpuSet((void *)rawOffset,payload,0x04000002);
    }
    p->length=1;
    {u32 *finishCount=&gUnk_03006338;asm("" : : "l"(finishCount) : "r0","r1","r2","r3","r4","r5","r6");(*finishCount)++;}
    return 1;
}
#endif
extern volatile u32 root67Count asm("gUnk_03006338");
extern u8 *root67Entries asm("gUnk_03006300");
extern u8 *root67Sources asm("gUnk_030056F4");
/* [EnqueueLinkEntityPosition] Matched producer sub_080663A4 enqueues tag 0x92 in the 0x88-byte link queue; 2
 * eight-byte chunks. Payload: u32+0 entity ID; u32+4 entity+14 X; u32+8 entity+18 Y. */
u32 sub_080663A4(u32 index)
{
    register u32 count asm("r2") = root67Count;
    u8 *entry;
    u8 *source;
    if (count > 0x31) return 0;
    entry = root67Entries + count * 0x88;
    *(u32 *)(entry + 4) = 1;
    entry[0] = 0x92;
    /* EU stride on purpose for USA: the USA form is usa_sub_08067CA4 (src/regions/usa). JP links
     * only the 0x454-byte form, at JP 0x08068508 (tools/config/region_hints_jp.txt). */
    { u8 *base = root67Sources;
      source = (u8 *)(index * JP_VAL(0x2E0, 0x454) + (u32)base); }
    *(u32 *)(entry + 8) = *(u16 *)(source + 2);
    *(u32 *)(entry + 0xC) = *(u32 *)(source + 0x14);
    *(u32 *)(entry + 0x10) = *(u32 *)(source + 0x18);
    entry[1] = 2;
    root67Count++;
    return 1;
}
extern u8 *root67State asm("gUnk_03005CF4");
/* [EnqueueLinkSceneDamageList] Matched producer sub_08066404 enqueues tag 0x94 in the 0x88-byte link queue;
 * ceil((4+4*n)/8) eight-byte chunks. Payload: u32+0 count; n records at+4: u16 amount, u8 target slot, u8
 * auxiliary flag. */
u32 sub_08066404(void)
{
    u32 count = root67Count;
    u8 *entry;
    register u32 *source asm("r0");
    u32 size,rem;
    register u8 *destination asm("r1");
    if(count>49) return 0;
    source=(u32 *)(root67State+0x1E4C);
    if(*source) {
        entry=root67Entries+count*0x88;
        *(u32 *)(entry+4)=1;
        entry[0]=0x94;
        source=(u32 *)(root67State+0x1E4C);
        destination=entry+8;
        CpuSet(source,destination,((*source+1)&0x1FFFFF)|0x04000000);
        size=*(u32 *)(root67State+0x1E4C)*4+4;
        rem=size&7;
        if(rem) { size += 8; size -= rem; }
        entry[1]=size>>3;
        root67Count++;
    }
    return 1;
}
/* [EnqueueLinkFieldItemSpawnRequest] Matched producer sub_08066490 enqueues tag 0x95 in the 0x88-byte link
 * queue; 3 eight-byte chunks. Payload: u32+0 X; u32+4 Y; bytes+8..17 item record. */
u32 sub_08066490(u32 a, u32 b, u32 *src)
{
    u8 *p;
    if (gUnk_03006338 > 0x31)
        return 0;
    if (src != 0) {
        p = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
        *(u32 *)(p + 4) = 1;
        *p = 0x95;
        *(u32 *)(p + 8) = a;
        *(u32 *)(p + 0xC) = b;
        CpuSet(src, p + 0x10, 0x04000004);
        p[1] = 3;
        gUnk_03006338++;
        if ((sub_08002204() == 0 || sub_08002164() == 1) && sub_0800CCCC() == 0) {
            sub_0805B4CC(&a, &b);
            sub_0802230C(a, b, 1);
        }
        return 1;
    }
}
/* [EnqueueLinkFieldItemSpawnWithSelector] Matched producer sub_08066520 enqueues tag 0x96 in the 0x88-byte
 * link queue; 4 eight-byte chunks. Payload: u32+0 X; u32+4 Y; u32+8 explicit u16 kind; bytes+C..1B item
 * record. */
u32 sub_08066520(u32 a, u32 b, u16 c, u32 *src)
{
    u8 *p;
    if (gUnk_03006338 > 0x31)
        return 0;
    if (src != 0) {
        p = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
        *(u32 *)(p + 4) = 1;
        *p = 0x96;
        *(u32 *)(p + 8) = a;
        *(u32 *)(p + 0xC) = b;
        *(u32 *)(p + 0x10) = c;
        CpuSet(src, p + 0x14, 0x04000004);
        p[1] = 4;
        gUnk_03006338++;
        if ((sub_08002204() == 0 || sub_08002164() == 1) && sub_0800CCCC() == 0) {
            sub_0805B4CC(&a, &b);
            sub_0802230C(a, b, 1);
        }
        return 1;
    }
}
/* Enqueue tag 0xA6 (round end value), coalescing with a pending 0xA6; refused while sub_0800CFF0() != 0. */
/* [EnqueueLinkPlayerOverheadAnimation] Matched producer 665B0 coalesces tag0xA6 and sends one word; receiver
 * 6690C case 0x25 at line 1472 writes its low 16 bits to sender Player+0x11E. */
u32 sub_080665B0(u32 value)
{
    u8 *p;
    u32 i;
    u32 r;
    if (gUnk_03006338 > 0x31 || sub_0800CFF0() != 0) {
        r = 0;
    } else {
        p = (u8 *)(uintptr_t)gUnk_03006300;
        for (i = 0; i < gUnk_03006338; i++, p += 0x88) {
            if (*(u32 *)(p + 4) == 1 && p[0] == 0xA6) {
                *(u32 *)(p + 8) = value;
                goto done;
            }
        }
        p = (u8 *)(uintptr_t)gUnk_03006300 + gUnk_03006338 * 0x88;
        *(u32 *)(p + 4) = 1;
        *p = 0xA6;
        *(u32 *)(p + 8) = value;
        p[1] = 1;
        gUnk_03006338++;
    done:
        r = 1;
    }
    return r;
}
extern u8 *syncData67 asm("gUnk_03004210");
extern u32 checkCount67 asm("gUnk_03006338");
/* [EnqueueLinkSnapshot171] Rejects count>49; writes0x88-byte entry, active word1, tag0xAB, payload two u32
 * from save+4/+8 or+C/+10, byte ranges140..146,14C..152,147..14B,153..157; finalbyte saveword0==1; declares
 * five8-byte chunks and increments count. */
u32 sub_08066624(void)
{
    u8 *entry;
    u8 *dst;
    u32 i;
    u32 limit;
    u8 **dataAddress;
    register u8 **branchAddress asm("r2");
    register u32 offset asm("r5");
    register u8 **readAddress asm("r6");
    u32 *counter;
    u8 *src;
    u32 y;
    u32 flag;
    limit = checkCount67;
    if (limit > 0x31) return 0;
    entry = (u8 *)(uintptr_t)gUnk_03006300 + limit * 0x88;
    *(u32 *)(entry + 4) = 1;
    entry[0] = 0xAB;
    if (sub_0800CE30() != 0) {
        branchAddress = &syncData67;
        src = *branchAddress;
        *(u32 *)(entry + 8) = *(u32 *)(src + 12);
        y = *(u32 *)(src + 16);
    } else {
        branchAddress = &syncData67;
        src = *branchAddress;
        *(u32 *)(entry + 8) = *(u32 *)(src + 4);
        y = *(u32 *)(src + 8);
    }
    *(u32 *)(entry + 12) = y;
    dataAddress = branchAddress;
    dst = entry + 16;
    limit = 7;
    i = 0;
    counter = &gUnk_03006338;
    readAddress = &syncData67;
    asm("" : "+r"(counter), "+r"(readAddress));
    offset = 0x140;
    do { u8 *read; read=*readAddress; read+=offset; read+=i; *dst++=*read; i++; } while (i < limit);
    i = 0;
    if (i < limit) {
        readAddress = &syncData67;
        
        offset = 0x14C;
        do { u8 *read; read=*readAddress; read+=offset; read+=i; *dst++=*read; i++; } while (i < limit);
    }
    limit = 5;
    i = 0;
    readAddress = &syncData67;
    
    offset = 0x147;
    do { u8 *read; read=*readAddress; read+=offset; read+=i; *dst++=*read; i++; } while (i < limit);
    i = 0;
    if (i < limit) {
        readAddress = &syncData67;
        
        offset = 0x153;
        do { u8 *read; read=*readAddress; read+=offset; read+=i; *dst++=*read; i++; } while (i < limit);
    }
    flag = 0;
    branchAddress = dataAddress;
    if (*(u32 *)*branchAddress == 1) flag = 1;
    *dst = flag;
    entry[1] = 5;
    (*counter)++;
    return 1;
}
extern void sub_08066720();
extern u8 *sub_08002118();
void sub_08064E14(void);
void sub_0806690C(u32 peer);
void sub_08065A1C(u32 a, s32 frames);
extern u32 sub_08001638(u32 size);
extern void sub_0806335C(void);
extern M2C_UNK sub_08000274_task(void *) __asm__("sub_08000274");

extern s32 gUnk_03006030;

/* Link message broadcast (lobby data sync). msg[0] = tag, msg[1] = number of 8-byte chunks, msg+8 = payload.
 * Writes into our MultiSio send block (sub_08002118(state.myId) + 8): [0]=id/cmd, [1]=cmd (0xB1 announce, 0xB2 chunk, 0x80 idle),
 * [2]=chunk number, [4..11]=8 payload bytes. Peers acknowledge by echoing bytes into their own block at offset 0x14+id. */
/* [LinkBroadcastMessageTask] Announces tagged message, sends eight-byte chunks, waits for peer
 * acknowledgments. */
void sub_08066720(u8 *msg)
{
    struct {u8 *peers[4];volatile u32 myId;u32 lastPos;} state;

    u32 n, k, acked, wait, j;
    register u32 i asm("r4");
    u8 **peerCursor;
    u8 **readCursor;
    u32 half;
    u32 initialId;
    u32 length;
    u8 *buf, *q;
    register u8 *src asm("r6");

    *(u32 *)(msg + 4) = 2;
    initialId=sub_080020F4();state.myId=initialId;
    buf = sub_08002118(initialId) + 8;
    i=0;peerCursor=state.peers;
    for (; i < sub_08002164(); i++) {
        u8 *peerAddr=(u8 *)sub_08002238(i);
        peerAddr+=0x14;*peerCursor++=peerAddr+state.myId;
    }
    n = sub_08002164();
    for (;;) {
        do {
            buf[0] = 0xB1;
            buf[1] = msg[0];
            buf[2] = msg[1];
            sub_080003F0();
            acked = 0;
            i=0;
            if(i<n) {
                u8 tag=msg[0];
                readCursor=state.peers;
                do {
                    if(**readCursor==tag)acked++;
                    readCursor++;i++;
                }while(i<n);
            }
        } while (acked < n);
        wait = 0;
        {register u32 zero asm("r0")=0;state.lastPos=zero;}
        length=msg[1];i=0;
        if (length != 0) {
            src = msg + 8;
            do {
                buf[1] = 0xB2;
                {u8 *frame=(u8 *)&state;buf[0]=frame[16];}
                half=i>>1;buf[2]=half+1;
                *(u32 *)(buf + 4) = *(u32 *)src;
                *(u32 *)(buf + 8) = *(u32 *)(src + 4);
                sub_080003F0();
                acked = 0;
                for (k = 0; k < n; k++) {
                    if (0x7F - half == *state.peers[k])
                        acked++;
                }
                if (acked == n) {
                    src += 8;
                    i += 2;
                    state.lastPos = i;
                    {register u32 zero asm("r1")=0;asm("" : "+r"(zero));wait=zero;}
                } else if (state.lastPos == i) {
                    {register u32 one asm("r1")=1;asm("" : "+r"(one));wait+=one;}
                }
                {u32 currentWait=wait;
                 if(currentWait>0x3C)goto retry;}
            } while (i < msg[1] * 2);
        }
        if (wait > 0x3C)
            continue;
        {register u32 next asm("r0")=i+1;buf[2]=next;}
        sub_0800224C();
        break;
    retry:
        ;
    }
        gUnk_03006338--;
        if ((s32)gUnk_03006338 < 0)
            gUnk_03006338 = 0;
        q = (u8 *)gUnk_03006300;
        for (j = 0; j < gUnk_03006338; j++)
            memcpy(q + j * 0x88, q + (j + 1) * 0x88, 0x88);
        *(u32 *)(q + j * 0x88 + 4) = 0;
        buf[1] = 0x80;
        return;
}
/* Link sender task spawner: when the first queued message (gUnk_03006300[0], 0x88 bytes) is pending (+4 == 1),
 * start sub_08066720 as a task on it (task object = *gUnk_03006368, stack 0x800). */
/* [TaskLinkOutgoingMessageQueue] Matched task loops over head entry pending state1; when no active broadcast
 * task, allocates0x800 bytes and starts66720 with headmessage. Does not create receiver tasks. Yields each
 * iteration. */
void sub_08066898(void)
{
    u8 *q;
    u8 *msg;
    u8 *t;

    sub_08002118(sub_080020F4());
    for (;;) {
        q = (u8 *)gUnk_03006300;
        msg = (*(u32 *)(q + 4) == 1) ? q : 0;
        if (msg != 0 && sub_08000470(gUnk_03006368) == 0) {
            while ((*(u32 *)((u8 *)gUnk_03006368 + 0x20) = (u32)sub_08001494(0x800)) == 0)
                sub_080003F0();
            t = (u8 *)gUnk_03006368;
            *(u32 *)(t + 0xC) = (u32)sub_08066720;
            *(u32 *)(t + 0x10) = *(u32 *)(t + 0x20) + 0x7FC;
            *(u32 *)(t + 8) = 0x65;
            *(u32 *)(t + 0x24) = 0;
            sub_08000274_(t, (u32)msg, 0);
        }
        sub_080003F0();
    }
}
/* Link message RECEIVER (one task per peer, `peer` = sender id 0..3). See docs/LINK_CABLE.md and docs/LINK_MESSAGES.md.
 * Byte-matching C; helper names are the raw addresses. Phase A waits for an announce block (blk[0]==0xB1, tag blk[1] in 0x81..0xB0, blk[2] chunks),
 * phase B acks the tag until the sender switches to chunk mode (blk[1]==0xB2), phase C receives 8-byte chunks into a 0x100
 * byte buffer acking each one, then the tag is dispatched. All waits are VBlank-synchronised stop-and-wait handshakes. */
#define XF(n) extern u32 x_##n() __asm__(#n);
extern void x_sub_0801D7AC() __asm__("sub_0801D7AC");     /* returns nothing */
XF(sub_080168FC) XF(sub_08016A7C) XF(sub_08056E24) XF(sub_08056E64) XF(sub_08056FB8) XF(sub_08057170)
XF(sub_08057328) XF(sub_08057430) XF(sub_0805865C) XF(sub_0805AB20) XF(sub_0805B2C4) XF(sub_0805B618)
XF(sub_0805BD5C) XF(sub_0805D37C) XF(sub_0805D460) XF(sub_0805D498) XF(sub_0805D4C4) XF(sub_08065918)
XF(sub_08065C50) XF(sub_08066490) XF(sub_0800CC98) XF(sub_0800CE30) XF(sub_0800D12C)
XF(sub_08019BF8) XF(sub_08007290) XF(sub_0801DB94) XF(sub_0801E104) XF(sub_0801E164)
XF(sub_0801E1A4) XF(sub_0801E244) XF(sub_0801F2CC) XF(sub_0801F320) XF(sub_08021E44) XF(sub_08022200)
XF(sub_0802230C) XF(sub_08074DE8) XF(sub_08079888) XF(sub_08079CC4) XF(sub_080793BC) XF(sub_080008C8)
XF(sub_08000420)
extern u8 *gRxEntities asm("gUnk_030056F4");
extern u32 gRxEntityMask asm("gUnk_030056FC");
extern u8 *gRxGameState asm("gUnk_03005CF4");
extern u32 gRxRingIdx[] asm("gUnk_03006210");
extern u32 gRxRing[] asm("gUnk_03006260");
extern u32 gRxRing2[][10] asm("gUnk_03006260");
extern u8 gRxFlag asm("gUnk_03006220");
extern u8 *gRxQueue asm("gUnk_03006300");
extern u32 gRxQueueCount asm("gUnk_03006338");
extern u32 gRxLinkState asm("gUnk_03002730");
extern u8 *gRxProfile asm("gUnk_030034E0");
extern u8 *gRxMiscP asm("gUnk_03006440");
extern u8 gRxByteA asm("gUnk_0300636C");
extern u8 gRxByteB asm("gUnk_03006224");
extern u8 gRxByteC asm("gUnk_03006228");
#define RX_PL(i) ((u8 *)gUnk_03003CE0 + (i) * PLAYER_SIZE)
struct RxRec { u8 p0[4]; u8 kind:6; };
struct RxBlk32 { u32 w[8]; };
struct RxPlayer {
    u8 p0[2];
    NameChar name[NAME_LENGTH];
    u16 fC;
    u16 fE;
    u16 f10;
    u8 p12[PLAYER_FIELD(0x20) - PLAYER_FIELD(0x12)];
    u16 f20;
    u8 p22[PLAYER_FIELD(0x2C) - PLAYER_FIELD(0x22)];
    u16 f2C;
    u16 f2E;
    u8 p30[PLAYER_FIELD(0x30) - PLAYER_FIELD(0x2F) - 1];
    u32 f30;
    u8 p34[4];
    u8 f38[0x20];
    u8 f58[0xA];
    u16 f62;
    u16 f64;
    u8 f66;
    u8 p67;
    u8 f68;
    u8 p69[4];
    s8 f6D;
    u8 p6E[0x88 - 0x6E];
    u16 f88;
    u8 p8A[2];
    u32 f8C;
    u32 f90;
    u8 p94[0xC4 - 0x94];
    u16 fC4;
    u8 pC6[0xE0 - 0xC6];
    u32 fE0;
    u8 pE4[0x110 - 0xE4];
    u32 f110;
    u8 p114[0x11E - 0x114];
    u16 f11E;
    u8 p120[0x148 - 0x120];
    struct RxRec *f148;
    u8 p14C[PLAYER_SIZE - PLAYER_FIELD(0x14C)];
};
extern struct RxPlayer gRxPlayers[] asm("gUnk_03003CE0");
struct RxEnt {
    u16 f0;
    u16 f2;
    u8 p4[8];
    u16 fC;
    u8 pE[6];
    u32 f14;
    u32 f18;
    u8 p1C[0x4A - 0x1C];
    u16 f4A;
    u32 f4C;
    u8 p50[8];
    u16 f58;
    u16 f5A;
    u16 f5C;
    u8 p5E[4];
    u16 f62;
    u8 p64[0x7A - 0x64];
    u16 f7A;
    u8 p7C[0x8A - 0x7C];
    u16 f8A;
    u8 p8C[0x1FC - 0x8C];
    struct RxV2 { u32 a; u8 b0, b1, b2, b3; } f1FC;
    u16 f204;
    u8 gap206[ENEMY_FIELD(0x206) - 0x206];
    u16 f206;
    u16 f208;
    s16 f20A;
    u8 p20C[0x226 - 0x20C];
    u8 f226;
    u8 p227[ENEMY_SIZE - ENEMY_FIELD(0x227)];
};
extern struct RxEnt *gRxEnts asm("gUnk_030056F4");
extern u8 gRxPl58[] asm("gUnk_03003D38");
extern u8 gRxPl30[] asm("gUnk_03003D10");
struct RxEff { u16 f0; u16 f2; u16 f4; u16 f6; };
static inline void RxCopy8(const void *src, void *dst) { CpuSet(src, dst, 0x04000008); }
extern u8 gRxPl38[] asm("gUnk_03003D18");
struct RxGs {
    u8 p0[0x59C];
    struct RxSlot { u16 hp; u16 f59E; u16 state; u8 p6[0x1E]; } slot[4];
};
extern struct RxGs *gRxGs asm("gUnk_03005CF4");
struct RxGs2 { u8 p0[0x1B0]; struct { u8 a[7]; u8 b[5]; } grp[2]; };
extern struct RxGs2 *gRxGs2 asm("gUnk_03005CF4");
#define RX_ENT(i) (gRxEntities + (i) * ENEMY_SIZE)
#define RX_ENQ(tag, chunks, e) \
    do { \
        if (gRxQueueCount < 0x32) { \
            (e) = gRxQueue + gRxQueueCount * 0x88; \
            *(u32 *)((e) + 4) = 1; \
            *(e) = (tag); \
            (e)[1] = (chunks); \
            gRxQueueCount++; \
        } \
    } while (0)

/* [LinkReceivePeerMessageTask] Per-peer receiver acknowledges announce/chunks and dispatches message tag. */
void sub_0806690C(u32 peer)
{
    u32 d[64];
    struct RxItem { u16 kind; u16 id; u32 rest[3]; } itemData;
    u32 myId;
    u8 *ack, *blk;
    u32 chunks;
    s32 tag;
    u32 i, j, last, wait, spawnKind, c;
    u32 *spawnTail;
    u8 *spawnRecord;
    u8 *pl, *ent, *e;
    struct RxV2 *v;

    myId = sub_080020F4();
    {
        u8 *p = sub_08002118(myId);
        u8 *q = (u8 *)sub_08002238(peer);
        ack = p + 0x14;
        ack += peer;
        blk = q + 8;
    }
restart:
    {
        /* phase A: wait for an announce */
        j = 1;
        do {
            sub_080003F0();
            if (blk[0] == 0xB1) {
                s32 t = blk[1];
                switch (t) {
                case 0x81 ... 0xB0:
                    j = 0;
                    tag = t;
                    chunks = blk[2];
                }
            }
            *ack = 0x80;
        } while (j != 0);
        /* phase B: ack the tag until the sender starts the chunks */
        wait = 0;
        do {
            *ack = tag;
            sub_080003F0();
            if (!(gRxLinkState & (1 << peer)))
                c = 0xB3;
            else {
                c = blk[1];
                wait++;
                if (wait > 0x3C)
                    break;
            }
        } while (c != 0xB2);
        if (wait > 0x3C)
            goto restart;
        /* phase C: receive the chunks */
        wait = 0;
        last = 0xFFFFFFFF;
        j = 0;
        {
            while (j < chunks) {
                j = blk[2] - 1;
                if (j < 0x100) {
                    j *= 2;
                    d[j] = *(u32 *)(blk + 4);
                    d[j + 1] = *(u32 *)(blk + 8);
                    *ack = 0x80 - blk[2];
                    sub_080003F0();
                    if (last == blk[2]) {
                        if (gRxLinkState & (1 << peer))
                            wait++;
                    } else {
                        wait = 0;
                        last = blk[2];
                    }
                    if (wait > 0x3C)
                        break;
                    j = blk[2] - 1;
                }
            }
        }
        if (wait > 0x3C && j < chunks)
            goto restart;
        *ack = blk[2];
        sub_0800224C();
        switch (tag - 0x81) {
        case 0: /* profile: 10 bytes -> Player+2 */
#if defined(REGION_USA) || defined(REGION_JP)
            CpuSet(d, gRxPlayers[peer].name, NAME_LENGTH);
#else
            {
                u8 *src = (u8 *)d;
                for (j = 0; j < 10; j++)
                    gRxPlayers[peer].name[j] = src[j];
            }
#endif
            break;
        case 1: /* two u16 at Player+0xC; remote also +0x64/+0x66 */
            gRxPlayers[peer].fC = d[0];
            gRxPlayers[peer].fE = d[0] >> 16;
            if (peer != sub_080020F4()) {
                gRxPlayers[peer].f64 = d[0];
                gRxPlayers[peer].f66 = d[0] >> 16;
            }
            break;
        case 2:
            if (peer != sub_080020F4())
                gRxPlayers[peer].f10 = d[0];
            break;
        case 3: /* ring of 9 words per peer */
            gRxRing2[peer][gRxRingIdx[peer]] = d[0];
            gRxRingIdx[peer]++;
            if (gRxRingIdx[peer] >= 9)
                gRxRingIdx[peer] = 9;
            break;
        case 4:
            CpuSet(d, gRxGameState + 0x22, 10);
            break;
        case 5:
            x_sub_080168FC(d);
            gRxFlag = 0;
            break;
        case 6:
            x_sub_08016A7C(d[0]);
            break;
        case 7: /* entity id == d[0]: set bit 1 of +0x7A */
            for (i = 0; i < 5; i++) {
                if ((gRxEntityMask & (1 << i)) && d[0] == gRxEnts[i].f2) {
                    gRxEnts[i].f7A |= 1;
                    break;
                }
            }
            break;
        case 8: /* remote only: entity id == d[0] -> state 10, flag 0x80 */
            if (peer != sub_080020F4()) {
                for (i = 0; i < 5; i++) {
                    if ((gRxEntityMask & (1 << i)) && d[0] == gRxEnts[i].f2) {
                        gRxEnts[i].fC = 10;
                        gRxEnts[i].f7A |= 0x80;
                        gRxEnts[i].f4A = gRxEnts[i].f5C;
                        gRxEnts[i].f4C = gRxEnts[i].f4A;
                        break;
                    }
                }
            }
            break;
        case 0x2F: /* tag 0xB0: entity id == d[0] -> state 10, flag 0x80 */
            for (i = 0; i < 5; i++) {
                if ((gRxEntityMask & (1 << i)) && d[0] == gRxEnts[i].f2) {
                    gRxEnts[i].f7A |= 0x80;
                    gRxEnts[i].fC = 10;
                    gRxEnts[i].f4A = gRxEnts[i].f5C;
                    gRxEnts[i].f4C = gRxEnts[i].f4A;
                    break;
                }
            }
            break;
        case 9: /* Player or entity hit, payload bytes 0/1 and halfword 4. */
            if (peer != sub_080020F4()) {
                u8 *hit = (u8 *)d;
                u8 *effect;
                u32 roll;
                if (hit[0] > 3) {
                    for (i = 0; i < 5; i++) {
                        if ((gRxEntityMask & (1 << i)) && hit[0] == gRxEnts[i].f2) {
                            if (!(*(u16 *)(hit + 4) & 0x8000))
                                gRxEnts[i].fC = 10;
                            gRxEnts[i].f58 = peer;
                            gRxEnts[i].f4A += *(u16 *)(hit + 4) & 0x7FFF;
                            gRxEnts[i].f4C = *(u16 *)(hit + 4);
                            gRxEnts[i].f62 = hit[1];
                            if (gRxEnts[i].f226 != 3)
                                gRxEnts[i].f5A |= 1 << peer;
                            x_sub_0801F2CC(&gRxEnts[i], hit);
                            {
                                u8 *eff = (u8 *)x_sub_0801E244(&gRxEnts[i], hit[1]);
                                if (eff != 0) {
                                    x_sub_0801DB94(gRxEnts[i].f0 + 4, eff, hit[1]);
                                } else {
                                    eff = (u8 *)x_sub_0801E104(&gRxEnts[i], 0);
                                    if (eff != 0)
                                        x_sub_0801DB94(gRxEnts[i].f0 + 4, eff, hit[1]);
                                }
                            }
                            if (hit[1] == 3)
                                x_sub_08021E44(gRxEnts[i].f0 + 4, 1);
                        }
                    }
                } else {
                    if (hit[0] == sub_080020F4()) {
                        x_sub_0801F320(&gRxPlayers[sub_080020F4()], d);
                        gRxPlayers[sub_080020F4()].f88 += *(u16 *)(hit + 4) & 0x7FFF;
                        gRxPlayers[sub_080020F4()].f110 = peer + 1;
                        roll = x_sub_080008C8() % 100U;
                        if ((u32)gRxPlayers[sub_080020F4()].f6D < roll) {
                            gRxPlayers[sub_080020F4()].f20 = 10;
                            effect = (u8 *)x_sub_0801E1A4(&gRxPlayers[sub_080020F4()], hit[1]);
                            if (effect != 0) {
                                x_sub_0801DB94(sub_080020F4(), effect, hit[1]);
                            } else {
                                effect = (u8 *)x_sub_0801E164(&gRxPlayers[sub_080020F4()], 0);
                                if (effect != 0)
                                    x_sub_0801DB94(sub_080020F4(), effect, hit[1]);
                            }
                        }
                        if (hit[1] == 3)
                            x_sub_08021E44(sub_080020F4(), 1);
                    }
                }
            }
            break;
        case 10:
            {
                u8 *hit = (u8 *)d;
                u8 *effect;
                if (hit[0] > 3) {
                    for (i = 0; i < 5; i++) {
                        if ((gRxEntityMask & (1 << i)) && hit[0] == gRxEnts[i].f2) {
                            effect = (u8 *)x_sub_0801E104(&gRxEnts[i], 0);
                            if (effect != 0) {
                                x_sub_0801DB94(i + 4, effect, hit[1]);
                                *(u16 *)(effect + 6) = *(u16 *)(hit + 4);
                            }
                            break;
                        }
                    }
                } else if (hit[0] == sub_080020F4()) {
                    effect = (u8 *)x_sub_0801E1A4(&gRxPlayers[sub_080020F4()], hit[1]);
                    if (effect != 0) {
                        x_sub_0801DB94(sub_080020F4(), effect, hit[1]);
                    } else {
                        effect = (u8 *)x_sub_0801E164(&gRxPlayers[sub_080020F4()], 0);
                        if (effect != 0)
                            x_sub_0801DB94(sub_080020F4(), effect, hit[1]);
                    }
                    *(u16 *)(effect + 6) = *(u16 *)(hit + 4);
                }
            }
            break;
        case 0xB:
            if (peer != sub_080020F4())
                gRxPlayers[peer].f30 = d[0];
            break;
        case 0xC:
            *(u32 *)(gRxGameState + 0x40) = d[0];
            x_sub_08056E64();
            break;
        case 0xD:
            if (peer != sub_080020F4())
                CpuSet(d, gRxPl58 + peer * PLAYER_SIZE, 0x0400000C);
            break;
        case 0xE:
            if (peer != sub_080020F4())
                CpuSet(d, gRxPl38 + peer * PLAYER_SIZE, 0x04000008);
            break;
        case 0xF:
            *(u32 *)(gRxGameState + 0x38) |= d[0];
            break;
        case 0x10: /* remote only: entity (id = d[1]>>16) velocity */
            v = (struct RxV2 *)d;
            if (peer != sub_080020F4()) {
                for (i = 0; i < 5; i++) {
                    if ((gRxEntityMask & (1 << i)) && ((u16 *)v)[3] == gRxEnts[i].f2) {
                        gRxEnts[i].f1FC = *v;
                        break;
                    }
                }
            }
            break;
        case 0x11:
            if (peer != sub_080020F4()) {
                for (i = 0; i < 5; i++) {
                    if ((gRxEntityMask & (1 << i)) && d[0] == gRxEnts[i].f2) {
                        gRxEnts[i].f14 = d[1];
                        gRxEnts[i].f18 = d[2];
                    }
                }
            }
            break;
        case 0x13: /* damage list: d[0] entries of {s16 amount, u8 target, u8 flag}, hp slots 0x24 bytes apart */
            if (peer != sub_080020F4()) {
                u32 *count = d;
                struct RxDmg { u16 amount; u8 target; u8 flag; } *src;
                for (j = 0; j < *count; j++) {
                    u16 state;
                    src = &((struct RxDmg *)(count + 1))[j];
                    state = gRxGs->slot[src->target].state;
                    if (state != 0xB)
                        if (state != 0xC) {
                            gRxGs->slot[src->target].hp -= src->amount;
                            if (gRxGs->slot[src->target].hp & 0x8000)
                                gRxGs->slot[src->target].hp = 0;
                            gRxGs->slot[src->target].f59E = src->flag;
                            gRxGs->slot[src->target].state = 0xA;
                        }
                }
            }
            break;
        case 0x14: /* Host spawn, using the sender's equipped record type. */
            if (sub_080020F4() == 0) {
                spawnRecord = (u8 *)x_sub_0805B2C4(d[0], d[1], gRxPlayers[peer].f148->kind, &d[2]);
                if (sub_08002164() > 1)
                    x_sub_0802230C(*(u32 *)spawnRecord, *(u32 *)(spawnRecord + 4), 1);
                if (gRxQueueCount <= 0x31) {
                    u8 *e;
                    e = gRxQueue + gRxQueueCount * 0x88;
                    *(u32 *)(e + 4) = 1;
                    e[0] = 0x98;
                    RxCopy8(spawnRecord, e + 8);
                    e[1] = 4;
                    gRxQueueCount++;
                }
            }
            break;
        case 0x15:
            if (sub_080020F4() == 0) {
                spawnRecord = (u8 *)x_sub_0805B2C4(d[0], d[1], (u16)d[2], &d[3]);
                if (sub_08002164() > 1)
                    x_sub_0802230C(*(u32 *)spawnRecord, *(u32 *)(spawnRecord + 4), 1);
                if (gRxQueueCount <= 0x31) {
                    u8 *e;
                    e = gRxQueue + gRxQueueCount * 0x88;
                    *(u32 *)(e + 4) = 1;
                    e[0] = 0x98;
                    RxCopy8(spawnRecord, e + 8);
                    e[1] = 4;
                    gRxQueueCount++;
                }
            }
            break;
        case 0x16:
            if (sub_080020F4() == 0) {
                u8 *record16;
                if (x_sub_0805D37C(d[0], d[1], gRxPlayers[peer].f148->kind) == 0) {
                    record16 = (u8 *)x_sub_0805B2C4(d[0], d[1], gRxPlayers[peer].f148->kind, &d[2]);
                    if (gRxQueueCount <= 0x31) {
                        u8 *e;
                        e = gRxQueue + gRxQueueCount * 0x88;
                        *(u32 *)(e + 4) = 1;
                        e[0] = 0x98;
                        RxCopy8(record16, e + 8);
                        e[1] = 4;
                        gRxQueueCount++;
                    }
                }
            }
            break;
        case 0x17:
            if (sub_080020F4() != 0) {
                *(struct RxBlk32 *)x_sub_0805B618() = *(struct RxBlk32 *)d;
            }
            break;
        case 0x18:
            if (sub_080020F4() == 0) {
                u8 *record = (u8 *)x_sub_0805D460((u16)d[0]);
                if (record == 0) {
                    u16 pid = peer;
                    if (gRxQueueCount <= 0x31) {
                        u8 *e;
                        e = gRxQueue + gRxQueueCount * 0x88;
                        *(u32 *)(e + 4) = 1;
                        e[0] = 0x9A;
                        *(u32 *)(e + 8) = pid << 16;
                        *(u32 *)(e + 12) = *(u16 *)(record + 12);
                        e[1] = 1;
                        gRxQueueCount++;
                    }
                } else {
                    u16 pid;
                    u32 one;
                    *(u16 *)(record + 10) = 2;
                    pid = peer;
                    one = 1;
                    if (gRxQueueCount <= 0x31) {
                        u8 *e;
                        e = gRxQueue + gRxQueueCount * 0x88;
                        *(u32 *)(e + 4) = one;
                        e[0] = 0x9A;
                        *(u32 *)(e + 8) = (pid << 16) | one;
                        *(u32 *)(e + 12) = *(u16 *)(record + 12);
                        e[1] = one;
                        gRxQueueCount++;
                    }
                }
            }
            break;
        case 0x19:
            if ((d[0] >> 16) == myId) {
                if ((d[0] & 0xFFFF) != 0) {
                    u8 *record;
                    u8 *item;
                    if (myId == 0)
                        record = (u8 *)x_sub_0805D498((u16)d[1]);
                    else
                        record = (u8 *)x_sub_0805D460((u16)d[1]);
                    item = record + 16;
                    if (x_sub_0805AB20(item) != 0) {
                        if (gRxQueueCount <= 0x31) {
                            u8 *e;
                            e = gRxQueue + gRxQueueCount * 0x88;
                            *(u32 *)(e + 4) = 1;
                            e[0] = 0x9B;
                            *(u32 *)(e + 8) = *(u16 *)(record + 12);
                            e[1] = 1;
                            gRxQueueCount++;
                        }
                        x_sub_0805865C(0x26);
                    } else {
                        if (gRxQueueCount <= 0x31) {
                            u8 *e;
                            e = gRxQueue + gRxQueueCount * 0x88;
                            *(u32 *)(e + 4) = 1;
                            e[0] = 0x9B;
                            *(u32 *)(e + 8) = *(u16 *)(record + 12);
                            e[1] = 1;
                            gRxQueueCount++;
                        }
                        x_sub_08066490(*(u32 *)record, *(u32 *)(record + 4), item);
                    }
                }
                gRxPlayers[myId].f30 &= 0xFFFFBFFF;
            }
            break;
        case 0x1A:
            x_sub_0805D4C4((u16)d[0]);
            break;
        case 0x1B:
            {
                u8 *target = (u8 *)x_sub_08019BF8(d[0] >> 16);
                u8 *item = (u8 *)x_sub_08007290((d[0] & 0xFFFF) | 0x100000);
                u8 *effect;
                s32 limit;
                switch (*(u16 *)(item + ITEM_FIELD(0xA0)) - 1) {
                case 0:
                case 18:
                    limit = (s32)((d[1] * 40 + 100) * *(u16 *)(item + ITEM_FIELD(0xA2))) / 100;
                    *(u16 *)(target + 0x5C) += limit;
                    if (*(s16 *)(target + 0x5C) > *(s16 *)(target + ENEMY_DATA_FIELD(0x20A)) * 3)
                        *(u16 *)(target + 0x5C) = *(s16 *)(target + ENEMY_DATA_FIELD(0x20A)) * 3;
                    break;
                case 5:
                    *(u16 *)(target + ENEMY_DATA_FIELD(0x204)) += *(u16 *)(item + ITEM_FIELD(0xA2));
                    break;
                case 6:
                    *(u16 *)(target + ENEMY_DATA_FIELD(0x206)) += *(u16 *)(item + ITEM_FIELD(0xA2));
                    break;
                case 8:
                    *(u16 *)(target + ENEMY_DATA_FIELD(0x20A)) += *(u16 *)(item + ITEM_FIELD(0xA2));
                    break;
                case 7:
                    *(u16 *)(target + ENEMY_DATA_FIELD(0x208)) += *(u16 *)(item + ITEM_FIELD(0xA2));
                    break;
                case 9:
                    effect = (u8 *)x_sub_0801E104(target, 0);
                    if (effect != 0) {
                        x_sub_0801DB94(*(u16 *)target + 4, effect, 6);
                        *(u32 *)(effect + 0x18) = d[1];
                    }
                    break;
                case 10:
                    effect = (u8 *)x_sub_0801E104(target, 0);
                    if (effect != 0) {
                        x_sub_0801DB94(*(u16 *)target + 4, effect, 7);
                        *(u32 *)(effect + 0x18) = d[1];
                    }
                    break;
                }
            }
            break;
        case 0x1C:
            if ((d[0] & 0xFFFF) == myId) {
                itemData.kind = 1;
                itemData.id = d[0] >> 16;
                if (x_sub_0805BD5C(&itemData, d[1]) == 0) {
                    if (x_sub_0805AB20(&itemData) == 0)
                        x_sub_08066490(gRxPlayers[myId].f8C, gRxPlayers[myId].f90, &itemData);
                } else if (*(u32 *)&itemData == 0x60001 && x_sub_0800CC98() != 0) {
                    *(u32 *)(gRxMiscP + 0x24) = 0;
                }
            }
            break;
        case 0x1D: /* tag 0x9E */
            x_sub_08065918(&gRxPlayers[peer], d[0]);
            break;
        case 0x1E:
            x_sub_0800D12C();
            x_sub_08056FB8(gRxPlayers[myId].f2E, gRxPlayers[myId].f2C);
            x_sub_08057170();
            x_sub_0805865C(0x24);
            break;
        case 0x1F:
            x_sub_0801D7AC(peer, myId, d[0] >> 16, d[0] & 0xFFFF);
            break;
        case 0x20:
            for (i = 0; i < 5; i++) {
                if ((gRxEntityMask & (1 << i)) && (d[0] & 0xFF) == gRxEnts[i].f2) {
                    gRxEnts[i].f1FC.b1 |= 2;
                    gRxEnts[i].f8A = 0;
                    *(u16 *)(gRxGameState + 0xC) = 1;
                    break;
                }
            }
            break;
        case 0x21:
            {
                struct RxPlayer *pls;
                u32 dur, off;
                i = 0;
                pls = gRxPlayers;
                off = 0;
                dur = 0x168;
#if defined(REGION_USA) || defined(REGION_JP)
                for (; i < 5; i++) {
                    struct RxEnt *ent; u8 *b;
                    if ((gRxEntityMask & (1 << i)) && (b = (u8 *)gRxEnts, d[0] == (ent = (struct RxEnt *)(ENEMY_SIZE * i + (u32)b))->f2)) {
                        struct RxEff *effect = (struct RxEff *)x_sub_0801E104(ent, d[1]);
#else
                for (; i < 5; off += sizeof(struct RxEnt), i++) {
                    if ((gRxEntityMask & (1 << i)) && d[0] == ((struct RxEnt *)(off + (u32)gRxEnts))->f2) {
                        struct RxEff *effect = (struct RxEff *)x_sub_0801E104((struct RxEnt *)(off + (u32)gRxEnts), d[1]);
#endif
                        if (effect != 0) {
                            effect->f4 = d[1];
                            effect->f2 = peer;
                            if (pls[effect->f2].fC == 5 && effect->f4 - 6 == 0)
                                effect->f0 = dur;
                        }
                    }
                }
            }
            break;
        case 0x22:
            x_sub_08057328(d[1], d[0]);
            break;
        case 0x23:
            x_sub_08057430(d[1], d[0], d[2]);
            break;
        case 0x24:
            x_sub_080793BC(peer);
            break;
        case 0x25:
            gRxPlayers[peer].f11E = *(u16 *)d;
            break;
        case 0x26:
            if (d[0] == myId) {
                gRxPlayers[myId].fC4 = gRxPlayers[myId].f62;
                *(u32 *)(&gRxPlayers[myId].f30) &= 0xFFFFDFFF;
                gRxPlayers[myId].f68 = 1;
                if (gRxPlayers[myId].f20 == 0xB)
                    gRxPlayers[myId].f20 = 0;
                if (gRxQueueCount <= 0x31) {
                    u8 *e;
                    e = gRxQueue + gRxQueueCount * 0x88;
                    *(u32 *)(e + 4) = 1;
                    e[0] = 0x8C;
                    *(u32 *)(e + 8) = *(u32 *)(&gRxPlayers[sub_080020F4()].f30);
                    e[1] = 1;
                    gRxQueueCount++;
                }
                sub_0806617C();
                x_sub_08022200(*(u16 *)&gRxPlayers[myId], gRxPlayers[myId].fE0);
                switch (gRxPlayers[myId].fE0 - 1) {
                case 0: *(u16 *)(gRxProfile + SAVE_FIELD(0x24)) += 1; break;
                case 1: *(u16 *)(gRxProfile + SAVE_FIELD(0x26)) += 1; break;
                case 2: *(u16 *)(gRxProfile + SAVE_FIELD(0x28)) += 1; break;
                case 3: *(u16 *)(gRxProfile + SAVE_FIELD(0x2A)) += 1; break;
                case 4: *(u16 *)(gRxProfile + SAVE_FIELD(0x2C)) += 1; break;
                case 5: *(u16 *)(gRxProfile + SAVE_FIELD(0x2E)) += 1; break;
                }
            }
            x_sub_0805865C(0x91);
            x_sub_08074DE8(d[0], 8);
            break;
        case 0x27:
            x_sub_08079888(d[0] & 0xFFFF, d[1], d[2], (d[0] >> 16) & 0xFFFF, d[3]);
            break;
        case 0x28:
            x_sub_08065C50(d[0]);
            break;
        case 0x29:
            x_sub_08079CC4(d[0] & 0xFFFF, d[1], d[2], (d[0] >> 16) & 0xFFFF, d[3]);
            break;
        case 0x2A:
            if (x_sub_0800CE30() != 0) {
                u8 *gs = ((u8 *)gRxGs2);
                *(u32 *)(gs + 0x7C) = d[0];
                *(u32 *)(gs + 0x80) = d[1];
                *(u32 *)(gs + 0x74) = 0;
                *(u32 *)(gs + 0x78) = 0;
            } else {
                u8 *gs = ((u8 *)gRxGs2);
                *(u32 *)(gs + 0x74) = d[0];
                *(u32 *)(gs + 0x78) = d[1];
                *(u32 *)(gs + 0x7C) = 0;
                *(u32 *)(gs + 0x80) = 0;
            }
            {
                u8 *src = (u8 *)&d[2];
                u32 n, k;
                n = 7;
                for (k = 0; k < n; k++)
                    gRxGs2->grp[0].a[k] = *src++;
                for (k = 0; k < n; k++)
                    gRxGs2->grp[1].a[k] = *src++;
                n = 5;
                for (k = 0; k < n; k++)
                    gRxGs2->grp[0].b[k] = *src++;
                for (k = 0; k < n; k++)
                    gRxGs2->grp[1].b[k] = *src++;
                if (*src != 0)
                    *(u32 *)(((u8 *)gRxGs2) + 0x70) = 1;
                else
                    *(u32 *)(((u8 *)gRxGs2) + 0x70) = 2;
            }
            break;
        case 0x2B:
            gRxByteA = d[0];
            break;
        case 0x2C:
            gRxByteB = d[0];
            break;
        case 0x2D:
            gRxByteC = d[0];
            break;
        case 0x12:
        case 0x2E:
            x_sub_08056E24();
            break;
        default:
            break;
        }
        goto restart;
    }
}
/* [StartLinkPeerReceiverTask] If indexed task is inactive, assigns6690C, allocates0xC00 bytes, sets
 * stackend+0xBFC and taskflags/state, starts it with peerindex. Task field+8 is not interpreted as priority. */
void sub_08067A68(u32 index)
{
    struct Task { u32 pad[2]; u32 type; void (*fn)(u32); u8 *stack; u8 pad14[12]; u8 *mem; u32 state; };
    u8 *mem;
    struct Task *entry;
    u32 active;
    active = sub_08000470(gUnk_03006258 + index * 0x28);
    if (active == 0) {
        ((struct Task *)(index * 0x28 + gUnk_03006258))->fn = sub_0806690C;
        mem = (u8 *)sub_08001494(0xC00);
        entry = (struct Task *)(index * 0x28 + gUnk_03006258);
        entry->mem = mem;
        entry->stack = mem + 0xBFC;
        entry->type = 0x65;
        entry->state = active;
        sub_08000274(entry, index);
    }
}
/* [UnusedReturnOneStub5] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AC0(void) {
    return 1;
}
/* [UnusedReturnOneStub6] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AC4(void) {
    return 1;
}
/* [UnusedReturnOneStub7] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AC8(void) {
    return 1;
}
/* [UnusedReturnOneStub8] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067ACC(void) {
    return 1;
}
/* [UnusedReturnOneStub9] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AD0(void) {
    return 1;
}
/* [UnusedReturnOneStub10] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AD4(void) {
    return 1;
}
/* [UnusedReturnOneStub11] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AD8(void) {
    return 1;
}
/* [UnusedReturnOneStub12] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067ADC(void) {
    return 1;
}
/* [UnusedReturnOneStub13] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AE0(void) {
    return 1;
}
/* [UnusedReturnOneStub14] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AE4(void) {
    return 1;
}
/* [UnusedReturnOneStub15] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AE8(void) {
    return 1;
}
/* [UnusedNoOpStub1] Empty void body; ordinal distinguishes three identical no-op implementations in canonical
 * address order. No callback or gameplay role is claimed. */
void sub_08067AEC(void) {

}
/* [UnusedReturnOneStub16] Exact literal-one body; ordinal only distinguishes identical implementations in
 * canonical address order, continuing variants1..4. No hidden gameplay role is claimed. */
s32 sub_08067AF0(void) {
    return 1;
}
/* [UnusedNoOpStub2] Empty void body; ordinal distinguishes three identical no-op implementations in canonical
 * address order. No callback or gameplay role is claimed. */
void sub_08067AF4(void) {

}
/* [UnusedNoOpStub3] Empty void body; ordinal distinguishes three identical no-op implementations in canonical
 * address order. No callback or gameplay role is claimed. */
void sub_08067AF8(void) {

}
/* [StartLinkMessageTasks] Initializes outgoing queue-monitor task66898 with0x400-byte allocation and68670
 * cleanup; then starts67A68 for every connected player, including ownID. No transport/session initialization
 * inferred beyond these task creations. */
void sub_08067AFC(void)
{
    extern u8 task[] asm("gUnk_03006310");
    u8 *obj;
    u32 mem;
    u32 i;
    obj = task;
    *(u32 *)(obj+0xC) = (u32)sub_08066898;
    mem = (u32)sub_08001494(0x400);
    *(u32 *)(obj+0x20) = mem;
    *(u32 *)(obj+0x10) = mem + 0x3FC;
    *(u32 *)(obj+8) = 0x65;
    *(u32 *)(obj+0x24) = (u32)sub_08068670;
    sub_08000274(obj);
    for (i = 0; i < sub_08002164(); i++) sub_08067A68(i);
}
