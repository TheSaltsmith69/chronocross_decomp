#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_PETANKO = 0x100,
    EFC_PETANKO_RETURN = 0x101,
};

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void flattenTask2(ScaleFade *fade);
void flattenTask(ScaleFade *fade);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    EffectMsg *placeMatrix = msg;

    switch (mode) {
    case EFC_PETANKO: {
        BattleChar *who;
        ScaleFade *t;
        s32 i = 0;
        Actor *actor;

        while ((who = lookupTarget(i++)) != 0) {
            t = taskAllocMust(sizeof(ScaleFade), flattenTask);
            t->time = 0;
            t->duration = placeMatrix->u[2];
            t->target = who;
            t->from = 0x1000;
            t->to = 0x200;
            actor = who->actor;
            actor->flags &= 0xFDFF;
            actorStartMotion(actor, 8, 0x20);
            flattenTask(t);
        }
        break;
    }
    case EFC_PETANKO_RETURN: {
        BattleChar *who;
        ScaleFade *t;
        s32 i = 0;

        while ((who = lookupTarget(i++)) != 0) {
            t = taskAllocMust(sizeof(ScaleFade), flattenTask);
            t->time = 0;
            t->duration = placeMatrix->u[2];
            t->target = who;
            t->from = 0x200;
            t->to = 0x1000;
            who->actor->flags |= 0x200;
            flattenTask2(t);
        }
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
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Start: add the commands and start the script. */
void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* The same as flattenTask. */
void flattenTask2(ScaleFade *fade) {
    s16 frames = gFrames;
    Actor *actor;
    s16 flatness;
    if (frames != 0) {
        actor = fade->target->actor;
        if (fade->duration != 0) {
            flatness = fade->from + (fade->to - fade->from) * fade->time / fade->duration;
        }
        fade->time += frames;
        if (fade->duration < fade->time) {
            flatness = fade->to;
            taskFree(fade);
        }
        actor->scale.vy = flatness;
    }
}

/* Change the height of a character over time. */
void flattenTask(ScaleFade *fade) {
    s16 frames = gFrames;
    Actor *actor;
    s16 flatness;
    if (frames != 0) {
        actor = fade->target->actor;
        if (fade->duration != 0) {
            flatness = fade->from + (fade->to - fade->from) * fade->time / fade->duration;
        }
        fade->time += frames;
        if (fade->duration < fade->time) {
            flatness = fade->to;
            taskFree(fade);
        }
        actor->scale.vy = flatness;
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
