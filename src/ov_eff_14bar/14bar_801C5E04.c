#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_WAVE_ON = 0x180,    /* s X, s Y, s Z, s TIME */
    EFC_WAVE_OFF = 0x181,
};

typedef struct {
    s32 w0;
    SVECTOR *w4;
    u8 pad8[0xC];
    u16 h14;
} Gs;

extern s32 gWaveTime;
extern u8 gEffectCommands[];
extern s32 gUnused634C;
extern s32 gUnusedWaveX; /* X, Y, Z, TIME of the command; nothing reads them */
extern s32 gUnusedWaveY;
extern s32 gUnusedWaveZ;
extern s32 gUnusedWaveFrames;
extern s32 gWaveOn;

void modelDrawSwaying(Gs *g, u32 *b);
void particleDrawSwaying(Particle *arg0);
void programStart(void);
void commandWaveOn(EffectMsg *a0);
void commandWaveOff();
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_WAVE_ON/EFC_WAVE_OFF run the effects, others go to the
 * default handler. Modes 0, EFC_WAVE_ON, EFC_WAVE_OFF, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_WAVE_ON:
        commandWaveOn(arg1);
        break;
    case EFC_WAVE_OFF:
        commandWaveOff(arg1);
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

/* Draw g with its vertices swaying. */
void modelDrawSwaying(Gs *g, u32 *b) {
    SVECTOR *d = gVertBuffer;
    SVECTOR *v = g->w4;
    SVECTOR *s = v;
    s32 n = g->h14;
    s32 unused[2];

    while (n != 0) {
        d->vx = s->vx;
        d->vy = s->vy + (rcos(s->vz + (gWaveTime << 4)) * 100 >> 12);
        d->vz = s->vz + (rcos(s->vy + (gWaveTime << 6)) * 200 >> 12);
        s++;
        d++;
        n--;
    }
    g->w4 = gVertBuffer;
    modelDrawNormal((Model *)g, b);
    g->w4 = v;
}

/* Sync the object's sprite with it: depth, semi-transparency mode (low 3 bits of the flags at
 * +0x88, 0 = opaque) and position, then submit it. Skipped while particleSetGte is busy. */
void particleDrawSwaying(Particle *arg0) {
    Particle *obj;
    u8 busy;
    Gs *spr;

    busy = particleSetGte(arg0);
    obj = arg0;
    spr = resourceData(obj->res);
    if (busy == 0) {
        *(u16 *)((u8 *)spr + 0x26) = obj->depth;
        if (obj->flags & 7) {
            *(u16 *)((u8 *)spr + 0x1A) |= 2;
            *(u16 *)((u8 *)spr + 0x20) |= 0x62;
            *(u16 *)((u8 *)spr + 0x20) |= ((*((u8 *)obj + 0x88) & 7) - 1) << 5;
        } else {
            *(u16 *)((u8 *)spr + 0x1A) &= ~2;
            *(u16 *)((u8 *)spr + 0x20) &= ~2;
        }
        *(s32 *)((u8 *)spr + 0x1C) = *(s32 *)((u8 *)obj + 0x74);
        modelDrawSwaying(spr, gOt);
    }
}

void programStart(void) {
    gUnused634C = 0;
    gWaveOn = 0;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

void commandWaveOn(EffectMsg *a0) {
    s32 pad[4];
    Resource *i;
    Particle *p;
    gWaveOn = 1;
    gUnusedWaveX = a0->h[4];
    gUnusedWaveY = a0->h[5];
    gUnusedWaveZ = a0->h[6];
    gUnusedWaveFrames = a0->h[7];
    i = 0;
    while ((i = resourceFindNext(i, 0xA, 0x7261656E)) != 0) {
        p = 0;
        while ((p = genNextParticle(p, i)) != 0) {
            if ((p->res->flags & 0x3F) == 0xE) {
                taskSetDraw(p, particleDrawSwaying);
            }
        }
    }
}

void commandWaveOff() {
    Resource *i = 0;
    Particle *p;
    gWaveOn = 0;
    while ((i = resourceFindNext(i, 0xA, 0x7261656E)) != 0) {
        p = genNextParticle(0, i);
        if (p != 0 && (p->res->flags & 0x3F) == 0xE) {
            taskSetDraw(p, particleDrawModel);
        }
    }
}

void programFrame(void) { gWaveTime += gFrames; }

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
