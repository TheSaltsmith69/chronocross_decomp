#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_LUSTER = 0x100,   /* s sin-x, s sin-v */
    EFC_ENVMAP = 0x101,
};

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_LUSTER/EFC_ENVMAP do nothing, others go to the default
 * handler. Modes 0, 1, EFC_LUSTER and EFC_ENVMAP return `ret` unset (the original returns $s0). */
s32 programMain(s32 mode, EffectMsg *msg) {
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
        ret = effectCommand(2, msg);
        break;
    case EFC_LUSTER:
    case EFC_ENVMAP:
        break;
    default:
        ret = effectCommand(mode, msg);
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
