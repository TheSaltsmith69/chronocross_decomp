#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* Characters: bones, files, creating them, colors. */

typedef struct {
    s32 uv01, uv2;                      /* the places in the texture, two bytes each */
    s32 secondColors;                   /* 1: with the second line of the colors */
} ActorFT3;
typedef struct {
    s32 uv01, uv23;
    s32 secondColors, padC;
} ActorFT4;
/* The task of actorMakeWhiteClut. */
typedef struct {
    void *next, *prev, *func;
    Actor *actor;
    s32 loaded;
    u16 *colors;
    RECT r;
} ClutTask;
extern VECTOR gNoPlace;               /* 0, 0, 0 */
extern SVECTOR gNoTurn;              /* 0, 0, 0 */
extern MATRIX gPlainMatrix;               /* changes nothing */
void actorSetup(ActorFile *file, Actor *actor);
void actorAddResources(Actor *actor);
s32 actorFileCountBones(ActorFile *file);
void actorFileCountVerts(ActorFile *file, s32 *n);
void actorCountCluts(Actor *actor, s32 *n);
void whitenColors(u16 *colors, s32 n);
void whiteClutTask(ClutTask *task);
void actorSetEffectSize(Actor *);

/* Draw a character. */
void actorDraw(Actor *actor, u32 *ot) {
    actor->draw(actor, ot);
}

/* The matrix of each bone, in its parent: from its own turn and place and those of the motion. */
void actorBoneMatrices(Actor *actor) {
    SVECTOR v;
    VECTOR scale;
    SVECTOR w;
    MATRIX matrix, n;
    BoneInfo *info;
    s32 sumZ;
    s32 xy, z, xy2, z2;
    Bone *bone = actor->bones;
    s32 left = actor->nbones;
    s32 i = 0;

    do {
        info = bone->info;
        if (!info->flags.b.own) {
            xy = *(s32 *)&info->rx;
            z = *(s32 *)&info->rz;
            xy2 = *(s32 *)&bone->rot.vx;
            z2 = *(s32 *)&bone->rot.vz;
            {
                s32 x = (s16)xy + (s16)xy2;

                v.vx = x;
            }
            v.vy = (xy >> 16) + (xy2 >> 16);
            v.vz = sumZ = (s16)z + (s16)z2;
            RotMatrixZYX_gte(&v, &bone->local);
        tail:
            scale.vx = bone->scale.vx;
            scale.vy = bone->scale.vy;
            scale.vz = bone->scale.vz;
            ScaleMatrix(&bone->local, &scale);
            bone->local.t[0] = info->tx + bone->pos.vx;
            bone->local.t[1] = info->ty + bone->pos.vy;
            bone->local.t[2] = info->tz + bone->pos.vz;
        } else if (bone->move == NULL) {
            xy = *(s32 *)&info->rx;
            z = *(s32 *)&info->rz;
            xy2 = *(s32 *)&bone->rot.vx;
            z2 = *(s32 *)&bone->rot.vz;
            {
                s32 x = (s16)xy;

                v.vx = x;
            }
            v.vy = xy >> 16;
            v.vz = z;
            w.vx = xy2;
            w.vy = xy2 >> 16;
            w.vz = z2;
            RotMatrixZYX_gte(&v, &matrix);
            RotMatrixZYX_gte(&w, &n);
            MulMatrix0(&matrix, &n, &bone->local);
            goto tail;
        } else {
            bone->move(actor, bone, i);
        }
        bone++;
        i++;
    } while (--left != 0);
}

