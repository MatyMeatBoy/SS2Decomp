#include "global.h"
extern void sub_0802A7DC();

/* [CycleActorHorizontalRoute] Requests looping8, relative movement-10 over600, nonloop8/-4 over10, then
 * looping9. */
void sub_0803B69C(s32 arg0) {
    u16 n;
    for (;;) {
        sub_0802939C(arg0, 8);
        sub_08028D98(arg0, -10, 0, 600);
        sub_08029174(arg0, 8);
        sub_08028D98(arg0, -4, 0, 10);
        sub_0802939C(arg0, 9);
        n = 100;
        while (n != 0) {
            sub_080003F0();
            if (sub_080021A8() != 0) break;
            n--;
        }
        sub_0802926C(arg0, 10);
        n = 30;
        while (n != 0) {
            sub_080003F0();
            if (sub_080021A8() != 0) break;
            n--;
        }
        sub_08028D98(arg0, 14, 0, 20);
    }
}
/* [ShowProgressionDialogs333] Locks local player/input and prepares actor; progression byte1BA/1C6 bit2
 * overrides with140158, otherwise highest completion bit0..9 chooses14014E..140157 with14014D fallback. All
 * message waits permit cancellation; restores actor and clears both locks after selection. */
void sub_0803B720(s32 arg0) {
    register u32 offset asm("r2");
    u8 *p;
    u32 flags;
    u32 msg;
    u32 off;
    u8 *base;
    register s32 raw asm("r0");
    s32 shifted;
    register u32 one asm("r0");
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
offset=sub_080020F4();offset*=PLAYER_SIZE;
    p=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(p+PLAYER_FIELD(0x30))|=1;
#endif

    sub_0800D0F4();
    sub_0802949C(arg0,0);
    if(sub_0800CE30()) flags=*(u32 *)((u8 *)gUnk_03005CF4+0x7C);
    else flags=*(u32 *)((u8 *)gUnk_03005CF4+0x74);
    if(sub_0800CE30()) {base=(u8 *)gUnk_03005CF4;off=0x1C6;}
    else {base=(u8 *)gUnk_03005CF4;off=0x1BA;}
    raw=*(base+off);shifted=raw >> 2;one=1;
    if(shifted & one) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140158);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 0x200) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140157);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 256) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140156);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 128) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140155);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 64) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140154);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 32) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140153);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 16) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140152);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 8) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140151);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 4) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x140150);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 2) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x14014F);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else if(flags & 1) {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x14014E);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    } else {
        while(sub_0805F184()) sub_080003F0();
        while(sub_0805EF90()) sub_080003F0();
        msg=sub_0805DF38(1,15,2,0,-1,0x14014D);
        while(sub_0805EEFC((void *)msg)==0) {
            if(sub_0800CDF8()) {sub_0805EFBC();break;}
            sub_080003F0();
        }
    }
    sub_08029788(arg0);
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset=sub_080020F4();offset*=PLAYER_SIZE;
    p=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(p+PLAYER_FIELD(0x30))&=~1;
#endif

    sub_0800D108();
}
extern void sub_0805990C(void);
struct T39BC3CItem {u16 id,kind;u8 data[12];};
struct T39BC3CSlot {u32 id;u8 pad[0x3E];u16 state;u8 rest[0x2C];};
static inline struct T39BC3CSlot *t39_bc3c_find(u32 id) {
 u32 off;struct T39BC3CSlot *p;u32 i;u8 *base=(u8 *)gUnk_03005CF4;off=0x7A4;p=(struct T39BC3CSlot *)(base+off);
 for(i=0;i<=14;i++,p++) if(p->id==id) return p;
 sub_080003F0();return 0;
}
static inline u32 t39_bc3c_id(u8 *p) {u32 v=*(u16 *)p;return v;}
static inline void t39_bc3c_init(struct T39BC3CItem *p,u32 id,u32 kind) {register u32 a asm("r1")=id;u32 b=kind;struct T39BC3CItem *out;asm("" : "+r"(a),"+r"(b));out=p;out->id=a;out->kind=b;}
static inline void t39_bc3c_clear(u8 *p) {register u32 i asm("r4")=0;register u8 *out asm("r1")=p;do {out[i]=0;i++;}while(i<=11);}
static inline u32 t39_bc3c_one(void) {return 1;}

/* [ExchangeItemFortyEight] When mode-selected byte mask0x1 is clear, displays message28B and host with
 * inventory type1:id0x30 removes one matching item, sets entity animation/state3, attempts inventory insertion
 * of one descriptor6:0x52 or1:0x63 by mode, requests callback5990C(8), then shows result. Completed-bit path
 * shows28F. Player flag1/input helper are restored on normal exit; dialog abort only closes dialog, not whole
 * transaction. Inventory insertion return is ignored; consumed inputs are not restored on insertion failure. */
void sub_0803BC3C(u32 arg0) {
 struct T39BC3CItem req;
 u8 unused[16];
 register u32 one asm("r4");
 u8 *selected;
 u32 firstOff;
 register u8 *dat asm("r6");
 struct T39BC3CItem *item;
 struct T39BC3CSlot *slot;
 s32 total;
 s32 left;
 u32 scan;
 register u32 zero asm("r5");
 u8 **items;
 u8 *base0;
 register u8 *base1 asm("r1");
 u8 **entityGlobal;
 register u32 mul asm("r1");
 register u32 entityOffset asm("r0");
 u8 *entryId;
 u32 fieldOff;
 u32 i,j,msg;
 u32 idx;
 u8 *p,*base;
 u8 *player;
 u32 flags;
 u32 id;
 u32 mode;
 register u32 offset asm("r2");
#ifdef REGION_JP
 {struct Player *pp=&((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()];flags=pp->flags;one=1;pp->flags=flags|one;}
#else
 mul=PLAYER_SIZE*sub_080020F4();player=(u8 *)gUnk_03003CE0+mul;flags=*(u32 *)(player+PLAYER_FIELD(0x30));one=1;*(u32 *)(player+PLAYER_FIELD(0x30))=flags|one;
#endif
 sub_0800D0F4();sub_0802949C(arg0,0);
 if(sub_0800CE30()) selected=(u8 *)gUnk_03005CF4+0x1C4;
 else {register u32 off asm("r3");selected=(u8 *)gUnk_03005CF4;off=0x1B8;selected+=off;}
 if(!(*selected&one)) {
  while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x14028B);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();}
  total=0;idx=0;item=(struct T39BC3CItem *)((u8 *)gUnk_030034E0+SAVE_FIELD(0x150));
  do {if(t39_bc3c_id((u8 *)item)==1&&item->kind==0x30) total++;item++;idx++;} while(idx<=24);
  if(total>0 && sub_080020F4()==0) {
   id=arg0;mode=3;if(id>0x100000) {slot=t39_bc3c_find(id);if(slot)slot->state=mode;}
#if defined(REGION_USA) || defined(REGION_JP)
   else if(arg0) {id=arg0-1;if(id<=4){u8 **table=(u8 **)&gUnk_030056F4;u32 eo=id*ENEMY_SIZE;u8 *e=*table;e+=eo;sub_08019EB8(*(u16 *)(e+2),3);}}
#else
   else if(arg0) {id=arg0-1;if(id<=4){entityGlobal=(u8 **)&gUnk_030056F4;entityOffset=id*ENEMY_SIZE;base1=*entityGlobal+entityOffset;sub_08019EB8(*(u16 *)(base1+2),3);}}
#endif
#ifdef REGION_JP
   else {u32 index=sub_080020F4()*PLAYER_SIZE;u16 *t,*alias;alias=(u16 *)(index+(u32)gUnk_03003CE0);t=alias;t=(u16 *)((u8 *)t+PLAYER_FIELD(0x11E));alias=t;*alias=mode;}
#else
   else {entityOffset=sub_080020F4()*PLAYER_SIZE;base0=(u8 *)gUnk_03003CE0+entityOffset;mul=PLAYER_FIELD(0x11E);*(u16 *)(base0+mul)=mode;}
#endif
   dat=req.data;while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x14028C);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();}
   left=1;scan=0;items=(u8 **)&gUnk_030034E0;zero=0;
again:
    base0=*items;base1=base0+scan*16;
    fieldOff=SAVE_FIELD(0x150);entryId=base1+fieldOff;if(t39_bc3c_id(entryId)==1 && (fieldOff=SAVE_FIELD(0x152),base1+=fieldOff,*(u16 *)base1)==0x30) {
      left--;*(u16 *)entryId=zero;*(u16 *)base1=zero;if(!left)goto done;
    }
    scan++;if(scan<=24)goto again;
done:
   if(!sub_0800CE30()) { t39_bc3c_init(&req,6,0x52);t39_bc3c_clear(dat);
 for(i=0;i<t39_bc3c_one();i++) sub_0805AB20(&req);
 sub_08068070((u32)sub_0805990C,8);
 if(!(gUnk_030027D0&32))sub_08006D08(51);
 while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x14028D);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();} }
   else { t39_bc3c_init(&req,1,0x63);t39_bc3c_clear(dat);
 for(i=0;i<t39_bc3c_one();i++) sub_0805AB20(&req);
 sub_08068070((u32)sub_0805990C,8);
 if(!(gUnk_030027D0&32))sub_08006D08(51);
 while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x14028E);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();} }
  }
 } else { while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x14028F);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();} }
#ifdef REGION_JP
 ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;sub_0800D108();
#else
 offset=sub_080020F4();offset*=PLAYER_SIZE;p=(u8 *)gUnk_03003CE0+offset;
 *(u32 *)(p+PLAYER_FIELD(0x30))&=~1;sub_0800D108();
#endif
}
struct T39C008Item {u16 id,pad;s32 count;u32 a,b;};
static inline s32 t39_c008_byte(u8 *p) { return *p; }
static inline s32 t39_c008_test(s32 value,u32 one) { return (value>>3)&one; }
/* [SpendHundredCurrencyDialogue484] Locks input; multiplayer shows0x1401F5. In single player, progression
 * byte+0x1B9/+0x1C5 bit3 already set shows0x1401E9. Otherwise asks0x1401E3, possibly repeats0x1401E5 until
 * zero choice, then asks0x1401E4. Response1 sums currency id10 across25 bag slots and15*storagePages records;
 * total>99 shows0x1401E6, hides actor6, calls SpendInventoryCurrency(100) and sets bit3. Insufficient total
 * shows0x1401E8, other response0x1401E7. Clears locks; no rollback if spender outcome differs. */
void sub_0803C008(void) {
    register u32 offset asm("r2");
    u8 *p,*q;
    register u8 *base asm("r0");
    u32 off;
    u8 **gp;
    u8 **gpLoad;
    register u32 firstOff asm("r4");
    register s32 count asm("r0");
    u32 msg,one;
    register u32 choice asm("r4");
    register s32 total asm("r3");
    register s32 n asm("r1");
    struct T39C008Item *item;
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
offset=sub_080020F4();offset*=PLAYER_SIZE;
    p=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(p+PLAYER_FIELD(0x30))|=1;
#endif

    sub_0800D0F4();
    one=sub_08002164();
    if(one==1) {
        if(sub_0800CE30()) {base=(u8 *)gUnk_03005CF4;off=0x1C5;}
        else {base=(u8 *)gUnk_03005CF4;off=0x1B9;}
        if(!t39_c008_test(t39_c008_byte(base+off),one)) {
            while(sub_0805F184()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x1401E3);
while(!sub_0805EEFC((void *)msg)) sub_080003F0();
            choice=sub_0805EF14((u8 *)msg); asm("" : "+r"(choice));
            if(choice==0) { do { while(sub_0805F184()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x1401E5);
while(!sub_0805EEFC((void *)msg)) sub_080003F0(); } while(sub_0805EF14((u8 *)msg)); }
            while(sub_0805F184()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x1401E4);
while(!sub_0805EEFC((void *)msg)) sub_080003F0();
            if(sub_0805EF14((u8 *)msg)==1) {
                total=0;gpLoad=(u8 **)&gUnk_030034E0;base=*gpLoad;firstOff=SAVE_FIELD(0x150);asm("" : "+r"(firstOff));item=(struct T39C008Item *)(base+firstOff);gp=gpLoad;n=24;
                do {if(item->id==10) total+=item->count; n--;item++;} while(n>=0);
                base=*gp;item=(struct T39C008Item *)(base+SAVE_FIELD(0x2E0));
                count=15 * *(u16 *)(base+SAVE_FIELD(0x6A));
                if(count>0) {n=count;do {if(item->id==10) total+=item->count; n--;item++;} while(n);}
                if(total>99) {
                    while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x1401E6);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();}
                    if(!(gUnk_030027D0&32)) sub_08006D08(35);
                    sub_08028AAC(6,9999,9999,0);
                    sub_0807C014(100);
                    if(sub_0800CE30()) {base=(u8 *)gUnk_03005CF4;firstOff=0x1C5;asm("" : "+r"(firstOff));q=base+firstOff;} else {base=(u8 *)gUnk_03005CF4;off=0x1B9;q=base+off;} {register u32 old asm("r1");register u32 bits asm("r0");old=*q;bits=8;*q=bits|old;}
                } else { while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x1401E8);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();} }
            } else { while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x1401E7);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();} }
        } else { while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x1401E9);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();} }
    } else { while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x1401F5);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();} }
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset=sub_080020F4();offset*=PLAYER_SIZE;
    p=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(p+PLAYER_FIELD(0x30))&=~1;
#endif

    sub_0800D108();
}
extern void sub_0803C4C0(void);
/* [RunTempleOfLightAttendantDialogue] Sets local player flags bit 0 (input suppression) and
 * BeginLocalPlayerEventLock, with no facing change. Waits for a free dialogue-task slot, asks 0x140203 with
 * timing -2 and waits for completion without an abort test. When DialogueSelectionIsZero returns 1, it calls
 * EnqueueLinkGuardedSceneCallbackTask(sub_0803C4C0, 0, 0) (result ignored) and returns at once, leaving local
 * flag bit 0 and the event lock set for the requested callback. Otherwise it shows 0x140204 with the usual
 * slot waits and IsWorldTaskSuspendRequested abort, clears local flag bit 0 and calls EndLocalPlayerEventLock. */
void sub_0803C3C8(void) {
    u32 msg;
    u8 *p;
    register u32 offset asm("r2");
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    offset = sub_080020F4();
    offset *= PLAYER_SIZE;
    p = (u8 *)gUnk_03003CE0 + offset;
    *(u32 *)(p + PLAYER_FIELD(0x30)) |= 1;
#endif
    sub_0800D0F4();
    while (sub_0805F184()) sub_080003F0();
    msg = sub_0805DF38(1,15,2,0,-2,0x140203);
    while (!sub_0805EEFC((void *)msg)) sub_080003F0();
    if (sub_0805EF14((u8 *)msg) == 1) {
        sub_08068820((void *)sub_0803C4C0,0,0);
        return;
    }
    while (sub_0805F184()) sub_080003F0();
    while (sub_0805EF90()) sub_080003F0();
    msg = sub_0805DF38(1,15,2,0,-1,0x140204);
    while (!sub_0805EEFC((void *)msg)) {
        if (sub_0800CDF8()) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
    offset = sub_080020F4();
    offset *= PLAYER_SIZE;
    p = (u8 *)gUnk_03003CE0 + offset;
    *(u32 *)(p + PLAYER_FIELD(0x30)) &= ~1;
#endif
    sub_0800D108();
}
/* [StageDialogs517Then516] Locks input, fades screen, closes dialog, positions actor0 at x236 plus multiplayer
 * offset and y160, sets direction4/animation0, waits30, restores screen, clears scene word+0x6C bit0,
 * shows0x140205, waits200 ticks, invokes sub_0805CDF8, shows cancellable0x140204, unlocks and resets local
 * player state0. */
void sub_0803C4C0(void) {
    s32 x;
    u16 n;
    u32 msg;
    register u32 offset asm("r2");
    u8 *p;
    u8 *last;
    s32 mask;
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
offset=sub_080020F4(); offset*=PLAYER_SIZE;
    p=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(p+PLAYER_FIELD(0x30))|=1;
#endif

    sub_0800D0F4();
    sub_0801AA8C(30);
    while(!sub_0801AAE0()) sub_080003F0();
    sub_0805EFBC();
    do { sub_080003F0(); } while(sub_0805F184());
    if(sub_08002164()==1) x=0;
    else switch(sub_080020F4()) {
        case 0:x=-12;break;
        case 1:x=12;break;
        case 2:x=-36;break;
        case 3:x=36;break;
    }
    sub_08028AAC(0,(u16)(x+236),160,0);
    sub_080290E4(0,4);
    sub_0802939C(0,0);
    n=30;
    while(n) { sub_080003F0(); if(sub_080021A8()) break; n--; }
    sub_0801AA34(30);
    while(!sub_0801AAE0()) sub_080003F0();
    p=(u8 *)gUnk_03005CF4; mask=~1;
    *(u32 *)(p+0x6C)&=mask;
    while(sub_0805F184()) sub_080003F0();
    while(sub_0805EF90()) sub_080003F0();
    msg=sub_0805DF38(1,15,2,0,45,0x140205);
    while(!sub_0805EEFC((void *)msg)) sub_080003F0();
    n=200;
    while(n) { sub_080003F0(); if(sub_080021A8()) break; n--; }
    sub_0805CDF8();
    while(sub_0805F184()) sub_080003F0();
    while(sub_0805EF90()) sub_080003F0();
    msg=sub_0805DF38(1,15,2,0,-1,0x140204);
    while(!sub_0805EEFC((void *)msg)) {
        if(sub_0800CDF8()) {sub_0805EFBC();break;}
        sub_080003F0();
    }
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset=sub_080020F4();offset*=PLAYER_SIZE;
    p=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(p+PLAYER_FIELD(0x30))&=~1;
#endif

    sub_0800D108();
    last=(u8 *)gUnk_03003CE0+PLAYER_SIZE*sub_080020F4();
    *(u16 *)(last+PLAYER_FIELD(0x20))=0;
}
struct T39C698Item {u16 id,pad;s32 count;u32 a,b;};
struct T39C698Req {u16 id,kind;u8 data[12];};
static inline void t39_c698_init(struct T39C698Req *p,u32 id,u32 kind) {register u32 a asm("r1")=id;u32 b=kind;struct T39C698Req *out;asm("" : "+r"(a),"+r"(b));out=p;out->id=a;out->kind=b;}
static inline void t39_c698_clear(u8 *p) {register u32 i asm("r4")=0;u8 *out=p;do {out[i]=0;i++;}while(i<=11);}
static inline u32 t39_c698_byte(u8 *p) {register u32 value asm("r0")=*p;asm("" : "+r"(value));return value;}
static inline u32 t39_c698_valid(void) {s32 value=sub_0805CFA0();register u32 result asm("r1")=1;if(value<0)result=0;return result;}
static inline u32 t39_c698_one(void) {return 1;}
static inline void t39_c698_store(u32 value) {register u32 shifted asm("r0");u32 v;register u8 *base asm("r0");u32 off;shifted=value<<24;v=shifted>>24;
 if(sub_0800CE30()) {base=(u8 *)gUnk_03005CF4;off=0x1C2;} else {base=(u8 *)gUnk_03005CF4;off=0x1B6;}
 *(base+off)=v;
}
/* [BuyProgressiveItem24] Locks player/input and sets actor animation2, shows140292 and asks a tier-dependent
 * choice140296..14029F from progression byte1B6/1C2. Nonzero response totals kind10 quantities across
 * bag/storage, requires100*(tier+1) and a nonnegative slot query, debits via7C014 and submits item1/24,
 * incrementing tier unless9. Refusal, insufficient total or no slot show distinct dialogs. Restores animation0
 * and unlocks; insertion result ignored, unsupported tier leaves response unspecified in C. */
void sub_0803C698(s32 arg0) {
 struct T39C698Req req;
 u8 unused[16];
 register u32 offset asm("r2");
 u8 *p;
 register u8 *base asm("r0");
 u32 off;
 u32 msg;
 u32 firstMsg;
 u32 answer;
 u32 level;
 u32 next;
 u8 nextByte;
 s32 total;
 s32 n;
 s32 count;
 register u32 firstOff asm("r4");
 u8 **gpLoad;
 register u8 **gp asm("r4");
 struct T39C698Item *item;
 u32 i,valid;
 
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
offset=sub_080020F4();offset*=PLAYER_SIZE;p=(u8 *)gUnk_03003CE0+offset;
 *(u32 *)(p+PLAYER_FIELD(0x30))|=1;
#endif
sub_0800D0F4();sub_0802939C(arg0,2);
 while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
firstMsg=sub_0805DF38(1,15,2,0,-1,0x140292);
while(!sub_0805EEFC((void *)firstMsg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();}
 if(sub_0800CE30()) {base=(u8 *)gUnk_03005CF4;off=0x1C2;} else {base=(u8 *)gUnk_03005CF4;off=0x1B6;}
 level=t39_c698_byte(base+off);
 switch(level) {
 case 0: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x140296);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 1: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x140297);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 2: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x140298);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 3: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x140299);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 4: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x14029A);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 5: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x14029B);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 6: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x14029C);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 7: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x14029D);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 8: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x14029E);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
case 9: while(sub_0805F184())sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-2,0x14029F);
while(!sub_0805EEFC((void *)msg))sub_080003F0(); answer=sub_0805EF14((u8 *)msg);break;
 }
 if(answer!=0) {
  total=0;gpLoad=(u8 **)&gUnk_030034E0;base=*gpLoad;firstOff=SAVE_FIELD(0x150);asm("" : "+r"(firstOff));item=(struct T39C698Item *)(base+firstOff);gp=gpLoad;
  next=level+1;n=24;
  do {if(item->id==10)total+=item->count;n--;item++;}while(n>=0);
  base=*gp;item=(struct T39C698Item *)(base+SAVE_FIELD(0x2E0));
  count=15 * *(u16 *)(base+SAVE_FIELD(0x6A));
  if(count>0){n=count;do {if(item->id==10)total+=item->count;n--;item++;}while(n);}
  if(total>=(s32)(100*next)) {
   valid=t39_c698_valid();
   if(valid) {
    if(!(gUnk_030027D0&32))sub_08006D08(51);
    sub_0807C014(100*level+100);
    t39_c698_init(&req,1,0x24);t39_c698_clear(req.data);
    for(i=0;i<t39_c698_one();i++)sub_0805AB20(&req);
    if(level!=9) t39_c698_store(next);
    while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x140295);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();}
   } else {while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x1402A0);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();}}
  } else {while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x140294);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();}}
 } else {while(sub_0805F184()) sub_080003F0();
while(sub_0805EF90()) sub_080003F0();
msg=sub_0805DF38(1,15,2,0,-1,0x140293);
while(!sub_0805EEFC((void *)msg)) {if(sub_0800CDF8()) {sub_0805EFBC();break;} sub_080003F0();}}
 sub_0802939C(arg0,0);
 
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset=sub_080020F4();offset*=PLAYER_SIZE;p=(u8 *)gUnk_03003CE0+offset;
 *(u32 *)(p+PLAYER_FIELD(0x30))&=~1;
#endif
sub_0800D108();
}
/* [ConfirmProgressStageAdvance] Sets player flag1, faces entity and picks yes/no message0x1404EE..4F7 from
 * highest progress bit256..1/default. Confirmation ORs next bit into mode-selected progress word; noninitial
 * stages also write lower-bit mask to state+0x50. Decline leaves progress unchanged. Restores entity29788 and
 * player flag/input helper; waits have no abort branch. */
