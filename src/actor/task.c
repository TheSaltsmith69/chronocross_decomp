#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* The tasks of characters, and drawing them faded, mirrored or lit. */

extern s32 gUnused32C4; /* only cleared */
extern s32 gKeepScripts;                  /* see game/resource.c */
void actorTaskInit(void);               /* no tasks */
void actorTaskRunAll(void);             /* run them */

/* Begin: no tasks, the light from above. */
void initActors(void) {
    s32 i;
    s8 *entry;

    actorTaskInit();
    i = 3;
    entry = gLightTasks + i;
    gAttackResources = NULL;
    gAttackScripts = 0;
    gAttackHand = 1;
    gAttackBefore = -1;
    gUnused32C4 = 0;
    gCameraStartedLast = 0;
    gGenStartedLast = 0;
    gBackColorKept.r = gBackColorKept.g = gBackColorKept.b = gBackColorKept.cd = 0;
    gShadowLight.vx = gShadowLight.vz = 0;
    gShadowLight.vy = -0xC00;
    gShadowDark = 0xFF;
    gMostVerts = 0x200;
    gKeepScripts = 0;
    gParentMatrix = NULL;
    gLightDirection.vx = 0;
    gLightDirection.vy = 0x1000;
    gLightDirection.vz = 0;
    for (; i >= 0; i--) {
        *entry-- = 0;
    }
    if (gProgramKind == 1) {
        loadWhiteCluts(0, 0xF3);
    }
}

/* Each frame: the tasks, then the scripts of all characters. */
void updateActors(void) {
    DR_STP *stp;
    s32 i;
    BattleChar *who;

    gEyePlace = gCameraPos;
    stp = (DR_STP *)gPacket;
    if ((u8 *)(stp + 1) < gPacketEnd) {
        gPacket = (u8 *)(stp + 1);
        setlen(stp, 2);
        stp->code[0] = 0xE6000000;
        stp->code[1] = 0;
        addPrim(gOt, stp);
    }
    if (gProgramKind == 1) {
        updateBlinks();
    }
    actorTaskRunAll();
    i = 0;
    while ((who = lookupChar(i)) != NULL) {
        Actor *actor = who->actor;

        if (actor != NULL) {
            /* half between two key frames, and the game is slow: go on only to the next key frame */
            if (*(u8 *)&actor->time == 0x80 && gFrames == 4) {
                actorSetMotionSpeed(actor, actor->scriptSpeed * 2);
            } else {
                actorSetMotionSpeed(actor, gFrames * actor->scriptSpeed);
            }
            scriptRun(actor);
        }
        i++;
    }
    i = 0;
    while ((who = lookupChar(i)) != NULL) {
        Actor *actor = who->actor;

        if (actor != NULL) {
            trailsDraw(actor);
        }
        i++;
    }
    if (gProgramKind == 1) {
        i = 0;
        while ((who = lookupChar(i)) != NULL) {
            s32 blinks = (who->flags >> 12) & 1;
            Actor *actor = who->actor;

            if (blinks && actor != NULL) {
                actorBlink(actor);
            }
            i++;
        }
    }
}

/* Tasks: 128 places of 0x40 bytes, each in one of two lists: those that run and those that are free. */
typedef struct {
    ACTOR_TASK;
    u8 data[0x30];
} TaskPlace;
typedef struct {
    ActorTask *next, *prev;             /* the list itself when it is empty */
    void *func;                         /* 0 */
    s32 unusedC;
} TaskList;

extern TaskPlace gActorTaskPlaces[128];
extern TaskList gActorTasks;             /* those that run */
extern TaskList gActorTasksFree;             /* free */
extern s32 gActorTasksRun;                  /* how many ran in this frame */
extern s32 gUnusedLitFace;                  /* number of the face; nothing reads it */

/* Put a node into a list behind another, ... */
void listInsert(void *after, void *node) {
    ActorTask *task = after;
    ActorTask *t = node;
    ActorTask *next = task->next;

    t->next = next;
    task->next = t;
    t->prev = next->prev;
    next->prev = t;
}