/* The matrix of the whole character. */
#define ACTOR_MATRIX(a, m, s, X, Y, Z)          \
    if (gProgramKind == 0) {                      \
        RotMatrix(&a->rot, &m);                 \
    } else {                                    \
        RotMatrixZYX(&a->rot, &m);              \
    }                                           \
    if (gParentMatrix != NULL) {                   \
        MulMatrix2(gParentMatrix, &m);             \
    }                                           \
    s.vx = a->scale.vx;                         \
    s.vy = a->scale.vy;                         \
    s.vz = a->scale.vz;                         \
    ScaleMatrix(&m, &s);                        \
    if (a->flags & ACTOR_MIRROR_X) {            \
        m.m[0][0] = -m.m[0][0];                 \
        m.m[0][1] = -m.m[0][1];                 \
        m.m[0][2] = -m.m[0][2];                 \
    }                                           \
    if (a->flags & ACTOR_MIRROR_Y) {            \
        m.m[1][0] = -m.m[1][0];                 \
        m.m[1][1] = -m.m[1][1];                 \
        m.m[1][2] = -m.m[1][2];                 \
    }                                           \
    if (a->flags & ACTOR_MIRROR_Z) {            \
        m.m[2][0] = -m.m[2][0];                 \
        m.m[2][1] = -m.m[2][1];                 \
        m.m[2][2] = -m.m[2][2];                 \
    }                                           \
    m.t[0] = (X) >> 12;                         \
    m.t[1] = (Y) >> 12;                         \
    m.t[2] = (Z) >> 12

/* The matrix of each bone, in the world. */
void actorWorldMatrices(Actor *actor) {
    MATRIX m;
    VECTOR ownScale;
    Bone *bone = actor->bones;
    s32 left = actor->nbones;
    Bone *parentBone;
    s32 n;

    do {
        n = bone->info->parent;
        if (n != -1) {
            parentBone = &actor->bones[n];
            if (parentBone->todo != 0) {
                CompMatrix(&parentBone->world, &bone->local, &bone->world);
                bone->todo = bone->children;
                parentBone->todo--;
            } else if (bone->todo != 0) {
                CompMatrix(&parentBone->world, &bone->local, &bone->world);
            }
        } else {
            ACTOR_MATRIX(actor, m, ownScale, actor->pos.vx, actor->pos.vy, actor->pos.vz);
            CompMatrix(&m, &bone->local, &bone->world);
        }
        bone++;
    } while (--left != 0);
}

/* List a bone and all its parents; for the next three, which do only these. */
s16 *boneListParents(Actor *actor, s16 bone, s16 *count) {
    s16 *list = memAlloc(actor->nbones * sizeof(s16), 1, 4);
    Bone *parentBone;
    s32 n;

    if (list == NULL) {
        return NULL;
    }
    parentBone = &actor->bones[bone];
    list[0] = bone;
    n = 1;
    while (parentBone->info->parent != -1) {
        list[n] = parentBone->info->parent;
        parentBone = &actor->bones[parentBone->info->parent];
        n++;
    }
    *count = n;
    return list;
}

/* Turn and place at this time of the motion. */
void boneListPose(Actor *actor, s16 n, s16 *list, s16 time) {
    u32 bits[8];
    s16 count[4] = {0, 1, 1, 2};
    s32 *motionWords = actor->motion;
    Bone *bone = actor->bones;
    s32 i, j, words, k, length;

    words = BITS_WORDS(actor->nbones);
    for (i = 0; i < words; i++) {
        bits[i] = *motionWords++;
    }
    k = 0;
    length = actor->length;
    gPoseBone = (time & 0xFF) == 0 ? motionKeyBone : motionBetweenBone;
    j = n - 1;
    i = 0;
    while (j >= 0) {
        if (i == list[j]) {
            j--;
            gPoseBone(&bone[i], (KeyVec **)motionWords, bits, i, time, length, k);
        }
        k += count[bits[(i * 2) >> 5] & 3];
        bits[(i * 2) >> 5] >>= 2;
        i++;
    }
}

/* As actorBoneMatrices. */
void boneListMatrices(Actor *actor, s16 n, s16 *list) {
    SVECTOR v;
    VECTOR scale;
    BoneInfo *info;
    Bone *bone;
    s32 x, sumZ;
    s32 xy, z, xy2, z2;
    s32 i;

    for (i = 0; i < n; i++) {
        bone = &actor->bones[list[i]];
        info = bone->info;
        xy = *(s32 *)&info->rx;
        z = *(s32 *)&info->rz;
        xy2 = *(s32 *)&bone->rot.vx;
        z2 = *(s32 *)&bone->rot.vz;
        v.vx = x = (s16)xy + (s16)xy2;
        v.vy = (xy >> 16) + (xy2 >> 16);
        sumZ = (s16)z + (s16)z2;
        v.vz = sumZ;
        RotMatrixZYX_gte(&v, &bone->local);
        scale.vx = bone->scale.vx;
        scale.vy = bone->scale.vy;
        scale.vz = bone->scale.vz;
        ScaleMatrix(&bone->local, &scale);
        bone->local.t[0] = info->tx + bone->pos.vx;
        bone->local.t[1] = info->ty + bone->pos.vy;
        bone->local.t[2] = info->tz + bone->pos.vz;
    }
}

