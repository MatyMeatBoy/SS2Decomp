#include "global.h"

void sub_08006D5C_(u16 n) __asm__("sub_08006D5C");

void sub_08006E84_(void) __asm__("sub_08006E84");

/* [AudioStartOrChangeSong] Matching game wrapper calls m4aSongNumStartOrChange. Checks song ID<=0x1AB before
 * delegating. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006D24(u16 arg0) {
    u16 temp_r1;

    temp_r1 = arg0;
    if ((u32) temp_r1 <= 0x1ABU) {
        m4aSongNumStartOrChange(temp_r1);
    }
}
/* [AudioStartOrContinueSong] Matching game wrapper calls m4aSongNumStartOrContinue. Checks song ID<=0x1AB
 * before delegating. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006D40(u16 arg0) {
    u16 temp_r1;

    temp_r1 = arg0;
    if ((u32) temp_r1 <= 0x1ABU) {
        m4aSongNumStartOrContinue(temp_r1);
    }
}
/* [AudioStopSong] Matching game wrapper calls m4aSongNumStop. Existing trailing-underscore C alias resolves to
 * the canonical function. Checks song ID<=0x1AB. The wrapper remains game-domain; the named SDK callee is a
 * separate function. */
void sub_08006D5C_(u16 n)
{
    if (n <= 0x1AB)
        m4aSongNumStop(n);
}
/* [AudioContinueSong] Matching game wrapper calls m4aSongNumContinue. Checks song ID<=0x1AB before delegating.
 * The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006D78(u16 arg0) {
    u16 temp_r1;

    temp_r1 = arg0;
    if ((u32) temp_r1 <= 0x1ABU) {
        m4aSongNumContinue(temp_r1);
    }
}
/* [AudioStartPlayer] Matching game wrapper calls MPlayStart. Forwards music-player and song-header pointers.
 * The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006D94(struct MusicPlayerInfo *mplayInfo, struct SongHeader *songHeader) {
    MPlayStart(mplayInfo, songHeader);
}
/* [AudioStopPlayer] Matching game wrapper calls m4aMPlayStop. Forwards the supplied music-player pointer. The
 * wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006DA0(struct MusicPlayerInfo *mplayInfo) {
    m4aMPlayStop(mplayInfo);
}
/* [AudioStopAllPlayers] Matching game wrapper calls m4aMPlayAllStop. Direct no-argument wrapper. The wrapper
 * remains game-domain; the named SDK callee is a separate function. */
void sub_08006DAC(void) {
    m4aMPlayAllStop();
}
/* [AudioContinueAllPlayers] Matching game wrapper calls m4aMPlayAllContinue. Direct no-argument wrapper. The
 * wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006DB8(void) {
    m4aMPlayAllContinue();
}
/* [AudioFadeOutPlayer] Matching game wrapper calls m4aMPlayFadeOut. Forwards music-player pointer and fade
 * speed. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006DC4(struct MusicPlayerInfo *mplayInfo, u16 speed) {
    m4aMPlayFadeOut(mplayInfo, speed);
}
/* [AudioSetPlayerTempo] Matching game wrapper calls m4aMPlayTempoControl. Forwards player pointer and tempo.
 * The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006DD4(struct MusicPlayerInfo *mplayInfo, u16 tempo) {
    m4aMPlayTempoControl(mplayInfo, tempo);
}
/* [AudioSetTrackVolume] Matching game wrapper calls m4aMPlayVolumeControl. Forwards player pointer, track mask
 * and volume. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006DE4(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u16 volume) {
    m4aMPlayVolumeControl(mplayInfo, trackBits, volume);
}
/* [AudioSetTrackPitch] Matching game wrapper calls m4aMPlayPitchControl. Forwards player pointer, track mask
 * and signed pitch. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006DF8(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s16 pitch) {
    m4aMPlayPitchControl(mplayInfo, trackBits, pitch);
}
/* [AudioSetTrackPan] Matching game wrapper calls m4aMPlayPanpotControl. Forwards player pointer, track mask
 * and signed pan. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006E0C(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s8 pan) {
    m4aMPlayPanpotControl(mplayInfo, trackBits, pan);
}
/* [AudioSetTrackModDepth] Matching game wrapper calls m4aMPlayModDepthSet. Forwards player pointer, track mask
 * and modulation depth. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006E20(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 modDepth) {
    m4aMPlayModDepthSet(mplayInfo, trackBits, modDepth);
}
/* [AudioSetTrackLfoSpeed] Matching game wrapper calls m4aMPlayLFOSpeedSet. Forwards player pointer, track mask
 * and LFO speed. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006E34(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 lfoSpeed) {
    m4aMPlayLFOSpeedSet(mplayInfo, trackBits, lfoSpeed);
}
/* [AudioInitializePlayerImmediately] Matching game wrapper calls m4aMPlayImmInit. Forwards music-player
 * pointer. The wrapper remains game-domain; the named SDK callee is a separate function. */
void sub_08006E48(struct MusicPlayerInfo *mplayInfo) {
    m4aMPlayImmInit(mplayInfo);
}
/* [UnusedNoOpStub11] Complete void body is empty; ordinal distinguishes identical behavior at separate
 * canonical entries. */
void sub_08006E54(void) {

}
/* [StartSong98] Only statement calls m4aSongNumStart(0x62); this wrapper does not test mute or gameplay flags. */
void sub_08006E58(void) {
    m4aSongNumStart(0x62);
}
/* [AudioSetSongPlaybackGuard] Stores the input low byte as a word in playback guard 0x030028AC. When zero,
 * additionally stops only the first music player at 0x030075C0; when nonzero, does not start or resume any
 * player. Matched guarded song-start sub_08006C70 tests this value. It does not globally enable/disable every
 * sound API or stop all four players. */
void sub_08006E64(u8 v)
{
    gUnk_030028AC = v;
    if (v == 0)
        m4aMPlayStop(&gUnk_030075C0
                     );
}
/* [StartAudioDisplayIdleTask] Allocates a 0x400-byte stack for task control 0x03002880, selects callback
 * sub_08006BC0 and destructor sub_08006BE8, sets its scheduling-order key to 1000 and starts it with zero. The
 * callback clears playback state, enables display, stops players, enables sound VSync and yields forever; the
 * destructor stops players and disables sound VSync. This starter has no allocation-failure or
 * already-scheduled guard. */
void sub_08006E84_(void)
{
    u8 *p = sub_08001494(
        0x400);
    gUnk_03002880.fC = sub_08006BC0;
    gUnk_03002880.f10 = p + 0x3FC;
    gUnk_03002880.f20 = p;
    gUnk_03002880.f8 = 1000;
    gUnk_03002880.f18 = 0;
    gUnk_03002880.f0 = 0;
    gUnk_03002880.f24 = sub_08006BE8;
    sub_08000274((void *)&gUnk_03002880,
                 0);
}
/* [AudioFadeOutFirstPlayer] Passes the input low halfword as fade speed to m4aMPlayFadeOut for the first
 * music-player structure at 0x030075C0. Does not select a player from an index, fade all players or clear the
 * tracked-song state by itself. */
void sub_08006EC8(u16 s)
{
    m4aMPlayFadeOut((struct MusicPlayerInfo *)&gUnk_030075C0,
                    s);
}
struct ResourceHeader6EE0 { u32 first, second; u32 offsets[10]; };
struct ResourceBlock6EE0 { u32 count; u32 offsets[1]; };
extern u8 gUnk_084506D0[], gUnk_08434738[], gUnk_0843B8C8[], gUnk_08442498[];
extern u8 gUnk_084303B8[], gUnk_0844A820[], gUnk_0844EB50[], gUnk_0842A6D4[];
extern u8 gUnk_084742BC[], gUnk_0842A38C[], gUnk_0847838C[];
extern u8 *gUnk_0838AFF0[], *gUnk_084009A4[], *gUnk_08428C38[], *gUnk_083D8AEC[], *gUnk_083B0B4C[];
/* [ResolveResourceByEncodedId] Dispatches category=(id>>16)&0xFFF, index=id&0xFFFF. Categories0..9 resolve
 * section-relative offsets in supplied archive;1/3/6 use even entries and7/9/8 use odd partners.
 * Categories11..22 select fixed game tables/records;10 or>22 returns0. No general index bounds checks. Runtime
 * source role, not SDK provenance. */
