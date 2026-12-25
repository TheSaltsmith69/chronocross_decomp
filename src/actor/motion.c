#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* Motions of characters. */

typedef struct { KeyVec rot, pos; } KeyBone;
typedef void (*PoseGetFunc)(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
extern PoseGetFunc gPoseGet, gPoseGetLast;
void motionKeyPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
void motionBetweenPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos);
void boneRestMatrix(Actor *actor, s32 bone, MATRIX *matrix);
void boneRestWorldMatrix(Actor *actor, s32 bone, MATRIX *matrix);
void headLookMove(Actor *actor, Bone *unused, s32 bone);
void TransposeMatrix(MATRIX *m0, MATRIX *m1);
void LoadAverage12(VECTOR *v0, VECTOR *v1, s32 p0, s32 p1, VECTOR *v2);

/* All its matrices. */
void actorUpdateMatrices(Actor *actor) {
    VECTOR v;

    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorGetPointPos(actor, POINT_TOP, &v);
    actor->top = v.vy;
}

/* ... and the speed of the motion. */
void actorSetMotionSpeed(Actor *actor, s16 speed) {
    actor->motionSpeed = speed;
}

/* Start a motion (the developers called it Kz_motionSetNumber). number: from 0x80 on one of those from
 * actorSetMoreMotions. how: frames to get from the last motion to this one; 0x8000: that one goes on meanwhile; 0x6000: the way to blend, see actorUpdateMotion. */
