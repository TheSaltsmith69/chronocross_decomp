#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* Motions of characters. */

typedef struct { KeyVec rot, pos; } KeyBone;
typedef void (*PoseGetFunc)(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
extern PoseGetFunc gPoseGet, gPoseGetLast;
void motionKeyPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
void motionBetweenPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
void boneRestMatrix(Actor *a, s32 bone, MATRIX *m);
void boneRestWorldMatrix(Actor *a, s32 bone, MATRIX *m);
void headLookMove(Actor *a, Bone *b, s32 bone);
void TransposeMatrix(MATRIX *m0, MATRIX *m1);
void LoadAverage12(VECTOR *v0, VECTOR *v1, s32 p0, s32 p1, VECTOR *v2);

/* All its matrices. */
void actorUpdateMatrices(Actor *a) {
    VECTOR v;

    actorBoneMatrices(a);
    actorWorldMatrices(a);
    actorGetPointPos(a, POINT_TOP, &v);
    a->top = v.vy;
}

/* ... and the speed of the motion. */
void actorSetMotionSpeed(Actor *a, s16 speed) {
    a->motionSpeed = speed;
}

/* Start a motion (the developers called it Kz_motionSetNumber). number: from 0x80 on one of those from
 * actorSetMoreMotions. how: frames to get from the last motion to this one; 0x8000: that one goes on meanwhile; 0x6000: the way to blend, see actorUpdateMotion. */
void actorStartMotion(Actor *a, s32 number, s32 how) {
    u32 *t;
    s32 n;

    a->lastMotion = a->motion;
    a->lastTime = a->time;
    a->lastLength = a->length;
    if (number & 0x80) {
        t = a->motions;
        number -= 0x80;
        if (t != NULL) {
            if (number >= *t) {
                dbgPrintf("Kz_motionSetNumber(): err000 %x\n", number + 0x80);
                return;
            }
        } else {
            dbgPrintf("Kz_motionSetNumber(): err001\n");
            return;
        }
    } else {
        t = (u32 *)a->model->motions;
        if (number >= *t) {
            dbgPrintf("Kz_motionSetNumber(): err002 %x\n"); /* bug: without the number */
            return;
        }
    }
    t = (u32 *)t[number + 1];
    n = *(u16 *)t;
    t++;
    a->motion = (s32 *)t;
    t = (u32 *)(how & 0x1FFF); /* FAKE: in t, only decides the registers */
    a->blendTime = (s32)t;
    a->blend = 0;
    a->unused28 = 0;
    a->number = number;
    a->time = 0;
    a->motionSpeed = 0;
    a->length = n << 8;
    if (how & 0x8000) {
        actorSetFlags(a, ACTOR_BLEND_MOVES);
    } else {
        actorClearFlags(a, ACTOR_BLEND_MOVES);
    }
    actorClearFlags(a, ACTOR_BLEND_HOW);
    actorSetFlags(a, how & ACTOR_BLEND_HOW);
}

#define LESS_THAN_A_TURN(x)             \
    if (__builtin_abs(x) >= 0x1000) {   \
        if (x < 0) {                    \
            x = -(-x & 0xFFF);          \
        } else {                        \
            x = x & 0xFFF;              \
        }                               \
    }
#define SHORT_WAY(from, to, d)          \
    if (__builtin_abs(d) > 0xC00) {     \
        if (d < 0) {                    \
            to += 0x1000;               \
        } else {                        \
            to -= 0x1000;               \
        }                               \
    }

/* Change two rotations so that it is the short way from one to the other. */
void rotShortestWay(SVECTOR *a, SVECTOR *b) {
    KeyVec d;

    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    if (__builtin_abs(d.vx) >= 0x1000) {
        LESS_THAN_A_TURN(b->vx)
        LESS_THAN_A_TURN(a->vx)
    }
    if (__builtin_abs(d.vy) >= 0x1000) {
        LESS_THAN_A_TURN(b->vy)
        LESS_THAN_A_TURN(a->vy)
    }
    if (__builtin_abs(d.vz) >= 0x1000) {
        LESS_THAN_A_TURN(b->vz)
        LESS_THAN_A_TURN(a->vz)
    }
    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    SHORT_WAY(a->vx, b->vx, d.vx)
    SHORT_WAY(a->vy, b->vy, d.vy)
    SHORT_WAY(a->vz, b->vz, d.vz)
}

/* The time in a motion goes on; at the end it begins again (Actor.loop) or stops. */
void motionAdvance(Actor *a, s16 *time, s16 *length, s16 *speed) {
    s16 l = *length;
    s16 s = *speed;
    s16 d = s;

    if (l < __builtin_abs(s)) {
        if (s > 0) {
            d = l;
        } else {
            d = -l;
        }
    }
    *time += d;
    if (a->loop != 0) {
        if (*time < 0) {
            *time += l;
        } else if (*time >= l) {
            *time -= l;
        }
    } else {
        if (*time < 0) {
            *time = 0;
            *speed = 0;
        } else if (*time >= l - 0x100) {
            *time = l - 0x100;
            *speed = 0;
        }
    }
}

/* Mix two vectors with the GTE: gte_lddp(how much), load one, gte_gpf12(); the same with gte_gpl12() adds the other. */
#define gte_lddp(r0) __asm__ volatile ("mtc2 %0, $8" : : "r"(r0))
#define gte_ldsvir(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 2(%0); lhu $14, 4(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")
#define gte_gpl12() __asm__ volatile ("nop; nop; gpl 1")
#define gte_stlvir(r0) __asm__ volatile ("swc2 $9, 0(%0); swc2 $10, 4(%0); swc2 $11, 8(%0)" : : "r"(r0) : "memory")
#define MIX_SVECTORS(a, partA, b, partB, out)   \
    gte_lddp(partA);                            \
    gte_ldsvir(a);                              \
    gte_gpf12();                                \
    gte_lddp(partB);                            \
    gte_ldsvir(b);                              \
    gte_gpl12();                                \
    gte_stsvir(out)
#define MIX_VECTORS(a, partA, b, partB, out)    \
    gte_lddp(partA);                            \
    gte_ldlvl(a);                               \
    gte_gpf12();                                \
    gte_lddp(partB);                            \
    gte_ldlvl(b);                               \
    gte_gpl12();                                \
    gte_stlvir(out)

/* A frame of its motion: turn and place of each bone, mixed with those of the last motion for some time. */
void actorUpdateMotion(Actor *a) {
    u32 bits[8], lastBits[8];
    u8 count[4] = {0, 1, 1, 2};
    SVECTOR rot, lastRot;
    VECTOR pos, lastPos;
    Bone *p;
    s32 n, i, m, dt;
    s32 *keys, *lastKeys;
    s32 k, lastK;
    s32 time, length, lastTime, lastLength;
    u32 w;

    motionAdvance(a, &a->time, &a->length, &a->motionSpeed);
    p = a->bones;
    n = a->nbones;
    keys = a->motion;
    lastKeys = a->lastMotion;
    m = BITS_WORDS(n);
    for (i = 0; i < m; i++) {
        bits[i] = *keys++;
        lastBits[i] = *lastKeys++;
    }
    if (a->blendTime == 0) {
        i = 0;
        k = 0;
        time = a->time;
        length = a->length;
        gPoseBone = (time & 0xFF) == 0 ? motionKeyBone : motionBetweenBone;
        do {
            gPoseBone(p, (KeyVec **)keys, bits, i, time, length, k);
            p->todo = p->children;
            k += count[bits[(i * 2) >> 5] & 3];
            bits[(i * 2) >> 5] >>= 2;
            p++;
            i++;
        } while (--n);
    } else {
        if (a->flags & ACTOR_BLEND_MOVES) {
            motionAdvance(a, &a->lastTime, &a->lastLength, &a->motionSpeed);
        }
        w = a->blend;
        i = 0;
        k = lastK = 0;
        time = a->time;
        length = a->length;
        lastTime = a->lastTime;
        lastLength = a->lastLength;
        gPoseGet = (time & 0xFF) == 0 ? motionKeyPose : motionBetweenPose;
        gPoseGetLast = (lastTime & 0xFF) == 0 ? motionKeyPose : motionBetweenPose;
        do {
            gPoseGet((KeyVec **)keys, bits, i, time, length, k, &rot, &pos);
            gPoseGetLast((KeyVec **)lastKeys, lastBits, i, lastTime, lastLength, lastK, &lastRot, &lastPos);
            if (!p->info->flags.b.own) {
                rotShortestWay(&lastRot, &rot);
                MIX_SVECTORS(&lastRot, 0x1000 - w, &rot, w, &p->rot);
            }
            MIX_VECTORS(&lastPos, 0x1000 - w, &pos, w, &p->pos);
            p->todo = p->children;
            k += count[bits[(i * 2) >> 5] & 3];
            lastK += count[lastBits[(i * 2) >> 5] & 3];
            bits[(i * 2) >> 5] >>= 2;
            lastBits[(i * 2) >> 5] >>= 2;
            p++;
            i++;
        } while (--n);
        switch ((a->flags & ACTOR_BLEND_HOW) >> 13) {
        case 1:                         /* fast, then slower: a quarter of what is left */
            for (dt = gFrames; dt != 0; dt--) {
                i = 0x1000 - w;
                if (i < 4) {
                    w = 0x1000;
                } else {
                    w += i / 4;
                }
            }
            break;
        case 0:                         /* the others are all the same */
            w += 0x1000 / a->blendTime * gFrames;
            break;
        case 2:
            w += 0x1000 / a->blendTime * gFrames;
            break;
        case 3:
            w += 0x1000 / a->blendTime * gFrames;
            break;
        }
        if (w > 0x1000) {
            w = 0x1000;
        }
        if ((w >= 0x1000) & (a->blend >= 0x1000)) {
            a->blendTime = 0;
        }
        a->blend = w;
    }
}

/* Turn and place of a bone: for a time that is a key frame. n: how many vectors of the frame are for the bones before it. */
void motionKeyBone(Bone *p, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n) {
    s16 *s;

    time >>= 8;
    if (time == 0) {
        s = (s16 *)&((KeyBone *)keys[0])[bone];
        if (!p->info->flags.b.own) {
            p->rot.vx = s[0];
            p->rot.vy = s[1];
            p->rot.vz = s[2];
        }
        p->pos.vx = s[3];
        p->pos.vy = s[4];
        p->pos.vz = s[5];
        return;
    }
    if (bits[(bone * 2) >> 5] & 1) {
        if (!p->info->flags.b.own) {
            s = (s16 *)&keys[time][n];
            p->rot.vx = s[0];
            p->rot.vy = s[1];
            p->rot.vz = s[2];
        }
        n++;
    }
    if (bits[(bone * 2) >> 5] & 2) {
        s = (s16 *)&keys[time][n];
        p->pos.vx = s[0];
        p->pos.vy = s[1];
        p->pos.vz = s[2];
    }
}

/* The same to rot and pos. */
void motionKeyPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos) {
    s32 f = time >> 8;
    KeyVec *s;

    if (f == 0) {
        s = &((KeyBone *)keys[0])[bone].rot;
        rot->vx = s[0].vx;
        rot->vy = s[0].vy;
        rot->vz = s[0].vz;
        pos->vx = s[1].vx;
        pos->vy = s[1].vy;
        pos->vz = s[1].vz;
        return;
    }
    if (bits[(bone * 2) >> 5] & 1) {
        s = &keys[f][n];
        n++;
    } else {
        s = &((KeyBone *)keys[0])[bone].rot;
    }
    rot->vx = s->vx;
    rot->vy = s->vy;
    rot->vz = s->vz;
    if (bits[(bone * 2) >> 5] & 2) {
        s = &keys[f][n];
    } else {
        s = &((KeyBone *)keys[0])[bone].pos;
    }
    pos->vx = s->vx;
    pos->vy = s->vy;
    pos->vz = s->vz;
}