/* ... take it out. */
void listRemove(void *node) {
    ActorTask *task = node;
    ActorTask *prev = task->prev;
    ActorTask *next = task->next;

    prev->next = next;
    next->prev = prev;
    task->prev = NULL;
    task->next = NULL;
    task->func = NULL;
}

/* No tasks. */
void actorTaskInit(void) {
    TaskPlace *t = gActorTaskPlaces;
    s32 i = 127;

    gActorTasks.next = (ActorTask *)&gActorTasks;
    gActorTasks.prev = (ActorTask *)&gActorTasks;
    gActorTasks.func = NULL;
    gActorTasksFree.next = (ActorTask *)&gActorTasksFree;
    gActorTasksFree.prev = (ActorTask *)&gActorTasksFree;
    gActorTasksFree.func = NULL;
    do {
        listInsert(gActorTasksFree.prev, t++);
    } while (--i != -1);
}

/* Start one. The actor is only for the caller, it is not used. For the developers it was Kz_porcCreate (proc?). */
void *actorTaskStart(Actor *actor, void *func) {
    ActorTask *t = gActorTasksFree.next;

    if (t == (ActorTask *)&gActorTasksFree) {
        /* "There is no free memory." */
        errorPrint("Kz_porcCreate()\n  \x8B\xF3\x82\xA2\x82\xC4\x82\xE9\x83\x81\x83\x82\x83\x8A\x82\xAA\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");
        return NULL;
    }
    listRemove(t);
    listInsert(gActorTasks.prev, t);
    t->func = func;
    return t;
}

/* End it. */
void actorTaskEnd(void *task) {
    listRemove(task);
    listInsert(gActorTasksFree.prev, task);
    ((ActorTask *)task)->func = NULL;
}

/* End all. */
void actorTaskEndAll(void) {
    ActorTask *task = gActorTasks.next;

    while (task != (ActorTask *)&gActorTasks) {
        ActorTask *next = task->next;

        if (task->func != NULL) {
            actorTaskEnd(task);
        }
        task = next;
    }
}

/* The first task with this function. */
void *actorTaskFind(void *func) {
    ActorTask *t = gActorTasks.next;

    while (t != (ActorTask *)&gActorTasks) {
        void *taskFunc = t->func;
        ActorTask *next = t->next;

        if (taskFunc == func) {
            return t;
        }
        t = next;
    }
    return NULL;
}

/* The next one behind prev, 0: the first. */
void *actorTaskNext(void *prev, void *func) {
    ActorTask *t;

    if (prev == NULL) {
        t = (ActorTask *)&gActorTasks;
    } else {
        t = prev;
    }
    t = t->next;
    while (t != (ActorTask *)&gActorTasks) {
        void *taskFunc = t->func;
        ActorTask *next = t->next;

        if (taskFunc == func) {
            return t;
        }
        t = next;
    }
    return NULL;
}

/* Run them all. */
void actorTaskRunAll(void) {
    ActorTask *task = gActorTasks.next;

    gActorTasksRun = 0;
    while (task != (ActorTask *)&gActorTasks) {
        void (*func)(ActorTask *);
        ActorTask *next;

        gActorTasksRun++;
        func = task->func;
        next = task->next;
        if (func != NULL) {
            func(task);
        }
        task = next;
    }
}

#define LIGHTING 0x160                  /* Actor.flags, 0x60 of a mesh: main.c draws it, see actorSkin */
#define MESH_HIDDEN 1
#define MESH_FARTHEST 0x10              /* its faces are sorted by the farthest corner, not by the average */
#define MESH_LIGHTING 0x60

void actorDrawMeshes(Actor *, u32 *ot);
void actorDrawMeshesMirrored(Actor *, u32 *ot);
void actorDrawMeshesFading(Actor *, u32 *ot);

