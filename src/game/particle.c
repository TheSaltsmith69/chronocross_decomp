#include "battle.h"
#include "game.h"
#include "battle_effect.h"
#include "game/particle_parts.h"

/* Particles: making and moving them. */

/* How loud and from where a sound of a particle comes: 0 to 0x7F, 0x40 to 0xC0 for left to right. */
void particleSoundPlace(Particle *particle, s32 *pan, s32 *volume) {
    SVECTOR v;
    VECTOR squares, t;
    s32 dist, h, vol, x;

    v.vx = particle->x >> 16;
    v.vy = particle->y >> 16;
    v.vz = particle->z >> 16;
    ApplyMatrix(gCameraMatrix, &v, &t);
    t.vx += gCameraMatrix->t[0];
    t.vy += gCameraMatrix->t[1];
    t.vz += gCameraMatrix->t[2];
    Square0(&t, &squares);
    dist = SquareRoot0(squares.vx + squares.vy + squares.vz);
    if (dist > 0x4000) {
        vol = 0;
    } else {
        vol = (0x4000 - dist) * 127 / 0x4000;
    }
    if (__builtin_abs(t.vz) < (h = gCameraLens) >> 2) {
        t.vz = h >> 2;
    }
    x = t.vx * h / __builtin_abs(t.vz);
    if (x < 0) {
        if (x < -320) {
            x = 0x40;
        } else {
            x += 320;
            x = x * 127 / 320;
            x >>= 1;
            x += 0x40;
        }
    } else if (x > 320) {
        x = 0xC0;
    } else {
        x = x * 127 / 320;
        x >>= 1;
        x += 0x80;
    }
    *pan = x;
    if (flag(particle, PF_FAR)) {
        vol = 0x7F;
    }
    *volume = vol;
}
#define taskIndex(p) (((u32)(p) - (u32)gTaskMemory) >> 2)

/* Bytes from a to b. */
static inline s32 distance(u32 a, u32 b) { return b - a; }

/* Memory comes from the end of a free piece, looking from the back to the front. */
void *taskAlloc(s32 size, void *func) {
    Task *task, *next, *r;
    s32 i;

    if (size & 3) {
        size &= ~3;
        size += 4;
    }
    if (gTaskLastBeforeFree != 0) {
        task = taskAt(gTaskLastBeforeFree->next);
    } else {
        gTaskLastBeforeFree = (Task *)(gTaskMemory + 1);
        task = taskAt(gTaskLastBeforeFree->next);
    }
again:
    for (;;) {
        i = task->prev;
        if (i == 0) {
            if (gTaskLastBeforeFree != 0) {
                task = gTaskMemoryEnd;
                gTaskLastBeforeFree = 0;
                goto again;
            }
            return 0;
        }
        task = taskAt(i);
        if (task->used) {
            continue;
        }
        next = taskAt(task->next);
        if (distance((u32)task->data, (u32)next) < size) {
            continue;
        }
        gTaskCount++;
        r = (Task *)((u8 *)taskAt(task->next) - (size + TASK_HEAD));
        if (r != task) {
            if ((u32)r - (u32)task >= TASK_HEAD) {
                r->next = taskIndex(next);
                gTaskLastBeforeFree = task;
                r->prev = taskIndex(task);
                next->prev = taskIndex(r);
                task->next = taskIndex(r);
                task = r;
            } else {
                gTaskLastBeforeFree = 0;
            }
        } else {
            gTaskLastBeforeFree = 0;
        }
        task->func = func;
        task->draw = taskDrawNothing;
        task->used = 1;
        return task->data;
    }
}

/* Its memory joins the free pieces next to it. */
void taskFree(void *task) {
    Task *freed = (Task *)((u8 *)task - TASK_HEAD);
    Task *neighbor, *next;

    gTaskLastBeforeFree = freed;
    freed->used = 0;
    gTaskCount--;
    if (freed->prev != 0) {
        u32 base = (u32)gTaskMemory;

        neighbor = (Task *)(freed->prev * 4 + base);
        if (!neighbor->used) {
            neighbor->next = freed->next;
            next = (Task *)(freed->next * 4 + base);
            next->prev = ((u32)neighbor - base) >> 2;
            freed = neighbor;
        }
    }
    {
        u32 base = (u32)gTaskMemory;

        next = (Task *)(freed->next * 4 + base);
        if (!next->used) {
            freed->next = next->next;
            next = (Task *)(next->next * 4 + base);
            next->prev = ((u32)freed - base) >> 2;
        }
    }
}

extern MATRIX *gParticleStartMatrix;            /* for what is made now: the matrix its script starts with */
extern Resource *gParticleSyncGen;          /* PTC_BORN_SYNC: a generator that starts together with the particle */
extern MATRIX gParticleMadeMatrix;
Particle *particleMake(ParticleGen *);

/* Make a particle, and those its script says come with it. */
Particle *particleMakeAll(ParticleGen *gen) {
    SVECTOR rot;
    Particle *particle;
    AttachCommand *k;

    gParticleSyncGen = 0;
    particle = particleMake(gen);
    if (gParticleSyncGen != 0) {
        k = particleFindCommand(gen->script, PTC_HARITUKE);
        if (k != 0) {
            charPlaceBetween(&gParticleMadeMatrix, k->who, k->part, k->who2, k->part2, 0);
        } else {
            rot.vx = 0;
            rot.vy = -ratan2(particle->vz >> 4, particle->vx >> 4);
            rot.vz = 0;
            RotMatrix(&rot, &gParticleMadeMatrix);
        }
        gParticleMadeMatrix.t[0] = high(particle->x);
        gParticleMadeMatrix.t[1] = high(particle->y);
        gParticleMadeMatrix.t[2] = high(particle->z);
        gParticleStartMatrix = &gParticleMadeMatrix;
        while (gParticleSyncGen != 0) {
            s32 i = 0;

            gen = resourceData(gParticleSyncGen);
            gParticleSyncGen = 0;
            for (; i <= gen->more; i++) {
                Particle *n = particleMake(gen);

                if (n == 0) {
                    break;
                }
                taskSetFunc(n, particleFirstFrame);
                if (n->life == 0) {
                    particleEnd(n);
                } else {
                    if (flag(particle, PF_GIVE_ROT)) {
                        n->rotX = particle->rotX;
                        n->rotY = particle->rotY;
                        n->rotZ = particle->rotZ;
                    }
                    if (flag(particle, PF_GIVE_SPEED)) {
                        n->vx = particle->vx;
                        n->vy = particle->vy;
                        n->vz = particle->vz;
                    }
                    if (flag(particle, PF_GIVE_SCALE)) {
                        n->scaleX = particle->scaleX;
                        n->scaleY = particle->scaleY;
                        n->scaleZ = particle->scaleZ;
                    }
                    if (flag(particle, PF_GIVE_COLOR)) {
                        n->fineColor.v[0] = particle->fineColor.v[0];
                        n->fineColor.v[1] = particle->fineColor.v[1];
                        n->fineColor.v[2] = particle->fineColor.v[2];
                    }
                    particleTask(n);
                }
            }
            gParticleStartMatrix = 0;
        }
    }
    return particle;
}

INCLUDE_RODATA("asm/nonmatchings/game/particle", gInputBitText);