void sub_0803CC50(s32 arg0) {
    u8 **var_r2;
    u8 **gp3;
    u8 *state2;
    register u32 mask1 asm("r1");
    register u32 value0 asm("r0");
    register u32 lowmask asm("r4");
    u8 *state1;
    register u32 offset asm(JP_ALT("r2", "r1"));
    s32 var_r1;
    s32 var_r1_2;
    u32 temp_r4;
    u32 temp_r4_10;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r4_8;
    u32 temp_r4_9;
    u8 *temp_r2;
    u8 *temp_r2_2;

    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2+PLAYER_FIELD(0x30)) | 1);
    sub_0800D0F4();
    sub_0802949C(arg0, 0);
    if (sub_0800CE30() != 0) {
        var_r1 = *(u32 *)((u8 *)gUnk_03005CF4+0x7C);
    } else {
        var_r1 = *(u32 *)((u8 *)gUnk_03005CF4+0x74);
    }
    if (0x100 & var_r1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404F7U);

        while (sub_0805EEFC((void *) temp_r4) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4) == 0) {

        } else {
            if (sub_0800CE30() != 0) {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x200;value0=*(u32 *)(state2+0x7C);*(u32 *)(state2+0x7C)=value0|mask1;
            } else {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x200;value0=*(u32 *)(state2+0x74);*(u32 *)(state2+0x74)=value0|mask1;
            }
            var_r2 = gp3;
            var_r1_2 = 0x1FF;
            goto block_119;
        }
    } else if (0x80 & var_r1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_2 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404F6U);

        while (sub_0805EEFC((void *) temp_r4_2) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_2) == 0) {

        } else {
            if (sub_0800CE30() != 0) {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x100;value0=*(u32 *)(state2+0x7C);*(u32 *)(state2+0x7C)=value0|mask1;
            } else {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x100;value0=*(u32 *)(state2+0x74);*(u32 *)(state2+0x74)=value0|mask1;
            }
            var_r2 = gp3;
            var_r1_2 = 0xFF;
            goto block_119;
        }
    } else if (0x40 & var_r1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_3 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404F5U);

        while (sub_0805EEFC((void *) temp_r4_3) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_3) == 0) {

        } else {
            if (sub_0800CE30() != 0) {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x80;value0=*(u32 *)(state2+0x7C);*(u32 *)(state2+0x7C)=value0|mask1;
            } else {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x80;value0=*(u32 *)(state2+0x74);*(u32 *)(state2+0x74)=value0|mask1;
            }
            var_r2 = gp3;
            var_r1_2 = 0x7F;
            goto block_119;
        }
    } else if (0x20 & var_r1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_4 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404F4U);

        while (sub_0805EEFC((void *) temp_r4_4) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_4) == 0) {

        } else {
            if (sub_0800CE30() != 0) {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x40;value0=*(u32 *)(state2+0x7C);*(u32 *)(state2+0x7C)=value0|mask1;
            } else {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x40;value0=*(u32 *)(state2+0x74);*(u32 *)(state2+0x74)=value0|mask1;
            }
            var_r2 = gp3;
            var_r1_2 = 0x3F;
            goto block_119;
        }
    } else if (0x10 & var_r1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_5 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404F3U);

        while (sub_0805EEFC((void *) temp_r4_5) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_5) == 0) {

        } else {
            if (sub_0800CE30() != 0) {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x20;value0=*(u32 *)(state2+0x7C);*(u32 *)(state2+0x7C)=value0|mask1;
            } else {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x20;value0=*(u32 *)(state2+0x74);*(u32 *)(state2+0x74)=value0|mask1;
            }
            var_r2 = gp3;
            var_r1_2 = 0x1F;
            goto block_119;
        }
    } else if (8 & var_r1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_6 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404F2U);

        while (sub_0805EEFC((void *) temp_r4_6) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_6) == 0) {

        } else {
            if (sub_0800CE30() != 0) {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x10;value0=*(u32 *)(state2+0x7C);*(u32 *)(state2+0x7C)=value0|mask1;
            } else {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=0x10;value0=*(u32 *)(state2+0x74);*(u32 *)(state2+0x74)=value0|mask1;
            }
            var_r2 = gp3;
            var_r1_2 = 0xF;
            goto block_119;
        }
    } else if (4 & var_r1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_7 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404F1U);

        while (sub_0805EEFC((void *) temp_r4_7) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_7) == 0) {

        } else {
            if (sub_0800CE30() != 0) {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=8;value0=*(u32 *)(state2+0x7C);*(u32 *)(state2+0x7C)=value0|mask1;
            } else {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=8;value0=*(u32 *)(state2+0x74);*(u32 *)(state2+0x74)=value0|mask1;
            }
            var_r2 = gp3;
            var_r1_2 = 7;
            goto block_119;
        }
    } else if (2 & var_r1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_8 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404F0U);

        while (sub_0805EEFC((void *) temp_r4_8) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_8) == 0) {

        } else {
            if (sub_0800CE30() != 0) {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=4;value0=*(u32 *)(state2+0x7C);*(u32 *)(state2+0x7C)=value0|mask1;
            } else {
                gp3=(u8 **)&gUnk_03005CF4;state2=*gp3;mask1=4;value0=*(u32 *)(state2+0x74);*(u32 *)(state2+0x74)=value0|mask1;
            }
            var_r2 = gp3;
            var_r1_2 = 3;
            goto block_119;
        }
    } else if (var_r1 & 1) {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_9 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404EFU);

        while (sub_0805EEFC((void *) temp_r4_9) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_9) != 0) {lowmask=2;
            if (sub_0800CE30() != 0) {
                var_r2 = (u8 **)&gUnk_03005CF4;
                state1=*var_r2;value0=*(u32 *)(state1+0x7C);*(u32 *)(state1+0x7C)=value0|lowmask;
            } else {
                var_r2 = (u8 **)&gUnk_03005CF4;
                state1=*var_r2;value0=*(u32 *)(state1+0x74);*(u32 *)(state1+0x74)=value0|lowmask;
            }
            var_r1_2 = 1;
block_119:
            *(u32 *)(*var_r2+0x50) = var_r1_2;
            if (!(gUnk_030027D0 & 0x20)) {
                sub_08006D08(0x32U);
            }
        }
    } else {

        while (sub_0805F184() != 0) sub_080003F0();
        temp_r4_10 = sub_0805DF38(1U, 0xFU, 2U, 0U, -2, 0x1404EEU);

        while (sub_0805EEFC((void *) temp_r4_10) == 0) sub_080003F0();
        if (sub_0805EF14((u8 *) temp_r4_10) != 0) {lowmask=1;
            if (sub_0800CE30() != 0) {
                state1=(u8 *)gUnk_03005CF4;value0=*(u32 *)(state1+0x7C);*(u32 *)(state1+0x7C)=value0|lowmask;
            } else {
                state1=(u8 *)gUnk_03005CF4;value0=*(u32 *)(state1+0x74);*(u32 *)(state1+0x74)=value0|lowmask;
            }
            if (!(gUnk_030027D0 & 0x20)) {
                sub_08006D08(0x32U);
            }
        }
    }
    sub_08029788(arg0);
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2_2=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2_2+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2_2+PLAYER_FIELD(0x30)) & ~1);
    sub_0800D108();
}

extern void sub_0802949C(s32,s32);
extern void sub_08029788(s32);
extern u8 *gStateD1F8 asm("gUnk_03005CF4");
/* [AskDialogue1272Then1273] Locks local player and input, prepares passed actor, asks two sequential choices
 * 0x1404F8 and 0x1404F9. Nonzero responses independently set progression byte +0x1B8/+0x1C4 bits6 and7 and
 * play sound0x32 unless muted. Restores actor and unlocks. Choice waits have no cancellation path. */
void sub_0803D1F8(s32 arg0) {
 register s32 offset asm("r2");
 u8 *p;
 u32 dialog;
 u8 *state;
 u32 field;
 register u32 raw asm("r2");
 register u32 mask asm("r0");
 
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
offset=sub_080020F4(); offset*=PLAYER_SIZE;
 p=(u8 *)gUnk_03003CE0+offset;
 *(u32 *)(p+PLAYER_FIELD(0x30))|=1;
#endif

 sub_0800D0F4(); sub_0802949C(arg0,0);
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x1404F8);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)!=0) {
 if(sub_0800CE30()!=0) {state=gStateD1F8;field=0x1C4;} else {state=gStateD1F8;field=0x1B8;}
 state+=field;
 raw=*state; mask=0x40;
 *state=mask|raw;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 }
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x1404F9);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)!=0) {
 if(sub_0800CE30()!=0) {state=gStateD1F8;field=0x1C4;} else {state=gStateD1F8;field=0x1B8;}
 state+=field;
 mask=0x80; raw=*state;
 *state=mask|raw;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 }
 sub_08029788(arg0);
 
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset=sub_080020F4(); offset*=PLAYER_SIZE;
 p=(u8 *)gUnk_03003CE0+offset;
 *(u32 *)(p+PLAYER_FIELD(0x30))&=~1;
#endif

 sub_0800D108();
}
extern void sub_0802949C(s32, s32);
extern void sub_08029788(s32);
extern u8 *gStateD36C asm("gUnk_03005CF4");
/* [ConfirmDialogueAndSetProgress] Begins input/event locks and turns actor toward local player. */
void sub_0803D36C(s32 arg0) {
    register s32 offset asm("r2");
    u8 *p;
    u32 dialog;
    register u32 value asm("r4");
    u8 *state;
    u32 field;
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    offset = sub_080020F4();
    offset *= PLAYER_SIZE;
    p = (u8 *)gUnk_03003CE0 + offset;
    *(u32 *)(p + PLAYER_FIELD(0x30)) |= 1;
#endif
    sub_0800D0F4();
    sub_0802949C(arg0, 0);
    while (sub_0805F184() != 0) sub_080003F0();
    dialog = sub_0805DF38(1, 15, 2, 0, -2, 0x1404FA);
    while (sub_0805EEFC((void *)dialog) == 0) sub_080003F0();
    if (sub_0805EF14((u8 *)dialog) != 0) {
        if (!(gUnk_030027D0 & 0x20)) sub_08006D08(0x32);
        value = 10;
        if (sub_0800CE30() != 0) {
            state = gStateD36C;
            field = 0x1BF;
        } else {
            state = gStateD36C;
            field = 0x1B3;
        }
        state += field;
        *state = value;
    }
    sub_08029788(arg0);
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
    offset = sub_080020F4();
    offset *= PLAYER_SIZE;
    p = (u8 *)gUnk_03003CE0 + offset;
    *(u32 *)(p + PLAYER_FIELD(0x30)) &= ~1;
#endif
    sub_0800D108();
}

extern u8 *gStateD454 asm("gUnk_03005CF4");
/* [AskSequentialDestinationUnlocks] Locks player/input and prepares actor, asks1404FB..140503 sequentially;
 * each nonzero response sets current-mode availability bits1..9 respectively and may play sound0x32, while the
 * first zero stops later choices. Calls5C7B8(0), restores actor and unlocks on all handled exits; no
 * cancellation branch in choices. */
void sub_0803D454(s32 arg0) {
 register s32 offset asm("r2");
 u8 *p;
 u32 dialog;
 u8 *state;
 u8 *state2;
 u32 mask2;
 register u32 mask1 asm("r1");
 register u32 bit asm("r4");
 u32 flags;


#ifdef REGION_JP
 ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
 offset=sub_080020F4(); offset*=PLAYER_SIZE;
 p=(u8 *)gUnk_03003CE0+offset;
 *(u32 *)(p+PLAYER_FIELD(0x30))|=1;
#endif
 sub_0800D0F4(); sub_0802949C(arg0,0);
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x1404FB);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 bit=2;
 if(sub_0800CE30()!=0) *(u32 *)(gStateD454+0x80)|=bit; else *(u32 *)(gStateD454+0x78)|=bit;
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x1404FC);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 if(sub_0800CE30()!=0) {state=gStateD454; state+=0x80; mask2=0x4; *(u32 *)state|=mask2;} else {state2=gStateD454; mask1=0x4; *(u32 *)(state2+0x78)|=mask1;}
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x1404FD);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 if(sub_0800CE30()!=0) {state=gStateD454; state+=0x80; mask2=0x8; *(u32 *)state|=mask2;} else {state2=gStateD454; mask1=0x8; *(u32 *)(state2+0x78)|=mask1;}
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x1404FE);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 if(sub_0800CE30()!=0) {state=gStateD454; state+=0x80; mask2=0x10; *(u32 *)state|=mask2;} else {state2=gStateD454; mask1=0x10; *(u32 *)(state2+0x78)|=mask1;}
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x1404FF);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 flags=gUnk_030027D0; bit=0x20;
 if(!(flags&bit)) sub_08006D08(0x32);
 if(sub_0800CE30()!=0) *(u32 *)(gStateD454+0x80)|=bit; else *(u32 *)(gStateD454+0x78)|=bit;
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x140500);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 if(sub_0800CE30()!=0) {state=gStateD454; state+=0x80; mask2=0x40; *(u32 *)state|=mask2;} else {state2=gStateD454; mask1=0x40; *(u32 *)(state2+0x78)|=mask1;}
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x140501);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 if(sub_0800CE30()!=0) {state=gStateD454; state+=0x80; mask2=0x80; *(u32 *)state|=mask2;} else {state2=gStateD454; mask1=0x80; *(u32 *)(state2+0x78)|=mask1;}
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x140502);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 if(sub_0800CE30()!=0) {state=gStateD454; state+=0x80; mask2=0x100; *(u32 *)state|=mask2;} else {state2=gStateD454; mask1=0x100; *(u32 *)(state2+0x78)|=mask1;}
 while(sub_0805F184()!=0) sub_080003F0();
 dialog=sub_0805DF38(1,15,2,0,-2,0x140503);
 while(sub_0805EEFC((void *)dialog)==0) sub_080003F0();
 if(sub_0805EF14((u8 *)dialog)==0) goto end;
 if(!(gUnk_030027D0&0x20)) sub_08006D08(0x32);
 if(sub_0800CE30()!=0) {state=gStateD454; state+=0x80; mask2=0x200; *(u32 *)state|=mask2;} else {state2=gStateD454; mask1=0x200; *(u32 *)(state2+0x78)|=mask1;}
end:
 sub_0805C7B8(0);
 sub_08029788(arg0);
#ifdef REGION_JP
 ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
 offset=sub_080020F4(); offset*=PLAYER_SIZE;
 p=(u8 *)gUnk_03003CE0+offset;
 *(u32 *)(p+PLAYER_FIELD(0x30))&=~1;
#endif
 sub_0800D108();
}
struct CmdD99C {u16 one,kind; u8 data[12];};
struct PlayerD99C {u8 pad[PLAYER_FIELD(0x20)];u16 value;};
struct TaskD99C {u32 f0,f4,f8,fC;void *f10;u32 f14,f18,f1C;u8 *f20;u32 f24;};
extern u8 *gStateD99C asm("gUnk_03005CF4");
extern s32 sub_0801AB24(void);
extern void sub_0801AB50(s32);
extern void sub_0801AB90(s32);
extern void sub_080290E4(s32,s32);
extern void sub_08029174(s32,s32);
extern void sub_080576A8(void);
extern void sub_08059250(void);
static inline u8 *findD99C(u32 arg) {
 register u32 key JP_NOASM("r5")=arg;
 u32 off;
 u8 *p;
 u32 i;
 off=0x7A4; p=gStateD99C+off;
 for(i=0;i<15;i++,p+=0x70) if(*(u32 *)p==JP_ALT(key, arg)) return p;
 sub_080003F0(); return 0;
}
/* [StageVariantActorDialogueScene] Locks input, creates resource0x6000D with callback, positions local actor
 * by player index, clears flagbit1 and enqueues flags, restores screen. Shows cancellable0x1401E1 twice around
 * timed player poses; attempts30-slot task sub_0805A9F4(0x1E00043) with retry stack allocation. Performs more
 * poses/moves, shows0x1401E2, builds zero-payload(kind1,value6) record and retries sub_08067B9C
 * at(0x3B00,0x7D00) until accepted. Unlocks and resets player halfword+0x11E; no timeout and full task pool
 * skips effect. */
void sub_0803D99C(void) {
    struct CmdD99C cmd;
    register s32 offset asm("r2");
    u8 *var_r0;
    u32 callback;
    register struct TaskD99C *start asm("r0");
    u32 taskArg;
    u8 *var_r2_2;
    s32 temp_r0;
    s32 temp_r0_2;
    register s32 temp_r5 JP_NOASM("r5");
    u32 var_r4;
    u16 var_r5;
    u16 var_r5_10;
    u16 var_r5_11;
    u16 var_r5_12;
    u16 var_r5_13;
    u16 var_r5_2;
    u16 var_r5_3;
    u16 var_r5_4;
    u16 var_r5_5;
    u16 var_r5_7;
    u16 var_r5_8;
    u16 var_r5_9;
    u32 temp_r4;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 var_r1_3;
    u16 one,kind;
    u32 var_r4_2;
    struct TaskD99C *var_r5_6;
    u8 *temp_r0_3;
    u8 *temp_r2;
    u8 *temp_r2_2;
    u8 *temp_r2_3;


#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    offset=sub_080020F4(); offset*=PLAYER_SIZE; temp_r2=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2+PLAYER_FIELD(0x30)) | 1);
#endif
    sub_0800D0F4();
    temp_r5 = sub_080289C0(0x6000D, 0x101, 0x4E);
    var_r2_2=findD99C(temp_r5);
    if (var_r2_2 != NULL) {
        *(u16 *)(var_r2_2+0x18) = 8;
        *(u16 *)(var_r2_2+0x1A) = 4;
        *(u32 *)(var_r2_2+0x3C) = (s32) (*(u32 *)(var_r2_2+0x3C) | 0x10);
    }
    callback=(u32)sub_08059250;
    var_r0=findD99C(temp_r5);
    if (var_r0 != NULL) {
        *(u32 *)(var_r0+0x44) = callback;
    }
    temp_r0 = sub_080020F4();
    switch (temp_r0) {
    case 0:
        var_r4 = 0x12C;
        break;
    case 1:
        var_r4 = 0x121;
        break;
    case 2:
        var_r4 = 0x137;
        break;
    case 3:
        var_r4 = 0x116;
        break;
    }
    sub_08028AAC(0, (u16)var_r4, 0x52, 0);
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~2;
#else
    offset=sub_080020F4(); offset*=PLAYER_SIZE; temp_r2_2=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2_2+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2_2+PLAYER_FIELD(0x30)) & ~2);
#endif
    sub_08067D74();
    sub_080290E4(0, 0);
    sub_08029174(0, 0x25);
    var_r5 = 2;

    while(var_r5!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5--;}
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {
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
        while(sub_0801AAE0() == 0) sub_080003F0();
    }
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r5_2 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x1401E1U);
    while(sub_0805EEFC((void *) temp_r5_2)==0) { if(sub_0800CDF8()!=0) {sub_0805EFBC();break;} sub_080003F0();}
    sub_08029174(0, 0x26);
    var_r5_2 = 8;
    while(var_r5_2!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_2--;}
    sub_08029174(0, 0x22);
    var_r5_3 = 8;
    while(var_r5_3!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_3--;}
    sub_08029174(0, 0x23);
    var_r5_4 = 8;
    while(var_r5_4!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_4--;}
    sub_08029174(0, 0x24);
    var_r5_5 = 0x50;
    while(var_r5_5!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_5--;}
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r5_3 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x1401E1U);
    while(sub_0805EEFC((void *) temp_r5_3)==0) { if(sub_0800CDF8()!=0) {sub_0805EFBC();break;} sub_080003F0();}
    callback=(u32)sub_0805A9F4;
    var_r5_6 = (struct TaskD99C *)(gStateD99C + 0xE34);
    var_r4_2=0; goto taskCheck;
taskNext: var_r4_2++; var_r5_6++;
taskCheck:
    if(var_r4_2<=29) {
        if(sub_08000470((u32)var_r5_6)!=0) goto taskNext;
        while((var_r5_6->f20=(u8 *)sub_08001494(0x400))==0) sub_080003F0();
        temp_r0_3=var_r5_6->f20;
        var_r5_6->f8=0x3C;
        var_r5_6->fC=callback;
        var_r5_6->f10=temp_r0_3+0x3FC;
        var_r5_6->f24=0;
        start=var_r5_6; taskArg=0x1E00043;
        sub_08000274(start,taskArg);
    }
    sub_08029174(0, 0x26);
    var_r5_7 = 7;
    while(var_r5_7!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_7--;}
    sub_08029174(0, 0x23);
    var_r5_8 = 7;
    while(var_r5_8!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_8--;}
    sub_08029174(0, 0x26);
    var_r5_9 = 7;
    while(var_r5_9!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_9--;}
    sub_08029174(0, 0x23);
    var_r5_10 = 7;
    while(var_r5_10!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_10--;}
    sub_08029174(0, 0x26);
    var_r5_11 = 7;
    while(var_r5_11!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_11--;}
    sub_08029174(0, 0x23);
    var_r5_12 = 0x28;
    while(var_r5_12!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_12--;}
    sub_08029174(0, 0);
    sub_080290E4(0, 1);
    sub_08028AAC(0, (u16)var_r4, 0x4C, 0);
    var_r5_13 = 3;
    while(var_r5_13!=0) {sub_080003F0(); if(sub_080021A8()!=0) break; var_r5_13--;}
    sub_08028AAC(0, (u16)var_r4, 0x4E, 0);
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x1401E2U);
    while(sub_0805EEFC((void *) temp_r4)==0) { if(sub_0800CDF8()!=0) {sub_0805EFBC();break;} sub_080003F0();}
    one=1; kind=6; cmd.one=one;cmd.kind=kind;
    var_r1_3 = 0;
    do {
        cmd.data[var_r1_3] = 0;
        var_r1_3 += 1;
    } while (var_r1_3 <= 0xBU);
    while(sub_08067B9C(0x3B00U, 0x7D00U, &cmd) == 0) sub_080003F0();
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
    offset=sub_080020F4(); offset*=PLAYER_SIZE; temp_r2_3=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2_3+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2_3+PLAYER_FIELD(0x30)) & ~1);
#endif
    sub_0800D108();
    ((struct PlayerD99C *)((u8 *)gUnk_03003CE0+PLAYER_SIZE*sub_080020F4()))->value=0;
}

struct PlayerDE84 {u8 pad[PLAYER_FIELD(0x20)];u16 value;};
struct TaskDE84 {u32 f0,f4,f8,fC;void *f10;u32 f14,f18,f1C;u8 *f20;u32 f24;};
extern u8 *gStateDE84 asm("gUnk_03005CF4");
extern void sub_08019EB8(u16,s32);
extern void sub_0801AA34(s32);
extern void sub_0801AA8C(s32);
extern s32 sub_08021FE0(void *,s32 *,s32 *,s32 *);
extern void sub_0802926C(s32,s32);
extern void sub_0802939C(s32,s32);
extern void sub_0802A228(s32,s32);
extern void sub_08059890(void);
extern void sub_0803E510(s32);
extern void musicDE84(u32) asm("sub_08006CD0");
extern u32 dialogDE84(u32,u32,u32,u32,s32,u32) asm("sub_0805DF38");
static inline u8 *findDE84(u32 key) {
 u8 *p=gStateDE84+0x7A4;u32 i;
 for(i=0;i<15;i++,p+=0x70) if(*(u32 *)p==key) return p;
 sub_080003F0();return 0;
}
static inline u8 *findSetDE84(u32 arg) {
    u32 key=arg;
    u8 *p=gStateDE84+0x7A4;
    u32 i;
    for(i=0;i<15;i++,p+=0x70) if(*(u32 *)p==key) return p;
    sub_080003F0(); return 0;
}
static inline void setDE84(u32 arg) {
    u32 value;
#if defined(REGION_USA) || defined(REGION_JP)
    register u32 key asm("r1")=arg;
#else
    register u32 key asm("r2")=arg;
#endif
    u8 *p;
    u32 idx;
    value=3;
    if(arg>0x100000) {p=findSetDE84(key);if(p) *(u16 *)(p+0x42)=value;}
    else if(arg!=0) {
        u8 **address;
        u8 *entry;
        u32 off;
        idx=arg-1;
        if(idx<5) {address=(u8 **)&gUnk_030056F4;off=idx*ENEMY_SIZE;entry=*address;entry+=off;sub_08019EB8(*(u16 *)(entry+2),3);}
    }
    else 
#ifdef REGION_JP
JP_SET_LOCAL_PLAYER_U16(gUnk_03003CE0, PLAYER_FIELD(0x11E), value)
#else
{register u32 off asm("r0");off=sub_080020F4()*PLAYER_SIZE;p=(u8 *)gUnk_03003CE0+off;*(u16 *)(p+PLAYER_FIELD(0x11E))=value;}
#endif

}
/* [RunBokenAreaEntryEvent] Sets local player flags bit 0 (input suppression) and BeginLocalPlayerEventLock.
 * Spawns actor A with SpawnSceneObjectAndWaitForStartupStateChange(0xF, 0x42, 0xC0), sets its extents 8x4 and
 * record flag 0x10, loops its animation 0x14 and faces it in direction 7. Moves selector 1 to (0x270F, 0x270F)
 * at once and places selector 0 by local ID (0: 0x10A,0xC0; 1: 0x11A,0xB0; 2: 0x11A,0xD0; 3: 0x12A,0xC0).
 * RequestScreenBrightnessFadeIn(0x1E), then waits for IsScreenTransitionIdle. Shows narration 0x1404E4 when
 * LinkCountConnectedPlayers is 1, otherwise 0x1404E5 (timing 45). Selector 0 animates (8), faces 2, moves by
 * (-0xA6, 0) over 0x96 with MoveSceneEntityByOffset and returns to animation 0. */
void sub_0803DE84(void) {
    register s32 offset asm("r2");
    s32 sp14;
    s32 sp10;
    struct {s32 x,y;} pos;
    u32 callback;
    u32 taskCallback;
    u8 *var_r1_5;
    u8 *var_r2_2;
    s32 temp_r0;
    s32 temp_r7;
    u16 var_r4;
    u16 var_r4_3;
    u32 temp_r0_2;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    register u32 var_r0 asm("r0");
    struct TaskDE84 *var_r4_2;
    u32 var_r5;
    u32 var_r5_2;
    u8 *var_r0_4;
    u8 *temp_r0_3;
    u8 *temp_r2;
    u8 *temp_r2_3;
    u8 *temp_r2_4;
    u8 *temp_r2_5;
    u8 *temp_r2_6;
    u8 *temp_r2_7;
    u8 *temp_r4_4;
    u32 loopOne;
    u32 loopZero;
    register volatile u32 *flagsAddress asm("r5");
    u32 musicValue;

#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2+PLAYER_FIELD(0x30)) | 1);
#endif
    sub_0800D0F4();
    temp_r7 = sub_080289C0(0xF, 0x42, 0xC0);
    var_r2_2=findDE84(temp_r7);
    if (var_r2_2 != NULL) {
        *(u16 *)(var_r2_2+0x18) = 8;
        *(u16 *)(var_r2_2+0x1A) = 4;
        *(u32 *)(var_r2_2+0x3C) = (s32) (*(u32 *)(var_r2_2+0x3C) | 0x10);
    }
    sub_0802939C(temp_r7, 0x14);
    sub_080290E4(temp_r7, 7);
    sub_08028AAC(1, 0x270F, 0x270F, 0);
    temp_r0 = sub_080020F4();
    switch(temp_r0) {
    case 0: sub_08028AAC(0,0x10A,0xC0,0);break;
    case 1: sub_08028AAC(0,0x11A,0xB0,0);break;
    case 2: sub_08028AAC(0,0x11A,0xD0,0);break;
    case 3: sub_08028AAC(0,0x12A,0xC0,0);break;
    }
    sub_0801AA34(0x1E);
    while(sub_0801AAE0() == 0) sub_080003F0();
    temp_r0_2 = sub_08002164();
    if (temp_r0_2 == 1) {
        while(sub_0805F184() != 0) sub_080003F0();
        while(sub_0805EF90() != 0) sub_080003F0();
        var_r0 = dialogDE84(1U, 0xFU, 2U, 0U, 0x2D, 0x1404E4U);
    } else {
        while(sub_0805F184() != 0) sub_080003F0();
        while(sub_0805EF90() != 0) sub_080003F0();
        var_r0 = sub_0805DF38(1U, 0xFU, 2U, 0U, 0x2D, 0x1404E5U);
    }
    temp_r4=var_r0;
    while(sub_0805EEFC((u8 *) temp_r4) == 0) sub_080003F0();
    sub_0802939C(0, 8);
    sub_080290E4(0, 2);
    sub_08028D98(0, -0xA6, 0, 0x96);
    sub_0802939C(0, 0);
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4 = sub_0805DF38(1U, 0xFU, 2U, 0U, 0x2D, 0x1404E6U);
    while(sub_0805EEFC((u8 *) temp_r4) == 0) sub_080003F0();
    sub_08028AAC(1, 0xB5, 0xA8, 0);
    sub_0802926C(1, 0x18);
    sub_0802939C(1, 0);
    sub_080290E4(temp_r7, 5);
    setDE84(temp_r7);
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4_2 = sub_0805DF38(1U, 0xFU, 2U, 0U, 0x2D, 0x1404E7U);
    while(sub_0805EEFC((u8 *) temp_r4_2) == 0) sub_080003F0();
    musicValue=0xA5;gUnk_03005CF8=musicValue;
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006CB4(0xA5U);
    }
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2_3=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2_3+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2_3+PLAYER_FIELD(0x30)) & ~1);
#endif
    sub_0800D108();
    ((struct PlayerDE84 *)((u8 *)gUnk_03003CE0+PLAYER_SIZE*sub_080020F4()))->value = 0;
    {
    u8 *var_r2_4;
    u32 var_r3_2;
    u32 loopMask;
    register u32 stride asm("r0");
    var_r2_4 = gUnk_030056F4;
    var_r3_2=0;flagsAddress=(volatile u32 *)&gUnk_030056FC;loopOne=1;loopZero=0;
    do {
        loopMask=loopOne<<var_r3_2;
        if ((*flagsAddress & loopMask) && (*(u16 *)(var_r2_4+0xC) == 0xC)) {
            *(u16 *)(var_r2_4+0xC) = loopZero;
        }
        var_r3_2 += 1;
        stride=ENEMY_SIZE;var_r2_4+=stride;
    } while (var_r3_2 <= 4U);
    }
    sub_08019F04();
    do {
        var_r4 = 1;
        while(var_r4!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4--;}
        if (!(((u16) *(u16 *)(gStateDE84+4) >> 4) & 1)) {
            var_r5 = sub_08019C3C();
        } else {
            var_r5 = 1;
        }
    } while (var_r5 != 0);
    musicDE84(gUnk_03005CF8);
    gUnk_03005CF8 = (s32) var_r5;
    sub_08015D74();
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2_4=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2_4+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2_4+PLAYER_FIELD(0x30)) | 1);
#endif
    sub_0800D0F4();
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4_3 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x1404E8U);
    while(sub_0805EEFC((u8 *) temp_r4_3)==0) {if(sub_0800CDF8()!=0) {sub_0805EFBC();break;}sub_080003F0();}
    {
    register u8 *var_r0_3 asm("r0");
    callback=(u32)sub_0803E510;
    var_r0_3=findDE84(temp_r7);
    if (var_r0_3 != NULL) {
        *(u32 *)(var_r0_3+0x44) = callback;
    }
    }
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2_5=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2_5+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2_5+PLAYER_FIELD(0x30)) & ~1);
#endif
    sub_0800D108();
    sp10 = 0;
    pos.x = 0x7E00;
    pos.y = 0x8600;
    sp14 = 0x100040;
    temp_r4_4 = (u8 *)gUnk_03003CE0+PLAYER_SIZE*sub_080020F4();
    while(sub_08021FE0(temp_r4_4 + PLAYER_FIELD(0x8C), &pos.x, &sp10, &sp14) == 0) sub_080003F0();
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2_6=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2_6+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2_6+PLAYER_FIELD(0x30)) | 1);
#endif
    sub_0800D0F4();
    taskCallback=(u32)sub_08059890;
    var_r4_2 = (struct TaskDE84 *)(gStateDE84 + 0xE34);
    var_r5_2=0;goto taskCheck;