/* Draw a character. */
void actorDrawNormal(Actor *actor, u32 *ot) {
    VECTOR v;
    SVECTOR rot;
    s32 i, n;
    u8 codes;

    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    if (!(actor->flags & ACTOR_HIDDEN)) {
        if (actor->flags & LIGHTING) {
            actorGetPointPos(actor, 9, &v);
            rot.vx = v.vx;
            rot.vy = v.vy;
            rot.vz = v.vz;
            lightsApply(&rot, 0);
        }
        if (actor->flags & LIGHTING) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(actor->model);
            for (i = 0, codes = 0; i < n; i++) {
                codes |= actor->colors[i].cd;
            }
            if (codes & MESH_LIGHTING) {
                actorSkin(actor, gVertsOut, gDepthsOut);
            } else {
                actorTransformVerts(actor, &gVertsOut);
            }
        }
        actorGetBox(actor, &actor->min, &actor->max);
        gte_SetRotMatrix(gActorCamera);
        gte_SetTransMatrix(gActorCamera);
        actorDrawMeshes(actor, ot);
        if (actor->flags & ACTOR_SHADOW) {
            shadowDraw(actor, ot);
        }
    }
}

/* Color and texture page for a mesh. The way to blend is that of the page, or what the mesh has in bits 2 and 3. */
#define MESH_COLOR(a, c) \
    gModelColor.r = a->color.r * c.r / 128; \
    gModelColor.g = a->color.g * c.g / 128; \
    gModelColor.b = a->color.b * c.b / 128;
#define MESH_PAGE(a, c) \
    gModelColor.cd = (c.cd | a->flags) & ACTOR_TRANSLUCENT; \
    if (a->flags & ACTOR_TRANSLUCENT) { \
        gModelTPage = a->tpage; \
    } else { \
        gModelTPage = (a->tpage & 0xFF9F) | ((c.cd & 0xC) << 3); \
    }

void actorDrawMeshFT3(Actor *, void *data, s32 count, u32 *ot);    /* POLY_FT3, ... */
void actorDrawMeshFT3Far(Actor *, void *data, s32 count, u32 *ot);    /* ... MESH_FARTHEST */
void actorDrawMeshFT4(Actor *, void *data, s32 count, u32 *ot);    /* POLY_FT4, ... */
void actorDrawMeshFT4Far(Actor *, void *data, s32 count, u32 *ot);