INCLUDE_RODATA("asm/nonmatchings/game/particle", gTaskMemoryName);
typedef struct { HeldItem h[2]; } HeldItems;
#define gteLdsv(r0) { ASM_REG(12, r0); ASM("lhu $13, 0($12); lhu $14, 2($12); lhu $15, 4($12); mtc2 $13, $9; mtc2 $14, $10; mtc2 $15, $11"); }
#define gteStsv(r0) { ASM_REG(12, r0); ASM_M("mfc2 $13, $9; mfc2 $14, $10; mfc2 $15, $11; sh $13, 0($12); sh $14, 2($12); sh $15, 4($12)"); }
#define gteLdlvl(r0) { ASM_REG(12, r0); ASM("lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)"); }
#define gteStlvl(r0) { ASM_REG(12, r0); ASM_M("swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)"); }
#define gteGpf12() __asm__ volatile ("nop; nop; gpf 1")
#define gteGpf0() __asm__ volatile ("nop; nop; gpf 0")

extern void *gParticleDrawFuncs[];            /* what draws a particle: by the type of the resource */
extern s16 gParticleVoice;                /* the voice for the last sound, a bit */
extern VECTOR gParticleStart;             /* where the last one started */
void ScaleMatrixL(MATRIX *matrix, VECTOR *v);

/* Address in two halves. When there is none yet, the name comes after it. */
#define pointerArg(n) ((void *)((u16)k->v[n] | ((u16)k->v[(n) + 1] << 16)))
#define setPointerArg(n, type, name) { u32 p_ = (u32)resourceFind(type, name); k->v[n] = p_; k->v[(n) + 1] = p_ >> 16; }
#define findNamed(type) if (pointerArg(1) == 0) { if (pointerArg(3) != 0) setPointerArg(1, type, (u32)pointerArg(3)) }
#define byteArg(n) (((u8 *)k)[(n) + 2])
#define wave(n) waveValue((Wave *)&k->v[n], gen)
#define addRandom(d, max, shift) t = d; if (max) t += ((rand() & 0xFFFF) * max) >> shift; d = t;
#define random(max) ((max) ? ((rand() & 0xFFFF) * (max)) >> 16 : 0)
#define resize(v) { gteLddp(size); gteLdsv(v); gteGpf12(); gteStsv(&s); }