taskNext: var_r5_2++;var_r4_2++;
taskCheck:
    if(var_r5_2<=29) {
        if(sub_08000470((u32)var_r4_2)!=0) goto taskNext;
        while((var_r4_2->f20=(u8 *)sub_08001494(0x400))==0) sub_080003F0();
        temp_r0_3=var_r4_2->f20;
        var_r4_2->f8=0x3C;
        var_r4_2->fC=taskCallback;
        var_r4_2->f10=temp_r0_3+0x3FC;
        var_r4_2->f24=0;
        sub_08000274(var_r4_2,0);
    }
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    sub_0805DF38(1U, 0xFU, 2U, 0U, 0x2D, 0x1404EAU);
    sub_0802939C(0, 8);
    sub_080290E4(0, 4);
    sub_08028AAC(0, 0x79, 0x6D, 0xFA);
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006D08(0x65U);
    }
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 2;
#else
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2_7=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2_7+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2_7+PLAYER_FIELD(0x30)) | 2);
#endif
    sub_08067D74();
    sub_08068070((u32) sub_0803E5D8, 0U);
    do {
        var_r4_3 = 1;
        while(var_r4_3!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4_3--;}
        if (sub_0800CE30() != 0) {
            var_r0_4 = gStateDE84 + 0x1C1;
        } else {
            var_r0_4 = gStateDE84 + 0x1B5;
        }
    } while (*var_r0_4 != temp_r0_2);
    sub_0801AA8C(0x1E);
    while(sub_0801AAE0() == 0) sub_080003F0();
    sub_08015D98();
    var_r1_5=findDE84(temp_r7);
    if (var_r1_5 != NULL) {
        *(u16 *)(var_r1_5+0x36) = 4;
    }
    sub_0802A228(0xC, 1);
    ((struct PlayerDE84 *)((u8 *)gUnk_03003CE0+PLAYER_SIZE*sub_080020F4()))->value = 0;
}

struct E510Player { u8 pad[PLAYER_FIELD(0x20)]; u16 value; };
extern void sub_08029174(s32, s32);
/* [RunActorMessage1257] Sets local-player flag0/event lock, requests player animation0 and actor facing toward
 * selector0. */
void sub_0803E510(s32 arg0) {
    register s32 offset asm("r2");
    u8 *p;
    u32 dialog;
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    offset = sub_080020F4();
    offset *= PLAYER_SIZE;
    p = (u8 *)gUnk_03003CE0 + offset;
    *(u32 *)(p + PLAYER_FIELD(0x30)) |= 1;
#endif
    sub_0800D0F4();
    sub_08029174(0, 0);
    sub_0802949C(arg0, 0);
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    dialog = sub_0805DF38(1, 15, 2, 0, -1, 0x1404E9);
    while (sub_0805EEFC((void *)dialog) == 0) {
        if (sub_0800CDF8() != 0) {
            sub_0805EFBC();
            break;
        }
        sub_080003F0();
    }
    sub_08029788(arg0);
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
    offset = sub_080020F4();
    offset *= PLAYER_SIZE;
    p = (u8 *)gUnk_03003CE0 + offset;
    *(u32 *)(p + PLAYER_FIELD(0x30)) &= ~1;
#endif
    sub_0800D108();
    ((struct E510Player *)((u8 *)gUnk_03003CE0 + sub_080020F4() * PLAYER_SIZE))->value = 0;
}


/* [IncrementSceneBarrierArrivalCount] Reads advanced+0x1C1 or normal+0x1B5, increments into u8, then queries
 * mode again to store. */
void sub_0803E5D8(void)
{
    u8 next;
    if (sub_0800CE30() != 0)
        next = *((u8 *) gUnk_03005CF4 + 0x1C1) + 1;
    else
        next = *((u8 *) gUnk_03005CF4 + 0x1B5) + 1;
    if (sub_0800CE30() != 0)
        *((u8 *) gUnk_03005CF4 + 0x1C1) = next;
    else
        *((u8 *) gUnk_03005CF4 + 0x1B5) = next;
}
struct TaskE638 {u32 f0,f4,f8,fC;void *f10;u32 f14,f18,f1C;u8 *f20;u32 f24;};
extern u8 *gStateE638 asm("gUnk_03005CF4");
struct TileE638 {u8 pad[0x80];s16 x,y;};
extern struct TileE638 tileE638 asm("gUnk_03003170");
extern u8 *gConfigE638 asm("gUnk_030034E0");
extern s32 sub_0801A664(s32,s32);
extern void callbackE638A(void) asm("sub_0803F210");
extern void callbackE638B(void) asm("sub_0803F348");
extern void callbackE638C(void) asm("sub_0803F454");
extern void cameraE638(s32,s32) asm("sub_0800BB80");
extern void musicE638(u32) asm("sub_08006CD0");
static inline u8 *findE638(u32 input) {register u32 key asm(JP_ALT("r9", "sl"))=input;u8 *p=gStateE638+0x7A4;u32 i;for(i=0;i<15;i++,p+=0x70) if(*(u32 *)p==key) return p;sub_080003F0();return 0;}
static inline u8 testE638(u32 value,u32 mask) {u32 result=value&mask;if(result)result=1;return result;}
/* [StageDialogue1147Through1152] Clears config halfword+0x68 and calls sub_0805AD78(0), locks player/input,
 * creates resources0x20/0x37/0x40031, positions player by multiplayer index and pans camera. Runs
 * dialogs0x14047B..480 with actor movements and songs, sets scene word+0x38 bit0, schedules local-player0
 * callbacks and scene-bit-selected background sequence, waits task disappearance then bit1. Task scans30 skip
 * full pool and retry stacks; selected task pointer is unspecified if pool exhausted before wait. Finishes
 * fade, marks actor slot state4, clears scene bit0, waits60 and changes scene to(12,2). Input lock is not
 * locally cleared before scene transition. */
void sub_0803E638(void) {
    s32 out[4];
    u8 *setPointerE638;
    u8 *setResultE638;
#if defined(REGION_USA) || defined(REGION_JP)
    register u32 setKeyE638 asm("r1");
#else
    register u32 setKeyE638 asm("r2");
#endif
    u32 setValueE638;
    u32 setIndexE638;

    u8 *sp18;
    s32 sp1C;
    s32 sp20;
    u32 var_r6;
    u32 cbFirst,cbSecond,cbThird;
    register s32 offset asm("r2");
    u8 *playerBase;
    u32 playerOffset;
    u32 initZero;
    union {s32 whole;struct {u16 low;s16 high;} half;} zero,target;
    s16 *var_r0_3;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_r7_2;
    u8 *var_r1_5;
    register s32 temp_r0 asm(JP_ALT("r9", "sl"));
    JP_ALT(,register) s32 temp_r0_2 JP_ALT(,asm("r8"));
    s32 temp_r0_3;
    s32 phase2target;
    s32 var_r0;
    s32 var_r1_2;
    s32 var_r4_3;
    s32 var_r4_5;
    u16 var_r4;
    u16 var_r4_12;
    u16 var_r4_13;
    u16 var_r4_14;
    u16 var_r4_2;
    u16 var_r4_6;
    u16 var_r4_7;
    u16 var_r4_8;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    register u32 stateMask asm("r1");
    u8 *stateBase;
    u32 stateBits;
    u32 musicValue;
    register u32 taskOff asm("r3");
    register u32 lastOff asm("r2");
    register u32 poolOff asm("r2");
    u8 *poolBase;
    register u32 taskAddr asm("r0");
    register u32 playerTest asm("r1");
    u32 bitTwo;
    register u32 boolMask asm("r0");
    u32 boolFlags;
    u8 *stateSecond;
    struct TaskE638 *var_r4_10;
    struct TaskE638 *var_r4_11;
    struct TaskE638 *var_r4_4;
    struct TaskE638 *var_r4_9;
    u32 var_r5;
    u32 var_r5_2;
    u32 var_r5_3;
    u32 var_r5_4;
    u32 var_r5_5;
    u8 *temp_r0_4;
    u8 *temp_r0_5;
    u8 *temp_r0_6;
    u8 *temp_r2;
    u8 *var_r1_3;

    initZero=0;*(u16 *)(gConfigE638+PLAYER_FIELD(0x68))=initZero;
    sub_0805AD78(0);
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2=(u8 *)gUnk_03003CE0+offset;
    *(u32 *)(temp_r2+PLAYER_FIELD(0x30)) = (s32) (*(u32 *)(temp_r2+PLAYER_FIELD(0x30)) | 1);
#endif
    sub_0800D0F4();
    sub_0800CF90();
    var_r4 = 1;
    while(var_r4!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4--;}
    sub_0801A664(0, 2);
    var_r4_2 = 1;
    while(var_r4_2!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4_2--;}
    sub_0802939C(sub_080289C0(0x20, 0x78, 0x141), 1);
    temp_r0 = sub_080289C0(0x37, 0x9F, 0x183);
    sub_0802939C(temp_r0, 0xA);
    sp20 = sub_080289C0(0x40031, 0x78, 0x18D);
    temp_r0_2 = sub_080020F4();
    if (temp_r0_2 == 0) {
        if (sub_0801DE60() == 2) {
            sub_08068070((u32) (u32)callbackE638C, 9U);
        } else {
            sub_08068070((u32) (u32)callbackE638C, 0xAU);
        }
    }
    switch(temp_r0_2) {
    case 0:sub_08028AAC(0,0,0x183,0);sub_080290E4(0,6);break;
    case 1:sub_08028AAC(0,0x19,0x153,0);sub_080290E4(0,6);break;
    case 2:sub_08028AAC(0,0x24,0x14A,0);sub_080290E4(0,6);break;
    case 3:sub_08028AAC(0,0x2F,0x141,0);sub_080290E4(0,6);break;
    }
#ifdef REGION_JP
    { u32 jpOff=sub_080020F4(); u8 *jpBase=(u8 *)gUnk_03003CE0; jpOff*=PLAYER_SIZE; jpBase+=PLAYER_FIELD(0x90); playerOffset=jpOff+(u32)jpBase; }
#else
    playerOffset=sub_080020F4();playerBase=(u8 *)gUnk_03003CE0;offset=PLAYER_SIZE;playerOffset*=offset;playerBase+=PLAYER_FIELD(0x90);playerOffset+=(u32)playerBase;
#endif
    temp_r0_3=(*(s32 *)playerOffset>>8)-0x93;
    sp1C = temp_r0_3;
    temp_r0_3=-temp_r0_3;
    temp_r7 = tileE638.x;
    temp_r6 = tileE638.y;
    var_r4_3 = 0;zero.whole=0;target.whole=temp_r0_3<<16;
    do {
        sub_080659F4(&out[0], (s32) temp_r7, zero.half.high, var_r4_3);
        sub_080659F4(&out[1], (s32) temp_r6, target.half.high, var_r4_3);
        cameraE638((s16)out[0],(s16)out[1]);
        sub_080003F0();
        var_r4_3 += 0x400;
    } while (var_r4_3 <= 0x400);
    sub_0801AA34(0x1E);
    while(sub_0801AAE0() == 0) sub_080003F0();
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006D08(0x36U);
    }
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    sub_0805DF38(1,15,2,0,45,0x14047B);
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006D08(0x37U);
    }
    playerTest=temp_r0_2;asm("" : "+r"(playerTest));
    if (playerTest == 0) {
cbFirst=(u32)callbackE638C;
poolBase=gStateE638;if(cbFirst)poolOff=0xE34;else poolOff=0xE34;var_r4_4=(struct TaskE638 *)(poolBase+poolOff);
var_r5=0;goto taskCheck0;
taskNext0: var_r5++;var_r4_4++;
taskCheck0:
if(var_r5<=29) {
 if(sub_08000470((u32)var_r4_4)!=0) goto taskNext0;
 while((temp_r0_4=(u8 *)sub_08001494(0x400),var_r4_4->f20=temp_r0_4,temp_r0_4)==0) sub_080003F0();
 var_r4_4->f8=0x3C;var_r4_4->fC=cbFirst;if(cbFirst)taskOff=0x3FC;else taskOff=0x3FC;taskAddr=(u32)temp_r0_4+taskOff;var_r4_4->f10=(void *)taskAddr;var_r4_4->f24=0;
 sub_08000274(var_r4_4,0);
}
    }
    playerTest=sp1C;phase2target=0xF0-playerTest;
    temp_r7_2 = tileE638.x;
    temp_r6_2 = tileE638.y;
    var_r4_5 = 0;zero.whole=0;target.whole=phase2target<<16;
    do {
        sub_080659F4(&out[2], (s32) temp_r7_2, zero.half.high, var_r4_5);
        sub_080659F4(&out[3], (s32) temp_r6_2, target.half.high, var_r4_5);
        cameraE638((s16)out[2],(s16)out[3]);
        sub_080003F0();
        var_r4_5 += 2;
    } while (var_r4_5 <= 0x400);
    stateBase=gStateE638;stateMask=1;stateBits=*(u32 *)(stateBase+0x38);*(u32 *)(stateBase+0x38)=stateBits|stateMask;
    sub_08006D5C(0x37);
    var_r4_6 = 0x14;
    while(var_r4_6!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4_6--;}
    sub_080290E4(sp20, 3);
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4 = sub_0805DF38(1,15,2,0,45,0x14047C);
    while(sub_0805EEFC((u8 *) temp_r4) == 0) sub_080003F0();
    var_r4_7 = 0x1E;
    while(var_r4_7!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4_7--;}
    sub_080290E4(sp20, 4);
    var_r4_8 = 0x1E;
    while(var_r4_8!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4_8--;}
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4_2 = sub_0805DF38(1,15,2,0,45,0x14047D);
    while(sub_0805EEFC((u8 *) temp_r4_2) == 0) sub_080003F0();
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006D08(0x36U);
    }
    musicValue=0x187;gUnk_03005CF8=musicValue;
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006CB4(0x187U);
    }
    sub_08028D98(sp20, 0, 0x32, 0x1E);
    if (temp_r0_2 == 0) {
        if (sub_0801DE60() == 2) {
cbSecond=(u32)callbackE638C;
var_r4_9=(struct TaskE638 *)(gStateE638+0xE34);
var_r5_2=0;goto taskCheck1;
taskNext1: var_r5_2++;var_r4_9++;
taskCheck1:
if(var_r5_2<=29) {
 if(sub_08000470((u32)var_r4_9)!=0) goto taskNext1;
 while((var_r4_9->f20=(u8 *)sub_08001494(0x400))==0) sub_080003F0();
 temp_r0_5=var_r4_9->f20;
 var_r4_9->f8=0x3C;var_r4_9->fC=cbSecond;var_r4_9->f10=temp_r0_5+0x3FC;var_r4_9->f24=0;
 sub_08000274(var_r4_9,8);
}
        } else {
cbThird=(u32)callbackE638C;
var_r4_10=(struct TaskE638 *)(gStateE638+0xE34);
var_r5_3=0;goto taskCheck2;
taskNext2: var_r5_3++;var_r4_10++;
taskCheck2:
if(var_r5_3<=29) {
 if(sub_08000470((u32)var_r4_10)!=0) goto taskNext2;
 while((var_r4_10->f20=(u8 *)sub_08001494(0x400))==0) sub_080003F0();
 temp_r0_6=var_r4_10->f20;
 var_r4_10->f8=0x3C;var_r4_10->fC=cbThird;var_r4_10->f10=temp_r0_6+0x3FC;var_r4_10->f24=0;
 sub_08000274(var_r4_10,1);
}
        }
    }
    stateBase=gStateE638;boolMask=4;boolFlags=*(u32 *)(stateBase+0x38);boolFlags&=boolMask;var_r1_2=testE638(boolFlags,~0U);
    if (var_r1_2 != 0) {
        var_r6 = (u32)callbackE638A;
        if(var_r6)taskOff=0xE34;else taskOff=0xE34;var_r4_11=(struct TaskE638 *)(stateBase+taskOff);
        var_r5_4=0;goto taskCheck3;
taskNext3: var_r5_4++;var_r4_11++;
taskCheck3:
 if(var_r5_4<=29) {
 if(sub_08000470((u32)var_r4_11)!=0) goto taskNext3;
 while((var_r1_3=(u8 *)sub_08001494(0x400),var_r4_11->f20=var_r1_3,var_r1_3)==0) sub_080003F0();goto block_115;
setFoundE638:setResultE638=setPointerE638;goto setReadyE638;
 }
    } else {
        var_r6 = (u32)callbackE638B;
        if(var_r6)taskOff=0xE34;else taskOff=0xE34;var_r4_11=(struct TaskE638 *)(stateBase+taskOff);
        var_r5_5=0;goto taskCheck4;
taskNext4: var_r5_5++;var_r4_11++;
taskCheck4:
 if(var_r5_5<=29) {
 if(sub_08000470((u32)var_r4_11)!=0) goto taskNext4;
 while((var_r1_3=(u8 *)sub_08001494(0x400),var_r4_11->f20=var_r1_3,var_r1_3)==0) sub_080003F0();
block_115:
 var_r4_11->f8=0x3C;var_r4_11->fC=var_r6;taskAddr=(u32)var_r1_3;lastOff=0x3FC;asm("" : "+r"(lastOff));taskAddr+=lastOff;var_r4_11->f10=(void *)taskAddr;var_r4_11->f24=0;
 sub_08000274(var_r4_11,temp_r0);sp18=(u8 *)var_r4_11;
 }
    }
    do {
        var_r4_12 = 1;
        while(var_r4_12!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4_12--;}
    } while (sub_08000470((u32) sp18) != 0);
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4_3 = sub_0805DF38(1,15,2,0,45,0x14047E);
    while(sub_0805EEFC((u8 *) temp_r4_3) == 0) sub_080003F0();
    bitTwo=2;
    do {
        var_r4_13 = 1;
        while(var_r4_13!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4_13--;}
        stateSecond=gStateE638;var_r0=testE638(*(u32 *)(stateSecond+0x38),bitTwo);
    } while(var_r0==0);
    setKeyE638=temp_r0;setValueE638=3;
    if((u32)temp_r0>0x100000) {
        setPointerE638=gStateE638+0x7A4;
        for(setIndexE638=0;setIndexE638<15;setIndexE638++,setPointerE638+=0x70)
            if(*(u32 *)setPointerE638==setKeyE638) goto setFoundE638;
        sub_080003F0();setResultE638=0;
setReadyE638:
        if(setResultE638) *(u16 *)(setResultE638+0x42)=setValueE638;
    } else if(temp_r0!=0) {
        u32 playerIndexE638;
        u8 **addressE638;
        u8 *entryE638;
        u32 offE638;
        playerIndexE638=(u32)temp_r0-1;
        if(playerIndexE638<5) {addressE638=(u8 **)&gUnk_030056F4;offE638=playerIndexE638*ENEMY_SIZE;entryE638=*addressE638;entryE638+=offE638;sub_08019EB8(*(u16 *)(entryE638+2),3);}
    } else {
#ifdef REGION_JP
        JP_SET_LOCAL_PLAYER_U16(gUnk_03003CE0, PLAYER_FIELD(0x11E), setValueE638)
#else
        register u32 offE638 asm("r0");
        offE638=sub_080020F4()*PLAYER_SIZE;
        setResultE638=(u8 *)gUnk_03003CE0+offE638;
        *(u16 *)(setResultE638+PLAYER_FIELD(0x11E))=setValueE638;
#endif
    }
    sub_0802939C(temp_r0, 0x11);
    sub_08028D98(temp_r0, 0x24, 0, 4);
    musicE638(gUnk_03005CF8);
    gUnk_03005CF8 = 0;
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4_4 = sub_0805DF38(1,15,2,0,45,0x14047F);
    while(sub_0805EEFC((u8 *) temp_r4_4) == 0) sub_080003F0();
    sub_0802939C(temp_r0, 0x12);
    sub_08028AAC(temp_r0, 0x82, 0x154, 0x28);
    sub_0802939C(temp_r0, 0xB);
    while(sub_0805F184() != 0) sub_080003F0();
    while(sub_0805EF90() != 0) sub_080003F0();
    temp_r4_5 = sub_0805DF38(1,15,2,0,45,0x140480);
    while(sub_0805EEFC((u8 *) temp_r4_5) == 0) sub_080003F0();
    sub_0801AA8C(0x1E);
    while(sub_0801AAE0() == 0) sub_080003F0();
    var_r1_5=findE638(temp_r0);
    if (var_r1_5 != NULL) {
        *(u16 *)(var_r1_5+0x36) = 4;
    }
    sub_080290E4(0, 4);
    sub_08028AAC(sp20, 0x8C, 0x133, 0);
    sub_080290E4(sp20, 0);
    stateBase=gStateE638;stateMask=~1;stateBits=*(u32 *)(stateBase+0x38);*(u32 *)(stateBase+0x38)=stateBits&stateMask;
    var_r4_14 = 0x3C;
    while(var_r4_14!=0) {sub_080003F0();if(sub_080021A8()!=0) break;var_r4_14--;}
    sub_0802A228(0xC, 2);
}

struct SignedEE88 {u8 pad[0x80];s16 x,y;};
extern void cameraEE88(s32,s32) asm("sub_0800BB80");
/* [RunPairedObjectIntroSequence] Sets player flag1, creates kinds0x20/0x31, moves local player to
 * index-dependent position and pans camera for player1..3. Waits transitions and message0x140481, marks found
 * records field+0x36=4, sets mode-selected bytebit1, calls scene transition2A228(0,0), then restores player
 * flag/input helper. Missing object lookups yield once and skip field writes. */
