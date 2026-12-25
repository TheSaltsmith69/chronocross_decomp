#include "effect.h"

typedef struct {
    u16 code, x, y, z;
} Q;
typedef struct {
    u32 a : 26;
    u32 f : 1;
} U6000;
typedef struct {
    u16 x, y, z, w;
} H6000;
typedef struct {
    u8 pad0[0x8];
    s32 pad8;
    u8 who;               /* 0x0C */
} Oi;

extern s32 gFramesNow;
extern s16 gTurn;
extern BattleChar *gWho; /* the character being worked on */

void programStart(void);
void genTurnDirection(Resource *e);
void genTurnRotation(Resource *a0);
void particlePointSet(Resource *arg0, SVECTOR *arg1);
void genAttachToCaster(Resource *arg0);
void gensPrepare(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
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

void programStart(void) {
    gFramesNow = 0;
    gWho = lookupCaster(0);
    if (gWho->model & 0x8000) {
        gTurn = 0x800;
    }
    gensPrepare();
    effectScriptStart();
}

/* Turn vector 8 of the model by angle gTurn_h5EF4. */
void genTurnDirection(Resource *e) {
    SVECTOR a, b;
    Q *q = particleFindCommand(((ParticleGen *)resourceData(e))->script, 8);

    a.vx = q->x;
    a.vy = q->y;
    a.vz = q->z;
    b.vx = (a.vz * rsin(gTurn) + a.vx * rcos(gTurn)) >> 12;
    b.vz = (a.vz * rcos(gTurn) - a.vx * rsin(gTurn)) >> 12;
    b.vy = a.vy;
    q->x = b.vx;
    q->y = b.vy;
    q->z = b.vz;
}

void genTurnRotation(Resource *a0) {
    H6000 v;
    U6000 u;
    u8 *d;
    u8 *s = (u8 *)((u16 *)particleFindCommand(((ParticleGen *)resourceData(a0))->script, 6) + 2);
    d = (u8 *)&u;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    if (u.f) {
        u16 *q = particleFindCommand(((ParticleGen *)resourceData(a0))->script, 0x19);
        v.x = q[1];
        v.y = q[2];
        v.z = q[3];
        v.y += gTurn;
        q[1] = v.x;
        q[2] = v.y;
        q[3] = v.z;
    }
}

void particlePointSet(Resource *arg0, SVECTOR *arg1)
{
  u8 *temp_v0;
  temp_v0 = particleFindCommand((u8 *)*((s32 *) ((resourceData(arg0)) + 0x14)), 0xA);
  *((u16 *) (temp_v0 + 2)) = (u16) ((u16)arg1->vx);
  *((u16 *) (temp_v0 + 4)) = (u16) ((u16)arg1->vy);
  *((u16 *) (temp_v0 + 6)) = (u16) ((u16)arg1->vz);
}

/* The particle generator arg0 moves with the caster. */
void genAttachToCaster(Resource *arg0) {
    *(s8 *)((particleFindCommand((u8 *)*(s32 *)((resourceData(arg0)) + 0x14), 0x39)) + 2) = 0;
}

void gensPrepare(void) {
    Resource *e = 0;
    SVECTOR r;

    memset(&r, 0, 8);
    while ((e = fileFindNextResource(e, 0xA, 0, gEffectFile->flags & 0x3F)) != 0) {
        genAttachToCaster(e);
        genTurnDirection(e);
        genTurnRotation(e);
    }
    e = 0;
    while ((e = fileFindNextResource(e, 0xC, 0, gEffectFile->flags & 0x3F)) != 0) {
        ((Oi *)resourceData(e))->who = 0xC;
    }
    e = resourceFind(0xA, 0x74656774);
    if (gTurn != 0) {
        r.vx = -1;
    } else {
        r.vx = 1;
    }
    particlePointSet(e, &r);
}

void programFrame(void) { gFramesNow = gFrames; }

void programEnd(void) {
}
