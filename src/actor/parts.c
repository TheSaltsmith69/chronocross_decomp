#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* Characters: eyes, weapons, colored light, highlights. */

/* Does nothing. */
void actorEmpty1(void) {
}

/* Memory for the corners of the character that is drawn: their places on the screen, then their depths. n: of the biggest one. */
void allocVertexBuffer(s32 n, s32 top) {
    memNameNext("VERTEX BUF");
    gVertsOut = gVertBuffer = memAlloc(n * sizeof(SVECTOR) + n * 4, top, 4);
    gVertsDrawn = gVertBuffer;
    gDepthsDrawn = gDepthsOut = gDepthBuffer = (SVECTOR *)((u8 *)gVertBuffer + n * 8);
}

/* Free it. */
void freeVertexBuffer(void) {
    if (gVertBuffer != NULL) {
        memFree(gVertBuffer);
        gVertsOut = NULL;
        gVertBuffer = NULL;
        gVertsDrawn = NULL;
    }
}

typedef struct {
    RECT r[3];                          /* open, half closed, closed; the right eye is beside the left one */
} Eyes;
extern Eyes gPartyEyes[];               /* pictures of the eyes of each party member, not of the model */
extern MATRIX gModelLight;               /* directions of three lights, see colorLightsTask, ... */
extern MATRIX gModelLightColor;               /* ... their colors: blue, green, red */
extern MATRIX *gHighlightMatrix;              /* matrix of the model that has highlights */
extern s32 gHighlightFace;                  /* number of the first face, for its normal */
void vertsTransform(SVECTOR *in, SVECTOR *out, s32 n, s32 step);
void vertsMix(SVECTOR *a, SVECTOR *b, s16 partA, s16 partB, SVECTOR *out, s32 n);
void drawHighlightsGT3(Model *model, ModelGT3 *f, u32 *ot);
void drawHighlightsGT4(Model *model, ModelGT4 *f, u32 *ot);
s32 highlightAt(SVECTOR *normal, SVECTOR *corner, SVECTOR *eye, SVECTOR *light);
void actorStartColorLights(Actor *actor);
void modelDrawHighlights(Model *model, u32 *ot);

/* Close and open the eyes now and then. */
void actorBlink(Actor *actor) {
    if (actor->flags & ACTOR_BLINKS) {
        actor->blinkTime -= gFrames;
        if (actor->blinkTime <= 0) {
            s32 n;

            if (actor->eyes == 0) {
                actor->blinkTime = 6;
                n = 2;
            } else {
                actor->blinkTime = (rand() % 60) * (rand() % 6 + 4);
                n = 0;
            }
            actorSetEyes(actor, n);
        }
    }
}

/* Copy the open eyes of the texture to where the other pictures of the eyes are. */
void actorSaveOpenEyes(Actor *actor) {
    RECT left, right, to, to2;
    u16 x, y;
    s32 i;
    u32 uv;

    actorGetTexturePos(actor, (s16 *)&x, (s16 *)&y);
    i = (x >> 6) - 10;
    if (i < 3) {
        uv = ((u32 **)actor->scripts)[1][0x20];
        left.w = right.w = 0x10;
        left.h = right.h = 0x20;
        left.x = x + ((uv & 0xFF) >> 1);
        left.y = y + ((uv >> 8) & 0xFF);
        right.x = x + ((uv >> 17) & 0x7F);
        right.y = y + (uv >> 24);
        to = gPartyEyes[i].r[0];
        to2 = gPartyEyes[i].r[0];
        to2.x += 0x10;
        MoveImage(&left, to.x, to.y);
        DrawSync(0);
        MoveImage(&right, to2.x, to2.y);
        DrawSync(0);
    }
}

/* Put other eyes in the texture. */
void actorSetEyes(Actor *actor, s32 n) {
    RECT left, right, from, from2;
    u16 x, y;
    s32 i, z;
    u32 uv;
    DR_MOVE *p;
    ActorState *e = stateOf(actor);

    if (e->eyes != n) {
        actorGetTexturePos(actor, (s16 *)&x, (s16 *)&y);
        i = (x >> 6) - 10;
        uv = ((u32 **)actor->scripts)[1][0x20];
        left.w = right.w = 0x10;
        left.h = right.h = 0x20;
        left.x = x + ((uv & 0xFF) >> 1);
        left.y = y + ((uv >> 8) & 0xFF);
        right.x = x + ((uv >> 17) & 0x7F);
        right.y = y + (uv >> 24);
        from = gPartyEyes[i].r[n];
        from2 = gPartyEyes[i].r[n];
        from2.x += 0x10;
        p = (DR_MOVE *)gPacket;
        if ((u8 *)(p + 2) < gPacketEnd) {
            gPacket = (u8 *)(p + 2);
            SetDrawMove(p, &from, left.x, left.y);
            SetDrawMove(p + 1, &from2, right.x, right.y);
            z = 10 - e->drawn;      /* later ones are drawn first, so that the last one wins */
            if (z < 0) {
                z = 0;
            }
            addPrim(gOt + z, p);
            addPrim(gOt + z, p + 1);
        }
        e->eyes = n;
        e->drawn++;
    }
}

