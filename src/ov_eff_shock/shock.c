#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_ZETUEN_KILL_GENERATER = 0x100,   /* g target */
    EFC_CASTER_IGAI_OFF = 0x101,
};

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void genParticlesEnd(void *gen);
void genParticlesEndFree(void *gen);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    EffectMsg *placeMatrix = msg;
    BattleChar *who;
    Actor *actor;
    Resource *res;
    s32 i, n;
    s32 targetActor;

    switch (mode) {
    case EFC_CASTER_IGAI_OFF:
        i = 0;
        while ((who = lookupChar(i++)) != 0) {
            actor = who->actor;
            if (who->actor == lookupCaster(0)->actor) {
                continue;
            }
            if ((who->flags >> 8) & 1) {
                continue;
            }
            if (lookupCaster(0)->model & 0x8000) {
                if (who->model & 0x8000) {
                    actorSetFlags(actor, ACTOR_HIDDEN);
                }
            } else {
                if (!(who->model & 0x8000)) {
                    actorSetFlags(actor, ACTOR_HIDDEN);
                }
            }
        }
        break;
    case EFC_ZETUEN_KILL_GENERATER:
        targetActor = placeMatrix->w[2];
        if (targetActor != 0) {
            n = targetActor;
            res = 0;
            while ((res = resourceFindNext(res, 0xA, n)) != 0) {
                genParticlesEndFree(resourceData(res));
            }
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

/* Remove the particles of the particle generator `gen` that have a life time. */
void genParticlesEnd(void *gen) {
    Task *task;
    Particle *particle;

    genSetOff(gen, 1);
retry:
    task = (Task *)(gTaskMemory + 1);
    while (task->next != 0) {
        if (task->used && task->func == particleTask) {
            particle = (Particle *)task->data;
            if (particle->gen == gen && particle->life != 0) {
                particle->life = 1;
                task->data[0] = 0;
                particle->y = 0;
                particle->z = 0;
                particleEnd(particle);
                goto retry;
            }
        }
        task = (Task *)(task->next * 4 + (s32)gTaskMemory);
    }
}

/* End the particles of the particle generator `gen` that have a life time; what follows them starts where its own script
 * says (PF_CHILD_FREE). */
void genParticlesEndFree(void *gen) {
    Task *task;
    Particle *particle;
    u32 *base;

    genSetOff(gen, 1);
    base = gTaskMemory;
    task = (Task *)(base + 1);
    if (task->next != 0) {
        /* FAKE: values kept in variables, set in this order, to get the original registers */
        void *func = particleTask;
        s16 one = 1;
        s32 flag = 0x40000;   /* PF_CHILD_FREE */
        u32 start = (u32)base;

        do {
            if (task->used) {
                particle = (Particle *)task->data;
                if (task->func == func && particle->gen == gen && particle->life != 0) {
                    particle->life = one;
                    particle->flags |= flag;
                }
            }
            task = (Task *)(task->next * 4 + start);
        } while (task->next != 0);
    }
}

/* End: take the commands away and give back the memory of the trails. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