void actorStartMotion(Actor *actor, s32 number, s32 how) {
    u32 *t;
    s32 n;

    actor->lastMotion = actor->motion;
    actor->lastTime = actor->time;
    actor->lastLength = actor->length;
    if (number & 0x80) {
        t = actor->motions;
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
        t = (u32 *)actor->model->motions;
        if (number >= *t) {
            dbgPrintf("Kz_motionSetNumber(): err002 %x\n"); /* bug: without the number */
            return;
        }
    }
    t = (u32 *)t[number + 1];
    n = *(u16 *)t;
    t++;
    actor->motion = (s32 *)t;
    t = (u32 *)(how & 0x1FFF); /* FAKE: in t, only decides the registers */
    actor->blendTime = (s32)t;
    actor->blend = 0;
    actor->unused28 = 0;
    actor->number = number;
    actor->time = 0;
    actor->motionSpeed = 0;
    actor->length = n << 8;
    if (how & 0x8000) {
        actorSetFlags(actor, ACTOR_BLEND_MOVES);
    } else {
        actorClearFlags(actor, ACTOR_BLEND_MOVES);
    }
    actorClearFlags(actor, ACTOR_BLEND_HOW);
    actorSetFlags(actor, how & ACTOR_BLEND_HOW);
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
void rotShortestWay(SVECTOR *rotA, SVECTOR *rotB) {
    KeyVec way;

    way.vx = rotB->vx - rotA->vx;
    way.vy = rotB->vy - rotA->vy;
    way.vz = rotB->vz - rotA->vz;
    if (__builtin_abs(way.vx) >= 0x1000) {
        LESS_THAN_A_TURN(rotB->vx)
        LESS_THAN_A_TURN(rotA->vx)
    }
    if (__builtin_abs(way.vy) >= 0x1000) {
        LESS_THAN_A_TURN(rotB->vy)
        LESS_THAN_A_TURN(rotA->vy)
    }
    if (__builtin_abs(way.vz) >= 0x1000) {
        LESS_THAN_A_TURN(rotB->vz)
        LESS_THAN_A_TURN(rotA->vz)
    }
    way.vx = rotB->vx - rotA->vx;
    way.vy = rotB->vy - rotA->vy;
    way.vz = rotB->vz - rotA->vz;
    SHORT_WAY(rotA->vx, rotB->vx, way.vx)
    SHORT_WAY(rotA->vy, rotB->vy, way.vy)
    SHORT_WAY(rotA->vz, rotB->vz, way.vz)
}

/* The time in a motion goes on; at the end it begins again (Actor.loop) or stops. */
void motionAdvance(Actor *actor, s16 *time, s16 *length, s16 *speed) {
    s16 framesLeft = *length;
    s16 step = *speed;
    s16 moved = step;

    if (framesLeft < __builtin_abs(step)) {
        if (step > 0) {
            moved = framesLeft;
        } else {
            moved = -framesLeft;
        }
    }
    *time += moved;
    if (actor->loop != 0) {
        if (*time < 0) {
            *time += framesLeft;
        } else if (*time >= framesLeft) {
            *time -= framesLeft;
        }
    } else {
        if (*time < 0) {
            *time = 0;
            *speed = 0;
        } else if (*time >= framesLeft - 0x100) {
            *time = framesLeft - 0x100;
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
void actorUpdateMotion(Actor *actor) {
    u32 bits[8], lastBits[8];
    u8 count[4] = {0, 1, 1, 2};
    SVECTOR rot, lastRot;
    VECTOR pos, lastPos;
    Bone *bone;
    s32 n, i, nwords, frames;
    s32 *keys, *lastKeys;
    s32 k, lastK;
    s32 time, length, lastTime, lastLength;
    u32 w;

    motionAdvance(actor, &actor->time, &actor->length, &actor->motionSpeed);
    bone = actor->bones;
    n = actor->nbones;
    keys = actor->motion;
    lastKeys = actor->lastMotion;
    nwords = BITS_WORDS(n);
    for (i = 0; i < nwords; i++) {
        bits[i] = *keys++;
        lastBits[i] = *lastKeys++;
    }
    if (actor->blendTime == 0) {
        i = 0;
        k = 0;
        time = actor->time;
        length = actor->length;
        gPoseBone = (time & 0xFF) == 0 ? motionKeyBone : motionBetweenBone;
        do {
            gPoseBone(bone, (KeyVec **)keys, bits, i, time, length, k);
            bone->todo = bone->children;
            k += count[bits[(i * 2) >> 5] & 3];
            bits[(i * 2) >> 5] >>= 2;
            bone++;
            i++;
        } while (--n);
    } else {
        if (actor->flags & ACTOR_BLEND_MOVES) {
            motionAdvance(actor, &actor->lastTime, &actor->lastLength, &actor->motionSpeed);
        }
        w = actor->blend;
        i = 0;
        k = lastK = 0;
        time = actor->time;
        length = actor->length;
        lastTime = actor->lastTime;
        lastLength = actor->lastLength;
        gPoseGet = (time & 0xFF) == 0 ? motionKeyPose : motionBetweenPose;
        gPoseGetLast = (lastTime & 0xFF) == 0 ? motionKeyPose : motionBetweenPose;
        do {
            gPoseGet((KeyVec **)keys, bits, i, time, length, k, &rot, &pos);
            gPoseGetLast((KeyVec **)lastKeys, lastBits, i, lastTime, lastLength, lastK, &lastRot, &lastPos);
            if (!bone->info->flags.b.own) {
                rotShortestWay(&lastRot, &rot);
                MIX_SVECTORS(&lastRot, 0x1000 - w, &rot, w, &bone->rot);
            }
            MIX_VECTORS(&lastPos, 0x1000 - w, &pos, w, &bone->pos);
            bone->todo = bone->children;
            k += count[bits[(i * 2) >> 5] & 3];
            lastK += count[lastBits[(i * 2) >> 5] & 3];
            bits[(i * 2) >> 5] >>= 2;
            lastBits[(i * 2) >> 5] >>= 2;
            bone++;
            i++;
        } while (--n);
        switch ((actor->flags & ACTOR_BLEND_HOW) >> 13) {
        case 1:                         /* fast, then slower: a quarter of what is left */
            for (frames = gFrames; frames != 0; frames--) {
                i = 0x1000 - w;
                if (i < 4) {
                    w = 0x1000;
                } else {
                    w += i / 4;
                }
            }
            break;
        case 0:                         /* the others are all the same */
            w += 0x1000 / actor->blendTime * gFrames;
            break;
        case 2:
            w += 0x1000 / actor->blendTime * gFrames;
            break;
        case 3:
            w += 0x1000 / actor->blendTime * gFrames;
            break;
        }
        if (w > 0x1000) {
            w = 0x1000;
        }
        if ((w >= 0x1000) & (actor->blend >= 0x1000)) {
            actor->blendTime = 0;
        }
        actor->blend = w;
    }
}

/* Turn and place of a bone: for a time that is a key frame. n: how many vectors of the frame are for the bones before it. */
void motionKeyBone(Bone *boneData, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n) {
    s16 *values;

    time >>= 8;
    if (time == 0) {
        values = (s16 *)&((KeyBone *)keys[0])[bone];
        if (!boneData->info->flags.b.own) {
            boneData->rot.vx = values[0];
            boneData->rot.vy = values[1];
            boneData->rot.vz = values[2];
        }
        boneData->pos.vx = values[3];
        boneData->pos.vy = values[4];
        boneData->pos.vz = values[5];
        return;
    }
    if (bits[(bone * 2) >> 5] & 1) {
        if (!boneData->info->flags.b.own) {
            values = (s16 *)&keys[time][n];
            boneData->rot.vx = values[0];
            boneData->rot.vy = values[1];
            boneData->rot.vz = values[2];
        }
        n++;
    }
    if (bits[(bone * 2) >> 5] & 2) {
        values = (s16 *)&keys[time][n];
        boneData->pos.vx = values[0];
        boneData->pos.vy = values[1];
        boneData->pos.vz = values[2];
    }
}

/* The same to rot and pos. */
void motionKeyPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos) {
    s32 key = time >> 8;
    KeyVec *from;

    if (key == 0) {
        from = &((KeyBone *)keys[0])[bone].rot;
        rot->vx = from[0].vx;
        rot->vy = from[0].vy;
        rot->vz = from[0].vz;
        pos->vx = from[1].vx;
        pos->vy = from[1].vy;
        pos->vz = from[1].vz;
        return;
    }
    if (bits[(bone * 2) >> 5] & 1) {
        from = &keys[key][n];
        n++;
    } else {
        from = &((KeyBone *)keys[0])[bone].rot;
    }
    rot->vx = from->vx;
    rot->vy = from->vy;
    rot->vz = from->vz;
    if (bits[(bone * 2) >> 5] & 2) {
        from = &keys[key][n];
    } else {
        from = &((KeyBone *)keys[0])[bone].pos;
    }
    pos->vx = from->vx;
    pos->vy = from->vy;
    pos->vz = from->vz;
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
void motionBetweenBone(Bone *boneData, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n) {
    SVECTOR rotA, rotB;
    VECTOR posA, posB;
    KeyVec *keyA, *keyB;
    s16 part = (time & 0xFF) << 4;

    time >>= 8;
    if (bits[(bone * 2) >> 5] & 1) {
        if (!boneData->info->flags.b.own) {
            GET_KEYS(keyA, keyB, rot)
            COPY_VECTOR(rotA, keyA);
            COPY_VECTOR(rotB, keyB);
            rotShortestWay(&rotB, &rotA);
            MIX_SVECTORS(&rotA, 0x1000 - part, &rotB, part, &boneData->rot);
        }
        n++;
    }
    if (bits[(bone * 2) >> 5] & 2) {
        GET_KEYS(keyA, keyB, pos)
        COPY_VECTOR(posA, keyA);
        COPY_VECTOR(posB, keyB);
        MIX_VECTORS(&posA, 0x1000 - part, &posB, part, &boneData->pos);
    }
}

/* ... to rot and pos. */
void motionBetweenPose(KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n, SVECTOR *rot, VECTOR *pos) {
    SVECTOR rotA, rotB;
    VECTOR posA, posB;
    KeyVec *keyA, *keyB;
    s16 part = (time & 0xFF) << 4;

    time >>= 8;
    if (bits[(bone * 2) >> 5] & 1) {
        GET_KEYS(keyA, keyB, rot)
        COPY_VECTOR(rotA, keyA);
        COPY_VECTOR(rotB, keyB);
        rotShortestWay(&rotB, &rotA);
        MIX_SVECTORS(&rotA, 0x1000 - part, &rotB, part, rot);
        n++;
    } else {
        keyA = &((KeyBone *)keys[0])[bone].rot;
        COPY_VECTOR(*rot, keyA);
    }
    if (bits[(bone * 2) >> 5] & 2) {
        GET_KEYS(keyA, keyB, pos)
        COPY_VECTOR(posA, keyA);
        COPY_VECTOR(posB, keyB);
        MIX_VECTORS(&posA, 0x1000 - part, &posB, part, pos);
    } else {
        keyA = &((KeyBone *)keys[0])[bone].pos;
        COPY_VECTOR(*pos, keyA);
    }
}

/* More motions for a character (numbers from 0x80 on), ... */
void actorSetMoreMotions(Actor *actor, void *motions) {
    motionsToPointers(motions, actor->nbones);
    actor->motions = motions;
}

/* ... only its own. */
void actorClearMoreMotions(Actor *actor) {
    actor->motions = NULL;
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
void actorGetPoint(Actor *actor, s32 point, s32 *v, MATRIX **matrix) {
    SVECTOR *place = &actor->model->places->points[point];

    *v = (s32)place;
    *matrix = &actor->bones[place->pad].world;
}

/* ... where it is in the world. */
void actorGetPointPos(Actor *actor, s32 point, VECTOR *pos) {
    s32 v;
    MATRIX *matrix;

    actorGetPoint(actor, point, &v, &matrix);
    ApplyMatrix(matrix, (SVECTOR *)v, pos);
    pos->vx += matrix->t[0];
    pos->vy += matrix->t[1];
    pos->vz += matrix->t[2];
}

/* The box around it, as it is now, but not turned: from the places of its bones. */
void actorGetBox(Actor *actor, SVECTOR *min, SVECTOR *max) {
    SVECTOR lowest, highest, r, v;
    VECTOR turned;
    MATRIX matrix;
    s32 unused[16]; /* FAKE: unused */
    s32 i;

    lowest.vx = lowest.vy = lowest.vz = 0x7FFF;
    highest.vx = highest.vy = highest.vz = -0x8000;
    r.vx = -actor->rot.vx;
    r.vy = -actor->rot.vy;
    r.vz = -actor->rot.vz;
    RotMatrix(&r, &matrix);
    matrix.t[0] = -actor->bones->local.t[0];
    matrix.t[1] = 0;
    matrix.t[2] = -actor->bones->local.t[2];
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < actor->nbones; i++) {
        v.vx = actor->bones[i].world.t[0] - (actor->pos.vx >> 12);
        v.vy = actor->bones[i].world.t[1] - (actor->pos.vy >> 12);
        v.vz = actor->bones[i].world.t[2] - (actor->pos.vz >> 12);
        gte_ldv0(&v);
        gte_rt();
        gte_stlvnl(&turned);
        if (turned.vx < lowest.vx) {
            lowest.vx = turned.vx;
        }
        if (turned.vx > highest.vx) {
            highest.vx = turned.vx;
        }
        if (turned.vy < lowest.vy) {
            lowest.vy = turned.vy;
        }
        if (turned.vy > highest.vy) {
            highest.vy = turned.vy;
        }
        if (turned.vz < lowest.vz) {
            lowest.vz = turned.vz;
        }
        if (turned.vz > highest.vz) {
            highest.vz = turned.vz;
        }
    }
    *min = lowest;
    *max = highest;
}

/* The matrix of a bone without a motion: in its parent, ... */
void boneRestMatrix(Actor *actor, s32 bone, MATRIX *matrix) {
    SVECTOR r;

    r.vx = actor->bones[bone].info->rx;
    r.vy = actor->bones[bone].info->ry;
    r.vz = actor->bones[bone].info->rz;
    RotMatrixZYX_gte(&r, matrix);
    matrix->t[0] = actor->bones[bone].info->tx;
    matrix->t[1] = actor->bones[bone].info->ty;
    matrix->t[2] = actor->bones[bone].info->tz;
}

/* ... in the world. */
void boneRestWorldMatrix(Actor *actor, s32 bone, MATRIX *matrix) {
    MATRIX own;

    boneRestMatrix(actor, bone, &own);
    CompMatrix(&actor->bones[actor->bones[bone].info->parent].world, &own, matrix);
}

/* From now on its head turns to Actor.look. matrix: turns it before its own rotation, or 0. slow: up to 0xFFF, 0: as before. */
void actorStartLook(Actor *actor, MATRIX *matrix, s32 slow) {
    s32 unused[2]; /* FAKE: unused */
    VECTOR scale, r, v;
    MATRIX restMatrix, inverse;
    s32 i;

    if ((u16)(slow - 1) < 0xFFF) {
        actor->headSlow = slow;
    }
    i = actor->model->places->points[POINT_HEAD].pad;
    if (!actor->bones[i].info->flags.b.own) {
        boneRestWorldMatrix(actor, i, &restMatrix);
        v.vx = 0;
        v.vy = 0;
        v.vz = 0x1000;
        RotMatrix(&actor->rot, &inverse);
        if (matrix != NULL) {
            MulMatrix2(matrix, &inverse);
        }
        ApplyMatrixLV(&inverse, &v, &v);
        scale.vx = 0x1000000 / actor->scale.vx;
        scale.vy = 0x1000000 / actor->scale.vy;
        scale.vz = 0x1000000 / actor->scale.vz;
        ScaleMatrix(&restMatrix, &scale);
        TransposeMatrix(&restMatrix, &inverse);
        ApplyMatrixLV(&inverse, &v, &r);
        VectorNormal(&r, &r);
        actor->headDir = r;
        actor->bones[i].info->flags.b.own = 1;
        actor->bones[i].info->flags.b.stop = 0;
        actor->bones[i].move = headLookMove;
    }
}

/* It looks straight ahead again, then the head moves with the motion as before. */
void actorStopLook(Actor *actor, MATRIX *matrix) {
    VECTOR headPos, v;
    MATRIX r;
    s32 i = actor->model->places->points[POINT_HEAD].pad;

    if (actor->bones[i].info->flags.b.own == 1) {
        actorGetPointPos(actor, POINT_HEAD, &headPos);
        v.vx = 0;
        v.vy = 0;
        v.vz = -0x1000;
        RotMatrix(&actor->rot, &r);
        if (matrix != NULL) {
            MulMatrix2(matrix, &r);
        }
        ApplyMatrixLV(&r, &v, &v);
        actor->look.vx = headPos.vx + v.vx;
        actor->look.vy = headPos.vy + v.vy;
        actor->look.vz = headPos.vz + v.vz;
        actor->bones[i].info->flags.b.stop = 1;
    }
}

/* The rotation (x and z) that turns the y axis to v. */
void rotToDirection(VECTOR *v, SVECTOR *rot) {
    MATRIX matrix;
    VECTOR r;

    rot->vx = -ratan2(v->vz, v->vy);
    rot->vy = 0;
    rot->vz = 0;
    RotMatrix(rot, &matrix);
    ApplyMatrixLV(&matrix, v, &r);
    rot->vx = -rot->vx;
    rot->vz = -ratan2(r.vx, r.vy);
}

#define ABS(n) ((n) < 0 ? -(n) : (n))
/* Bone.move of a head that looks at Actor.look: some of the way each frame, and not farther than a neck can. */
void headLookMove(Actor *actor, Bone *unused, s32 bone) {
    MATRIX matrix, r;
    VECTOR scale, v, u;
    SVECTOR now, goal;
    s32 slow = actor->headSlow;
    s32 lowest, highest, n;

    boneRestWorldMatrix(actor, bone, &matrix);
    actorGetPointPos(actor, POINT_HEAD, &u);
    u.vx -= actor->look.vx;
    u.vy -= actor->look.vy;
    u.vz -= actor->look.vz;
    VectorNormal(&u, &u);
    scale.vx = 0x1000000 / actor->scale.vx;
    scale.vy = 0x1000000 / actor->scale.vy;
    scale.vz = 0x1000000 / actor->scale.vz;
    ScaleMatrix(&matrix, &scale);
    TransposeMatrix(&matrix, &r);
    ApplyMatrixLV(&r, &u, &v);
    VectorNormal(&v, &v);
    rotToDirection(&v, &goal);
    rotToDirection(&actor->headDir, &now);
    if (goal.vz < now.vz) {
        lowest = goal.vz;
        highest = now.vz;
    } else {
        lowest = now.vz;
        highest = goal.vz;
    }
    if (lowest < -0x180) {
        lowest = -0x180;
    }
    if (highest > 0x200) {
        highest = 0x200;
    }
    n = gFrames;
    u = actor->headDir;
    scale = v;
    for (; n != 0; n--) {
        v = scale;
        LoadAverage12(&actor->headDir, &v, slow, 0x1000 - slow, &v);
        VectorNormal(&v, &v);
        rotToDirection(&v, &now);
        if (now.vx > 0x200) {
            now.vx = 0x200;
        } else if (now.vx < -0x200) {
            now.vx = -0x200;
        }
        if (now.vz > highest) {
            now.vz = highest;
        } else if (now.vz < lowest) {
            now.vz = lowest;
        }
        RotMatrix(&now, &r);
        v.vx = 0;
        v.vy = 0x1000;
        v.vz = 0;
        ApplyMatrixLV(&r, &v, &v);
        VectorNormal(&v, &v);
        actor->headDir = v;
    }
    r.t[0] = actor->bones[bone].info->tx;
    r.t[1] = actor->bones[bone].info->ty;
    r.t[2] = actor->bones[bone].info->tz;
    boneRestMatrix(actor, bone, &matrix);
    MulMatrix(&r, &matrix);
    actor->bones[bone].local = r;
    scale.vx = v.vx - u.vx;
    scale.vy = v.vy - u.vy;
    scale.vz = v.vz - u.vz;
    if (ABS(scale.vx) < 0x40 && ABS(scale.vz) < 0x40) {
        actor->bones[bone].info->flags.b.turns = 0;
        if (actor->bones[bone].info->flags.b.stop) {
            actor->bones[bone].info->flags.b.stop = 0;
            actor->bones[bone].info->flags.b.own = 0;
            actor->bones[bone].move = NULL;
        }
    } else {
        actor->bones[bone].info->flags.b.turns = 1;
    }
}