/* Draw the meshes of an actor, all that are not hidden, with light if they have any. */
void actorDrawMeshes(Actor *actor, u32 *ot) {
    CVECTOR color;
    s32 *list;
    s32 i, n, type, count;
    void *data;

    for (i = *actor->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(actor, i, &list);
        n = *list++;
        color = actor->colors[i];
        MESH_COLOR(actor, color)
        MESH_PAGE(actor, color)
        if (!(color.cd & MESH_HIDDEN)) {
            do {
                type = *list++;
                data = (void *)*list++;
                count = type >> 16;
                type &= 0xFFFF;
                gModelColor.cd = (color.cd | actor->flags) & ACTOR_TRANSLUCENT;
                switch (type) {
                case 0x24:
                    if ((actor->flags & LIGHTING) || (color.cd & MESH_LIGHTING)) {
                        gModelColor.cd = color.cd;
                        actorDrawFT3(actor, data, count, ot);
                    } else if (gPacket + count * sizeof(POLY_FT3) < gPacketEnd) {
                        if (color.cd & MESH_FARTHEST) {
                            actorDrawMeshFT3Far(actor, data, count, ot);
                        } else {
                            actorDrawMeshFT3(actor, data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if ((actor->flags & LIGHTING) || (color.cd & MESH_LIGHTING)) {
                        gModelColor.cd = color.cd;
                        actorDrawFT4(actor, data, count, ot);
                    } else if (gPacket + count * sizeof(POLY_FT4) < gPacketEnd) {
                        if (color.cd & MESH_FARTHEST) {
                            actorDrawMeshFT4Far(actor, data, count, ot);
                        } else {
                            actorDrawMeshFT4(actor, data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawMeshFT3);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawMeshFT3Far);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawMeshFT4);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawMeshFT4Far);

/* The corners on the screen, the box, then all meshes. */
#define DRAW_ACTOR(a, ot, meshes) \
    if (!(a->flags & ACTOR_HIDDEN)) { \
        gVertsOut = gVertsDrawn = gVertBuffer; \
        actorTransformVerts(a, &gVertsOut); \
        actorGetBox(a, &a->min, &a->max); \
        gte_SetRotMatrix(gActorCamera); \
        gte_SetTransMatrix(gActorCamera); \
        meshes(a, ot); \
        if (a->flags & ACTOR_SHADOW) { \
            shadowDraw(a, ot); \
        } \
    }

/* Actor.draw for a mirrored character: that turns its faces round, so only those that show their back are drawn. */
void actorDrawMirrored(Actor *actor, u32 *ot) {
    DRAW_ACTOR(actor, ot, actorDrawMeshesMirrored)
}

void actorDrawMirroredFT3(Actor *, void *data, s32 count, u32 *ot);
void actorDrawMirroredFT3Far(Actor *, void *data, s32 count, u32 *ot);
void actorDrawMirroredFT4(Actor *, void *data, s32 count, u32 *ot);
void actorDrawMirroredFT4Far(Actor *, void *data, s32 count, u32 *ot);

/* The same for a mirrored one. */
void actorDrawMeshesMirrored(Actor *actor, u32 *ot) {
    CVECTOR color;
    s32 *list;
    s32 i, n;

    for (i = *actor->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(actor, i, &list);
        n = *list++;
        color = actor->colors[i];
        MESH_COLOR(actor, color)
        MESH_PAGE(actor, color)
        if (!(color.cd & MESH_HIDDEN)) {
            do {
                s32 type = *list++;
                void *data = (void *)*list++;
                s32 count = type >> 16;

                switch (type & 0xFFFF) {
                case 0x24:
                    if (gPacket + count * sizeof(POLY_FT3) < gPacketEnd) {
                        if (color.cd & MESH_FARTHEST) {
                            actorDrawMirroredFT3Far(actor, data, count, ot);
                        } else {
                            actorDrawMirroredFT3(actor, data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if (gPacket + count * sizeof(POLY_FT4) < gPacketEnd) {
                        if (color.cd & MESH_FARTHEST) {
                            actorDrawMirroredFT4Far(actor, data, count, ot);
                        } else {
                            actorDrawMirroredFT4(actor, data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawMirroredFT3);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawMirroredFT3Far);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawMirroredFT4);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawMirroredFT4Far);

/* Actor.draw while a character fades: every face twice, with the colors of clut added to the background and those of whiteClut
 * subtracted from it. */
void actorDrawFading(Actor *actor, u32 *ot) {
    DRAW_ACTOR(actor, ot, actorDrawMeshesFading)
}

void actorDrawFadingFT3(Actor *, void *data, s32 count, u32 *ot);
void actorDrawFadingFT3Far(Actor *, void *data, s32 count, u32 *ot);
void actorDrawFadingFT4(Actor *, void *data, s32 count, u32 *ot);
void actorDrawFadingFT4Far(Actor *, void *data, s32 count, u32 *ot);

/* The same for a fading one: each polygon twice. */
void actorDrawMeshesFading(Actor *actor, u32 *ot) {
    CVECTOR color;
    s32 *list;
    s32 i, n;

    for (i = *actor->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(actor, i, &list);
        n = *list++;
        color = actor->colors[i];
        MESH_COLOR(actor, color)
        gModelColor.cd = ACTOR_TRANSLUCENT;
        gModelTPage = actor->tpage & 0xFF9F;
        if (!(color.cd & MESH_HIDDEN)) {
            do {
                s32 type = *list++;
                void *data = (void *)*list++;
                s32 count = type >> 16;

                switch (type & 0xFFFF) {
                case 0x24:
                    if (gPacket + count * (sizeof(POLY_FT3) * 2) < gPacketEnd) {
                        if (color.cd & MESH_FARTHEST) {
                            actorDrawFadingFT3Far(actor, data, count, ot);
                        } else {
                            actorDrawFadingFT3(actor, data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if (gPacket + count * (sizeof(POLY_FT4) * 2) < gPacketEnd) {
                        if (color.cd & MESH_FARTHEST) {
                            actorDrawFadingFT4Far(actor, data, count, ot);
                        } else {
                            actorDrawFadingFT4(actor, data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawFadingFT3);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawFadingFT3Far);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawFadingFT4);

INCLUDE_ASM("asm/nonmatchings/actor/task", actorDrawFadingFT4Far);

void drawLitF3(Model *, PrimList *, u32 *ot);
void drawLitFT3(Model *, PrimList *, u32 *ot);
void drawLitGT3(Model *, PrimList *, u32 *ot);
void drawLitF4(Model *, PrimList *, u32 *ot);
void drawLitFT4(Model *, PrimList *, u32 *ot);
void drawLitGT4(Model *, PrimList *, u32 *ot);
/* Draw a model with lights that the GTE computes for each corner (its light and color matrices are set
 * before), for the weapons of ACTOR_COLOR_LIGHTS. */
void modelDrawLit(Model *model, u32 *ot) {
    PrimList *prims;
    s32 n;
    u32 k;

    gUnusedLitFace = 0;
    if (model->flags & MODEL_HIDDEN) {
        return;
    }
    prims = (PrimList *)model->prims;
    n = *(s32 *)prims;
    prims = (PrimList *)((s32 *)prims + 1);
    while (--n != -1) {
        k = *(u32 *)prims >> 16;
        switch (*(u32 *)prims & 0x3C) {
        case 0x20:
            if (gPacket + k * sizeof(POLY_F3) < gPacketEnd) {
                drawLitF3(model, prims, ot);
            }
            break;
        case 0x28:
            if (gPacket + k * sizeof(POLY_F4) < gPacketEnd) {
                drawLitF4(model, prims, ot);
            }
            break;
        case 0x24:
            if (gPacket + k * sizeof(POLY_FT3) < gPacketEnd) {
                drawLitFT3(model, prims, ot);
            }
            break;
        case 0x2C:
            if (gPacket + k * sizeof(POLY_FT4) < gPacketEnd) {
                drawLitFT4(model, prims, ot);
            }
            break;
        case 0x34:
            if (gPacket + k * sizeof(POLY_GT3) < gPacketEnd) {
                drawLitGT3(model, prims, ot);
            }
            break;
        case 0x3C:
            if (gPacket + k * sizeof(POLY_GT4) < gPacketEnd) {
                drawLitGT4(model, prims, ot);
            }
            break;
        }
        prims++;
    }
}

/* Each function draws all faces of one type. The GTE wants the normals the other way round. */
#define NEGATE(n, normal) \
    n.vx = -(normal).vx; \
    n.vy = -(normal).vy; \
    n.vz = -(normal).vz;
#define NEW_PACKET(p, type) \
    p = (type *)gPacket; \
    gPacket = (u8 *)(p + 1);
#define ADD_PACKET(ot, p, length) \
    gte_stotz(&otz); \
    otz >>= gDepthShift; \
    gte_AddPrim(&ot[otz], p, length);
#define LIGHT_CORNER(n, color, out) \
    gte_ldv0(&n); \
    gte_ldrgb(&color); \
    gte_nccs(); \
    gte_strgb(&out);

/* A triangle: its corners, not when it shows its back. */
#define TRIANGLE(corner01, corner2) \
    index1 = *(u32 *)&corner01 >> 16; \
    index0 = *(u32 *)&corner01 & 0xFFFF; \
    index2 = corner2; \
    gte_ldv3(&verts[index0], &verts[index1], &verts[index2]); \
    gte_rtpt(); \
    gte_stflg(&flag); \
    gte_nclip(); \
    gte_stopz(&opz); \
    if (opz <= 0) continue; \
    if (flag < 0) continue; \
    NEGATE(normal0, normals[index0]) \
    NEGATE(normal1, normals[index1]) \
    NEGATE(normal2, normals[index2])

/* A quadrangle: not when both halves show their back. */
#define QUADRANGLE() \
    index1 = *(u32 *)&face->i[0] >> 16; \
    index1 = *(u32 *)&face->i[0] >> 16; /* FAKE: twice, only decides the registers */ \
    index0 = *(u32 *)&face->i[0] & 0xFFFF; \
    index3 = *(u32 *)&face->i[2] >> 16; \
    index2 = *(u32 *)&face->i[2] & 0xFFFF; \
    gte_ldv3(&verts[index0], &verts[index1], &verts[index2]); \
    gte_rtpt(); \
    gte_stflg(&flag); \
    gte_nclip(); \
    gte_stopz(&opz); \
    if (flag & 0x80000000) continue; \
    gte_stsxy0(&xy0); \
    gte_ldv0(&verts[index3]); \
    gte_rtps(); \
    gte_stflg(&flag); \
    if (flag & 0x80000000) continue; \
    gte_nclip(); \
    gte_stopz(&opz2); \
    if (opz <= 0 && opz2 >= 0) continue; \
    NEGATE(normal0, normals[index0]) \
    NEGATE(normal1, normals[index1]) \
    NEGATE(normal2, normals[index2]) \
    NEGATE(normal3, normals[index3])

/* Draw plain triangles with light on each corner. */
void drawLitF3(Model *model, PrimList *list, u32 *ot) {
    SVECTOR normal0, normal1, normal2;
    s32 flag, opz, otz;
    s32 n = list->count;
    ModelF3 *face = list->data;
    SVECTOR *verts = model->verts;
    SVECTOR *normals = model->normals;
    s32 index0, index1, index2;
    POLY_G3 *poly;

    for (n = n - 1; n != -1; face++, gUnusedLitFace++, n--) {
        TRIANGLE(face->i[0], face->i[2])
        NEW_PACKET(poly, POLY_G3)
        gte_ldv3(&normal0, &normal1, &normal2);
        gte_ldrgb(&face->c);
        gte_ncct();
        gte_strgb3(&poly->r0, &poly->r1, &poly->r2);
        poly->code = face->c.cd | 0x30;
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        ADD_PACKET(ot, poly, 0x600)
    }
}

/* Draw textured triangles with light on each corner. */
void drawLitFT3(Model *model, PrimList *list, u32 *ot) {
    SVECTOR normal0, normal1, normal2;
    s32 flag, opz, otz;
    s32 n = list->count;
    ModelFT3 *face = list->data;
    SVECTOR *verts = model->verts;
    SVECTOR *normals = model->normals;
    s32 index0, index1, index2;
    POLY_GT3 *poly;

    for (n = n - 1; n != -1; face++, gUnusedLitFace++, n--) {
        TRIANGLE(face->i0, face->i2)
        NEW_PACKET(poly, POLY_GT3)
        gte_ldv3(&normal0, &normal1, &normal2);
        gte_ldrgb(&face->c);
        gte_ncct();
        gte_strgb3(&poly->r0, &poly->r1, &poly->r2);
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        poly->code = face->c.cd | 0x34;
        *(u32 *)&poly->u0 = *(u32 *)face->uv0;
        *(u32 *)&poly->u1 = *(u32 *)face->uv1;
        *(u16 *)&poly->u2 = *(u16 *)face->uv2;
        ADD_PACKET(ot, poly, 0x900)
    }
}

/* Draw shaded textured triangles with light on each corner. */
void drawLitGT3(Model *model, PrimList *list, u32 *ot) {
    SVECTOR normal0, normal1, normal2;
    s32 flag, opz, otz;
    s32 n = list->count;
    ModelGT3 *face = list->data;
    SVECTOR *verts = model->verts;
    SVECTOR *normals = model->normals;
    s32 index0, index1, index2;
    POLY_GT3 *poly;

    for (n = n - 1; n != -1; face++, gUnusedLitFace++, n--) {
        TRIANGLE(face->i0, face->i2)
        NEW_PACKET(poly, POLY_GT3)
        LIGHT_CORNER(normal0, face->c[0], poly->r0)
        LIGHT_CORNER(normal1, face->c[1], poly->r1)
        LIGHT_CORNER(normal2, face->c[2], poly->r2)
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        *(u32 *)&poly->u0 = *(u32 *)face->uv0;
        *(u32 *)&poly->u1 = *(u32 *)face->uv1;
        *(u16 *)&poly->u2 = *(u16 *)face->uv2;
        ADD_PACKET(ot, poly, 0x900)
    }
}

/* Draw plain quads with light on each corner. */
void drawLitF4(Model *model, PrimList *list, u32 *ot) {
    SVECTOR normal0, normal1, normal2, normal3;
    u32 flag;
    s32 opz, xy0, opz2, otz;
    s32 n = list->count;
    ModelF4 *face = list->data;
    SVECTOR *verts = model->verts;
    SVECTOR *normals = model->normals;
    s32 index0, index1, index2, index3;
    POLY_G4 *poly;

    for (n = n - 1; n != -1; face++, gUnusedLitFace++, n--) {
        QUADRANGLE()
        NEW_PACKET(poly, POLY_G4)
        gte_ldv3(&normal1, &normal2, &normal3);
        gte_ldrgb(&face->c);
        gte_ncct();
        gte_strgb3(&poly->r1, &poly->r2, &poly->r3);
        LIGHT_CORNER(normal0, face->c, poly->r0)
        poly->code = face->c.cd | 0x38;
        gte_stsxy3(&poly->x1, &poly->x2, &poly->x3);
        *(s32 *)&poly->x0 = xy0;
        gte_avsz4();
        ADD_PACKET(ot, poly, 0x800)
    }
}

/* Draw textured quads with light on each corner. */
void drawLitFT4(Model *model, PrimList *list, u32 *ot) {
    SVECTOR normal0, normal1, normal2, normal3;
    u32 flag;
    s32 opz, xy0, opz2, otz;
    s32 n = list->count;
    ModelFT4 *face = list->data;
    SVECTOR *verts = model->verts;
    SVECTOR *normals = model->normals;
    s32 index0, index1, index2, index3;
    POLY_GT4 *poly;

    for (n = n - 1; n != -1; face++, gUnusedLitFace++, n--) {
        QUADRANGLE()
        NEW_PACKET(poly, POLY_GT4)
        gte_ldv3(&normal1, &normal2, &normal3);
        gte_ldrgb(&face->c);
        gte_ncct();
        gte_strgb3(&poly->r1, &poly->r2, &poly->r3);
        LIGHT_CORNER(normal0, face->c, poly->r0)
        gte_stsxy3(&poly->x1, &poly->x2, &poly->x3);
        gte_avsz4();
        poly->code = face->c.cd | 0x3C;
        *(s32 *)&poly->x0 = xy0;
        *(u32 *)&poly->u0 = *(u32 *)face->uv0;
        *(u32 *)&poly->u1 = *(u32 *)face->uv1;
        *(u16 *)&poly->u2 = *(u16 *)face->uv2;
        *(u16 *)&poly->u3 = *(u16 *)face->uv3;
        ADD_PACKET(ot, poly, 0xC00)
    }
}

/* Draw shaded textured quads with light on each corner. */
void drawLitGT4(Model *model, PrimList *list, u32 *ot) {
    SVECTOR normal0, normal1, normal2, normal3;
    u32 flag;
    s32 opz, xy0, opz2, otz;
    s32 n = list->count;
    ModelGT4 *face = list->data;
    SVECTOR *verts = model->verts;
    SVECTOR *normals = model->normals;
    s32 index0, index1, index2, index3;
    POLY_GT4 *poly;

    for (n = n - 1; n != -1; face++, gUnusedLitFace++, n--) {
        QUADRANGLE()
        NEW_PACKET(poly, POLY_GT4)
        LIGHT_CORNER(normal0, face->c[0], poly->r0)
        LIGHT_CORNER(normal1, face->c[1], poly->r1)
        LIGHT_CORNER(normal2, face->c[2], poly->r2)
        LIGHT_CORNER(normal3, face->c[3], poly->r3)
        gte_stsxy3(&poly->x1, &poly->x2, &poly->x3);
        gte_avsz4();
        *(s32 *)&poly->x0 = xy0;
        *(u32 *)&poly->u0 = *(u32 *)face->uv0;
        *(u32 *)&poly->u1 = *(u32 *)face->uv1;
        *(u16 *)&poly->u2 = *(u16 *)face->uv2;
        *(u16 *)&poly->u3 = *(u16 *)face->uv3;
        ADD_PACKET(ot, poly, 0xC00)
    }
}
