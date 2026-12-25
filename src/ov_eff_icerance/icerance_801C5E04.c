#include "effect.h"

extern u8 D_801C5FD8[];

void func_801C5E9C(Particle *m);
void func_801C5F28(void);
void func_801C5F94(void);
void func_801C5F9C(void);

/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5F28();
        break;
    case 1:
        func_801C5F94();
        break;
    case 2:
        func_801C5F9C();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

void func_801C5E9C(Particle *m) {
    s32 a = (m->vx << D_1F800000) * D_1F800010;
    s32 b = (m->vy << D_1F800000) * D_1F800010;
    s32 c = (m->vz << D_1F800000) * D_1F800010;

    m->x -= a;
    m->y -= b;
    m->z -= c;
    particleDrawModel(m);
}

void func_801C5F28(void) {
    u32 fp;
    u16 *r;
    func_80029C68(D_801C5FD8);
    effectScriptStart();
    fp = (u32)func_801C5E9C;
    r = particleFindCommand(((ParticleGen *)func_80041F6C(func_80041F0C(0xA, 0x31)))->script, 0x48);
    if (r != 0) {
        r[2] = fp;
        r[3] = fp >> 16;
    }
}

void func_801C5F94(void) {
}

void func_801C5F9C(void) {
    func_80029C94(D_801C5FD8);
}
