#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_RAKUGAKI = 0x180,   /* s DMY, s DMY */
    EFC_PAINT = 0x181,      /* s DMY, s DMY */
};

typedef struct {
    s32 a[8];
} M8;
typedef struct {
    s32 count;
    s32 *meshes;
} Oj;
typedef struct {
    s32 col;
    u32 a, b;
} Prim;
typedef struct {
    u8 u, v;
    u16 c;
} Uv;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    Uv uv0;
    CVECTOR c1;
    s32 x1;
    Uv uv1;
    CVECTOR c2;
    s32 x2;
    Uv uv2;
} Pk;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim2;
typedef struct {
    s16 x, y;
} Xy;
typedef struct {
    u8 u, v;
    u16 c;
} Uv2;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    Xy x0;
    Uv2 uv0;
    CVECTOR c1;
    Xy x1;
    Uv2 uv1;
    CVECTOR c2;
    Xy x2;
    Uv2 uv2;
    CVECTOR c3;
    s32 x3;
    Uv2 uv3;
} Pk2;

extern s32 gDepthShift;
extern s32 gParentMatrix;
extern M8 gIdentity;
extern u8 gEffectCommands[];
extern s32 gUnused7BD4;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern s32 gCommandTime; /* its frames so far */
extern u16 gTilesCopied;
extern s32 gEffectTime;
extern Actor *gWhoActor;
extern BattleChar *gWho; /* the character being worked on */
extern u16 gMeshTPage;
extern u16 gMeshClut;
extern s32 gPaintHeight;
extern SVECTOR gWhoPlace;
extern SVECTOR gBoxLow;
extern s32 gBoxHigh;
extern SVECTOR gBoxSize;
extern s32 gCommandFrames; /* and how many it takes */
extern s32 gPaintFrom;
extern s32 gPaintSpeed;
extern u16 gTileOrder[]; /* 0 to 255 shuffled: the scribble appears tile by tile */
extern CVECTOR gMeshColor;
extern u16 gMeshTPageAdd;
extern u16 gMeshClutAdd;
extern s32 *gMeshOt;

void commandRakugaki(EffectMsg *msg);
void commandPaint(EffectMsg *msg);
void programStart(void);
void tileCopy(s32 x, s32 y, u16 id);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *vert, CVECTOR *color);
void vertexToUv(s8 *ox, s8 *oy, SVECTOR *in);
void vertsBox(Oj **o, SVECTOR *v, SVECTOR *lo, SVECTOR *hi);
void actorDrawShaded(Actor *actor, u32 *ot);
void drawParts(Actor *actor, u32 *ot);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_RAKUGAKI/EFC_PAINT run the effects, others go to the
 * default handler. Modes 0, EFC_RAKUGAKI, EFC_PAINT, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_RAKUGAKI:
        commandRakugaki(msg);
        break;
    case EFC_PAINT:
        commandPaint(msg);
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Command RAKUGAKI (scribble): shuffle the order of the 256 tiles. */
void commandRakugaki(EffectMsg *msg) {
    s32 i;
    s32 a, b;
    u16 t;
    gCommandNow = EFC_RAKUGAKI;
    gCommandTime = 0;
    gCommandFrames = msg->h[2];
    for (i = 0xFF; i >= 0; i--) {
        gTileOrder[i] = i;
    }
    for (i = 0; i < 0x400; i++) {
        a = rand() % 256;
        b = rand() % 256;
        t = gTileOrder[a];
        gTileOrder[a] = gTileOrder[b];
        gTileOrder[b] = t;
    }
}

/* Command PAINT: the drawing gets its colors from the top of the target down to the ground. */
void commandPaint(EffectMsg *msg) {
    s32 v[4];
    BattleChar *target;
    Actor *actor;
    gCommandNow = EFC_PAINT;
    gCommandTime = 0;
    gCommandFrames = msg->h[2];
    target = lookupTarget(0);
    actor = target->actor;
    gWho = target;
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorGetPointPos(actor, 0xE, (VECTOR *)v);
    gPaintFrom = v[1];
    gPaintSpeed = (-v[1] << 12) / gCommandFrames;
}

/* Start: remember the target and its place, add the commands and start the scripts. */
void programStart(void) {
    s32 v[4];
    BattleChar *p;
    Actor *actor;
    BattleChar *q;
    gUnused7BD4 = 0;
    p = lookupTarget(0);
    gWho = p;
    gWhoActor = p->actor;
    actorBoneMatrices(gWhoActor);
    actorWorldMatrices(gWhoActor);
    actorGetPointPos(gWhoActor, 9, (VECTOR *)v);
    actor = gWhoActor;
    gWhoPlace.vx = actor->pos.vx >> 12;
    gWhoPlace.vy = actor->pos.vy >> 12;
    gWhoPlace.vz = actor->pos.vz >> 12;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    q = lookupCaster(0);
    gWho = q;
    q->motion = 0x80;
    scriptStart(q->actor, 0x80, q->partner);
}