/* Once per frame for all. */
void updateBlinks(void) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupChar(i)) != NULL) {
        i++;
        who->actor->eyesDrawn = 0;
    }
}

/* The corners of a character in the world, to *out: each is moved by its bone, or by two, each to some part. */
void actorTransformVerts(Actor *actor, SVECTOR **out) {
    SVECTOR b0[16], b1[16];
    s32 n;
    s32 *meshes;
    SVECTOR *to;
    Bone *bones;
    s32 *s, *mesh;
    SVECTOR *from;
    s32 count, k, bone, bone2;
    s16 part, part2;

    meshes = actor->model->meshes;
    to = *out;
    n = *meshes++;
    bones = actor->bones;
    do {
        mesh = (s32 *)*meshes++;
        count = mesh[3];
        from = (SVECTOR *)mesh[4];
        s = mesh + 5;
        while (--count != -1) {
            bone = *s++;
            k = bone & 0xFFFF;
            bone >>= 16;
            gte_SetRotMatrix(&bones[bone].world);
            gte_SetTransMatrix(&bones[bone].world);
            vertsTransform(from, to, k, sizeof(SVECTOR));
            from += k;
            to += k;
        }
        count = *s++;
        from = (SVECTOR *)*s++;
        while (--count != -1) {
            k = *s++;
            bone = *s++;
            bone2 = *s++;
            part = bone >> 16;
            part2 = bone2 >> 16;
            bone &= 0xFFFF;
            bone2 &= 0xFFFF;
            while (k > 16) {
                gte_SetRotMatrix(&bones[bone2].world);
                gte_SetTransMatrix(&bones[bone2].world);
                vertsTransform(from, b1, 16, 2 * sizeof(SVECTOR));
                gte_SetRotMatrix(&bones[bone].world);
                gte_SetTransMatrix(&bones[bone].world);
                vertsTransform(from + 1, b0, 16, 2 * sizeof(SVECTOR));
                vertsMix(b0, b1, part, part2, to, 16);
                from += 32;
                k -= 16;
                to += 16;
            }
            gte_SetRotMatrix(&bones[bone2].world);
            gte_SetTransMatrix(&bones[bone2].world);
            vertsTransform(from, b1, k, 2 * sizeof(SVECTOR));
            gte_SetRotMatrix(&bones[bone].world);
            gte_SetTransMatrix(&bones[bone].world);
            vertsTransform(from + 1, b0, k, 2 * sizeof(SVECTOR));
            vertsMix(b0, b1, part, part2, to, k);
            from += k * 2;
            to += k;
        }
    } while (--n != 0);
}

/* Move n corners by the matrix that is in the GTE. */
INCLUDE_ASM("asm/nonmatchings/actor/parts", vertsTransform);

/* Mix two lists of corners. */
INCLUDE_ASM("asm/nonmatchings/actor/parts", vertsMix);

/* The file of the weapon for a hand. */
void actorSetWeapon(Actor *actor, void *file, s32 hand) {
    actor->held[hand].file = file;
}

#define PLACE_WEAPON(h, place)      \
    h.rot.vx = place->rx;           \
    h.rot.vy = place->ry;           \
    h.rot.vz = place->rz;           \
    h.x = place->x << 12;           \
    h.y = place->y << 12;           \
    h.z = place->z << 12;           \
    h.bone = place->bone;           \
    h.hidden = 0