/* As actorWorldMatrices, where it is after so many frames. */
void boneListWorldMatrices(Actor *actor, s16 n, s16 *list, s16 frames) {
    MATRIX m;
    VECTOR ownScale;
    s32 i;

    for (i = n - 1; i >= 0; i--) {
        Bone *bone = &actor->bones[list[i]];
        s32 parent = bone->info->parent;

        if (parent != -1) {
            CompMatrix(&actor->bones[parent].world, &bone->local, &bone->world);
        } else {
            ACTOR_MATRIX(actor, m, ownScale, actor->pos.vx + actor->speed.vx * frames, actor->pos.vy + actor->speed.vy * frames, actor->pos.vz + actor->speed.vz * frames);
            CompMatrix(&m, &bone->local, &bone->world);
        }
    }
}

/* A count and that many offsets: to pointers, ... */
void offsetsToPointers(s32 *table) {
    s32 base;
    s32 n;
    s32 v;

    base = (s32)table;
    n = table[0];
    table++;
    if (table[0] < 0) {
        return;
    }
    while (--n != -1) {
        v = *table;
        if (v != 0) {
            *table = v + base;
            table++;
        }
    }
}

/* ... and back. */
void pointersToOffsets(s32 *table) {
    s32 base = (s32)table;
    s32 n = table[0];
    s32 v;

    table = table + 1;
    if (*table >= 0) {
        return;
    }
    while (--n != -1) {
        v = *table;
        if (v) {
            *table = v - base;
            table++;
        }
    }
}

void meshesToPointers(s32 *table);
void meshesToOffsets(s32 *table);
void motionsToOffsets(s32 *table, s32 nbones);
/* A file of a character: offsets to pointers, ... */
void actorFileToPointers(void *data) {
    ActorFile *file = data;
    s32 n;
    s32 count = file->count;

    offsetsToPointers((s32 *)file);
    meshesToPointers(file->meshes);
    motionsToPointers(file->motions, actorFileCountBones(file));
    if (count >= 5) {
        if (file->scripts != NULL) {
            offsetsToPointers(file->scripts);
        }
    }
    actorFileCountVerts(file, &n);
    if (gMostVerts < n) {
        gMostVerts = n;
    }
}

/* ... and back. */
void actorFileToOffsets(void *data) {
    ActorFile *file = data;
    s32 count = file->count;

    meshesToOffsets(file->meshes);
    motionsToOffsets(file->motions, actorFileCountBones(file));
    if (count >= 5) {
        if (file->scripts != NULL) {
            pointersToOffsets(file->scripts);
        }
    }
    pointersToOffsets((s32 *)file);
}

/* The meshes: to pointers, ... */
void meshesToPointers(s32 *table) {
    s32 *h = table;
    s32 base = (s32)table;
    s32 n = *table++;
    s32 count, address, b;

    do {
        *table++ += base;
    } while (--n != 0);
    table += 2;
    n = *h;
    do {
        address = *table + base;                  /* ActorMesh */
        *table++ = address;
        b = *table + base;
        *table++ = b;
        *table++ += base;
        count = *table++;
        *table++ += b;
        table += count;                         /* corners with one bone */
        count = *table++;
        *table++ += b;
        table += count * 3;                     /* with two: 3 words each */
        count = *table++;
        do {
            table++;                        /* PrimList */
            *table++ += address;
        } while (--count != 0);
    } while (--n != 0);
}