/* The two key frames around the time; after the last one comes the first again. */
#define GET_KEYS(a, b, what)                            \
    if (time == 0) {                                    \
        a = &((KeyBone *)keys[0])[bone].what;           \
    } else {                                            \
        a = &keys[time][n];                             \
    }                                                   \
    if (time + 1 >= length >> 8) {                      \
        b = &((KeyBone *)keys[0])[bone].what;           \
    } else {                                            \
        b = &keys[time + 1][n];                         \
    }
#define COPY_VECTOR(to, from)   \
    (to).vx = (from)->vx;       \
    (to).vy = (from)->vy;       \
    (to).vz = (from)->vz

/* Turn and place of a bone: for a time between two key frames, ... */
void motionBetweenBone(Bone *p, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n) {
    SVECTOR rotA, rotB;
    VECTOR posA, posB;
    KeyVec *a, *b;
    s16 part = (time & 0xFF) << 4;

    time >>= 8;
    if (bits[(bone * 2) >> 5] & 1) {
        if (!p->info->flags.b.own) {
            GET_KEYS(a, b, rot)
            COPY_VECTOR(rotA, a);
            COPY_VECTOR(rotB, b);
            rotShortestWay(&rotB, &rotA);
            MIX_SVECTORS(&rotA, 0x1000 - part, &rotB, part, &p->rot);
        }
        n++;
    }
    if (bits[(bone * 2) >> 5] & 2) {
        GET_KEYS(a, b, pos)
        COPY_VECTOR(posA, a);
        COPY_VECTOR(posB, b);
        MIX_VECTORS(&posA, 0x1000 - part, &posB, part, &p->pos);
    }
}