s32 sub_08006EE0(s32 value, s32 *archive)
{
    u8 *resource;
    struct ResourceHeader6EE0 *header = (struct ResourceHeader6EE0 *)archive;
    u32 kind = ((u32)value << 4) >> 20;
    switch (kind) {
    case 7: resource = (u8 *)header + header->offsets[1]; break;
    case 8: resource = (u8 *)header + header->offsets[6]; break;
    case 9: resource = (u8 *)header + header->offsets[3]; break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        resource = (u8 *)header + header->offsets[kind]; break;
    case 11: resource = gUnk_084506D0 + ITEM_FIELD(0xC4) * (value & 0xFFFF); break;
    case 12: resource = gUnk_08434738 + EQUIP_FIELD(0xB8) * (value & 0xFFFF); break;
    case 13: resource = gUnk_0843B8C8 + EQUIP_FIELD(0xB8) * (value & 0xFFFF); break;
    case 14: resource = gUnk_08442498 + GLOVE_SIZE * (value & 0xFFFF); break;
    case 15: resource = gUnk_084303B8 + ITEM_FIELD(0xB4) * (value & 0xFFFF); break;
    case 16: resource = gUnk_0844A820 + ITEM_FIELD(0xAC) * (value & 0xFFFF); break;
    case 17: resource = gUnk_0844EB50 + ITEM_FIELD(0xB0) * (value & 0xFFFF); break;
    case 18: resource = gUnk_0842A6D4 + ITEM_FIELD(0xA4) * (value & 0xFFFF); break;
    case 19: resource = gUnk_084742BC + ITEM_FIELD(0xB0) * (value & 0xFFFF); break;
    case 20:
#if defined(REGION_USA) || defined(REGION_JP)
        /* USA and JP have a sixth text table, without an EU counterpart (no EU symbol: regional address). */
        {
            u8 **table;
            switch ((u32)gUnk_03003470) {
            case 0: table = gUnk_0838AFF0; break;
            case 1: table = gUnk_084009A4; break;
            case 2: table = gUnk_08428C38; break;
            case 3: table = gUnk_083D8AEC; break;
            case 4: table = gUnk_083B0B4C; break;
#ifdef REGION_JP
            case 5: table = (u8 **)0x083941B4; break;
#else
            case 5: table = (u8 **)0x083DB468; break;
#endif
            default: goto done20;
            }
            resource = table[value & 0xFFFF];
        }
    done20:
#else
        switch ((u32)gUnk_03003470) {
        case 0: resource = gUnk_0838AFF0[value & 0xFFFF]; break;
        case 1: resource = gUnk_084009A4[value & 0xFFFF]; break;
        case 2: resource = gUnk_08428C38[value & 0xFFFF]; break;
        case 4: resource = gUnk_083B0B4C[value & 0xFFFF]; break;
        case 3: resource = gUnk_083D8AEC[value & 0xFFFF]; break;
        }
#endif
        break;
    case 21: resource = gUnk_0842A38C + ITEM_FIELD(0xA8) * (value & 0xFFFF); break;
    case 22: resource = gUnk_0847838C; break;
    default: return 0;
    }
    switch (kind) {
    case 0: case 2:
        { u32 offset = (value & 0xFFFF) << 2; u8 *entry = resource + 4; entry += offset; resource += *(u32 *)entry; }; break;
    case 5:
        { u32 offset = (value & 0xFFFF) << 2; u8 *entry = resource + 4; entry += offset; resource += *(u32 *)entry; }; break;
    case 4:
        { u32 offset = (value & 0xFFFF) << 2; u8 *entry = resource + 4; entry += offset; resource += *(u32 *)entry; }; break;
    case 1: case 3: case 6:
        { u32 offset = ((value & 0xFFFF) * 2) << 2; u8 *entry = resource + 4; entry += offset; resource += *(u32 *)entry; }; break;
    case 7: case 8: case 9:
        { u32 offset = ((value & 0xFFFF) * 2 + 1) << 2; u8 *entry = resource + 4; entry += offset; resource += *(u32 *)entry; }; break;
    }
    return (s32)resource;
}
struct ResourceTable7164 { u32 first, second; u32 offsets[10]; };
/* [GetMainResourceCategoryCount] Uses category arg&0xFFF and primaryarchive gUnk_08518938; categories0..9
 * return section word0, others return explicit hardcoded counts/zero. Count is logical entries, not
 * uniqueassets nor decodedbytes. */
s32 sub_08007164(u32 value)
{
    register s32 result asm("r4");
    u8 *base = (u8 *)&gUnk_08518938;
    struct ResourceTable7164 *header = (struct ResourceTable7164 *)base;
    u8 *resource;
    u32 kind = value & 0xFFF;
    switch (kind) {
    case 7: resource = base + header->offsets[1]; break;
    case 8: resource = base + header->offsets[6]; break;
    case 9: resource = base + header->offsets[3]; break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        resource = base + header->offsets[kind]; break;
    case 11: return 0x2EB;
    case 12: return 0x9E;
    case 13: return 0x96;
    case 14: return 0xB7;
    case 15: return 0x60;
    case 17: return 0x28;
    case 16: return 0x64;
    case 20: return 0x5D5;
    case 18: return 0x91;
    case 19: return 0x59;
    case 21: return 5;
    default: return 0;
    }
    switch (kind) {
    case 0: result = *(s32 *)resource; break;
    case 1: result = *(s32 *)resource; break;
    case 2: result = *(s32 *)resource; break;
    case 3: result = *(s32 *)resource; break;
    case 4: result = *(s32 *)resource; break;
    case 5: result = *(s32 *)resource; break;
    case 6: result = *(s32 *)resource; break;
    case 7: result = *(s32 *)resource; break;
    case 8: result = *(s32 *)resource; break;
    case 9: result = *(s32 *)resource; break;
    }
    return result;
}
/* [ResolveAuxResourceById] Passes encoded resource id and gUnk_08E3FB54 to06EE0. Own EUdump root at0xE3FB54
 * also starts SSDT. Does not validate id or prove contents of every auxsection. */
s32 sub_08007280(M2C_UNK arg0) {
    return sub_08006EE0(arg0, &gUnk_08E3FB54);
}
/* [ResolveMainResourceById] Passes encoded resource id and gUnk_08518938 to06EE0. Own EUdump root at0x518938
 * starts SSDT. Used by font initializer1A70C and many graphics/text consumers. */
s32 sub_08007290(s32 arg0) {
    return sub_08006EE0(arg0, &gUnk_08518938);
}
struct Root4OamData { u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2; u32 x:9; u32 matrixNum:5; u32 size:2; u16 tileNum:10; u16 priority:2; u16 paletteNum:4; u16 affineParam; };
struct Root4SpriteOam { s8 y; u8 unk1; u16 x:9; u16 unk2_9:7; u16 tileNum:10; u16 unk4_10:6; u16 unk6; };
struct Root4SpriteFrame { u16 unk0; u16 count; u32 unk4; s32 oams; };
struct Root4SpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4SpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern struct Root4OamData root4OamBuffer[] asm("gUnk_03001330");
extern u32 root4OamUsed asm("gUnk_030028B4");
s32 oamDraw004(s32,s32,u16,u16,u8,u8,struct Root4SpriteRecord *,u16) asm("sub_080072A0");
/* [EmitSpriteFrameObjects] Appends selected animation/frame object attributes to shadow OAM, adds screen
 * offsets, overrides priority/palette and rebases tiles relative to first source object. Signed nine-bit x and
 * signed byte y outside padded screen bounds become zero-size objects at y160. Initial used>128 or
 * postincrement used>128 returns0, potentially after partial writes; invalid animation/frame emits nothing and
 * returns1. Initial used128 is permitted before first write. */
s32 oamDraw004(s32 x, s32 y, u16 anim, u16 frame, u8 priority, u8 palette,
                    struct Root4SpriteRecord *record, u16 tileBase)
{
    struct Root4SpriteFrame *frames;
    u32 anims;
    u32 list;
    struct Root4SpriteAnim *entry;
    struct Root4SpriteOam *src;
    struct Root4OamData *dest;
    u32 firstTile;
    u32 i;
    s32 objX;
    s32 objY;
    u32 count;

    count = root4OamUsed;
    if (count > 128)
        return 0;
    frames = (struct Root4SpriteFrame *)((u8 *)record + record->frames);
    anims = (u32)record + record->anims;
    if (anim < record->animCount)
    {
        entry = (struct Root4SpriteAnim *)(anim * sizeof(struct Root4SpriteAnim) + anims);
        if (entry->frameCount > frame)
        {
            list = entry->frames + (u32)entry;
            list += frame * 4;
            frames += *(u16 *)list;
            src = (struct Root4SpriteOam *)((u8 *)frames + frames->oams);
            firstTile = src->tileNum;
            dest = &root4OamBuffer[count];
            for (i = 0; i < frames->count; i++, dest++, src++)
            {
                ((u16 *)dest)[0] = ((u16 *)src)[0];
                ((u16 *)dest)[1] = ((u16 *)src)[1];
                ((u16 *)dest)[2] = ((u16 *)src)[2];



                do
                {
                    objX = ((struct Root4OamData *)src)->x << 23;
                    objX >>= 23;
                    objY = src->y;
                    objY += y;
                    objX += x;
                } while (0);
                dest->priority = priority;
                dest->paletteNum = palette;
                if ((u32)(objX + 64) > 304)
                {
                    dest->shape = 0;
                    dest->size = 0;
                    objY = 160;
                }
                if ((u32)(objY + 64) > 224)
                {
                    dest->shape = 0;
                    dest->size = 0;
                    objY = 160;
                }
                dest->x = objX;
                dest->y = objY;
                dest->tileNum -= firstTile;
                dest->tileNum += tileBase;
                if (++root4OamUsed > 128)
                    return 0;
            }
        }
    }
    return 1;
}
struct Root4TileSpriteOam { s8 y; u8 unk1_0:6; u8 shape:2; s16 x:9; u16 unk2_9:5; u16 size:2; u16 tileNum:10; u16 tileHi:2; u16 unk4_12:4; u16 unk6; };
struct Root4TileSpriteFrame { u16 unk0; u16 count; u32 unk4; s32 oams; };
struct Root4TileSpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4TileSpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern void tileQueue004(const void *src, void *dest, u32 size) asm("sub_08001348");
void oamFrameTiles004(u16, u16, struct Root4TileSpriteRecord *, u8 *, u8 *) asm("sub_08007434");
/* [QueueSpriteFrameTileRows] Resolves animation frame then queues tile-row copies for each object shape/size.
 * Source starts at tiles+tileNumber*0x400, destination at vram+(tileNumber-firstTile)*32; row stride is0x400.
 * Frame outside selected animation count does nothing; animation index is not checked. Nonsquare size switches
 * contain literalcase4 rather than3, so not every hardware size has a copy branch. */
