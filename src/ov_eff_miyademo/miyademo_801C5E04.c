#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_BG_PRD_READ = 0x100,   /* s file number */
    EFC_BG_PRD_OPEN = 0x101,   /* s file number */
};

typedef struct {
    u32 next, name;
    u32 type : 6;
    u32 inFile : 1;
    u32 pointer : 1;
    u32 owner : 6;
    u32 rest : 18;
} ResourceHead;
typedef struct MemBlock {
    struct MemBlock *next;
    u32 prev;
} MemBlock;
typedef struct {
    u8 pad0[0x4];
    u8 letter;
} ScriptName;
typedef struct {
    s32 next, name;
    union { struct { u32 k : 6; u32 n : 8; u32 sz : 17; u32 f31 : 1; } a; struct { u32 k : 6; u32 b : 2; u32 pk : 6; u32 r : 18; } b; } u;
    s32 o[1];
} GroundFileHead;
typedef struct {
    s32 magic, flags, size;
} TimHead;

extern s32 gSemaphore;
extern u8 gFramesStop;
extern s32 gPacketReserve;
extern u8 gTimeShifterNow;
extern GroundFileHead *gResources;
extern s32 gPacketBufferSize;
extern u8 *gPacketBuffers[2];
extern s32 gPacketBufferNow;
extern s32 gPacketsBefore[2];
extern u8 *gPacketStart;
extern ResourceHead *gSmallGround; /* the ground without what the demo doesn't need */
extern s32 gGroundLoads;
extern s32 gGroundsShown;
extern s16 gGroundNumbers[];
extern u8 gEffectCommands[];
extern MemBlock *gGroundBlock;
extern ScriptName *gCameraScripts[];
extern u8 *gBigPacketBuffer; /* all the memory that is free */
extern ResourceHead *gPacketBuffersBefore[2];
extern s32 gPacketBefore;
extern s32 gPacketEndBefore;
extern s32 gPacketStartBefore;
extern s32 gPacketSizeBefore;
extern s32 gPacketsKept[2];
extern u8 gTimeShifterBefore;
extern s32 gPacketNumberBefore;
extern s32 gGroundNext;
s32 VSync(s32);
void *toolsAlloc(s32);
s32 timelineIsRunning(s32);
void flashMask0(s32, s32, s32, s32, s32);
void cameraScriptStartRes(ScriptName *);
void timLoad(void *);
void packetBufferUse(s32);
void memShrink(GroundFileHead *, s32);
s32 memLargest();
void resourceUnuse(GroundFileHead *);
ResourceHead *resourceWrap(s32, u32, s32);
void soundPlayData(s32, s32, s32, s32);
void modelFileToPointers(s32);
TimHead *modelCreate(TimHead *, s32, s32);
void modelFree(TimHead *);
s32 groundMake(TimHead *, s32);