/* ... to rot and pos. */
void motionBetweenPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos) {
    SVECTOR rotA, rotB;
    VECTOR posA, posB;
    KeyVec *a, *b;
    s16 part = (time & 0xFF) << 4;

    time >>= 8;
    if (bits[(bone * 2) >> 5] & 1) {
        GET_KEYS(a, b, rot)
        COPY_VECTOR(rotA, a);
        COPY_VECTOR(rotB, b);
        rotShortestWay(&rotB, &rotA);
        MIX_SVECTORS(&rotA, 0x1000 - part, &rotB, part, rot);
        n++;
    } else {
        a = &((KeyBone *)keys[0])[bone].rot;
        COPY_VECTOR(*rot, a);
    }
    if (bits[(bone * 2) >> 5] & 2) {
        GET_KEYS(a, b, pos)
        COPY_VECTOR(posA, a);
        COPY_VECTOR(posB, b);
        MIX_VECTORS(&posA, 0x1000 - part, &posB, part, pos);
    } else {
        a = &((KeyBone *)keys[0])[bone].pos;
        COPY_VECTOR(*pos, a);
    }
}

/* More motions for a character (numbers from 0x80 on), ... */
void actorSetMoreMotions(Actor *a, void *motions) {
    motionsToPointers(motions, a->nbones);
    a->motions = motions;
}

