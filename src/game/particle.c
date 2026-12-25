#include "battle.h"
#include "game.h"
#include "battle_effect.h"
#include "game/particle_parts.h"

/* Particles: making and moving them. */

/* How loud and from where a sound of a particle comes: 0 to 0x7F, 0x40 to 0xC0 for left to right. */
void particleSoundPlace(Particle *particle, s32 *pan, s32 *volume) {
    SVECTOR v;
    VECTOR sq, t;
    s32 dist, h, vol, x;

    v.vx = particle->x >> 16;
    v.vy = particle->y >> 16;
    v.vz = particle->z >> 16;
    ApplyMatrix(gCameraMatrix, &v, &t);
    t.vx += gCameraMatrix->t[0];
    t.vy += gCameraMatrix->t[1];
    t.vz += gCameraMatrix->t[2];
    Square0(&t, &sq);
    dist = SquareRoot0(sq.vx + sq.vy + sq.vz);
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
    Task *p, *next, *r;
    s32 i;

    if (size & 3) {
        size &= ~3;
        size += 4;
    }
    if (gTaskLastBeforeFree != 0) {
        p = taskAt(gTaskLastBeforeFree->next);
    } else {
        gTaskLastBeforeFree = (Task *)(gTaskMemory + 1);
        p = taskAt(gTaskLastBeforeFree->next);
    }
again:
    for (;;) {
        i = p->prev;
        if (i == 0) {
            if (gTaskLastBeforeFree != 0) {
                p = gTaskMemoryEnd;
                gTaskLastBeforeFree = 0;
                goto again;
            }
            return 0;
        }
        p = taskAt(i);
        if (p->used) {
            continue;
        }
        next = taskAt(p->next);
        if (distance((u32)p->data, (u32)next) < size) {
            continue;
        }
        gTaskCount++;
        r = (Task *)((u8 *)taskAt(p->next) - (size + TASK_HEAD));
        if (r != p) {
            if ((u32)r - (u32)p >= TASK_HEAD) {
                r->next = taskIndex(next);
                gTaskLastBeforeFree = p;
                r->prev = taskIndex(p);
                next->prev = taskIndex(r);
                p->next = taskIndex(r);
                p = r;
            } else {
                gTaskLastBeforeFree = 0;
            }
        } else {
            gTaskLastBeforeFree = 0;
        }
        p->func = func;
        p->draw = taskDrawNothing;
        p->used = 1;
        return p->data;
    }
}

/* Its memory joins the free pieces next to it. */
void taskFree(void *task) {
    Task *o = (Task *)((u8 *)task - TASK_HEAD);
    Task *p, *next;

    gTaskLastBeforeFree = o;
    o->used = 0;
    gTaskCount--;
    if (o->prev != 0) {
        u32 base = (u32)gTaskMemory;

        p = (Task *)(o->prev * 4 + base);
        if (!p->used) {
            p->next = o->next;
            next = (Task *)(o->next * 4 + base);
            next->prev = ((u32)p - base) >> 2;
            o = p;
        }
    }
    {
        u32 base = (u32)gTaskMemory;

        next = (Task *)(o->next * 4 + base);
        if (!next->used) {
            o->next = next->next;
            next = (Task *)(next->next * 4 + base);
            next->prev = ((u32)o - base) >> 2;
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
    Particle *o;
    AttachCommand *k;

    gParticleSyncGen = 0;
    o = particleMake(gen);
    if (gParticleSyncGen != 0) {
        k = particleFindCommand(gen->script, PTC_HARITUKE);
        if (k != 0) {
            charPlaceBetween(&gParticleMadeMatrix, k->who, k->part, k->who2, k->part2, 0);
        } else {
            rot.vx = 0;
            rot.vy = -ratan2(o->vz >> 4, o->vx >> 4);
            rot.vz = 0;
            RotMatrix(&rot, &gParticleMadeMatrix);
        }
        gParticleMadeMatrix.t[0] = high(o->x);
        gParticleMadeMatrix.t[1] = high(o->y);
        gParticleMadeMatrix.t[2] = high(o->z);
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
                    if (flag(o, PF_GIVE_ROT)) {
                        n->rotX = o->rotX;
                        n->rotY = o->rotY;
                        n->rotZ = o->rotZ;
                    }
                    if (flag(o, PF_GIVE_SPEED)) {
                        n->vx = o->vx;
                        n->vy = o->vy;
                        n->vz = o->vz;
                    }
                    if (flag(o, PF_GIVE_SCALE)) {
                        n->scaleX = o->scaleX;
                        n->scaleY = o->scaleY;
                        n->scaleZ = o->scaleZ;
                    }
                    if (flag(o, PF_GIVE_COLOR)) {
                        n->fineColor.v[0] = o->fineColor.v[0];
                        n->fineColor.v[1] = o->fineColor.v[1];
                        n->fineColor.v[2] = o->fineColor.v[2];
                    }
                    particleTask(n);
                }
            }
            gParticleStartMatrix = 0;
        }
    }
    return o;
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
#define wave(n) waveValue((Wave *)&k->v[n], a)
#define addRandom(d, max, shift) t = d; if (max) t += ((rand() & 0xFFFF) * max) >> shift; d = t;
#define random(max) ((max) ? ((rand() & 0xFFFF) * (max)) >> 16 : 0)
#define resize(v) { gteLddp(size); gteLdsv(v); gteGpf12(); gteStsv(&s); }

