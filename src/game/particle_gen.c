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
static inline void turnOn(ParticleGen *g) {
    genLink(g);
    if ((g->flags >> 10) & 1) {
        g->time = 0;
        g->wait = 1;
    }
}

/* Turn a generator on or off (off: 1). */
static inline void turn(ParticleGen *g, u32 off) {
    u32 flags = g->flags;

    if (off) {
        if (!(flags & 1)) {
            genUnlink(g);
        }
    } else if (flags & 1) {
        turnOn(g);
    }
    g->flags = (g->flags & ~1) | off;
}

/* Copy a generator with its script, which is in one piece then. */
GenResource *genCopy(Resource *from, s32 owner) {
    ParticleGen *g = resourceData(from);
    ParticleGen *n;
    CommandHead16 *k, *k2, *dst;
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
    k2 = (CommandHead16 *)g->script;
    if (k2 != 0) {
        do {
            memcpy(dst, k2, k2->size);
            dst->jump = 0;
            k2 = nextCommand(k2);
            if (dst->code == 0) {
                break;
            }
            dst = (CommandHead16 *)((s32)dst + dst->size);
        } while (k2 != 0);
    }
    turn(n, (n->flags >> 2) & 1);
    resourceUse((Resource *)r);
    return r;
}

/* Where a wave is now. */
static inline s32 waveNow(ParticleGen *g, Wave *w) {
    s32 v;

    if (w->speed != 0) {
        v = rsin(((u16)g->time & 0xFFF) * w->speed + w->phase) * w->size * 16;
    } else {
        v = 0;
    }
    return v;
}

/* Run a script again for a particle that is there already: only what has no part of chance in it. */
void particleUpdateFromScript(ParticleGen *g, Particle *o) {
    ParticleCommand *k;
    VECTOR unused;
    VECTOR d;
    VECTOR scale;
    u16 head[2];

    for (k = (ParticleCommand *)g->script; k != 0;) {
        *(u16 *)head = k->head;
        if (((CommandHead *)head)->code == 0) {
            break;
        }
#define now(n) waveNow(g, (Wave *)&k->v[(n) * 4])
        switch (((CommandHead *)head)->code) {
        case PTC_POS:
            o->x = k->v[0] << 16;
            o->y = k->v[1] << 16;
            o->z = k->v[2] << 16;
            break;
        case PTC_SCALE:
            o->scaleX = k->v[0];
            o->scaleY = k->v[1];
            o->scaleZ = k->v[2];
            break;
        case PTC_ROT:
            o->rotX = k->v[0];
            o->rotY = k->v[1];
            o->rotZ = k->v[2];
            break;
        case PTC_RGB:
            o->fineColor.v[0] = k->v[0];
            o->fineColor.v[1] = k->v[1];
            o->fineColor.v[2] = k->v[2];
            break;
        case PTC_POS_SIN:
            d.vx = now(0);
            d.vy = now(1);
            d.vz = now(2);
            o->x += d.vx;
            o->y += d.vy;
            o->z += d.vz;
            break;
        case PTC_SCALE_SIN:
            o->scaleX += now(0) >> 16;
            o->scaleY += now(1) >> 16;
            o->scaleZ += now(2) >> 16;
            break;
        case PTC_SCALE_VEC_SIN:
            o->scaleStepX += now(0) >> 16;
            o->scaleStepY += now(1) >> 16;
            o->scaleStepZ += now(2) >> 16;
            break;
        case PTC_ROT_VEC:
            o->turnX = k->v[0];
            o->turnY = k->v[1];
            o->turnZ = k->v[2];
            break;
        case PTC_ROT_SIN:
            o->rotX += now(0) >> 16;
            o->rotY += now(1) >> 16;
            o->rotZ += now(2) >> 16;
            break;
        case PTC_ROT_VEC_SIN:
            o->turnX += now(0) >> 16;
            o->turnY += now(1) >> 16;
            o->turnZ += now(2) >> 16;
            break;
        case PTC_RGB_SIN:
            o->fineColor.v[0] += now(0) >> 16;
            o->fineColor.v[1] += now(1) >> 16;
            o->fineColor.v[2] += now(2) >> 16;
            break;
        case PTC_RGB_VEC_SIN:
            o->colorStepR += now(0) >> 16;
            o->colorStepG += now(1) >> 16;
            o->colorStepB += now(2) >> 16;
            break;
        case PTC_RGB_VEC:
            o->colorStepR = k->v[0];
            o->colorStepG = k->v[1];
            o->colorStepB = k->v[2];
            break;
        }
        if (((CommandHead *)head)->jump) {
            k = *(ParticleCommand **)((u8 *)k + ((((CommandHead *)k)->size + 3) & 0x7C));
        } else {
            k = (ParticleCommand *)((u8 *)k + ((CommandHead *)head)->size);
        }
    }
    if (*(s32 *)&o->rotX != 0 || o->rotZ != 0) {
        if (((u16 *)&o->flags)[1] & 1) {    /* PF_ZYX */
            RotMatrixZYX_gte((SVECTOR *)&o->rotX, &o->m);
        } else {
            RotMatrix_gte((SVECTOR *)&o->rotX, &o->m);
        }
    } else {
        o->m = gNoRotation;
    }
    if (*(s32 *)&o->scaleX != 0 || o->scaleZ != 0) {
        scale.vx = o->scaleX;
        scale.vy = o->scaleY;
        scale.vz = o->scaleZ;
        ScaleMatrix(&o->m, &scale);
    }
    if (o->turnX != 0 || *(s32 *)&o->turnY != 0) {
        o->flags |= 1 << PF_TURNS;
    }
    if (*(s32 *)&o->scaleX != 0x10001000 || *(s32 *)&o->scaleZ != 0x1000 || *(s32 *)&o->scaleStepY != 0) {
        o->flags |= 1 << PF_GROWS;
    }
}

