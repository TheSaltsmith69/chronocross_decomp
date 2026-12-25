#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C6304, see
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

extern s32 D_801C6300;
extern u8 D_801C6304[];
extern s32 D_801C634C;
extern s32 D_801C6354;
extern s32 D_801C6358;
extern s32 D_801C635C;
extern s32 D_801C6360;
extern s32 D_801C6394;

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
    SVECTOR *d = D_800A123C;
    SVECTOR *v = g->w4;
    SVECTOR *s = v;
    s32 n = g->h14;
    s32 unused[2];

    while (n != 0) {
        d->vx = s->vx;
        d->vy = s->vy + (rcos(s->vz + (D_801C6300 << 4)) * 100 >> 12);
        d->vz = s->vz + (rcos(s->vy + (D_801C6300 << 6)) * 200 >> 12);
        s++;
        d++;
        n--;
    }
    g->w4 = D_800A123C;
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
        modelDrawSwaying(spr, D_8007EE0C);
    }
}

void programStart(void) {
    D_801C634C = 0;
    D_801C6394 = 0;
    toolsAddCommands(D_801C6304);
    effectScriptStart();
}

void commandWaveOn(EffectMsg *a0) {
    s32 pad[4];
    Resource *i;
    Particle *p;
    D_801C6394 = 1;
    D_801C6354 = a0->h[4];
    D_801C6358 = a0->h[5];
    D_801C635C = a0->h[6];
    D_801C6360 = a0->h[7];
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
    D_801C6394 = 0;
    while ((i = resourceFindNext(i, 0xA, 0x7261656E)) != 0) {
        p = genNextParticle(0, i);
        if (p != 0 && (p->res->flags & 0x3F) == 0xE) {
            taskSetDraw(p, particleDrawModel);
        }
    }
}

void programFrame(void) { D_801C6300 += D_1F800010; }

void programEnd(void) {
    toolsRemoveCommands(D_801C6304);
}
