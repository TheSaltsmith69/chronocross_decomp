#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C6578, see
 * docs/effect_commands.md). */
enum {
    EFC_SLOT_ENABLE = 0x100,   /* s slot-speed */
    EFC_SLOT_EXIT = 0x101,
};

typedef struct {
    s16 x0, x2;
    s32 x4, x8;
    u8 *wC;
    s32 x10;
    RECT r;
} Sl;
typedef struct {
    u8 pad0[0x10];
    s32 x10;
} S6368;

extern s32 D_801C64E4;
extern u8 D_801C64E8;
extern RECT D_801C64EC[];
extern s32 D_801C656C[];
extern u8 D_801C6578[];
extern u8 D_801C65C0[];
extern s32 D_801C65C4;

void reelStep(Sl *s, s32 z);
void reelSpinTask(Sl *a0);
void reelStopTask(Sl *t);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_SLOT_ENABLE sets the flag, EFC_SLOT_EXIT releases
 * the "dr@0".."dr@2" and "dra0".."dra2" resources; others go to the default handler. */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case EFC_SLOT_EXIT:
        genStartByName(0x30407264);
        genStartByName(0x31407264);
        genStartByName(0x32407264);
        genEndByName(0x30617264);
        genEndByName(0x31617264);
        genEndByName(0x32617264);
        break;
    case EFC_SLOT_ENABLE:
        D_801C64E8 = 1;
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

/* Turn a reel by one line: scroll its picture and copy the next line of the symbol in. */
void reelStep(Sl *s, s32 z) {
    DR_MOVE *nw;
    s16 y;
    s32 unused[2];
    RECT a, b;
    DR_MOVE *p;
    s32 c;
    s16 k = s->x2 / 64;

    k %= 21;
    c = s->wC[k];
    D_801C65C0[s->x10] = c;
    a = D_801C64EC[c];
    a.h = 1;
    a.y += s->x2 % 64;
    p = (DR_MOVE *)D_1F800014;
    D_1F800014 = (u8 *)p + 0x18;
    SetDrawMove(p, &a, s->r.x, s->r.y + 0xBF);
    AddPrim((u8 *)D_8007EE0C - (z * 4 - 0x4000) - 0x400, p);
    b = s->r;
    nw = (DR_MOVE *)D_1F800014;
    D_1F800014 = (u8 *)nw + 0x18;
    b.h--;
    y = b.y + 1;
    b.y = y;
    SetDrawMove(nw, &b, b.x, y - 1);
    AddPrim((u8 *)D_8007EE0C - (z * 4 - 0x4000) - 0x400, nw);
    s->x2++;
}

/* A reel that spins at full speed. */
void reelSpinTask(Sl *a0) {
    s32 k;
    u32 v = a0->x8;
    u16 o = v >> 16;
    a0->x0++;
    v += a0->x4 * D_1F800010;
    a0->x8 = v;
    for (k = 0; o != (u32)a0->x8 >> 16; o++, k++) {
        reelStep(a0, k);
    }
}

/* Slot reel: slow down, step the symbols and stop on one. */
void reelStopTask(Sl *t) {
    u16 i;
    u32 n;

    t->x0++;
    t->x4 -= D_1F800010 * 0x600;
    if ((u32)t->x4 <= 0xFFFF) {
        t->x4 = 0x10000;
    }
    i = (u32)t->x8 >> 16;
    t->x8 += t->x4 * D_1F800010;
    n = 0;
    while (i != ((u32)t->x8 >> 16)) {
        reelStep(t, n);
        i++;
        n++;
    }
    n = (s16)(t->x2 % 64);
    if ((n > 0x40 - D_1F800010 || n < D_1F800010) && t->x4 == 0x10000) {
        taskFree(t);
    }
}

void programStart(void) {
    s32 i;
    Sl *p;
    toolsAddCommands(D_801C6578);
    semaphoreUp();
    timelineStartByName(0x74696E69);
    for (i = 0; i != 3; i++) {
        p = taskAllocMust(0x1C, reelSpinTask);
        p->x2 = 0;
        p->x0 = 0;
        p->wC = (u8 *)D_801C656C[i];
        p->r.x = 0x1C0 + i * 0x20;
        p->x10 = i;
        p->r.y = 0x100;
        p->r.w = 0x20;
        p->x8 = 0;
        p->r.h = 0xC0;
        p->x4 = D_801C64E4;
        reelSpinTask(p);
    }
}

void programFrame(void) {
    S6368 *p;
    if (D_801C64E8 == 0) {
        return;
    }
    p = 0;
    if (D_801C65C4 < 3 && (D_8007E9EA & 0x20)) {
        while ((p = taskFindNext(p, reelSpinTask)) != 0) {
            if (p->x10 == D_801C65C4) {
                taskSetFunc(p, reelStopTask);
                D_801C65C4++;
            }
        }
        if (D_801C65C4 == 3) {
            effectScriptStart();
            semaphoreDown();
        }
    }
}

void programEnd(void) {
    s16 temp_s0;

    toolsRemoveCommands(D_801C6578);
    taskEndAllOf(reelSpinTask);
    taskEndAllOf(reelStopTask);
    temp_s0 = *(u8 *)(D_801C65C0) | (*((u8 *)(D_801C65C0) + 1) * 8) | (*((u8 *)(D_801C65C0) + 2) << 6);
    lookupCaster(0)->h2A = temp_s0;
}