static __inline__ s32 timSize(TimHead *o);
void groundFileShrink(GroundFileHead *a);
void resourceLoadNow(Resource *res);
void groundFileLoadNow(ResourceHead *file);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    s32 n, m;
    TimHead *o;
    s32 cnt, n2;
    ResourceHead *h, *h1;
    ScriptName *q;

    switch (mode) {
    case EFC_BG_PRD_READ:
        fileSetDirectory(6);
        fileLoad(gGroundNumbers[gGroundNext++ % 9] + 0x12, gPacketBuffersBefore[0], 0);
        *(u8 *)&gGroundLoads = 1;
        break;
    case EFC_BG_PRD_OPEN:
        if (*(u8 *)&gGroundLoads == 0) {
            break;
        }
        *(u8 *)&gGroundLoads = 0;
        filesWait(0);
        fileClose(gGroundFile);
        memFree(gGroundFile);
        gGroundBlock = (MemBlock *)((u8 *)gGroundFile - 8);
        gGroundBlock = gGroundBlock->next;
        n = memSize(gPacketBuffersBefore[0]);
        memFree(gPacketBuffersBefore[0]);
        memAllocAt(n, gPacketBuffersBefore[0]);
        fileOpen((Resource *)gPacketBuffersBefore[0]);
        groundFileLoadNow(gPacketBuffersBefore[0]);
        groundFileShrink((GroundFileHead *)gPacketBuffersBefore[0]);
        fileClose((Resource *)gPacketBuffersBefore[0]);
        m = memSize(gPacketBuffersBefore[0]);
        memAllocAt(m, gGroundFile);
        memcpy(gGroundFile, gPacketBuffersBefore[0], m);
        memFree(gPacketBuffersBefore[0]);
        memAllocAt(n, gPacketBuffersBefore[0]);
        fileOpen(gGroundFile);
        fileUseAll(gGroundFile);
        fileDropAfterDraw(gGroundFile);
        if (gSmallGround != 0) {
            modelFileToPointers((s32)resourceData((Resource *)gSmallGround));
            o = modelCreate(resourceData((Resource *)gSmallGround), 0, 1);
            h1 = resourceWrap(0x13, gSmallGround->name, groundMake(o, 0));
            h1->owner = ((ResourceHead *)gGroundFile)->type;
            modelFree(o);
            memFree(gSmallGround);
        }
        fileMakeAll(gGroundFile);
        if (gGroundsShown < 5) {
            q = (ScriptName *)fileFindResource(0x16, 0, ((ResourceHead *)gGroundFile)->type);
            if (q != 0) {
                soundPlayData((s32)resourceData((Resource *)q), 0x100, 0x80, 0x7F);
            }
            q = 0;
            cnt = 0;
            while ((q = (ScriptName *)fileFindNextResource((Resource *)q, 0xC, 0, ((ResourceHead *)gGroundFile)->type)) != 0) {
                if (q->letter == 0x69) {
                    gCameraScripts[cnt] = q;
                    cnt++;
                }
            }
            if (cnt != 0) {
                cameraScriptStartRes(gCameraScripts[rand() % cnt]);
            }
        }
        if (gGroundsShown++ < 5) {
            timelineStartByName(0x6179696D);
        }
        h = (ResourceHead *)((((gGroundBlock->prev & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n2 = memSize(h);
        if ((u32)n2 >= 0x11) {
            h = (ResourceHead *)memAllocAt(n2, h);
            memClear(h, 0xC);
            resourceInit((Resource *)h);
            h->name = 0x6C6C6966;
            h->type = 7;
            h->pointer = 1;
            resourceAdd((Resource *)h, 0);
            h->owner = ((ResourceHead *)gGroundFile)->type;
        }
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* The size of a TIM picture, with its palette if it has one. */
static __inline__ s32 timSize(TimHead *o) { if (o->flags & 8) { return ((TimHead *)((s32)o + o->size))->size + o->size + 8; } return o->size + 8; }

/* Drop the pictures and sounds that have been loaded from the end of the file; the ground model is copied first. */
void groundFileShrink(GroundFileHead *a) {
    GroundFileHead *l = 0;
    GroundFileHead *r = 0;
    GroundFileHead *p, *q;
    TimHead *o;
    u8 k2;
    s32 i, n, sz, len;
    s32 *op;

    DrawSync(0);
    n = a->u.a.n;
    op = &a->o[n - 1];
    for (i = n; i != 0; i--) {
        p = (GroundFileHead *)(*op-- + (s32)a);
        if (p->u.a.k == 0x12) {
            r = (GroundFileHead *)(gSmallGround = memAlloc(p->u.a.sz * 4 + 0xC, 1, 1));
            memcpy(r, p, p->u.a.sz * 4 + 0xC);
        }
        if (p->u.a.k == 4 || p->u.a.k == 0x12 || p->u.a.k == 5) {
            resourceUnuse(p);
            l = p;
            if (gDevMachine != 0 && (k2 = l->u.a.k) == 4) {
                o = resourceData((Resource *)l);
                len = timSize(o) + 0xC;
                q = toolsAlloc(len);
                memcpy(q, p, len);
                resourceAdd((Resource *)q, (Resource *)a);
            }
        } else {
            n = i;
            break;
        }
    }
    a->u.a.n = n;
    if (l != 0) {
        memShrink(a, (s32)l - (s32)a);
    }
}

/* Send the pictures and sounds of a resource to their memory. */
void resourceLoadNow(Resource *res) {
    switch (res->flags & 0x3F) {
    case 4:
        timLoad(resourceData(res));
        break;
    case 5:
        instrumentsLoad(resourceData(res), 1);
        break;
    case 8:
        imagesLoad(resourceData(res), 0, 0, 0, 0, 0, 0);
        break;
    case 0:
    case 1:
    case 0x24:
        break;
    }
}

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gNameBgPrdOpen);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gNoDefaults);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gLabelsBgPrdRead);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gTypesBgPrdRead);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gNameBgPrdRead);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gSmallGround);

