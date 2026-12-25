#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C69C8, see
 * docs/effect_commands.md). */
enum {
    EFC_BG_PRD_READ = 0x100,   /* s file number */
    EFC_BG_PRD_OPEN = 0x101,   /* s file number */
};

typedef struct {
    u32 w0, w4;
    u32 f0 : 6;
    u32 f6 : 1;
    u32 f7 : 1;
    u32 f8 : 6;
    u32 f14 : 18;
} Hd;
typedef struct Nd {
    struct Nd *next;
    u32 w4;
} Nd;
typedef struct {
    u8 pad0[0x4];
    u8 b4;
} Ob;
typedef struct {
    s32 w0, w4;
    union { struct { u32 k : 6; u32 n : 8; u32 sz : 17; u32 f31 : 1; } a; struct { u32 k : 6; u32 b : 2; u32 pk : 6; u32 r : 18; } b; } u;
    s32 o[1];
} Nh;
typedef struct {
    s32 w0, w4, w8;
} Hd2;

extern s32 gSemaphore;
extern u8 gFramesStop;
extern s32 gPacketReserve;
extern u8 gTimeShifterNow;
extern Nh *gResources;
extern s32 gPacketBufferSize;
extern u8 *gPacketBuffers[2];
extern s32 gPacketBufferNow;
extern s32 gPacketsBefore[2];
extern u8 *gPacketStart;
extern Hd *D_801C69A4;
extern s32 D_801C69AC;
extern s32 D_801C69B0;
extern s16 D_801C69B4[];
extern u8 D_801C69C8[];
extern Nd *D_801C6A10;
extern Ob *D_801C6A20[];
extern u8 *D_801C6A40;
extern Hd *D_801C6A48;
extern s32 D_801C6A50;
extern s32 D_801C6A54;
extern s32 D_801C6A58;
extern s32 D_801C6A5C;
extern s32 D_801C6A60[2];
extern u8 D_801C6A68;
extern s32 D_801C6A6C;
extern s32 D_801C6A70;
s32 VSync(s32);
void *toolsAlloc(s32);
s32 timelineIsRunning(s32);
void flashMask0(s32, s32, s32, s32, s32);
void cameraScriptStartRes(Ob *);
void timLoad(void *);
void packetBufferUse(s32);
void memShrink(Nh *, s32);
s32 memLargest();
void resourceUnuse(Nh *);
Hd *resourceWrap(s32, u32, s32);
void soundPlayData(s32, s32, s32, s32);
void modelFileToPointers(s32);
Hd2 *modelCreate(Hd2 *, s32, s32);
void modelFree(Hd2 *);
s32 groundMake(Hd2 *, s32);

static __inline__ s32 hsz_h62A8(Hd2 *o);
void groundFileShrink(Nh *a);
void resourceLoadNow(Resource *a);
void groundFileLoadNow(Hd *arg0);
void programStart(void);
void programFrame(void);
void programEnd(void);

