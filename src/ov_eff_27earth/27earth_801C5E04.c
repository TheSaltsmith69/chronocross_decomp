#include "effect.h"

typedef struct {
    u16 h0, h2, h4, h6;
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
    s32 w8;
    u8 bC;
} Oi;

extern s32 D_801C627C;
extern s16 D_801C6284;
extern BattleChar *D_801C62AC;

void func_801C5E9C(void);
void func_801C5EF4(Resource *e);
void func_801C6000(Resource *a0);
void func_801C60D4(Resource *arg0, SVECTOR *arg1);
void func_801C6128(Resource *arg0);
void func_801C6158(void);
void func_801C6260(void);
void func_801C6274(void);

/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5E9C();
        break;
    case 1:
        func_801C6260();
        break;
    case 2:
        func_801C6274();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

void func_801C5E9C(void) {
    D_801C627C = 0;
    D_801C62AC = lookupCaster(0);
    if (D_801C62AC->h18 & 0x8000) {
        D_801C6284 = 0x800;
    }
    func_801C6158();
    effectScriptStart();
}

/* Turn vector 8 of the model by angle D_801C6284_h5EF4. */
void func_801C5EF4(Resource *e) {
    SVECTOR a, b;
    Q *q = particleFindCommand(((ParticleGen *)resourceData(e))->script, 8);

    a.vx = q->h2;
    a.vy = q->h4;
    a.vz = q->h6;
    b.vx = (a.vz * func_80025044(D_801C6284) + a.vx * func_80025114(D_801C6284)) >> 12;
    b.vz = (a.vz * func_80025114(D_801C6284) - a.vx * func_80025044(D_801C6284)) >> 12;
    b.vy = a.vy;
    q->h2 = b.vx;
    q->h4 = b.vy;
    q->h6 = b.vz;
}

void func_801C6000(Resource *a0) {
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
        v.y += D_801C6284;
        q[1] = v.x;
        q[2] = v.y;
        q[3] = v.z;
    }
}

void func_801C60D4(Resource *arg0, SVECTOR *arg1)
{
  u8 *temp_v0;
  temp_v0 = particleFindCommand((u8 *)*((s32 *) ((resourceData(arg0)) + 0x14)), 0xA);
  *((u16 *) (temp_v0 + 2)) = (u16) ((u16)arg1->vx);
  *((u16 *) (temp_v0 + 4)) = (u16) ((u16)arg1->vy);
  *((u16 *) (temp_v0 + 6)) = (u16) ((u16)arg1->vz);
}

void func_801C6128(Resource *arg0) {
    *(s8 *)((particleFindCommand((u8 *)*(s32 *)((resourceData(arg0)) + 0x14), 0x39)) + 2) = 0;
}

void func_801C6158(void) {
    Resource *e = 0;
    SVECTOR r;

    memset(&r, 0, 8);
    while ((e = fileFindNextResource(e, 0xA, 0, D_8006AF4C->flags & 0x3F)) != 0) {
        func_801C6128(e);
        func_801C5EF4(e);
        func_801C6000(e);
    }
    e = 0;
    while ((e = fileFindNextResource(e, 0xC, 0, D_8006AF4C->flags & 0x3F)) != 0) {
        ((Oi *)resourceData(e))->bC = 0xC;
    }
    e = resourceFind(0xA, 0x74656774);
    if (D_801C6284 != 0) {
        r.vx = -1;
    } else {
        r.vx = 1;
    }
    func_801C60D4(e, &r);
}

void func_801C6260(void) { D_801C627C = D_1F800010; }

void func_801C6274(void) {
}
