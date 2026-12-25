#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_RESET_TARGET_POS = 0x100,
};

extern u8 gEffectCommands[];

void particleCarryActor(Particle *particle);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    MATRIX t, matrix;
    SVECTOR rot, pos;
    BattleChar *who;
    s32 i;

    switch (mode) {
    case EFC_RESET_TARGET_POS:
        charPlace(&matrix, 3, 0);
        charPlace(&t, 4, 0);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        pos.vx = t.t[0];
        pos.vy = t.t[1];
        pos.vz = t.t[2];
        i = 0;
        while ((who = lookupTarget(i++)) != 0) {
            Actor *actor = who->actor;

            actor->rot.vy = 0xC00;
            actor->pos.vx = who->pos.vx << 12;
            actor->pos.vy = who->pos.vy << 12;
            actor->pos.vz = who->pos.vz << 12;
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
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* The particle carries a character with it. */
void particleCarryActor(Particle *particle) {
    MATRIX matrix;
    Actor *actor;
    u8 *command = particleFindCommand(particle->gen->script, 0x39);

    if (command != 0) {
        actor = charPlace(&matrix, command[2], command[3]);
        if (actor != 0) {
            actorClearFlags(actor, ACTOR_HIDDEN);
            actor->pos.vx = particle->x >> 4;
            actor->pos.vy = particle->y >> 4;
            actor->pos.vz = particle->z >> 4;
        }
    }
}

/* Start: add the commands, start the script and let the particles "bway" carry an actor. */
void programStart(void) {
    u32 actor;
    u16 *command;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    actor = (u32)particleCarryActor;
    command = particleFindCommand(((ParticleGen *)resourceData(resourceFind(10, 0x79617762)))->script, 0x48);
    if (command != 0) {
        command[2] = actor;
        command[3] = actor >> 16;
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
