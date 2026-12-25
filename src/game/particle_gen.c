#include "battle.h"
#include "game.h"
#include "battle_effect.h"
#include "game/particle_parts.h"

/* The generators that make particles, and the tasks of effects. */

const s32 gParticleTablePad = 0; /* aligns the next jump table: this was one file with particle.c */

void timelinesEndAll(void);
void genResetAll(void);

/* Everything about effects as at the start of a battle. */
void effectsReset(void) {
    u32 *memory;

    cameraFreePaths();
    memory = gTaskMemory;
    if (memory != 0) {
        Task *first = (Task *)(memory + 1);
        Task *end = gTaskMemoryEnd;

        first->prev = 0;
        first->next = ((u32)end - (u32)memory) >> 2;
        first->used = 0;
        end->prev = 1;
        end->next = 0;
        end->used = 1;
    }
    genResetAll();
    cameraScriptEndAll();
    timelinesEndAll();
    gFlashBackColor.r = 0;
    gFlashBackColor.g = 0;
    gFlashBackColor.b = 0;
    gFlashFrontColor.r = 0;
    gFlashFrontColor.g = 0;
    gFlashFrontColor.b = 0;
    gBlurOn = 0;
    gFogOn = 0;
}

/* Generator that is made while the game runs, with its script behind it. */
typedef struct {
    ParticleGen g;
    u8 script[4];
} NewGen;
typedef struct {
    Resource *next;
    u32 name;
    ResourceFlags flags;
    ParticleGen *data;
    NewGen gen;
} GenResource;
typedef struct { u16 code : 9, size : 6, jump : 1; } CommandHead16;

void genLink(ParticleGen *);

/* The next command of the script of a generator; some have a jump to it. */
static inline CommandHead16 *nextCommand(CommandHead16 *k) {
    if (k->jump) {
        return *(CommandHead16 **)((s32)k + (((*(u32 *)k >> 9 & 0x3F) + 3) & ~3));
    }
    return (CommandHead16 *)((s32)k + k->size);
}

/* Turn a generator on; with this flag its time starts anew. */
static inline void turnOn(ParticleGen *gen) {
    genLink(gen);
    if ((gen->flags >> 10) & 1) {
        gen->time = 0;
        gen->wait = 1;
    }
}

/* Turn a generator on or off (off: 1). */
static inline void turn(ParticleGen *gen, u32 off) {
    u32 flags = gen->flags;

    if (off) {
        if (!(flags & 1)) {
            genUnlink(gen);
        }
    } else if (flags & 1) {
        turnOn(gen);
    }
    gen->flags = (gen->flags & ~1) | off;
}

/* Copy a generator with its script, which is in one piece then. */
GenResource *genCopy(Resource *from, s32 owner) {
    ParticleGen *g = resourceData(from);
    ParticleGen *n;
    CommandHead16 *k, *head, *dst;
    GenResource *r;
    s32 size = sizeof(ParticleGen);

    k = (CommandHead16 *)g->script;
    if (k != 0) {
        do {
            size += k->size;
            k = nextCommand(k);
            if (k->code == 0) {
                size += k->size;
                break;
            }
        } while (k != 0);
    }
    size += sizeof(ParticleGen);
    r = memAlloc(size, owner, 1);
    resourceInit((Resource *)r);
    r->data = &r->gen.g;
    n = r->data;
    r->flags.type = ((ResourceFlags *)&from->flags)->type;
    r->flags.owner = ((ResourceFlags *)&from->flags)->owner;
    r->flags.pointer = 1;
    r->name = 0x6F646173; /* "sado" */
    r->flags.ready = 0;
    resourceAdd((Resource *)r, 0);
    n->start = g->start;
    n->length = g->length;
    n->time = g->time;
    n->interval = g->interval;
    n->wait = g->wait;
    n->more = g->more;
    n->flags = g->flags | 1;
    n->script = ((NewGen *)n)->script;
    dst = (CommandHead16 *)((NewGen *)n)->script;
    head = (CommandHead16 *)g->script;
    if (head != 0) {
        do {
            memcpy(dst, head, head->size);
            dst->jump = 0;
            head = nextCommand(head);
            if (dst->code == 0) {
                break;
            }
            dst = (CommandHead16 *)((s32)dst + dst->size);
        } while (head != 0);
    }
    turn(n, (n->flags >> 2) & 1);
    resourceUse((Resource *)r);
    return r;
}