/* Make the models of its weapons in the memory from mem to end, ... */
void actorMakeWeaponsAt(Actor *actor, void *mem, void *end) {
    HandPlace *place = actor->model->places->hands;
    void *file;
    s32 i;

    for (i = 0; i < 2; i++, place++) {
        file = actor->held[i].file;
        if (file != NULL) {
            modelFileToPointers(file);
            modelCreateAt(file, 0, mem, end);
            actor->held[i].model = (Model *)mem;
            mem = (ModelObject *)mem + 1;
            if (actor->flags & ACTOR_COLOR_LIGHTS) {
                modelSetDraw(actor->held[i].model, modelDrawLit);
            } else {
                modelSetDraw(actor->held[i].model, modelDrawHighlights);
            }
        }
        PLACE_WEAPON(actor->held[i], place);
    }
    if (file != NULL) {
        if (actor->flags & ACTOR_COLOR_LIGHTS) {
            Kz_modelGetNormalPolygon(actor->held[0].model, 1);
            modelMakeVertNormalsAt(actor->held[0].model, mem, end);
            memFree(actor->held[0].model->faceNormals);
            actor->held[0].model->faceNormals = NULL;
            actor->held[1].model->normals = mem;
        } else {
            Kz_modelSetNormalPolygon(actor->held[0].model, mem, end);
            actor->held[1].model->faceNormals = mem;
        }
    }
    if (actor->flags & ACTOR_COLOR_LIGHTS) {
        actorStartColorLights(actor);
    }
}

/* ... in new memory. */
void actorMakeWeapons(Actor *actor, s32 top) {
    HandPlace *place = actor->model->places->hands;
    void *file;
    s32 i;

    for (i = 0; i < 2; i++) {
        file = actor->held[i].file;
        if (file != NULL) {
            modelFileToPointers(file);
            memNameNext("WEPON");
            actor->held[i].model = modelCreate(file, 0, top);
            if (actor->flags & ACTOR_COLOR_LIGHTS) {
                memNameNext("WEPON PNORM");
                Kz_modelGetNormalPolygon(actor->held[i].model, (top + 1) & 1);
                memNameNext("WEPON VNORM");
                modelMakeVertNormals(actor->held[i].model, top);
                memFree(actor->held[i].model->faceNormals);
                actor->held[i].model->faceNormals = NULL;
                modelSetDraw(actor->held[i].model, modelDrawLit);
            } else {
                Kz_modelGetNormalPolygon(actor->held[i].model, top);
                modelSetDraw(actor->held[i].model, modelDrawHighlights);
            }
        }
        PLACE_WEAPON(actor->held[i], place);
        place++;
    }
    if (actor->flags & ACTOR_COLOR_LIGHTS) {
        actorStartColorLights(actor);
    }
}
/* For gWhoNames. */
const char gGetActorText[] = "GET_ACTOR";
const char gGetTargetText[] = "GET_TARGET";
const char gGetCasterText[] = "GET_CASTER";
const char gFinderTextPad[] = ""; /* aligns the jump table */

/* Free the models of its weapons. */
void actorFreeWeapons(Actor *actor) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (actor->held[i].model != NULL) {
            modelFree(actor->held[i].model);
            actor->held[i].model = NULL;
        }
    }
}

/* Draw its weapons. */
void actorDrawWeapons(Actor *actor, u32 *ot) {
    MATRIX own, m;
    u8 unused[0x20]; /* FAKE: unused */
    SVECTOR v;
    VECTOR d;
    s16 *p;
    MATRIX *bone;
    HeldItem *h;
    Model *model;
    s32 i, near;
    s32 flags, blend;

    if (*(u32 *)&actor->uvAdd & ((ACTOR_HIDDEN | ACTOR_NO_WEAPONS) << 16)) {
        return;
    }
    for (h = actor->held, i = 2; i != 0; h++, i--) {
        model = h->model;
        if (model != NULL && h->hidden == 0) {
            RotMatrixZYX_gte(&h->rot, &own);
            actorGetPoint(actor, h->bone, (s32 *)&p, &bone);
            own.t[0] = p[0] + (h->x >> 12);
            own.t[1] = p[1] + (h->y >> 12);
            own.t[2] = p[2] + (h->z >> 12);
            CompMatrix(bone, &own, &m);
            if (!(actor->flags & ACTOR_COLOR_LIGHTS)) {
                SetLightMatrix(&m);
                gHighlightMatrix = &m;
                v.vx = m.t[0] - gShadowLight.vx;
                v.vy = m.t[1] - gShadowLight.vy;
                v.vz = m.t[2] - gShadowLight.vz;
                if ((__builtin_abs(v.vx) > 0x4000) | (__builtin_abs(v.vy) > 0x4000) | (__builtin_abs(v.vz) > 0x4000)) {
                    v.vx = 0x1000;
                    v.vz = 0;
                    v.vy = 0;
                }
                VectorNormalSS(&v, &gLightDirection);
            } else {
                MulMatrix0(&m, &gModelLight, &own);
                SetLightMatrix(&own);
                SetColorMatrix(&gModelLightColor);
                SetBackColor(0xC0, 0xC0, 0xC0);
            }
            CompMatrix(gActorCamera, &m, &own);
            SetRotMatrix(&own);
            SetTransMatrix(&own);
            flags = model->flags;
            blend = (u16)model->blend;
            if (actor->flags & ACTOR_TRANSLUCENT) {
                model->flags = flags | MODEL_TRANSLUCENT;
                model->blend |= actor->tpage & 0x60;
            }
            d.vx = __builtin_abs(gEyePlace.vx - own.t[0]);
            d.vy = __builtin_abs(gEyePlace.vy - own.t[1]);
            d.vz = __builtin_abs(gEyePlace.vz - own.t[2]);
            near = d.vx < 0x1000;
            if (d.vy < 0x1000) {
                near++;
            }
            if (d.vz < 0x1000) {
                near++;
            }
            if (actor->flags & ACTOR_COLOR_LIGHTS) {
                modelSetDraw(model, modelDrawLit);
            } else if (near == 3) {
                modelSetDraw(model, modelDrawHighlights);
            } else {
                modelResetDraw(model);
            }
            modelDraw(model, ot);
            model->blend = blend;
            model->flags = flags;
        }
    }
}