/* ... only its own. */
void actorClearMoreMotions(Actor *a) {
    a->motions = NULL;
}

/* How many children a bone has. */
s32 boneCountChildren(ActorFile *file, s32 bone) {
    BoneInfo *info = (BoneInfo *)(file->skeleton + 1);
    s32 n = *file->skeleton;
    s32 count = 0;

    while (--n != -1) {
        if (bone == info->parent) {
            count++;
        }
        info++;
    }
    return count;
}

/* A point of the character (POINT_...) and the matrix of its bone, ... */
void actorGetPoint(Actor *a, s32 point, s32 *v, MATRIX **m) {
    SVECTOR *p = &a->model->places->points[point];

    *v = (s32)p;
    *m = &a->bones[p->pad].world;
}

/* ... where it is in the world. */
void actorGetPointPos(Actor *a, s32 point, VECTOR *pos) {
    s32 v;
    MATRIX *m;

    actorGetPoint(a, point, &v, &m);
    ApplyMatrix(m, (SVECTOR *)v, pos);
    pos->vx += m->t[0];
    pos->vy += m->t[1];
    pos->vz += m->t[2];
}

/* The box around it, as it is now, but not turned: from the places of its bones. */
void actorGetBox(Actor *a, SVECTOR *min, SVECTOR *max) {
    SVECTOR lo, hi, r, v;
    VECTOR o;
    MATRIX m;
    s32 unused[16]; /* FAKE: unused */
    s32 i;

    lo.vx = lo.vy = lo.vz = 0x7FFF;
    hi.vx = hi.vy = hi.vz = -0x8000;
    r.vx = -a->rot.vx;
    r.vy = -a->rot.vy;
    r.vz = -a->rot.vz;
    RotMatrix(&r, &m);
    m.t[0] = -a->bones->local.t[0];
    m.t[1] = 0;
    m.t[2] = -a->bones->local.t[2];
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < a->nbones; i++) {
        v.vx = a->bones[i].world.t[0] - (a->pos.vx >> 12);
        v.vy = a->bones[i].world.t[1] - (a->pos.vy >> 12);
        v.vz = a->bones[i].world.t[2] - (a->pos.vz >> 12);
        gte_ldv0(&v);
        gte_rt();
        gte_stlvnl(&o);
        if (o.vx < lo.vx) {
            lo.vx = o.vx;
        }
        if (o.vx > hi.vx) {
            hi.vx = o.vx;
        }
        if (o.vy < lo.vy) {
            lo.vy = o.vy;
        }
        if (o.vy > hi.vy) {
            hi.vy = o.vy;
        }
        if (o.vz < lo.vz) {
            lo.vz = o.vz;
        }
        if (o.vz > hi.vz) {
            hi.vz = o.vz;
        }
    }
    *min = lo;
    *max = hi;
}

