#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CASTER_CHANGE = 0x100,   /* h scheduler, s who? */
};

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    Resource *e;

    switch (mode) {
    case EFC_CASTER_CHANGE:
        if (a->w[2] != 0) {
            e = timelineCopy(resourceFind(0x10, a->w[2]), 1);
            timelineSetTargets(resourceData(e), a->h[6], 0);
            timelineStart2(resourceData(e), e->name);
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