s32 gGroundLoads RODATA = 0;

s32 gGroundsShown RODATA = 0;

s16 gGroundNumbers[10] RODATA = {0xD, 0xE, 0xF, 0x16, 0x17, 0x1F, 0x27, 0x3F, 0x40, 0};

/* Load the pictures and sounds of the file at once. */
void groundFileLoadNow(ResourceHead *file) {
    Resource *res;

    res = (Resource *)gResources;
    if (res != NULL) {
        do {
            if (((res->flags >> 8) & 0x3F) == file->type) {
                resourceLoadNow(res);
            }
            res = res->next;
        } while (res != NULL);
    }
}

/* Start: take the largest free block of memory for the packets of the drawing and remember the usual one. */
void programStart(void) {
    s32 n, f, q;
    u8 b;
    s32 unused[2];

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    semaphoreUp();
    gPauseAllowed = 0;
    gGroundNext = rand();
    gFramesStop = 1;
    n = memLargest() & ~7;
    gBigPacketBuffer = memAlloc(n, 1, 1);
    DrawSync(0);
    VSync(0);
    n >>= 1;
    b = *(volatile u8 *)&gTimeShifterNow;
    *(volatile u8 *)&gTimeShifterNow = 0;
    f = *(volatile s32 *)&gPacketBufferSize;
    q = gPacketBufferNow;
    *(volatile s32 *)&gPacketBufferSize = n;
    gPacketBefore = (s32)gPacket;
    gPacketEndBefore = (s32)gPacketEnd;
    gPacketBuffersBefore[0] = (ResourceHead *)gPacketBuffers[0];
    gPacketBuffersBefore[1] = (ResourceHead *)gPacketBuffers[1];
    gPacketsKept[0] = gPacketsBefore[0];
    gPacketsKept[1] = gPacketsBefore[1];
    gPacketStartBefore = (s32)gPacketStart;
    gPacketSizeBefore = f;
    gTimeShifterBefore = b;
    gPacketNumberBefore = q;
    gPacketBuffers[0] = gBigPacketBuffer;
    gPacketBuffers[1] = gBigPacketBuffer + n;
    gPacket = gBigPacketBuffer;
    gPacketStart = gBigPacketBuffer;
    gPacketEnd = gBigPacketBuffer + n - gPacketReserve - 0x800;
    packetBufferUse(q);
}

/* Every frame: once the timeline has ended and the other packet buffer is in use, the script may go on. */
void programFrame(void) {
    if (!(timelineIsRunning(0) & 0xFF) && (gSemaphore == 1) && (gPacketBufferNow != gPacketNumberBefore)) {
        semaphoreDown();
    }
}

/* End: give back the big block of memory, use the old packet memory again and show everybody who is not hidden for
 * another reason. */
void programEnd(void) {
    BattleChar *who;
    Actor *actor;
    s32 i;

    toolsRemoveCommands(gEffectCommands);
    DrawSync(0);
    VSync(2);
    memFree(gBigPacketBuffer);
    gPacket = (u8 *)gPacketBefore;
    gPacketEnd = (u8 *)gPacketEndBefore;
    gPacketBuffers[0] = (u8 *)gPacketBuffersBefore[0];
    gPacketBuffers[1] = (u8 *)gPacketBuffersBefore[1];
    gPacketsBefore[0] = gPacketsKept[0];
    gPacketsBefore[1] = gPacketsKept[1];
    gPacketStart = (u8 *)gPacketStartBefore;
    gPacketBufferSize = gPacketSizeBefore;
    gTimeShifterNow = gTimeShifterBefore;
    packetBufferUse(gPacketBufferNow);
    DrawSync(0);
    VSync(2);
    gFramesStop = 0;
    i = 0;
    while ((who = lookupChar(i++)) != 0) {
        actor = who->actor;
        if (!((who->flags >> 8) & 1)) {
            actorClearFlags(actor, ACTOR_HIDDEN);
        }
    }
    flashMask0(0, 0, 0, 2, 0x3C);
    gPauseAllowed = 1;
}

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gEffectCommands);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gGroundBlock);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gCameraScripts);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gBigPacketBuffer);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gPacketBuffersBefore);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gPacketBefore);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gPacketEndBefore);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gPacketStartBefore);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gPacketSizeBefore);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gPacketsKept);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gTimeShifterBefore);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gPacketNumberBefore);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", gGroundNext);