typedef struct {
    ACTOR_TASK;
    SVECTOR rot;
    SVECTOR lights[3];
} LightsTask;

/* The three colored lights turn. */
void colorLightsTask(LightsTask *task) {
    MATRIX m;

    task->rot.vx += 0x20;
    task->rot.vz += 0x40;
    task->rot.vx &= 0xFFF;
    task->rot.vz &= 0xFFF;
    RotMatrixZYX_gte(&task->rot, &m);
    ApplyMatrixSV(&m, &task->lights[0], (SVECTOR *)gModelLight.m[0]);
    ApplyMatrixSV(&m, &task->lights[1], (SVECTOR *)gModelLight.m[1]);
    ApplyMatrixSV(&m, &task->lights[2], (SVECTOR *)gModelLight.m[2]);
}

/* Does nothing. */
void actorEmpty2(void) {
}

/* Start the three colored lights around an actor. */
void actorStartColorLights(Actor *actor) {
    LightsTask *task = actorTaskStart(actor, colorLightsTask);

    task->actor = actor;
    task->rot.vx = task->rot.vy = task->rot.vz = 0;
    task->lights[0].vx = 0;
    task->lights[0].vy = 0x1000;
    task->lights[0].vz = 0;
    task->lights[1].vx = -0xB50;
    task->lights[1].vy = -0xB50;
    task->lights[1].vz = 0;
    task->lights[2].vx = 0xB50;
    task->lights[2].vy = -0xB50;
    task->lights[2].vz = 0;
}

/* Draw a model with highlights (only GT3 and GT4). */
void modelDrawHighlights(Model *model, u32 *ot) {
    u32 *p;
    s32 n;

    gHighlightFace = 0;
    if (!(model->flags & MODEL_HIDDEN)) {
        p = (u32 *)model->prims;
        n = *p++;
        while (--n != -1) {
            u32 v = *p;

            switch (v & 0x3C) {
            case 0x34:
                drawHighlightsGT3(model, (ModelGT3 *)p, ot);
                break;
            case 0x3C:
                drawHighlightsGT4(model, (ModelGT4 *)p, ot);
                break;
            }
            p += 2;
            gHighlightFace += v >> 16;
        }
    }
}

#define ADD_LIGHT(c, light)                         \
    t = c.r + light;                                \
    *(s8 *)&c.r = t < 0x100 ? t : -1;                     \
    t = c.g + light;                                \
    *(s8 *)&c.g = t < 0x100 ? t : -1;                     \
    t = c.b + light;                                \
    *(s8 *)&c.b = t < 0x100 ? t : -1

