#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_MIME = 0x100,
    EFC_SET_MOT = 0x101,    /* s mon_num, s dummy */
    EFC_HIDE_ENV = 0x102,
};

extern u8 gEffectCommands[];
extern BattleChar *gWho; /* the character being worked on */

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 r;

    switch (mode) {
    case EFC_MIME: {
        Actor *actor = lookupTarget(0)->actor;

        actorSetMeshFlags(actor, 2, 1);
        actorSetMeshFlags(actor, 3, 1);
        actorSetMeshFlags(actor, 4, 1);
        actorSetMeshFlags(actor, 5, 1);
        actorClearMeshFlags(actor, 0, 1);
        actorClearMeshFlags(actor, 1, 1);
        actorClearMeshFlags(actor, 6, 1);
        actorClearMeshFlags(actor, 7, 1);
        actorSetFlags(actor, ACTOR_SHADOW);
        break;
    }
    case EFC_SET_MOT: {
        Actor *actor = lookupTarget(0)->actor;

        actorStartMotion(actor, msg->h[4], msg->h[2]);
        actor->loop = 1;
        break;
    }
    case EFC_HIDE_ENV: {
        Actor *actor = lookupTarget(0)->actor;

        actorSetMeshFlags(actor, 2, 1);
        actorSetMeshFlags(actor, 3, 1);
        actorSetMeshFlags(actor, 4, 1);
        actorSetMeshFlags(actor, 5, 1);
        actorSetMeshFlags(actor, 0, 1);
        actorSetMeshFlags(actor, 1, 1);
        actorSetMeshFlags(actor, 6, 1);
        actorSetMeshFlags(actor, 7, 1);
        break;
    }
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        r = effectCommand(2, msg);
        break;
    default:
        r = effectCommand(mode, msg);
        break;
    }
    return r;
}

/* Start: add the commands and start the script; the casters play their script 0x80. */
void programStart(void) {
    s32 i;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    i = 0;
    while ((gWho = lookupCaster(i)) != 0) {
        i++;
        gWho->motion = 0x80;
        scriptStart(gWho->actor, 0x80, gWho->partner);
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