/* Copy tile `id` (4x8) of a picture. */
void tileCopy(s32 x, s32 y, u16 id) {
    RECT rect;
    DR_MOVE *p;
    s32 u, v;
    v = (id / 16) * 8;
    u = (id % 16) * 4;
    rect.y = v + y;
    rect.x = u + x;
    rect.w = 4;
    rect.h = 8;
    p = (DR_MOVE *)gPacket;
    gPacket = (u8 *)p + 0x18;
    SetDrawMove(p, &rect, u | 0x2C0, v + 0x100);
    AddPrim(gOt + 10, p);
}

/* Every frame: the target does not move. RAKUGAKI: copy one more tile of the drawing per frame and draw the target
 * with it. PAINT: draw the target with its colors down to the height reached so far. */
void programFrame(void) {
    M8 m = gIdentity;
    s32 i;

    gEffectTime += gFrames;
    actorClearFlags(gWhoActor, ACTOR_HIDDEN);
    gActorCamera = gCameraMatrix;
    actorSetMotionSpeed(gWhoActor, 0);
    actorUpdateMotion(gWhoActor);
    gParentMatrix = 0;
    switch (gCommandNow) {
    case EFC_PAINT:
        gCommandTime += gFrames;
        gPaintHeight = gPaintFrom + (gPaintSpeed * gCommandTime >> 12);
        actorSetFlags(gWhoActor, 0x40);
        actorDrawShaded(gWhoActor, gOt);
        actorClearFlags(gWhoActor, 0x40);
        actorSetFlags(gWhoActor, ACTOR_HIDDEN);
        break;
    case EFC_RAKUGAKI:
        gCommandTime += gFrames;
        if (gCommandFrames < gCommandTime) {
            gCommandNow = 0;
            actorClearFlags(gWhoActor, ACTOR_HIDDEN);
        }
        for (i = 0; i < gFrames; i++) {
            if (gTilesCopied < 0x100) {
                tileCopy(0x280, 0x100, gTileOrder[gTilesCopied]);
                gTilesCopied++;
            }
        }
        actorSetFlags(gWhoActor, 0x20);
        actorDrawShaded(gWhoActor, gOt);
        actorClearFlags(gWhoActor, 0x20);
        actorSetFlags(gWhoActor, ACTOR_HIDDEN);
        break;
    }
}

/* End: show the target. */
void programEnd(void) {
    actorClearFlags(gWhoActor, ACTOR_HIDDEN);
    toolsRemoveCommands(gEffectCommands);
}

/* Color of a vertex: while PAINT runs, bright above the height reached so far and black below it. */
void vertexColor(SVECTOR *vert, CVECTOR *color) {
    u8 unused[8];
    u8 level;
    level = 0;
    if (gCommandNow == EFC_PAINT) {
        if ((vert->vy) < gPaintHeight) {
            level = 0xFF;
        }
    } else {
        level = 0x80;
    }
    color->r = level;
    color->g = level;
    color->b = level;
}

/* Where a vertex lies in the box around the actor, from 0 to 127: that is its place in the drawing. */
void vertexToUv(s8 *ox, s8 *oy, SVECTOR *in) {
    SVECTOR v;
    v.vx = in->vx;
    v.vy = in->vy;
    v.vz = in->vz;
    *ox = (v.vz - gBoxLow.vz) * 127 / gBoxSize.vz;
    *oy = (v.vy - gBoxLow.vy) * 127 / gBoxSize.vy;
}