/* ... and back. */
void meshesToOffsets(s32 *table) {
    s32 *h = table;
    s32 base = (s32)table;
    s32 n = *table++;
    s32 count, address, b;

    do {
        *table++ -= base;
    } while (--n != 0);
    table += 2;
    n = *h;
    do {
        address = table[0];
        b = table[1];
        *table++ = address - base;
        *table++ -= base;
        *table++ -= base;
        count = *table++;
        *table++ -= b;
        table += count;
        count = *table++;
        *table++ -= b;
        table += count * 3;
        count = *table++;
        do {
            table++;
            *table++ -= address;
        } while (--count != 0);
    } while (--n != 0);
}

/* The motions: to pointers, if they are not already, ... */
void motionsToPointers(void *motions, s32 nbones) {
    s32 *entry = motions;
    s32 base = (s32)entry;
    s32 count = *entry;
    s32 bits;
    s32 *key;
    s32 n;

    entry++;
    if (*entry < 0) {
        return;
    }
    bits = BITS_WORDS(nbones) * 4;
    do {
        *entry += base;
        key = (s32 *)*entry;
        n = *key++;
        key = (s32 *)((u8 *)key + bits);
        do {
            *key += *entry;
            key++;
        } while (--n != 0);
        entry++;
        count--;
    } while (count != 0);
}

/* ... and back. */
void motionsToOffsets(s32 *table, s32 nbones) {
    s32 base;
    s32 n;
    s32 nkeys;
    s32 bits;
    s32 *motion;
    s32 *key;

    base = (s32)table;
    n = *table;
    table++;
    bits = BITS_WORDS(nbones) * 4;
    do {
        motion = (s32 *)*table;
        *table = (s32)motion - base;
        key = motion;
        nkeys = *key++;
        key = (s32 *)((u8 *)key + bits);
        do {
            *key++ -= (s32)motion;
        } while (--nkeys != 0);
        table++;
    } while (--n != 0);
}

/* Set up a character; its bones are behind it. */
void actorSetup(ActorFile *file, Actor *actor) {
    s32 i, n;
    Bone *bone;
    BoneInfo *info;
    CVECTOR *color;
    u32 count;
    void *scripts;
    Bone *bones;

    actor->model = file;
    actor->motion = actor->lastMotion = 0;
    actor->motions = 0;
    actor->unused10 = 0;
    actor->nbones = actorFileCountBones(file);
    bones = (Bone *)(actor + 1);
    actor->motionSpeed = 0x100;
    actor->loop = 1;
    actor->unused14 = actor->number = actor->time = actor->length = actor->lastTime = actor->lastLength = actor->blendTime = actor->blend = 0;
    actor->unused28 = 0;
    actor->scriptSpeed = 0x40;
    *(s32 *)&actor->color = *(s32 *)&actor->waterColor = 0x808080;
    actor->tpage = actor->clut = actor->whiteClut = 0;
    actor->headSlow = 0xE00;
    actor->uvAdd = actor->waterDepth = actor->water = 0;
    actor->flags = 0x200;
    actor->pos = gNoPlace;
    actor->speed = gNoPlace;
    actor->rot = gNoTurn;
    actor->scale.vx = actor->scale.vy = actor->scale.vz = 0x1000;
    actor->bones = bones;
    bone = bones;
    info = (BoneInfo *)(file->skeleton + 1);
    for (i = 0; i < actor->nbones; i++) {
        bone->todo = 0;
        bone->children = boneCountChildren(file, i);
        bone->local = gPlainMatrix;
        bone->world = gPlainMatrix;
        bone->rot = gNoTurn;
        bone->pos = gNoPlace;
        bone->scale.vx = bone->scale.vy = bone->scale.vz = 0x1000;
        bone->info = info;
        bone->move = NULL;
        info->flags.all = 0;
        bone++;
        info++;
    }
    n = actorFileCountMeshes(file);
    color = file->places->colors;
    for (i = 0; i < n; i++) {
        actor->colors[i] = *color++;
    }
    count = file->count;
    scripts = file->scripts;
    if (count >= 5 && scripts != file) {
        actor->scripts = scripts;
    } else {
        actor->scripts = 0;
    }
    actor->takenBy = NULL;
    actor->args = NULL;
    actor->moreScripts = NULL;
    actor->late = 0;
    actor->depth = 0;
    for (i = 3; i >= 0; i--) {
        actor->calls[i] = 0;
    }
    for (i = 15; i >= 0; i--) {
        actor->vars[i] = 0;
    }
    actor->moveTime = 0;
    actor->signal = 1;
    actor->trail[0] = actor->trail[1] = -1;
    actor->trailBlend = 0;
    *(s32 *)&actor->trailColorA = *(s32 *)&actor->trailColorB = 0x808080;
    actor->trailFade = 0;
    for (i = 0; i < 8; i++) {
        actor->trails[i].next = (TrailNode *)&actor->trails[i];
        actor->trails[i].prev = (TrailNode *)&actor->trails[i];
        actor->trails[i].draw = NULL;
    }
    actor->eyes = 0;
    actor->unused1BD = 1;
    actor->unused1BE = 2;
    actor->eyesDrawn = 0;
    for (i = 0; i < 2; i++) {
        actor->held[i].file = NULL;
        actor->held[i].model = NULL;
        *(VECTOR *)&actor->held[i].x = gNoPlace;
        actor->held[i].rot = gNoTurn;
        actor->held[i].bone = 0;
    }
    actor->blinkTime = 0;
    actor->look.vx = 0;
    actor->look.vy = 0;
    actor->look.vz = -0x1000;
    actor->headDir.vx = 0;
    actor->headDir.vy = 0x1000;
    actor->headDir.vz = 0;
    actorSetEffectSize(actor);
    actorResetDraw(actor);
    actor->other = NULL;
}

