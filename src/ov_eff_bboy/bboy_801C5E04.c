#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_RESET_TARGET_POS = 0x100,
};

extern u8 gEffectCommands[];

void particleCarryActor(Particle *a0);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    MATRIX t, m;
    SVECTOR rot, pos;
    BattleChar *ac;
    s32 i;

    switch (mode) {
    case EFC_RESET_TARGET_POS:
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
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

/* The particle carries a character with it. */
void particleCarryActor(Particle *a0) {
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

void programStart(void) {
    u32 f;
    u16 *p;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    f = (u32)particleCarryActor;
    p = particleFindCommand(((ParticleGen *)resourceData(resourceFind(10, 0x79617762)))->script, 0x48);
    if (p != 0) {
        p[2] = f;
        p[3] = f >> 16;
    }
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