/* The matrix of a bone without a motion: in its parent, ... */
void boneRestMatrix(Actor *a, s32 bone, MATRIX *m) {
    SVECTOR r;

    r.vx = a->bones[bone].info->rx;
    r.vy = a->bones[bone].info->ry;
    r.vz = a->bones[bone].info->rz;
    RotMatrixZYX_gte(&r, m);
    m->t[0] = a->bones[bone].info->tx;
    m->t[1] = a->bones[bone].info->ty;
    m->t[2] = a->bones[bone].info->tz;
}

/* ... in the world. */
void boneRestWorldMatrix(Actor *a, s32 bone, MATRIX *m) {
    MATRIX own;

    boneRestMatrix(a, bone, &own);
    CompMatrix(&a->bones[a->bones[bone].info->parent].world, &own, m);
}

/* From now on its head turns to Actor.look. m: turns it before its own rotation, or 0. slow: up to 0xFFF, 0: as before. */
void actorStartLook(Actor *a, MATRIX *m, s32 slow) {
    s32 unused[2]; /* FAKE: unused */
    VECTOR s, r, v;
    MATRIX c, d;
    s32 i;

    if ((u16)(slow - 1) < 0xFFF) {
        a->headSlow = slow;
    }
    i = a->model->places->points[POINT_HEAD].pad;
    if (!a->bones[i].info->flags.b.own) {
        boneRestWorldMatrix(a, i, &c);
        v.vx = 0;
        v.vy = 0;
        v.vz = 0x1000;
        RotMatrix(&a->rot, &d);
        if (m != NULL) {
            MulMatrix2(m, &d);
        }
        ApplyMatrixLV(&d, &v, &v);
        s.vx = 0x1000000 / a->scale.vx;
        s.vy = 0x1000000 / a->scale.vy;
        s.vz = 0x1000000 / a->scale.vz;
        ScaleMatrix(&c, &s);
        TransposeMatrix(&c, &d);
        ApplyMatrixLV(&d, &v, &r);
        VectorNormal(&r, &r);
        a->headDir = r;
        a->bones[i].info->flags.b.own = 1;
        a->bones[i].info->flags.b.stop = 0;
        a->bones[i].move = headLookMove;
    }
}