/* Where a wave is now. */
static inline s32 waveNow(ParticleGen *gen, Wave *w) {
    s32 v;

    if (w->speed != 0) {
        v = rsin(((u16)gen->time & 0xFFF) * w->speed + w->phase) * w->size * 16;
    } else {
        v = 0;
    }
    return v;
}

/* Run a script again for a particle that is there already: only what has no part of chance in it. */
void particleUpdateFromScript(ParticleGen *gen, Particle *particle) {
    ParticleCommand *command;
    VECTOR unused;
    VECTOR values;
    VECTOR scale;
    u16 head[2];

    for (command = (ParticleCommand *)gen->script; command != 0;) {
        *(u16 *)head = command->head;
        if (((CommandHead *)head)->code == 0) {
            break;
        }
#define now(n) waveNow(gen, (Wave *)&command->v[(n) * 4])
        switch (((CommandHead *)head)->code) {
        case PTC_POS:
            particle->x = command->v[0] << 16;
            particle->y = command->v[1] << 16;
            particle->z = command->v[2] << 16;
            break;
        case PTC_SCALE:
            particle->scaleX = command->v[0];
            particle->scaleY = command->v[1];
            particle->scaleZ = command->v[2];
            break;
        case PTC_ROT:
            particle->rotX = command->v[0];
            particle->rotY = command->v[1];
            particle->rotZ = command->v[2];
            break;
        case PTC_RGB:
            particle->fineColor.v[0] = command->v[0];
            particle->fineColor.v[1] = command->v[1];
            particle->fineColor.v[2] = command->v[2];
            break;
        case PTC_POS_SIN:
            values.vx = now(0);
            values.vy = now(1);
            values.vz = now(2);
            particle->x += values.vx;
            particle->y += values.vy;
            particle->z += values.vz;
            break;
        case PTC_SCALE_SIN:
            particle->scaleX += now(0) >> 16;
            particle->scaleY += now(1) >> 16;
            particle->scaleZ += now(2) >> 16;
            break;
        case PTC_SCALE_VEC_SIN:
            particle->scaleStepX += now(0) >> 16;
            particle->scaleStepY += now(1) >> 16;
            particle->scaleStepZ += now(2) >> 16;
            break;
        case PTC_ROT_VEC:
            particle->turnX = command->v[0];
            particle->turnY = command->v[1];
            particle->turnZ = command->v[2];
            break;
        case PTC_ROT_SIN:
            particle->rotX += now(0) >> 16;
            particle->rotY += now(1) >> 16;
            particle->rotZ += now(2) >> 16;
            break;
        case PTC_ROT_VEC_SIN:
            particle->turnX += now(0) >> 16;
            particle->turnY += now(1) >> 16;
            particle->turnZ += now(2) >> 16;
            break;
        case PTC_RGB_SIN:
            particle->fineColor.v[0] += now(0) >> 16;
            particle->fineColor.v[1] += now(1) >> 16;
            particle->fineColor.v[2] += now(2) >> 16;
            break;
        case PTC_RGB_VEC_SIN:
            particle->colorStepR += now(0) >> 16;
            particle->colorStepG += now(1) >> 16;
            particle->colorStepB += now(2) >> 16;
            break;
        case PTC_RGB_VEC:
            particle->colorStepR = command->v[0];
            particle->colorStepG = command->v[1];
            particle->colorStepB = command->v[2];
            break;
        }
        if (((CommandHead *)head)->jump) {
            command = *(ParticleCommand **)((u8 *)command + ((((CommandHead *)command)->size + 3) & 0x7C));
        } else {
            command = (ParticleCommand *)((u8 *)command + ((CommandHead *)head)->size);
        }
    }
    if (*(s32 *)&particle->rotX != 0 || particle->rotZ != 0) {
        if (((u16 *)&particle->flags)[1] & 1) {    /* PF_ZYX */
            RotMatrixZYX_gte((SVECTOR *)&particle->rotX, &particle->m);
        } else {
            RotMatrix_gte((SVECTOR *)&particle->rotX, &particle->m);
        }
    } else {
        particle->m = gNoRotation;
    }
    if (*(s32 *)&particle->scaleX != 0 || particle->scaleZ != 0) {
        scale.vx = particle->scaleX;
        scale.vy = particle->scaleY;
        scale.vz = particle->scaleZ;
        ScaleMatrix(&particle->m, &scale);
    }
    if (particle->turnX != 0 || *(s32 *)&particle->turnY != 0) {
        particle->flags |= 1 << PF_TURNS;
    }
    if (*(s32 *)&particle->scaleX != 0x10001000 || *(s32 *)&particle->scaleZ != 0x1000 || *(s32 *)&particle->scaleStepY != 0) {
        particle->flags |= 1 << PF_GROWS;
    }
}