/* Make a particle: run the script of the generator (docs/effect_commands.md, "particle codes"). */
Particle *particleMake(ParticleGen *gen) {
    MATRIX turnMatrix, partMatrix;
    SVECTOR s, randomTurn;
    VECTOR v;
    SVECTOR pos, accel;
    CommandHead head;
    s32 pan, volume;
    Particle *made;
    ParticleEx *x;
#define large ((ParticleEx *)made)
    MATRIX *matrix;
    ParticleCommand *k;
    PathData *path;
    Resource *r;
    s32 t, n;
    s32 z;
    u16 *headBits;
    s32 cnt;
    u8 isLarge;            /* there is room for the fields of ParticleEx */
    u8 turns = 0;
    u8 grows = 0;
    u16 size = 0;

    matrix = gParticleStartMatrix;
    if ((gen->flags >> 10) & 1) {
        gTaskLastBeforeFree = taskAt(gTaskMemoryEnd->prev);
    }
    isLarge = (gen->flags >> 9) & 1;
    if (isLarge) {
        made = taskAlloc(sizeof(ParticleEx), particleTask);
        x = large;
        x->path = 0;
    } else {
        isLarge = (gen->flags >> 1) & 1;
        if (isLarge) {
            made = taskAlloc(0xD8, particleTask);
            x = large;
            x->path = 0;
        } else {
            made = taskAlloc(sizeof(Particle), particleTask);
        }
    }
    if (made == 0) {
        return 0;
    }
    made->gen = gen;
    made->drag = 0;
    made->after = 0;
    made->trail = 0;
    k = (ParticleCommand *)gen->script;
    while (k != 0) {
        headBits = (u16 *)&head;
        *headBits = k->head;
        if (head.code == 0) {
            break;
        }
        switch (head.code) {
        case PTC_VECTOL:
            s.vx = k->v[0];
            s.vy = k->v[1];
            s.vz = k->v[2];
            s.vx += rand() % (k->v[3] + 1) - k->v[3] / 2;
            s.vy += rand() % (k->v[4] + 1) - k->v[4] / 2;
            s.vz += rand() % (k->v[5] + 1) - k->v[5] / 2;
            RotMatrix(&s, &turnMatrix);
            v.vx = made->vx >> 12;
            v.vy = made->vy >> 12;
            v.vz = made->vz >> 12;
            Square0(&v, &v);
            v.vx = SquareRoot0(v.vx + v.vz + v.vy);
            v.vy = 0;
            v.vz = 0;
            ApplyMatrixLV(&turnMatrix, &v, &v);
            if (matrix != 0) ApplyMatrixLV(matrix, &v, &v);
            made->vx = v.vx << 12;
            made->vy = v.vy << 12;
            made->vz = v.vz << 12;
            break;
        case PTC_EXTEND_CASTER:
            if (made->res == 0) {
                break;
            }
            if ((made->res->flags & 0x3F) == 0x14) {
                otherCasterSet(resourceData(made->res), 0);
            } else {
                otherCasterSet((Actor *)made, 1);
            }
            made->flags |= 1 << PF_CLEAN_UP;
            break;
        case PTC_EXTEND_TARGET:
            if (made->res == 0) {
                break;
            }
            if ((made->res->flags & 0x3F) == 0x14) {
                otherTargetSet(resourceData(made->res), 0);
            } else {
                otherTargetSet((Actor *)made, 1);
            }
            made->flags |= 1 << PF_CLEAN_UP;
            break;
        case PTC_PPATHLINE:
            if (isLarge == 0) break;
            findNamed(0x18)
            if (pointerArg(1) == 0) {
                break;
            }
            path = resourceData(pointerArg(1));
            if (matrix != 0) {
                large->pathMatrix = *matrix;
            } else {
                charPlaceBetween(&large->pathMatrix, path->who, path->part, path->who2, path->part2, 0);
            }
            x->path = path;
            large->pathCurve = k->v[0];
            large->pathLife = made->life;
            pathAt(path->path, 0, &s);
            ApplyMatrixSV(&large->pathMatrix, &s, &s);
            s.vx += large->pathMatrix.t[0];
            s.vy += large->pathMatrix.t[1];
            s.vz += large->pathMatrix.t[2];
            made->x = s.vx << 16;
            made->y = s.vy << 16;
            made->z = s.vz << 16;
            break;
        case PTC_GPATHLINE:
            findNamed(0x18)
            if (pointerArg(1) == 0) break;
            path = resourceData(pointerArg(1));
            if (matrix == 0) {
                charPlaceBetween(&path->m, path->who, path->part, path->who2, path->part2, 0);
            }
            if (gen->length != 0) {
                pathAt(path->path, curveTime(((gen->time - gen->start) << 12) / gen->length, k->v[0] & 7), &s);
                if (matrix == 0) {
                    ApplyMatrixSV(&path->m, &s, &s);
                    s.vx += path->m.t[0];
                    s.vy += path->m.t[1];
                    s.vz += path->m.t[2];
                } else {
                    ApplyMatrixSV(matrix, &s, &s);
                    s.vx += matrix->t[0];
                    s.vy += matrix->t[1];
                    s.vz += matrix->t[2];
                }
                made->x = s.vx << 16;
                made->y = s.vy << 16;
                made->z = s.vz << 16;
            }
            break;
        case PTC_ACCELE:
            made->drag = k->v[0];
            if (k->v[1] != 0) {
                made->drag += rand() % k->v[1];
            }
            break;
        case PTC_EXPLODE:
            v.vx = made->x - gParticleStart.vx;
            v.vy = made->y - gParticleStart.vy;
            v.vz = made->z - gParticleStart.vz;
            v.vx >>= 16;
            v.vy >>= 16;
            v.vz >>= 16;
            VectorNormal(&v, &v);
            gteLddp((u16)k->v[0]);
            gteLdlvl(&v);
            gteGpf12();
            gteStlvl(&v);
            v.vx <<= 3;
            v.vy <<= 3;
            v.vz <<= 3;
            made->vx += v.vx;
            made->vy += v.vy;
            made->vz += v.vz;
            break;
        case PTC_BOUND_RATE:
            made->bounce = byteArg(0);
            break;
        case PTC_BOUND_OFFSET:
            made->ground = k->v[0];
            break;
        case PTC_REBORN:
            findNamed(0xA)
            made->after = pointerArg(1);
            break;
        case PTC_BORN_SYNC:
            findNamed(0xA)
            gParticleSyncGen = pointerArg(1);
            break;
        case PTC_MOVE_SYNC:
            findNamed(0xA)
            made->trail = pointerArg(1);
            break;
        case PTC_REF_MATRIX:
            if (pointerArg(1) != 0) {
                matrix = pointerArg(1);
            }
            break;
        case PTC_HARITUKE: {
            Actor *actor;

            z = (s32)&partMatrix;    /* FAKE: decides registers */
            matrix = (MATRIX *)z;
            actor = charPlaceBetween((MATRIX *)z, byteArg(0), byteArg(1), byteArg(2), byteArg(3), 0);
            if (actor != 0) {
                z = (u16)k->v[2];
                if (z & 2) {
                    size = actor->effectSize;
                }
                if (z & 4) {
                    v.vx = actor->effectSize;
                    v.vy = actor->effectSize;
                    v.vz = actor->effectSize;
                    ScaleMatrix(matrix, &v);
                }
            }
            break;
        }
        case PTC_LENGE:
            t = k->v[0];
            n = k->v[1];
            if (k->v[5] != 0) n += gen->time * k->v[5] / 2048;
            if (k->v[6] != 0) {
                t += gen->time * k->v[6] / 2048;
            }
            {
                s32 r = (rand() & 0x7FFF) * t;

                r >>= 15;
                s.vx = (n + r) << gGteShift;
            }
            s.vy = 0;
            s.vz = 0;
            randomTurn.vx = rand();
            randomTurn.vy = rand();
            randomTurn.vz = 0;
            RotMatrix_gte(&randomTurn, &turnMatrix);
            v.vx = k->v[2];
            v.vy = k->v[3];
            v.vz = k->v[4];
            ScaleMatrixL(&turnMatrix, &v);
            ApplyMatrix(&turnMatrix, &s, &v);
            if (matrix != 0) {
                s.vx = v.vx;
                s.vy = v.vy;
                s.vz = v.vz;
                ApplyMatrix(matrix, &s, &v);
            }
            made->x += v.vx << 16;
            made->y += v.vy << 16;
            made->z += v.vz << 16;
            break;
        case PTC_LSTATUS:
            if (isLarge == 0) break;
            x->draw.h[0] = k->v[1];
            x->draw.h[1] = k->v[2];
            x->draw.b.mix = 0;
            x->draw.b.scroll = 0;
            made->flags |= 1 << PF_DRAW;
            break;
        case PTC_LMIME:
            if (isLarge == 0) {
                break;
            }
            if (pointerArg(3) == 0) { if (pointerArg(5) != 0) setPointerArg(3, 0xE, (u32)pointerArg(5)) }
            x->mixWith = pointerArg(3);
            x->mixTime = 0;
            x->mixSpeed = k->v[1];
            x->draw.b.curve = (u16)k->v[0];
            if (x->mixWith != 0) {
                x->draw.b.mix = 1;
            }
            break;
        case PTC_MOTION_STATUS: {
            Actor *actor;

            if (made->res == 0) break;
            if ((made->res->flags & 0x3F) != 0x14) {
                break;
            }
            cnt = k->v[3];
            r = made->res;
            if (((r->flags >> 8) & 0x3F) == 0) {
                n = r->name;
                while ((r = resourceFindNext(r, 0x14, n)) != 0) {
                    if (((r->flags >> 8) & 0x3F) != 0) {
                        break;
                    }
                }
                if (r != 0) {
                    made->res = r;
                    ((u16 *)particleFindCommand(gen->script, PTC_GRA_RESOURCE))[2] = (u32)r;
                    ((u16 *)particleFindCommand(gen->script, PTC_GRA_RESOURCE))[3] = (u32)r >> 16;
                }
            }
            actor = resourceData(made->res);
            if (byteArg(3) != 0) {
                Actor *copy = actorCreate(actor->model, 0);

                copy->tpage = actor->tpage;
                copy->clut = actor->clut;
                actorStartMotion(copy, 0, 0);
                actorUpdateMotion(copy);
                actorBoneMatrices(copy);
                actorWorldMatrices(copy);
                *(HeldItems *)copy->held = *(HeldItems *)actor->held;
                made->res = resourceWrap(0x14, made->res->name, copy);
                actor = copy;
                made->flags |= 1 << PF_OWN_ACTOR;
                made->flags |= 1 << PF_CLEAN_UP;
            }
            if (byteArg(2) != 0) {
                actorSetFlags(actor, 0x100);
            } else {
                actorClearFlags(actor, 0x100);
            }
            if (byteArg(1) != 0) {
                actorSetFlags(actor, ACTOR_SHADOW);
            } else {
                actorClearFlags(actor, ACTOR_SHADOW);
            }
            if (byteArg(0) != 0) {
                actor->loop = 1;
            } else {
                actor->loop = 0;
            }
            actor->flags &= 0xFFFE;
            x->motionSpeed = k->v[2];
            if (cnt == 0) {
                cnt = 1;
            }
            actorStartMotion(actor, made->pictureTime, cnt);
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
            break;
        }
        case PTC_LUV_SCROLL:
            if (isLarge == 0) {
                break;
            }
            x->scrollX = 0;
            x->scrollY = 0;
            x->scrollSpeedX = k->v[4];
            x->scrollSpeedY = k->v[5];
            x->window = *(RECT *)&k->v[0];
            x->draw.b.scroll = 1;
            break;
        case PTC_STATUS:
            ((s16 *)&made->flags)[0] = k->v[1];
            ((s16 *)&made->flags)[1] = k->v[2];
            if (flag(made, PF_BOUNCE)) {
                made->bounce = 0xFF;
                made->ground = 0;
            }
            break;
        case PTC_PTN_CHANGE_INTERVAL:
            made->pictureTime = made->pictureLeft = byteArg(0);
            break;
        case PTC_GRA_RESOURCE:
            if (pointerArg(1) == 0) setPointerArg(1, k->v[5], (u32)pointerArg(3))
            made->number = k->v[0];
            if ((made->res = pointerArg(1)) == 0) break;
            taskSetDraw(made, gParticleDrawFuncs[k->v[5]]);
            if ((s32)(made->flags & 7) < 5) {
                break;
            }
            switch (k->v[5]) {
            case 0x11: {
                s32 i, j;
                Particle *other;
                u8 wanted;

                j = 0;
                made->flags |= 1 << PF_CLEAN_UP;
                for (i = 0; i != 3; i++, j++) {
                    if (gLights[i].brightness == 0) {
                        break;
                    }
                }
                wanted = 2;
                if (i != 3) {
                    wanted = j;
                }
            again:
                other = 0;
                while ((other = taskFindNext(other, particleTask)) != 0) {
                    if (other != made && other->res == made->res && other->number == wanted) {
                        particleEnd(other);
                        goto again;
                    }
                }
                made->number = wanted;
                break;
            }
            case 0x16:
                gParticleVoice <<= 1;
                if (gParticleVoice > 0x100) {
                    gParticleVoice = 1;
                }
                made->number = gParticleVoice;
                particleSoundPlace(made, &pan, &volume);
                soundPlayData(resourceData(made->res), gParticleVoice, pan, volume);
                break;
            case 0xE:
                taskSetDraw(made, particleDrawModelTwice);
                break;
            case 3:
                taskSetDraw(made, particleDrawPicturesTwice);
                break;
            }
            break;
        case PTC_EXTEND_DRAW:
            if (pointerArg(1) != 0) {
                taskSetDraw(made, pointerArg(1));
            }
            break;
        case PTC_VELOCITY:
            if (matrix != 0) {
                s.vx = k->v[0];
                s.vy = k->v[1];
                s.vz = k->v[2];
                ApplyMatrix(matrix, &s, &v);
            } else {
                v.vx = k->v[0];
                v.vy = k->v[1];
                v.vz = k->v[2];
            }
            v.vx <<= 6;
            v.vy <<= 6;
            v.vz <<= 6;
            made->vx = v.vx;
            made->vy = v.vy;
            made->vz = v.vz;
            break;
        case PTC_SCALE_GRA:
            x->growPart[0] = 0;
            x->growPart[1] = 0;
            x->growPart[2] = 0;
            if (size != 0) {
                resize(k->v)
                x->growMore[0] = s.vx;
                x->growMore[1] = s.vy;
                x->growMore[2] = s.vz;
            } else {
                x->growMore[0] = k->v[0];
                x->growMore[1] = k->v[1];
                x->growMore[2] = k->v[2];
            }
            grows = 1;
            break;
        case PTC_ROT_GRA:
            x->turnPart[0] = 0;
            x->turnPart[1] = 0;
            x->turnPart[2] = 0;
            x->turnMore[0] = k->v[0];
            x->turnMore[1] = k->v[1];
            x->turnMore[2] = k->v[2];
            turns = 1;
            break;
        case PTC_VELOCITY_RAND:
            if (matrix != 0) {
                s.vx = k->v[0];
                s.vy = k->v[1];
                s.vz = k->v[2];
                ApplyMatrix(matrix, &s, &v);
            } else {
                v.vx = k->v[0];
                v.vy = k->v[1];
                v.vz = k->v[2];
            }
            addRandom(made->vx, v.vx, 10)
            addRandom(made->vy, v.vy, 10)
            addRandom(made->vz, v.vz, 10)
            break;
        case PTC_VELOCITY_SIN:
            v.vx = wave(0) >> 10;
            v.vy = wave(4) >> 10;
            v.vz = wave(8) >> 10;
            if (matrix != 0) {
                ApplyMatrixLV(matrix, &v, &v);
            }
            made->vx += v.vx;
            made->vy += v.vy;
            made->vz += v.vz;
            break;
        case PTC_POS:
            if (matrix != 0) {
                pos.vx = k->v[0];
                pos.vy = k->v[1];
                pos.vz = k->v[2];
                if (!flag(made, PF_ATTACHED)) {
                    ApplyMatrixSV(matrix, &pos, &pos);
                    pos.vx += matrix->t[0];
                    pos.vy += matrix->t[1];
                    pos.vz += matrix->t[2];
                }
                made->x = pos.vx << 16;
                made->y = pos.vy << 16;
                made->z = pos.vz << 16;
            } else {
                made->x = k->v[0] << 16;
                made->y = k->v[1] << 16;
                made->z = k->v[2] << 16;
            }
            gParticleStart.vx = made->x;
            gParticleStart.vy = made->y;
            gParticleStart.vz = made->z;
            break;
        case PTC_GRA:
            if (matrix != 0) {
                accel.vx = k->v[0];
                accel.vy = k->v[1];
                accel.vz = k->v[2];
                accel.vx <<= 3;
                accel.vy <<= 3;
                accel.vz <<= 3;
                ApplyMatrixSV(matrix, &accel, &accel);
                made->ax = accel.vx;
                made->az = accel.vz;
                made->ay = accel.vy;
            } else {
                made->ay = k->v[1] << 3;
                made->ax = k->v[0] << 3;
                made->az = k->v[2] << 3;
            }
            break;
        case PTC_LIFE:
            made->life = k->v[0];
            break;
        case PTC_SCALE:
            if (size != 0) {
                resize(k->v)
                made->scaleX = s.vx;
                made->scaleY = s.vy;
                made->scaleZ = s.vz;
            } else {
                made->scaleX = k->v[0];
                made->scaleY = k->v[1];
                made->scaleZ = k->v[2];
            }
            break;
        case PTC_ROT:
            made->rotX = k->v[0];
            made->rotY = k->v[1];
            made->rotZ = k->v[2];
            break;
        case PTC_SOUTAI_ROT:
            if (matrix == 0) {
                break;
            }
            MatrixNormal(matrix, &turnMatrix);
            made->rotY += ratan2(turnMatrix.m[2][2], turnMatrix.m[2][0]);
            break;
        case PTC_SOUTAI_ROT2:
            if (matrix != 0) {
                u8 *command = particleFindCommand(gen->script, PTC_HARITUKE);

                if (command == 0) {
                    MatrixNormal(matrix, &turnMatrix);
                    made->rotY += ratan2(turnMatrix.m[2][2], turnMatrix.m[2][0]);
                    made->rotZ -= ratan2(turnMatrix.m[1][0], turnMatrix.m[1][1]);
                    break;
                }
                charPlace(&turnMatrix, command[2], command[3]);
                if (command[4] == 0) {
                    made->rotY += ratan2(turnMatrix.m[2][2], turnMatrix.m[2][0]);
                } else {
                    s.vx = turnMatrix.t[0];
                    s.vy = turnMatrix.t[1];
                    s.vz = turnMatrix.t[2];
                    charPlace(&turnMatrix, command[4], command[5]);
                    v.vx = turnMatrix.t[0] - s.vx;
                    v.vy = turnMatrix.t[1] - s.vy;
                    v.vz = turnMatrix.t[2] - s.vz;
                    made->rotY -= ratan2(v.vz, v.vx);
                    Square0(&v, &v);
                    made->rotZ += ratan2(turnMatrix.t[1] - s.vy, SquareRoot0(v.vx + v.vz));
                }
                break;
            }
            /* fall through */
        case PTC_SOUTAI_ROT3:
            if (matrix == 0) break;
            MatrixNormal(matrix, &turnMatrix);
            made->rotY += ratan2(turnMatrix.m[2][2], turnMatrix.m[2][0]);
            made->rotZ -= ratan2(turnMatrix.m[1][0], turnMatrix.m[1][1]);
            break;
        case PTC_RGB:
            made->fineColor.v[0] = k->v[0];
            made->fineColor.v[1] = k->v[1];
            made->fineColor.v[2] = k->v[2];
            break;
        case PTC_OT_OFS:
            made->depth = k->v[0];
            break;
        case PTC_POS_SIN:
            v.vx = wave(0);
            v.vy = wave(4);
            v.vz = wave(8);
            if (matrix != 0) {
                ApplyMatrixLV(matrix, &v, &v);
            }
            made->x += v.vx;
            made->y += v.vy;
            made->z += v.vz;
            break;
        case PTC_GRA_SIN:
            made->ax += wave(0) >> 13;
            made->ay += wave(4) >> 13;
            made->az += wave(8) >> 13;
            break;
        case PTC_GRA_RAND:
            addRandom(made->ax, k->v[0], 13)
            addRandom(made->ay, k->v[1], 13)
            addRandom(made->az, k->v[2], 13)
            break;
        case PTC_LIFE_RAND:
            made->life += k->v[0];
            break;
        case PTC_LIFE_SIN:
            if (made->life != 0) {
                made->life += wave(0) >> 16;
                if (made->life <= 0) {
                    made->life = -1;
                }
            }
            break;
        case PTC_SCALE_SIN:
            s.vx = wave(0) >> 16;
            s.vy = wave(4) >> 16;
            s.vz = wave(8) >> 16;
            if (size != 0) resize((s16 *)&s)
            made->scaleX += s.vx;
            made->scaleY += s.vy;
            made->scaleZ += s.vz;
            break;
        case PTC_SCALE_RAND:
            s.vx = random(k->v[0]);
            s.vy = random(k->v[1]);
            s.vz = random(k->v[2]);
            if (size != 0) {
                resize((s16 *)&s)
            }
            made->scaleX += s.vx;
            made->scaleY += s.vy;
            made->scaleZ += s.vz;
            break;
        case PTC_SCALE_VEC:
            if (size != 0) {
                resize(k->v)
                made->scaleStepX = s.vx;
                made->scaleStepY = s.vy;
                made->scaleStepZ = s.vz;
            } else {
                made->scaleStepX = k->v[0];
                made->scaleStepY = k->v[1];
                made->scaleStepZ = k->v[2];
            }
            break;
        case PTC_SCALE_VEC_SIN:
            s.vx = wave(0) >> 16;
            s.vy = wave(4) >> 16;
            s.vz = wave(8) >> 16;
            if (size != 0) resize((s16 *)&s)
            made->scaleStepX += s.vx;
            made->scaleStepY += s.vy;
            made->scaleStepZ += s.vz;
            break;
        case PTC_SCALE_VEC_RAND:
            s.vx = random(k->v[0]);
            s.vy = random(k->v[1]);
            s.vz = random(k->v[2]);
            if (size != 0) {
                resize((s16 *)&s)
            }
            made->scaleStepX += s.vx;
            made->scaleStepY += s.vy;
            made->scaleStepZ += s.vz;
            break;
        case PTC_ROT_RAND:
            addRandom(made->rotX, k->v[0], 16)
            addRandom(made->rotY, k->v[1], 16)
            addRandom(made->rotZ, k->v[2], 16)
            break;
        case PTC_ROT_VEC:
            made->turnX = k->v[0];
            made->turnY = k->v[1];
            made->turnZ = k->v[2];
            break;
        case PTC_ROT_SIN:
            made->rotX += wave(0) >> 16;
            made->rotY += wave(4) >> 16;
            made->rotZ += wave(8) >> 16;
            break;
        case PTC_ROT_VEC_RAND:
            addRandom(made->turnX, k->v[0], 16)
            addRandom(made->turnY, k->v[1], 16)
            addRandom(made->turnZ, k->v[2], 16)
            break;
        case PTC_ROT_VEC_SIN:
            made->turnX += wave(0) >> 16;
            made->turnY += wave(4) >> 16;
            made->turnZ += wave(8) >> 16;
            break;
        case PTC_RGB_SIN:
            made->fineColor.v[0] += wave(0) >> 16;
            made->fineColor.v[1] += wave(4) >> 16;
            made->fineColor.v[2] += wave(8) >> 16;
            break;
        case PTC_RGB_VEC_SIN:
            made->colorStepR += wave(0) >> 16;
            made->colorStepG += wave(4) >> 16;
            made->colorStepB += wave(8) >> 16;
            break;
        case PTC_RGB_VEC:
            made->colorStepR = k->v[0];
            made->colorStepG = k->v[1];
            made->colorStepB = k->v[2];
            break;
        case PTC_RGB_RAND:
            addRandom(made->fineColor.v[0], k->v[0], 16)
            addRandom(made->fineColor.v[1], k->v[1], 16)
            addRandom(made->fineColor.v[2], k->v[2], 16)
            break;
        case PTC_RGB_VEC_RAND:
            addRandom(made->colorStepR, k->v[0], 16)
            addRandom(made->colorStepG, k->v[1], 16)
            addRandom(made->colorStepB, k->v[2], 16)
            break;
        case PTC_REVERSE_MOVE:
            {
                s32 i;

                for (i = 0; i != made->life; i++) {
                    made->x += made->vx << gGteShift;
                    made->y += made->vy << gGteShift;
                    made->z += made->vz << gGteShift;
                    made->vx += made->ax;
                    made->vy += made->ay;
                    made->vz += made->az;
                    if (made->drag != 0) {
                        made->vx = ((made->vx >> 6) * made->drag) >> 6;
                        made->vy = ((made->vy >> 6) * made->drag) >> 6;
                        made->vz = ((made->vz >> 6) * made->drag) >> 6;
                    }
                    if (flag(made, PF_BOUNCE)) {
                        if (made->y > ((u16)made->ground << gGteShift) << 16) {
                            made->vy = -made->vy * made->bounce / 256;
                            made->y = ((u16)made->ground << gGteShift) << 16;
                        }
                    }
                }
                if (made->drag != 0) {
                    made->drag = 0x1000000 / made->drag;
                }
                made->vx = -made->vx;
                made->vy = -made->vy;
                made->vz = -made->vz;
            }
            break;
        }
        if (head.jump) {
            k = *(ParticleCommand **)((u8 *)k + ((((*(u32 *)k >> 9) & 0x3F) + 3) & 0x7C));
        } else {
            k = (ParticleCommand *)((u8 *)k + head.size);
        }
    }
    if (made->rotX != 0 || made->rotY != 0 || made->rotZ != 0) {
        if (flag(made, PF_ZYX)) {
            RotMatrixZYX_gte((SVECTOR *)&made->rotX, &made->m);
        } else {
            RotMatrix_gte((SVECTOR *)&made->rotX, &made->m);
        }
    } else {
        made->m = gNoRotation;
    }
    if (made->scaleX != 0 || made->scaleY != 0 || made->scaleZ != 0) {
        v.vx = made->scaleX;
        v.vy = made->scaleY;
        v.vz = made->scaleZ;
        ScaleMatrix(&made->m, &v);
    }
    if (made->turnX != 0 || made->turnY != 0 || made->turnZ != 0) turns = 1;
    made->flags = (made->flags & 0xFFDFFFFF) | (turns << 21);
    if (made->scaleX != 0x1000 || made->scaleY != 0x1000 || made->scaleZ != 0x1000 || made->scaleStepX != 0 || made->scaleStepY != 0 || made->scaleStepZ != 0) {
        grows = 1;
    }
    made->flags = (made->flags & 0xFFBFFFFF) | (grows << 22);
    if (made->life == 0) {
        Task *task;

    restart:
        task = (Task *)(gTaskMemory + 1);
        while (task->next != 0) {
            if (task->used && task->func == (void *)particleTask) {
                z = (s32)task->data;

                if (((Particle *)z)->gen == gen && (Particle *)z != made) {
                    particleEnd((Particle *)z);
                    goto restart;
                }
            }
            task = taskAt(task->next);
        }
        if (!(gen->flags & 1)) {
            genUnlink(gen);
        }
        gen->flags |= 1;
        made->after = (Resource *)gen;
    }
    made->color.r = made->fineColor.v[0] >> 4;
    made->color.g = made->fineColor.v[1] >> 4;
    made->color.b = made->fineColor.v[2] >> 4;
    return made;
}
extern SVECTOR *gUnusedVertBuffer;
extern u16 gParticleLines;                /* how many lines of the screen the generators took */
void tasksRun(void);             /* run the tasks */