void oamFrameTiles004(u16 anim, u16 frame, struct Root4TileSpriteRecord *record, u8 *tiles, u8 *vram)
{
    struct Root4TileSpriteFrame *frames;
    struct Root4TileSpriteAnim *entry;
    struct Root4TileSpriteOam *obj;
    u32 anims;
    u32 list;
    u32 firstTile;
    u32 i;
    u8 *src;
    u8 *dest;

    frames = (struct Root4TileSpriteFrame *)(record->frames + (u32)record);
    anims = (u32)record + record->anims;
    entry = (struct Root4TileSpriteAnim *)(anim * sizeof(struct Root4TileSpriteAnim) + anims);
    if (entry->frameCount > frame)
    {
        list = entry->frames + (u32)entry;
        list += frame * 4;
        frames += *(u16 *)list;

        obj = (struct Root4TileSpriteOam *)frames->oams;
        obj = (struct Root4TileSpriteOam *)((u32)obj + (u32)frames);
        firstTile = obj->tileNum;
        for (i = 0; i < frames->count; i++, obj++)
        {
            dest = vram + (obj->tileNum - firstTile) * 32;
            src = tiles + obj->tileNum * 0x400;
            switch (obj->shape)
            {
            case 0:
                switch (obj->size)
                {
                case 0:
                    { tileQueue004(src, dest, 0x20); src += 0x400; dest += 0x400; }
                    break;
                case 1:
                    { tileQueue004(src, dest, 0x40); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x40); src += 0x400; dest += 0x400; }
                    break;
                case 2:
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    break;
                case 3:
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    break;
                }
                break;
            case 1:
                switch (obj->size)
                {
                case 0:
                    { tileQueue004(src, dest, 0x40); src += 0x400; dest += 0x400; }
                    break;
                case 1:
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    break;
                case 2:
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    break;
                case 4:
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x100); src += 0x400; dest += 0x400; }
                    break;
                }
                break;
            case 2:
                switch (obj->size)
                {
                case 0:
                    { tileQueue004(src, dest, 0x20); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x20); src += 0x400; dest += 0x400; }
                    break;
                case 1:
                    { tileQueue004(src, dest, 0x20); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x20); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x20); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x20); src += 0x400; dest += 0x400; }
                    break;
                case 2:
                    { tileQueue004(src, dest, 0x40); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x40); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x40); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x40); src += 0x400; dest += 0x400; }
                    break;
                case 4:
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    { tileQueue004(src, dest, 0x80); src += 0x400; dest += 0x400; }
                    break;
                }
                break;
            }
        }
    }
}
struct Root4SeqOamData { u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2; u32 x:9; u32 matrixNum:5; u32 size:2; u16 tileNum:10; u16 priority:2; u16 paletteNum:4; u16 affineParam; };
struct Root4SeqSpriteOam { s8 y; u8 unk1_0:6; u8 shape:2; s16 x:9; u16 unk2_9:5; u16 size:2; u16 tileNum:10; u16 unk4_10:6; u16 unk6; };
struct Root4SeqSpriteFrame { u16 unk0; u16 count; u32 unk4; s32 oams; };
struct Root4SeqSpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4SeqSpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern struct Root4SeqOamData root4SeqOam[] asm("gUnk_03001330");
extern u32 root4SeqCount asm("gUnk_030028B4");
extern u32 root4SeqTiles asm("gUnk_030028B8");
extern const u32 root4SeqNonSquare[] asm("gUnk_0847842C");
extern const u32 root4SeqSquare[] asm("gUnk_0847843C");
extern u32 root4SeqVram asm("gUnk_030028BC");
u32 oamDrawSeq004(s32,s32,u16,u16,u8,u8 *,struct Root4SeqSpriteRecord *) asm("sub_080076C4");
/* [EmitSequentialSpriteObjects] Appends shadow OAM for selected frame, adds offsets, remaps palette and
 * assigns sequential destination tiles using shape/size tables. Clipped objects remain counted as zero-size
 * y160 entries. Returns0xFFFFFFFF if initial used>128 or animationCount<index; no frame bound check and
 * equality animationCount is allowed. Postincrement used>128 returns0 after partial writes without committing
 * tile cursor. Success advances tile cursor and returns starting VRAM address; it performs no tile copy. */
u32 oamDrawSeq004(s32 x, s32 y, u16 anim, u16 frame, u8 priority, u8 *palettes,
                 struct Root4SeqSpriteRecord *record)
{
    struct Root4SeqSpriteFrame *frames;
    struct Root4SeqSpriteAnim *entry;
    struct Root4SeqSpriteOam *src;
    struct Root4SeqOamData *dest;
    u32 base;
    u32 list;
    struct Root4SeqSpriteOam *obj;
    u32 shape;
    u16 tile;
    u32 i;
    s32 objX;
    s32 objY;
    u32 count;

    count = root4SeqCount;
    if (count > 128)
        return -1;
    if (record->animCount < anim)
        return -1;
    base = root4SeqTiles;
    frames = (struct Root4SeqSpriteFrame *)(record->frames + (u32)record);
    entry = (struct Root4SeqSpriteAnim *)((u32)record + record->anims) + anim;
    list = (u32)entry + entry->frames;
    list += frame * 4;
    frames += *(u16 *)list;
    src = (struct Root4SeqSpriteOam *)((u8 *)frames + frames->oams);
    dest = &root4SeqOam[count];
    tile = 0;
    for (i = 0; i < frames->count; i++, dest++, src++)
    {


        do
        {
            obj = src;
            *dest = *(struct Root4SeqOamData *)src;
            objX = ((u16 *)src)[1] << 23;
            objX >>= 23;
            objY = src->y;
            objY += y;
            objX += x;
        } while (0);
        dest->priority = priority;
        dest->paletteNum = palettes[dest->paletteNum];
        if ((u32)(objX + 64) > 304 || objY > 160 || objY < -64)
        {
            dest->size = 0;
            dest->shape = 0;
            objY = 160;
        }
        dest->x = objX;
        dest->y = objY;
        dest->tileNum = tile + base;
        shape = obj->shape;
        if (shape)
            tile += root4SeqNonSquare[obj->size];
        else
            tile += root4SeqSquare[obj->size];
        if (++root4SeqCount > 128)
            return 0;
    }
    root4SeqTiles += tile;
    return root4SeqVram + base * 32;
}
struct Draw7870 { struct Draw7870 *prev,*next; s32 x,y; u16 a,b; u32 data0,data1,data2; u16 field20; u8 priority:3; u8 bit3:1; u8 bits4:3; u8 bit7:1; u8 pad23; u16 field24,field26,field28,pad2A; };
extern struct Draw7870 *head7870 asm("gUnk_030028C0");
extern struct Draw7870 *tail7870 asm("gUnk_030028C4");
extern u32 count7870 asm("gUnk_030028C8");
extern struct Draw7870 entries7870[] asm("gUnk_030028D0");
/* [InsertSpriteDrawRequestByYAndPriority] Allocates a 0x2C-byte record from the shared 50-entry sprite draw
 * pool, stores position, animation/frame, palette map, sprite record and graphics pointer, and clears
 * mosaic/object-mode fields. Inserts before the first existing request whose signed Y is less than the new Y
 * and whose stored 3-bit priority is at least the new priority input byte; otherwise appends. This is the
 * original pair of predicates, not a claim of a total lexicographic Y/priority sort. Returns null when full,
 * otherwise the new record. Stores priority low 3 bits but compares the full input low byte; record bit 7 is
 * retained. */
s32 sub_08007870(s32 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    register u32 temp_r5 asm("r5"); s32 x7870=arg0; register s32 y7870 asm("r6")=arg1; 
    struct Draw7870 *temp_r0; register u32 priorityInput7870 asm("r0"); register u32 a7870 asm("ip"); u32 b7870;
    struct Draw7870 *temp_r1; register u32 *countAddr7870 asm("r2"); u32 countValue7870;
    struct Draw7870 *temp_r4;
    struct Draw7870 *var_r1; struct Draw7870 **tailAddr7870; struct Draw7870 **headAddr7870;

    priorityInput7870=arg4;  a7870=(u16)arg2;  b7870=(u16)arg3;  temp_r5=(u8)priorityInput7870;
    countAddr7870=&count7870; countValue7870=*countAddr7870; if (countValue7870 > 0x31U) {
        return 0;
    }
    temp_r4 = &entries7870[countValue7870];
    *countAddr7870=countValue7870+1;
    temp_r4->x = x7870;
    temp_r4->y = y7870;
    temp_r4->a = a7870;
    temp_r4->b = b7870;
    temp_r4->priority = temp_r5;
    temp_r4->data2 = arg5;
    temp_r4->data0 = arg6;
    temp_r4->data1 = arg7;
    temp_r4->prev = NULL;
    temp_r4->next = NULL;
     temp_r4->bit3 = 0; temp_r4->bits4 = 0;
    temp_r4->field24 = 0;
    temp_r4->field26 = 0;
    temp_r4->field28 = 0;
    temp_r1=tail7870;  tailAddr7870=&tail7870;
    if(temp_r1==0) {
        head7870=temp_r4;
        *tailAddr7870=temp_r4;
        temp_r4->prev=temp_r1;
        temp_r4->next=temp_r1;
        goto done;
    }
    var_r1=head7870; asm("" : "+r"(var_r1) : : "r2"); headAddr7870=&head7870;
    goto check;
insert_middle:
    temp_r0->next=temp_r4;
    temp_r4->next=var_r1;
    temp_r4->prev=var_r1->prev;
    var_r1->prev=temp_r4;
    goto done;
next:
    var_r1=var_r1->next;
check:
    if(var_r1==0)goto append;
    if(var_r1->y>=y7870)goto next;
    if(var_r1->priority<temp_r5)goto next;
    temp_r0=var_r1->prev;
    if(temp_r0!=0)goto insert_middle;
    *headAddr7870=temp_r4;
    var_r1->prev=temp_r4;
    temp_r4->next=var_r1;
    goto done;
append:
    temp_r0=*tailAddr7870;
    temp_r0->next=temp_r4;
    temp_r4->prev=temp_r0;
    { register u32 zero7870 asm("r0")=0;  temp_r4->next=(struct Draw7870 *)zero7870; }
    *tailAddr7870=temp_r4;
done:
    return (s32)temp_r4;
}










/* [InsertSpriteDrawRequestWithEffectsByYAndPriority] Sibling 50-entry draw-pool allocator with the same
 * Y/priority insertion predicates, additionally storing one mosaic bit and a 3-bit object-mode field. These
 * fields are consumed as OAM mosaic/object mode by the matched renderer; the sixth argument is not a flip
 * selector despite its local C variable name. Animation/frame are low halfwords, priority is stored in 3 bits
 * but compared as the input low byte, and record bit 7 is retained. Returns null when the pool is full. */
struct Draw7870 *sub_08007974(s32 x, s32 y, u16 a, u16 b, u8 priority, u8 flip, u8 mode, u32 d2, u32 d0, u32 d1) {
    struct Draw7870 *e;
    struct Draw7870 *it;
    struct Draw7870 *prev;

