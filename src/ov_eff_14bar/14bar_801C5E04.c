#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_WAVE_ON = 0x180,    /* s X, s Y, s Z, s TIME */
    EFC_WAVE_OFF = 0x181,
};


extern s32 gWaveTime;
extern u8 gEffectCommands[];
extern s32 gUnused634C;
extern s32 gUnusedWaveX; /* X, Y, Z, TIME of the command; nothing reads them */
extern s32 gUnusedWaveY;
extern s32 gUnusedWaveZ;
extern s32 gUnusedWaveFrames;
extern s32 gWaveOn;

void modelDrawSwaying(Model *model, u32 *b);
void particleDrawSwaying(Particle *particle);
void programStart(void);
void commandWaveOn(EffectMsg *msg);
void commandWaveOff();
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_WAVE_ON/EFC_WAVE_OFF run the effects, others go to the
 * default handler. Modes 0, EFC_WAVE_ON, EFC_WAVE_OFF, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_WAVE_ON:
        commandWaveOn(msg);
        break;
    case EFC_WAVE_OFF:
        commandWaveOff(msg);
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

/* Draw g with its vertices swaying. */
void modelDrawSwaying(Model *model, u32 *b) {
    SVECTOR *d = gVertBuffer;
    SVECTOR *v = model->verts;
    SVECTOR *s = v;
    s32 n = model->nverts;
    s32 unused[2];

    while (n != 0) {
        d->vx = s->vx;
        d->vy = s->vy + (rcos(s->vz + (gWaveTime << 4)) * 100 >> 12);
        d->vz = s->vz + (rcos(s->vy + (gWaveTime << 6)) * 200 >> 12);
        s++;
        d++;
        n--;
    }
    model->verts = gVertBuffer;
    modelDrawNormal(model, b);
    model->verts = v;
}

/* Sync the object's sprite with it: depth, semi-transparency mode (low 3 bits of the flags at
 * +0x88, 0 = opaque) and position, then submit it. Skipped while particleSetGte is busy. */
void particleDrawSwaying(Particle *particle) {
    Particle *obj;
    u8 hidden;
    Model *model;

    hidden = particleSetGte(particle);
    obj = particle;
    model = resourceData(obj->res);
    if (hidden == 0) {
        *(u16 *)((u8 *)model + 0x26) = obj->depth;
        if (obj->flags & 7) {
            *(u16 *)((u8 *)model + 0x1A) |= 2;
            *(u16 *)((u8 *)model + 0x20) |= 0x62;
            *(u16 *)((u8 *)model + 0x20) |= ((*((u8 *)obj + 0x88) & 7) - 1) << 5;
        } else {
            *(u16 *)((u8 *)model + 0x1A) &= ~2;
            *(u16 *)((u8 *)model + 0x20) &= ~2;
        }
        *(s32 *)((u8 *)model + 0x1C) = *(s32 *)((u8 *)obj + 0x74);
        modelDrawSwaying(model, gOt);
    }
}

/* Start: add the commands and start the script. */
void programStart(void) {
    gUnused634C = 0;
    gWaveOn = 0;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Command WAVE_ON: the particles "near" sway. */
void commandWaveOn(EffectMsg *msg) {
    s32 pad[4];
    Resource *res;
    Particle *particle;
    gWaveOn = 1;
    gUnusedWaveX = msg->h[4];
    gUnusedWaveY = msg->h[5];
    gUnusedWaveZ = msg->h[6];
    gUnusedWaveFrames = msg->h[7];
    res = 0;
    while ((res = resourceFindNext(res, 0xA, 0x7261656E)) != 0) {
        particle = 0;
        while ((particle = genNextParticle(particle, res)) != 0) {
            if ((particle->res->flags & 0x3F) == 0xE) {
                taskSetDraw(particle, particleDrawSwaying);
            }
        }
    }
}

/* Command WAVE_OFF: the particles "near" are drawn as usual again. */
void commandWaveOff() {
    Resource *res = 0;
    Particle *particle;
    gWaveOn = 0;
    while ((res = resourceFindNext(res, 0xA, 0x7261656E)) != 0) {
        particle = genNextParticle(0, res);
        if (particle != 0 && (particle->res->flags & 0x3F) == 0xE) {
            taskSetDraw(particle, particleDrawModel);
        }
    }
}

/* Every frame: the time of the swaying goes on. */
void programFrame(void) { gWaveTime += gFrames; }

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