/* Turn off the generators that belong to `name`; their particles without a limit end. */
void genEndByName(s32 name) {
    Resource *res = 0;
    ParticleGen *gen;
    Task *task;

    while ((res = resourceFindNext(res, 10, name)) != 0) {
        gen = resourceData(res);
        turnOff(gen);
        if (gTaskMemory != 0) {
        restart:
            task = (Task *)(gTaskMemory + 1);
            if (task->next != 0) {
                do {
                    if (task->used && task->func == particleTask) {
                        Particle *particle = (Particle *)task->data;

                        if (particle->gen == gen) {
                            if (particle->life == 0) {
                                particleEnd(particle);
                                goto restart;
                            }
                            particle->life = 1;
                        }
                    }
                    task = taskAt(task->next);
                } while (task->next != 0);
            }
        }
    }
}

/* What a task does after the others have run. */
void taskSetDraw(void *task, void *draw) {
    ((void **)task)[-1] = draw;
}

/* What a task does in each frame. */
void taskSetFunc(void *task, void *func) {
    ((void **)task)[-2] = func;
}

/* Make the task memory. */
void taskMemoryMake(s32 size, s32 owner) {
    u32 *memory;
    Task *first;
    Task *end;

    memNameNext(gTaskMemoryName);
    memory = memAlloc(size, owner, 1);
    gTaskMemory = memory;
    gTaskMemoryEnd = end = (Task *)((u8 *)memory + size - TASK_HEAD);
    gTaskLastBeforeFree = 0;
    gTaskCount = 0;
    gFogOn = 0;
    first = (Task *)(memory + 1);
    first->prev = 0;
    first->next = ((u32)end - (u32)memory) >> 2;
    first->used = 0;
    end->prev = 1;
    end->next = 0;
    end->used = 1;
}

/* Do what a task does after the others. */
void taskDraw(void *task) {
    ((void (**)(void *))task)[-1](task);
}

/* Put a generator into the list. */
void genLink(ParticleGen *gen) {
    gen->next = gParticleGens;
    gParticleGens = gen;
    gen->time = 0;
    gen->wait = gen->interval;
}

/* Take it out of the list. */
void genUnlink(ParticleGen *g) {
    ParticleGen *prev = 0;
    ParticleGen *gen;

    for (gen = gParticleGens; gen != 0; gen = gen->next) {
        if (gen == g) {
            if (prev != 0) {
                prev->next = gen->next;
            } else {
                gParticleGens = gen->next;
            }
            return;
        }
        prev = gen;
    }
}

/* Make a particle; it is an error if there is no memory. */
void *genMakeParticle(ParticleGen *gen) {
    Particle *particle = particleMakeAll(gen);

    if (particle == 0) {
        errorStop();
    }
    return particle;
}

/* Give the task memory back. */
void taskMemoryFree(void) {
    memFree(gTaskMemory);
    gTaskMemory = 0;
    gTaskLastBeforeFree = 0;
    gTaskMemoryEnd = 0;
    gFogOn = 0;
}