    if (count7870 > 49)
        return NULL;
    e = &entries7870[count7870++];
    e->x = x;
    e->y = y;
    e->a = a;
    e->b = b;
    e->priority = priority;
    e->data2 = d2;
    e->data0 = d0;
    e->data1 = d1;
    e->prev = NULL;
    e->next = NULL;
    e->bit3 = flip;
    e->bits4 = mode;
    e->field24 = 0;
    e->field26 = 0;
    e->field28 = 0;
    if (tail7870 == NULL) {
        head7870 = e;
        tail7870 = e;
        e->prev = NULL;
        e->next = NULL;
        return e;
    }
    /* Sorted insert before the first entry that is higher on screen and not
     * behind the new one. do/while(0) inside for(;;) gives the original layout. */
    it = head7870;
    goto check;
    for (;;) {
        do {
        next:
            it = it->next;
        check:
            if (it == NULL)
                goto append;
            if (it->y >= y)
                goto next;
            if (it->priority < priority)
                goto next;
            prev = it->prev;
            if (prev != NULL) {
                prev->next = e;
                e->next = it;
                e->prev = it->prev;
                it->prev = e;
                return e;
            }
            head7870 = e;
            it->prev = e;
            e->next = it;
        } while (0);
        return e;
    }
append:
    prev = tail7870;
    prev->next = e;
    e->prev = prev;
    e->next = NULL;
    tail7870 = e;
    return e;
}
struct Root4CtxOamData { u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2; u32 x:9; u32 matrixNum:5; u32 size:2; u16 tileNum:10; u16 priority:2; u16 paletteNum:4; u16 affineParam; };
struct Root4CtxSpriteOam { s8 y; u8 unk1_0:6; u8 shape:2; s16 x:9; u16 unk2_9:5; u16 size:2; u16 tileNum:10; u16 tileHi:2; u16 unk4_12:4; u16 unk6; };
struct Root4CtxSpriteFrame { u16 unk0; u16 count; u32 unk4; s32 oams; };
struct Root4CtxSpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4CtxSpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern struct Root4CtxOamData root4CtxOam[] asm("gUnk_03001330");
extern u32 root4CtxCount asm("gUnk_030028B4");
extern u32 root4CtxTiles asm("gUnk_030028B8");
extern const u32 root4CtxNonSquare[] asm("gUnk_0847842C");
extern const u32 root4CtxSquare[] asm("gUnk_0847843C");
extern void root4CtxCopy(const void *src, void *dest, u32 size) asm("sub_08001348");
extern u32 root4CtxVram asm("gUnk_030028BC");
struct Root4CtxDraw { u32 prev,next; s32 x,y; u16 anim,frame; struct Root4CtxSpriteRecord *record; u8 *tiles,*palettes; u16 pad20; u8 priority:3; u8 mosaic:1; u8 mode:3; u8 top:1; };
u32 oamDrawCtx004(struct Root4CtxDraw *) asm("sub_08007AA4");
/* [EmitContextSpriteObjects] Consumes queued draw context to append visible frame objects, preserving
 * destination affine parameters and applying context mode/mosaic/priority/palette. Clipped objects reuse
 * destination slot and consume no tile/OAM count. Queues contiguous tile copies for retained objects. Initial
 * used>127 or animationCount<index returns0xFFFFFFFF; postincrement used>127 returns0 before current copy and
 * tile-cursor commit. Success commits tiles and returns starting VRAM address. Frame bounds are unchecked. */
u32 oamDrawCtx004(struct Root4CtxDraw *context)
{
    struct Root4CtxSpriteFrame *frames;
    struct Root4CtxSpriteAnim *entry;
    struct Root4CtxSpriteOam *src;
    struct Root4CtxSpriteOam *obj;
    struct Root4CtxOamData *dest;
    u32 vram;
    u32 i;
    u32 base;
    u16 param;
    u32 list;
    u32 size;
    u16 tile;
    s32 objX;
    s32 objY;
    u32 count;

    count = root4CtxCount;
    if (count > 127)
        return -1;
    if (context->record->animCount < context->anim)
        return -1;
    base = root4CtxTiles;
    frames = (struct Root4CtxSpriteFrame *)(context->record->frames + (u32)context->record);
    entry = (struct Root4CtxSpriteAnim *)((u32)context->record + context->record->anims) + context->anim;
    list = (u32)entry + entry->frames;
    list += context->frame * 4;
    frames += *(u16 *)list;
    src = (struct Root4CtxSpriteOam *)((u8 *)frames + frames->oams);
    dest = &root4CtxOam[count];
    vram = root4CtxVram + base * 32;
    tile = 0;
    size = 0;
    for (i = 0; i < frames->count; i++, dest++, src++)
    {
        obj = src;
        param = dest->affineParam;
        *dest = *(struct Root4CtxOamData *)src;
        dest->affineParam = param;
        dest->objMode = context->mode;
        dest->mosaic = context->mosaic;

        objX = dest->x << 23;
        objX >>= 23;
        objY = ((struct Root4CtxSpriteOam *)dest)->y;
        objY += context->y;
        objX += context->x;
        if ((u32)(objX + 64) > 304 || objY > 160 || objY < -64)
        {
            dest->y = 160;
            dest->shape = 0;
            dest->size = 0;
            dest--;
            continue;
        }
        vram += size;
        dest->priority = context->priority;
        dest->paletteNum = context->palettes[dest->paletteNum];
        dest->x = objX;
        dest->y = objY;
        dest->tileNum = base + tile;
        if (dest->shape)
        {
            size = root4CtxNonSquare[dest->size];
            tile += size;
        }
        else
        {
            size = root4CtxSquare[dest->size];
            tile += size;
        }
        if (++root4CtxCount > 127)
            return 0;
        size *= 32;
        root4CtxCopy(context->tiles + ((obj->tileNum | (obj->tileHi << 10)) << 5), (void *)vram, size);
    }
    root4CtxTiles += tile;
    return root4CtxVram + base * 32;
}
struct Root4CopyOamData { u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2; u32 x:9; u32 matrixNum:5; u32 size:2; u16 tileNum:10; u16 priority:2; u16 paletteNum:4; u16 affineParam; };
struct Root4CopySpriteOam { s8 y; u8 unk1_0:6; u8 shape:2; s16 x:9; u16 unk2_9:5; u16 size:2; u16 tileNum:10; u16 tileHi:2; u16 unk4_12:4; u16 unk6; };
struct Root4CopySpriteFrame { u16 unk0; u16 count; u32 unk4; s32 oams; };
struct Root4CopySpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4CopySpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern struct Root4CopyOamData root4CopyOam[] asm("gUnk_03001330");
extern u32 root4CopyCount asm("gUnk_030028B4");
extern u32 root4CopyTiles asm("gUnk_030028B8");
extern const u32 root4CopyNonSquare[] asm("gUnk_0847842C");
extern const u32 root4CopySquare[] asm("gUnk_0847843C");
extern void root4CopyCopy(const void *src, void *dest, u32 size) asm("sub_08001348");
extern u32 root4CopyVram asm("gUnk_030028BC");
u32 oamDrawCopy004(s32,s32,u16,u16,u8,u8 *,struct Root4CopySpriteRecord *,u8 *) asm("sub_08007CF0");
/* [EmitSpriteObjectsWithTiles] Appends visible frame objects with preserved affine parameters and objMode0,
 * remapped palettes, offsets and sequential tiles; clipped objects reuse destination slot. Queues source tiles
 * using source tileNumber plus high tile bits. Initial used>127 or animationCount<index returns0xFFFFFFFF;
 * frame bounds unchecked. Postincrement used>127 returns0 before current copy/tile-cursor commit; earlier
 * writes/copy requests remain. Success commits tile cursor and returns starting VRAM address. */
u32 oamDrawCopy004(s32 x, s32 y, u16 anim, u16 frame, u8 priority, u8 *palettes,
                 struct Root4CopySpriteRecord *record, u8 *tiles)
{
    struct Root4CopySpriteFrame *frames;
    struct Root4CopySpriteAnim *entry;
    struct Root4CopySpriteOam *src;
    struct Root4CopySpriteOam *obj;
    struct Root4CopyOamData *dest;
    u32 vram;
    u32 i;
    u32 base;
    u16 param;
    u32 list;
    u32 size;
    u16 tile;
    s32 objX;
    s32 objY;
    u32 count;

    count = root4CopyCount;
    if (count > 127)
        return -1;
    if (record->animCount < anim)
        return -1;
    base = root4CopyTiles;
    frames = (struct Root4CopySpriteFrame *)(record->frames + (u32)record);
    entry = (struct Root4CopySpriteAnim *)((u32)record + record->anims) + anim;
    list = (u32)entry + entry->frames;
    list += frame * 4;
    frames += *(u16 *)list;
    src = (struct Root4CopySpriteOam *)((u8 *)frames + frames->oams);
    dest = &root4CopyOam[count];
    vram = root4CopyVram + base * 32;
    tile = 0;
    size = 0;
    for (i = 0; i < frames->count; i++, dest++, src++)
    {
        obj = src;
        param = dest->affineParam;
        *dest = *(struct Root4CopyOamData *)src;
        dest->affineParam = param;
        dest->objMode = 0;

        objX = dest->x << 23;
        objX >>= 23;
        objY = ((struct Root4CopySpriteOam *)dest)->y;
        objY += y;
        objX += x;
        if ((u32)(objX + 64) > 304 || objY > 160 || objY < -64)
        {
            dest->y = 160;
            dest->shape = 0;
            dest->size = 0;
            dest--;
            continue;
        }
        vram += size;
        dest->priority = priority;
        dest->paletteNum = palettes[dest->paletteNum];
        dest->x = objX;
        dest->y = objY;
        dest->tileNum = base + tile;
        if (dest->shape)
        {
            size = root4CopyNonSquare[dest->size];
            tile += size;
        }
        else
        {
            size = root4CopySquare[dest->size];
            tile += size;
        }
        if (++root4CopyCount > 127)
            return 0;
        size *= 32;
        root4CopyCopy(tiles + ((obj->tileNum | (obj->tileHi << 10)) << 5), (void *)vram, size);
    }
    root4CopyTiles += tile;
    return root4CopyVram + base * 32;
}
struct Root4AffOamAttr1Hi { u8 xHi:1; u8 matrixLo:3; u8 matrix2:1; u8 matrix3:1; u8 size:2; } __attribute__((packed));
struct Root4AffOamData { u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2; u32 x:9; u32 matrixNum:5; u32 size:2; u16 tileNum:10; u16 priority:2; u16 paletteNum:4; u16 affineParam; };
struct Root4AffSpriteOam { s8 y; u8 unk1_0:6; u8 shape:2; s16 x:9; u16 unk2_9:5; u16 size:2; u16 tileNum:10; u16 tileHi:2; u16 unk4_12:4; u16 unk6; };
struct Root4AffSpriteFrame { u16 unk0; u16 count; u32 unk4; s32 oams; };
struct Root4AffSpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4AffSpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern struct Root4AffOamData root4AffOam[] asm("gUnk_03001330");
extern u32 root4AffCount asm("gUnk_030028B4");
extern u32 root4AffTiles asm("gUnk_030028B8");
extern const u32 root4AffNonSquare[] asm("gUnk_0847842C");
extern const u32 root4AffSquare[] asm("gUnk_0847843C");
extern void root4AffCopy(const void *src, void *dest, u32 size) asm("sub_08001348");
extern u32 root4AffVram asm("gUnk_030028BC");
struct Root4AffObjAffineSrcData { s16 xScale; s16 yScale; u16 rotation; };
extern void root4AffSet(struct Root4AffObjAffineSrcData *src, void *dest, s32 count, s32 offset) asm("ObjAffineSet");
extern u32 root4AffMatrices asm("gUnk_030028B0");
u32 oamDrawAff004(s32,s32,u16,u16,u8,u8 *,struct Root4AffSpriteRecord *,u8 *,u16,u16,u16) asm("sub_08007F0C");
/* [EmitAffineSpriteObjects] Appends visible objects with palette remap, sequential tiles and shared affine
 * matrix; clipped entries reuse slot. Queues tiles, then builds matrix from caller scales/rotation, reversing
 * scales using flip bits from last retained source object. Initial used>127 or animationCount<index
 * returns0xFFFFFFFF; postincrement used>127 returns0 before current copy/matrix/tile commit. Success
 * increments matrix counter, commits tile cursor and returns new matrix count. Matrix capacity and frame
 * bounds unchecked. */