void sub_0803EE88(void) {
    s32 actor1,actor2; s32 out[6]; union {s32 all;struct {u16 low;s16 high;} half;} tx1,ty1,tx2,ty2,tx3,ty3; s32 step; u32 poolOffset; register s32 offset asm(JP_ALT("r2", "r1")); s32 player;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 *var_r1; s32 key;s32 value; u32 finalFlags;u32 finalOne;
    s32 *var_r1_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_3;
    u32 temp_r4;
    u32 var_r2;
    u32 var_r2_2;
    u8 *var_r2_3;
    struct Player *temp_r2;
    struct Player *temp_r2_2;

    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2=(struct Player *)((u8 *)gUnk_03003CE0+offset);
    temp_r2->flags = (s32) (temp_r2->flags | 1);
    sub_0800D0F4();
    temp_r0 = sub_080289C0(0x20, 0x78, 0x141);
    actor1 = temp_r0;
    sub_0802939C(temp_r0, 1);
    actor2 = sub_080289C0(0x31, 0x8C, 0x13D);
    temp_r0_2 = sub_080020F4();
    player=temp_r0_2;
    if(temp_r0_2==1)goto case1;
    if(temp_r0_2>1)goto upper;
    if(temp_r0_2==0)goto case0;
    goto endSwitch;
upper:
    if(player==2)goto case2;
    if(player==3)goto case3;
    goto endSwitch;
case0:
        sub_08028AAC(0, 0x78, 0x168, 0);
        goto endSwitch;
case1:
        sub_08028AAC(0, 0x8C, 0x17C, 0); step=1024;
        temp_r7 = ((struct SignedEE88 *)&gUnk_03003170)->x;
        temp_r6 = ((struct SignedEE88 *)&gUnk_03003170)->y;
        var_r4 = 0; tx1.all=0;ty1.all=0xFFEC0000;
        do {
            sub_080659F4(&out[0], (s32) temp_r7, tx1.half.high, var_r4);
            sub_080659F4(&out[1], (s32) temp_r6, ty1.half.high, var_r4);
            cameraEE88((s16) out[0], (s16) out[1]);
            sub_080003F0();
            var_r4 += step;
        } while (var_r4 <= 0x400);
        goto endSwitch;
case2:
        sub_08028AAC(0, 0x64, 0x17C, 0);
        temp_r8 = ((struct SignedEE88 *)&gUnk_03003170)->x;
        temp_r7_2 = ((struct SignedEE88 *)&gUnk_03003170)->y;
        var_r4_2 = 0; tx2.all=0;ty2.all=0xFFEC0000;
        do {
            sub_080659F4(&out[2], (s32) temp_r8, tx2.half.high, var_r4_2);
            sub_080659F4(&out[3], (s32) temp_r7_2, ty2.half.high, var_r4_2);
            cameraEE88((s16) out[2], (s16) out[3]);
            sub_080003F0();
            var_r4_2 += 0x400;
        } while (var_r4_2 <= 0x400);
        goto endSwitch;
case3:
        sub_08028AAC(0, 0x78, 0x17C, 0);
        temp_r8_2 = ((struct SignedEE88 *)&gUnk_03003170)->x;
        temp_r7_3 = ((struct SignedEE88 *)&gUnk_03003170)->y;
        var_r4_3 = 0; tx3.all=0;ty3.all=0xFFEC0000;
        do {
            sub_080659F4(&out[4], (s32) temp_r8_2, tx3.half.high, var_r4_3);
            sub_080659F4(&out[5], (s32) temp_r7_3, ty3.half.high, var_r4_3);
            cameraEE88((s16) out[4], (s16) out[5]);
            sub_080003F0();
            var_r4_3 += 0x400;
        } while (var_r4_3 <= 0x400);
        goto endSwitch;
endSwitch:
    sub_0801AA34(0x1E);
while (sub_0801AAE0() == 0) sub_080003F0();
while (sub_0805F184() != 0) sub_080003F0();
while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4 = sub_0805DF38(1U, 0xFU, 2U, 0U, 0x2D, 0x140481U);
while (sub_0805EEFC((void *) temp_r4) == 0) sub_080003F0();
    sub_0801AA8C(0x1E);
while (sub_0801AAE0() == 0) sub_080003F0();
    var_r1 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    var_r2 = 0;
loop_32:
    value=*var_r1;key=actor1;if (value != key) {
        var_r2 += 1;
        var_r1=(s32 *)((u8 *)var_r1+0x70);
        if (var_r2 > 0xEU) {
            sub_080003F0();
            var_r1 = NULL;
        } else {
            goto loop_32;
        }
    }
    if (var_r1 != NULL) {
        *(u16 *)((u8 *)var_r1+0x36)=4;
    }
    value=(s32)gUnk_03005CF4;var_r2_2=0x7A4;var_r1_2=(s32 *)(value+var_r2_2);
    var_r2_2 = 0;
loop_38:
    value=*var_r1_2;key=actor2;if (value != key) {
        var_r2_2 += 1;
        var_r1_2=(s32 *)((u8 *)var_r1_2+0x70);
        if (var_r2_2 > 0xEU) {
            sub_080003F0();
            var_r1_2 = NULL;
        } else {
            goto loop_38;
        }
    }
    if (var_r1_2 != NULL) {
        *(u16 *)((u8 *)var_r1_2+0x36)=4;
    }
    if (sub_0800CE30() != 0) {
        var_r2_3 = (u8 *)gUnk_03005CF4 + 0x1C3;
    } else {
        var_r2_3 = (u8 *)gUnk_03005CF4 + 0x1B7;
    }
    finalFlags=*var_r2_3;finalOne=1;finalOne |= finalFlags;*var_r2_3=finalOne;
    sub_0802A228(0, 0);
    offset=sub_080020F4();offset*=PLAYER_SIZE;temp_r2_2=(struct Player *)((u8 *)gUnk_03003CE0+offset);
    temp_r2_2->flags = (s32) (temp_r2_2->flags & ~1);
    sub_0800D108();
}











/* [MovePlayerUpwardAfterDelay] Initial30-count signal wait may end early on link error. */
void sub_0803F18C(s32 arg0) {
    u16 n;
    u8 *q;

    n = 0x1E;
    while (n != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) {
            break;
        }
        n--;
    }
    sub_0802939C(0, 8);
    switch (arg0) {
    case 0:
        sub_08028D98(0, 0, -0x12C, 0x12C);
        break;
    case 1:
        sub_08028D98(0, 0, -0x12C, 0x12C);
        break;
    case 2:
        sub_08028D98(0, 0, -0x12C, 0x12C);
        break;
    case 3:
        sub_08028D98(0, 0, -0x12C, 0x12C);
        break;
    }
    q = (u8 *)gUnk_03003CE0 + sub_080020F4() * PLAYER_SIZE;
    *(u16 *)(q + PLAYER_FIELD(0x20)) = 0;
}
/* [RunActorAnimationSoundTriplet] Three29174(arg,16) requests each conditionally start85, followed after10
 * by29174(arg,10); countdowns58,58,40. */
void sub_0803F210(s32 arg0) {
    u16 n;

    n = 20;
    while (n != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) {
            break;
        }
        n--;
    }
    sub_08029174(arg0, 0x10);
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006D08(0x55);
    }
    n = 10;
    while (n != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) {
            break;
        }
        n--;
    }
    sub_08029174(arg0, 0xA);
    n = 58;
    while (n != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) {
            break;
        }
        n--;
    }
    sub_08029174(arg0, 0x10);
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006D08(0x55);
    }
    n = 10;
    while (n != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) {
            break;
        }
        n--;
    }
    sub_08029174(arg0, 0xA);
    n = 58;
    while (n != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) {
            break;
        }
        n--;
    }
    sub_08029174(arg0, 0x10);
    if (!(gUnk_030027D0 & 0x20)) {
        sub_08006D08(0x55);
    }
    n = 10;
    while (n != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) {
            break;
        }
        n--;
    }
    sub_08029174(arg0, 0xA);
    n = 40;
    while (n != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) {
            break;
        }
        n--;
    }
}
/* [RunActorHorizontalShakeSequence] Literal movement/animation order and loop counter1..9 establish finite
 * shake sequence; no outer loop. */
void sub_0803F348(s32 arg0) {
    u16 var_r5;
    u16 var_r5_2;
    u16 var_r5_3;
    u16 var_r5_4;

    sub_08028D98(arg0, -0x14, 0, 0xA);
    sub_08029174(arg0, 0x10);
    sub_08028D98(arg0, 0x14, 0, 0xA);
    sub_08029174(arg0, 0xA);
    var_r5 = 0x3C;
while (var_r5 != 0) { sub_080003F0(); if (sub_080021A8() != 0) break; var_r5--; }
    sub_08028D98(arg0, -0x14, 0, 0xA);
    sub_08029174(arg0, 0x10);
    sub_08028D98(arg0, 0x14, 0, 0xA);
    sub_08029174(arg0, 0xA);
    var_r5_2 = 0x3C;
while (var_r5_2 != 0) { sub_080003F0(); if (sub_080021A8() != 0) break; var_r5_2--; }
    sub_08028D98(arg0, -0x1C, 0, 0xA);
    sub_08029174(arg0, 0x10);
    sub_08029174(arg0, 0xA);
    var_r5_3 = 0xA;
while (var_r5_3 != 0) { sub_080003F0(); if (sub_080021A8() != 0) break; var_r5_3--; }
    var_r5_4 = 1;
    do {
        sub_08028D98(arg0, 4, 0, 8);
        sub_08028D98(arg0, -4, 0, 8);
        var_r5_4 += 1;
    } while ((u32) var_r5_4 <= 9U);
    sub_08029174(arg0, 0x10);
    sub_08028D98(arg0, -0xA, 0, 2);
    sub_08029174(arg0, 0xA);
}
void sub_08029174(s32, s32);                           /* extern */
void sub_0802926C(s32, s32);                           /* extern */
void sub_0802939C(s32, s32);                           /* extern */

struct TaskF454 {u32 f0,f4,f8;u32 fC;u8 *f10;u32 f14,f18,f1C;u8 *f20;u32 f24;};
static inline u32 normF454(u32 input) {register u32 value asm("r0")=input<<16;return value>>16;}
static inline u32 incF454(u32 input) {register u32 value asm("r0")=input+1;return (u16)value;}
static inline u32 decF454(u32 n) {register u32 value asm("r0")=n-1;return (u16)value;}
/* [DispatchSceneMotionPhase] Dispatches cases0..14 into timed player animations/motion, projectile effects,
 * state+0x38 bits, object0x460049 spawning/marking and recursive local/remote task requests.30-slot local
 * helper starts retry allocation or skip when full; missing object searches skip mark. All cases including
 * unknown input end by clearing local player state+0x20. Timed waits can break on21A8; no narrative event
 * identity inferred. */
void sub_0803F454(u32 arg0) {
    register u32 n asm("r4"); register u32 loopIndex asm("r5"); s32 *var_r1_2; u32 callback;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 var_r0;
    register s32 var_r1 asm("r1"); u8 *state;
    s32 var_r2;
    u32 var_r2_2;
    u32 var_r2_3;
    u32 var_r2_4;
    struct TaskF454 *var_r4_2;
    struct TaskF454 *var_r4_31;
    struct TaskF454 *var_r4_33;
    struct TaskF454 *var_r4_35;
    struct TaskF454 *var_r4_4;
    u32 var_r5;
    u32 var_r5_2;
    u32 var_r5_6;
    u32 var_r5_7;
    u32 var_r5_8;
    u8 temp_r0_3;
    u8 *temp_r0;
    u8 *temp_r0_2;
    u8 *temp_r0_7;
    u8 *temp_r0_8;
    u8 *temp_r0_9;

    switch (arg0) {                                 /* switch 1 */
    case 0:                                         /* switch 1 */
        n = 0x118;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_0802939C(0, 8);
        sub_08028AAC(0, 0x5A, 0x183, 0x96);
        goto block_83;
    case 1:                                         /* switch 1 */
        callback=(u32)sub_0803F454;
        var_r4_2 = (struct TaskF454 *)((u8 *)gUnk_03005CF4+0xE34);
        var_r5=0;goto check8;
next8: var_r5++;var_r4_2++;
check8: if(var_r5>29)goto done8;
        if(sub_08000470((u32)var_r4_2))goto next8;
        goto allocate8;
retry8: sub_080003F0();
allocate8: temp_r0 = sub_08001494(0x400);var_r4_2->f20=temp_r0;
        if(!temp_r0)goto retry8;
        var_r4_2->f8=0x3C;var_r4_2->fC=callback;var_r4_2->f10=temp_r0+0x3FC;var_r4_2->f24=0;
        sub_08000274((u32)var_r4_2,2);
done8: ;
        sub_08028D98(0, 0x14, 0, 0xA);
        sub_08068070((u32) sub_0803F454, 6U);
        if (!(gUnk_030027D0 & 0x20)) {
            sub_08006D08(0x164U);
        }
        sub_08028D98(0, -0x14, 0, 0xA);
        n = 0x3C;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        callback=(u32)sub_0803F454;
        var_r4_4 = (struct TaskF454 *)((u8 *)gUnk_03005CF4+0xE34);
        var_r5_2=0;goto check21;
next21: var_r5_2++;var_r4_4++;
check21: if(var_r5_2>29)goto done21;
        if(sub_08000470((u32)var_r4_4))goto next21;
        goto allocate21;
retry21: sub_080003F0();
allocate21: temp_r0_2 = sub_08001494(0x400);var_r4_4->f20=temp_r0_2;
        if(!temp_r0_2)goto retry21;
        var_r4_4->f8=0x3C;var_r4_4->fC=callback;var_r4_4->f10=temp_r0_2+0x3FC;var_r4_4->f24=0;
        sub_08000274((u32)var_r4_4,2);
done21: ;
        sub_08028D98(0, 0x14, 0, 0xA);
        sub_08068070((u32) sub_0803F454, 6U);
        if (!(gUnk_030027D0 & 0x20)) {
            sub_08006D08(0x164U);
        }
        sub_08028D98(0, -0x14, 0, 0xA);
        n = 0x3C;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08029174(0, 0x8000);
        sub_08028D98(0, 0x1C, 0, 0xA);
        sub_0802939C(0, 0);
        if (!(gUnk_030027D0 & 0x20)) {
            sub_08006D08(0x164U);
        }
        n = 0xA;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        loopIndex = 1;
        do {
            sub_08028D98(0, 4, 0, 8);
            sub_08028D98(0, -4, 0, 8);
            loopIndex=incF454(loopIndex);
        } while ((u32) loopIndex <= 9U);
        n = 4;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        if (!(gUnk_030027D0 & 0x20)) {
            sub_08006D08(0x27U);
        }
        sub_08068070((u32) sub_0803F454, 7U);
        n = 4;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08029174(0, 0x10);
        sub_08028D98(0, -0x50, 0, 8);
        sub_0802939C(0, 0);
        n = 0x96;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        temp_r0_3 = sub_0801DE60();
        switch ((u32) temp_r0_3) {                  /* switch 2; irregular */
        case 0:                                     /* switch 2 */
        case 3:                                     /* switch 2 */
        case 4:                                     /* switch 2 */
        case 5:                                     /* switch 2 */
        case 7:                                     /* switch 2 */
            loopIndex = 1;
            do {
                sub_08028D98(0, 1, 0, 2);
                n = 0x3C; loopIndex++; goto pollFive1; while (n != 0) {pollFive1: sub_080003F0();if(sub_080021A8())break;n=decF454(n);} loopIndex=normF454(loopIndex);
            } while ((u32) loopIndex <= 5U);
            n = 0x1E;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
            sub_08029174(0, 8);
            sub_08028D98(0, 0x1E, 0, 8);
            sub_08029174(0, 0x8000);
            sub_08028D98(0, 0x1E, 0, 8);
            break;
        case 1:                                     /* switch 2 */
            n = 0xC8;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
            sub_0802939C(0, 0x8900);
            n = 0xA;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
            sub_08068070((u32) sub_0803F454, 4U);
            n = 0x87;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
            break;
        case 6:                                     /* switch 2 */
            n = 0xC8;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
            sub_0802939C(0, 0x8900);
            n = 0xA;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
            sub_08068070((u32) sub_0803F454, 5U);
            n = 0x87;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
            break;
        }
        sub_08068070((u32) sub_0803F454, 3U);
        break;
    case 2:                                         /* switch 1 */
        sub_0802926C(0, 0x8000);
block_83: sub_0802939C(0,0); break;
    case 3:                                         /* switch 1 */
        state=(u8 *)gUnk_03005CF4;var_r1 = 2;
        goto block_134;
    case 4:                                         /* switch 1 */
        sub_08073E2C(0x3500, 0x18300, 0x16, 0);
        n = 0x37;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08073E2C(0x3500, 0x18300, 0x16, 0);
        n = 0x37;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08073E2C(0x3500, 0x18300, 0x16, 0);
        n = 0x37;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        break;
    case 5:                                         /* switch 1 */
        sub_08073E2C(0x3500, 0x18300, 0x1B, 0);
        n = 0x37;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08073E2C(0x3500, 0x18300, 0x1B, 0);
        n = 0x37;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08073E2C(0x3500, 0x18300, 0x1B, 0);
        n = 0x37;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        break;
    case 6:                                         /* switch 1 */
        var_r0=0x8200;var_r1=0x17200;var_r2=0x1D;goto block_109;
    case 7:                                         /* switch 1 */
        var_r0=0x5F00;var_r1=0x17200;var_r2=0x22;
block_109: sub_08073E2C(var_r0,var_r1,var_r2,0);break;
    case 8:                                         /* switch 1 */
        sub_08068070((u32) sub_0803F454, 0xBU);
        sub_0802926C(0, 0x8000);
        sub_0802939C(0, 0);
        n = 0x3C;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08068070((u32) sub_0803F454, 0xBU);
        sub_0802926C(0, 0x8000);
        sub_0802939C(0, 0);
        n = 0x3C;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08068070((u32) sub_0803F454, 0xBU);
        sub_0802926C(0, 0x8000);
        sub_0802939C(0, 0);
        n = 0xFA;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        loopIndex = 1;
        do {
            sub_08028D98(0, 1, 0, 2);
            n = 0x3C; loopIndex++; goto pollFive2; while (n != 0) {pollFive2: sub_080003F0();if(sub_080021A8())break;n=decF454(n);} loopIndex=normF454(loopIndex);
        } while ((u32) loopIndex <= 5U);
        sub_08068070((u32) sub_0803F454, 0xEU);
        sub_08029174(0, 0x8008);
        n = 0x10;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        sub_08068070((u32) sub_0803F454, 3U);
        n = 0x3C;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        break;
    case 9:                                         /* switch 1 */
        state=(u8 *)gUnk_03005CF4;var_r1 = 4;
        goto block_134;
    case 10:                                        /* switch 1 */
        state=(u8 *)gUnk_03005CF4;var_r1 = 8;
block_134: *(u32 *)(state+0x38) |= var_r1; break;
    case 11:                                        /* switch 1 */
        if (!(gUnk_030027D0 & 0x20)) {
            sub_08006D08(0x17U);
        }
        temp_r0_4 = sub_080289C0(0x460049, 0x64, 0x17A);
        sub_08028D98(temp_r0_4, 0x34, 0, 0xD);
        var_r1_2=(s32 *)((u8 *)gUnk_03005CF4+0x7A4);var_r2_2=0;
find11: if(*var_r1_2 == temp_r0_4)goto block_153;
        var_r2_2++;var_r1_2=(s32 *)((u8 *)var_r1_2+0x70);
        if(var_r2_2<=14)goto find11;goto block_152;
    case 12:
        if(!(gUnk_030027D0&0x20))sub_08006D08(0x17);
        temp_r0_5=sub_080289C0(0x460049,0x64,0x17A);
        sub_08028D98(temp_r0_5,0x34,0,0xD);
        var_r1_2=(s32 *)((u8 *)gUnk_03005CF4+0x7A4);var_r2_3=0;
find12: if(*var_r1_2 == temp_r0_5)goto block_153;
        var_r2_3++;var_r1_2=(s32 *)((u8 *)var_r1_2+0x70);
        if(var_r2_3<=14)goto find12;goto block_152;
    case 13:
        if(!(gUnk_030027D0&0x20))sub_08006D08(0x17);
        temp_r0_6=sub_080289C0(0x460049,0x64,0x17A);
        sub_08028D98(temp_r0_6,0x34,0,0xD);
        var_r1_2=(s32 *)((u8 *)gUnk_03005CF4+0x7A4);var_r2_4=0;
find13: if(*var_r1_2 == temp_r0_6)goto block_153;
        var_r2_4++;var_r1_2=(s32 *)((u8 *)var_r1_2+0x70);
        if(var_r2_4<=14)goto find13;
block_152: sub_080003F0();var_r1_2=0;
block_153: if(var_r1_2) *(u16 *)((u8 *)var_r1_2+0x36)=4;break;
    case 14:                                        /* switch 1 */
        n = 8;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        callback=(u32)sub_0803F454;
        var_r4_31 = (struct TaskF454 *)((u8 *)gUnk_03005CF4+0xE34);
        var_r5_6=0;goto check161;
next161: var_r5_6++;var_r4_31++;
check161: if(var_r5_6>29)goto done161;
        if(sub_08000470((u32)var_r4_31))goto next161;
        goto allocate161;
retry161: sub_080003F0();
allocate161: temp_r0_7 = sub_08001494(0x400);var_r4_31->f20=temp_r0_7;
        if(!temp_r0_7)goto retry161;
        var_r4_31->f8=0x3C;var_r4_31->fC=callback;var_r4_31->f10=temp_r0_7+0x3FC;var_r4_31->f24=0;
        sub_08000274((u32)var_r4_31,0xB);
done161: ;
        n = 8;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        callback=(u32)sub_0803F454;
        var_r4_33 = (struct TaskF454 *)((u8 *)gUnk_03005CF4+0xE34);
        var_r5_7=0;goto check172;
next172: var_r5_7++;var_r4_33++;
check172: if(var_r5_7>29)goto done172;
        if(sub_08000470((u32)var_r4_33))goto next172;
        goto allocate172;
retry172: sub_080003F0();
allocate172: temp_r0_8 = sub_08001494(0x400);var_r4_33->f20=temp_r0_8;
        if(!temp_r0_8)goto retry172;
        var_r4_33->f8=0x3C;var_r4_33->fC=callback;var_r4_33->f10=temp_r0_8+0x3FC;var_r4_33->f24=0;
        sub_08000274((u32)var_r4_33,0xC);
done172: ;
        n = 8;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        callback=(u32)sub_0803F454;
        var_r4_35 = (struct TaskF454 *)((u8 *)gUnk_03005CF4+0xE34);
        var_r5_8=0;goto check183;
next183: var_r5_8++;var_r4_35++;
check183: if(var_r5_8>29)goto done183;
        if(sub_08000470((u32)var_r4_35))goto next183;
        goto allocate183;
retry183: sub_080003F0();
allocate183: temp_r0_9 = sub_08001494(0x400);var_r4_35->f20=temp_r0_9;
        if(!temp_r0_9)goto retry183;
        var_r4_35->f8=0x3C;var_r4_35->fC=callback;var_r4_35->f10=temp_r0_9+0x3FC;var_r4_35->f24=0;
        sub_08000274((u32)var_r4_35,0xD);
done183: ;
        n = 0x64;
while (n != 0) {sub_080003F0();if(sub_080021A8())break;n=decF454(n);}
        break;
    }
#ifdef REGION_JP
    JP_SET_LOCAL_PLAYER_U16(gUnk_03003CE0, PLAYER_FIELD(0x20), 0)
#else
    var_r0=sub_080020F4();var_r1=PLAYER_SIZE;var_r0*=var_r1;var_r1=(s32)gUnk_03003CE0;var_r0+=var_r1;var_r1=0;*(u16 *)(var_r0+PLAYER_FIELD(0x20))=var_r1;
#endif
}
static inline u32 firstFE34(u8 *base) {u32 bit=1;register u32 result asm("r0")=*(u32 *)(base+0x38);result &= bit;if(result)result=1;return result;}
static inline u8 testFE34(u32 value, u32 mask) {u32 result=value & mask; if(result)result=1;return result;}
/* [OscillateSevenActorsUntilGate] Creates seven actors using
 * resources0x10033,0x60022,0x34,0x10026,0x7002A,0x1000D,0x15; repeatedly queues vertical -4/+4 motion over4
 * until scene word+0x38 bit0 becomes set. Then waits the same bit becomes clear and searches15 actor slots for
 * each created handle, setting halfword+0x36=4 when found. Full searches yield once and skip missing handles;
 * no allocation success test. */
void sub_0803FE34(void) {
    s32 sp0; register u32 one asm("sl"); u32 mask; u32 bits; u32 bits2; u8 *base;
    s32 sp4;
    s32 *var_r1_2;
    s32 *var_r1_3;
    s32 *var_r1_4;
    s32 *var_r1_5;
    s32 *var_r1_6;
    s32 *var_r1_7;
    s32 *var_r1_8;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    s32 var_r0;
    s32 var_r1;
    u16 var_r4;
    u32 var_r2;
    u32 var_r2_2;
    u32 var_r2_3;
    u32 var_r2_4;
    u32 var_r2_5;
    u32 var_r2_6;
    u32 var_r2_7;

    temp_r5 = sub_080289C0(0x10033, 0xE1, 0x127);
    temp_r6 = sub_080289C0(0x60022, 8, 0x160);
    temp_r7 = sub_080289C0(0x34, 0x5B, 0x114);
    temp_r8 = sub_080289C0(0x10026, 0xEB, 0x162);
    temp_r9 = sub_080289C0(0x7002A, 0xD, 0x126);
    sp0 = sub_080289C0(0x1000D, 0xCC, 0x14B);
    sp4 = sub_080289C0(0x15, 0x8B, 0x113);
    do {
        sub_08028D98(temp_r5, 0, -4, 4);
        sub_08028D98(temp_r5, 0, 4, 4);
        sub_08028D98(temp_r6, 0, -4, 4);
        sub_08028D98(temp_r6, 0, 4, 4);
        sub_08028D98(temp_r7, 0, -4, 4);
        sub_08028D98(temp_r7, 0, 4, 4);
        sub_08028D98(temp_r8, 0, -4, 4);
        sub_08028D98(temp_r8, 0, 4, 4);
        sub_08028D98(temp_r9, 0, -4, 4);
        sub_08028D98(temp_r9, 0, 4, 4);
        sub_08028D98(sp0, 0, -4, 4);
        sub_08028D98(sp0, 0, 4, 4);
        sub_08028D98(sp4, 0, -4, 4);
        sub_08028D98(sp4, 0, 4, 4);
        base=(u8 *)gUnk_03005CF4;var_r0=firstFE34(base);
    } while (var_r0 == 0);
    one=1; do { var_r4 = 1;
while (var_r4 != 0) { sub_080003F0(); if (sub_080021A8()) break; var_r4--; }
        base=(u8 *)gUnk_03005CF4;bits2=*(u32 *)(base+0x38);var_r1=testFE34(bits2,one);
    } while (var_r1 != 0);
    var_r1_2 = (s32 *)(base + 0x7A4);
    var_r2 = 0;
loop_12:
    if (*var_r1_2 != temp_r5) {
        var_r2 += 1;
        var_r1_2 = (s32 *)((u8 *)var_r1_2 + 0x70);
        if (var_r2 > 0xEU) {
            sub_080003F0();
            var_r1_2 = NULL;
        } else {
            goto loop_12;
        }
    }
    if (var_r1_2 != NULL) {
        *(u16 *)((u8 *)var_r1_2 + 0x36) = 4;
    }
    var_r1_3 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    var_r2_2 = 0;
loop_18:
    if (*var_r1_3 != temp_r6) {
        var_r2_2 += 1;
        var_r1_3 = (s32 *)((u8 *)var_r1_3 + 0x70);
        if (var_r2_2 > 0xEU) {
            sub_080003F0();
            var_r1_3 = NULL;
        } else {
            goto loop_18;
        }
    }
    if (var_r1_3 != NULL) {
        *(u16 *)((u8 *)var_r1_3 + 0x36) = 4;
    }
    var_r1_4 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    var_r2_3 = 0;
loop_24:
    if (*var_r1_4 != temp_r7) {
        var_r2_3 += 1;
        var_r1_4 = (s32 *)((u8 *)var_r1_4 + 0x70);
        if (var_r2_3 > 0xEU) {
            sub_080003F0();
            var_r1_4 = NULL;
        } else {
            goto loop_24;
        }
    }
    if (var_r1_4 != NULL) {
        *(u16 *)((u8 *)var_r1_4 + 0x36) = 4;
    }
    var_r1_5 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    var_r2_4 = 0;
loop_30:
    if (*var_r1_5 != temp_r8) {
        var_r2_4 += 1;
        var_r1_5 = (s32 *)((u8 *)var_r1_5 + 0x70);
        if (var_r2_4 > 0xEU) {
            sub_080003F0();
            var_r1_5 = NULL;
        } else {
            goto loop_30;
        }
    }
    if (var_r1_5 != NULL) {
        *(u16 *)((u8 *)var_r1_5 + 0x36) = 4;
    }
    var_r1_6 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    var_r2_5 = 0;
loop_36:
    if (*var_r1_6 != temp_r9) {
        var_r2_5 += 1;
        var_r1_6 = (s32 *)((u8 *)var_r1_6 + 0x70);
        if (var_r2_5 > 0xEU) {
            sub_080003F0();
            var_r1_6 = NULL;
        } else {
            goto loop_36;
        }
    }
    if (var_r1_6 != NULL) {
        *(u16 *)((u8 *)var_r1_6 + 0x36) = 4;
    }
    var_r1_7 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    var_r2_6 = 0;
loop_42:
    if (*var_r1_7 != sp0) {
        var_r2_6 += 1;
        var_r1_7 = (s32 *)((u8 *)var_r1_7 + 0x70);
        if (var_r2_6 > 0xEU) {
            sub_080003F0();
            var_r1_7 = NULL;
        } else {
            goto loop_42;
        }
    }
    if (var_r1_7 != NULL) {
        *(u16 *)((u8 *)var_r1_7 + 0x36) = 4;
    }
    var_r1_8 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    var_r2_7 = 0;
loop_48:
    if (*var_r1_8 != sp4) {
        var_r2_7 += 1;
        var_r1_8 = (s32 *)((u8 *)var_r1_8 + 0x70);
        if (var_r2_7 > 0xEU) {
            sub_080003F0();
            var_r1_8 = NULL;
        } else {
            goto loop_48;
        }
    }
    if (var_r1_8 != NULL) {
        *(u16 *)((u8 *)var_r1_8 + 0x36) = 4;
    }
}
extern void camera400D4(s32, s32) asm("sub_0800BB80");
struct Signed400D4 { u8 pad[0x80]; s16 x, y; };
/* [PanCameraDialogue225] Locks input, positions actor0 by local-player index at y245, sets
 * direction4/animation0, waits30 and restores screen. Moves actor north117 over117, pans camera to(0,-24),
 * shows cancellable0x1400E1, pans camera back(0,0), calls sub_0800CFA4, unlocks and sets local player state0. */