/* Once per frame: the flash, new particles, then every task. */
void updateParticles(void) {
    CVECTOR *backColor;
    u32 *ot;
    ParticleGen *gen;
    s32 i, w;
    Task *t, *next;

    if (gTasksPutAway == 0) {
        ot = gOtFront + 5;
        backColor = &gFlashBackColor;
        w = *(s32 *)backColor;
        if (w & 0xFFFFFF) {
            coverScreen(ot, backColor, gFlashBackBlend);
        }
        backColor = &gFlashFrontColor;
        w = *(s32 *)backColor;
        if (w & 0xFFFFFF) {
            coverScreen(ot + 1, backColor, gFlashFrontBlend);
        }
    }
    gParticleLines = VSync(1);
    for (gen = gParticleGens; gen != 0; gen = gen->next) {
        for (i = 0; i != gFrames; i++) {
            gen->time++;
            if (gen->time & 0x8000) {
                gen->time = gen->start + 1;
            }
            if (gDevMachine != 0 && gen == D_803DEFCC && ((s16 *)particleFindCommand(gen->script, PTC_LIFE))[1] != 0) {
                /* the editor shows it all the time */
                if (--gen->wait != -1) {
                    continue;
                }
                makeParticles(gen);
            } else if (*(s32 *)&gen->start != 0) {
                if (gen->start >= gen->time) {
                    continue;
                }
                if (gen->length != 0) {
                    if (gen->time < gen->length + gen->start) {
                        if (--gen->wait != -1) {
                            continue;
                        }
                        makeParticles(gen);
                    } else {
                        turnOff(gen);
                        continue;
                    }
                } else {
                    if (--gen->wait != -1) {
                        continue;
                    }
                    makeParticles(gen);
                }
            } else {
                if (--gen->wait != -1) {
                    continue;
                }
                makeParticles(gen);
            }
            gen->wait = gen->interval;
            if (maxDelay(gen)) {
                gen->wait += rand() % maxDelay(gen) * 2;
            }
        }
    }
    gParticleLines = VSync(1) - gParticleLines;
    gUnusedVertBuffer = gVertBuffer;
    if (gTaskMemory != 0) {
        tasksRun();
        for (t = (Task *)(gTaskMemory + 1); t->next != 0; t = next) {
            next = taskAt(t->next);
            if (t->used) {
                ((void (*)(s32 *))t->draw)(t->data);
            }
        }
    }
    gUnusedVertBuffer = 0;
    gParticleFrames += gFrames;
}