u32 oamDrawAff004(s32 x, s32 y, u16 anim, u16 frame, u8 priority, u8 *palettes,
                 struct Root4AffSpriteRecord *record, u8 *tiles, u16 xScale, u16 yScale,
                 u16 rotation)
{
    struct Root4AffObjAffineSrcData affine;
    struct Root4AffSpriteFrame *frames;
    struct Root4AffSpriteAnim *entry;
    register u32 size asm("r6");
    struct Root4AffSpriteOam *src;
    struct Root4AffSpriteOam *obj;
    struct Root4AffOamData *dest;
    struct Root4AffOamData *mat;
    struct Root4AffOamAttr1Hi *hi;
    u32 vram;
    u32 i;
    u32 base;
    u32 matrix;
    u16 param;
    u32 list;
    u16 tile;
    u32 shape;
    s32 objX;
    s32 objY;
    u32 count;
    u32 xFlip, yFlip;

    count = root4AffCount;
    if (count > 127)
        return -1;
    if (record->animCount < anim)
        return -1;
    base = root4AffTiles;
    matrix = root4AffMatrices;
    frames = (struct Root4AffSpriteFrame *)(record->frames + (u32)record);
    entry = (struct Root4AffSpriteAnim *)((u32)record + record->anims) + anim;
    list = (u32)entry + entry->frames;
    list += frame * 4;
    frames += *(u16 *)list;
    src = (struct Root4AffSpriteOam *)((u8 *)frames + frames->oams);
    dest = &root4AffOam[count];
    vram = root4AffVram + base * 32;
    tile = 0;
    size = 0;
    for (i = 0; i < frames->count; i++, dest++, src++)
    {
        obj = src;
        param = dest->affineParam;
        do
        {
            *dest = *(struct Root4AffOamData *)obj;
            dest->affineParam = param;
            objX = ((struct Root4AffOamData *)obj)->x << 23;
            objX >>= 23;
            objY = obj->y;
            objY += y;
            objX += x;
        } while (0);
        if ((u32)(objX + 64) > 304 || objY > 160 || objY < -64)
        {
            dest->size = 0;
            dest->shape = 0;
            dest--;
            continue;
        }
        dest->priority = priority;
        dest->paletteNum = palettes[dest->paletteNum];
        dest->x = objX;
        dest->y = objY;
        dest->tileNum = base + tile;
        vram += size;
        shape = dest->shape;
        if (shape)
        {
            size = root4AffNonSquare[dest->size];
            tile += size;
        }
        else
        {
            size = root4AffSquare[dest->size];
            tile += size;
        }
        dest->affineMode = 1;
        hi = (struct Root4AffOamAttr1Hi *)((u8 *)dest + 3);
        hi->matrixLo = matrix % JP_VAL(8, 4);
        xFlip = hi->matrix2;
        yFlip = hi->matrix3;
        hi->matrix2 = (matrix / JP_VAL(8, 4)) % 2;
        hi->matrix3 = (matrix / JP_VAL(16, 8)) % 2;
        if (++root4AffCount > 127)
            return 0;
        size *= 32;
        root4AffCopy(tiles + ((obj->tileNum | (obj->tileHi << 10)) << 5), (void *)vram, size);
    }
    mat = root4AffOam;
    mat += root4AffMatrices++ * 4;
    if (yFlip) yScale = (u32)-(yScale << 16) >> 16;
    if (xFlip) xScale = (u32)-(xScale << 16) >> 16;
    affine.xScale = xScale;
    affine.yScale = yScale;
    affine.rotation = rotation;
    root4AffSet(&affine, &mat->affineParam, 1, 8);
    root4AffTiles += tile;
    return root4AffMatrices;
}
struct Root4AffModeOamAttr1Hi { u8 xHi:1; u8 matrixLo:3; u8 matrix2:1; u8 matrix3:1; u8 size:2; } __attribute__((packed));
struct Root4AffModeOamData { u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2; u32 x:9; u32 matrixLo:3; u32 matrix2:1; u32 matrix3:1; u32 size:2; u16 tileNum:10; u16 priority:2; u16 paletteNum:4; u16 affineParam; };
struct Root4AffModeSpriteOam { s8 y; u8 unk1_0:6; u8 shape:2; s16 x:9; u16 matrixLo:3; u16 matrix2:1; u16 matrix3:1; u16 size:2; u16 tileNum:10; u16 tileHi:2; u16 unk4_12:4; u16 unk6; };
struct Root4AffModeSpriteFrame { u16 matrixCount; u16 count; s32 matrices; s32 oams; };
struct Root4AffModeSpriteMatrix { u16 rotation; s16 yScale; s16 xScale; };
struct Root4AffModeSpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4AffModeSpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern struct Root4AffModeOamData root4AffModeOam[] asm("gUnk_03001330");
extern u32 root4AffModeCount asm("gUnk_030028B4");
extern u32 root4AffModeTiles asm("gUnk_030028B8");
extern const u32 root4AffModeNonSquare[] asm("gUnk_0847842C");
extern const u32 root4AffModeSquare[] asm("gUnk_0847843C");
extern void root4AffModeCopy(const void *src, void *dest, u32 size) asm("sub_08001348");
extern u32 root4AffModeVram asm("gUnk_030028BC");
struct Root4AffModeObjAffineSrcData { s16 xScale; s16 yScale; u16 rotation; };
extern void root4AffModeSet(struct Root4AffModeObjAffineSrcData *src, void *dest, s32 count, s32 offset) asm("ObjAffineSet");
extern u32 root4AffModeMatrices asm("gUnk_030028B0");
u32 oamDrawAffMode004(s32,s32,u16,u16,u8,u8 *,struct Root4AffModeSpriteRecord *,u8 *,u16,u16,u16,u8) asm("sub_080081D4");
/* [EmitFrameMatrixSpriteObjects] Appends frame objects with caller mode forced0 while transition incomplete,
 * remaps palette, assigns sequential tiles and matrix indices. Clipped entries remain counted as zero-size
 * y160 objects and still queue tiles using original source shape. Initial used>127 or animationCount<index
 * returns0xFFFFFFFF; frame bounds unchecked; postincrement overflow returns0 without final matrix/tile commit.
 * Then writes embedded frame matrices or caller fallback scales/rotation, commits tiles and returns matrix
 * counter. Embedded path increments counter once before loop and once per matrix. */
