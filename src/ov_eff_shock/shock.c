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
    EffectMsg *e = msg;
    BattleChar *ac;
    Actor *k;
    Resource *x;
    s32 i, n;
    s32 q;

    switch (mode) {
    case EFC_CASTER_IGAI_OFF:
        i = 0;
        while ((ac = lookupChar(i++)) != 0) {
            k = ac->actor;
            if (ac->actor == lookupCaster(0)->actor) {
                continue;
            }
            if ((ac->flags >> 8) & 1) {
                continue;
            }
            if (lookupCaster(0)->model & 0x8000) {
                if (ac->model & 0x8000) {
                    actorSetFlags(k, ACTOR_HIDDEN);
                }
            } else {
                if (!(ac->model & 0x8000)) {
                    actorSetFlags(k, ACTOR_HIDDEN);
                }
            }
        }
        break;
    case EFC_ZETUEN_KILL_GENERATER:
        q = e->w[2];
        if (q != 0) {
            n = q;
            x = 0;
            while ((x = resourceFindNext(x, 0xA, n)) != 0) {
                genParticlesEndFree(resourceData(x));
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
    Task *t;
    Particle *particle;

    genSetOff(gen, 1);
retry:
    t = (Task *)(gTaskMemory + 1);
    while (t->next != 0) {
        if (t->used && t->func == particleTask) {
            particle = (Particle *)t->data;
            if (particle->gen == gen && particle->life != 0) {
                particle->life = 1;
                t->data[0] = 0;
                particle->y = 0;
                particle->z = 0;
                particleEnd(particle);
                goto retry;
            }
        }
        t = (Task *)(t->next * 4 + (s32)gTaskMemory);
    }
}

/* End the particles of the particle generator `gen` that have a life time; what follows them starts where its own script
 * says (PF_CHILD_FREE). */
void genParticlesEndFree(void *gen) {
    Task *t;
    Particle *particle;
    u32 *base;

    genSetOff(gen, 1);
    base = gTaskMemory;
    t = (Task *)(base + 1);
    if (t->next != 0) {
        /* FAKE: values kept in variables, set in this order, to get the original registers */
        void *func = particleTask;
        s16 one = 1;
        s32 flag = 0x40000;   /* PF_CHILD_FREE */
        u32 start = (u32)base;

        do {
            if (t->used) {
                particle = (Particle *)t->data;
                if (t->func == func && particle->gen == gen && particle->life != 0) {
                    particle->life = one;
                    particle->flags |= flag;
                }
            }
            t = (Task *)(t->next * 4 + start);
        } while (t->next != 0);
    }
}

/* End: take the commands away and give back the memory of the trails. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