/* All generators as at the start. */
void genResetAll(void) {
    Resource *res = 0;

    gParticleFrames = 0;
    while ((res = resourceFindNext(res, 10, 0)) != 0) {
        ParticleGen *gen = resourceData(res);
        u32 flags = gen->flags;
        u32 off = (flags >> 2) & 1;

        gen->time = 0;
        if (off) {
            if (!(flags & 1)) {
                genUnlink(gen);
            }
        } else if (flags & 1) {
            turnOn(gen);
        }
        gen->wait = 1;
        gen->flags = (gen->flags & ~1) | off;
    }
}

/* No generators, no flash, no fog. */
void particlesClear(void) {
    gParticleGens = 0;
    gTasksPutAway = 0;
    gTaskCount = 0;
    gFlashBackColor.r = 0;
    gFlashBackColor.g = 0;
    gFlashBackColor.b = 0;
    gFlashFrontColor.r = 0;
    gFlashFrontColor.g = 0;
    gFlashFrontColor.b = 0;
    gBlurOn = 0;
    gFogOn = 0;
    charsSetFog(0);
}

#define scriptOf(r) (((ParticleGen *)resourceData(r))->script)

/* Set the place in the script of a generator. */
void genSetPos(Resource *res, SVECTOR *pos) {
    ParticleCommand *command = particleFindCommand(scriptOf(res), PTC_POS);

    if (command != 0) {
        command->v[0] = pos->vx;
        command->v[1] = pos->vy;
        command->v[2] = pos->vz;
    }
}

/* Get it. */
void genGetPos(Resource *res, SVECTOR *pos) {
    ParticleCommand *command = particleFindCommand(scriptOf(res), PTC_POS);

    if (command != 0) {
        pos->vx = command->v[0];
        pos->vy = command->v[1];
        pos->vz = command->v[2];
    }
}

/* Set the matrix it starts with. */
void genSetMatrix(Resource *res, MATRIX *matrix) {
    ParticleCommand *command = particleFindCommand(scriptOf(res), PTC_REF_MATRIX);

    if (command != 0) {
        command->v[1] = (u32)matrix;
        command->v[2] = (u32)matrix >> 16;
    }
}

/* Start a generator, from the beginning. */
void genStart(Resource *res) {
    ParticleGen *gen = resourceData(res);

    if (gen->flags & 1) {
        turnOn(gen);
    }
    gen->wait = 1;
    gen->time = 0;
    gen->flags &= ~1;
}

/* Stop a generator; its particles live on. */
void genStop(Resource *res) {
    ParticleGen *gen = resourceData(res);

    if (!(gen->flags & 1)) {
        genUnlink(gen);
    }
    gen->flags |= 1;
}

/* Start all with this name. */
void genStartByName(s32 name) {
    Resource *res = 0;

    while ((res = resourceFindNext(res, 10, name)) != 0) {
        ParticleGen *gen = resourceData(res);

        if (gen->flags & 1) {
            turnOn(gen);
        }
        gen->time = 0;
        gen->wait = 1;
        gen->flags &= ~1;
    }
}

/* Stop all with this name. */
void genStopByName(s32 name) {
    Resource *res = 0;

    while ((res = resourceFindNext(res, 10, name)) != 0) {
        ParticleGen *gen = resourceData(res);

        if (!(gen->flags & 1)) {
            genUnlink(gen);
        }
        gen->flags = (gen->flags & ~1) | 1;
    }
}

void L8003F63C(void) asm(".L8003F63C");   /* an endless loop inside another function: stop */

/* Memory for a task that must exist: when there is none left, the particles that have a limit go, one by one. */
static inline void *needTask(s32 size, void *func) {
    void *r;
    Task *task;
    Particle *particle;

outer:
    for (;;) {
        r = taskAlloc(size, func);
        if (r != 0) {
            return r;
        }
        task = (Task *)(gTaskMemory + 1);
        while (task->next != 0) {
            if (task->used) {
                particle = (Particle *)task->data;
                if (task->func == (void *)particleTask && particle->life != 0) {
                    particleEnd(particle);
                    goto outer;
                }
            }
            task = taskAt(task->next);
        }
        L8003F63C();
    }
}

/* Call something later. */
typedef struct {
    s32 time;
    s32 arg;
    void (*func)(s32);
} DelayedCall;
void callLaterTask(DelayedCall *);