u32 oamDrawAffMode004(s32 x, s32 y, u16 anim, u16 frame, u8 priority, u8 *palettes,
                 struct Root4AffModeSpriteRecord *record, u8 *tiles, u16 xScale, u16 yScale,
                 u16 rotation, u8 mode)
{
    struct Root4AffModeObjAffineSrcData affine;
    struct Root4AffModeSpriteFrame *frames;
    struct Root4AffModeSpriteAnim *entry;
    struct Root4AffModeSpriteOam *src;
    struct Root4AffModeSpriteOam *oams;
    struct Root4AffModeSpriteOam *obj;
    struct Root4AffModeOamData *dest;
    struct Root4AffModeOamAttr1Hi *hi;
    struct Root4AffModeSpriteMatrix *entries;
    struct Root4AffModeOamData *mat;
    u32 vram;
    u32 i;
    u32 base;
    u32 matrix;
    u16 param;
    u32 list;
    u32 size;
    u16 tile;
    u32 shape;
    u32 m;
    s32 objX;
    register s32 objY asm("r4");

    if (root4AffModeCount > 127)
        return -1;
    if (record->animCount < anim)
        return -1;
    mode = sub_0801AAE0() ? mode : 0;
    base = root4AffModeTiles;
    matrix = root4AffModeMatrices;
    frames = (struct Root4AffModeSpriteFrame *)(record->frames + (u32)record);
    entry = (struct Root4AffModeSpriteAnim *)((u32)record + record->anims) + anim;
    list = (u32)entry + entry->frames;
    list += frame * 4;
    frames += *(u16 *)list;
    oams = (struct Root4AffModeSpriteOam *)((u8 *)frames + frames->oams);
    dest = &root4AffModeOam[root4AffModeCount];
    vram = root4AffModeVram + base * 32;
    tile = 0;
    size = 0;
    src = oams;
    for (i = 0; i < frames->count; i++, dest++, src++)
    {
        obj = src;
        param = dest->affineParam;
        *dest = *(struct Root4AffModeOamData *)obj;
        dest->affineParam = param;
        objX = ((struct Root4AffModeOamData *)obj)->x << 23;
        objX >>= 23;
        objY = obj->y;
        objY += y;
        objX += x;
        dest->priority = priority;
        dest->paletteNum = palettes[dest->paletteNum];
        dest->objMode = mode;
        if ((u32)(objX + 64) > 304 || objY > 160 || objY < -64)
        {
            dest->size = 0;
            dest->shape = 0;
            objY = 160;
        }
        dest->x = objX;
        dest->y = objY;
        dest->tileNum = base + tile;
        vram += size;
        shape = obj->shape;
        if (shape)
        {
            size = root4AffModeNonSquare[obj->size];
            tile += size;
        }
        else
        {
            size = root4AffModeSquare[obj->size];
            tile += size;
        }
        dest->affineMode = 1;
        m = obj->matrixLo | (obj->matrix2 << 3) | (obj->matrix3 << 4);
        m += matrix;
        hi = (struct Root4AffModeOamAttr1Hi *)((u8 *)dest + 3);
        hi->matrixLo = m % JP_VAL(8, 4);
        hi->matrix2 = (matrix / JP_VAL(8, 4)) % 2;
        hi->matrix3 = (matrix / JP_VAL(16, 8)) % 2;
        if (++root4AffModeCount > 127)
            return 0;
        size *= 32;
        root4AffModeCopy(tiles + ((obj->tileNum | (obj->tileHi << 10)) << 5), (void *)vram, size);
    }
    mat = root4AffModeOam;
    mat += root4AffModeMatrices++ * 4;
    if (frames->matrixCount)
    {
        entries = (struct Root4AffModeSpriteMatrix *)((u8 *)frames + frames->matrices);
        for (i = 0; i < frames->matrixCount; i++)
        {
            affine.xScale = entries->xScale;
            affine.yScale = entries->yScale;
            affine.rotation = entries->rotation;
            root4AffModeSet(&affine, &mat->affineParam, 1, 8);
            mat += 4;
            root4AffModeMatrices++;
        }
    }
    else
    {
        affine.xScale = xScale;
        affine.yScale = yScale;
        affine.rotation = rotation;
        root4AffModeSet(&affine, &mat->affineParam, 1, 8);
    }
    root4AffModeTiles += tile;
    return root4AffModeMatrices;
}
struct Root4Aff2OamData { u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2; u32 x:9; u32 matrixLo:3; u32 matrix2:1; u32 matrix3:1; u32 size:2; u16 tileNum:10; u16 priority:2; u16 paletteNum:4; u16 affineParam; };
struct Root4Aff2SpriteOam { s8 y; u8 unk1_0:6; u8 shape:2; s16 x:9; u16 matrixLo:3; u16 matrix2:1; u16 matrix3:1; u16 size:2; u16 tileNum:10; u16 tileHi:2; u16 unk4_12:4; u16 unk6; };
struct Root4Aff2SpriteFrame { u16 matrixCount; u16 count; s32 matrices; s32 oams; };
struct Root4Aff2SpriteMatrix { u16 rotation; s16 yScale; s16 xScale; };
struct Root4Aff2SpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4Aff2SpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern struct Root4Aff2OamData root4Aff2Oam[] asm("gUnk_03001330");
extern u32 root4Aff2Count asm("gUnk_030028B4");
extern u32 root4Aff2Tiles asm("gUnk_030028B8");
extern const u32 root4Aff2NonSquare[] asm("gUnk_0847842C");
extern const u32 root4Aff2Square[] asm("gUnk_0847843C");
extern void root4Aff2Copy(const void *src, void *dest, u32 size) asm("sub_08001348");
extern u32 root4Aff2Vram asm("gUnk_030028BC");
struct Root4Aff2ObjAffineSrcData { s16 xScale; s16 yScale; u16 rotation; };
extern void root4Aff2Set(struct Root4Aff2ObjAffineSrcData *src, void *dest, s32 count, s32 offset) asm("ObjAffineSet");
struct Root4Aff2OamAttr1Hi { u8 xHi:1; u8 matrixLo:3; u8 matrix2:1; u8 matrix3:1; u8 size:2; };
extern u32 root4Aff2Matrices asm("gUnk_030028B0");
u32 oamDrawAff2004(s32,s32,u16,u16,u8,u8 *,struct Root4Aff2SpriteRecord *,u8 *) asm("sub_08008500");
/* [AppendAffineSpriteObjects] Rejects starting OAM count>127 or animation index greater than record animation
 * count with unsigned -1. Resolves the selected frame and appends its OAM entries, preserving affine
 * parameters, offsetting signed coordinates, remapping palettes/priority, assigning sequential tile numbers
 * and queuing source-tile copies. Off-screen objects are retained at y160 with zero shape/size. When frame
 * matrixCount is nonzero, appends embedded affine matrices through ObjAffineSet and advances matrix counter
 * once before the loop plus once per matrix; zero matrixCount leaves matrix counter unchanged. Normal
 * completion advances tile counter. */
u32 oamDrawAff2004(s32 x, s32 y, u16 anim, u16 frame, u8 priority, u8 *palettes,
                 struct Root4Aff2SpriteRecord *record, u8 *tiles)
{
    struct Root4Aff2ObjAffineSrcData affine;
    struct Root4Aff2SpriteFrame *frames;
    struct Root4Aff2SpriteAnim *entry;
    struct Root4Aff2SpriteOam *src;
    struct Root4Aff2SpriteOam *oams;
    struct Root4Aff2SpriteOam *obj;
    struct Root4Aff2OamData *dest;
    struct Root4Aff2SpriteMatrix *entries;
    struct Root4Aff2OamData *mat;
    u16 tile;
    u32 vram;
    u32 base;
    u32 matrix;
    u32 i;
    u16 param;
    u32 list;
    u32 size;
    u32 shape;
    u32 m;
    s32 objX;
    s32 objY;
    u32 count;

    count = root4Aff2Count;
    if (count > 127)
        return -1;
    if (record->animCount < anim)
        return -1;
    base = root4Aff2Tiles;
    matrix = root4Aff2Matrices;
    frames = (struct Root4Aff2SpriteFrame *)((u32)record + record->frames);
    entry = (struct Root4Aff2SpriteAnim *)((u32)record + record->anims) + anim;
    list = (u32)entry + entry->frames;
    list += frame * 4;
    frames += *(u16 *)list;
    oams = (struct Root4Aff2SpriteOam *)((u8 *)frames + frames->oams);
    dest = &root4Aff2Oam[count];
    vram = root4Aff2Vram + base * 32;
    tile = 0;
    size = 0;
    src = oams;
    for (i = 0; i < frames->count; i++, dest++, src++)
    {
        obj = src;
        param = dest->affineParam;
        do
        {
            *dest = *(struct Root4Aff2OamData *)obj;
            dest->affineParam = param;
            objX = ((struct Root4Aff2OamData *)obj)->x << 23;
            objX >>= 23;
            objY = obj->y;
            objY += y;
            objX += x;
        } while (0);
        dest->priority = priority;
        dest->paletteNum = palettes[dest->paletteNum];
        if ((u32)(objX + 64) > 304 || objY > 160 || objY < -64)
        {
            dest->size = 0;
            dest->shape = 0;
            objY = 160;
        }
        dest->x = objX;
        dest->y = objY;
        dest->tileNum = base + tile;
        vram += size;
        shape = obj->shape;
        if (shape)
        {
            size = root4Aff2NonSquare[obj->size];
            tile += size;
        }
        else
        {
            size = root4Aff2Square[obj->size];
            tile += size;
        }
        if (frames->matrixCount)
        {
            m = obj->matrixLo | (obj->matrix2 << 3) | (obj->matrix3 << 4);
            m += matrix;
            dest->matrixLo = m & JP_VAL(7, 3);
            dest->matrix2 = (m >> JP_VAL(3, 2)) & 1;
            dest->matrix3 = (m >> JP_VAL(4, 3)) & 1;
        }
        if (++root4Aff2Count > 127)
            return 0;
        size *= 32;
        root4Aff2Copy(tiles + ((obj->tileNum | (obj->tileHi << 10)) << 5), (void *)vram, size);
    }
    mat = root4Aff2Oam;
    if (frames->matrixCount)
    {
        mat += root4Aff2Matrices++ * 4;
        entries = (struct Root4Aff2SpriteMatrix *)((u8 *)frames + frames->matrices);
        for (i = 0; i < frames->matrixCount; i++)
        {
            affine.xScale = entries->xScale;
            affine.yScale = entries->yScale;
            affine.rotation = entries->rotation;
            root4Aff2Set(&affine, &mat->affineParam, 1, 8);
            mat += 4;
            root4Aff2Matrices++;
        }
    }
    root4Aff2Tiles += tile;
    return root4Aff2Matrices;
}
struct Root4ModeOamData { u32 y:8; u32 affineMode:2; u32 objMode:2; u32 mosaic:1; u32 bpp:1; u32 shape:2; u32 x:9; u32 matrixNum:5; u32 size:2; u16 tileNum:10; u16 priority:2; u16 paletteNum:4; u16 affineParam; };
struct Root4ModeSpriteOam { s8 y; u8 unk1_0:6; u8 shape:2; s16 x:9; u16 unk2_9:5; u16 size:2; u16 tileNum:10; u16 tileHi:2; u16 unk4_12:4; u16 unk6; };
struct Root4ModeSpriteFrame { u16 unk0; u16 count; u32 unk4; s32 oams; };
struct Root4ModeSpriteAnim { u16 unk0; u16 unk2; u16 frameCount; u16 unk6; s32 frames; };
struct Root4ModeSpriteRecord { u16 unk0; u16 animCount; s32 frames; s32 anims; };
extern struct Root4ModeOamData root4ModeOam[] asm("gUnk_03001330");
extern u32 root4ModeCount asm("gUnk_030028B4");
extern u32 root4ModeTiles asm("gUnk_030028B8");
extern const u32 root4ModeNonSquare[] asm("gUnk_0847842C");
extern const u32 root4ModeSquare[] asm("gUnk_0847843C");
extern void root4ModeCopy(const void *src, void *dest, u32 size) asm("sub_08001348");
extern u32 root4ModeVram asm("gUnk_030028BC");
u32 oamDrawMode004(s32,s32,u16,u16,u8,u8 *,struct Root4ModeSpriteRecord *,u8 *,u8) asm("sub_080087AC");
/* [AppendSpriteObjectsWithMode] Rejects starting OAM count>127 or animation index greater than record count
 * with unsigned -1. Resolves selected frame, appends visible OAM entries preserving affine parameters and
 * adding signed offsets, remaps palette and priority, writes the caller mode into the two-bit OBJ mode field
 * and queues sequential tile copies. Off-screen entries are skipped without consuming OAM/tile slots. Normal
 * return advances tile counter and returns this sprite tile allocation start address; OAM exhaustion returns0
 * after incrementing count before the last copy/final tile update. */
