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
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    BattleChar *ac;
    s32 i;

    switch (mode) {
    case EFC_CASTER_SHADOW_OFF:
        i = 0;
        while ((ac = lookupCaster(i++)) != 0) {
            ac->actor->flags &= 0xFDFF;
        }
        break;
    case EFC_CASTER_SHADOW_ON:
        i = 0;
        while ((ac = lookupCaster(i++)) != 0) {
            ac->actor->flags |= 0x200;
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

void programStart(void) {
    BattleChar *c;
    s32 i;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (resourceFind(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = lookupCaster(i)) != 0) {
            c->motion = 0x80;
            scriptStart(c->actor, 0x80, c->partner);
            i++;
        }
    }
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