/* Call func(arg) after this many frames. */
void callLater(s32 frames, void (*func)(s32), s32 arg) {
    DelayedCall *call = needTask(sizeof(DelayedCall), callLaterTask);

    call->time = frames;
    call->func = func;
    call->arg = arg;
}

/* Every particle of the generator g: `found` runs for it, and can start again from `again` when the list has changed. */
#define eachParticle(g, found) \
    if (gTaskMemory == 0) { \
        return; \
    } \
again: \
    t = (Task *)(gTaskMemory + 1); \
    if (t->next == 0) { \
        return; \
    } \
    do { \
        if (t->used && t->func == particleTask) { \
            Particle *o = (Particle *)t->data; \
            if (o->gen == g) { \
                found \
            } \
        } \
        t = taskAt(t->next); \
    } while (t->next != 0);
#define endNow \
    particleEnd(o); \
    goto again;
#define endSoon \
    if (o->life == 0) { \
        particleEnd(o); \
        goto again; \
    } \
    o->life = 1;

/* Turn a generator off, with all its particles. */
void genKill(Resource *res) {
    ParticleGen *gen = resourceData(res);
    Task *t;

    turnOff(gen);
    eachParticle(gen, endNow)
}

/* Is this the last frame of a particle? It is when its life is over or it goes below its ground. */
s32 particleIsLastFrame(Particle *particle) {
    s32 life = particle->life;
    s32 y;
    s32 speed;
    s32 n;
    s32 accel;

    if (life != 0 && life - gFrames <= 0) {
        return 1;
    }
    y = particle->y;
    speed = particle->vy;
    accel = particle->ay;
    for (n = gFrames; n != 0; n--) {
        y += speed << gGteShift;
        speed += accel;
        if (particle->drag != 0) {
            speed = ((speed >> 6) * particle->drag) >> 6;
        }
    }
    if (flag(particle, PF_BOUNCE) && (((u16)particle->ground << gGteShift) << 16) < y) {
        return 1;
    }
    return 0;
}

/* How much memory a copy of the generator takes. */
s32 genCopySize(ParticleGen *gen) {
    u16 *k = (u16 *)gen->script;
    s32 size = sizeof(ParticleGen);

    if (k != 0) {
        do {
            u32 head = *k;

            size += (head >> 9) & 0x3F;
            if (head & 0x8000) {
                k = *(u16 **)((u8 *)k + ((((*(u32 *)k >> 9) & 0x3F) + 3) & ~3));
            } else {
                k = (u16 *)((u8 *)k + ((head >> 9) & 0x3F));
            }
            if (!(*k & 0x1FF)) {
                size += (*k >> 9) & 0x3F;
                break;
            }
        } while (k != 0);
    }
    return size;
}

/* Put the tasks and generators away; tasksBringBack brings them back. */
s32 *tasksPutAway(s32 owner) {
    s32 *save = memAlloc(12, owner, 1);
    s32 taskMemory, b, particleGens, n;

    memClear(save, 12);
    taskMemory = (s32)gTaskMemory;
    b = (s32)gTaskMemoryEnd;
    particleGens = (s32)gParticleGens;
    n = gTasksPutAway;
    gTaskLastBeforeFree = 0;
    gTaskMemory = 0;
    gTaskMemoryEnd = 0;
    gParticleGens = 0;
    save[0] = taskMemory;
    save[1] = b;
    save[2] = particleGens;
    gTasksPutAway = n + 1;
    return save;
}

/* ... bring them back. */
void tasksBringBack(s32 *save) {
    gTaskMemory = (u32 *)save[0];
    gTaskMemoryEnd = (Task *)save[1];
    gParticleGens = (ParticleGen *)save[2];
    gTasksPutAway--;
    memFree(save);
}

/* A generator from a file: its script comes right after it. */
void genFromFile(NewGen *n) {
    if (n->g.script == 0) {
        n->g.script = n->script;
        n->g.flags |= 1;
        turn(&n->g, (n->g.flags >> 2) & 1);
    }
}