u32 oamDrawMode004(s32 x, s32 y, u16 anim, u16 frame, u8 priority, u8 *palettes,
                 struct Root4ModeSpriteRecord *record, u8 *tiles, u8 objMode)
{
    struct Root4ModeSpriteFrame *frames;
    struct Root4ModeSpriteAnim *entry;
    struct Root4ModeSpriteOam *src;
    struct Root4ModeSpriteOam *obj;
    struct Root4ModeOamData *dest;
    u32 vram;
    u32 i;
    u32 base;
    u16 param;
    u32 list;
    u32 size;
    u16 tile;
    s32 objX;
    s32 objY;
    u32 count;
    u32 t;
    u16 num;

    count = root4ModeCount;
    if (count > 127)
        return -1;
    if (record->animCount < anim)
        return -1;
    base = root4ModeTiles;
    frames = (struct Root4ModeSpriteFrame *)(record->frames + (u32)record);
    entry = (struct Root4ModeSpriteAnim *)((u32)record + record->anims) + anim;
    list = (u32)entry + entry->frames;
    list += frame * 4;
    frames += *(u16 *)list;
    src = (struct Root4ModeSpriteOam *)((u8 *)frames + frames->oams);
    dest = &root4ModeOam[count];
    vram = root4ModeVram + base * 32;
    tile = 0;
    size = 0;
    for (i = 0; i < frames->count; i++, dest++, src++)
    {
        obj = src;
        param = dest->affineParam;
        *dest = *(struct Root4ModeOamData *)src;
        dest->affineParam = param;
        objX = dest->x << 23;
        objX >>= 23;
        objY = ((struct Root4ModeSpriteOam *)dest)->y;
        objY += y;
        objX += x;
        if ((u32)(objX + 64) > 304 || objY > 160 || objY < -64)
        {
            dest->y = 160;
            dest->shape = 0;
            dest->size = 0;
            dest--;
            continue;
        }
        dest->objMode = objMode;
        vram += size;
        dest->priority = priority;
        dest->paletteNum = palettes[dest->paletteNum];
        dest->x = objX;
        dest->y = objY;
        dest->tileNum = base + tile;
        if (dest->shape)
        {
            size = root4ModeNonSquare[dest->size];
            tile += size;
        }
        else
        {
            size = root4ModeSquare[dest->size];
            tile += size;
        }
        if (++root4ModeCount > 127)
            return 0;
        num = obj->tileNum;
        t = (obj->tileHi << 10) | num;
        size *= 32;
        root4ModeCopy(tiles + (t << 5), (void *)vram, size);
    }
    root4ModeTiles += tile;
    return root4ModeVram + base * 32;
}
struct OamCopy005
{
    u32 y:8;
    u32 affineMode:2;
    u32 objMode:2;
    u32 mosaic:1;
    u32 bpp:1;
    u32 shape:2;
    u32 x:9;
    u32 matrixNum:5;
    u32 size:2;
    u16 tileNum:10;
    u16 priority:2;
    u16 paletteNum:4;
    u16 affineParam;
};

// An object entry of a sprite frame: OAM attributes 0-2, y and x being
// offsets from the sprite's position.
struct SourceOamCopy005
{
    s8 y;
    u8 unk1_0:6;
    u8 shape:2;
    s16 x:9;
    u16 unk2_9:5;
    u16 size:2;
    u16 tileNum:10;
    u16 tileHi:2;
    u16 unk4_12:4;
    u16 unk6;
};

struct FrameCopy005
{
    u16 unk0;
    u16 count;         // +0x02 objects
    u32 unk4;
    s32 oams;          // +0x08 offset from the frame to its objects
};

struct AnimCopy005
{
    u16 unk0;
    u16 unk2;
    u16 frameCount;    // +0x04
    u16 unk6;
    s32 frames;        // +0x08 offset to u32 entries, frame index in the low half
};

struct RecordCopy005
{
    u16 unk0;
    u16 animCount;     // +0x02
    s32 frames;        // +0x04 offset to the struct FrameCopy005 array
    s32 anims;         // +0x08 offset to the struct AnimCopy005 array
};

extern struct OamCopy005 oamCopy005[] asm("gUnk_03001330");
extern u32 usedOamCopy005 asm("gUnk_030028B4");   // OAM entries used this frame
extern u32 usedTilesCopy005 asm("gUnk_030028B8");   // object tiles used this frame (a guess)
extern const u32 sizesCopy005[] asm("gUnk_0847842C");   // tiles by size, non-square shapes
extern const u32 squaresCopy005[] asm("gUnk_0847843C");   // tiles by size, square objects

extern void queueCopy005(const void *,void *,u32) asm("sub_08001348");
extern u32 vramCopy005 asm("gUnk_030028BC");


/* [WriteSpriteFrameOamAndQueueTiles] Writes one animation frame's parts directly into shadow OAM at the
 * current usage count, preserving each destination affine parameter. Initially returns -1 if at least 128
 * entries are used or the animation index exceeds record count. Offsets parts by (x,y), hides/skips those
 * outside x -64..240 and y -64..160, and applies priority, mosaic, remapped palette and tile numbers. After
 * writing a visible part, increments OAM usage; reaching 128 returns 0 before queuing that part's pixel data
 * and before updating global tile usage, even if it was the last part. Earlier accepted parts have already
 * been queued to OBJ VRAM. */
u32 sub_080089DC(s32 x, s32 y, u16 anim, u16 frame, u8 priority, u8 mosaic, u8 *palettes,
                 struct RecordCopy005 *record, u8 *tiles)
{
    struct FrameCopy005 *frames;
    struct AnimCopy005 *entry;
    struct SourceOamCopy005 *src;
    struct SourceOamCopy005 *obj;
    struct OamCopy005 *dest;
    u32 vram;
    u32 i;
    u32 base;
    u16 param;
    u32 list;
    u32 size;
    u16 tile;
    s32 objX;
    s32 objY;
    u32 count;

    count = usedOamCopy005;
    if (count > 127)
        return -1;
    if (record->animCount < anim)
        return -1;
    base = usedTilesCopy005;
    frames = (struct FrameCopy005 *)(record->frames + (u32)record);
    entry = (struct AnimCopy005 *)((u32)record + record->anims) + anim;
    list = (u32)entry + entry->frames;
    list += frame * 4;
    frames += *(u16 *)list;
    src = (struct SourceOamCopy005 *)((u8 *)frames + frames->oams);
    dest = &oamCopy005[count];
    vram = vramCopy005 + base * 32;
    tile = 0;
    size = 0;
    for (i = 0; i < frames->count; i++, dest++, src++)
    {
        obj = src;
        param = dest->affineParam;
        *dest = *(struct OamCopy005 *)src;
        dest->affineParam = param;
        // the 9-bit x, sign-extended by hand
        objX = dest->x << 23;
        objX >>= 23;
        objY = ((struct SourceOamCopy005 *)dest)->y;
        objY += y;
        objX += x;
        if ((u32)(objX + 64) > 304 || objY > 160 || objY < -64)
        {
            dest->y = 160;
            dest->shape = 0;
            dest->size = 0;
            dest--;
            continue;
        }
        vram += size;
        dest->objMode = 0;
        dest->mosaic = mosaic;
        dest->priority = priority;
        dest->paletteNum = palettes[dest->paletteNum];
        dest->x = objX;
        dest->y = objY;
        dest->tileNum = base + tile;
        if (dest->shape)
        {
            size = sizesCopy005[dest->size];
            tile += size;
        }
        else
        {
            size = squaresCopy005[dest->size];
            tile += size;
        }
        if (++usedOamCopy005 > 127)
            return 0;
        size *= 32;
        queueCopy005(tiles + ((obj->tileNum | (obj->tileHi << 10)) << 5), (void *)vram, size);
    }
    usedTilesCopy005 += tile;
    return vramCopy005 + base * 32;
}
/* [ResetSpriteFrameAllocationStateWrapper] No-argument wrapper whose complete body calls 08C1C and returns. It
 * adds no initialization, memory clearing or scheduling of its own. The callee resets six sprite frame
 * allocation/draw accounting words and chooses the OBJ graphics base according to display mode; it does not
 * clear OAM or graphics memory. No direct caller or runtime reachability of this wrapper is asserted. */
void sub_08008C10(void) {
    sub_08008C1C();
}
extern u32 gW8C1C_28B4 asm("gUnk_030028B4");
extern u32 gW8C1C_28B8 asm("gUnk_030028B8");
extern u32 gW8C1C_28C8 asm("gUnk_030028C8");
extern u32 gW8C1C_28B0 asm("gUnk_030028B0");
extern u32 gW8C1C_28C0 asm("gUnk_030028C0");
extern u32 gW8C1C_28C4 asm("gUnk_030028C4");
struct DispCnt8C1C { u32 mode:3; u32 rest:29; };
extern struct DispCnt8C1C gW8C1C_128C asm("gUnk_0300129C");
extern u32 gW8C1C_28BC asm("gUnk_030028BC");
void sub_08008C1C_v(void) asm("sub_08008C1C");
/* [ResetSpriteFrameAllocationState] Clears six per-frame sprite allocation/draw counters, including OAM usage,
 * graphics-tile usage and affine-matrix usage. Selects OBJ graphics base 0x06010000 for display modes 0..2 or
 * 0x06014000 for modes 3..5. Other display-mode values leave the previous graphics base unchanged. This resets
 * accounting/base state, not the OAM contents or graphics memory. */