/* What only large particles do in every frame. */
void particleExUpdate(ParticleEx *particle) {
    ParticleEx *copy = particle; /* FAKE: the copy only steers register allocation */
    VECTOR v;
    SVECTOR pos;
    MATRIX placeMatrix;
    s32 unused[2];
    MATRIX *matrix;
    PathData *path;
    s32 i;
    s32 shift;

    if ((particle->draw.w >> 19) & 1) {
        v.vx = particle->p.scaleStepX << 16;
        v.vy = particle->p.scaleStepY << 16;
        v.vz = particle->p.scaleStepZ << 16;
        v.vx |= particle->growPart[0];
        v.vy |= particle->growPart[1];
        v.vz |= particle->growPart[2];
        for (i = 0; i != gFrames; i++) {
            v.vx += copy->growMore[0] << 5;
            v.vy += copy->growMore[1] << 5;
            v.vz += copy->growMore[2] << 5;
        }
        particle->p.scaleStepX = v.vx >> 16;
        particle->p.scaleStepY = v.vy >> 16;
        particle->p.scaleStepZ = v.vz >> 16;
        copy->growPart[0] = v.vx;
        copy->growPart[1] = v.vy;
        copy->growPart[2] = v.vz;
    }
    if ((copy->draw.w >> 20) & 1) {
        v.vx = (particle->p.turnX << 16) | copy->turnPart[0];
        v.vy = (particle->p.turnY << 16) | copy->turnPart[1];
        v.vz = (particle->p.turnZ << 16) | copy->turnPart[2];
        for (i = 0; i != gFrames; i++) {
            v.vx += copy->turnMore[0] << 5;
            v.vy += copy->turnMore[1] << 5;
            v.vz += copy->turnMore[2] << 5;
        }
        particle->p.turnX = v.vx >> 16;
        particle->p.turnY = v.vy >> 16;
        particle->p.turnZ = v.vz >> 16;
        copy->turnPart[0] = v.vx;
        copy->turnPart[1] = v.vy;
        copy->turnPart[2] = v.vz;
    }
    if (copy->draw.w & 1) {
        copy->scrollX += copy->scrollSpeedX * gFrames;
        copy->scrollY += copy->scrollSpeedY * gFrames;
    }
    path = copy->path;
    if (path != 0 && particle->pathLife != particle->p.life) {
        pathAt(path->path, curveTime(((particle->pathLife - particle->p.life) << 12) / particle->pathLife, particle->pathCurve), &pos);
        if (path->flags & 1) {
            charPlaceBetween(&placeMatrix, path->who, path->part, path->who2, path->part2, 0);
            matrix = &placeMatrix;
        } else {
            matrix = &particle->pathMatrix;
        }
        ApplyMatrixSV(matrix, &pos, &pos);
        pos.vx += matrix->t[0];
        pos.vy += matrix->t[1];
        pos.vz += matrix->t[2];
        v.vx = pos.vx << 16;
        v.vy = pos.vy << 16;
        v.vz = pos.vz << 16;
        if (gFrames != 0) {
            /* so fast that it is there now */
            shift = gGteShift;
            particle->p.vx = ((v.vx - particle->p.x) >> shift) / gFrames;
            particle->p.vy = ((v.vy - particle->p.y) >> shift) / gFrames;
            particle->p.vz = ((v.vz - particle->p.z) >> shift) / gFrames;
        }
    }
}