void sub_080400D4(void) {
    s32 out[4];
    register s32 *py asm("r5");
    s32 *px2;
    register s32 *py2 asm("r9");
    s32 sx, sy, sx2, sy2;
    s32 i, i2;
    union { s32 all; struct {u16 low; s16 high;} half;} targetX;
    union { s32 all; struct {u16 low; s16 high;} half;} targetY;
    union { s32 all; struct {u16 low; s16 high;} half;} targetX2, targetY2;
    s32 step;
    u16 n;
    u32 task; s32 result; struct Player *p; s32 player; register s32 offset asm("r2");
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
offset = sub_080020F4(); offset *= PLAYER_SIZE; p = (struct Player *)((u8 *)gUnk_03003CE0 + offset); p->flags |= 1;
#endif

    sub_0800D0F4();
    result = sub_080020F4(); player = result;
    if (result == 1) goto case1;
    if (result > 1) goto upper;
    if (result == 0) goto case0;
    goto endSwitch;
upper:
    if (player == 2) goto case2;
    if (player == 3) goto case3;
    goto endSwitch;
case0: sub_08028AAC(0, 0x6C, 0xF5, 0); goto endSwitch;
case1: sub_08028AAC(0, 0x84, 0xF5, 0); goto endSwitch;
case2: sub_08028AAC(0, 0x54, 0xF5, 0); goto endSwitch;
case3: sub_08028AAC(0, 0x9C, 0xF5, 0);
endSwitch:
    sub_080290E4(0, 4);
    sub_0802939C(0, 0);
    n = 30; py = &out[1]; px2 = &out[2]; py2 = &out[3];
    goto poll400D4; while (n != 0) { poll400D4: sub_080003F0(); if (sub_080021A8()) break; n--; }
    sub_0801AA34(30);
    while (!sub_0801AAE0()) sub_080003F0();
    sub_0802939C(0, 8);
    sub_08028D98(0, 0, -117, 117);
    sub_0802939C(0, 0);
    sx = ((struct Signed400D4 *)&gUnk_03003170)->x;
    sy = ((struct Signed400D4 *)&gUnk_03003170)->y; targetX.all = 0; targetY.all = 0xFFE80000;
    for (i=0; i<=1024; i+=10) {
        sub_080659F4(&out[0], sx, targetX.half.high, i);
        sub_080659F4(py, sy, targetY.half.high, i);
        camera400D4((s16)out[0], (s16)out[1]);
        sub_080003F0();
    }
    while (sub_0805F184()) sub_080003F0();
    while (sub_0805EF90()) sub_080003F0();
    task = sub_0805DF38(1, 15, 2, 0, -1, 0x1400E1);
    while (!sub_0805EEFC((void *)task)) {
        if (sub_0800CDF8()) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    step = 34; sx2 = ((struct Signed400D4 *)&gUnk_03003170)->x;
    sy2 = ((struct Signed400D4 *)&gUnk_03003170)->y; targetX2.all = 0; targetY2.all = 0;
    for (i2=0; i2<=1024; i2+=step) {
        sub_080659F4(px2, sx2, targetX2.half.high, i2);
        sub_080659F4(py2, sy2, targetY2.half.high, i2);
        camera400D4((s16)out[2], (s16)out[3]);
        sub_080003F0();
    }
    sub_0800CFA4();
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset = sub_080020F4(); offset *= PLAYER_SIZE; p = (struct Player *)((u8 *)gUnk_03003CE0 + offset); p->flags &= ~1;
#endif

    sub_0800D108();
    gUnk_03003CE0[sub_080020F4()].state = 0;
}





extern void camera402F4(s32, s32) asm("sub_0800BB80");
struct Signed402F4 { u8 pad[0x80]; s16 x, y; };
/* [PanCameraDialogue236] Locks input, positions actor0 by local-player index at y128, sets direction4, clears
 * local player flag bit1 and calls sub_08067D74. Waits2 ticks, restores screen, pans to(0,-24), shows
 * cancellable0x1400EC, pans back(0,0), clears player bit0 and unlocks input. */
void sub_080402F4(void) {
    s32 out[4];
    register s32 *py asm("r6");
    s32 *px2;
    s32 *py2;
    s32 sx; register s32 sy asm("r5"); s32 sx2; s32 sy2;
    s32 i, i2;
    union { s32 all; struct {u16 low; s16 high;} half;} targetX;
    union { s32 all; struct {u16 low; s16 high;} half;} targetY;
    union { s32 all; struct {u16 low; s16 high;} half;} targetX2, targetY2;
    s32 step;
    u16 n;
    u32 task; s32 result; struct Player *p; s32 player; register s32 offset asm(JP_ALT("r2", "r1"));
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
offset = sub_080020F4(); offset *= PLAYER_SIZE; p = (struct Player *)((u8 *)gUnk_03003CE0 + offset); p->flags |= 1;
#endif

    sub_0800D0F4();
    result = sub_080020F4(); player = result;
    if (result == 1) goto case1;
    if (result > 1) goto upper;
    if (result == 0) goto case0;
    goto endSwitch;
upper:
    if (player == 2) goto case2;
    if (player == 3) goto case3;
    goto endSwitch;
case0: sub_08028AAC(0, 0x6C, 0x80, 0); goto endSwitch;
case1: sub_08028AAC(0, 0x84, 0x80, 0); goto endSwitch;
case2: sub_08028AAC(0, 0x54, 0x80, 0); goto endSwitch;
case3: sub_08028AAC(0, 0x9C, 0x80, 0);
endSwitch:
    sub_080290E4(0, 4);
    offset = sub_080020F4(); offset *= PLAYER_SIZE; p = (struct Player *)((u8 *)gUnk_03003CE0 + offset); p->flags &= ~2;
    sub_08067D74();
    n = 2; py = &out[1]; px2 = &out[2]; py2 = &out[3];
    goto poll402F4; while (n != 0) { poll402F4: sub_080003F0(); if (sub_080021A8()) break; n--; }
    if (!sub_0800CC98()) {
        switch (sub_0801AB24()) {
        case 0: sub_080576A8(); break;
        case 1: sub_0801AB50(6); break;
        case 2: sub_0801AB90(6); break;
        }
        while (!sub_0801AAE0()) sub_080003F0();
    }
    sx = ((struct Signed402F4 *)&gUnk_03003170)->x;
    sy = ((struct Signed402F4 *)&gUnk_03003170)->y; targetX.all = 0; targetY.all = 0xFFE80000;
    for (i=0; i<=1024; i+=10) {
        sub_080659F4(&out[0], sx, targetX.half.high, i);
        sub_080659F4(py, sy, targetY.half.high, i);
        camera402F4((s16)out[0], (s16)out[1]);
        sub_080003F0();
    }
    while (sub_0805F184()) sub_080003F0();
    while (sub_0805EF90()) sub_080003F0();
    task = sub_0805DF38(1, 15, 2, 0, -1, 0x1400EC);
    while (!sub_0805EEFC((void *)task)) {
        if (sub_0800CDF8()) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    step = 34; sx2 = ((struct Signed402F4 *)&gUnk_03003170)->x;
    sy2 = ((struct Signed402F4 *)&gUnk_03003170)->y; targetX2.all = 0; targetY2.all = 0;
    for (i2=0; i2<=1024; i2+=step) {
        sub_080659F4(px2, sx2, targetX2.half.high, i2);
        sub_080659F4(py2, sy2, targetY2.half.high, i2);
        camera402F4((s16)out[2], (s16)out[3]);
        sub_080003F0();
    }
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset = sub_080020F4(); offset *= PLAYER_SIZE; p = (struct Player *)((u8 *)gUnk_03003CE0 + offset); p->flags &= ~1;
#endif

    sub_0800D108();
}
extern void camera40530(s32, s32) asm("sub_0800BB80");
struct Signed40530 { u8 pad[0x80]; s16 x, y; };
/* [PanCameraDialogue237] Locks input, positions actor0 by local-player index at y128, sets direction4, clears
 * local player flag bit1 and calls sub_08067D74. Waits2 ticks, restores screen, pans to(0,-24), shows
 * cancellable0x1400ED, pans back(0,0), clears player bit0 and unlocks input. */
void sub_08040530(void) {
    s32 out[4];
    register s32 *py asm("r6");
    s32 *px2;
    s32 *py2;
    s32 sx; register s32 sy asm("r5"); s32 sx2; s32 sy2;
    s32 i, i2;
    union { s32 all; struct {u16 low; s16 high;} half;} targetX;
    union { s32 all; struct {u16 low; s16 high;} half;} targetY;
    union { s32 all; struct {u16 low; s16 high;} half;} targetX2, targetY2;
    s32 step;
    u16 n;
    u32 task; s32 result; struct Player *p; s32 player; register s32 offset asm(JP_ALT("r2", "r1"));
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
offset = sub_080020F4(); offset *= PLAYER_SIZE; p = (struct Player *)((u8 *)gUnk_03003CE0 + offset); p->flags |= 1;
#endif

    sub_0800D0F4();
    result = sub_080020F4(); player = result;
    if (result == 1) goto case1;
    if (result > 1) goto upper;
    if (result == 0) goto case0;
    goto endSwitch;
upper:
    if (player == 2) goto case2;
    if (player == 3) goto case3;
    goto endSwitch;
case0: sub_08028AAC(0, 0x6C, 0x80, 0); goto endSwitch;
case1: sub_08028AAC(0, 0x84, 0x80, 0); goto endSwitch;
case2: sub_08028AAC(0, 0x54, 0x80, 0); goto endSwitch;
case3: sub_08028AAC(0, 0x9C, 0x80, 0);
endSwitch:
    sub_080290E4(0, 4);
    offset = sub_080020F4(); offset *= PLAYER_SIZE; p = (struct Player *)((u8 *)gUnk_03003CE0 + offset); p->flags &= ~2;
    sub_08067D74();
    n = 2; py = &out[1]; px2 = &out[2]; py2 = &out[3];
    goto poll40530; while (n != 0) { poll40530: sub_080003F0(); if (sub_080021A8()) break; n--; }
    if (!sub_0800CC98()) {
        switch (sub_0801AB24()) {
        case 0: sub_080576A8(); break;
        case 1: sub_0801AB50(6); break;
        case 2: sub_0801AB90(6); break;
        }
        while (!sub_0801AAE0()) sub_080003F0();
    }
    sx = ((struct Signed40530 *)&gUnk_03003170)->x;
    sy = ((struct Signed40530 *)&gUnk_03003170)->y; targetX.all = 0; targetY.all = 0xFFE80000;
    for (i=0; i<=1024; i+=10) {
        sub_080659F4(&out[0], sx, targetX.half.high, i);
        sub_080659F4(py, sy, targetY.half.high, i);
        camera40530((s16)out[0], (s16)out[1]);
        sub_080003F0();
    }
    while (sub_0805F184()) sub_080003F0();
    while (sub_0805EF90()) sub_080003F0();
    task = sub_0805DF38(1, 15, 2, 0, -1, 0x1400ED);
    while (!sub_0805EEFC((void *)task)) {
        if (sub_0800CDF8()) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    step = 34; sx2 = ((struct Signed40530 *)&gUnk_03003170)->x;
    sy2 = ((struct Signed40530 *)&gUnk_03003170)->y; targetX2.all = 0; targetY2.all = 0;
    for (i2=0; i2<=1024; i2+=step) {
        sub_080659F4(px2, sx2, targetX2.half.high, i2);
        sub_080659F4(py2, sy2, targetY2.half.high, i2);
        camera40530((s16)out[2], (s16)out[3]);
        sub_080003F0();
    }
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset = sub_080020F4(); offset *= PLAYER_SIZE; p = (struct Player *)((u8 *)gUnk_03003CE0 + offset); p->flags &= ~1;
#endif

    sub_0800D108();
}
extern void t42_camera(s32,s32) asm("sub_0800BB80");
extern void sub_080308B4(void);
struct T42Cam { u8 pad[0x80]; s16 x,y; };
/* [StageReplacementActorCameraDialogs] Locks player/input, positions actor0 by player index, clears player
 * flagbit1 and pans to(0,-24) using step10. Progression byte1B8/1C4 bit6 chooses parallel dialog
 * sequences1400EE..1400F1 or1400F2..1400F5; both pan to(0,48), create/move resource36, mark supplied actor and
 * temporary actor state4 if found, and create40040 with308B4 callback/extents8/16. Sets progression
 * byte1B2/1BE=4, returns camera to0 using step34 and unlocks. Creation failures unchecked; missing slots yield
 * and skip writes. */
void sub_0804076C(s32 arg0) {
    s32 out[12];
    s32 flagResult;
    register s32 *py0 asm("r6");
    s32 *px1; s32 *py1; s32 *py2;
    s32 *px3; s32 *py3; s32 *py4;
    union T42Fixed { s32 all; struct { u16 lo; s16 hi; } h; };
    union T42Fixed tx0,ty0;
    union T42Fixed tx1,tx3,tx5,ty5;
    register union T42Fixed ty1 asm("r9"); register union T42Fixed ty3 asm("r9");
    union T42Fixed tx2,ty2,tx4,ty4;
    s32 step;
    s32 stepFinal;
    s32 sp38;
    s32 *sp3C;
    s32 *sp40;
    s32 *sp44;
    s32 *sp48;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    register s32 temp_r8 asm("r8");
    register s32 temp_r8_2 asm("r8");
    register void (*cbA)(void) asm("r6");
    register void (*cbB)(void) asm("r6");
    s32 *var_r0_2;
    s32 *var_r0_3;
    s32 *var_r1_2;
    s32 *var_r1_3;
    s32 *var_r1_4;
    s32 *var_r1_5;
    s32 *var_r1_6;
    s32 *var_r1_7;
    s32 *var_r1_8;
    s32 *var_r1_9;
    s32 *var_r2_3;
    s32 *var_r2_8;
    s32 temp_r0;
    s32 temp_r0_2;
    register s32 temp_r0_3 asm("r5");
    register s32 temp_r0_4 asm("r5");
    s32 temp_r4_3;
    s32 temp_r4_8;
    s32 var_r1;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r4_5;
    s32 var_r4_6;
    s32 var_r4_8;
    s32 var_r4_9;
    s8 *var_r0_4;
    u16 var_r4;
    u16 var_r4_4;
    u16 var_r4_7;
    u32 temp_r4;
    u32 temp_r4_10;
    u32 temp_r4_2;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r4_9;
    u32 var_r2;
    u32 var_r2_10;
    u32 var_r2_2;
    u32 var_r2_4;
    u32 var_r2_5;
    u32 var_r2_6;
    u32 var_r2_7;
    u32 var_r2_9;
    u8 *var_r0;
    register s32 flagOne asm("r4");
    struct Player *temp_r2;
    struct Player *temp_r2_2;
    struct Player *temp_r2_3;

    sp38 = arg0;
    temp_r2 = (struct Player *)((PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0);
    temp_r2->flags = (s32) (temp_r2->flags | 1);
    sub_0800D0F4();
    temp_r0 = sub_080020F4();
    switch (temp_r0) {
    case 0: sub_08028AAC(0,0x6C,0x80,0); break;
    case 1: sub_08028AAC(0,0x84,0x80,0); break;
    case 2: sub_08028AAC(0,0x54,0x80,0); break;
    case 3: sub_08028AAC(0,0x9C,0x80,0); break;
    }
    sub_080290E4(0, 4);
    temp_r2_2 = (struct Player *)((PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0);
    temp_r2_2->flags = (s32) (temp_r2_2->flags & ~2);
    sub_08067D74();
    var_r4 = 2;
    py0=&out[1];
    sp44 = &out[10];
    sp48 = &out[11];
    goto poll14;
    while (var_r4 != 0) {
    poll14:
        sub_080003F0();
        if (sub_080021A8()) break;
        var_r4--;
    }
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0) sub_080003F0();
    }
    step=10;
    temp_r7 = ((struct T42Cam *)&gUnk_03003170)->x;
    temp_r5 = ((struct T42Cam *)&gUnk_03003170)->y;
    var_r4_2 = 0; tx0.all=0; ty0.all=0xFFE80000;
    do {
        sub_080659F4(&out[0], (s32) temp_r7, tx0.h.hi, var_r4_2);
        sub_080659F4(py0, (s32) temp_r5, ty0.h.hi, var_r4_2);
        t42_camera((s16)out[0], (s16)out[1]);
        sub_080003F0();
        var_r4_2 += step;
    } while (var_r4_2 <= 0x400);
    flagOne=1;
    if (sub_0800CE30() != 0) {
        var_r0 = (u8 *)gUnk_03005CF4 + 0x1C4;
    } else {
        goto falseFlag;
foundA: var_r2_8=var_r1_7; goto contA;
foundCbA: var_r0_3=var_r1_8; goto contCbA;
falseFlag:
        var_r0 = (u8 *)gUnk_03005CF4 + 0x1B8;
    }
    { s32 v=*var_r0;  v=(v>>6)&flagOne; flagResult=v; }
    if (flagResult) {
        px1=&out[2]; py1=&out[3];
        sp3C = &out[4]; py2=&out[5];
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_6 = sub_0805DF38(1,15,2,0,-1,0x1400EE);
        while (!sub_0805EEFC((void *)temp_r4_6)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        temp_r8_2 = ((struct T42Cam *)&gUnk_03003170)->x;
        temp_r5_3 = ((struct T42Cam *)&gUnk_03003170)->y;
        var_r4_6 = 0; tx1.all=0; ty1.all=0x300000; 
        do {
            { register s32 *a asm("r0")=px1; s32 b=temp_r8_2; register s32 z asm("r3")=0; asm("" : "+r"(a), "+r"(b), "+r"(z)); sub_080659F4(a,b,z>>16,var_r4_6); }
            { register s32 *a asm("r0")=py1; register s32 b asm("r1")=temp_r5_3; register s32 z asm("r3")=ty1.all;  sub_080659F4(a,b,z>>16,var_r4_6); }
            t42_camera((s16)out[2], (s16)out[3]);
            sub_080003F0();
            var_r4_6 += 0x22;
        } while (var_r4_6 <= 0x400);
        var_r4_7 = 0x28;
    goto poll51;
    while (var_r4_7 != 0) {
    poll51:
        sub_080003F0();
        if (sub_080021A8()) break;
        var_r4_7--;
    }

        temp_r0_4 = sub_080289C0(0x36, 0x78, 0xFA);
        sub_0802939C(temp_r0_4, 0xE);
        sub_08028AAC(temp_r0_4, 0x78, 0x95, 0x3C);
        sub_0802939C(temp_r0_4, 4);
        { register s32 scratch asm("r3");
        
        temp_r7_3 = ((struct T42Cam *)&gUnk_03003170)->x;
        
        temp_r6_2 = ((struct T42Cam *)&gUnk_03003170)->y; }
        var_r4_8 = 0; tx2.all=0; ty2.all=0;
        do {
            sub_080659F4(sp3C, (s32) temp_r7_3, tx2.h.hi, var_r4_8);
            sub_080659F4(py2, (s32) temp_r6_2, ty2.h.hi, var_r4_8);
            t42_camera((s16)out[4], (s16)out[5]);
            sub_080003F0();
            var_r4_8 += 0x22;
        } while (var_r4_8 <= 0x400);
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_7 = sub_0805DF38(1,15,2,0,-1,0x1400EF);
        while (!sub_0805EEFC((void *)temp_r4_7)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        var_r1_6 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
        var_r2_6 = 0;
loop_66:
        if (*var_r1_6 != sp38) {
            var_r2_6 += 1;
            var_r1_6 = (s32 *)((u8 *)var_r1_6 + 0x70);
            if (var_r2_6 > 0xEU) {
                sub_080003F0();
                var_r1_6 = NULL;
            } else {
                goto loop_66;
            }
        }
        if (var_r1_6 != NULL) {
            *(u16 *)((u8 *)var_r1_6 + 0x36) = 4;
        }
        temp_r4_8 = sub_080289C0(0x40040, 0x78, 0x52);
        var_r1_7=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r2_7=0;
searchA:
        if (*var_r1_7 == temp_r4_8) goto foundA;
        var_r2_7++; var_r1_7=(s32 *)((u8 *)var_r1_7+0x70);
        if (var_r2_7<=14) goto searchA;
        sub_080003F0(); var_r2_8=0;
contA:
        if (var_r2_8 != NULL) {
            *(u16 *)((u8 *)var_r2_8 + 0x18) = 8;
            *(u16 *)((u8 *)var_r2_8 + 0x1A) = 0x10;
            *(s32 *)((u8 *)var_r2_8 + 0x3C) = (s32) (*(s32 *)((u8 *)var_r2_8 + 0x3C) | 0x10);
        }
        cbA=sub_080308B4;
        var_r1_8=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r2_9=0;
searchCbA:
        if (*var_r1_8 == temp_r4_8) goto foundCbA;
        var_r2_9++; var_r1_8=(s32 *)((u8 *)var_r1_8+0x70);
        if (var_r2_9<=14) goto searchCbA;
        sub_080003F0(); var_r0_3=0;
contCbA:
        if (var_r0_3) *(void (**)(void))((u8 *)var_r0_3+0x44)=cbA;
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_9 = sub_0805DF38(1,15,2,0,-1,0x1400F0);
        while (!sub_0805EEFC((void *)temp_r4_9)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        sub_0802939C(temp_r0_4, 0xD);
        sub_08028AAC(temp_r0_4, 0x78, 0xEA, 0x3C);
        var_r1_9 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
        var_r2_10 = 0;
loop_96:
        if (*var_r1_9 != temp_r0_4) {
            var_r2_10 += 1;
            var_r1_9 = (s32 *)((u8 *)var_r1_9 + 0x70);
            if (var_r2_10 > 0xEU) {
                sub_080003F0();
                var_r1_9 = NULL;
            } else {
                goto loop_96;
            }
        }
        if (var_r1_9 != NULL) {
            *(u16 *)((u8 *)var_r1_9 + 0x36) = 4;
        }
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_10 = sub_0805DF38(1,15,2,0,-1,0x1400F1);
        while (!sub_0805EEFC((void *)temp_r4_10)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
    } else {
        goto falseBranch;
foundB: var_r2_3=var_r1_3; goto contB;
foundCbB: var_r0_2=var_r1_4; goto contCbB;
falseBranch:
        px3=&out[6]; py3=&out[7];
        sp40 = &out[8]; py4=&out[9];
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4 = sub_0805DF38(1,15,2,0,-1,0x1400F2);
        while (!sub_0805EEFC((void *)temp_r4)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        temp_r8 = ((struct T42Cam *)&gUnk_03003170)->x;
        temp_r5_2 = ((struct T42Cam *)&gUnk_03003170)->y;
        var_r4_3 = 0; tx3.all=0; ty3.all=0x300000; 
        do {
            { register s32 *a asm("r0")=px3; s32 b=temp_r8; register s32 z asm("r3")=0; asm("" : "+r"(a), "+r"(b), "+r"(z)); sub_080659F4(a,b,z>>16,var_r4_3); }
            { register s32 *a asm("r0")=py3; register s32 b asm("r1")=temp_r5_2; register s32 z asm("r3")=ty3.all;  sub_080659F4(a,b,z>>16,var_r4_3); }
            t42_camera((s16)out[6], (s16)out[7]);
            sub_080003F0();
            var_r4_3 += 0x22;
        } while (var_r4_3 <= 0x400);
        var_r4_4 = 0x28;
    goto poll129;
    while (var_r4_4 != 0) {
    poll129:
        sub_080003F0();
        if (sub_080021A8()) break;
        var_r4_4--;

    }
        temp_r0_3 = sub_080289C0(0x36, 0x78, 0xFA);
        sub_0802939C(temp_r0_3, 0xE);
        sub_08028AAC(temp_r0_3, 0x78, 0x95, 0x3C);
        sub_0802939C(temp_r0_3, 4);
        { register s32 scratch asm("r3");
        
        temp_r7_2 = ((struct T42Cam *)&gUnk_03003170)->x;
        
        temp_r6 = ((struct T42Cam *)&gUnk_03003170)->y; }
        var_r4_5 = 0; tx4.all=0; ty4.all=0;
        do {
            sub_080659F4(sp40, (s32) temp_r7_2, tx4.h.hi, var_r4_5);
            sub_080659F4(py4, (s32) temp_r6, ty4.h.hi, var_r4_5);
            t42_camera((s16)out[8], (s16)out[9]);
            sub_080003F0();
            var_r4_5 += 0x22;
        } while (var_r4_5 <= 0x400);
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_2 = sub_0805DF38(1,15,2,0,-1,0x1400F3);
        while (!sub_0805EEFC((void *)temp_r4_2)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        var_r1_2 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
        var_r2 = 0;
loop_144:
        if (*var_r1_2 != sp38) {
            var_r2 += 1;
            var_r1_2 = (s32 *)((u8 *)var_r1_2 + 0x70);
            if (var_r2 > 0xEU) {
                sub_080003F0();
                var_r1_2 = NULL;
            } else {
                goto loop_144;
            }
        }
        if (var_r1_2 != NULL) {
            *(u16 *)((u8 *)var_r1_2 + 0x36) = 4;
        }
        temp_r4_3 = sub_080289C0(0x40040, 0x78, 0x52);
        var_r1_3=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r2_2=0;
searchB:
        if (*var_r1_3 == temp_r4_3) goto foundB;
        var_r2_2++; var_r1_3=(s32 *)((u8 *)var_r1_3+0x70);
        if (var_r2_2<=14) goto searchB;
        sub_080003F0(); var_r2_3=0;
contB:
        if (var_r2_3 != NULL) {
            *(u16 *)((u8 *)var_r2_3 + 0x18) = 8;
            *(u16 *)((u8 *)var_r2_3 + 0x1A) = 0x10;
            *(s32 *)((u8 *)var_r2_3 + 0x3C) = (s32) (*(s32 *)((u8 *)var_r2_3 + 0x3C) | 0x10);
        }
        cbB=sub_080308B4;
        var_r1_4=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r2_4=0;
searchCbB:
        if (*var_r1_4 == temp_r4_3) goto foundCbB;
        var_r2_4++; var_r1_4=(s32 *)((u8 *)var_r1_4+0x70);
        if (var_r2_4<=14) goto searchCbB;
        sub_080003F0(); var_r0_2=0;
contCbB:
        if (var_r0_2) *(void (**)(void))((u8 *)var_r0_2+0x44)=cbB;
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_4 = sub_0805DF38(1,15,2,0,-1,0x1400F4);
        while (!sub_0805EEFC((void *)temp_r4_4)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        sub_0802939C(temp_r0_3, 0xD);
        sub_08028AAC(temp_r0_3, 0x78, 0xEA, 0x3C);
        var_r1_5 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
        var_r2_5 = 0;
loop_174:
        if (*var_r1_5 != temp_r0_3) {
            var_r2_5 += 1;
            var_r1_5 = (s32 *)((u8 *)var_r1_5 + 0x70);
            if (var_r2_5 > 0xEU) {
                sub_080003F0();
                var_r1_5 = NULL;
            } else {
                goto loop_174;
            }
        }
        if (var_r1_5 != NULL) {
            *(u16 *)((u8 *)var_r1_5 + 0x36) = 4;
        }
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_5 = sub_0805DF38(1,15,2,0,-1,0x1400F5);
        while (!sub_0805EEFC((void *)temp_r4_5)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        }
    flagOne=4;
    if (sub_0800CE30() != 0) {
        var_r0_4 = (u8 *)gUnk_03005CF4 + 0x1BE;
    } else {
        var_r0_4 = (u8 *)gUnk_03005CF4 + 0x1B2;
    }
    *var_r0_4 = flagOne;
    stepFinal=34;
    temp_r6_3 = ((struct T42Cam *)&gUnk_03003170)->x;
    temp_r5_4 = ((struct T42Cam *)&gUnk_03003170)->y;
    var_r4_9 = 0; tx5.all=0; ty5.all=0;
    do {
        sub_080659F4(sp44, (s32) temp_r6_3, tx5.h.hi, var_r4_9);
        sub_080659F4(sp48, (s32) temp_r5_4, ty5.h.hi, var_r4_9);
        t42_camera((s16)out[10], (s16)out[11]);
        sub_080003F0();
        var_r4_9 += stepFinal;
    } while (var_r4_9 <= 0x400);
    temp_r2_3 = (struct Player *)((PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0);
    temp_r2_3->flags = (s32) (temp_r2_3->flags & ~1);
    sub_0800D108();
}

extern void t42b_camera(s32,s32) asm("sub_0800BB80");
struct T42bCam { u8 pad[0x80]; s16 x,y; };
extern void sub_08058F4C(void);
/* [StageActorProgressionDialogueSequence] Locks input, creates resource0x1003B and progression callback,
 * clears progression selector byte, positions player, enqueues flags and pans camera using interpolation
 * increments10/34. Byte+0x1B8/+0x1C4 bit6 chooses dialogs0x1400F6..FA orFB..FE, both create/move actor0x4002F
 * and passed actor with pose4. True branch moves saved actor and removes new actor, sets word+0x78/+0x80 bit4;
 * false branch leaves new actor with callback and sets byte+0x1B9/+0x1C5 bit0. Both set byte bit5 and
 * unlock.15-slot lookup failures yield and skip changes. */
void sub_08041030(s32 arg0, s32 arg1) {
    s32 out[12];
    s32 saved;
    s32 *p0,*p1,*p2,*p3,*p4,*p5,*p6;
    s32 actor;
    s32 *pxA, *pyA asm("r6");
    s32 *pxB, *pyB asm("r6");
    s32 lastStep;
    s32 step;
    register s32 one asm("r4"); s32 flag;
    union T42bFix { s32 all; struct { u16 lo; s16 hi; } h; };
    union T42bFix tx0,ty0,tx1,tx2,ty2,tx3,tx4,ty4,tx5,ty5;
    register union T42bFix ty1 asm("r10"),ty3 asm("r10");
    s16 *var_r0_4;
    s16 *var_r0_6;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r7;
    s32 temp_r7_2;
    register s32 temp_r8 asm("r8");
    register s32 temp_r8_2 asm("r8");
    register void (*cbInit)(void) asm("r5");
    s32 *var_r0;
    register void (*cbFinal)(void) asm("r4");
#if defined(REGION_USA) || defined(REGION_JP)
    register s32 rawPose asm("r1");
#else
    register s32 rawPose asm("r2");
#endif
    u16 poseVal;
    s32 *var_r0_3;
    s32 *var_r0_5;
    s32 *var_r0_7;
    s32 *var_r1;
    s32 *var_r1_2;
    s32 *var_r1_4;
    s32 *var_r1_5;
    s32 *var_r1_6;
    s32 *var_r1_7;
    s32 *var_r1_8;
    s32 *var_r2_2;
    s32 *var_r2_6;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    register s32 temp_r0_4 asm("r5");
    register s32 temp_r0_5 asm("r5");
    s32 temp_r4;
    s32 var_r1_3;
    s32 var_r4_11;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r4_5;
    s32 var_r4_8;
    s32 var_r4_9;
    u16 var_r4;
    u16 var_r4_10;
    u16 var_r4_12;
    u16 var_r4_13;
    u16 var_r4_4;
    u16 var_r4_6;
    u16 var_r4_7;
    u32 temp_r2_3;
    u32 temp_r2_4;
    u32 temp_r4_10;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r4_8;
    u32 temp_r4_9;
    u32 var_r2;
    u32 var_r2_3;
    u32 var_r2_4;
    u32 var_r2_5;
    u32 var_r2_7;
    u32 var_r3;
    u32 var_r3_2;
    u8 *var_r0_2;
    u8 *var_r2_8;
    u8 *var_r2_9;
    struct Player *temp_r2;
    struct Player *temp_r2_2;
    struct Player *temp_r2_5;

    actor=arg0;
    saved = arg1;
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
    temp_r2 = (struct Player *)((PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0);
    temp_r2->flags = (s32) (temp_r2->flags | 1);
#endif
    sub_0800D0F4();
    temp_r4 = sub_080289C0(0x1003B, 0x78, 0x52);
    var_r1 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    var_r2 = 0;
    p0 = &out[1];
loop_1:
    if (*var_r1==temp_r4) goto foundInit;
    var_r2++; var_r1=(s32 *)((u8 *)var_r1+0x70);
    if(var_r2<=14) goto loop_1;
    sub_080003F0(); var_r2_2=0;
contInit:
    if (var_r2_2 != NULL) {
        *(u16 *)((u8 *)var_r2_2 + 0x18) = 8;
        *(u16 *)((u8 *)var_r2_2 + 0x1A) = 0x10;
        *(s32 *)((u8 *)var_r2_2 + 0x3C) = (s32) (*(s32 *)((u8 *)var_r2_2 + 0x3C) | 0x10);
    }
    cbInit=sub_080308B4;
    var_r1_2=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r2_3=0;
loop_7:
    if (*var_r1_2==temp_r4) goto foundInitCb;
    var_r2_3++; var_r1_2=(s32 *)((u8 *)var_r1_2+0x70);
    if(var_r2_3<=14) goto loop_7;
    sub_080003F0(); var_r0=0;
contInitCb:
    if (var_r0) *(void (**)(void))((u8 *)var_r0+0x44)=cbInit;
    temp_r0 = sub_0800CE30();
    if (temp_r0 != 0) {
        *(u8 *)((u8 *)gUnk_03005CF4+0x1BE) = 0;
    } else {
        goto zeroFlag;
foundInitCb: var_r0=var_r1_2; goto contInitCb;
foundInit: var_r2_2=var_r1; goto contInit;
zeroFlag:
        *(u8 *)((u8 *)gUnk_03005CF4+0x1B2) = (s8) temp_r0;
    }
    switch (sub_080020F4()) {
    case 0: sub_08028AAC(0,0x6C,0x80,0); break;
    case 1: sub_08028AAC(0,0x84,0x80,0); break;
    case 2: sub_08028AAC(0,0x54,0x80,0); break;
    case 3: sub_08028AAC(0,0x9C,0x80,0); break;
    }
    sub_080290E4(0, 4);
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~2;
#else
    temp_r2_2 = (struct Player *)((PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0);
    temp_r2_2->flags = (s32) (temp_r2_2->flags & ~2);
#endif
    sub_08067D74();
    var_r4 = 2;
    goto poll31;
    while (var_r4 != 0) { poll31: sub_080003F0(); if(sub_080021A8()) break; var_r4--; }
    if (sub_0800CC98() == 0) {
        temp_r0_3 = sub_0801AB24();
        switch (temp_r0_3) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0) sub_080003F0();
    }
    step=10;
    temp_r6 = ((struct T42bCam *)&gUnk_03003170)->x;
    temp_r5 = ((struct T42bCam *)&gUnk_03003170)->y;
    var_r4_2 = 0; tx0.all=0; ty0.all=0xFFE80000;
    do {
        sub_080659F4(&out[0], (s32) temp_r6, tx0.h.hi, var_r4_2);
        sub_080659F4(p0, (s32) temp_r5, ty0.h.hi, var_r4_2);
        t42b_camera((s16)out[0], (s16)out[1]);
        sub_080003F0();
        var_r4_2 += step;
    } while (var_r4_2 <= 0x400);
    one=1;
    if (sub_0800CE30() != 0) {
        var_r0_2 = (u8 *)gUnk_03005CF4 + 0x1C4;
    } else {
        goto flagFalse;
foundPoseA: var_r0_5=var_r1_6; goto poseContA;
flagFalse:
        var_r0_2 = (u8 *)gUnk_03005CF4 + 0x1B8;
    }
    { s32 v=*var_r0_2;  flag=(v>>6)&one; }
    if (!flag) {
        pxA=&out[2]; pyA=&out[3];
        p1 = &out[4];
        p2 = &out[5];
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_7 = sub_0805DF38(1,15,2,0,-1,0x1400FB);
        while (!sub_0805EEFC((void *)temp_r4_7)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        temp_r8_2 = ((struct T42bCam *)&gUnk_03003170)->x;
        temp_r5_4 = ((struct T42bCam *)&gUnk_03003170)->y;
        var_r4_9 = 0; tx1.all=0; ty1.all=0x300000; 
        do {
            { register s32 *a asm("r0")=pxA; s32 b=temp_r8_2; register s32 z asm("r3")=0; asm("" : "+r"(a), "+r"(b), "+r"(z)); sub_080659F4(a,b,z>>16,var_r4_9); }
            { register s32 *a asm("r0")=pyA; register s32 b asm("r1")=temp_r5_4; register s32 z asm("r3")=ty1.all;  sub_080659F4(a,b,z>>16,var_r4_9); }
            t42b_camera((s16)out[2], (s16)out[3]);
            sub_080003F0();
            var_r4_9 += 0x22;
        } while (var_r4_9 <= 0x400);
        var_r4_10 = 0x28;
    goto poll67;
    while (var_r4_10 != 0) { poll67: sub_080003F0(); if(sub_080021A8()) break; var_r4_10--; }
        temp_r0_5 = sub_080289C0(0x4002F, 0x78, 0xFA);
        sub_0802939C(temp_r0_5, 8);
        sub_08028AAC(temp_r0_5, 0x78, 0x95, 0x3C);
        sub_0802939C(temp_r0_5, 0);
        { register s32 scratch asm("r3"); 
        temp_r7_2 = ((struct T42bCam *)&gUnk_03003170)->x;
        
        temp_r6_4 = ((struct T42bCam *)&gUnk_03003170)->y; }
        var_r4_11 = 0; tx2.all=0; ty2.all=0;
        do {
            sub_080659F4(p1, (s32) temp_r7_2, tx2.h.hi, var_r4_11);
            sub_080659F4(p2, (s32) temp_r6_4, ty2.h.hi, var_r4_11);
            t42b_camera((s16)out[4], (s16)out[5]);
            sub_080003F0();
            var_r4_11 += 0x22;
        } while (var_r4_11 <= 0x400);
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_8 = sub_0805DF38(1,15,2,0,-1,0x1400FC);
        while (!sub_0805EEFC((void *)temp_r4_8)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        sub_0802939C(actor, 1);
        sub_08028AAC(actor, 0x5D, 0x5E, 4);
        sub_0802939C(actor, 6);
        sub_08028AAC(actor, 0x32, 0x5E, 0x64);
        sub_0802939C(actor, 3);
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_9 = sub_0805DF38(1,15,2,0,-1,0x1400FD);
        while (!sub_0805EEFC((void *)temp_r4_9)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        var_r4_12 = 0x3C;
    goto poll94;
    while (var_r4_12 != 0) { poll94: sub_080003F0(); if(sub_080021A8()) break; var_r4_12--; }
        rawPose=actor; poseVal=4;
        if ((u32)actor > 0x100000U) {
            var_r1_6=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r3_2=0;
poseSearchA:
            if (*var_r1_6==rawPose) goto foundPoseA;
            var_r3_2++; var_r1_6=(s32 *)((u8 *)var_r1_6+0x70);
            if (var_r3_2<=14) goto poseSearchA;
            sub_080003F0(); var_r0_5=0;
poseContA:
            if (var_r0_5) { var_r0_6=(s16 *)((u8 *)var_r0_5+0x42); goto poseStoreA; }
        } else if (actor != 0) {
            rawPose=actor-1;
            if ((u32)rawPose<=4) {
                u8 **base=(u8 **)&gUnk_030056F4;
                s32 off=rawPose*ENEMY_SIZE;
                u8 *row;
                row=*base+off;
                sub_08019EB8(*(u16 *)(row+2),4);
            }
        } else {
            goto localPoseA;
foundActorA: var_r2_6=var_r1_7; goto contActorA;
foundActorCbA: var_r0_7=var_r1_8; goto contActorCbA;
localPoseA:
#ifdef REGION_JP
            { u32 index=sub_080020F4()*PLAYER_SIZE; s16 *alias; alias=(s16 *)(index+(u32)gUnk_03003CE0); var_r0_6=(s16 *)((u8 *)alias+PLAYER_FIELD(0x11E)); }
#else
            { s32 index=sub_080020F4(); u32 base; u8 *ptr; s32 offset;
            index*=PLAYER_SIZE; base=(u32)gUnk_03003CE0; index+=base; ptr=(u8 *)index; 
            offset=PLAYER_FIELD(0x11E); ptr+=offset; var_r0_6=(s16 *)ptr; }
#endif
poseStoreA:
            *var_r0_6=poseVal;
        }
        var_r4_13 = 0x3C;
    goto poll112;
    while (var_r4_13 != 0) { poll112: sub_080003F0(); if(sub_080021A8()) break; var_r4_13--; }
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_10 = sub_0805DF38(1,15,2,0,-1,0x1400FE);
        while (!sub_0805EEFC((void *)temp_r4_10)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        sub_0802939C(temp_r0_5, 8);
        sub_080290E4(temp_r0_5, 0);
        sub_08028AAC(temp_r0_5, 0xBE, 0x95, 0x3C);
        sub_0802939C(temp_r0_5, 0);
        sub_080290E4(temp_r0_5, 0);
        var_r1_7=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r2_5=0;
searchActorA:
        if (*var_r1_7==temp_r0_5) goto foundActorA;
        var_r2_5++; var_r1_7=(s32 *)((u8 *)var_r1_7+0x70);
        if (var_r2_5<=14) goto searchActorA;
        sub_080003F0(); var_r2_6=0;
contActorA:
        if (var_r2_6 != NULL) {
            *(u16 *)((u8 *)var_r2_6 + 0x18) = 8;
            *(u16 *)((u8 *)var_r2_6 + 0x1A) = 4;
            *(s32 *)((u8 *)var_r2_6 + 0x3C) = (s32) (*(s32 *)((u8 *)var_r2_6 + 0x3C) | 0x10);
        }
        cbFinal=sub_08058F4C;
        var_r1_8=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r2_7=0;
searchActorCbA:
        if (*var_r1_8==temp_r0_5) goto foundActorCbA;
        var_r2_7++; var_r1_8=(s32 *)((u8 *)var_r1_8+0x70);
        if (var_r2_7<=14) goto searchActorCbA;
        sub_080003F0(); var_r0_7=0;
contActorCbA:
        if (var_r0_7) *(void (**)(void))((u8 *)var_r0_7+0x44)=cbFinal;
        if (sub_0800CE30() != 0) { u8 *base=(u8 *)gUnk_03005CF4; s32 off=0x1C5; var_r2_8=base+off; }
        else { register u8 *base asm("r0")=(u8 *)gUnk_03005CF4; s32 off=0x1B9; var_r2_8=base+off; }
        { u8 *ptr=var_r2_8; u32 value=*ptr; u32 bits=1; bits |= value; *ptr=bits; }
        } else {
        goto branchTrue;
foundPoseB: var_r0_3=var_r1_4; goto poseContB;
branchTrue:
        pxB=&out[6]; pyB=&out[7];
        p3 = &out[8];
        p4 = &out[9];
        p5 = &out[10];
        p6 = &out[11];
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_2 = sub_0805DF38(1,15,2,0,-1,0x1400F6);
        while (!sub_0805EEFC((void *)temp_r4_2)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        temp_r8 = ((struct T42bCam *)&gUnk_03003170)->x;
        temp_r5_2 = ((struct T42bCam *)&gUnk_03003170)->y;
        var_r4_3 = 0; tx3.all=0; ty3.all=0x300000; 
        do {
            { register s32 *a asm("r0")=pxB; s32 b=temp_r8; register s32 z asm("r3")=0; asm("" : "+r"(a), "+r"(b), "+r"(z)); sub_080659F4(a,b,z>>16,var_r4_3); }
            { register s32 *a asm("r0")=pyB; register s32 b asm("r1")=temp_r5_2; register s32 z asm("r3")=ty3.all;  sub_080659F4(a,b,z>>16,var_r4_3); }
            t42b_camera((s16)out[6], (s16)out[7]);
            sub_080003F0();
            var_r4_3 += 0x22;
        } while (var_r4_3 <= 0x400);
        var_r4_4 = 0x28;
    goto poll157;
    while (var_r4_4 != 0) { poll157: sub_080003F0(); if(sub_080021A8()) break; var_r4_4--; }
        temp_r0_4 = sub_080289C0(0x4002F, 0x78, 0xFA);
        sub_0802939C(temp_r0_4, 8);
        sub_08028AAC(temp_r0_4, 0x78, 0x95, 0x3C);
        sub_0802939C(temp_r0_4, 0);
        { register s32 scratch asm("r3"); 
        temp_r7 = ((struct T42bCam *)&gUnk_03003170)->x;
        
        temp_r6_2 = ((struct T42bCam *)&gUnk_03003170)->y; }
        var_r4_5 = 0; tx4.all=0; ty4.all=0;
        do {
            sub_080659F4(p3, (s32) temp_r7, tx4.h.hi, var_r4_5);
            sub_080659F4(p4, (s32) temp_r6_2, ty4.h.hi, var_r4_5);
            t42b_camera((s16)out[8], (s16)out[9]);
            sub_080003F0();
            var_r4_5 += 0x22;
        } while (var_r4_5 <= 0x400);
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_3 = sub_0805DF38(1,15,2,0,-1,0x1400F7);
        while (!sub_0805EEFC((void *)temp_r4_3)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        sub_0802939C(actor, 1);
        sub_08028AAC(actor, 0x5D, 0x5E, 4);
        sub_0802939C(actor, 6);
        sub_08028AAC(actor, 0x32, 0x5E, 0x64);
        sub_0802939C(actor, 3);
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_4 = sub_0805DF38(1,15,2,0,-1,0x1400F8);
        while (!sub_0805EEFC((void *)temp_r4_4)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        var_r4_6 = 0x3C;
    goto poll184;
    while (var_r4_6 != 0) { poll184: sub_080003F0(); if(sub_080021A8()) break; var_r4_6--; }
        rawPose=actor; poseVal=4;
        if ((u32)rawPose > 0x100000U) {
            var_r1_4=(s32 *)((u8 *)gUnk_03005CF4+0x7A4); var_r3=0;
poseSearchB:
            if (*var_r1_4==rawPose) goto foundPoseB;
            var_r3++; var_r1_4=(s32 *)((u8 *)var_r1_4+0x70);
            if (var_r3<=14) goto poseSearchB;
            sub_080003F0(); var_r0_3=0;
poseContB:
            if (var_r0_3) { var_r0_4=(s16 *)((u8 *)var_r0_3+0x42); goto poseStoreB; }
        } else if (actor != 0) {
            rawPose=actor-1;
            if ((u32)rawPose<=4) {
                u8 **base=(u8 **)&gUnk_030056F4;
                s32 off=rawPose*ENEMY_SIZE;
                u8 *row;
                row=*base+off;
                sub_08019EB8(*(u16 *)(row+2),4);
            }
        } else {
#ifdef REGION_JP
            { u32 index=sub_080020F4()*PLAYER_SIZE; s16 *alias; alias=(s16 *)(index+(u32)gUnk_03003CE0); var_r0_4=(s16 *)((u8 *)alias+PLAYER_FIELD(0x11E)); }
#else
            { s32 index=sub_080020F4(); u32 base; u8 *ptr; s32 offset;
            index*=PLAYER_SIZE; base=(u32)gUnk_03003CE0; index+=base; ptr=(u8 *)index; 
            offset=PLAYER_FIELD(0x11E); ptr+=offset; var_r0_4=(s16 *)ptr; }
#endif
poseStoreB:
            *var_r0_4=poseVal;
        }
        var_r4_7 = 0x3C;
    goto poll200;
    while (var_r4_7 != 0) { poll200: sub_080003F0(); if(sub_080021A8()) break; var_r4_7--; }
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_5 = sub_0805DF38(1,15,2,0,-1,0x1400F9);
        while (!sub_0805EEFC((void *)temp_r4_5)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        sub_0802939C(saved, 8);
        sub_08028AAC(saved, 0xB0, 0x95, 0x28);
        sub_080290E4(saved, 2);
        sub_08028AAC(saved, 0x8C, 0x95, 0x1E);
        sub_0802939C(saved, 0);
        sub_080290E4(temp_r0_4, 6);
        while (sub_0805F184() != 0) sub_080003F0();
        while (sub_0805EF90() != 0) sub_080003F0();
        temp_r4_6 = sub_0805DF38(1,15,2,0,-1,0x1400FA);
        while (!sub_0805EEFC((void *)temp_r4_6)) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
        sub_0802939C(temp_r0_4, 8);
        sub_080290E4(temp_r0_4, 0);
        sub_08028AAC(temp_r0_4, 0x78, 0xEA, 0x3C);
        var_r1_5 = (s32 *)((u8 *)gUnk_03005CF4 + 0x7A4);
        var_r2_4 = 0;
loop_224:
        if (*var_r1_5 != temp_r0_4) {
            var_r2_4 += 1;
            var_r1_5 = (s32 *)((u8 *)var_r1_5 + 0x70);
            if (var_r2_4 > 0xEU) {
                sub_080003F0();
                var_r1_5 = NULL;
            } else {
                goto loop_224;
            }
        }
        if (var_r1_5 != NULL) {
            *(u16 *)((u8 *)var_r1_5 + 0x36) = 4;
        }
        lastStep=34;
        { register s32 scratch asm("r3"); asm("" : "=r"(scratch));
        temp_r6_3 = ((struct T42bCam *)&gUnk_03003170)->x;
        
        temp_r5_3 = ((struct T42bCam *)&gUnk_03003170)->y; }
        var_r4_8 = 0; tx5.all=0; ty5.all=0;
        do {
            sub_080659F4(p5, (s32) temp_r6_3, tx5.h.hi, var_r4_8);
            sub_080659F4(p6, (s32) temp_r5_3, ty5.h.hi, var_r4_8);
            t42b_camera((s16)out[10], (s16)out[11]);
            sub_080003F0();
            var_r4_8 += lastStep;
        } while (var_r4_8 <= 0x400);
        if (sub_0800CE30() != 0) {
            { u32 *ptr=(u32 *)((u8 *)gUnk_03005CF4+0x80); u32 bits=16; *ptr |= bits; }
        } else {
            { u32 *ptr=(u32 *)gUnk_03005CF4; u32 bits=16; ptr[0x78/4] |= bits; }
        }
        }
    if (sub_0800CE30() != 0) { u8 *base=(u8 *)gUnk_03005CF4; s32 off=0x1C5; var_r2_9=base+off; }
        else { register u8 *base asm("r0")=(u8 *)gUnk_03005CF4; s32 off=0x1B9; var_r2_9=base+off; }
        { u8 *ptr=var_r2_9; u32 value=*ptr; u32 bits=32; bits |= value; *ptr=bits; }
#ifdef REGION_JP
    ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
    temp_r2_5 = (struct Player *)((PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0);
    temp_r2_5->flags = (s32) (temp_r2_5->flags & ~1);
#endif
    sub_0800D108();
}

struct T43Slot1b7c { s32 id; u8 p04[0x14]; u16 f18,f1a; u8 p1c[0x1a]; u16 f36; u32 f38,f3c,f40; void (*f44)(void); u8 p48[0x28]; };
struct T43Tile1b7c { u8 pad[0x80]; s16 x,y; };
extern struct T43Tile1b7c t43_tile1b7c asm("gUnk_03003170");
extern void t43_bb801b7c(s32,s32) asm("sub_0800BB80");
s32 sub_0801AB24();                                 /* extern */
void sub_0801AB50(s32);                                /* extern */
void sub_0801AB90(s32);                                /* extern */
void sub_080290E4(s32, s32);                           /* extern */
void sub_080576A8();                                   /* extern */
extern void sub_080308B4(void);

static inline struct T43Slot1b7c *t43_find1b7c(s32 id) {
    struct T43Slot1b7c *p = (struct T43Slot1b7c *)((u8 *)gUnk_03005CF4 + 0x7A4);
    u32 i;
    for (i=0; i<=14; i++,p++) if (p->id == id) return p;
    sub_080003F0();
    return 0;
}
static inline void t43_schedule1b7c(s32 id) {
    switch (id) {
    case 0: sub_08028AAC(0,0x6C,0x80,0); break;
    case 1: sub_08028AAC(0,0x84,0x80,0); break;
    case 2: sub_08028AAC(0,0x54,0x80,0); break;
    case 3: sub_08028AAC(0,0x9C,0x80,0); break;
    }
}

static inline void t43_move1b7c(s16 step, s16 tx, s16 ty) {
 s32 a,b;
 s32 delta=step;
 s32 x=t43_tile1b7c.x;
 s32 y=t43_tile1b7c.y;
 s32 i;
 for(i=0;i<=0x400;i+=delta) {
  sub_080659F4(&a,x,tx,i);
  sub_080659F4(&b,y,ty,i);
  t43_bb801b7c((s16)a,(s16)b);
  sub_080003F0();
 }
}
static inline void t43_callback1b7c(s32 id, void (*cb)(void)) {
 struct T43Slot1b7c *p=t43_find1b7c(id);
 if (p != 0) p->f44=cb;
}
static inline void t43_flag1b7c(u8 *p, u32 mask) {
 u32 value = *(u32 *)(p+0x3c);
 u32 bits = mask;
 *(u32 *)(p+0x3c) = value | bits;
}
/* [ReplaceProgressionActorDialogueScene] Locks input, schedules multiplayer-dependent actor movement, sets
 * actor0 direction4, marks passed actor state4, creates/configures resource0x1003B with progression dialog
 * callback and clears selector byte+0x1B2/+0x1BE. Clears player flagbit1 and enqueues flags, waits2 signal1
 * waits, restores transition, interpolates camera to(0,-24) with increment10, shows cancellable0x1400FF,
 * returns camera with increment34 and unlocks. Actor lookup15-slot misses yield and skip writes. */
void sub_08041B7C(s32 arg0) {
    struct T43Slot1b7c *var_r1_2;
    struct T43Slot1b7c *var_r2_3;
    s32 temp_r0_2;
    s32 temp_r4;
    u16 var_r4;
    u32 temp_r4_2;
    u8 *temp_r2;
    u8 *temp_r2_2;
    u8 *temp_r2_3;

    temp_r2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) | 1);
    sub_0800D0F4();
    t43_schedule1b7c(sub_080020F4());
    sub_080290E4(0, 4);
    var_r1_2 = t43_find1b7c(arg0);
    if (var_r1_2 != 0) var_r1_2->f36 = 4;
    temp_r4 = sub_080289C0(0x1003B, 0x78, 0x52);
    var_r2_3 = t43_find1b7c(temp_r4);
    if (var_r2_3 != 0) {
        var_r2_3->f18 = 8; { register u32 value asm("r0") = 16; var_r2_3->f1a=value; } t43_flag1b7c((u8 *)var_r2_3,16);
    }
    t43_callback1b7c(temp_r4, sub_080308B4);
    {
        s32 selected = sub_0800CE30();
        if (selected != 0) *((u8 *)gUnk_03005CF4+0x1BE)=0;
        else *((u8 *)gUnk_03005CF4+0x1B2)=selected;
    }
    temp_r2_2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) & ~2);
    sub_08067D74();
    var_r4 = 2;
    while (var_r4 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4--;
    }
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0) sub_080003F0();
    }
    t43_move1b7c(10,0,-24);
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4_2 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x1400FFU);
    while (sub_0805EEFC((void *)temp_r4_2) == 0) {
        if (sub_0800CDF8() != 0) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    t43_move1b7c(34,0,0);
    temp_r2_3 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) &= ~1;
    sub_0800D108();
}
struct T43Tile { u8 pad[0x80]; s16 x,y; };
extern struct T43Tile t43_tile asm("gUnk_03003170");
extern void t43_bb80(s32, s32) asm("sub_0800BB80");
s32 sub_0801AB24();                                 /* extern */
void sub_0801AB50(s32);                                /* extern */
void sub_0801AB90(s32);                                /* extern */
void sub_080290E4(s32, s32);                           /* extern */
void sub_080576A8();                                   /* extern */

static inline void t43_schedule1e8c(s32 id) {
 switch(id) {
 case 0: sub_08028AAC(0,0x6C,0x80,0); break;
 case 1: sub_08028AAC(0,0x84,0x80,0); break;
 case 2: sub_08028AAC(0,0x54,0x80,0); break;
 case 3: sub_08028AAC(0,0x9C,0x80,0); break;
 }
}
static inline void t43_move1e8c(s16 step, s16 tx, s16 ty) {
 s32 a,b;
 s32 delta=step;
 s32 x=t43_tile.x;
 s32 y=t43_tile.y;
 s32 i;
 for(i=0;i<=0x400;i+=delta) {
  sub_080659F4(&a,x,tx,i);
  sub_080659F4(&b,y,ty,i);
  t43_bb80((s16)a,(s16)b);
  sub_080003F0();
 }
}
/* [PanCameraDialogue256] Locks input, schedules player-dependent actor movement, sets actor0 direction4,
 * clears player flag bit1 and calls sub_08067D74. Waits2 ticks, restores screen, pans to(0,-24) using
 * interpolation increment10 through a0..1024 loop, displays cancellable0x140100, pans back using increment34
 * through the same interpolation range, then clears player bit0 and unlocks. */
void sub_08041E8C(void) {
    s32 temp_r0_2;
    u16 var_r4;
    u32 temp_r4;
    u8 *temp_r2;
    u8 *temp_r2_2;
    u8 *temp_r2_3;

    temp_r2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) | 1);
    sub_0800D0F4();
    t43_schedule1e8c(sub_080020F4());
    sub_080290E4(0, 4);
    temp_r2_2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) & ~2);
    sub_08067D74();
    var_r4 = 2;
    while (var_r4 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4--;
    }
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0) sub_080003F0();
    }
    t43_move1e8c(10,0,-24);
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x140100);
    while (sub_0805EEFC((void *)temp_r4) == 0) {
        if (sub_0800CDF8() != 0) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    t43_move1e8c(34,0,0);
    temp_r2_3 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) & ~1);
    sub_0800D108();
}
struct T43Tile20c8 { u8 pad[0x80]; s16 x,y; };
extern struct T43Tile20c8 t43_tile20c8 asm("gUnk_03003170");
extern void t43_bb8020c8(s32, s32) asm("sub_0800BB80");
s32 sub_0801AB24();                                 /* extern */
void sub_0801AB50(s32);                                /* extern */
void sub_0801AB90(s32);                                /* extern */
void sub_080290E4(s32, s32);                           /* extern */
void sub_080576A8();                                   /* extern */

static inline void t43_move20c8(s16 step, s16 tx, s16 ty) {
 s32 a,b;
 s32 delta=step;
 s32 x=t43_tile20c8.x;
 s32 y=t43_tile20c8.y;
 s32 i;
 for(i=0;i<=0x400;i+=delta) {
  sub_080659F4(&a,x,tx,i);
  sub_080659F4(&b,y,ty,i);
  t43_bb8020c8((s16)a,(s16)b);
  sub_080003F0();
 }
}
static inline u8 *t43_select20c8(void) {
 if (sub_0800CE30() != 0) return (u8 *)gUnk_03005CF4 + 0x1C4;
 return (u8 *)gUnk_03005CF4 + 0x1B8;
}
static inline s32 t43_test20c8(void) {
 register u32 one asm("r4") = 1;
 s32 value = *t43_select20c8();
 return (value >> 7) & one;
}
/* [PanCameraPairedProgressDialogs] Locks player/input, positions actor0 by player index, clears player
 * flagbit1 and restores transition after a two-tick interruptible wait. Pans to(0,-24) using interpolation
 * step10, shows cancellable140102 when progression byte1B8/1C4 bit7 is set or140101 otherwise, pans back using
 * step34, then clears both locks. */
void sub_080420C8(void) {
    s32 temp_r0_2;
    u16 var_r4;
    u32 temp_r4;
    u8 *temp_r2;
    u8 *temp_r2_2;
    u8 *temp_r2_3;

    temp_r2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) | 1);
    sub_0800D0F4();
    switch (sub_080020F4()) {
    case 0: sub_08028AAC(0,0x6C,0x80,0); break;
    case 1: sub_08028AAC(0,0x84,0x80,0); break;
    case 2: sub_08028AAC(0,0x54,0x80,0); break;
    case 3: sub_08028AAC(0,0x9C,0x80,0); break;
    }
    sub_080290E4(0, 4);
    temp_r2_2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) & ~2);
    sub_08067D74();
    var_r4 = 2;
    while (var_r4 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4--;
    }
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0) sub_080003F0();
    }
    t43_move20c8(10,0,-24);
    if (t43_test20c8()) {
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x140102);
    while (sub_0805EEFC((void *)temp_r4) == 0) {
        if (sub_0800CDF8() != 0) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    } else {
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x140101);
    while (sub_0805EEFC((void *)temp_r4) == 0) {
        if (sub_0800CDF8() != 0) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    }
    t43_move20c8(34,0,0);
    temp_r2_3 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) & ~1);
    sub_0800D108();
}
struct T43Tile2390 { u8 pad[0x80]; s16 x,y; };
extern struct T43Tile2390 t43_tile2390 asm("gUnk_03003170");
extern void t43_bb802390(s32, s32) asm("sub_0800BB80");
s32 sub_0801AB24();                                 /* extern */
void sub_0801AB50(s32);                                /* extern */
void sub_0801AB90(s32);                                /* extern */
void sub_080290E4(s32, s32);                           /* extern */
void sub_080576A8();                                   /* extern */