/* Fog for the characters, too. */
void charsSetFog(s32 isOn) {
    s32 i;
    BattleChar *who;

    gFogOn = isOn;
    if ((u8)isOn != 0) {
        i = 0;
        while ((who = lookupChar(i++)) != 0) {
            actorSetDraw(who->actor, (void *)fighterDraw);
        }
    } else {
        i = 0;
        while ((who = lookupChar(i++)) != 0) {
            if ((void *)who->actor->draw == (void *)fighterDraw) {
                actorResetDraw(who->actor);
            }
        }
    }
}

/* For tasks that draw nothing. */
void taskDrawNothing(void) {
}

/* The next particle of a generator after prev; 0: the first one. */
Particle *genNextParticle(Particle *prev, Resource *res) {
    Task *task;
    Particle *particle;
    s32 next;
    ParticleGen *gen = resourceData(res);

    if (gTaskMemory == 0) {
        goto none;
    }
    if (prev == 0) {
        task = (Task *)(gTaskMemory + 1);
    } else {
        next = ((Task *)((u8 *)prev - TASK_HEAD))->next;
        if (next == 0) {
            goto none;
        }
        task = taskAt(next);
    }
    while (task->next != 0) {
        if (task->used && task->func == (void *)particleTask) {
            particle = (Particle *)task->data;
            if (particle->gen == gen) {
                return particle;
            }
        }
        task = taskAt(task->next);
    }
none:
    return 0;
}

/* The next task after prev that runs func; prev = 0: the first one. */
void *taskFindNext(void *prev, void *func) {
    Task *task;

    if (gTaskMemory == 0) {
        return 0;
    }
    if (prev == 0) {
        task = (Task *)(gTaskMemory + 1);
    } else {
        task = taskAt(((Task *)((u8 *)prev - TASK_HEAD))->next);
    }
    while (task->next != 0) {
        if (task->used && task->func == func) {
            return task->data;
        }
        task = taskAt(task->next);
    }
    return 0;
}

/* How long a generator runs. */
s16 genLength(Resource *res) {
    return ((ParticleGen *)resourceData(res))->length;
}

/* Turn a generator off or on; its particles stay. */
void genSetOff(void *gen, s32 off) {
#define g ((ParticleGen *)gen)
    if (off != 0) {
        if (!(g->flags & 1)) {
            genUnlink(g);
        }
    } else if (g->flags & 1) {
        turnOn(g);
    }
    g->flags = (g->flags & ~1) | (off & 1);
#undef g
}

/* As genKill. */
void genKillNow(ParticleGen *gen) {
    Task *t;

    turnOff(gen);
    eachParticle(gen, endNow)
}

/* Turn it off; its particles with a limit end in the next frame, so what follows them still comes. */
void genEnd(ParticleGen *gen) {
    Task *t;

    turnOff(gen);
    eachParticle(gen, endSoon)
}

/* The same for a resource. */
void genEndRes(Resource *res) {
    ParticleGen *gen = resourceData(res);
    Task *t;

    turnOff(gen);
    eachParticle(gen, endSoon)
}

/* End a particle. */
void particleEnd(void *task) {
    Particle *particle = task;

    if ((s32)particle->flags < 0) {    /* PF_CLEAN_UP */
        if (particle->res != 0) {
            if (flag(particle, PF_OWN_ACTOR)) {
                actorFree(resourceData(particle->res));
                resourceUnwrap(particle->res);
            } else if ((particle->res->flags & 0x3F) == 0x11) {
                lightOff(particle->number);
            }
        }
        if (gProgramKind == 1) {
            if (gOtherTarget.actor == (Actor *)particle) {
                gOtherTarget.actor = 0;
            }
            if (gOtherCaster.actor == (Actor *)particle) {
                gOtherCaster.actor = 0;
            }
        }
    }
    taskFree(particle);
}

/* The color of the light that is everywhere (GTE back color). */
void backColorSet(s32 r, s32 g, s32 b) {
    SetBackColor(r, g, b);
    gBackColor.r = r;
    gBackColor.g = g;
    gBackColor.b = b;
}

/* Cover the screen with a color. */
void screenCover(CVECTOR *color, s32 blend, u32 *ot) {
    coverScreen(ot, color, blend);
}