extern Particle *gParticleRebornArg;

/* PTC_REBORN: its life is over, others start where it is. */
void particleReborn(Particle *particle) {
    register u32 sp asm("$29");
    MATRIX matrix;
    SVECTOR turned;
    VECTOR v;
    s32 unused[18];
    ParticleGen *gen;
    AttachCommand *k;
    s32 i;
    u8 attached = 0;

    if (sp <= 0x1F8001FF) {
        gParticleRebornArg = particle;
        if (gBigStackUses == 0) {
            pushStack(gBigStackTop);
        }
        gBigStackUses++;
        particleReborn(gParticleRebornArg);
        gBigStackUses--;
        if (gBigStackUses == 0) {
            popStack();
        }
        if (gBigStackUses < 0) {
            gBigStackUses = 0;
        }
        return;
    }
    gen = particle->gen;
    if (particle->life <= 0) {
        s32 frames = gFrames;

        /* the frames that were left of its life */
        gFrames = particle->life + gFrames;
        if (gFrames > 0) {
            gteLddp(gFrames);
            gteLdsv(&particle->colorStepR);
            gteGpf0();
            gteStsv(&turned);
            particle->fineColor.v[0] += turned.vx;
            particle->fineColor.v[1] += turned.vy;
            particle->fineColor.v[2] += turned.vz;
            particle->color.b = (particle->fineColor.v[2] & 0xFF0) >> 4;
            particle->color.r = (particle->fineColor.v[0] & 0xFF0) >> 4;
            particle->color.g = (particle->fineColor.v[1] & 0xFF0) >> 4;
            gteLdsv(&particle->turnX);
            gteGpf0();
            gteStsv(&turned);
            particle->rotX += turned.vx;
            particle->rotY += turned.vy;
            particle->rotZ += turned.vz;
            gteLdsv(&particle->scaleStepX);
            gteGpf0();
            gteStsv(&turned);
            particle->scaleX += turned.vx;
            particle->scaleY += turned.vy;
            particle->scaleZ += turned.vz;
            for (i = gFrames; i != 0; i--) {
                particle->x += particle->vx << gGteShift;
                particle->y += particle->vy << gGteShift;
                particle->z += particle->vz << gGteShift;
                particle->vx += particle->ax;
                particle->vy += particle->ay;
                particle->vz += particle->az;
                if (particle->drag != 0) {
                    particle->vx = ((particle->vx >> 6) * particle->drag) >> 6;
                    particle->vy = ((particle->vy >> 6) * particle->drag) >> 6;
                    particle->vz = ((particle->vz >> 6) * particle->drag) >> 6;
                }
            }
        }
        gFrames = frames;
    }
    k = particleFindCommand(gen->script, PTC_HARITUKE);
    if (k != 0) {
        charPlaceBetween(&matrix, k->who, k->part, k->who2, k->part2, 0);
        attached = 1;
        if (!flag(particle, PF_CHILD_ADD)) {
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        } else {
            matrix.t[0] = high(particle->x);
            matrix.t[1] = high(particle->y);
            matrix.t[2] = high(particle->z);
        }
        gParticleStartMatrix = &matrix;
    }
    gen = resourceData(particle->after);
    for (i = 0; i <= gen->more; i++) {
        Particle *n = particleMakeAll(gen);

        if (n == 0) {
            break;
        }
        if (n->life == 0) {
            particleEnd(n);
        } else {
            s32 frames;

            if (!flag(particle, PF_CHILD_FREE)) {
                if (!flag(particle, PF_CHILD_ADD)) {
                    if (attached && !flag(n, PF_ATTACHED) && flag(particle, PF_ATTACHED)) {
                        v.vx = high(particle->x);
                        v.vy = high(particle->y);
                        v.vz = high(particle->z);
                        ApplyMatrixLV(&matrix, &v, &v);
                        v.vx += matrix.t[0];
                        v.vy += matrix.t[1];
                        v.vz += matrix.t[2];
                        particle->x = v.vx << 16;
                        particle->y = v.vy << 16;
                        particle->z = v.vz << 16;
                    }
                    n->x = particle->x;
                    n->y = particle->y;
                    n->z = particle->z;
                } else if (!attached) {
                    n->x += particle->x;
                    n->y += particle->y;
                    n->z += particle->z;
                }
            }
            if (flag(particle, PF_GIVE_ROT)) {
                n->rotX = particle->rotX;
                n->rotY = particle->rotY;
                n->rotZ = particle->rotZ;
                if (*(s32 *)&n->rotX != 0 || n->rotZ != 0) {
                    if (((u16 *)&n->flags)[1] & 1) {    /* PF_ZYX */
                        RotMatrixZYX_gte((SVECTOR *)&n->rotX, &n->m);
                    } else {
                        RotMatrix_gte((SVECTOR *)&n->rotX, &n->m);
                    }
                } else {
                    n->m = gNoRotation;
                }
            }
            if (flag(particle, PF_GIVE_SPEED)) {
                n->vx = particle->vx;
                n->vy = particle->vy;
                n->vz = particle->vz;
            }
            if (flag(particle, PF_GIVE_SCALE)) {
                n->scaleX = particle->scaleX;
                n->scaleY = particle->scaleY;
                n->scaleZ = particle->scaleZ;
            }
            if (*(s32 *)&particle->scaleX != 0x10001000 || *(s32 *)&particle->scaleZ != 0x1000 || *(s32 *)&particle->scaleStepY != 0) {
                particle->flags |= 1 << PF_GROWS;
            }
            if (flag(particle, PF_GIVE_COLOR)) {
                n->fineColor.v[0] = particle->fineColor.v[0];
                n->fineColor.v[1] = particle->fineColor.v[1];
                n->fineColor.v[2] = particle->fineColor.v[2];
            }
            if (flag(particle, PF_GIVE_SCROLL) && flag(particle, PF_DRAW) && flag(n, PF_DRAW)) {
                ((ParticleEx *)n)->scrollX = ((ParticleEx *)particle)->scrollX;
                ((ParticleEx *)n)->scrollY = ((ParticleEx *)particle)->scrollY;
            }
            frames = gFrames;
            gFrames = 0;
            particleTask(n);
            gFrames = frames;
            if (particle < n) {
                taskSetFunc(n, particleFirstFrame); /* its turn comes in this frame, too: skip that */
            }
        }
    }
    gParticleStartMatrix = 0;
}

