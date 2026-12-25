#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_CASTER_COLOR = 0x100,    /* c red, c green, c blue */
    EFC_CASTER_COLOR2 = 0x101,   /* c red, c green, c blue */
};

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void colorFadeTask(ColorFade *fade);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    ColorFade *t;
    BattleChar *ac;
    Actor *k;

    switch (mode) {
    case EFC_CASTER_COLOR2:
        if (lookupCaster(1) != 0) {
            t = taskAllocMust(sizeof(ColorFade), colorFadeTask);
            t->time = 0;
            t->duration = a->u[2];
            t->to.r = a->b[8];
            t->to.g = a->b[9];
            t->to.b = a->b[10];
            ac = lookupCaster(1);
            t->target = ac;
            k = ac->actor;
            t->from.r = k->color.r;
            t->from.g = k->color.g;
            t->from.b = k->color.b;
            colorFadeTask(t);
        }
        break;
    case EFC_CASTER_COLOR:
        t = taskAllocMust(sizeof(ColorFade), colorFadeTask);
        t->time = 0;
        t->duration = a->u[2];
        t->to.r = a->b[8];
        t->to.g = a->b[9];
        t->to.b = a->b[10];
        ac = lookupCaster(0);
        t->target = ac;
        k = ac->actor;
        t->from.r = k->color.r;
        t->from.g = k->color.g;
        t->from.b = k->color.b;
        colorFadeTask(t);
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

void colorFadeTask(ColorFade *fade) {
    CVECTOR c;
    Actor *actor;

    if (gFrames != 0) {
        actor = fade->target->actor;
        if (fade->duration != 0) {
            c.r = fade->from.r + (fade->to.r - fade->from.r) * fade->time / fade->duration;
            c.g = fade->from.g + (fade->to.g - fade->from.g) * fade->time / fade->duration;
            c.b = fade->from.b + (fade->to.b - fade->from.b) * fade->time / fade->duration;
        }
        fade->time += gFrames;
        if (fade->duration < fade->time) {
            c = fade->to;
            taskFree(fade);
        }
        actor->color.r = c.r;
        actor->color.g = c.g;
        actor->color.b = c.b;
    }
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