/* Make a particle: run the script of the generator (docs/effect_commands.md, "particle codes"). */
Particle *particleMake(ParticleGen *a) {
    MATRIX m, m2;
    SVECTOR s, rt;
    VECTOR v;
    SVECTOR p, ac;
    CommandHead head;
    s32 pan, volume;
    Particle *o;
    ParticleEx *x;
#define large ((ParticleEx *)o)
    MATRIX *matrix;
    ParticleCommand *k;
    PathData *path;
    Resource *r;
    s32 t, n;
    s32 z;
    u16 *hp;
    s32 cnt;
    u8 ex;            /* there is room for the fields of ParticleEx */
    u8 turns = 0;
    u8 grows = 0;
    u16 size = 0;

    matrix = gParticleStartMatrix;
    if ((a->flags >> 10) & 1) {
        gTaskLastBeforeFree = taskAt(gTaskMemoryEnd->prev);
    }
    ex = (a->flags >> 9) & 1;
    if (ex) {
        o = taskAlloc(sizeof(ParticleEx), particleTask);
        x = large;
        x->path = 0;
    } else {
        ex = (a->flags >> 1) & 1;
        if (ex) {
            o = taskAlloc(0xD8, particleTask);
            x = large;
            x->path = 0;
        } else {
            o = taskAlloc(sizeof(Particle), particleTask);
        }
    }
    if (o == 0) {
        return 0;
    }
    o->gen = a;
    o->drag = 0;
    o->after = 0;
    o->trail = 0;
    k = (ParticleCommand *)a->script;
    while (k != 0) {
        hp = (u16 *)&head;
        *hp = k->head;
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
            RotMatrix(&s, &m);
            v.vx = o->vx >> 12;
            v.vy = o->vy >> 12;
            v.vz = o->vz >> 12;
            Square0(&v, &v);
            v.vx = SquareRoot0(v.vx + v.vz + v.vy);
            v.vy = 0;
            v.vz = 0;
            ApplyMatrixLV(&m, &v, &v);
            if (matrix != 0) ApplyMatrixLV(matrix, &v, &v);
            o->vx = v.vx << 12;
            o->vy = v.vy << 12;
            o->vz = v.vz << 12;
            break;
        case PTC_EXTEND_CASTER:
            if (o->res == 0) {
                break;
            }
            if ((o->res->flags & 0x3F) == 0x14) {
                otherCasterSet(resourceData(o->res), 0);
            } else {
                otherCasterSet((Actor *)o, 1);
            }
            o->flags |= 1 << PF_CLEAN_UP;
            break;
        case PTC_EXTEND_TARGET:
            if (o->res == 0) {
                break;
            }
            if ((o->res->flags & 0x3F) == 0x14) {
                otherTargetSet(resourceData(o->res), 0);
            } else {
                otherTargetSet((Actor *)o, 1);
            }
            o->flags |= 1 << PF_CLEAN_UP;
            break;
        case PTC_PPATHLINE:
            if (ex == 0) break;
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
            large->pathLife = o->life;
            pathAt(path->path, 0, &s);
            ApplyMatrixSV(&large->pathMatrix, &s, &s);
            s.vx += large->pathMatrix.t[0];
            s.vy += large->pathMatrix.t[1];
            s.vz += large->pathMatrix.t[2];
            o->x = s.vx << 16;
            o->y = s.vy << 16;
            o->z = s.vz << 16;
            break;
        case PTC_GPATHLINE:
            findNamed(0x18)
            if (pointerArg(1) == 0) break;
            path = resourceData(pointerArg(1));
            if (matrix == 0) {
                charPlaceBetween(&path->m, path->who, path->part, path->who2, path->part2, 0);
            }
            if (a->length != 0) {
                pathAt(path->path, curveTime(((a->time - a->start) << 12) / a->length, k->v[0] & 7), &s);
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
                o->x = s.vx << 16;
                o->y = s.vy << 16;
                o->z = s.vz << 16;
            }
            break;
        case PTC_ACCELE:
            o->drag = k->v[0];
            if (k->v[1] != 0) {
                o->drag += rand() % k->v[1];
            }
            break;
        case PTC_EXPLODE:
            v.vx = o->x - gParticleStart.vx;
            v.vy = o->y - gParticleStart.vy;
            v.vz = o->z - gParticleStart.vz;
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
            o->vx += v.vx;
            o->vy += v.vy;
            o->vz += v.vz;
            break;
        case PTC_BOUND_RATE:
            o->bounce = byteArg(0);
            break;
        case PTC_BOUND_OFFSET:
            o->ground = k->v[0];
            break;
        case PTC_REBORN:
            findNamed(0xA)
            o->after = pointerArg(1);
            break;
        case PTC_BORN_SYNC:
            findNamed(0xA)
            gParticleSyncGen = pointerArg(1);
            break;
        case PTC_MOVE_SYNC:
            findNamed(0xA)
            o->trail = pointerArg(1);
            break;
        case PTC_REF_MATRIX:
            if (pointerArg(1) != 0) {
                matrix = pointerArg(1);
            }
            break;
        case PTC_HARITUKE: {
            Actor *actor;

            z = (s32)&m2;    /* FAKE: decides registers */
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
            if (k->v[5] != 0) n += a->time * k->v[5] / 2048;
            if (k->v[6] != 0) {
                t += a->time * k->v[6] / 2048;
            }
            {
                s32 r = (rand() & 0x7FFF) * t;

                r >>= 15;
                s.vx = (n + r) << gGteShift;
            }
            s.vy = 0;
            s.vz = 0;
            rt.vx = rand();
            rt.vy = rand();
            rt.vz = 0;
            RotMatrix_gte(&rt, &m);
            v.vx = k->v[2];
            v.vy = k->v[3];
            v.vz = k->v[4];
            ScaleMatrixL(&m, &v);
            ApplyMatrix(&m, &s, &v);
            if (matrix != 0) {
                s.vx = v.vx;
                s.vy = v.vy;
                s.vz = v.vz;
                ApplyMatrix(matrix, &s, &v);
            }
            o->x += v.vx << 16;
            o->y += v.vy << 16;
            o->z += v.vz << 16;
            break;
        case PTC_LSTATUS:
            if (ex == 0) break;
            x->draw.h[0] = k->v[1];
            x->draw.h[1] = k->v[2];
            x->draw.b.mix = 0;
            x->draw.b.scroll = 0;
            o->flags |= 1 << PF_DRAW;
            break;
        case PTC_LMIME:
            if (ex == 0) {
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

            if (o->res == 0) break;
            if ((o->res->flags & 0x3F) != 0x14) {
                break;
            }
            cnt = k->v[3];
            r = o->res;
            if (((r->flags >> 8) & 0x3F) == 0) {
                n = r->name;
                while ((r = resourceFindNext(r, 0x14, n)) != 0) {
                    if (((r->flags >> 8) & 0x3F) != 0) {
                        break;
                    }
                }
                if (r != 0) {
                    o->res = r;
                    ((u16 *)particleFindCommand(a->script, PTC_GRA_RESOURCE))[2] = (u32)r;
                    ((u16 *)particleFindCommand(a->script, PTC_GRA_RESOURCE))[3] = (u32)r >> 16;
                }
            }
            actor = resourceData(o->res);
            if (byteArg(3) != 0) {
                Actor *q = actorCreate(actor->model, 0);

                q->tpage = actor->tpage;
                q->clut = actor->clut;
                actorStartMotion(q, 0, 0);
                actorUpdateMotion(q);
                actorBoneMatrices(q);
                actorWorldMatrices(q);
                *(HeldItems *)q->held = *(HeldItems *)actor->held;
                o->res = resourceWrap(0x14, o->res->name, q);
                actor = q;
                o->flags |= 1 << PF_OWN_ACTOR;
                o->flags |= 1 << PF_CLEAN_UP;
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
            actorStartMotion(actor, o->pictureTime, cnt);
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
            break;
        }
        case PTC_LUV_SCROLL:
            if (ex == 0) {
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
            ((s16 *)&o->flags)[0] = k->v[1];
            ((s16 *)&o->flags)[1] = k->v[2];
            if (flag(o, PF_BOUNCE)) {
                o->bounce = 0xFF;
                o->ground = 0;
            }
            break;
        case PTC_PTN_CHANGE_INTERVAL:
            o->pictureTime = o->pictureLeft = byteArg(0);
            break;
        case PTC_GRA_RESOURCE:
            if (pointerArg(1) == 0) setPointerArg(1, k->v[5], (u32)pointerArg(3))
            o->number = k->v[0];
            if ((o->res = pointerArg(1)) == 0) break;
            taskSetDraw(o, gParticleDrawFuncs[k->v[5]]);
            if ((s32)(o->flags & 7) < 5) {
                break;
            }
            switch (k->v[5]) {
            case 0x11: {
                s32 i, j;
                Particle *q;
                u8 c;

                j = 0;
                o->flags |= 1 << PF_CLEAN_UP;
                for (i = 0; i != 3; i++, j++) {
                    if (gLights[i].brightness == 0) {
                        break;
                    }
                }
                c = 2;
                if (i != 3) {
                    c = j;
                }
            again:
                q = 0;
                while ((q = taskFindNext(q, particleTask)) != 0) {
                    if (q != o && q->res == o->res && q->number == c) {
                        particleEnd(q);
                        goto again;
                    }
                }
                o->number = c;
                break;
            }
            case 0x16:
                gParticleVoice <<= 1;
                if (gParticleVoice > 0x100) {
                    gParticleVoice = 1;
                }
                o->number = gParticleVoice;
                particleSoundPlace(o, &pan, &volume);
                soundPlayData(resourceData(o->res), gParticleVoice, pan, volume);
                break;
            case 0xE:
                taskSetDraw(o, particleDrawModelTwice);
                break;
            case 3:
                taskSetDraw(o, particleDrawPicturesTwice);
                break;
            }
            break;
        case PTC_EXTEND_DRAW:
            if (pointerArg(1) != 0) {
                taskSetDraw(o, pointerArg(1));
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
            o->vx = v.vx;
            o->vy = v.vy;
            o->vz = v.vz;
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
            addRandom(o->vx, v.vx, 10)
            addRandom(o->vy, v.vy, 10)
            addRandom(o->vz, v.vz, 10)
            break;
        case PTC_VELOCITY_SIN:
            v.vx = wave(0) >> 10;
            v.vy = wave(4) >> 10;
            v.vz = wave(8) >> 10;
            if (matrix != 0) {
                ApplyMatrixLV(matrix, &v, &v);
            }
            o->vx += v.vx;
            o->vy += v.vy;
            o->vz += v.vz;
            break;
        case PTC_POS:
            if (matrix != 0) {
                p.vx = k->v[0];
                p.vy = k->v[1];
                p.vz = k->v[2];
                if (!flag(o, PF_ATTACHED)) {
                    ApplyMatrixSV(matrix, &p, &p);
                    p.vx += matrix->t[0];
                    p.vy += matrix->t[1];
                    p.vz += matrix->t[2];
                }
                o->x = p.vx << 16;
                o->y = p.vy << 16;
                o->z = p.vz << 16;
            } else {
                o->x = k->v[0] << 16;
                o->y = k->v[1] << 16;
                o->z = k->v[2] << 16;
            }
            gParticleStart.vx = o->x;
            gParticleStart.vy = o->y;
            gParticleStart.vz = o->z;
            break;
        case PTC_GRA:
            if (matrix != 0) {
                ac.vx = k->v[0];
                ac.vy = k->v[1];
                ac.vz = k->v[2];
                ac.vx <<= 3;
                ac.vy <<= 3;
                ac.vz <<= 3;
                ApplyMatrixSV(matrix, &ac, &ac);
                o->ax = ac.vx;
                o->az = ac.vz;
                o->ay = ac.vy;
            } else {
                o->ay = k->v[1] << 3;
                o->ax = k->v[0] << 3;
                o->az = k->v[2] << 3;
            }
            break;
        case PTC_LIFE:
            o->life = k->v[0];
            break;
        case PTC_SCALE:
            if (size != 0) {
                resize(k->v)
                o->scaleX = s.vx;
                o->scaleY = s.vy;
                o->scaleZ = s.vz;
            } else {
                o->scaleX = k->v[0];
                o->scaleY = k->v[1];
                o->scaleZ = k->v[2];
            }
            break;
        case PTC_ROT:
            o->rotX = k->v[0];
            o->rotY = k->v[1];
            o->rotZ = k->v[2];
            break;
        case PTC_SOUTAI_ROT:
            if (matrix == 0) {
                break;
            }
            MatrixNormal(matrix, &m);
            o->rotY += ratan2(m.m[2][2], m.m[2][0]);
            break;
        case PTC_SOUTAI_ROT2:
            if (matrix != 0) {
                u8 *q = particleFindCommand(a->script, PTC_HARITUKE);

                if (q == 0) {
                    MatrixNormal(matrix, &m);
                    o->rotY += ratan2(m.m[2][2], m.m[2][0]);
                    o->rotZ -= ratan2(m.m[1][0], m.m[1][1]);
                    break;
                }
                charPlace(&m, q[2], q[3]);
                if (q[4] == 0) {
                    o->rotY += ratan2(m.m[2][2], m.m[2][0]);
                } else {
                    s.vx = m.t[0];
                    s.vy = m.t[1];
                    s.vz = m.t[2];
                    charPlace(&m, q[4], q[5]);
                    v.vx = m.t[0] - s.vx;
                    v.vy = m.t[1] - s.vy;
                    v.vz = m.t[2] - s.vz;
                    o->rotY -= ratan2(v.vz, v.vx);
                    Square0(&v, &v);
                    o->rotZ += ratan2(m.t[1] - s.vy, SquareRoot0(v.vx + v.vz));
                }
                break;
            }
            /* fall through */
        case PTC_SOUTAI_ROT3:
            if (matrix == 0) break;
            MatrixNormal(matrix, &m);
            o->rotY += ratan2(m.m[2][2], m.m[2][0]);
            o->rotZ -= ratan2(m.m[1][0], m.m[1][1]);
            break;
        case PTC_RGB:
            o->fineColor.v[0] = k->v[0];
            o->fineColor.v[1] = k->v[1];
            o->fineColor.v[2] = k->v[2];
            break;
        case PTC_OT_OFS:
            o->depth = k->v[0];
            break;
        case PTC_POS_SIN:
            v.vx = wave(0);
            v.vy = wave(4);
            v.vz = wave(8);
            if (matrix != 0) {
                ApplyMatrixLV(matrix, &v, &v);
            }
            o->x += v.vx;
            o->y += v.vy;
            o->z += v.vz;
            break;
        case PTC_GRA_SIN:
            o->ax += wave(0) >> 13;
            o->ay += wave(4) >> 13;
            o->az += wave(8) >> 13;
            break;
        case PTC_GRA_RAND:
            addRandom(o->ax, k->v[0], 13)
            addRandom(o->ay, k->v[1], 13)
            addRandom(o->az, k->v[2], 13)
            break;
        case PTC_LIFE_RAND:
            o->life += k->v[0];
            break;
        case PTC_LIFE_SIN:
            if (o->life != 0) {
                o->life += wave(0) >> 16;
                if (o->life <= 0) {
                    o->life = -1;
                }
            }
            break;
        case PTC_SCALE_SIN:
            s.vx = wave(0) >> 16;
            s.vy = wave(4) >> 16;
            s.vz = wave(8) >> 16;
            if (size != 0) resize((s16 *)&s)
            o->scaleX += s.vx;
            o->scaleY += s.vy;
            o->scaleZ += s.vz;
            break;
        case PTC_SCALE_RAND:
            s.vx = random(k->v[0]);
            s.vy = random(k->v[1]);
            s.vz = random(k->v[2]);
            if (size != 0) {
                resize((s16 *)&s)
            }
            o->scaleX += s.vx;
            o->scaleY += s.vy;
            o->scaleZ += s.vz;
            break;
        case PTC_SCALE_VEC:
            if (size != 0) {
                resize(k->v)
                o->scaleStepX = s.vx;
                o->scaleStepY = s.vy;
                o->scaleStepZ = s.vz;
            } else {
                o->scaleStepX = k->v[0];
                o->scaleStepY = k->v[1];
                o->scaleStepZ = k->v[2];
            }
            break;
        case PTC_SCALE_VEC_SIN:
            s.vx = wave(0) >> 16;
            s.vy = wave(4) >> 16;
            s.vz = wave(8) >> 16;
            if (size != 0) resize((s16 *)&s)
            o->scaleStepX += s.vx;
            o->scaleStepY += s.vy;
            o->scaleStepZ += s.vz;
            break;
        case PTC_SCALE_VEC_RAND:
            s.vx = random(k->v[0]);
            s.vy = random(k->v[1]);
            s.vz = random(k->v[2]);
            if (size != 0) {
                resize((s16 *)&s)
            }
            o->scaleStepX += s.vx;
            o->scaleStepY += s.vy;
            o->scaleStepZ += s.vz;
            break;
        case PTC_ROT_RAND:
            addRandom(o->rotX, k->v[0], 16)
            addRandom(o->rotY, k->v[1], 16)
            addRandom(o->rotZ, k->v[2], 16)
            break;
        case PTC_ROT_VEC:
            o->turnX = k->v[0];
            o->turnY = k->v[1];
            o->turnZ = k->v[2];
            break;
        case PTC_ROT_SIN:
            o->rotX += wave(0) >> 16;
            o->rotY += wave(4) >> 16;
            o->rotZ += wave(8) >> 16;
            break;
        case PTC_ROT_VEC_RAND:
            addRandom(o->turnX, k->v[0], 16)
            addRandom(o->turnY, k->v[1], 16)
            addRandom(o->turnZ, k->v[2], 16)
            break;
        case PTC_ROT_VEC_SIN:
            o->turnX += wave(0) >> 16;
            o->turnY += wave(4) >> 16;
            o->turnZ += wave(8) >> 16;
            break;
        case PTC_RGB_SIN:
            o->fineColor.v[0] += wave(0) >> 16;
            o->fineColor.v[1] += wave(4) >> 16;
            o->fineColor.v[2] += wave(8) >> 16;
            break;
        case PTC_RGB_VEC_SIN:
            o->colorStepR += wave(0) >> 16;
            o->colorStepG += wave(4) >> 16;
            o->colorStepB += wave(8) >> 16;
            break;
        case PTC_RGB_VEC:
            o->colorStepR = k->v[0];
            o->colorStepG = k->v[1];
            o->colorStepB = k->v[2];
            break;
        case PTC_RGB_RAND:
            addRandom(o->fineColor.v[0], k->v[0], 16)
            addRandom(o->fineColor.v[1], k->v[1], 16)
            addRandom(o->fineColor.v[2], k->v[2], 16)
            break;
        case PTC_RGB_VEC_RAND:
            addRandom(o->colorStepR, k->v[0], 16)
            addRandom(o->colorStepG, k->v[1], 16)
            addRandom(o->colorStepB, k->v[2], 16)
            break;
        case PTC_REVERSE_MOVE:
            {
                s32 i;

                for (i = 0; i != o->life; i++) {
                    o->x += o->vx << gGteShift;
                    o->y += o->vy << gGteShift;
                    o->z += o->vz << gGteShift;
                    o->vx += o->ax;
                    o->vy += o->ay;
                    o->vz += o->az;
                    if (o->drag != 0) {
                        o->vx = ((o->vx >> 6) * o->drag) >> 6;
                        o->vy = ((o->vy >> 6) * o->drag) >> 6;
                        o->vz = ((o->vz >> 6) * o->drag) >> 6;
                    }
                    if (flag(o, PF_BOUNCE)) {
                        if (o->y > ((u16)o->ground << gGteShift) << 16) {
                            o->vy = -o->vy * o->bounce / 256;
                            o->y = ((u16)o->ground << gGteShift) << 16;
                        }
                    }
                }
                if (o->drag != 0) {
                    o->drag = 0x1000000 / o->drag;
                }
                o->vx = -o->vx;
                o->vy = -o->vy;
                o->vz = -o->vz;
            }
            break;
        }
        if (head.jump) {
            k = *(ParticleCommand **)((u8 *)k + ((((*(u32 *)k >> 9) & 0x3F) + 3) & 0x7C));
        } else {
            k = (ParticleCommand *)((u8 *)k + head.size);
        }
    }
    if (o->rotX != 0 || o->rotY != 0 || o->rotZ != 0) {
        if (flag(o, PF_ZYX)) {
            RotMatrixZYX_gte((SVECTOR *)&o->rotX, &o->m);
        } else {
            RotMatrix_gte((SVECTOR *)&o->rotX, &o->m);
        }
    } else {
        o->m = gNoRotation;
    }
    if (o->scaleX != 0 || o->scaleY != 0 || o->scaleZ != 0) {
        v.vx = o->scaleX;
        v.vy = o->scaleY;
        v.vz = o->scaleZ;
        ScaleMatrix(&o->m, &v);
    }
    if (o->turnX != 0 || o->turnY != 0 || o->turnZ != 0) turns = 1;
    o->flags = (o->flags & 0xFFDFFFFF) | (turns << 21);
    if (o->scaleX != 0x1000 || o->scaleY != 0x1000 || o->scaleZ != 0x1000 || o->scaleStepX != 0 || o->scaleStepY != 0 || o->scaleStepZ != 0) {
        grows = 1;
    }
    o->flags = (o->flags & 0xFFBFFFFF) | (grows << 22);
    if (o->life == 0) {
        Task *task;

    restart:
        task = (Task *)(gTaskMemory + 1);
        while (task->next != 0) {
            if (task->used && task->func == (void *)particleTask) {
                z = (s32)task->data;

                if (((Particle *)z)->gen == a && (Particle *)z != o) {
                    particleEnd((Particle *)z);
                    goto restart;
                }
            }
            task = taskAt(task->next);
        }
        if (!(a->flags & 1)) {
            genUnlink(a);
        }
        a->flags |= 1;
        o->after = (Resource *)a;
    }
    o->color.r = o->fineColor.v[0] >> 4;
    o->color.g = o->fineColor.v[1] >> 4;
    o->color.b = o->fineColor.v[2] >> 4;
    return o;
}
extern SVECTOR *gUnusedVertBuffer;
extern u16 gParticleLines;                /* how many lines of the screen the generators took */
void tasksRun(void);             /* run the tasks */

/* Once per frame: the flash, new particles, then every task. */
void updateParticles(void) {
    CVECTOR *c;
    u32 *ot;
    ParticleGen *gen;
    s32 i, w;
    Task *t, *next;

    if (gTasksPutAway == 0) {
        ot = gOtFront + 5;
        c = &gFlashBackColor;
        w = *(s32 *)c;
        if (w & 0xFFFFFF) {
            coverScreen(ot, c, gFlashBackBlend);
        }
        c = &gFlashFrontColor;
        w = *(s32 *)c;
        if (w & 0xFFFFFF) {
            coverScreen(ot + 1, c, gFlashFrontBlend);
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
void particleExUpdate(ParticleEx *o) {
    ParticleEx *e = o; /* FAKE: the copy only steers register allocation */
    VECTOR v;
    SVECTOR pos;
    MATRIX m;
    s32 unused[2];
    MATRIX *matrix;
    PathData *path;
    s32 i;
    s32 shift;

    if ((o->draw.w >> 19) & 1) {
        v.vx = o->p.scaleStepX << 16;
        v.vy = o->p.scaleStepY << 16;
        v.vz = o->p.scaleStepZ << 16;
        v.vx |= o->growPart[0];
        v.vy |= o->growPart[1];
        v.vz |= o->growPart[2];
        for (i = 0; i != gFrames; i++) {
            v.vx += e->growMore[0] << 5;
            v.vy += e->growMore[1] << 5;
            v.vz += e->growMore[2] << 5;
        }
        o->p.scaleStepX = v.vx >> 16;
        o->p.scaleStepY = v.vy >> 16;
        o->p.scaleStepZ = v.vz >> 16;
        e->growPart[0] = v.vx;
        e->growPart[1] = v.vy;
        e->growPart[2] = v.vz;
    }
    if ((e->draw.w >> 20) & 1) {
        v.vx = (o->p.turnX << 16) | e->turnPart[0];
        v.vy = (o->p.turnY << 16) | e->turnPart[1];
        v.vz = (o->p.turnZ << 16) | e->turnPart[2];
        for (i = 0; i != gFrames; i++) {
            v.vx += e->turnMore[0] << 5;
            v.vy += e->turnMore[1] << 5;
            v.vz += e->turnMore[2] << 5;
        }
        o->p.turnX = v.vx >> 16;
        o->p.turnY = v.vy >> 16;
        o->p.turnZ = v.vz >> 16;
        e->turnPart[0] = v.vx;
        e->turnPart[1] = v.vy;
        e->turnPart[2] = v.vz;
    }
    if (e->draw.w & 1) {
        e->scrollX += e->scrollSpeedX * gFrames;
        e->scrollY += e->scrollSpeedY * gFrames;
    }
    path = e->path;
    if (path != 0 && o->pathLife != o->p.life) {
        pathAt(path->path, curveTime(((o->pathLife - o->p.life) << 12) / o->pathLife, o->pathCurve), &pos);
        if (path->flags & 1) {
            charPlaceBetween(&m, path->who, path->part, path->who2, path->part2, 0);
            matrix = &m;
        } else {
            matrix = &o->pathMatrix;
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
            o->p.vx = ((v.vx - o->p.x) >> shift) / gFrames;
            o->p.vy = ((v.vy - o->p.y) >> shift) / gFrames;
            o->p.vz = ((v.vz - o->p.z) >> shift) / gFrames;
        }
    }
}

extern Particle *gParticleRebornArg;

/* PTC_REBORN: its life is over, others start where it is. */
void particleReborn(Particle *o) {
    register u32 sp asm("$29");
    MATRIX m;
    SVECTOR s;
    VECTOR v;
    s32 unused[18];
    ParticleGen *gen;
    AttachCommand *k;
    s32 i;
    u8 attached = 0;

    if (sp <= 0x1F8001FF) {
        gParticleRebornArg = o;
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
    gen = o->gen;
    if (o->life <= 0) {
        s32 frames = gFrames;

        /* the frames that were left of its life */
        gFrames = o->life + gFrames;
        if (gFrames > 0) {
            gteLddp(gFrames);
            gteLdsv(&o->colorStepR);
            gteGpf0();
            gteStsv(&s);
            o->fineColor.v[0] += s.vx;
            o->fineColor.v[1] += s.vy;
            o->fineColor.v[2] += s.vz;
            o->color.b = (o->fineColor.v[2] & 0xFF0) >> 4;
            o->color.r = (o->fineColor.v[0] & 0xFF0) >> 4;
            o->color.g = (o->fineColor.v[1] & 0xFF0) >> 4;
            gteLdsv(&o->turnX);
            gteGpf0();
            gteStsv(&s);
            o->rotX += s.vx;
            o->rotY += s.vy;
            o->rotZ += s.vz;
            gteLdsv(&o->scaleStepX);
            gteGpf0();
            gteStsv(&s);
            o->scaleX += s.vx;
            o->scaleY += s.vy;
            o->scaleZ += s.vz;
            for (i = gFrames; i != 0; i--) {
                o->x += o->vx << gGteShift;
                o->y += o->vy << gGteShift;
                o->z += o->vz << gGteShift;
                o->vx += o->ax;
                o->vy += o->ay;
                o->vz += o->az;
                if (o->drag != 0) {
                    o->vx = ((o->vx >> 6) * o->drag) >> 6;
                    o->vy = ((o->vy >> 6) * o->drag) >> 6;
                    o->vz = ((o->vz >> 6) * o->drag) >> 6;
                }
            }
        }
        gFrames = frames;
    }
    k = particleFindCommand(gen->script, PTC_HARITUKE);
    if (k != 0) {
        charPlaceBetween(&m, k->who, k->part, k->who2, k->part2, 0);
        attached = 1;
        if (!flag(o, PF_CHILD_ADD)) {
            m.t[0] = m.t[1] = m.t[2] = 0;
        } else {
            m.t[0] = high(o->x);
            m.t[1] = high(o->y);
            m.t[2] = high(o->z);
        }
        gParticleStartMatrix = &m;
    }
    gen = resourceData(o->after);
    for (i = 0; i <= gen->more; i++) {
        Particle *n = particleMakeAll(gen);

        if (n == 0) {
            break;
        }
        if (n->life == 0) {
            particleEnd(n);
        } else {
            s32 frames;

            if (!flag(o, PF_CHILD_FREE)) {
                if (!flag(o, PF_CHILD_ADD)) {
                    if (attached && !flag(n, PF_ATTACHED) && flag(o, PF_ATTACHED)) {
                        v.vx = high(o->x);
                        v.vy = high(o->y);
                        v.vz = high(o->z);
                        ApplyMatrixLV(&m, &v, &v);
                        v.vx += m.t[0];
                        v.vy += m.t[1];
                        v.vz += m.t[2];
                        o->x = v.vx << 16;
                        o->y = v.vy << 16;
                        o->z = v.vz << 16;
                    }
                    n->x = o->x;
                    n->y = o->y;
                    n->z = o->z;
                } else if (!attached) {
                    n->x += o->x;
                    n->y += o->y;
                    n->z += o->z;
                }
            }
            if (flag(o, PF_GIVE_ROT)) {
                n->rotX = o->rotX;
                n->rotY = o->rotY;
                n->rotZ = o->rotZ;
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
            if (flag(o, PF_GIVE_SPEED)) {
                n->vx = o->vx;
                n->vy = o->vy;
                n->vz = o->vz;
            }
            if (flag(o, PF_GIVE_SCALE)) {
                n->scaleX = o->scaleX;
                n->scaleY = o->scaleY;
                n->scaleZ = o->scaleZ;
            }
            if (*(s32 *)&o->scaleX != 0x10001000 || *(s32 *)&o->scaleZ != 0x1000 || *(s32 *)&o->scaleStepY != 0) {
                o->flags |= 1 << PF_GROWS;
            }
            if (flag(o, PF_GIVE_COLOR)) {
                n->fineColor.v[0] = o->fineColor.v[0];
                n->fineColor.v[1] = o->fineColor.v[1];
                n->fineColor.v[2] = o->fineColor.v[2];
            }
            if (flag(o, PF_GIVE_SCROLL) && flag(o, PF_DRAW) && flag(n, PF_DRAW)) {
                ((ParticleEx *)n)->scrollX = ((ParticleEx *)o)->scrollX;
                ((ParticleEx *)n)->scrollY = ((ParticleEx *)o)->scrollY;
            }
            frames = gFrames;
            gFrames = 0;
            particleTask(n);
            gFrames = frames;
            if (o < n) {
                taskSetFunc(n, particleFirstFrame); /* its turn comes in this frame, too: skip that */
            }
        }
    }
    gParticleStartMatrix = 0;
}

/* PTC_MOVE_SYNC: make the particles of its trail. */
void particleMoveSync(Particle *o) {
    MATRIX m;
    SVECTOR rot;
    ParticleGen *gen;
    s32 i, j;
    Particle *n;

    rot.vx = 0;
    rot.vy = -ratan2(o->vz >> 4, o->vx >> 4);
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = o->x >> 16;
    m.t[1] = o->y >> 16;
    m.t[2] = o->z >> 16;
    gParticleStartMatrix = &m;
    gen = resourceData(o->trail);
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
    u32 f;

    *(u16 *)&gen->time += gFrames;
    f = particle->flags;
    if ((f >> PF_GIVE_ROT) & 1) {
        rot.vx = particle->rotX;
        rot.vy = particle->rotY;
        rot.vz = particle->rotZ;
    }
    if ((f >> PF_GIVE_SCALE) & 1) {
        scale.vx = particle->scaleX;
        scale.vy = particle->scaleY;
        scale.vz = particle->scaleZ;
    }
    if ((f >> PF_GIVE_COLOR) & 1) {
        color.vx = particle->fineColor.v[0];
        color.vy = particle->fineColor.v[1];
        color.vz = particle->fineColor.v[2];
    }
    if (gDevMachine != 0 && gen == D_803DEFCC) {
        func_8033398C(gen, particle);
    } else {
        particleUpdateFromScript(gen, particle);
    }
    if ((f >> PF_GIVE_ROT) & 1) {
        particle->rotX = rot.vx;
        particle->rotY = rot.vy;
        particle->rotZ = rot.vz;
    }
    if ((f >> PF_GIVE_SCALE) & 1) {
        particle->scaleX = scale.vx;
        particle->scaleY = scale.vy;
        particle->scaleZ = scale.vz;
    }
    if ((f >> PF_GIVE_COLOR) & 1) {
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
    SVECTOR sv;
    MATRIX t;
    union { MATRIX m; s32 s[8]; } u;
    MATRIX m2;
    s32 at;
    MATRIX *bone;
    u32 flg;
    s32 otz;
    s32 ip;
    ParticleGen *gen;
    MATRIX *matrix;
    u8 *k;
    Actor *actor;
    SVECTOR *corner;
    u16 *q;
    s32 i;
    s32 out;
    s32 n;
    s32 x;

    if (!flag(particle, PF_NO_CAMERA)) {
        x = high(particle->x);
        sv.vx = x;
        x = high(particle->y);
        sv.vy = x;
        x = high(particle->z);
        sv.vz = x;
        gte1SetRotMatrix(gCameraMatrix);
        gte1Ldv0(&sv);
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
                            actorGetPoint(actor, k[3] - 2, &at, &bone);
                            MulMatrix0(bone, &particle->m, &particle->m);
                        } else {
                            RotMatrix(&actor->rot, &m2);
                            MulMatrix0(&m2, &particle->m, &particle->m);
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
                q = (u16 *)&u.s[2];
                do {
                    if ((u32)(q[0] - 1) < 0x15F) goto in;
                    if ((u16)(q[1] + 0x1F) < 0xFF) goto in;
                    i++;
                    q += 2;
                } while (i != n);
                goto done;
            in:
                out = 0;
            done:;
            }
        } else {
            otz = RotTransPers(&gParticleOrigin, &u.s[0], &ip, &flg);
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