/* Make a character from its file, in new memory, ... */
Actor *actorCreate(void *file, s32 top) {
    Actor *actor = memAlloc(actorFileCountBones(file) * sizeof(Bone) + sizeof(Actor), top, 4);

    actorSetup(file, actor);
    actorAddResources(actor);
    return actor;
}

/* ... in this memory; returns what is behind it. */
void *actorCreateAt(void *file, Actor *actor, void *unused) {
    actorSetup(file, actor);
    actorAddResources(actor);
    return &actor->bones[actor->nbones];
}

/* Free a character. */
void actorFree(Actor *actor) {
    particleTasksEnd(actor);
    actorFreeResources(actor);
    memFree(actor);
}

/* The resources of its file, if it has some: make them known, ... */
void actorAddResources(Actor *actor) {
    ActorFile *file = actor->model;

    if (file->count >= 6) {
        Resource *res = file->file;

        if (res != NULL && !(res->flags & 0x3F)) {
            fileOpen(res);
            fileUseAll(file->file);
        }
    }
}

/* ... free them. */
void actorFreeResources(Actor *actor) {
    ActorFile *file = actor->model;

    if (file->count >= 6) {
        Resource *res = file->file;

        if (res != NULL) {
            if (res->flags & 0x3F) {
                fileClose(res);
            }
        }
    }
}

/* Give it a copy of itself that can have other values, for its shadow, ... */
void actorAddShadowCopy(Actor *original, s32 top) {
    s32 n = actorFileCountBones(original->model);
    Actor *actor;
    s32 i;

    if (original->other == NULL) {
        memNameNext("OBJHEAD SHADOW");
        actor = memAlloc(n * sizeof(Bone) + sizeof(Actor), top, 4);
        *actor = *original;
        actor->bones = (Bone *)(actor + 1);
        for (i = 0; i < actor->nbones; i++) {
            actor->bones[i] = original->bones[i];
        }
        original->other = actor;
    }
}

/* ... free that. */
void actorFreeShadowCopy(Actor *actor) {
    if (actor->other != NULL) {
        memFree(actor->other);
        actor->other = NULL;
    }
}

/* How many bones, ... */
s32 actorFileCountBones(ActorFile *file) {
    return *file->skeleton;
}

/* ... meshes, ... */
s32 actorFileCountMeshes(ActorFile *file) {
    return *file->meshes;
}

/* ... motions, ... */
void actorCountMotions(Actor *actor, s32 *n) {
    *n = *actor->model->motions;
}