/* Draw shaded textured triangles with highlights. */
void drawHighlightsGT3(Model *model, ModelGT3 *f, u32 *ot) {
    CVECTOR color /* not used */, c0, c1, c2;
    SVECTOR light, eye;
    s32 t, opz, xy0, xy1, xy2, otz;
    s32 translucent, blend, add, last;
    u16 uv;
    s32 shift, n, face;
    SVECTOR *verts, *normals;
    s32 l0, l1, l2;
    u32 i0, i1, i2;
    POLY_GT3 *p;

    p = (POLY_GT3 *)gPacket;
    light = gLightDirection;
    eye = gEyePlace;
    add = model->depth;
    shift = gDepthShift;
    face = gHighlightFace;
    last = (1 << (14 - shift)) - 1;
    translucent = model->flags & MODEL_TRANSLUCENT;
    blend = (u16)model->blend << 16;
    color = model->color;
    n = ((PrimList *)f)->count;
    f = ((PrimList *)f)->data;
    verts = model->verts;
    normals = model->faceNormals;
    if ((u8 *)(p + n) < gPacketEnd) {
        while (--n != -1) {
            i1 = *(u32 *)&f->i0;
            i2 = *(u32 *)f->uv2;
            i0 = i1 & 0xFFFF;
            i1 >>= 16;
            uv = i2;
            i2 >>= 16;
            gte_ldv3(&verts[i0], &verts[i1], &verts[i2]);
            gte_rtpt();
            gte_stflg(&t);
            if (t < 0) {
                goto next;
            }
            gte_nclip();
            gte_stopz(&opz);
            if (opz <= 0) {
                goto next;
            }
            gte_stsxy3(&xy0, &xy1, &xy2);
            gte_avsz3();
            t = xy0 & xy1 & xy2;
            t |= t >> 16;
            if (t & 0x8000) {           /* all are left of the screen or above it */
                goto next;
            }
            gte_stotz(&otz);
            otz = (otz >> shift) + add;
            if (otz > last) {
                otz = last;
            } else if (otz < 0) {
                otz = 0;
            }
            c2 = f->c[2];
            c1 = f->c[1];
            c0 = f->c[0];
            l0 = highlightAt(&normals[face], &verts[i0], &eye, &light);
            l1 = highlightAt(&normals[face], &verts[i1], &eye, &light);
            l2 = highlightAt(&normals[face], &verts[i2], &eye, &light);
            ADD_LIGHT(c2, l2);
            ADD_LIGHT(c1, l1);
            ADD_LIGHT(c0, l0);
            c0.cd |= translucent;
            *(s32 *)&p->x0 = xy0;
            *(s32 *)&p->x1 = xy1;
            *(s32 *)&p->x2 = xy2;
            *(s32 *)&p->r0 = *(s32 *)&c0;
            *(s32 *)&p->r1 = *(s32 *)&c1;
            *(s32 *)&p->r2 = *(s32 *)&c2;
            *(u32 *)&p->u0 = *(u32 *)f->uv0;
            if (translucent) {
                *(u32 *)&p->u1 = (*(u32 *)f->uv1 & 0xFF9FFFFF) | blend;
            } else {
                *(u32 *)&p->u1 = *(u32 *)f->uv1;
            }
            *(u16 *)&p->u2 = uv;
            gte_AddPrim(&ot[otz], p, 0x0900);
            p++;
        next:
            do { /* FAKE: only decides the registers */
                f++;
            } while (0);
            face++;
        }
        gPacket = (u8 *)p;
    }
}