/* PTC_MOVE_SYNC: make the particles of its trail. */
void particleMoveSync(Particle *particle) {
    MATRIX matrix;
    SVECTOR rot;
    ParticleGen *gen;
    s32 i, j;
    Particle *n;

    rot.vx = 0;
    rot.vy = -ratan2(particle->vz >> 4, particle->vx >> 4);
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = particle->x >> 16;
    matrix.t[1] = particle->y >> 16;
    matrix.t[2] = particle->z >> 16;
    gParticleStartMatrix = &matrix;
    gen = resourceData(particle->trail);
    for (j = 0; j != gFrames; j++) {
        gen->wait--;
        if (gen->wait == -1) {
            for (i = 0; i <= gen->more; i++) {
                n = particleMakeAll(gen);
                if (n != 0) {
                    particleTask(n);
                }
            }
            gen->wait = gen->interval;
            if (maxDelay(gen)) {
                gen->wait += rand() % maxDelay(gen) * 2;
            }
        }
    }
    gParticleStartMatrix = 0;
}

void func_8033398C(ParticleGen *, Particle *);   /* the editor's particleUpdateFromScript */

#define keep(to, from) \
    (to)[0] = (from)[0]; \
    (to)[1] = (from)[1]; \
    (to)[2] = (from)[2];

/* A particle without a limit: waves go on, so run its script again, but keep what came from another particle. */
void particleRunAgain(Particle *particle) {
    SVECTOR rot;
    SVECTOR color;
    SVECTOR scale;
    s32 unused[4];
    ParticleGen *gen = (ParticleGen *)particle->after;
    u32 flags;

    *(u16 *)&gen->time += gFrames;
    flags = particle->flags;
    if ((flags >> PF_GIVE_ROT) & 1) {
        rot.vx = particle->rotX;
        rot.vy = particle->rotY;
        rot.vz = particle->rotZ;
    }
    if ((flags >> PF_GIVE_SCALE) & 1) {
        scale.vx = particle->scaleX;
        scale.vy = particle->scaleY;
        scale.vz = particle->scaleZ;
    }
    if ((flags >> PF_GIVE_COLOR) & 1) {
        color.vx = particle->fineColor.v[0];
        color.vy = particle->fineColor.v[1];
        color.vz = particle->fineColor.v[2];
    }
    if (gDevMachine != 0 && gen == D_803DEFCC) {
        func_8033398C(gen, particle);
    } else {
        particleUpdateFromScript(gen, particle);
    }
    if ((flags >> PF_GIVE_ROT) & 1) {
        particle->rotX = rot.vx;
        particle->rotY = rot.vy;
        particle->rotZ = rot.vz;
    }
    if ((flags >> PF_GIVE_SCALE) & 1) {
        particle->scaleX = scale.vx;
        particle->scaleY = scale.vy;
        particle->scaleZ = scale.vz;
    }
    if ((flags >> PF_GIVE_COLOR) & 1) {
        particle->fineColor.v[0] = color.vx;
        particle->fineColor.v[1] = color.vy;
        particle->fineColor.v[2] = color.vz;
    }
}

