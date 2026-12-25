#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CASTER_SHADOW_OFF = 0x100,
    EFC_CASTER_SHADOW_ON = 0x101,
};

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    BattleChar *who;
    s32 i;

    switch (mode) {
    case EFC_CASTER_SHADOW_OFF:
        i = 0;
        while ((who = lookupCaster(i++)) != 0) {
            who->actor->flags &= 0xFDFF;
        }
        break;
    case EFC_CASTER_SHADOW_ON:
        i = 0;
        while ((who = lookupCaster(i++)) != 0) {
            who->actor->flags |= 0x200;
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

/* Start: add the commands, get memory for the trails, start the script and let all casters play the script "main", if
 * there is one. */
void programStart(void) {
    BattleChar *caster;
    s32 i;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (resourceFind(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((caster = lookupCaster(i)) != 0) {
            caster->motion = 0x80;
            scriptStart(caster->actor, 0x80, caster->partner);
            i++;
        }
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away and give back the memory of the trails. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