/* Turn off the generators that belong to `name`; their particles without a limit end. */
void genEndByName(s32 name) {
    Resource *r = 0;
    ParticleGen *g;
    Task *t;

    while ((r = resourceFindNext(r, 10, name)) != 0) {
        g = resourceData(r);
        turnOff(g);
        if (gTaskMemory != 0) {
        restart:
            t = (Task *)(gTaskMemory + 1);
            if (t->next != 0) {
                do {
                    if (t->used && t->func == particleTask) {
                        Particle *o = (Particle *)t->data;

                        if (o->gen == g) {
                            if (o->life == 0) {
                                particleEnd(o);
                                goto restart;
                            }
                            o->life = 1;
                        }
                    }
                    t = taskAt(t->next);
                } while (t->next != 0);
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
void genLink(ParticleGen *g) {
    g->next = gParticleGens;
    gParticleGens = g;
    g->time = 0;
    g->wait = g->interval;
}

/* Take it out of the list. */
void genUnlink(ParticleGen *g) {
    ParticleGen *prev = 0;
    ParticleGen *p;

    for (p = gParticleGens; p != 0; p = p->next) {
        if (p == g) {
            if (prev != 0) {
                prev->next = p->next;
            } else {
                gParticleGens = p->next;
            }
            return;
        }
        prev = p;
    }
}

/* Make a particle; it is an error if there is no memory. */
void *genMakeParticle(ParticleGen *g) {
    Particle *o = particleMakeAll(g);

    if (o == 0) {
        errorStop();
    }
    return o;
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
    Resource *r = 0;

    gParticleFrames = 0;
    while ((r = resourceFindNext(r, 10, 0)) != 0) {
        ParticleGen *g = resourceData(r);
        u32 flags = g->flags;
        u32 off = (flags >> 2) & 1;

        g->time = 0;
        if (off) {
            if (!(flags & 1)) {
                genUnlink(g);
            }
        } else if (flags & 1) {
            turnOn(g);
        }
        g->wait = 1;
        g->flags = (g->flags & ~1) | off;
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
void genSetPos(Resource *r, SVECTOR *pos) {
    ParticleCommand *k = particleFindCommand(scriptOf(r), PTC_POS);

    if (k != 0) {
        k->v[0] = pos->vx;
        k->v[1] = pos->vy;
        k->v[2] = pos->vz;
    }
}

/* Get it. */
void genGetPos(Resource *r, SVECTOR *pos) {
    ParticleCommand *k = particleFindCommand(scriptOf(r), PTC_POS);

    if (k != 0) {
        pos->vx = k->v[0];
        pos->vy = k->v[1];
        pos->vz = k->v[2];
    }
}

/* Set the matrix it starts with. */
void genSetMatrix(Resource *r, MATRIX *m) {
    ParticleCommand *k = particleFindCommand(scriptOf(r), PTC_REF_MATRIX);

    if (k != 0) {
        k->v[1] = (u32)m;
        k->v[2] = (u32)m >> 16;
    }
}

/* Start a generator, from the beginning. */
void genStart(Resource *r) {
    ParticleGen *g = resourceData(r);

    if (g->flags & 1) {
        turnOn(g);
    }
    g->wait = 1;
    g->time = 0;
    g->flags &= ~1;
}

/* Stop a generator; its particles live on. */
void genStop(Resource *r) {
    ParticleGen *g = resourceData(r);

    if (!(g->flags & 1)) {
        genUnlink(g);
    }
    g->flags |= 1;
}

/* Start all with this name. */
void genStartByName(s32 name) {
    Resource *r = 0;

    while ((r = resourceFindNext(r, 10, name)) != 0) {
        ParticleGen *g = resourceData(r);

        if (g->flags & 1) {
            turnOn(g);
        }
        g->time = 0;
        g->wait = 1;
        g->flags &= ~1;
    }
}

/* Stop all with this name. */
void genStopByName(s32 name) {
    Resource *r = 0;

    while ((r = resourceFindNext(r, 10, name)) != 0) {
        ParticleGen *g = resourceData(r);

        if (!(g->flags & 1)) {
            genUnlink(g);
        }
        g->flags = (g->flags & ~1) | 1;
    }
}

void L8003F63C(void) asm(".L8003F63C");   /* an endless loop inside another function: stop */

/* Memory for a task that must exist: when there is none left, the particles that have a limit go, one by one. */
static inline void *needTask(s32 size, void *func) {
    void *r;
    Task *t;
    Particle *o;

outer:
    for (;;) {
        r = taskAlloc(size, func);
        if (r != 0) {
            return r;
        }
        t = (Task *)(gTaskMemory + 1);
        while (t->next != 0) {
            if (t->used) {
                o = (Particle *)t->data;
                if (t->func == (void *)particleTask && o->life != 0) {
                    particleEnd(o);
                    goto outer;
                }
            }
            t = taskAt(t->next);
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
    DelayedCall *o = needTask(sizeof(DelayedCall), callLaterTask);

    o->time = frames;
    o->func = func;
    o->arg = arg;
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
void genKill(Resource *r) {
    ParticleGen *g = resourceData(r);
    Task *t;

    turnOff(g);
    eachParticle(g, endNow)
}

/* Is this the last frame of a particle? It is when its life is over or it goes below its ground. */
s32 particleIsLastFrame(Particle *o) {
    s32 life = o->life;
    s32 y;
    s32 speed;
    s32 n;
    s32 a;

    if (life != 0 && life - gFrames <= 0) {
        return 1;
    }
    y = o->y;
    speed = o->vy;
    a = o->ay;
    for (n = gFrames; n != 0; n--) {
        y += speed << gGteShift;
        speed += a;
        if (o->drag != 0) {
            speed = ((speed >> 6) * o->drag) >> 6;
        }
    }
    if (flag(o, PF_BOUNCE) && (((u16)o->ground << gGteShift) << 16) < y) {
        return 1;
    }
    return 0;
}

/* How much memory a copy of the generator takes. */
s32 genCopySize(ParticleGen *g) {
    u16 *k = (u16 *)g->script;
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
    s32 a, b, c, n;

    memClear(save, 12);
    a = (s32)gTaskMemory;
    b = (s32)gTaskMemoryEnd;
    c = (s32)gParticleGens;
    n = gTasksPutAway;
    gTaskLastBeforeFree = 0;
    gTaskMemory = 0;
    gTaskMemoryEnd = 0;
    gParticleGens = 0;
    save[0] = a;
    save[1] = b;
    save[2] = c;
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
void charsSetFog(s32 on) {
    s32 i;
    BattleChar *c;

    gFogOn = on;
    if ((u8)on != 0) {
        i = 0;
        while ((c = lookupChar(i++)) != 0) {
            actorSetDraw(c->actor, (void *)fighterDraw);
        }
    } else {
        i = 0;
        while ((c = lookupChar(i++)) != 0) {
            if ((void *)c->actor->draw == (void *)fighterDraw) {
                actorResetDraw(c->actor);
            }
        }
    }
}

/* For tasks that draw nothing. */
void taskDrawNothing(void) {
}

/* The next particle of a generator after prev; 0: the first one. */
Particle *genNextParticle(Particle *prev, Resource *r) {
    Task *t;
    Particle *o;
    s32 next;
    ParticleGen *g = resourceData(r);

    if (gTaskMemory == 0) {
        goto none;
    }
    if (prev == 0) {
        t = (Task *)(gTaskMemory + 1);
    } else {
        next = ((Task *)((u8 *)prev - TASK_HEAD))->next;
        if (next == 0) {
            goto none;
        }
        t = taskAt(next);
    }
    while (t->next != 0) {
        if (t->used && t->func == (void *)particleTask) {
            o = (Particle *)t->data;
            if (o->gen == g) {
                return o;
            }
        }
        t = taskAt(t->next);
    }
none:
    return 0;
}

/* The next task after prev that runs func; prev = 0: the first one. */
void *taskFindNext(void *prev, void *func) {
    Task *t;

    if (gTaskMemory == 0) {
        return 0;
    }
    if (prev == 0) {
        t = (Task *)(gTaskMemory + 1);
    } else {
        t = taskAt(((Task *)((u8 *)prev - TASK_HEAD))->next);
    }
    while (t->next != 0) {
        if (t->used && t->func == func) {
            return t->data;
        }
        t = taskAt(t->next);
    }
    return 0;
}

/* How long a generator runs. */
s16 genLength(Resource *r) {
    return ((ParticleGen *)resourceData(r))->length;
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
void genKillNow(ParticleGen *g) {
    Task *t;

    turnOff(g);
    eachParticle(g, endNow)
}

/* Turn it off; its particles with a limit end in the next frame, so what follows them still comes. */
void genEnd(ParticleGen *g) {
    Task *t;

    turnOff(g);
    eachParticle(g, endSoon)
}

/* The same for a resource. */
void genEndRes(Resource *r) {
    ParticleGen *g = resourceData(r);
    Task *t;

    turnOff(g);
    eachParticle(g, endSoon)
}

/* End a particle. */
void particleEnd(void *task) {
    Particle *o = task;

    if ((s32)o->flags < 0) {    /* PF_CLEAN_UP */
        if (o->res != 0) {
            if (flag(o, PF_OWN_ACTOR)) {
                actorFree(resourceData(o->res));
                resourceUnwrap(o->res);
            } else if ((o->res->flags & 0x3F) == 0x11) {
                lightOff(o->number);
            }
        }
        if (gProgramKind == 1) {
            if (gOtherTarget.actor == (Actor *)o) {
                gOtherTarget.actor = 0;
            }
            if (gOtherCaster.actor == (Actor *)o) {
                gOtherCaster.actor = 0;
            }
        }
    }
    taskFree(o);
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
void particlesForgetGen(Resource *r) {
    u32 *memory = gTaskMemory;
    Task *t;

    if (memory != 0) {
        for (t = (Task *)(memory + 1); t->next != 0; t = taskAt(t->next)) {
            if (t->used && t->func == (void *)particleTask) {
                Particle *o = (Particle *)t->data;

                if (o->after == r) {
                    o->after = 0;
                }
            }
        }
    }
}

/* A sound (0x16): it follows the particle and stops with it. */
void particleSoundTask(Particle *arg) {
    s32 pan;
    s32 volume;
    Particle *o = arg;

    if (particleIsLastFrame(arg) & 0xFF) {
        ((s32 (*)(s32))soundStop)(arg->number); /* FAKE: the second argument is missing */
    }
    particleSoundPlace(o, &pan, &volume);
    soundVolume(0, o->number, volume);
    soundPan(0, o->number, pan);
}

/* The ground (0x13) as a particle. */
void particleDrawGround(Particle *arg) {
    u8 out;
    Particle *o;
    Ground *g;

    out = particleSetGte(arg);
    o = arg;
    g = resourceData(o->res);
    if (out == 0) {
#define half(offset) (*(u16 *)((u8 *)g + (offset)))
        half(0x1C) = o->depth;
        if (o->flags & 7) {
            half(0x12) |= 2;
            half(0x18) |= 0x62;
            half(0x18) |= ((*(u8 *)&o->flags & 7) - 1) << 5;
        } else {
            half(0x12) &= ~2;
            half(0x18) &= ~2;
        }
        if (flag(o, PF_FAR)) {
            half(0x12) |= 0x8000;
        } else {
            half(0x12) &= 0x7FFF;
        }
        *(s32 *)((u8 *)g + 0x14) = *(s32 *)&o->color;
        groundDraw(g, gOt);
    }
}

/* Memory for a task that must exist: particles make room for it. */
void *taskAllocMust(s32 size, void *func) {
    return needTask(size, func);
}

/* A generator's turn, for a task of its own. */
void genTask(ParticleGen *g) {
    if (--g->wait == -1) {
        makeParticles(g);
        g->wait = g->interval;
        if (maxDelay(g)) {
            g->wait += (rand() % maxDelay(g)) * 2;
        }
    }
}

/* Let a new particle pass one frame. */
void particleFirstFrame(void *task) {
    taskSetFunc(task, particleTask);
}

/* PF_FORWARD: turn it to where it flies. */
void particleTurnForward(Particle *o) {
    VECTOR v;
    VECTOR sq;
    SVECTOR rot;
    MATRIX m;
    s32 flat;

    v.vx = o->vx >> 8;
    v.vy = o->vy >> 8;
    v.vz = o->vz >> 8;
    Square0(&v, &sq);
    flat = SquareRoot0(sq.vx + sq.vz);
    rot.vx = 0;
    rot.vy = -ratan2(v.vz, v.vx);
    if ((o->flags >> PF_FORWARD) & 2) {
        rot.vz = 0;
    } else {
        rot.vz = ratan2(v.vy, flat);
    }
    RotMatrix(&rot, &m);
    MulMatrix0(&m, &o->m, &o->m);
}

/* Where a wave is now. */
s32 waveValue(Wave *w, ParticleGen *g) {
    s32 r = 0;

    if (w->speed != 0) {
        r = rsin(((u16)g->time & 0xFFF) * w->speed + w->phase) * w->size * 16;
    }
    return r;
}

/* The task of callLater. */
void callLaterTask(DelayedCall *o) {
    o->time -= gFrames;
    if (o->time < 0) {
        o->func(o->arg);
        taskFree(o);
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
