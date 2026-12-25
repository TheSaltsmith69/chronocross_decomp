#include "effect.h"

extern u8 D_801C6090[];

void func_801C5F44(Particle *a0);
void func_801C5FDC(void);
void func_801C604C(void);
void func_801C6054(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    MATRIX t, m;
    SVECTOR rot, pos;
    BattleChar *ac;
    s32 i;

    switch (mode) {
    case 0x100:
        charPlace(&m, 3, 0);
        charPlace(&t, 4, 0);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        pos.vx = t.t[0];
        pos.vy = t.t[1];
        pos.vz = t.t[2];
        i = 0;
        while ((ac = lookupTarget(i++)) != 0) {
            Actor *k = ac->actor;

            k->rot.vy = 0xC00;
            k->pos.vx = ac->pos.vx << 12;
            k->pos.vy = ac->pos.vy << 12;
            k->pos.vz = ac->pos.vz << 12;
        }
        break;
    case 0:
        func_801C5FDC();
        break;
    case 1:
        func_801C604C();
        break;
    case 2:
        func_801C6054();
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

void func_801C5F44(Particle *a0) {
    MATRIX m;
    Actor *q;
    u8 *p = particleFindCommand(a0->gen->script, 0x39);

    if (p != 0) {
        q = charPlace(&m, p[2], p[3]);
        if (q != 0) {
            actorClearFlags(q, ACTOR_HIDDEN);
            q->pos.vx = a0->x >> 4;
            q->pos.vy = a0->y >> 4;
            q->pos.vz = a0->z >> 4;
        }
    }
}

void func_801C5FDC(void) {
    u32 f;
    u16 *p;

    func_80029C68(D_801C6090);
    effectScriptStart();
    f = (u32)func_801C5F44;
    p = particleFindCommand(((ParticleGen *)func_80041F6C(func_80041F0C(10, 0x79617762)))->script, 0x48);
    if (p != 0) {
        p[2] = f;
        p[3] = f >> 16;
    }
}

void func_801C604C(void) {
}

void func_801C6054(void) {
    func_80029C94(D_801C6090);
}
