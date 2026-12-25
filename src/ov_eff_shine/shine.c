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
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    ColorFade *t;
    BattleChar *who;
    Actor *actor;

    switch (mode) {
    case EFC_CASTER_COLOR2:
        if (lookupCaster(1) != 0) {
            t = taskAllocMust(sizeof(ColorFade), colorFadeTask);
            t->time = 0;
            t->duration = msg->u[2];
            t->to.r = msg->b[8];
            t->to.g = msg->b[9];
            t->to.b = msg->b[10];
            who = lookupCaster(1);
            t->target = who;
            actor = who->actor;
            t->from.r = actor->color.r;
            t->from.g = actor->color.g;
            t->from.b = actor->color.b;
            colorFadeTask(t);
        }
        break;
    case EFC_CASTER_COLOR:
        t = taskAllocMust(sizeof(ColorFade), colorFadeTask);
        t->time = 0;
        t->duration = msg->u[2];
        t->to.r = msg->b[8];
        t->to.g = msg->b[9];
        t->to.b = msg->b[10];
        who = lookupCaster(0);
        t->target = who;
        actor = who->actor;
        t->from.r = actor->color.r;
        t->from.g = actor->color.g;
        t->from.b = actor->color.b;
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
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Start: add the commands, get memory for the trails and let all casters play the script "main", if there is one. */
void programStart(void) {
    BattleChar *caster;
    s32 i;

    toolsAddCommands(gEffectCommands);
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

/* Task: fade the color of an actor to another one. */
void colorFadeTask(ColorFade *fade) {
    CVECTOR color;
    Actor *actor;

    if (gFrames != 0) {
        actor = fade->target->actor;
        if (fade->duration != 0) {
            color.r = fade->from.r + (fade->to.r - fade->from.r) * fade->time / fade->duration;
            color.g = fade->from.g + (fade->to.g - fade->from.g) * fade->time / fade->duration;
            color.b = fade->from.b + (fade->to.b - fade->from.b) * fade->time / fade->duration;
        }
        fade->time += gFrames;
        if (fade->duration < fade->time) {
            color = fade->to;
            taskFree(fade);
        }
        actor->color.r = color.r;
        actor->color.g = color.g;
        actor->color.b = color.b;
    }
}

/* End: take the commands away and give back the memory of the trails. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