static inline void t43_schedule2390(s32 id) {
 switch(id) {
 case 0: sub_08028AAC(0,0x6C,0x80,0); break;
 case 1: sub_08028AAC(0,0x84,0x80,0); break;
 case 2: sub_08028AAC(0,0x54,0x80,0); break;
 case 3: sub_08028AAC(0,0x9C,0x80,0); break;
 }
}
static inline void t43_move2390(s16 step, s16 tx, s16 ty) {
 s32 a,b;
 s32 delta=step;
 s32 x=t43_tile2390.x;
 s32 y=t43_tile2390.y;
 s32 i;
 for(i=0;i<=0x400;i+=delta) {
  sub_080659F4(&a,x,tx,i);
  sub_080659F4(&b,y,ty,i);
  t43_bb802390((s16)a,(s16)b);
  sub_080003F0();
 }
}
/* [PanCameraDialogue259] Locks input, schedules player-dependent actor movement, sets actor0 direction4,
 * clears player flag bit1 and calls sub_08067D74. Waits2 ticks, restores screen, pans to(0,-24) using
 * interpolation increment10 through a0..1024 loop, displays cancellable0x140103, pans back using increment34
 * through the same interpolation range, then clears player bit0 and unlocks. */
void sub_08042390(void) {
    s32 temp_r0_2;
    u16 var_r4;
    u32 temp_r4;
    u8 *temp_r2;
    u8 *temp_r2_2;
    u8 *temp_r2_3;

    temp_r2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) | 1);
    sub_0800D0F4();
    t43_schedule2390(sub_080020F4());
    sub_080290E4(0, 4);
    temp_r2_2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) & ~2);
    sub_08067D74();
    var_r4 = 2;
    while (var_r4 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4--;
    }
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0) sub_080003F0();
    }
    t43_move2390(10,0,-24);
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x140103);
    while (sub_0805EEFC((void *)temp_r4) == 0) {
        if (sub_0800CDF8() != 0) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    t43_move2390(34,0,0);
    temp_r2_3 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) & ~1);
    sub_0800D108();
}
struct T43Slot25cc { s32 id; u8 p04[0x14]; u16 f18,f1a; u8 p1c[0x1a]; u16 f36; u32 f38,f3c,f40; void (*f44)(void); u8 p48[0x28]; };
struct T43Tile25cc { u8 pad[0x80]; s16 x,y; };
extern struct T43Tile25cc t43_tile25cc asm("gUnk_03003170");
extern void t43_bb8025cc(s32,s32) asm("sub_0800BB80");
s32 sub_0801AB24();                                 /* extern */
void sub_0801AB50(s32);                                /* extern */
void sub_0801AB90(s32);                                /* extern */
void sub_080290E4(s32, s32);                           /* extern */
void sub_080576A8();                                   /* extern */
extern void sub_080308B4(void);