/* The box around all vertices. */
void vertsBox(Oj **o, SVECTOR *v, SVECTOR *lo, SVECTOR *hi) {
    s32 *p = (*o)->meshes;
    s32 n = *p++;
    s32 c, k;
    s32 *q, *h;
    s32 pad[30];

    *lo = *v;
    *hi = *v;
    while (--n != -1) {
        h = (s32 *)*p++;
        c = h[3];
        q = &h[5];
        while (--c != -1) {
            k = *q++;
            k &= 0xFFFF;
            do {
                if (v->vx < lo->vx) {
                    lo->vx = v->vx;
                }
                if (v->vy < lo->vy) {
                    lo->vy = v->vy;
                }
                if (v->vz < lo->vz) {
                    lo->vz = v->vz;
                }
                if (v->vx > hi->vx) {
                    hi->vx = v->vx;
                }
                if (v->vy > hi->vy) {
                    hi->vy = v->vy;
                }
                if (v->vz > hi->vz) {
                    hi->vz = v->vz;
                }
                v++;
            } while (--k != 0);
        }
        c = *q++;
        q++;
        while (--c != -1) {
            k = *q++;
            q++;
            q++;
            do {
                if (v->vx < lo->vx) {
                    lo->vx = v->vx;
                }
                if (v->vy < lo->vy) {
                    lo->vy = v->vy;
                }
                if (v->vz < lo->vz) {
                    lo->vz = v->vz;
                }
                if (v->vx > hi->vx) {
                    hi->vx = v->vx;
                }
                if (v->vy > hi->vy) {
                    hi->vy = v->vy;
                }
                if (v->vz > hi->vz) {
                    hi->vz = v->vz;
                }
                v++;
            } while (--k != 0);
        }
    }
}