/* The primitives of a mesh: a count, then PrimLists of ActorFT3 and ActorFT4. */
void actorMeshPrims(Actor *actor, s32 mesh, void *prims) {
    s32 *meshWords = (s32 *)actor->model->meshes[mesh + 1];

    meshWords = &meshWords[meshWords[3] + 5];
    *(s32 **)prims = (s32 *)((u8 *)meshWords + (*meshWords * 12 + 8));
}

/* ... corners, ... */
void actorFileCountVerts(ActorFile *file, s32 *n) {
    s32 *list;
    s32 *mesh;
    u8 *group;
    s32 count;
    s32 left;

    *n = 0;
    list = file->meshes;
    count = *list++;
    do {
        mesh = (s32 *)*list++;
        left = mesh[3];
        group = (u8 *)(mesh + 5);
        while (--left != -1) {
            *n += *(u16 *)group;
            group += 4;
        }
        left = *(s32 *)group;
        group += 8;
        while (--left != -1) {
            *n += *(s32 *)group;
            group += 12;
        }
        count--;
    } while (count != 0);
}

/* How many corners an actor has. */
void actorCountVerts(Actor *actor, s32 *n) {
    actorFileCountVerts(actor->model, n);
}

/* ... faces. */
void actorCountFaces(Actor *actor, s32 *faces) {
    s32 *list;
    s32 i, n, left;

    *faces = 0;
    n = *actor->model->meshes;
    i = 0;
    do {
        actorMeshPrims(actor, i, &list);
        left = *list++;
        do {
            *faces += ((u16 *)list++)[1];
            list++;
        } while (--left != 0);
        i++;
    } while (--n != 0);
}

/* The four s16 behind the list of the meshes. */
void actorGetModelSize(Actor *actor, s16 *size) {
    s32 *entry = actor->model->meshes;

    entry += *entry;
    *(SVECTOR *)size = *(SVECTOR *)(entry + 1);
}

/* Where its texture is, ... */
void actorGetTexturePos(Actor *actor, s16 *x, s16 *y) {
    s32 page = actor->tpage & 0x1F;

    *x = (page & 0xF) << 6;
    *y = (page >> 4) << 8;
}

/* ... its colors. */
void actorGetClutPos(Actor *actor, s16 *x, s16 *y) {
    u16 clut = actor->clut;

    *x = (clut & 0x3F) * 16;
    *y = (u32)(clut & 0x7FFF) >> 6;
}

/* How many lines of 256 colors it has: 2 if one of its faces uses the second. */
void actorCountCluts(Actor *actor, s32 *n) {
    s32 *entry;
    s32 all = 0;
    s32 *list = actor->model->meshes;
    s32 count = *list++;

    do {
        s32 *mesh = (s32 *)*list++;
        s32 left;

        mesh = (s32 *)((u8 *)mesh + (mesh[3] * 4 + 0x14));
        entry = (s32 *)((u8 *)mesh + (*mesh * 12 + 8));
        left = *entry++;
        do {
            s32 id = *entry++;
            s32 *prim = (s32 *)*entry++;
            s32 pairs = id >> 16;

            switch (id & 0xFFFF) {
            case 0x24:
                for (; pairs != 0; pairs--) {
                    all |= ((ActorFT3 *)prim)->secondColors;
                    prim += sizeof(ActorFT3) / 4;
                }
                break;
            case 0x2C:
                for (; pairs != 0; pairs--) {
                    all |= ((ActorFT4 *)prim)->secondColors;
                    prim += sizeof(ActorFT4) / 4;
                }
                break;
            }
        } while (--left != 0);
    } while (--count != 0);
    *n = (all & 1) + 1;
}

/* Make all colors white, but not 0 (nothing there); they keep the bit for translucent. */
void whitenColors(u16 *colors, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (colors[i] != 0) {
            colors[i] |= 0x7FFF;
        }
    }
}

/* Task: load the palette with its colors made white, one frame later give back the memory. */
void whiteClutTask(ClutTask *task) {
    if (task->loaded == 0) {
        task->loaded = 1;
        whitenColors(task->colors, task->r.h << 8);
        LoadImage(&task->r, task->colors);
        return;
    }
    memFree(task->colors);
    actorTaskEnd(task);
}