/* Draw shaded textured quads with highlights. */
void drawHighlightsGT4(Model *model, ModelGT4 *f, u32 *ot) {
    CVECTOR color /* not used */, c0, c1, c2, c3;
    SVECTOR light, eye;
    s32 t, opz, xy0, xy1, xy2, xy3, otz;
    s32 translucent, blend, add, last, shift, n, face;
    SVECTOR *verts, *normals;
    s32 l0, l1, l2, l3;
    u32 i0, i1, i2, i3;
    POLY_GT4 *p;

    p = (POLY_GT4 *)gPacket;
    light = gLightDirection;
    eye = gEyePlace;
    add = model->depth;
    shift = gDepthShift;
    face = gHighlightFace;
    last = (1 << (14 - shift)) - 1;
    translucent = model->flags & MODEL_TRANSLUCENT;
    blend = (u16)model->blend << 16;
    color = model->color;
    n = ((PrimList *)f)->count;
    f = ((PrimList *)f)->data;
    verts = model->verts;
    normals = model->faceNormals;
    if ((u8 *)(p + n) < gPacketEnd) {
        while (--n != -1) {
            i1 = *(u32 *)&f->i[0];
            i3 = *(u32 *)&f->i[2];
            i0 = i1 & 0xFFFF;
            i1 >>= 16;
            i2 = i3 & 0xFFFF;
            i3 >>= 16;
            gte_ldv3(&verts[i0], &verts[i1], &verts[i2]);
            gte_rtpt();
            gte_stflg(&t);
            if (t & 0x80000000) {
                goto next;
            }
            gte_nclip();
            gte_stopz(&opz);
            if (opz <= 0) {
                goto next;
            }
            gte_stsxy3(&xy0, &xy1, &xy2);
            gte_ldv0(&verts[i3]);
            gte_rtps();
            gte_stflg(&t);
            if (t & 0x80000000) {
                goto next;
            }
            gte_stsxy(&xy3);
            gte_avsz4();
            t = xy0 & xy1 & xy2 & xy3;
            t |= t >> 16;
            if (t & 0x8000) {
                goto next;
            }
            gte_stotz(&otz);
            otz = (otz >> shift) + add;
            if (otz > last) {
                otz = last;
            } else if (otz < 0) {
                otz = 0;
            }
            c3 = f->c[3];
            c2 = f->c[2];
            c1 = f->c[1];
            c0 = f->c[0];
            l0 = highlightAt(&normals[face], &verts[i0], &eye, &light);
            l1 = highlightAt(&normals[face], &verts[i1], &eye, &light);
            l2 = highlightAt(&normals[face], &verts[i2], &eye, &light);
            l3 = highlightAt(&normals[face], &verts[i3], &eye, &light);
            ADD_LIGHT(c3, l3);
            ADD_LIGHT(c2, l2);
            ADD_LIGHT(c1, l1);
            ADD_LIGHT(c0, l0);
            c0.cd |= translucent;
            *(s32 *)&p->x0 = xy0;
            *(s32 *)&p->x1 = xy1;
            *(s32 *)&p->x2 = xy2;
            *(s32 *)&p->x3 = xy3;
            xy0 = *(u32 *)f->uv2;       /* FAKE: in xy0, only decides the stack */
            *(s32 *)&p->r0 = *(s32 *)&c0;
            *(s32 *)&p->r1 = *(s32 *)&c1;
            *(s32 *)&p->r2 = *(s32 *)&c2;
            *(s32 *)&p->r3 = *(s32 *)&c3;
            *(u32 *)&p->u0 = *(u32 *)f->uv0;
            if (translucent) {
                *(u32 *)&p->u1 = (*(u32 *)f->uv1 & 0xFF9FFFFF) | blend;
            } else {
                *(u32 *)&p->u1 = *(u32 *)f->uv1;
            }
            *(u16 *)&p->u2 = *(u16 *)&xy0;
            *(u16 *)&p->u3 = ((u16 *)&xy0)[1];
            gte_AddPrim(&ot[otz], p, 0x0C00);
            p++;
        next:
            f++;
            face++;
        }
        gPacket = (u8 *)p;
    }
}

#define gte_llv0() __asm__ volatile ("nop; nop; mvmva 1, 1, 0, 3, 0")
/* How bright a highlight is at a corner, 0 to 0xFF: how well the light that the face reflects hits the eye, to the power of 12. */
s32 highlightAt(SVECTOR *normal, SVECTOR *corner, SVECTOR *eye, SVECTOR *light) {
    SVECTOR n, v, e, l, r;
    s32 s, t;

    l.vx = -light->vx;
    l.vy = -light->vy;
    l.vz = -light->vz;
    gte_ldv0(normal);
    gte_llv0();
    gte_stsvir(&n);
    VectorNormalSS(&n, &n);
    gte_ldv0(corner);
    gte_llv0();
    gte_stsvir(&v);
    v.vx += gHighlightMatrix->t[0];
    v.vy += gHighlightMatrix->t[1];
    v.vz += gHighlightMatrix->t[2];
    e.vx = eye->vx - v.vx;
    e.vy = eye->vy - v.vy;
    e.vz = eye->vz - v.vz;
    VectorNormalSS(&e, &e);
    s = (n.vx * l.vx + n.vy * l.vy + n.vz * l.vz) >> 11;
    if (s > 0) {
        r.vx = ((s * n.vx) >> 12) - l.vx;
        r.vy = ((s * n.vy) >> 12) - l.vy;
        r.vz = ((s * n.vz) >> 12) - l.vz;
        VectorNormalSS(&r, &r);
        s = (r.vx * e.vx + r.vy * e.vy + r.vz * e.vz) >> 12;
        if (s > 0) {
            s = (s * s) >> 12;
            s = (s * s) >> 12;
            t = s;
            s = (s * s) >> 12;
            s = (s * t) >> 16;
            if (s >= 0x100) {
                s = 0xFF;
            }
            goto end;
        }
    }
    s = 0;
end:
    return s;
}