/* Particles must not go on to a generator that is no longer there. */
void particlesForgetGen(Resource *res) {
    u32 *memory = gTaskMemory;
    Task *task;

    if (memory != 0) {
        for (task = (Task *)(memory + 1); task->next != 0; task = taskAt(task->next)) {
            if (task->used && task->func == (void *)particleTask) {
                Particle *particle = (Particle *)task->data;

                if (particle->after == res) {
                    particle->after = 0;
                }
            }
        }
    }
}

/* A sound (0x16): it follows the particle and stops with it. */
void particleSoundTask(Particle *arg) {
    s32 pan;
    s32 volume;
    Particle *particle = arg;

    if (particleIsLastFrame(arg) & 0xFF) {
        ((s32 (*)(s32))soundStop)(arg->number); /* FAKE: the second argument is missing */
    }
    particleSoundPlace(particle, &pan, &volume);
    soundVolume(0, particle->number, volume);
    soundPan(0, particle->number, pan);
}

/* The ground (0x13) as a particle. */
void particleDrawGround(Particle *arg) {
    u8 out;
    Particle *particle;
    Ground *g;

    out = particleSetGte(arg);
    particle = arg;
    g = resourceData(particle->res);
    if (out == 0) {
#define half(offset) (*(u16 *)((u8 *)g + (offset)))
        half(0x1C) = particle->depth;
        if (particle->flags & 7) {
            half(0x12) |= 2;
            half(0x18) |= 0x62;
            half(0x18) |= ((*(u8 *)&particle->flags & 7) - 1) << 5;
        } else {
            half(0x12) &= ~2;
            half(0x18) &= ~2;
        }
        if (flag(particle, PF_FAR)) {
            half(0x12) |= 0x8000;
        } else {
            half(0x12) &= 0x7FFF;
        }
        *(s32 *)((u8 *)g + 0x14) = *(s32 *)&particle->color;
        groundDraw(g, gOt);
    }
}

/* Memory for a task that must exist: particles make room for it. */
void *taskAllocMust(s32 size, void *func) {
    return needTask(size, func);
}

/* A generator's turn, for a task of its own. */
void genTask(ParticleGen *gen) {
    if (--gen->wait == -1) {
        makeParticles(gen);
        gen->wait = gen->interval;
        if (maxDelay(gen)) {
            gen->wait += (rand() % maxDelay(gen)) * 2;
        }
    }
}

/* Let a new particle pass one frame. */
void particleFirstFrame(void *task) {
    taskSetFunc(task, particleTask);
}

/* PF_FORWARD: turn it to where it flies. */
void particleTurnForward(Particle *particle) {
    VECTOR v;
    VECTOR squares;
    SVECTOR rot;
    MATRIX matrix;
    s32 flat;

    v.vx = particle->vx >> 8;
    v.vy = particle->vy >> 8;
    v.vz = particle->vz >> 8;
    Square0(&v, &squares);
    flat = SquareRoot0(squares.vx + squares.vz);
    rot.vx = 0;
    rot.vy = -ratan2(v.vz, v.vx);
    if ((particle->flags >> PF_FORWARD) & 2) {
        rot.vz = 0;
    } else {
        rot.vz = ratan2(v.vy, flat);
    }
    RotMatrix(&rot, &matrix);
    MulMatrix0(&matrix, &particle->m, &particle->m);
}

/* Where a wave is now. */
s32 waveValue(Wave *w, ParticleGen *gen) {
    s32 r = 0;

    if (w->speed != 0) {
        r = rsin(((u16)gen->time & 0xFFF) * w->speed + w->phase) * w->size * 16;
    }
    return r;
}

/* The task of callLater. */
void callLaterTask(DelayedCall *call) {
    call->time -= gFrames;
    if (call->time < 0) {
        call->func(call->arg);
        taskFree(call);
    }
}

void SetFogNearFar(s32 near, s32 far, s32 h);

/* Where the fog begins and where it is thickest. */
void fogSetNearFar(s32 near, s32 far, s32 h) {
    SetFogNearFar(near, far, h);
    gFogNear = near;
    gFogFar = far;
}

/* The color of the fog. */
void fogSetColor(s32 r, s32 g, s32 b) {
    SetFarColor(r, g, b);
    gFogColor.r = r;
    gFogColor.g = g;
    gFogColor.b = b;
}