/* Put a white copy of its colors at x, y, for when it flashes; now, or (later) with a task without waiting. */
void actorMakeWhiteClut(Actor *actor, s32 later, s32 x, s32 y) {
    RECT r;
    s32 n;
    u16 *colors;

    actorCountCluts(actor, &n);
    actorGetClutPos(actor, &r.x, &r.y);
    r.w = 0x100;
    r.h = n;
    colors = memAlloc(n << 9, 1, 4);
    StoreImage(&r, colors);
    if (later == 0) {
        DrawSync(0);
        whitenColors(colors, n << 8);
        r.x = x;
        r.y = y;
        LoadImage(&r, colors);
        DrawSync(0);
        memFree(colors);
    } else {
        ClutTask *task = actorTaskStart(actor, whiteClutTask);

        task->loaded = 0;
        task->actor = actor;
        task->colors = colors;
        task->r.x = x;
        task->r.y = y;
        task->r.w = 0x100;
        task->r.h = n;
    }
    actor->whiteClut = (y << 6) | ((x >> 4) & 0x3F);
}

/* Two lines that are only white, the first with a transparent color 0. */
void loadWhiteCluts(s32 x, s32 y) {
    RECT r;
    u16 *colors;
    s32 i;
    s32 w;

    r.x = x;
    r.y = y;
    r.w = 0x100;
    r.h = 1;
    colors = memAlloc(0x200, 1, 4);
    colors[0] = 0;
    for (i = 1; i < 0x100; i++) {
        colors[i] = 0xFFFF;
    }
    LoadImage(&r, colors);
    DrawSync(0);
    r.y += 2;
    w = 0xFFFF;
    for (i = 0xFF; i >= 0; i--) {
        colors[i] = w;
    }
    LoadImage(&r, colors);
    DrawSync(0);
    memFree(colors);
}

#define FOR_TEXTURED(file, triangles, quads)                    \
    u32 *p = (u32 *)((ActorFile *)file)->meshes;                \
    s32 n = *p++;                                               \
    s32 add = (v & 0xFF) << 8;                                  \
    u32 *m, *o;                                                 \
    s32 count, id, num;                                         \
    void *prim;                                                 \
                                                                \
    do {                                                        \
        o = (u32 *)*p++;                                        \
        o = (u32 *)((u8 *)o + (o[3] * 4 + 0x14));               \
        m = (u32 *)((u8 *)o + (*o * 12 + 8));                   \
        count = *m++;                                           \
        do {                                                    \
            id = *m++;                                          \
            prim = (void *)*m++;                                \
            num = id >> 16;                                     \
            switch (id & 0xFF) {                                \
            case 0x24:                                          \
                triangles(prim, num, add);                      \
                break;                                          \
            case 0x2C:                                          \
                quads(prim, num, add);                          \
                break;                                          \
            }                                                   \
        } while (--count != 0);                                 \
    } while (--n != 0)

void moveUvDownFT3(ActorFT3 *, s32 n, u16 add);
void moveUvDownFT4(ActorFT4 *, s32 n, u16 add);
void moveUvUpFT3(ActorFT3 *, s32 n, u16 add);
void moveUvUpFT4(ActorFT4 *, s32 n, u16 add);

/* Its texture is v lines lower in the texture page, ... */
void actorFileMoveUvDown(void *file, s32 unused, u16 v) {
    FOR_TEXTURED(file, moveUvDownFT3, moveUvDownFT4);
}

#define CHANGE_UV(op, type, second, add2)       \
    s32 add1 = (add << 16) | add;               \
    s32 *a = &prim->uv01;                       \
    s32 *b = &prim->second;                     \
                                                \
    do {                                        \
        *a op add1;                             \
        a += sizeof(type) / 4;                  \
        *b op add2;                             \
        b += sizeof(type) / 4;                  \
    } while (--n != 0)

/* Move the texture of textured triangles lower. */
void moveUvDownFT3(ActorFT3 *prim, s32 n, u16 add) {
    CHANGE_UV(+=, ActorFT3, uv2, add);
}

/* Move the texture of textured quads lower. */
void moveUvDownFT4(ActorFT4 *prim, s32 n, u16 add) {
    CHANGE_UV(+=, ActorFT4, uv23, add1);
}