s32 programMain(s32 a, EffectMsg *b) {
    s32 ret;
    s32 n, m;
    Hd2 *o;
    s32 cnt, n2;
    Hd *h, *h1;
    Ob *q;

    switch (a) {
    case EFC_BG_PRD_READ:
        fileSetDirectory(6);
        fileLoad(D_801C69B4[D_801C6A70++ % 9] + 0x12, D_801C6A48, 0);
        *(u8 *)&D_801C69AC = 1;
        break;
    case EFC_BG_PRD_OPEN:
        if (*(u8 *)&D_801C69AC == 0) {
            break;
        }
        *(u8 *)&D_801C69AC = 0;
        filesWait(0);
        fileClose(gGroundFile);
        memFree(gGroundFile);
        D_801C6A10 = (Nd *)((u8 *)gGroundFile - 8);
        D_801C6A10 = D_801C6A10->next;
        n = memSize(D_801C6A48);
        memFree(D_801C6A48);
        memAllocAt(n, D_801C6A48);
        fileOpen((Resource *)D_801C6A48);
        groundFileLoadNow(D_801C6A48);
        groundFileShrink((Nh *)D_801C6A48);
        fileClose((Resource *)D_801C6A48);
        m = memSize(D_801C6A48);
        memAllocAt(m, gGroundFile);
        memcpy(gGroundFile, D_801C6A48, m);
        memFree(D_801C6A48);
        memAllocAt(n, D_801C6A48);
        fileOpen(gGroundFile);
        fileUseAll(gGroundFile);
        fileDropAfterDraw(gGroundFile);
        if (D_801C69A4 != 0) {
            modelFileToPointers((s32)resourceData((Resource *)D_801C69A4));
            o = modelCreate(resourceData((Resource *)D_801C69A4), 0, 1);
            h1 = resourceWrap(0x13, D_801C69A4->w4, groundMake(o, 0));
            h1->f8 = ((Hd *)gGroundFile)->f0;
            modelFree(o);
            memFree(D_801C69A4);
        }
        fileMakeAll(gGroundFile);
        if (D_801C69B0 < 5) {
            q = (Ob *)fileFindResource(0x16, 0, ((Hd *)gGroundFile)->f0);
            if (q != 0) {
                soundPlayData((s32)resourceData((Resource *)q), 0x100, 0x80, 0x7F);
            }
            q = 0;
            cnt = 0;
            while ((q = (Ob *)fileFindNextResource((Resource *)q, 0xC, 0, ((Hd *)gGroundFile)->f0)) != 0) {
                if (q->b4 == 0x69) {
                    D_801C6A20[cnt] = q;
                    cnt++;
                }
            }
            if (cnt != 0) {
                cameraScriptStartRes(D_801C6A20[rand() % cnt]);
            }
        }
        if (D_801C69B0++ < 5) {
            timelineStartByName(0x6179696D);
        }
        h = (Hd *)((((D_801C6A10->w4 & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n2 = memSize(h);
        if ((u32)n2 >= 0x11) {
            h = (Hd *)memAllocAt(n2, h);
            memClear(h, 0xC);
            resourceInit((Resource *)h);
            h->w4 = 0x6C6C6966;
            h->f0 = 7;
            h->f7 = 1;
            resourceAdd((Resource *)h, 0);
            h->f8 = ((Hd *)gGroundFile)->f0;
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
        ret = effectCommand(2, b);
        break;
    default:
        ret = effectCommand(a, b);
        break;
    }
    return ret;
}

static __inline__ s32 hsz_h62A8(Hd2 *o) { if (o->w4 & 8) { return ((Hd2 *)((s32)o + o->w8))->w8 + o->w8 + 8; } return o->w8 + 8; }

/* Drop the pictures and sounds that have been loaded from the end of the file; the ground model is copied first. */
void groundFileShrink(Nh *a) {
    Nh *l = 0;
    Nh *r = 0;
    Nh *p, *q, *t;
    Hd2 *o;
    u8 k2;
    s32 i, n, sz, len;
    Nh *e;
    Hd2 *o2;
    s32 *op;

    DrawSync(0);
    n = a->u.a.n;
    op = &a->o[n - 1];
    for (i = n; i != 0; i--) {
        p = (Nh *)(*op-- + (s32)a);
        if (p->u.a.k == 0x12) {
            r = (Nh *)(D_801C69A4 = memAlloc(p->u.a.sz * 4 + 0xC, 1, 1));
            memcpy(r, p, p->u.a.sz * 4 + 0xC);
        }
        if (p->u.a.k == 4 || p->u.a.k == 0x12 || p->u.a.k == 5) {
            resourceUnuse(p);
            l = p;
            if (gDevMachine != 0 && (k2 = l->u.a.k) == 4) {
                o = resourceData((Resource *)l);
                len = hsz_h62A8(o) + 0xC;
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

void resourceLoadNow(Resource *a) {
    switch (a->flags & 0x3F) {
    case 4:
        timLoad(resourceData(a));
        break;
    case 5:
        instrumentsLoad(resourceData(a), 1);
        break;
    case 8:
        imagesLoad(resourceData(a), 0, 0, 0, 0, 0, 0);
        break;
    case 0:
    case 1:
    case 0x24:
        break;
    }
}

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6978);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6984);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6988);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6994);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6998);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C69A4);

s32 D_801C69AC RODATA = 0;

s32 D_801C69B0 RODATA = 0;

s16 D_801C69B4[10] RODATA = {0xD, 0xE, 0xF, 0x16, 0x17, 0x1F, 0x27, 0x3F, 0x40, 0};

/* Load the pictures and sounds of the file at once. */
void groundFileLoadNow(Hd *arg0) {
    u8 *var_s0;

    var_s0 = (u8 *)gResources;
    if (var_s0 != NULL) {
        do {
            if ((((u32) *(u32 *)(var_s0 + 8) >> 8) & 0x3F) == (*(s32 *)((u8 *)arg0 + 8) & 0x3F)) {
                resourceLoadNow((Resource *)var_s0);
            }
            var_s0 = *(u8 **)var_s0;
        } while (var_s0 != NULL);
    }
}

void programStart(void) {
    s32 n, f, q;
    u8 b;
    s32 unused[2];

    toolsAddCommands(D_801C69C8);
    effectScriptStart();
    semaphoreUp();
    gPauseAllowed = 0;
    D_801C6A70 = rand();
    gFramesStop = 1;
    n = memLargest() & ~7;
    D_801C6A40 = memAlloc(n, 1, 1);
    DrawSync(0);
    VSync(0);
    n >>= 1;
    b = *(volatile u8 *)&gTimeShifterNow;
    *(volatile u8 *)&gTimeShifterNow = 0;
    f = *(volatile s32 *)&gPacketBufferSize;
    q = gPacketBufferNow;
    *(volatile s32 *)&gPacketBufferSize = n;
    D_801C6A50 = (s32)gPacket;
    D_801C6A54 = (s32)gPacketEnd;
    ((s32 *)&D_801C6A48)[0] = (s32)gPacketBuffers[0];
    ((s32 *)&D_801C6A48)[1] = (s32)gPacketBuffers[1];
    D_801C6A60[0] = gPacketsBefore[0];
    D_801C6A60[1] = gPacketsBefore[1];
    D_801C6A58 = (s32)gPacketStart;
    D_801C6A5C = f;
    D_801C6A68 = b;
    D_801C6A6C = q;
    gPacketBuffers[0] = D_801C6A40;
    gPacketBuffers[1] = D_801C6A40 + n;
    gPacket = D_801C6A40;
    gPacketStart = D_801C6A40;
    gPacketEnd = D_801C6A40 + n - gPacketReserve - 0x800;
    packetBufferUse(q);
}

void programFrame(void) {
    if (!(timelineIsRunning(0) & 0xFF) && (gSemaphore == 1) && (gPacketBufferNow != D_801C6A6C)) {
        semaphoreDown();
    }
}

void programEnd(void) {
    BattleChar *ac;
    Actor *k;
    s32 i;

    toolsRemoveCommands(D_801C69C8);
    DrawSync(0);
    VSync(2);
    memFree(D_801C6A40);
    gPacket = (u8 *)D_801C6A50;
    gPacketEnd = (u8 *)D_801C6A54;
    gPacketBuffers[0] = ((u8 * *)&D_801C6A48)[0];
    gPacketBuffers[1] = ((u8 * *)&D_801C6A48)[1];
    gPacketsBefore[0] = D_801C6A60[0];
    gPacketsBefore[1] = D_801C6A60[1];
    gPacketStart = (u8 *)D_801C6A58;
    gPacketBufferSize = D_801C6A5C;
    gTimeShifterNow = D_801C6A68;
    packetBufferUse(gPacketBufferNow);
    DrawSync(0);
    VSync(2);
    gFramesStop = 0;
    i = 0;
    while ((ac = lookupChar(i++)) != 0) {
        k = ac->actor;
        if (!((ac->w14 >> 8) & 1)) {
            actorClearFlags(k, ACTOR_HIDDEN);
        }
    }
    flashMask0(0, 0, 0, 2, 0x3C);
    gPauseAllowed = 1;
}

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C69C8);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A10);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A20);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A40);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A48);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A50);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A54);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A58);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A5C);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A60);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A68);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A6C);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A70);