static inline struct T43Slot25cc *t43_find25cc(s32 id) {
    struct T43Slot25cc *p = (struct T43Slot25cc *)((u8 *)gUnk_03005CF4 + 0x7A4);
    u32 i;
    for (i=0; i<=14; i++,p++) if (p->id == id) return p;
    sub_080003F0();
    return 0;
}
static inline void t43_schedule25cc(s32 id) {
    switch (id) {
    case 0: sub_08028AAC(0,0x6C,0x80,0); break;
    case 1: sub_08028AAC(0,0x84,0x80,0); break;
    case 2: sub_08028AAC(0,0x54,0x80,0); break;
    case 3: sub_08028AAC(0,0x9C,0x80,0); break;
    }
}

static inline void t43_move25cc(s16 step, s16 tx, s16 ty) {
 s32 a,b;
 s32 delta=step;
 s32 x=t43_tile25cc.x;
 s32 y=t43_tile25cc.y;
 s32 i;
 for(i=0;i<=0x400;i+=delta) {
  sub_080659F4(&a,x,tx,i);
  sub_080659F4(&b,y,ty,i);
  t43_bb8025cc((s16)a,(s16)b);
  sub_080003F0();
 }
}
static inline void t43_callback25cc(s32 id, void (*cb)(void)) {
 struct T43Slot25cc *p=t43_find25cc(id);
 if (p != 0) p->f44=cb;
}
static inline void t43_flag25cc(u8 *p, u32 mask) {
 u32 value = *(u32 *)(p+0x3c);
 u32 bits = mask;
 *(u32 *)(p+0x3c) = value | bits;
}
static inline u8 *t43_select25cc(void) {
 if (sub_0800CE30() != 0) return (u8 *)gUnk_03005CF4+0x1BE;
 return (u8 *)gUnk_03005CF4+0x1B2;
}
/* [ReplaceObjectAfterDialogue] Sets player flag1, positions local player by local index, updates facing/flag2
 * and transition state, pans camera and shows messages0x140104/105. Marks input object for removal, creates
 * kind0x2003C with callback308B4 and dimensions8/16 when found, restores camera, writes selected state2 and
 * clears player flag1/input helper. Missing lookups skip writes; dialog abort closes only current message. */
void sub_080425CC(s32 arg0) {
    struct T43Slot25cc *var_r1_2;
    struct T43Slot25cc *var_r2_3;
    s32 temp_r0_2;
    s32 temp_r4;
    u16 var_r4;
    u32 temp_r4_2;
    u8 *temp_r2;
    u8 *temp_r2_2;
    u8 *temp_r2_3;

    temp_r2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) | 1);
    sub_0800D0F4();
    t43_schedule25cc(sub_080020F4());
    sub_080290E4(0, 4);
    temp_r2_2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) & ~2);
    sub_08067D74();
    var_r4 = 2;
    while (var_r4 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4--;
    }
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0) sub_080003F0();
    }
    t43_move25cc(10,0,-24);
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4_2 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x140104U);
    while (sub_0805EEFC((void *)temp_r4_2) == 0) {
        if (sub_0800CDF8() != 0) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    var_r1_2 = t43_find25cc(arg0);
    if (var_r1_2 != 0) var_r1_2->f36 = 4;
    temp_r4 = sub_080289C0(0x2003C, 0x78, 0x52);
    var_r2_3 = t43_find25cc(temp_r4);
    if (var_r2_3 != 0) {
        var_r2_3->f18 = 8; { register u32 value asm("r0") = 16; var_r2_3->f1a=value; } t43_flag25cc((u8 *)var_r2_3,16);
    }
    t43_callback25cc(temp_r4, sub_080308B4);
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4_2 = sub_0805DF38(1U, 0xFU, 2U, 0U, -1, 0x140105U);
    while (sub_0805EEFC((void *)temp_r4_2) == 0) {
        if (sub_0800CDF8() != 0) { sub_0805EFBC(); break; }
        sub_080003F0();
    }
    t43_move25cc(34,0,0);
    { register u32 value asm("r4")=2; *t43_select25cc()=value; }
    temp_r2_3 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) &= ~1;
    sub_0800D108();
}
struct T43Slot2938 { s32 id; u8 p04[0x14]; u16 f18,f1a; u8 p1c[0x1a]; u16 f36; u32 f38,f3c,f40; void (*f44)(void); u8 p48[0x28]; };
struct T43Tile2938 { u8 pad[0x80]; s16 x,y; };
extern struct T43Tile2938 t43_tile2938 asm("gUnk_03003170");
extern void t43_bb802938(s32,s32) asm("sub_0800BB80");
s32 sub_0801AB24();                                 /* extern */
void sub_0801AB50(s32);                                /* extern */
void sub_0801AB90(s32);                                /* extern */
void sub_080290E4(s32, s32);                           /* extern */
void sub_080576A8();                                   /* extern */
extern void sub_080308B4(void);

static inline struct T43Slot2938 *t43_find2938(s32 id) {
    struct T43Slot2938 *p = (struct T43Slot2938 *)((u8 *)gUnk_03005CF4 + 0x7A4);
    u32 i;
    for (i=0; i<=14; i++,p++) if (p->id == id) return p;
    sub_080003F0();
    return 0;
}
static inline void t43_schedule2938(s32 id) {
    switch (id) {
    case 0: sub_08028AAC(0,0x6C,0x80,0); break;
    case 1: sub_08028AAC(0,0x84,0x80,0); break;
    case 2: sub_08028AAC(0,0x54,0x80,0); break;
    case 3: sub_08028AAC(0,0x9C,0x80,0); break;
    }
}

static inline void t43_move2938(s16 step, s16 tx, s16 ty) {
 s32 a,b;
 s32 delta=step;
 s32 x=t43_tile2938.x;
 s32 y=t43_tile2938.y;
 s32 i;
 for(i=0;i<=0x400;i+=delta) {
  sub_080659F4(&a,x,tx,i);
  sub_080659F4(&b,y,ty,i);
  t43_bb802938((s16)a,(s16)b);
  sub_080003F0();
 }
}
static inline void t43_callback2938(s32 id, void (*cb)(void)) {
 struct T43Slot2938 *p=t43_find2938(id);
 if (p != 0) p->f44=cb;
}
static inline void t43_flag2938(u8 *p, u32 mask) {
 u32 value = *(u32 *)(p+0x3c);
 u32 bits = mask;
 *(u32 *)(p+0x3c) = value | bits;
}
static inline u8 *t43_select2938(void) {
 if (sub_0800CE30() != 0) return (u8 *)gUnk_03005CF4+0x1BE;
 return (u8 *)gUnk_03005CF4+0x1B2;
}
/* [ReplaceActor3ADialogue262] Locks input, schedules player-dependent actor placement, sets actor0 direction4,
 * marks passed actor matching slot state4, creates actor0x3A at(120,82), configures slot extents8/16 and
 * flag16, assigns sub_080308B4 callback, sets progression byte1, clears player flag bit1, waits2 ticks,
 * restores transition, pans(0,-24), shows0x140106. Returns with player flag bit0 and input lock still set; no
 * cleanup here. */
void sub_08042938(s32 arg0) {
    struct T43Slot2938 *var_r0;
    struct T43Slot2938 *var_r1_2;
    struct T43Slot2938 *var_r1_3;
    struct T43Slot2938 *var_r1_4;
    struct T43Slot2938 *var_r2_3;
    s32 temp_r0_2;
    s32 temp_r4;
    s8 *var_r0_2;
    u16 var_r4;
    u32 temp_r4_2;
    u8 *temp_r2;
    u8 *temp_r2_2;

    temp_r2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) | 1);
    sub_0800D0F4();
    t43_schedule2938(sub_080020F4());
    sub_080290E4(0, 4);
    var_r1_2 = t43_find2938(arg0);
    if (var_r1_2 != 0) var_r1_2->f36 = 4;
    temp_r4 = sub_080289C0(0x3A, 0x78, 0x52);
    var_r2_3 = t43_find2938(temp_r4);
    if (var_r2_3 != 0) {
        var_r2_3->f18 = 8; { register u32 value asm("r0") = 16; var_r2_3->f1a=value; } t43_flag2938((u8 *)var_r2_3,16);
    }
    t43_callback2938(temp_r4, sub_080308B4);
    { register u32 value asm("r4") = 1; *t43_select2938() = value; }
    temp_r2_2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) & ~2);
    sub_08067D74();
    var_r4 = 2;
    while (var_r4 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4--;
    }
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
        while (sub_0801AAE0() == 0) sub_080003F0();
    }
    t43_move2938(10,0,-24);
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4_2 = sub_0805DF38(1U, 0xFU, 2U, 0U, 0x2D, 0x140106U);
    while (sub_0805EEFC((void *)temp_r4_2) == 0) sub_080003F0();
}
struct T43Task2bb0 { u32 f0,f4,f8; void (*fc)(void); u8 *f10; u32 f14,f18,f1c; u8 *f20; u32 f24; };
struct T43Slot2bb0 { s32 id; u8 p04[0x14]; u16 f18,f1a; u8 p1c[0x1a]; u16 f36; u32 f38,f3c,f40; void (*f44)(void); u8 p48[0x28]; };
struct T43Tile2bb0 { u8 pad[0x80]; s16 x,y; };
extern struct T43Tile2bb0 t43_tile2bb0 asm("gUnk_03003170");
extern void t43_bb802bb0(s32,s32) asm("sub_0800BB80");
s32 sub_0801AB24();                                 /* extern */
void sub_0801AB50(s32);                                /* extern */
void sub_0801AB90(s32);                                /* extern */
void sub_080290E4(s32, s32);                           /* extern */
void sub_080576A8();                                   /* extern */
extern void sub_080308B4(void);

static inline struct T43Slot2bb0 *t43_find2bb0(s32 id) {
    struct T43Slot2bb0 *p = (struct T43Slot2bb0 *)((u8 *)(u8 *)gUnk_03005CF4 + 0x7A4);
    u32 i;
    for (i=0; i<=14; i++,p++) if (p->id == id) return p;
    sub_080003F0();
    return 0;
}
static inline void t43_move2bb0(s16 step, s16 tx, s16 ty) {
 s32 a,b;
 s32 delta=step;
 s32 x=t43_tile2bb0.x;
 s32 y=t43_tile2bb0.y;
 s32 i;
 for(i=0;i<=0x400;i+=delta) {
  sub_080659F4(&a,x,tx,i);
  sub_080659F4(&b,y,ty,i);
  t43_bb802bb0((s16)a,(s16)b);
  sub_080003F0();
 }
}
static inline void t43_callback2bb0(s32 id, void (*cb)(void)) {
 struct T43Slot2bb0 *p=t43_find2bb0(id);
 if (p != 0) p->f44=cb;
}
static inline void t43_flag2bb0(u8 *p, u32 mask) {
 u32 value = *(u32 *)(p+0x3c);
 register u32 bits asm("r1") = mask;
 *(u32 *)(p+0x3c) = value | bits;
}
s32 sub_0801A664(s32, s32);                           /* extern */
void sub_0801AA34(s32);                                /* extern */
void sub_0801AA8C(s32);                                /* extern */
s32 sub_0801AB24();                                 /* extern */
void sub_0801AB50(s32);                                /* extern */
void sub_0801AB90(s32);                                /* extern */
void sub_080290E4(s32, s32);                           /* extern */
void sub_0802939C(s32, s32);                           /* extern */
void sub_080576A8();                                   /* extern */
extern void sub_080435C4(void);
extern void sub_08043664(void);
extern void sub_08043A4C(void);
extern void sub_08043B20(void);
extern void sub_08043BF4(void);
extern void sub_08043CC8(void);
extern void sub_08043D9C(void);
extern void sub_08043E70(void);
extern void sub_08043F44(void);
extern void sub_08044018(void);
extern void sub_080440EC(void);
extern void sub_080441C0(void);
extern void sub_08044318(void);
extern void sub_080443EC(void);