/* It looks straight ahead again, then the head moves with the motion as before. */
void actorStopLook(Actor *a, MATRIX *m) {
    VECTOR p, v;
    MATRIX r;
    s32 i = a->model->places->points[POINT_HEAD].pad;

    if (a->bones[i].info->flags.b.own == 1) {
        actorGetPointPos(a, POINT_HEAD, &p);
        v.vx = 0;
        v.vy = 0;
        v.vz = -0x1000;
        RotMatrix(&a->rot, &r);
        if (m != NULL) {
            MulMatrix2(m, &r);
        }
        ApplyMatrixLV(&r, &v, &v);
        a->look.vx = p.vx + v.vx;
        a->look.vy = p.vy + v.vy;
        a->look.vz = p.vz + v.vz;
        a->bones[i].info->flags.b.stop = 1;
    }
}

/* The rotation (x and z) that turns the y axis to v. */
void rotToDirection(VECTOR *v, SVECTOR *rot) {
    MATRIX m;
    VECTOR r;

    rot->vx = -ratan2(v->vz, v->vy);
    rot->vy = 0;
    rot->vz = 0;
    RotMatrix(rot, &m);
    ApplyMatrixLV(&m, v, &r);
    rot->vx = -rot->vx;
    rot->vz = -ratan2(r.vx, r.vy);
}

#define ABS(n) ((n) < 0 ? -(n) : (n))
/* Bone.move of a head that looks at Actor.look: some of the way each frame, and not farther than a neck can. */
void headLookMove(Actor *a, Bone *unused, s32 bone) {
    MATRIX m, r;
    VECTOR d, v, u;
    SVECTOR now, goal;
    s32 slow = a->headSlow;
    s32 lo, hi, n;

    boneRestWorldMatrix(a, bone, &m);
    actorGetPointPos(a, POINT_HEAD, &u);
    u.vx -= a->look.vx;
    u.vy -= a->look.vy;
    u.vz -= a->look.vz;
    VectorNormal(&u, &u);
    d.vx = 0x1000000 / a->scale.vx;
    d.vy = 0x1000000 / a->scale.vy;
    d.vz = 0x1000000 / a->scale.vz;
    ScaleMatrix(&m, &d);
    TransposeMatrix(&m, &r);
    ApplyMatrixLV(&r, &u, &v);
    VectorNormal(&v, &v);
    rotToDirection(&v, &goal);
    rotToDirection(&a->headDir, &now);
    if (goal.vz < now.vz) {
        lo = goal.vz;
        hi = now.vz;
    } else {
        lo = now.vz;
        hi = goal.vz;
    }
    if (lo < -0x180) {
        lo = -0x180;
    }
    if (hi > 0x200) {
        hi = 0x200;
    }
    n = gFrames;
    u = a->headDir;
    d = v;
    for (; n != 0; n--) {
        v = d;
        LoadAverage12(&a->headDir, &v, slow, 0x1000 - slow, &v);
        VectorNormal(&v, &v);
        rotToDirection(&v, &now);
        if (now.vx > 0x200) {
            now.vx = 0x200;
        } else if (now.vx < -0x200) {
            now.vx = -0x200;
        }
        if (now.vz > hi) {
            now.vz = hi;
        } else if (now.vz < lo) {
            now.vz = lo;
        }
        RotMatrix(&now, &r);
        v.vx = 0;
        v.vy = 0x1000;
        v.vz = 0;
        ApplyMatrixLV(&r, &v, &v);
        VectorNormal(&v, &v);
        a->headDir = v;
    }
    r.t[0] = a->bones[bone].info->tx;
    r.t[1] = a->bones[bone].info->ty;
    r.t[2] = a->bones[bone].info->tz;
    boneRestMatrix(a, bone, &m);
    MulMatrix(&r, &m);
    a->bones[bone].local = r;
    d.vx = v.vx - u.vx;
    d.vy = v.vy - u.vy;
    d.vz = v.vz - u.vz;
    if (ABS(d.vx) < 0x40 && ABS(d.vz) < 0x40) {
        a->bones[bone].info->flags.b.turns = 0;
        if (a->bones[bone].info->flags.b.stop) {
            a->bones[bone].info->flags.b.stop = 0;
            a->bones[bone].info->flags.b.own = 0;
            a->bones[bone].move = NULL;
        }
    } else {
        a->bones[bone].info->flags.b.turns = 1;
    }
}