/* ... or higher. */
void actorFileMoveUvUp(void *file, s32 unused, u16 v) {
    FOR_TEXTURED(file, moveUvUpFT3, moveUvUpFT4);
}

/* Move the texture of textured triangles higher. */
void moveUvUpFT3(ActorFT3 *prim, s32 n, u16 add) {
    CHANGE_UV(-=, ActorFT3, uv2, add);
}

/* Move the texture of textured quads higher. */
void moveUvUpFT4(ActorFT4 *prim, s32 n, u16 add) {
    CHANGE_UV(-=, ActorFT4, uv23, add1);
}

/* The same with what actorSetTexture has found. */
void actorMoveUvDown(Actor *actor) {
    u16 add = actor->uvAdd;

    actorFileMoveUvDown(actor->model, add & 0xFF, add >> 8);
}

/* ... or higher. */
void actorMoveUvUp(Actor *actor) {
    u16 add = actor->uvAdd;

    actorFileMoveUvUp(actor->model, add & 0xFF, add >> 8);
}

/* What draws it, ... */
void actorSetDraw(Actor *actor, void *draw) {
    actor->draw = draw;
}

/* ... as usual. */
void actorResetDraw(Actor *actor) {
    actor->draw = actorDrawNormal;
}

/* Set flags (ACTOR_...), ... */
void actorSetFlags(Actor *actor, s32 flags) {
    actor->flags |= flags;
}

/* ... clear them. */
void actorClearFlags(Actor *actor, s32 flags) {
    actor->flags &= ~flags;
}

/* Its color, ... */
void actorSetColor(Actor *actor, s32 color) {
    *(s32 *)&actor->color = color;
}

/* ... under water. */
void actorSetWaterColor(Actor *actor, s32 color) {
    *(s32 *)&actor->waterColor = color;
}

/* The way to blend. */
void actorSetBlend(Actor *actor, s32 blend) {
    actor->tpage = (actor->tpage & 0xFF9F) | ((blend & 3) << 5);
}

/* Where its texture is (how: 1: 256 colors); what is not at the edge of a texture page goes to uvAdd. */
void actorSetTexture(Actor *actor, s32 how, s32 blend, u32 x, s32 y) {
    actor->tpage = ((how & 3) << 7) | ((blend & 3) << 5) | ((s16)(y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2); /* getTPage */
    actor->uvAdd = (y & 0xFF) << 8;
}

/* Where its colors are, ... */
void actorSetClut(Actor *actor, u32 x, s32 y) {
    actor->clut = getClut(x, y);
}

/* ... the white ones. */
void actorSetWhiteClut(Actor *actor, u32 x, s32 y) {
    actor->whiteClut = getClut(x, y);
}

/* How far its texture is moved. */
void actorSetUvAdd(Actor *actor, s16 add) {
    actor->uvAdd = add;
}

/* Set the place, ... */
void actorSetPos(Actor *actor, VECTOR *pos) {
    actor->pos.vx = pos->vx;
    actor->pos.vy = pos->vy;
    actor->pos.vz = pos->vz;
}

/* ... the turn, ... */
void actorSetRot(Actor *actor, SVECTOR *rot) {
    *(s32 *)&actor->rot.vx = *(s32 *)&rot->vx;
    *(s32 *)&actor->rot.vz = *(s32 *)&rot->vz;
}

/* ... the size, ... */
void actorSetScale(Actor *actor, SVECTOR *scale) {
    *(s32 *)&actor->scale.vx = *(s32 *)&scale->vx;
    *(s32 *)&actor->scale.vz = *(s32 *)&scale->vz;
}

/* Flags of a mesh: set, ... */
void actorSetMeshFlags(Actor *actor, s32 mesh, s32 flags) {
    actor->colors[mesh].cd |= flags;
}

/* ... clear. */
void actorClearMeshFlags(Actor *actor, s32 mesh, s32 flags) {
    actor->colors[mesh].cd &= ~flags;
}

/* It stands in water: how deep, where the surface is. */
void actorSetWater(Actor *actor, s32 depth, s32 y) {
    *(s32 *)&actor->waterDepth = (y << 16) | depth;
}