extern SVECTOR gParticleOrigin;            /* 0, 0, 0 */
s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
/* The same in one piece. */
#define gte1SetRotMatrix(r0) __asm__ volatile ("addu $12, %0, $0; lw $13, 0($12); lw $14, 4($12); ctc2 $13, $0; ctc2 $14, $1; lw $13, 8($12); lw $14, 12($12); lw $15, 16($12); ctc2 $13, $2; ctc2 $14, $3; ctc2 $15, $4" : : "r"(r0) : "$12", "$13", "$14", "$15")
#define gte1SetTransMatrix(r0) __asm__ volatile ("addu $12, %0, $0; lw $13, 20($12); lw $14, 24($12); ctc2 $13, $5; lw $15, 28($12); ctc2 $14, $6; ctc2 $15, $7" : : "r"(r0) : "$12", "$13", "$14", "$15")
#define gte1Ldv0(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $0, 0($12); lwc2 $1, 4($12)" : : "r"(r0) : "$12")
#define gte1Stlvnl(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $25, 0($12); swc2 $26, 4($12); swc2 $27, 8($12)" : : "r"(r0) : "$12", "memory")
#define gte1Ldv3(r0, r1, r2) __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$13"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$14"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)")
#define gte1Stsxy3(r0, r1, r2) __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$13"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$14"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "memory")
#define gte1Stflg(r0) __asm__ volatile ("addu $12, %0, $0; cfc2 $13, $31; nop; sw $13, 0($12)" : : "r"(r0) : "$12", "$13", "memory")
#define gte1Stszotz(r0) __asm__ volatile ("addu $12, %0, $0; mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : "r"(r0) : "$12", "$13", "memory")

/* Get the GTE ready to draw a particle. 1: it is off the screen (only for those with PF_CULL). */
s32 particleSetGte(Particle *arg) {
    Particle *particle = arg;
    VECTOR v;
    SVECTOR size;
    MATRIX t;
    union { MATRIX m; s32 s[8]; } u;
    MATRIX turnMatrix;
    s32 bonePoint;
    MATRIX *bone;
    u32 flg;
    s32 otz;
    s32 depthPart;
    ParticleGen *gen;
    MATRIX *matrix;
    u8 *k;
    Actor *actor;
    SVECTOR *corner;
    u16 *screenPos;
    s32 i;
    s32 out;
    s32 n;
    s32 x;

    if (!flag(particle, PF_NO_CAMERA)) {
        x = high(particle->x);
        size.vx = x;
        x = high(particle->y);
        size.vy = x;
        x = high(particle->z);
        size.vz = x;
        gte1SetRotMatrix(gCameraMatrix);
        gte1Ldv0(&size);
        gte_rtv0();
        gte1Stlvnl(&v);
    } else {
        setPlace(v, particle)
    }
    if (flag(particle, PF_ATTACHED)) {
        gen = particle->gen;
        k = particleFindCommand(gen->script, PTC_REF_MATRIX);
        if (k != 0) {
            matrix = (MATRIX *)(((u16 *)k)[2] | (((u16 *)k)[3] << 16));
            setPlace(v, particle)
            apply(matrix, v)
            ApplyMatrixLV(gCameraMatrix, &v, &v);
        } else {
            k = particleFindCommand(gen->script, PTC_HARITUKE);
            if (k != 0) {
                actor = charPlaceBetween(&u.m, k[2], k[3], k[4], k[5], 0);
                matrix = &u.m;
                setPlace(v, particle)
                apply(matrix, v)
                ApplyMatrixLV(gCameraMatrix, &v, &v);
                if (*(u8 *)&particle->flags >> PF_TURN_WITH) {
                    if (actor != 0) {
                        if (k[3] >= 2) {
                            actorGetPoint(actor, k[3] - 2, &bonePoint, &bone);
                            MulMatrix0(bone, &particle->m, &particle->m);
                        } else {
                            RotMatrix(&actor->rot, &turnMatrix);
                            MulMatrix0(&turnMatrix, &particle->m, &particle->m);
                        }
                    }
                }
            }
        }
    }
    if (flag(particle, PF_SOLID)) {
        if (!flag(particle, PF_ON_SCREEN)) {
            SetMulMatrix(gCameraMatrix, &particle->m);
            t.t[0] = gCameraMatrix->t[0] + v.vx;
            t.t[1] = gCameraMatrix->t[1] + v.vy;
            t.t[2] = gCameraMatrix->t[2] + v.vz;
            gte1SetTransMatrix(&t);
        } else {
            SetMulMatrix(gCameraMatrix, &particle->m);
            t.t[0] = v.vx;
            t.t[1] = v.vy;
            t.t[2] = v.vz + (gCameraLens << gGteShift);
            gte1SetTransMatrix(&t);
        }
    } else {
        if (!flag(particle, PF_ON_SCREEN)) {
            t.t[0] = gCameraMatrix->t[0] + v.vx;
            t.t[1] = gCameraMatrix->t[1] + v.vy;
            t.t[2] = gCameraMatrix->t[2] + v.vz;
            gte1SetTransMatrix(&t);
            gte1SetRotMatrix(&particle->m);
        } else {
            t.t[0] = v.vx;
            t.t[1] = v.vy;
            t.t[2] = v.vz + (gCameraLens << gGteShift);
            gte1SetTransMatrix(&t);
            gte1SetRotMatrix(&particle->m);
        }
    }
    out = 0;
    if (flag(particle, PF_CULL)) {
        if ((particle->res->flags & 0x3F) == 0xE) {
            /* six corners of the box around the model */
            corner = resourceData(particle->res);
            out = 1;
            gte1Ldv3(&corner[5], &corner[6], &corner[7]);
            gte_rtpt();
            gte1Stsxy3(&u.s[2], &u.s[3], &u.s[4]);
            gte1Ldv3(&corner[8], &corner[9], &corner[10]);
            gte_rtpt();
            gte1Stsxy3(&u.s[5], &u.s[6], &u.s[7]);
            gte1Stflg(&flg);
            gte1Stszotz(&otz);
            if (!(flg & 0x40000000)) {
                i = 0;
                n = 6;
                screenPos = (u16 *)&u.s[2];
                do {
                    if ((u32)(screenPos[0] - 1) < 0x15F) goto in;
                    if ((u16)(screenPos[1] + 0x1F) < 0xFF) goto in;
                    i++;
                    screenPos += 2;
                } while (i != n);
                goto done;
            in:
                out = 0;
            done:;
            }
        } else {
            otz = RotTransPers(&gParticleOrigin, &u.s[0], &depthPart, &flg);
            out = flg >> 31;
        }
        if (flag(particle, PF_FAR)) {
            if (gCameraLens * 2 < otz) {
                particle->number = 1;
            } else {
                particle->number = 2;
            }
        }
    }
    return out;
}