static inline void t43_music2bb0(u32 track) {
 gUnk_03005CF8=track;
 if (!(gUnk_030027D0 & 0x20)) sub_08006CB4(track);
}
static inline u8 *t43_select2bb0(u32 a,u32 b) {
 if (sub_0800CE30() != 0) return (u8 *)gUnk_03005CF4+a;
 return (u8 *)gUnk_03005CF4+b;
}
static inline void t43_clear2bb0(u8 *p, u32 bits) { *p &= ~bits; }
static inline s32 t43_byte2bb0(u8 *p) { return *p; }
static inline void t43_finish2bb0(s32 arg) {
 register s32 index asm("r1") = arg;
 asm("" : "+r"(index));
 if(index != 0) {
  sub_0805EFBC();
  do { sub_080003F0(); } while(sub_0805F184() != 0);
 }
}
static inline s32 t43_testBit22bb0(s32 value, u32 one) {
 s32 shifted;
 register s32 input asm("r0")=value;
 register u32 mask asm("r0");
 /* Preserve the signed extraction input; emits no CPU instruction. */
 
 shifted=input >> 2;
 mask=one;
 return shifted & mask;
}
static inline s32 t43_testBit42bb0(s32 value, u32 one) {
 s32 shifted;
 register s32 input asm("r0")=value;
 /* Preserve the signed extraction input; emits no CPU instruction. */
 
 shifted=input >> 4;
 return shifted & one;
}
static inline s32 t43_cond2bb0(void) {
 return t43_testBit22bb0(*t43_select2bb0(0x1C5,0x1B9),1);
}
static inline void t43_task2bb0(void (*callback)(void)) {
 struct T43Task2bb0 *p=(struct T43Task2bb0 *)((u8 *)gUnk_03005CF4+0xE34);
 u32 i;
 u8 *mem;
 i=0;
 goto check;
next:
 i++; p++;
check:
 if(i>29) return;
 if(sub_08000470((u32)p) != 0) goto next;
 while((p->f20=mem=sub_08001494(0x400)) == 0) sub_080003F0();
 p->f8=60; p->fc=callback; p->f10=mem+0x3fc; p->f24=0;
 sub_08000274((u32)p,0);
}
/* [StagePairedActorDialogueScene] Resets scene camera mode, starts song0x189 and creates/configures
 * resources0x20/0x1F/0x13/0xA/0x3A with callbacks. Locks player, positions by multiplayer index, enqueues
 * flags, restores transition and pans camera to(0,-24). Clears progression byte+0x1BA/+0x1C6 bit4,
 * shows0x140206, fades then creates additional
 * resources0x9000C/0xD/0x36/0x40007/0x50008/0x30006/0xF-or0x14000F and two0x41 actors. Binds callbacks
 * via15-slot lookups, starts boundary task via30 slots with retry allocation, restores camera and unlocks.
 * Then waits until byte bit4 is set; other players close dialog on completion. No timeout; full pool can skip
 * monitor. */
void sub_08042BB0(void) {
    struct T43Slot2bb0 *var_r2_11;
    struct T43Slot2bb0 *var_r2_14;
    struct T43Slot2bb0 *var_r2_18;
    struct T43Slot2bb0 *var_r2_21;
    struct T43Slot2bb0 *var_r2_24;
    struct T43Slot2bb0 *var_r2_27;
    struct T43Slot2bb0 *var_r2_2;
    struct T43Slot2bb0 *var_r2_30;
    struct T43Slot2bb0 *var_r2_33;
    struct T43Slot2bb0 *var_r2_36;
    struct T43Slot2bb0 *var_r2_39;
    struct T43Slot2bb0 *var_r2_5;
    struct T43Slot2bb0 *var_r2_8;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r4_10;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_13;
    s32 temp_r4_14;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_7;
    s32 temp_r4_8;
    s32 temp_r4_9;
    register s32 var_r0_13 asm("r0");
    u16 var_r4;
    u16 var_r4_2;
    u16 var_r4_3;
    u16 var_r4_5;
    u16 var_r4_8;
    u32 temp_r4_6;
    u8 *temp_r2;
    u8 *temp_r2_2;
    u8 *temp_r2_3;

    sub_0800CF90();
    var_r4 = 1;
    while (var_r4 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4--;
    }
    sub_0801A664(0, 2);
    var_r4_2 = 1;
    while (var_r4_2 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4_2--;
    }
    t43_music2bb0(0x189);
    temp_r4 = sub_080289C0(0x20, 0x5D, 0x52);
    var_r2_2 = t43_find2bb0(temp_r4);
    if (var_r2_2 != NULL) {
        var_r2_2->f18 = 8;
        var_r2_2->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_2, 0x10);
    }
    t43_callback2bb0(temp_r4, sub_08043A4C);
    temp_r4_2 = sub_080289C0(0x1F, 0x93, 0x52);
    var_r2_5 = t43_find2bb0(temp_r4_2);
    if (var_r2_5 != NULL) {
        var_r2_5->f18 = 8;
        var_r2_5->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_5, 0x10);
    }
    t43_callback2bb0(temp_r4_2, sub_08043B20);
    temp_r4_3 = sub_080289C0(0x13, 0xA0, 0x64);
    var_r2_8 = t43_find2bb0(temp_r4_3);
    if (var_r2_8 != NULL) {
        var_r2_8->f18 = 8;
        var_r2_8->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_8, 0x10);
    }
    t43_callback2bb0(temp_r4_3, sub_08043BF4);
    temp_r4_4 = sub_080289C0(0xA, 0x48, 0x64);
    var_r2_11 = t43_find2bb0(temp_r4_4);
    if (var_r2_11 != NULL) {
        var_r2_11->f18 = 8;
        var_r2_11->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_11, 0x10);
    }
    t43_callback2bb0(temp_r4_4, sub_08043CC8);
    temp_r4_5 = sub_080289C0(0x3A, 0x78, 0x52);
    var_r2_14 = t43_find2bb0(temp_r4_5);
    if (var_r2_14 != NULL) {
        var_r2_14->f18 = 8;
        var_r2_14->f1a = 0x10;
        t43_flag2bb0((u8 *)var_r2_14, 0x10);
    }
    t43_callback2bb0(temp_r4_5, sub_080443EC);
    temp_r2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2 + PLAYER_FIELD(0x30)) | 1);
    sub_0800D0F4();
    { register s32 index asm("r1")=sub_080020F4();
    switch (index) {
    case 0: sub_08028AAC(0,0x6C,0x90,0); break;
    case 1: sub_08028AAC(0,0x84,0x90,0); break;
    case 2: sub_08028AAC(0,0x54,0x90,0); break;
    case 3: sub_08028AAC(0,0x9C,0x90,0); break;
    }
    }
    sub_080290E4(0, 4);
    temp_r2_2 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_2 + PLAYER_FIELD(0x30)) & ~2);
    sub_08067D74();
    var_r4_3 = 2;
    while (var_r4_3 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4_3--;
    }
    if (sub_0800CC98() == 0) {
        temp_r0_2 = sub_0801AB24();
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            sub_080576A8();
            break;
        case 1:                                     /* switch 2 */
            sub_0801AB50(6);
            break;
        case 2:                                     /* switch 2 */
            sub_0801AB90(6);
            break;
        }
    while (sub_0801AAE0() == 0) sub_080003F0();
    }
    t43_move2bb0(10,0,-24);
    t43_clear2bb0(t43_select2bb0(0x1C6,0x1BA),16);
    while (sub_0805F184() != 0) sub_080003F0();
    while (sub_0805EF90() != 0) sub_080003F0();
    temp_r4_6 = sub_0805DF38(1U, 0xFU, 2U, 0U, 45, 0x140206);
    while (sub_0805EEFC((void *) temp_r4_6) == 0) sub_080003F0();
    sub_0801AA8C(0x1E);
    while (sub_0801AAE0() == 0) sub_080003F0();
    var_r4_5 = 0x1E;
    while (var_r4_5 != 0) {
        sub_080003F0();
        if (sub_080021A8() != 0) break;
        var_r4_5--;
    }
    temp_r4_7 = sub_080289C0(0x9000C, 0xA0, 0x7C);
    var_r2_18 = t43_find2bb0(temp_r4_7);
    if (var_r2_18 != NULL) {
        var_r2_18->f18 = 8;
        var_r2_18->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_18, 0x10);
    }
    t43_callback2bb0(temp_r4_7, sub_08043D9C);
    temp_r4_8 = sub_080289C0(0xD, 0xB0, 0x7C);
    var_r2_21 = t43_find2bb0(temp_r4_8);
    if (var_r2_21 != NULL) {
        var_r2_21->f18 = 8;
        var_r2_21->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_21, 0x10);
    }
    t43_callback2bb0(temp_r4_8, sub_08043E70);
    temp_r4_9 = sub_080289C0(0x36, 0x54, 0x78);
    var_r2_24 = t43_find2bb0(temp_r4_9);
    if (var_r2_24 != NULL) {
        var_r2_24->f18 = 8;
        var_r2_24->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_24, 0x10);
    }
    t43_callback2bb0(temp_r4_9, sub_08044318);
    temp_r4_10 = sub_080289C0(0x40007, 0x38, 0x80);
    var_r2_27 = t43_find2bb0(temp_r4_10);
    if (var_r2_27 != NULL) {
        var_r2_27->f18 = 8;
        var_r2_27->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_27, 0x10);
    }
    t43_callback2bb0(temp_r4_10, sub_08044018);
    temp_r4_11 = sub_080289C0(0x50008, 0x48, 0x80);
    var_r2_30 = t43_find2bb0(temp_r4_11);
    if (var_r2_30 != NULL) {
        var_r2_30->f18 = 8;
        var_r2_30->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_30, 0x10);
    }
    t43_callback2bb0(temp_r4_11, sub_080440EC);
    temp_r4_12 = sub_080289C0(0x30006, 0x40, 0x74);
    var_r2_33 = t43_find2bb0(temp_r4_12);
    if (var_r2_33 != NULL) {
        var_r2_33->f18 = 8;
        var_r2_33->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_33, 0x10);
    }
    t43_callback2bb0(temp_r4_12, sub_08043F44);
    if (t43_cond2bb0()) var_r0_13=0x14000F;
    else var_r0_13=15;
    temp_r4_13 = sub_080289C0(var_r0_13, 0x94, 0x76);
    var_r2_36 = t43_find2bb0(temp_r4_13);
    if (var_r2_36 != NULL) {
        var_r2_36->f18 = 8;
        var_r2_36->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_36, 0x10);
    }
    t43_callback2bb0(temp_r4_13, sub_080441C0);
    temp_r4_14 = sub_080289C0(0x41, 0x78, 0xC8);
    var_r2_39 = t43_find2bb0(temp_r4_14);
    if (var_r2_39 != NULL) {
        var_r2_39->f18 = 8;
        var_r2_39->f1a = 4;
        t43_flag2bb0((u8 *)var_r2_39, 0x10);
    }
    t43_callback2bb0(temp_r4_14, sub_08043664);
    sub_0802939C(temp_r4_14, 4);
    sub_080289C0(0x41, 0x78, 0xC4);
    sub_0801AA34(0x1E);
    while (sub_0801AAE0() == 0) sub_080003F0();
    t43_move2bb0(34,0,0);
    t43_task2bb0(sub_080435C4);
    temp_r2_3 = (PLAYER_SIZE * sub_080020F4()) + (u8 *)gUnk_03003CE0;
    *(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) = (s32) (*(s32 *)(temp_r2_3 + PLAYER_FIELD(0x30)) & ~1);
    sub_0800D108();
    {
        u32 *base = (u32 *)&gUnk_03005CF4;
        register u32 one asm("r5") = 1;
        register s32 result asm("r1");
        do {
            var_r4_8 = 1;
            while (var_r4_8 != 0) {
                sub_080003F0();
                if (sub_080021A8() != 0) break;
                var_r4_8--;
            }
            {
                u8 *p;
                s32 value;
                s32 bits;
                if (sub_0800CE30() != 0) p=(u8 *)*base+0x1C6;
                else p=(u8 *)*base+0x1BA;
                value=t43_byte2bb0(p);
                result=t43_testBit42bb0(value,one);
            }
        } while (!result);
    }
    t43_finish2bb0(sub_080020F4());
}
extern u8 players35C4[] asm("gUnk_03003CE0");
extern u8 heights35C4[] asm("gUnk_03003D70");
struct Pos35C4 { s32 x, y; };
extern s32 move35C4(void *, void *, void *, void *) asm("sub_08021FE0");
/* [TaskSnapPlayerToHeight237] Initializes player point size0 and target Q8 position120/240. */
#ifdef REGION_JP
void sub_080435C4(void)
{
    long long bits40;
    u8 *base;
    struct Pos35C4 position;
    s32 state;
    u32 config;
    u8 *player;
    u32 modeMask = 0xFFFF;
    register struct Pos35C4 *pos asm("r8");
    u8 *heights;
    s32 *statePtr;
    u32 *configPtr;

    base = players35C4;
    bits40 = 0x40;
    heights = base + PLAYER_FIELD(0x90);
    pos = &position;
    statePtr = &state;
    configPtr = &config;
loop:
    state = 0;
    position.x = 0x7800;
    { s32 c = 0xF000; long long t; asm("" : "+r"(c)); t = c; pos->y = t; }
    {
        u32 value = config;
        register u32 tmp asm("r2");
        register u32 mode asm("r1");
        value &= 0xFFFF0000;
        tmp = bits40;
        value |= tmp;
        mode = 8 << 16;
        tmp = modeMask;
        value &= tmp;
        value |= mode;
        config = value;
    }
    player = (u8 *)(sub_080020F4() * PLAYER_SIZE + (u32)base);
    while (move35C4(player + PLAYER_FIELD(0x8C), &position, statePtr, configPtr) == 0)
        sub_080003F0();
    sub_08028D98(0, 0, (s16)(0xED - (*(s32 *)(heights + sub_080020F4() * PLAYER_SIZE) >> 8)), 0);
    goto loop;
}
#else
void sub_080435C4(void)
{
    struct Pos35C4 position;
    s32 state;
    u32 config;
    u8 *player;
    u32 idMask = 0xFFFF0000;
    u32 modeMask = 0xFFFF;
    u8 *heights;
    struct Pos35C4 *pos;
    s32 *statePtr;
    u32 *configPtr;

    {
        u8 *base = heights35C4;
        heights = base;
    }
    pos = &position;
    statePtr = &state;
    configPtr = &config;
loop:
    state = 0;
    position.x = 0x7800;
    pos->y = 0xF000;
    {
        u32 value = config;
        register u32 tmp asm("r2");
        register u32 mode asm("r1");
        value &= idMask;
        tmp = 0x40;
        value |= tmp;
        mode = 8 << 16;
        tmp = modeMask;
        value &= tmp;
        value |= mode;
        config = value;
    }
    player = players35C4 + sub_080020F4() * PLAYER_SIZE;
    while (move35C4(player + PLAYER_FIELD(0x8C), &position, statePtr, configPtr) == 0)
        sub_080003F0();
    sub_08028D98(0, 0, (s16)(0xED - (*(s32 *)(heights + sub_080020F4() * PLAYER_SIZE) >> 8)), 0);
    goto loop;
}
#endif
void callback5990C44(u32) asm("sub_0805990C");
void reaction4385044(void) asm("sub_08043850");
extern u8 *state44 asm("gUnk_03005CF4");
extern u8 players44[] asm("gUnk_03003CE0");
void sub_08043664_ptr(void *) asm("sub_08043664");
/* [ChooseDialogue519ActorSequence] Locks local player and input. If progression byte +0x1BA/+0x1C6 bit4 is
 * clear, local player0 is asked choice0x140207; nonzero choice queues sub_0805990C(28), shows
 * cancellable0x140208 and queues sub_08043850 with argument; zero shows0x140209. Other players show0x14020A.
 * Unlocks even when gate already set; queue completion is not awaited. */
void sub_08043664_ptr(void *arg0)
{
    u8 *player;
    s32 offset;
    u8 *flag;
    u32 flags;
    s32 stride;
    s32 index;
    u8 *playerFirst;
    s32 one;
    s32 raw;
    u32 message,id;
    index=sub_080020F4();
#ifdef REGION_JP
    stride=index*PLAYER_SIZE;
#else
    stride=PLAYER_SIZE;
    stride*=index;
#endif
    playerFirst=players44+stride;
    flags=*(u32 *)(playerFirst+PLAYER_FIELD(0x30));
    one=1;
    flags|=one;
    *(u32 *)(playerFirst+PLAYER_FIELD(0x30))=flags;
    sub_0800D0F4();
    if(sub_0800CE30()) flag=state44+0x1C6;
    else flag=state44+0x1BA;
    raw=*flag;
    
    offset=raw>>4;
    offset&=one;
    if(!offset) {
        if(sub_080020F4()==0) {
            while(sub_0805F184())sub_080003F0();
            message=sub_0805DF38(1,15,2,0,-2,0x140207);
            while(!sub_0805EEFC((void *)message))sub_080003F0();
            if(sub_0805EF14((void *)message)) {
                sub_08068070((u32)callback5990C44,0x1C);
                id=0x140208;
                while(sub_0805F184())sub_080003F0();
                while(sub_0805EF90())sub_080003F0();
                message=sub_0805DF38(1,15,2,0,-1,id);
                while(!sub_0805EEFC((void *)message)) {
                    if(sub_0800CDF8()){sub_0805EFBC();break;}
                    sub_080003F0();
                }
                sub_08068820((void *)reaction4385044,arg0,NULL);
            } else {
                while(sub_0805F184())sub_080003F0();
                while(sub_0805EF90())sub_080003F0();
                message=sub_0805DF38(1,15,2,0,-1,0x140209);
                while(!sub_0805EEFC((void *)message)) {
                    if(sub_0800CDF8()){sub_0805EFBC();break;}
                    sub_080003F0();
                }
            }
        } else {
            while(sub_0805F184())sub_080003F0();
            while(sub_0805EF90())sub_080003F0();
            message=sub_0805DF38(1,15,2,0,-1,0x14020A);
            while(!sub_0805EEFC((void *)message)) {
                if(sub_0800CDF8()){sub_0805EFBC();break;}
                sub_080003F0();
            }
        }
    }
    player=players44+PLAYER_SIZE*sub_080020F4();
    *(u32 *)(player+PLAYER_FIELD(0x30))&=~1;
    sub_0800D108();
}
extern u8 *state44 asm("gUnk_03005CF4");
extern u8 players44[] asm("gUnk_03003CE0");
extern u8 *records44 asm("gUnk_030056F4");
static inline u32 t44_findActor(void)
{
    register u8 *slot asm("r1")=state44+0x7A4;
    u32 i;
    for(i=0;i<15;i++,slot+=0x70)
        if (((1<<i)&*(u32 *)(state44+0x54)) && *(u32 *)(slot+4)==0x41) return *(u32 *)slot;
    return 0;
}
static inline u8 *t44_findSlot(u32 actor)
{
    u8 *slot=state44+0x7A4;
    u32 i;
    for(i=0;i<15;i++,slot+=0x70)
        if(*(u32 *)slot==actor) return slot;
    sub_080003F0();
    return NULL;
}
static inline void t44_markActor(u32 actor)
{
    u8 *slot;
    u32 record;
#if defined(REGION_USA) || defined(REGION_JP)
    register u32 key asm("r1")=actor;
#else
    register u32 key asm("r2")=actor;
#endif
    u16 one=1;
    if(actor>0x100000U) {
        slot=t44_findSlot(key);
        if(slot)*(u16 *)(slot+0x42)=one;
    } else if(actor) {
        record=actor-1;
        if(record<=4){u8 **address=(u8 **)&records44; u32 off=record*ENEMY_SIZE; u8 *entry=*address; entry+=off; sub_08019EB8(*(u16 *)(entry+2),1);}
    } else {
#ifdef REGION_JP
        JP_SET_LOCAL_PLAYER_U16(players44, PLAYER_FIELD(0x11E), one)
#else
        u8 *player=players44+PLAYER_SIZE*sub_080020F4();
        *(u16 *)(player+PLAYER_FIELD(0x11E))=one;
#endif
    }
}
/* [RunActor41TimedAnimationSequence] Finds first active actor resource0x41 among15 slots (returns handle0 if
 * absent). Finds actor through t44_findActor, applies direction/animation sequence with
 * waits30,60,60,60,30,10,60,250; marks actor, sets states6 then7 around last wait and invokes sub_0802A7DC.
 * Finally sets local player flag bit0 and calls sub_0800D0F4; intentionally ends with input locked. */
void sub_08043850(void)
{
    u8 *player;
    u32 actor;
    u16 timer;
    actor=t44_findActor();
    sub_08029174(actor,2);
    for(timer=30;timer!=0;timer--){sub_080003F0();if(sub_080021A8())break;}
    sub_0802939C(actor,1);
    for(timer=60;timer!=0;timer--){sub_080003F0();if(sub_080021A8())break;}
    sub_08029174(actor,2);
    for(timer=60;timer!=0;timer--){sub_080003F0();if(sub_080021A8())break;}
    sub_0802939C(actor,3);
    for(timer=60;timer!=0;timer--){sub_080003F0();if(sub_080021A8())break;}
    sub_08029174(actor,2);
    for(timer=30;timer!=0;timer--){sub_080003F0();if(sub_080021A8())break;}
    sub_08029174(actor,4);
    for(timer=10;timer!=0;timer--){sub_080003F0();if(sub_080021A8())break;}
    sub_08029174(actor,5);
    for(timer=60;timer!=0;timer--){sub_080003F0();if(sub_080021A8())break;}
    t44_markActor(actor);
    sub_0802926C(actor,6);
    for(timer=250;timer!=0;timer--){sub_080003F0();if(sub_080021A8())break;}
    sub_0802926C(actor,7);
    sub_0802A7DC();
    player=players44+PLAYER_SIZE*sub_080020F4();
    *(u32 *)(player+PLAYER_FIELD(0x30))|=1;
    sub_0800D0F4();
}
extern u8 *state44 asm("gUnk_03005CF4");
extern u8 players44[] asm("gUnk_03003CE0");
/* [ShowEventGatedMessage523] Chooses advanced+0x1C6 or normal+0x1BA and tests bit4, equivalent to event28 in
 * banks+0x1C3/+0x1B7. */
void sub_08043A4C(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x14020B);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowEventGatedMessage524] Selects advanced+0x1C6 or normal+0x1BA, tests bit4: persistent event28, without
 * changing it. */
void sub_08043B20(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x14020C);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowEventGatedMessage525] Selects advanced+0x1C6 or normal+0x1BA, tests bit4: persistent event28, without
 * changing it. */
void sub_08043BF4(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x14020D);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowEventGatedMessage526] Selects advanced+0x1C6 or normal+0x1BA, tests bit4: persistent event28, without
 * changing it. */
void sub_08043CC8(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x14020E);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowEventGatedMessage527] Selects advanced+0x1C6 or normal+0x1BA, tests bit4: persistent event28, without
 * changing it. */
void sub_08043D9C(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x14020F);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowEventGatedMessage528] Selects advanced+0x1C6 or normal+0x1BA, tests bit4: persistent event28, without
 * changing it. */
void sub_08043E70(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x140210);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowEventGatedMessage531] Selects advanced+0x1C6 or normal+0x1BA and tests bit4, equivalent to event28 in
 * persistent banks. */
void sub_08043F44(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x140213);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowEventGatedMessage532] Selects advanced+0x1C6 or normal+0x1BA and tests bit4, equivalent to event28 in
 * persistent banks. */
void sub_08044018(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x140214);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowEventGatedMessage533] Selects advanced+0x1C6 or normal+0x1BA and tests bit4, equivalent to event28 in
 * persistent banks. */
void sub_080440EC(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x140215);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
/* [ShowDialogue529Or530] Returns if progression byte +0x1BA/+0x1C6 bit4 is set. Otherwise locks local player
 * and scene input, selects message 0x140211 when +0x1B9/+0x1C5 bit2 is set or 0x140212 otherwise; waits with
 * cancellation support and clears both locks. It does not set the tested progression bits. */
void sub_080441C0(void)
{
    u8 *flag;
    u8 *player;
    u8 *playerFirst;
    u32 flags;
    u32 message;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    s32 raw;
    s32 stride;
    s32 index;
    s32 one2;
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit != 0) return;
    index = sub_080020F4();
#ifdef REGION_JP
    stride = index * PLAYER_SIZE;
#else
    stride = PLAYER_SIZE;
    stride *= index;
#endif
    playerFirst = players44 + stride;
    flags = *(u32 *)(playerFirst + PLAYER_FIELD(0x30));
    one2 = 1;
    flags |= one2;
    *(u32 *)(playerFirst + PLAYER_FIELD(0x30)) = flags;
    sub_0800D0F4();
    if (sub_0800CE30())
        flag = state44 + 0x1C5;
    else
        flag = state44 + 0x1B9;
    raw = *flag;
    
    bit = raw >> 2;
    bit &= one2;
    if (bit != 0) {
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x140211);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
    } else {
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x140212);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
    }
    
#ifdef REGION_JP
((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
offset = sub_080020F4();
    multiplier = PLAYER_SIZE;
    offset *= multiplier;
    player = players44 + offset;
    *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif

    sub_0800D108();
}
/* [ShowEventGatedMessage534] Selects advanced+0x1C6 or normal+0x1BA and tests bit4, equivalent to event28 in
 * persistent banks. */
void sub_08044318(void)
{
    u8 *flag;
    u32 message;
    u8 *player;
    register s32 offset asm("r2");
    s32 multiplier;
    s32 bit;
    register s32 one asm("r0");
    register s32 raw asm("r0");
    if (sub_0800CE30())
        flag = state44 + 0x1C6;
    else
        flag = state44 + 0x1BA;
    raw = *flag;
    
    bit = raw >> 4;
    one = 1;
    bit &= one;
    if (bit == 0) {
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags |= 1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) |= 1;
#endif
        sub_0800D0F4();
        while (sub_0805F184()) sub_080003F0();
        while (sub_0805EF90()) sub_080003F0();
        message = sub_0805DF38(1, 15, 2, 0, -1, 0x140216);
        while (sub_0805EEFC((void *)message) == 0) {
            if (sub_0800CDF8()) { sub_0805EFBC(); break; }
            sub_080003F0();
        }
#ifdef REGION_JP
        ((struct Player *)(u8 *)gUnk_03003CE0)[sub_080020F4()].flags &= ~1;
#else
        offset = sub_080020F4();
        multiplier = PLAYER_SIZE;
        offset *= multiplier;
        player = players44 + offset;
        *(u32 *)(player + PLAYER_FIELD(0x30)) &= ~1;
#endif
        sub_0800D108();
    }
}
