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
void actorSetup(ActorFile *file, Actor *a);
void actorAddResources(Actor *a);
s32 actorFileCountBones(ActorFile *file);
void actorFileCountVerts(ActorFile *file, s32 *n);
void actorCountCluts(Actor *a, s32 *n);
void whitenColors(u16 *colors, s32 n);
void whiteClutTask(ClutTask *t);
void actorSetEffectSize(Actor *);

/* Draw a character. */
void actorDraw(Actor *a, u32 *ot) {
    a->draw(a, ot);
}

/* The matrix of each bone, in its parent: from its own turn and place and those of the motion. */
void actorBoneMatrices(Actor *a) {
    SVECTOR v;
    VECTOR s;
    SVECTOR w;
    MATRIX m, n;
    BoneInfo *q;
    s32 zz;
    s32 xy, z, xy2, z2;
    Bone *p = a->bones;
    s32 c = a->nbones;
    s32 i = 0;

    do {
        q = p->info;
        if (!q->flags.b.own) {
            xy = *(s32 *)&q->rx;
            z = *(s32 *)&q->rz;
            xy2 = *(s32 *)&p->rot.vx;
            z2 = *(s32 *)&p->rot.vz;
            {
                s32 x = (s16)xy + (s16)xy2;

                v.vx = x;
            }
            v.vy = (xy >> 16) + (xy2 >> 16);
            v.vz = zz = (s16)z + (s16)z2;
            RotMatrixZYX_gte(&v, &p->local);
        tail:
            s.vx = p->scale.vx;
            s.vy = p->scale.vy;
            s.vz = p->scale.vz;
            ScaleMatrix(&p->local, &s);
            p->local.t[0] = q->tx + p->pos.vx;
            p->local.t[1] = q->ty + p->pos.vy;
            p->local.t[2] = q->tz + p->pos.vz;
        } else if (p->move == NULL) {
            xy = *(s32 *)&q->rx;
            z = *(s32 *)&q->rz;
            xy2 = *(s32 *)&p->rot.vx;
            z2 = *(s32 *)&p->rot.vz;
            {
                s32 x = (s16)xy;

                v.vx = x;
            }
            v.vy = xy >> 16;
            v.vz = z;
            w.vx = xy2;
            w.vy = xy2 >> 16;
            w.vz = z2;
            RotMatrixZYX_gte(&v, &m);
            RotMatrixZYX_gte(&w, &n);
            MulMatrix0(&m, &n, &p->local);
            goto tail;
        } else {
            p->move(a, p, i);
        }
        p++;
        i++;
    } while (--c != 0);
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
void actorWorldMatrices(Actor *a) {
    MATRIX m;
    VECTOR s;
    Bone *p = a->bones;
    s32 c = a->nbones;
    Bone *q;
    s32 n;

    do {
        n = p->info->parent;
        if (n != -1) {
            q = &a->bones[n];
            if (q->todo != 0) {
                CompMatrix(&q->world, &p->local, &p->world);
                p->todo = p->children;
                q->todo--;
            } else if (p->todo != 0) {
                CompMatrix(&q->world, &p->local, &p->world);
            }
        } else {
            ACTOR_MATRIX(a, m, s, a->pos.vx, a->pos.vy, a->pos.vz);
            CompMatrix(&m, &p->local, &p->world);
        }
        p++;
    } while (--c != 0);
}

/* List a bone and all its parents; for the next three, which do only these. */
s16 *boneListParents(Actor *a, s16 bone, s16 *count) {
    s16 *list = memAlloc(a->nbones * sizeof(s16), 1, 4);
    Bone *p;
    s32 n;

    if (list == NULL) {
        return NULL;
    }
    p = &a->bones[bone];
    list[0] = bone;
    n = 1;
    while (p->info->parent != -1) {
        list[n] = p->info->parent;
        p = &a->bones[p->info->parent];
        n++;
    }
    *count = n;
    return list;
}

/* Turn and place at this time of the motion. */
void boneListPose(Actor *a, s16 n, s16 *list, s16 time) {
    u32 bits[8];
    s16 count[4] = {0, 1, 1, 2};
    s32 *s = a->motion;
    Bone *p = a->bones;
    s32 i, j, words, k, length;

    words = BITS_WORDS(a->nbones);
    for (i = 0; i < words; i++) {
        bits[i] = *s++;
    }
    k = 0;
    length = a->length;
    gPoseBone = (time & 0xFF) == 0 ? motionKeyBone : motionBetweenBone;
    j = n - 1;
    i = 0;
    while (j >= 0) {
        if (i == list[j]) {
            j--;
            gPoseBone(&p[i], (KeyVec **)s, bits, i, time, length, k);
        }
        k += count[bits[(i * 2) >> 5] & 3];
        bits[(i * 2) >> 5] >>= 2;
        i++;
    }
}

/* As actorBoneMatrices. */
void boneListMatrices(Actor *a, s16 n, s16 *list) {
    SVECTOR v;
    VECTOR s;
    BoneInfo *q;
    Bone *p;
    s32 x, zz;
    s32 xy, z, xy2, z2;
    s32 i;

    for (i = 0; i < n; i++) {
        p = &a->bones[list[i]];
        q = p->info;
        xy = *(s32 *)&q->rx;
        z = *(s32 *)&q->rz;
        xy2 = *(s32 *)&p->rot.vx;
        z2 = *(s32 *)&p->rot.vz;
        v.vx = x = (s16)xy + (s16)xy2;
        v.vy = (xy >> 16) + (xy2 >> 16);
        zz = (s16)z + (s16)z2;
        v.vz = zz;
        RotMatrixZYX_gte(&v, &p->local);
        s.vx = p->scale.vx;
        s.vy = p->scale.vy;
        s.vz = p->scale.vz;
        ScaleMatrix(&p->local, &s);
        p->local.t[0] = q->tx + p->pos.vx;
        p->local.t[1] = q->ty + p->pos.vy;
        p->local.t[2] = q->tz + p->pos.vz;
    }
}

/* As actorWorldMatrices, where it is after so many frames. */
void boneListWorldMatrices(Actor *a, s16 n, s16 *list, s16 frames) {
    MATRIX m;
    VECTOR s;
    s32 i;

    for (i = n - 1; i >= 0; i--) {
        Bone *p = &a->bones[list[i]];
        s32 parent = p->info->parent;

        if (parent != -1) {
            CompMatrix(&a->bones[parent].world, &p->local, &p->world);
        } else {
            ACTOR_MATRIX(a, m, s, a->pos.vx + a->speed.vx * frames, a->pos.vy + a->speed.vy * frames, a->pos.vz + a->speed.vz * frames);
            CompMatrix(&m, &p->local, &p->world);
        }
    }
}

/* A count and that many offsets: to pointers, ... */
void offsetsToPointers(s32 *p) {
    s32 base;
    s32 n;
    s32 v;

    base = (s32)p;
    n = p[0];
    p++;
    if (p[0] < 0) {
        return;
    }
    while (--n != -1) {
        v = *p;
        if (v != 0) {
            *p = v + base;
            p++;
        }
    }
}

/* ... and back. */
void pointersToOffsets(s32 *p) {
    s32 base = (s32)p;
    s32 n = p[0];
    s32 v;

    p = p + 1;
    if (*p >= 0) {
        return;
    }
    while (--n != -1) {
        v = *p;
        if (v) {
            *p = v - base;
            p++;
        }
    }
}

void meshesToPointers(s32 *p);
void meshesToOffsets(s32 *p);
void motionsToOffsets(s32 *p, s32 nbones);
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
void meshesToPointers(s32 *p) {
    s32 *h = p;
    s32 base = (s32)p;
    s32 n = *p++;
    s32 c, a, b;

    do {
        *p++ += base;
    } while (--n != 0);
    p += 2;
    n = *h;
    do {
        a = *p + base;                  /* ActorMesh */
        *p++ = a;
        b = *p + base;
        *p++ = b;
        *p++ += base;
        c = *p++;
        *p++ += b;
        p += c;                         /* corners with one bone */
        c = *p++;
        *p++ += b;
        p += c * 3;                     /* with two: 3 words each */
        c = *p++;
        do {
            p++;                        /* PrimList */
            *p++ += a;
        } while (--c != 0);
    } while (--n != 0);
}

/* ... and back. */
void meshesToOffsets(s32 *p) {
    s32 *h = p;
    s32 base = (s32)p;
    s32 n = *p++;
    s32 c, a, b;

    do {
        *p++ -= base;
    } while (--n != 0);
    p += 2;
    n = *h;
    do {
        a = p[0];
        b = p[1];
        *p++ = a - base;
        *p++ -= base;
        *p++ -= base;
        c = *p++;
        *p++ -= b;
        p += c;
        c = *p++;
        *p++ -= b;
        p += c * 3;
        c = *p++;
        do {
            p++;
            *p++ -= a;
        } while (--c != 0);
    } while (--n != 0);
}

/* The motions: to pointers, if they are not already, ... */
void motionsToPointers(void *motions, s32 nbones) {
    s32 *p = motions;
    s32 base = (s32)p;
    s32 count = *p;
    s32 bits;
    s32 *key;
    s32 n;

    p++;
    if (*p < 0) {
        return;
    }
    bits = BITS_WORDS(nbones) * 4;
    do {
        *p += base;
        key = (s32 *)*p;
        n = *key++;
        key = (s32 *)((u8 *)key + bits);
        do {
            *key += *p;
            key++;
        } while (--n != 0);
        p++;
        count--;
    } while (count != 0);
}

/* ... and back. */
void motionsToOffsets(s32 *p, s32 nbones) {
    s32 base;
    s32 n;
    s32 m;
    s32 bits;
    s32 *motion;
    s32 *key;

    base = (s32)p;
    n = *p;
    p++;
    bits = BITS_WORDS(nbones) * 4;
    do {
        motion = (s32 *)*p;
        *p = (s32)motion - base;
        key = motion;
        m = *key++;
        key = (s32 *)((u8 *)key + bits);
        do {
            *key++ -= (s32)motion;
        } while (--m != 0);
        p++;
    } while (--n != 0);
}

/* Set up a character; its bones are behind it. */
void actorSetup(ActorFile *file, Actor *a) {
    s32 i, n;
    Bone *b;
    BoneInfo *info;
    CVECTOR *c;
    u32 count;
    void *scripts;
    Bone *bones;

    a->model = file;
    a->motion = a->lastMotion = 0;
    a->motions = 0;
    a->unused10 = 0;
    a->nbones = actorFileCountBones(file);
    bones = (Bone *)(a + 1);
    a->motionSpeed = 0x100;
    a->loop = 1;
    a->unused14 = a->number = a->time = a->length = a->lastTime = a->lastLength = a->blendTime = a->blend = 0;
    a->unused28 = 0;
    a->scriptSpeed = 0x40;
    *(s32 *)&a->color = *(s32 *)&a->waterColor = 0x808080;
    a->tpage = a->clut = a->whiteClut = 0;
    a->headSlow = 0xE00;
    a->uvAdd = a->waterDepth = a->water = 0;
    a->flags = 0x200;
    a->pos = gNoPlace;
    a->speed = gNoPlace;
    a->rot = gNoTurn;
    a->scale.vx = a->scale.vy = a->scale.vz = 0x1000;
    a->bones = bones;
    b = bones;
    info = (BoneInfo *)(file->skeleton + 1);
    for (i = 0; i < a->nbones; i++) {
        b->todo = 0;
        b->children = boneCountChildren(file, i);
        b->local = gPlainMatrix;
        b->world = gPlainMatrix;
        b->rot = gNoTurn;
        b->pos = gNoPlace;
        b->scale.vx = b->scale.vy = b->scale.vz = 0x1000;
        b->info = info;
        b->move = NULL;
        info->flags.all = 0;
        b++;
        info++;
    }
    n = actorFileCountMeshes(file);
    c = file->places->colors;
    for (i = 0; i < n; i++) {
        a->colors[i] = *c++;
    }
    count = file->count;
    scripts = file->scripts;
    if (count >= 5 && scripts != file) {
        a->scripts = scripts;
    } else {
        a->scripts = 0;
    }
    a->takenBy = NULL;
    a->args = NULL;
    a->moreScripts = NULL;
    a->late = 0;
    a->depth = 0;
    for (i = 3; i >= 0; i--) {
        a->calls[i] = 0;
    }
    for (i = 15; i >= 0; i--) {
        a->vars[i] = 0;
    }
    a->moveTime = 0;
    a->signal = 1;
    a->trail[0] = a->trail[1] = -1;
    a->trailBlend = 0;
    *(s32 *)&a->trailColorA = *(s32 *)&a->trailColorB = 0x808080;
    a->trailFade = 0;
    for (i = 0; i < 8; i++) {
        a->trails[i].next = (TrailNode *)&a->trails[i];
        a->trails[i].prev = (TrailNode *)&a->trails[i];
        a->trails[i].draw = NULL;
    }
    a->eyes = 0;
    a->unused1BD = 1;
    a->unused1BE = 2;
    a->eyesDrawn = 0;
    for (i = 0; i < 2; i++) {
        a->held[i].file = NULL;
        a->held[i].model = NULL;
        *(VECTOR *)&a->held[i].x = gNoPlace;
        a->held[i].rot = gNoTurn;
        a->held[i].bone = 0;
    }
    a->blinkTime = 0;
    a->look.vx = 0;
    a->look.vy = 0;
    a->look.vz = -0x1000;
    a->headDir.vx = 0;
    a->headDir.vy = 0x1000;
    a->headDir.vz = 0;
    actorSetEffectSize(a);
    actorResetDraw(a);
    a->other = NULL;
}

/* Make a character from its file, in new memory, ... */
Actor *actorCreate(void *file, s32 top) {
    Actor *a = memAlloc(actorFileCountBones(file) * sizeof(Bone) + sizeof(Actor), top, 4);

    actorSetup(file, a);
    actorAddResources(a);
    return a;
}

/* ... in this memory; returns what is behind it. */
void *actorCreateAt(void *file, Actor *a, void *unused) {
    actorSetup(file, a);
    actorAddResources(a);
    return &a->bones[a->nbones];
}

/* Free a character. */
void actorFree(Actor *a) {
    particleTasksEnd(a);
    actorFreeResources(a);
    memFree(a);
}

/* The resources of its file, if it has some: make them known, ... */
void actorAddResources(Actor *a) {
    ActorFile *file = a->model;

    if (file->count >= 6) {
        Resource *r = file->file;

        if (r != NULL && !(r->flags & 0x3F)) {
            fileOpen(r);
            fileUseAll(file->file);
        }
    }
}

/* ... free them. */
void actorFreeResources(Actor *a) {
    ActorFile *file = a->model;

    if (file->count >= 6) {
        Resource *r = file->file;

        if (r != NULL) {
            if (r->flags & 0x3F) {
                fileClose(r);
            }
        }
    }
}

/* Give it a copy of itself that can have other values, for its shadow, ... */
void actorAddShadowCopy(Actor *a, s32 top) {
    s32 n = actorFileCountBones(a->model);
    Actor *s;
    s32 i;

    if (a->other == NULL) {
        memNameNext("OBJHEAD SHADOW");
        s = memAlloc(n * sizeof(Bone) + sizeof(Actor), top, 4);
        *s = *a;
        s->bones = (Bone *)(s + 1);
        for (i = 0; i < s->nbones; i++) {
            s->bones[i] = a->bones[i];
        }
        a->other = s;
    }
}

/* ... free that. */
void actorFreeShadowCopy(Actor *a) {
    if (a->other != NULL) {
        memFree(a->other);
        a->other = NULL;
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
void actorCountMotions(Actor *a, s32 *n) {
    *n = *a->model->motions;
}

/* The primitives of a mesh: a count, then PrimLists of ActorFT3 and ActorFT4. */
void actorMeshPrims(Actor *a, s32 mesh, void *prims) {
    s32 *p = (s32 *)a->model->meshes[mesh + 1];

    p = &p[p[3] + 5];
    *(s32 **)prims = (s32 *)((u8 *)p + (*p * 12 + 8));
}

/* ... corners, ... */
void actorFileCountVerts(ActorFile *file, s32 *n) {
    s32 *list;
    s32 *p;
    u8 *q;
    s32 count;
    s32 c;

    *n = 0;
    list = file->meshes;
    count = *list++;
    do {
        p = (s32 *)*list++;
        c = p[3];
        q = (u8 *)(p + 5);
        while (--c != -1) {
            *n += *(u16 *)q;
            q += 4;
        }
        c = *(s32 *)q;
        q += 8;
        while (--c != -1) {
            *n += *(s32 *)q;
            q += 12;
        }
        count--;
    } while (count != 0);
}

/* How many corners an actor has. */
void actorCountVerts(Actor *a, s32 *n) {
    actorFileCountVerts(a->model, n);
}

/* ... faces. */
void actorCountFaces(Actor *a, s32 *faces) {
    s32 *p;
    s32 i, n, c;

    *faces = 0;
    n = *a->model->meshes;
    i = 0;
    do {
        actorMeshPrims(a, i, &p);
        c = *p++;
        do {
            *faces += ((u16 *)p++)[1];
            p++;
        } while (--c != 0);
        i++;
    } while (--n != 0);
}

/* The four s16 behind the list of the meshes. */
void actorGetModelSize(Actor *a, s16 *size) {
    s32 *p = a->model->meshes;

    p += *p;
    *(SVECTOR *)size = *(SVECTOR *)(p + 1);
}

/* Where its texture is, ... */
void actorGetTexturePos(Actor *a, s16 *x, s16 *y) {
    s32 page = a->tpage & 0x1F;

    *x = (page & 0xF) << 6;
    *y = (page >> 4) << 8;
}

/* ... its colors. */
void actorGetClutPos(Actor *a, s16 *x, s16 *y) {
    u16 clut = a->clut;

    *x = (clut & 0x3F) * 16;
    *y = (u32)(clut & 0x7FFF) >> 6;
}

/* How many lines of 256 colors it has: 2 if one of its faces uses the second. */
void actorCountCluts(Actor *a, s32 *n) {
    s32 *p;
    s32 all = 0;
    s32 *list = a->model->meshes;
    s32 count = *list++;

    do {
        s32 *q = (s32 *)*list++;
        s32 c;

        q = (s32 *)((u8 *)q + (q[3] * 4 + 0x14));
        p = (s32 *)((u8 *)q + (*q * 12 + 8));
        c = *p++;
        do {
            s32 id = *p++;
            s32 *prim = (s32 *)*p++;
            s32 m = id >> 16;

            switch (id & 0xFFFF) {
            case 0x24:
                for (; m != 0; m--) {
                    all |= ((ActorFT3 *)prim)->secondColors;
                    prim += sizeof(ActorFT3) / 4;
                }
                break;
            case 0x2C:
                for (; m != 0; m--) {
                    all |= ((ActorFT4 *)prim)->secondColors;
                    prim += sizeof(ActorFT4) / 4;
                }
                break;
            }
        } while (--c != 0);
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
void whiteClutTask(ClutTask *t) {
    if (t->loaded == 0) {
        t->loaded = 1;
        whitenColors(t->colors, t->r.h << 8);
        LoadImage(&t->r, t->colors);
        return;
    }
    memFree(t->colors);
    actorTaskEnd(t);
}

/* Put a white copy of its colors at x, y, for when it flashes; now, or (later) with a task without waiting. */
void actorMakeWhiteClut(Actor *a, s32 later, s32 x, s32 y) {
    RECT r;
    s32 n;
    u16 *colors;

    actorCountCluts(a, &n);
    actorGetClutPos(a, &r.x, &r.y);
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
        ClutTask *t = actorTaskStart(a, whiteClutTask);

        t->loaded = 0;
        t->actor = a;
        t->colors = colors;
        t->r.x = x;
        t->r.y = y;
        t->r.w = 0x100;
        t->r.h = n;
    }
    a->whiteClut = (y << 6) | ((x >> 4) & 0x3F);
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
void actorFileMoveUvDown(void *file, s32 u, u16 v) {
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
void actorFileMoveUvUp(void *file, s32 u, u16 v) {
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
void actorMoveUvDown(Actor *a) {
    u16 add = a->uvAdd;

    actorFileMoveUvDown(a->model, add & 0xFF, add >> 8);
}

/* ... or higher. */
void actorMoveUvUp(Actor *a) {
    u16 add = a->uvAdd;

    actorFileMoveUvUp(a->model, add & 0xFF, add >> 8);
}

/* What draws it, ... */
void actorSetDraw(Actor *a, void *draw) {
    a->draw = draw;
}

/* ... as usual. */
void actorResetDraw(Actor *a) {
    a->draw = actorDrawNormal;
}

/* Set flags (ACTOR_...), ... */
void actorSetFlags(Actor *a, s32 flags) {
    a->flags |= flags;
}

/* ... clear them. */
void actorClearFlags(Actor *a, s32 flags) {
    a->flags &= ~flags;
}

/* Its color, ... */
void actorSetColor(Actor *a, s32 color) {
    *(s32 *)&a->color = color;
}

/* ... under water. */
void actorSetWaterColor(Actor *a, s32 color) {
    *(s32 *)&a->waterColor = color;
}

/* The way to blend. */
void actorSetBlend(Actor *a, s32 blend) {
    a->tpage = (a->tpage & 0xFF9F) | ((blend & 3) << 5);
}

/* Where its texture is (how: 1: 256 colors); what is not at the edge of a texture page goes to uvAdd. */
void actorSetTexture(Actor *a, s32 how, s32 blend, u32 x, s32 y) {
    a->tpage = ((how & 3) << 7) | ((blend & 3) << 5) | ((s16)(y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2); /* getTPage */
    a->uvAdd = (y & 0xFF) << 8;
}

/* Where its colors are, ... */
void actorSetClut(Actor *a, u32 x, s32 y) {
    a->clut = getClut(x, y);
}

/* ... the white ones. */
void actorSetWhiteClut(Actor *a, u32 x, s32 y) {
    a->whiteClut = getClut(x, y);
}

/* How far its texture is moved. */
void actorSetUvAdd(Actor *a, s16 add) {
    a->uvAdd = add;
}

/* Set the place, ... */
void actorSetPos(Actor *a, VECTOR *pos) {
    a->pos.vx = pos->vx;
    a->pos.vy = pos->vy;
    a->pos.vz = pos->vz;
}

/* ... the turn, ... */
void actorSetRot(Actor *a, SVECTOR *rot) {
    *(s32 *)&a->rot.vx = *(s32 *)&rot->vx;
    *(s32 *)&a->rot.vz = *(s32 *)&rot->vz;
}

/* ... the size, ... */
void actorSetScale(Actor *a, SVECTOR *scale) {
    *(s32 *)&a->scale.vx = *(s32 *)&scale->vx;
    *(s32 *)&a->scale.vz = *(s32 *)&scale->vz;
}

/* Flags of a mesh: set, ... */
void actorSetMeshFlags(Actor *a, s32 mesh, s32 flags) {
    a->colors[mesh].cd |= flags;
}

/* ... clear. */
void actorClearMeshFlags(Actor *a, s32 mesh, s32 flags) {
    a->colors[mesh].cd &= ~flags;
}

/* It stands in water: how deep, where the surface is. */
void actorSetWater(Actor *a, s32 depth, s32 y) {
    *(s32 *)&a->waterDepth = (y << 16) | depth;
}