/* Draw an actor with the drawParts of this effect, which colors the vertices one by one. */
void actorDrawShaded(Actor *actor, u32 *ot) {
    SVECTOR *verts;

    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorGetBox(actor, &actor->min, &actor->max);
    shadowDraw(actor, ot);
    verts = gVertBuffer;
    actorSkin(actor, verts, gDepthBuffer);
    vertsBox((Oj **)actor, verts, (SVECTOR *)(s32) &*(s32 *)&gBoxLow, (SVECTOR *)(s32) &gBoxHigh);
    gBoxSize.vx = (s16) (*(u16 *)(u8 *)(&gBoxHigh) - (u16)gBoxLow.vx);
    gBoxSize.vy = (s16) (*(u16 *)((u8 *)(&gBoxHigh) + 2) - (u16)gBoxLow.vy);
    gBoxSize.vz = (s16) (*(u16 *)((u8 *)(&gBoxHigh) + 4) - (u16)gBoxLow.vz);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    drawParts(actor, ot);
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void drawParts(Actor *actor, u32 *ot) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *verts, *normals;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    gMeshOt = (s32 *)ot;
    verts = gVertBuffer;
    nparts = *actor->model->meshes;
    normals = gDepthBuffer;
    for (i = 0; i < nparts; i++) {
        gMeshColor = actor->colors[i];
        gMeshColor.r = gMeshColor.r * actor->color.r / 128;
        gMeshColor.g = gMeshColor.g * actor->color.g / 128;
        gMeshColor.b = gMeshColor.b * actor->color.b / 128;
        gMeshClut = actor->clut;
        gMeshTPage = actor->tpage & 0xFF9F;
        cd = gMeshColor.cd;
        gMeshColor.cd = cd & 0xF2;
        gMeshColor.cd |= 4;
        gMeshTPage |= (cd & 0xC) << 3;
        if (actor->flags & 2) {
            gMeshColor.cd |= 2;
        }
        if (actor->flags & 0x100) {
            gMeshColor.cd |= 1;
        }
        if (actor->flags & 0x20) {
            gMeshColor.cd |= 0x20;
        }
        if (actor->flags & 0x40) {
            gMeshColor.cd |= 0x40;
        }
        if (actor->flags & 0x80) {
            gMeshColor.cd |= 0x80;
        }
        actorMeshPrims(actor, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(gMeshColor.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    drawTris(verts, normals, p->a, (Prim *)p->b);
                    break;
                case 0x2C:
                    drawQuads(verts, normals, p->a, (Prim2 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR c0, c1, c2;
    SVECTOR *s;
    s32 pos;
    SVECTOR *d0, *d1, *d2;
    CVECTOR *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        gMeshClutAdd = f0;
        gMeshTPageAdd = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i0);
            s->pad = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i1);
            s->pad = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i2);
            s->pad = i2;
            v2 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a >> 16;
            tex = a;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.pad;
        col = p->col;
        w1 = v1.pad;
        w2 = v2.pad;
        c0 = *(CVECTOR *)((u8 *)cols + (w0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (w1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (w2 >> 1));
        drawTri(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsz3c(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

/* Draw one textured triangle; vertexColor gives the colors of its corners. */
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2) {
    s32 sz[4];
    s32 flg, otz;
    Pk *p;

    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    if (otz <= 0) return;
    if (flg < 0) return;
    p = (Pk *)gPacket;
    gPacket = (u8 *)(p + 1);
    gte_stopz(&otz);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    vertexColor(a, &p->c0);
    vertexColor(b, &p->c1);
    vertexColor(c, &p->c2);
    p->len = 9;
    p->c0.cd = 0x34;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&p->uv2 = uv2;
    if (gMeshColor.cd & 0x60) {
        vertexToUv((s8 *)&p->uv0.u, (s8 *)&p->uv0.v, a);
        vertexToUv((s8 *)&p->uv1.u, (s8 *)&p->uv1.v, b);
        vertexToUv((s8 *)&p->uv2.u, (s8 *)&p->uv2.v, c);
        if (!(gMeshColor.cd & 0x80)) {
            p->uv1.c = ((gMeshColor.cd & 0xC) << 3) | 0x9B;
            p->uv0.c = 0x3B90;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&gMeshOt[otz], p);
            p = (Pk *)gPacket;
            gPacket = (u8 *)(p + 1);
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            p->c0 = gMeshColor;
            p->c1 = gMeshColor;
            p->c2 = gMeshColor;
            p->len = 9;
            p->c0.cd = 0x34;
            if (gMeshColor.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
            *(u16 *)&p->uv2 = uv2;
        }
    }
    AddPrim(&gMeshOt[otz], p);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    SVECTOR *s;
    SVECTOR *d0, *d1, *d2, *d3;
    s32 pos, n, k, col, col2;
    u32 a, b;
    u16 f0, f1;
    s16 i0, i1, i2, i3, j0, j1, j2, j3;

    pos = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a;
    i3 = a >> 16;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        j0 = i0;
        j1 = i1;
        j2 = i2;
        j3 = i3;
        gMeshClutAdd = f0;
        gMeshTPageAdd = f1;
        if (j0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j0);
            s->pad = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j1);
            s->pad = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j2);
            s->pad = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j3);
            s->pad = j3;
            v3 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a;
            i3 = a >> 16;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        *d3 = v3;
        pos += 32;
        n--;
        col2 = p->col2;
        j0 = v0.pad;
        j1 = v1.pad;
        j2 = v2.pad;
        j3 = v3.pad;
        col = p->col;
        c0 = *(CVECTOR *)((u8 *)cols + (j0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (j1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (j2 >> 1));
        c3 = *(CVECTOR *)((u8 *)cols + (j3 >> 1));
        drawQuad(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

/* Draw one textured quad; vertexColor gives the colors of its corners. */
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2) {
    Xy sxy[4];
    s32 sz[4];
    s32 flg, otz;
    Pk2 *p;

    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3c(sxy);
    gte_ldv0(d);
    gte_rtps();
    if (otz <= 0) {
        gte_nclip();
        gte_stopz(&otz);
        if (otz >= 0) return;
    }
    gte_stflg(&flg);
    if (flg < 0) return;
    p = (Pk2 *)gPacket;
    gPacket = (u8 *)(p + 1);
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&p->x3);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    if (otz >> (0xE - gDepthShift)) return;
    vertexColor(a, &p->c0);
    vertexColor(b, &p->c1);
    vertexColor(c, &p->c2);
    vertexColor(d, &p->c3);
    p->len = 0xC;
    p->c0.cd = 0x3C;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    if (gMeshColor.cd & 0x60) {
        vertexToUv((s8 *)&p->uv0.u, (s8 *)&p->uv0.v, a);
        vertexToUv((s8 *)&p->uv1.u, (s8 *)&p->uv1.v, b);
        vertexToUv((s8 *)&p->uv2.u, (s8 *)&p->uv2.v, c);
        vertexToUv((s8 *)&p->uv3.u, (s8 *)&p->uv3.v, d);
        if (!(gMeshColor.cd & 0x80)) {
            p->uv1.c = ((gMeshColor.cd & 0xC) << 3) | 0x9B;
            p->uv0.c = 0x3B90;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&gMeshOt[otz], p);
            p = (Pk2 *)gPacket;
            gPacket = (u8 *)(p + 1);
            *(s32 *)&p->x0 = *(s32 *)&sxy[0];
            *(s32 *)&p->x1 = *(s32 *)&sxy[1];
            *(s32 *)&p->x2 = *(s32 *)&sxy[2];
            gte_stsxy(&p->x3);
            p->c0 = gMeshColor;
            p->c1 = gMeshColor;
            p->c2 = gMeshColor;
            p->c3 = gMeshColor;
            p->len = 0xC;
            p->c0.cd = 0x3C;
            if (gMeshColor.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
            *(u16 *)&p->uv2 = uv2;
            *(u16 *)&p->uv3 = uv2 >> 16;
        }
    }
    AddPrim(&gMeshOt[otz], p);
}