void sub_08008C1C_v(void)
{
    gW8C1C_28B4 = 0;
    gW8C1C_28B8 = 0;
    gW8C1C_28C8 = 0;
    gW8C1C_28B0 = 0;
    gW8C1C_28C0 = 0;
    gW8C1C_28C4 = 0;
    switch (gW8C1C_128C.mode) {
    case 0:
        gW8C1C_28BC = 0x06010000;
        break;
    case 1:
        gW8C1C_28BC = 0x06010000;
        break;
    case 2:
        gW8C1C_28BC = 0x06010000;
        break;
    case 3:
    case 4:
    case 5:
        gW8C1C_28BC = 0x06014000;
        break;
    }
}
/* [AdvanceSpriteAnimationFrame] Selects animation entry by12-byte stride, resets out-of-range frame to0,
 * increments timer until duration reached then advances frame; loop flag wraps to0, otherwise holds final
 * frame and returns1. Existing bounds comparison is count<index, not index>=count. */
u32 sub_08008CC4(u32 arg0, u16 *arg1, u16 *arg2, u8 *arg3, u32 arg4)
{
    u16 idx = arg0;
    u8 *entry;
    u8 *sub;
    u32 ret;

    if (*(u16 *)(arg3 + 2) < idx)
        return 0;

    entry = arg3 + *(u32 *)(arg3 + 8);
    entry += idx * 12;

    if (*(u16 *)(entry + 4) <= *arg1)
        *arg1 = 0;

    sub = entry + *(u32 *)(entry + 8);
    sub += *arg1 * 4;

    ret = 0;

    if (*(u16 *)(sub + 2) <= *arg2) {
        *arg1 = *arg1 + 1;
        *arg2 = 0;
        if (*(u16 *)(entry + 4) <= *arg1) {
            if (arg4 != 0) {
                *arg1 = 0;
            } else {
                *arg2 = *(u16 *)(sub + 2) + 1;
                *arg1 = *(u16 *)(entry + 4) - 1;
                ret = 1;
            }
        }
    } else {
        *arg2 = *arg2 + 1;
    }
    return ret;
}
/* [ReverseSpriteAnimationFrame] Uses high-bit underflow of16-bit timer/frame to step animation backwards,
 * initializes underflowed frame to last frame, loops or holds first frame and returns1. Existing count/index
 * comparison retained; no bounds safety promise. */
s32 sub_08008D38(u16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    u16 *state = (u16 *)arg1;
    u16 *step = (u16 *)arg2;
    u8 *data = (u8 *)arg3;
    u8 *entry;
    u8 *sub;
    u16 index = arg0;
    u16 count;
    u32 result;

    count = *(u16 *)(data + 2);
    if (count < index)
        return 0;

    entry = data + *(u32 *)(data + 8);
    entry += index * 12;
    if (*state & 0x8000)
        *state = *(u16 *)(entry + 4) - 1;

    sub = entry + *(u32 *)(entry + 8);
    sub += *state * 4;
    result = 0;
    if (*step & 0x8000) {
        *state -= 1;
        *step = *(u16 *)(sub + 2) - 1;
        if (*state & 0x8000) {
            if (arg4 != 0) {
                *state = *(u16 *)(entry + 4) - 1;
            } else {
                *step = 0;
                *state = 0;
                result = 1;
            }
        }
    } else {
        *step -= 1;
    }
    return result;
}
struct AnimHeader005 { u16 unk0; u16 count; u32 unk4; u32 animsOffset; };
struct Anim005 { u32 unk0; u16 numFrames; u16 unk6; u32 framesOffset; };
struct AnimFrame005 { u16 unk0; u16 duration; };
struct SpriteFrame005 { u16 unk0; u16 numParts; u32 unk4; u32 partsOffset; };
extern const u32 animSizes005[] asm("gUnk_0847844C");
extern const u32 animSquare005[] asm("gUnk_0847845C");
struct SpritePart005 { u8 unk0; u8 unk1; u8 unk2; u8 unk3; u16 tile:10; u16 tileHigh:2; u16 unk4_12:4; u16 unk6; } __attribute__((packed, aligned(2)));
extern void animCopy005(const void *,void *,u32) asm("sub_08001348");
/* [QueueSpriteFramePartTileCopies] Resolves animation/frame to sprite-part list, derives each part tile index
 * and shape-based byte size, then queues sequential pixel-data copies via01348. Does not program DMA hardware
 * directly. */
void sub_08008DB8(u16 animId, u16 frame, struct AnimHeader005 *data, u8 *tiles, u8 *dest)
{
    u8 *out;
    struct SpriteFrame005 *spriteFrame;
    struct Anim005 *anim;
    struct AnimFrame005 *animFrame;
    struct SpritePart005 *part;
    u32 size;
    u32 i;

    if (data->count < animId)
        return;
    spriteFrame = (struct SpriteFrame005 *)((u8 *)data + data->unk4);
    anim = (struct Anim005 *)((u8 *)data + data->animsOffset);
    anim += animId;
    animFrame = (struct AnimFrame005 *)((u8 *)anim + anim->framesOffset);
    animFrame += frame;
    spriteFrame += animFrame->unk0;
    part = (struct SpritePart005 *)((u8 *)spriteFrame + spriteFrame->partsOffset);
    out = dest;
    size = 0;
    for (i = 0; i < spriteFrame->numParts; i++, part++)
    {
        u8 *src = tiles + ((part->tile | (part->tileHigh << 10)) << 5);

        out += size;
        if (part->unk1 >> 6)
            size = animSizes005[part->unk3 >> 6];
        else
            size = animSquare005[part->unk3 >> 6];
        animCopy005(src, out, size);
    }
}
struct DrawNode005 { struct DrawNode005 *prev,*next; u32 x,y; u16 a,b; u32 g,h; void *f; u16 pad20; u8 mode:3; u8 flag:1; u8 bits:3; u8 top:1; u8 pad23; u16 c,d,e,pad2A; };
extern struct DrawNode005 *headDraw005 asm("gUnk_030028C0");
extern struct DrawNode005 *tailDraw005 asm("gUnk_030028C4");
extern u32 usedDraw005 asm("gUnk_030028C8");
extern struct DrawNode005 poolDraw005[50] asm("gUnk_030028D0");
/* [AppendSpriteDrawRequest] Allocates a record from the same shared 50-entry sprite draw pool, stores
 * position/animation/frame, priority and palette/record/graphics pointers, clears mosaic/object-mode fields
 * and appends it to the draw list. Performs no Y/priority ordering search. Returns null when full. Although
 * the local struct calls the low 3-bit field mode, the common renderer uses it as sprite priority; record bit
 * 7 is retained. */
struct DrawNode005 *sub_08008E74(u32 a,u32 b,u16 c,u16 d,u8 e,void *f,u32 g,u32 h)
{
    struct DrawNode005 *node;
    if (usedDraw005 > 49) return 0;
    node = &poolDraw005[usedDraw005];
    usedDraw005++;
    node->x=a; node->y=b; node->a=c; node->b=d;
    node->mode=e;
    node->f=f; node->g=g; node->h=h;
    node->flag=0; node->bits=0;
    node->c=0; node->d=0; node->e=0;
    if (tailDraw005 != 0) {
        tailDraw005->next=node; node->prev=tailDraw005; node->next=0; tailDraw005=node;
    } else {
        headDraw005=node; tailDraw005=node; node->prev=0; node->next=0;
    }
    return node;
}
/* [AppendSpriteDrawRequestWithMosaicAndObjectMode] Appends a record from the common 50-entry sprite draw pool
 * while storing explicit mosaic and object-mode fields. Priority occupies low 3 bits, mosaic uses bit 3 and
 * object mode uses bits 4..6; bit 7 is preserved. The common renderer maps these to OAM attributes, with the
 * hardware object-mode assignment retaining its own field width. Performs no Y/priority ordering search and
 * returns null when full. */
struct DrawNode005 *sub_08008F2C(u32 a,u32 b,u16 c,u16 d,u8 e,u8 flag,u8 bits,void *f,u32 g,u32 h)
{
    struct DrawNode005 *node;
    if (usedDraw005 > 49) return 0;
    node = &poolDraw005[usedDraw005];
    usedDraw005++;
    node->x=a; node->y=b; node->a=c; node->b=d;
    node->mode=e;
    node->f=f; node->g=g; node->h=h;
    node->flag=flag; node->bits=bits;
    node->c=0; node->d=0; node->e=0;
    if (tailDraw005 != 0) {
        tailDraw005->next=node; node->prev=tailDraw005; node->next=0; tailDraw005=node;
    } else {
        headDraw005=node; tailDraw005=node; node->prev=0; node->next=0;
    }
    return node;
}
/* [RenderQueuedSpriteDrawRequests] Walks the sprite draw list beginning at 0x030028C0 and invokes matched
 * renderer sub_08007AA4 for each record, following +4 next pointers. Leaves the queue links/count intact and
 * ignores individual renderer return values. The common scheduler-frame service calls it before marking VBlank
 * transfer work ready; it is not itself a queue-clear or hardware-OAM upload routine. */
void sub_08009014(void) {
    void *var_r4;

    var_r4 = gUnk_030028C0;
    if (var_r4 != NULL) {
        do {
            sub_08007AA4(var_r4);
            var_r4 = M2C_FIELD(var_r4, void **, 4);
        } while (var_r4 != NULL);
    }
}
/* [ReadSecondHalfwordMinusOne] Single return reads M2C_FIELD(arg0,u16*,2)-1: zero returns-1 and no u16
 * narrowing or null check occurs. */
s32 sub_08009034(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 2) - 1;
}
/* [SetBlendRegisterShadow] Packs target masks/effect into shadow+0x40, EVA/EVB into+0x42 and brightness
 * into+0x44; B50 copies these to BLDCNT/BLDALPHA/BLDY at 0x50/0x52/0x54. */
void sub_0800903C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    u16 a = arg0;
    u16 b = arg1;
    u16 c = arg2;
    u16 d = arg3;
    u16 e = arg4;
    u16 f = arg5;

    gUnk_03001250[0x40 / 2] = a | (c << 6) | (b << 8);
    gUnk_03001250[0x42 / 2] = d | (e << 8);
    gUnk_03001250[0x44 / 2] = f;
}
/* [SetSpriteGraphicsVramBase] Stores the complete input word as the shared sprite graphics destination base at
 * 0x030028BC. Matched sprite renderers add tile usage times 32 to this base when queuing graphics transfers.
 * It does not validate that the input is aligned or lies in OBJ VRAM, and does not clear allocation counters
 * or copy graphics itself. */
void sub_0800907C(s32 arg0) {
    gUnk_030028BC = arg0;
}
