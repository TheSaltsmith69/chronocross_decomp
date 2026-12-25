#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_FREEZ = 0x180,       /* s DMY, s DMY */
    EFC_P_EXPLODE = 0x181,   /* s VEL, s GRAVI */
};

typedef struct {
    s16 vx, vy, vz;
} SVec3;
typedef struct {
    SVec3 v0;
    s16 pad6;
    SVec3 v1;
    s16 time;             /* 0x0E */
    SVec3 v2;
    s16 axis;             /* 0x16 */
    SVec3 v3;
    s16 pad1E;            /* 0x1E */
    u8 pad20[0xC];
    s8 speedX, speedY, speedZ, ncorners; /* 0x2C */
} Tr;
typedef struct {
    u32 n;
    Tr *t;
    CVECTOR c;
} Ob;
typedef struct {
    SVECTOR v[4];
    u32 uv0, uv1;
    u16 uv2, uv3;
} Sh;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR col;
    s32 x0;
    u32 u0;
    s32 x1;
    u16 u1, tp;
    s32 x2;
    u16 u2, p2;
    s32 x3;
    u16 u3, p3;
} Pk;
typedef struct {
    SVECTOR v[4];
    u32 uv0, uv1;
    u16 uv2, uv3;
} Sh2;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR col;
    s32 x0;
    u32 u0;
    s32 x1;
    u16 u1, tp;
    s32 x2;
    u16 u2, p2;
    s32 x3;
    u16 u3, p3;
} Pk2;
typedef struct {
    s32 col;
    u32 a, b;
} Prim;
typedef struct {
    SVECTOR v[4];
    union { struct { u8 u; u8 v; u16 h; } b; u32 w; } uv01[2];
    union { s16 h; u8 b[2]; } uv2;
    s16 uv3;              /* 0x2A */
    s8 speedX, speedY, speedZ, ncorners; /* 0x2C */
} Tr2;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim2;
typedef struct {
    SVECTOR a;
    SVECTOR b;
    s16 cx, cy, cz, axis; /* 0x10 */
    SVECTOR d;
    u32 uv0, uv1;         /* 0x20 */
    u16 uv2, uv3;         /* 0x28 */
    s8 speedX, speedY, speedZ;  /* 0x2C */
    u8 ncorners;          /* 0x2F */
} Pt;
typedef struct {
    s32 w[8];
} Mt;
typedef struct {
    s32 col;
    u32 a, b;
} Prim3;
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
} Pk3;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim4;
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
} Pk4;

extern s32 gDepthShift;
extern s32 gParentMatrix;
extern Mt gIdentity;
extern u8 gEffectCommands[];
extern s32 gFreezeTime;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern Ob *gPieces;
extern s32 gEffectTime;
extern s32 gUnused93F4;
extern s32 gPieceCount;
extern s32 gPiecesMade;
extern s32 gPieceNext; /* free place for the next piece */
extern u16 gPieceTPage[];
extern u16 gPieceClut[];
extern CVECTOR gPieceColor;
extern s16 gPieceTPageAdd[];
extern u16 gPieceClutAdd;
extern Actor *gWhoActor;
extern BattleChar *gWho; /* the character being worked on */
extern u16 gMeshTPage;
extern u16 gMeshClut;
extern s32 gFreezeRadius;
extern SVECTOR gFreezeCenter;
extern u16 gPieceSpeed;
extern u16 gPieceGravity;
extern CVECTOR gMeshColor;
extern u16 gMeshTPageAdd;
extern u16 gMeshClutAdd;
extern s32 *gMeshOt;
s32 memShrink(s32, s32);
void piecesDraw(Ob *, u16, u16, s32);
void pieceMakeQuad(SVECTOR *, SVECTOR *, SVECTOR *, SVECTOR *, s8 *, s8 *, s8 *, s8 *, u32, u32);

void piecesFree(Ob *pieces);
void rotatePoint(SVec3 *p, SVec3 *c, s16 angle, s16 axis);
void pieceDrawTri(Ob *o, Sh *s, s32 *ot);
void pieceDrawQuad(Ob *o, Sh2 *s, s32 *ot);
s32 pieceNext(void);
s32 piecesFromActor(Actor *actor, s32 top);
void piecesFromParts(Actor *actor, s32 unusedArg);
void piecesFromTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void pieceMakeTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *d, CVECTOR *e, CVECTOR *f, u32 uv, u16 t);
void piecesFromQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void commandFreez();
void commandPExplode(EffectMsg *msg);
void programStart(void);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *v, CVECTOR *c);
void actorDrawShaded(Actor *actor, u32 *ot);
void drawParts(Actor *actor, u32 *ot);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim3 *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim4 *p);
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_FREEZ/EFC_P_EXPLODE run the effects, others go to the
 * default handler. Modes 0, EFC_FREEZ, EFC_P_EXPLODE, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_FREEZ:
        commandFreez(msg);
        break;
    case EFC_P_EXPLODE:
        commandPExplode(msg);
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

/* Give back the memory of the pieces. */
void piecesFree(Ob *pieces) {
    memFree(pieces->t);
    memFree(pieces);
}

/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void rotatePoint(SVec3 *p, SVec3 *c, s16 angle, s16 axis) {
    SVec3 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos(angle) - d.vz * rsin(angle)) >> 12;
        p->vz = (d.vy * rsin(angle) + d.vz * rcos(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin(angle) + d.vx * rcos(angle)) >> 12;
        p->vz = (d.vz * rcos(angle) - d.vx * rsin(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos(angle) - d.vy * rsin(angle)) >> 12;
        p->vy = (d.vx * rsin(angle) + d.vy * rcos(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

/* Move, turn and draw the pieces: speed is the part of their speed that they fly with (4096 = all). */
void piecesDraw(Ob *h, u16 a, u16 g, s32 a3) {
    SVec3 d, c;
    Tr *t = h->t;
    u32 i;

    for (i = 0; i < h->n; i++) {
        t->time += gFrames;
        d.vx = t->speedX * gFrames;
        d.vy = t->speedY * gFrames;
        d.vz = t->speedZ * gFrames;
        d.vx = (d.vx * *&a) >> 12;
        d.vy = (d.vy * *&a) >> 12;
        d.vz = (d.vz * *&a) >> 12;
        d.vy += *&g * gFrames;
        t->v0.vx += d.vx;
        t->v0.vy += d.vy;
        t->v0.vz += d.vz;
        t->v1.vx += d.vx;
        t->v1.vy += d.vy;
        t->v1.vz += d.vz;
        t->v2.vx += d.vx;
        t->v2.vy += d.vy;
        t->v2.vz += d.vz;
        c.vx = t->v0.vx + t->v1.vx + t->v2.vx;
        c.vy = t->v0.vy + t->v1.vy + t->v2.vy;
        c.vz = t->v0.vz + t->v1.vz + t->v2.vz;
        if (t->ncorners == 3) {
            c.vx /= 3;
            c.vy /= 3;
            c.vz /= 3;
            rotatePoint(&t->v0, &c, gFrames * 100, t->axis);
            rotatePoint(&t->v1, &c, gFrames * 100, t->axis);
            rotatePoint(&t->v2, &c, gFrames * 100, t->axis);
            pieceDrawTri(h, (Sh *)t, (s32 *)a3);
        } else {
            t->v3.vx += d.vx;
            t->v3.vy += d.vy;
            t->v3.vz += d.vz;
            c.vx += t->v3.vx;
            c.vy += t->v3.vy;
            c.vz += t->v3.vz;
            c.vx >>= 2;
            c.vy >>= 2;
            c.vz >>= 2;
            rotatePoint(&t->v0, &c, gFrames * 100, t->axis);
            rotatePoint(&t->v1, &c, gFrames * 100, t->axis);
            rotatePoint(&t->v2, &c, gFrames * 100, t->axis);
            rotatePoint(&t->v3, &c, gFrames * 100, t->axis);
            pieceDrawQuad(h, (Sh2 *)t, (s32 *)a3);
        }
        t++;
    }
}

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

/* Draw a piece with three corners. */
void pieceDrawTri(Ob *o, Sh *s, s32 *ot) {
    s32 flg, otz;
    Pk *p;
    Pk *q = (Pk *)gPacket;

    p = q;
    gPacket = (u8 *)q + 0x20;
    gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3((u8 *)q + 8, (u8 *)q + 0x10, (u8 *)q + 0x18);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz < 0) {
            otz = 0;
        }
        if (otz >= 0x1000) {
            otz = 0xFFF;
        }
        p->u0 = s->uv0;
        *(u32 *)&p->u1 = s->uv1;
        p->u2 = s->uv2;
        p->col = o->c;
        p->len = 7;
        p->col.cd = 0x26;
        p->tp = (p->tp & 0xFF9F) | 0x20;
        AddPrim(&ot[otz], p);
    }
}

/* Draw a piece with four corners. */
void pieceDrawQuad(Ob *o, Sh2 *s, s32 *ot) {
    s32 flg, otz;
    Pk2 *p;
    Pk2 *q = (Pk2 *)gPacket;

    p = q;
    gPacket = (u8 *)q + 0x28;
    gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3((u8 *)q + 8, (u8 *)q + 0x10, (u8 *)q + 0x18);
        gte_ldv0(&s->v[3]);
        gte_rtps();
        gte_stsxy((u8 *)q + 0x20);
        gte_avsz4();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz < 0) {
            otz = 0;
        }
        if (otz >= 0x1000) {
            otz = 0xFFF;
        }
        p->u0 = s->uv0;
        *(u32 *)&p->u1 = s->uv1;
        p->u2 = s->uv2;
        p->u3 = s->uv3;
        p->col = o->c;
        p->len = 9;
        p->col.cd = 0x2E;
        p->tp = (p->tp & 0xFF9F) | 0x20;
        AddPrim(&ot[otz], p);
    }
}

/* The next free piece of the list. */
s32 pieceNext(void) {
    s32 r = gPieceNext;
    gPieceCount++;
    gPieceNext = r + 0x30;
    return r;
}

/* Make a list of loose pieces out of all polygons of an actor. */
s32 piecesFromActor(Actor *actor, s32 top) {
    s32 pieces;
    s32 n;
    int listOffset;
    pieces = (s32)memAlloc(0x10, top, 6);
    *((s32 *) (pieces + 4)) = (s32)memAlloc(0x1D4C0, top, 6);
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    listOffset = 4;
    actorSkin(actor, gVertBuffer, gDepthBuffer);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    gPieceNext = *((s32 *) (pieces + 4));
    gPieceCount = 0;
    gPiecesMade = pieces;
    if (1) {
        ((void (*)())piecesFromParts)(actor);
        n = gPieceCount;
        *((s32 *) pieces) = (s32) gPieceCount;
        memShrink(*((s32 *) (pieces + listOffset)), n * 0x30);
    }
    return pieces;
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void piecesFromParts(Actor *actor, s32 unusedArg) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *verts, *normals;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    verts = gVertBuffer;
    nparts = *actor->model->meshes;
    normals = gDepthBuffer;
    for (i = 0; i < nparts; i++) {
        gPieceColor = actor->colors[i];
        gPieceColor.r = gPieceColor.r * actor->color.r / 128;
        gPieceColor.g = gPieceColor.g * actor->color.g / 128;
        gPieceColor.b = gPieceColor.b * actor->color.b / 128;
        *(s16 *)gPieceClut = actor->clut;
        *(s16 *)gPieceTPage = actor->tpage & 0xFF9F;
        cd = gPieceColor.cd;
        gPieceColor.cd = cd & 0xF2;
        *(s16 *)gPieceTPage |= (cd & 0xC) << 3;
        if (actor->flags & 2) {
            gPieceColor.cd |= 2;
        }
        if (actor->flags & 0x100) {
            gPieceColor.cd |= 1;
        }
        if (actor->flags & 0x20) {
            gPieceColor.cd |= 0x20;
        }
        if (actor->flags & 0x40) {
            gPieceColor.cd |= 0x40;
        }
        if (actor->flags & 0x80) {
            gPieceColor.cd |= 0x80;
        }
        actorMeshPrims(actor, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(gPieceColor.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    piecesFromTris(verts, normals, p->a, (Prim *)p->b);
                    break;
                case 0x2C:
                    piecesFromQuads(verts, normals, p->a, (Prim2 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void piecesFromTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p) {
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
        gPieceClutAdd = f0;
        gPieceTPageAdd[0] = f1;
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
        pieceMakeTri(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

/* Make a piece with three corners. */
void pieceMakeTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *d, CVECTOR *e, CVECTOR *f, u32 uv, u16 t) {
    Tr2 *p = (Tr2 *)pieceNext();

    p->v[0] = *a;
    p->v[1] = *b;
    p->v[2] = *c;
    p->ncorners = 3;
    p->uv01[0].w = (uv & 0xFFFF) | ((gPieceClut[0] + ((s16)gPieceClutAdd << 6)) << 16);
    {
        s32 v = (gPieceTPage[0] + (s16)*(u16 *)gPieceTPageAdd) << 16;
        p->uv2.h = t;
        p->uv01[1].w = (uv >> 16) | v;
    }
    if (gPieceColor.cd & 0x60) {
        p->uv01[0].b.u = (s8)d->r - 0x80;
        p->uv01[0].b.v = (s8)d->g - 0x80;
        p->uv01[1].b.u = (s8)e->r - 0x80;
        p->uv01[1].b.v = (s8)e->g - 0x80;
        p->uv2.b[0] = (s8)f->r - 0x80;
        p->uv2.b[1] = (s8)f->g - 0x80;
        p->uv01[1].b.h = ((gPieceColor.cd & 0xC) << 3) | 0x97;
        p->uv01[0].b.h = 0x3890;
    }
    p->speedX = ((s8)d->r + (s8)e->r + (s8)f->r) / 3;
    p->speedY = ((s8)d->g + (s8)e->g + (s8)f->g) / 3;
    p->speedZ = ((s8)d->b + (s8)e->b + (s8)f->b) / 3;
    p->speedX = p->speedX * (rand() % 1024 + 0xC00) >> 12;
    p->speedY = p->speedY * (rand() % 1024 + 0xC00) >> 12;
    p->speedZ = p->speedZ * (rand() % 1024 + 0xC00) >> 12;
    p->v[2].pad = rand() % 3;
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void piecesFromQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p) {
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
        gPieceClutAdd = f0;
        gPieceTPageAdd[0] = f1;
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
        pieceMakeQuad(&v0, &v1, &v2, &v3, (s8 *)&c0, (s8 *)&c1, (s8 *)&c2, (s8 *)&c3, col, col2);
        p++;
    }
}

/* Make a piece with four corners. */
void pieceMakeQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s8 *e, s8 *f, s8 *g, s8 *h, u32 m, u32 n) {
    s32 pad[4];
    Pt *p;

    p = (Pt *)pieceNext();
    p->a = *a;
    p->b = *b;
    *(SVECTOR *)&p->cx = *c;
    p->d = *d;
    p->ncorners = 4;
    *&p->uv0 = (m & 0xFFFF) | (((u16)*(s16 *)gPieceClut + ((s16)gPieceClutAdd << 6)) << 16);
    p->uv1 = (m >> 16) | ((gPieceTPage[0] + gPieceTPageAdd[0]) << 16);
    p->uv2 = n;
    p->uv3 = n >> 16;
    if (gPieceColor.cd & 0x60) {
        ((u8 *)&p->uv0)[0] = e[0] - 0x80;
        ((u8 *)&p->uv0)[1] = e[1] - 0x80;
        ((u8 *)&p->uv1)[0] = f[0] - 0x80;
        ((u8 *)&p->uv1)[1] = f[1] - 0x80;
        ((u8 *)&p->uv2)[0] = g[0] - 0x80;
        ((u8 *)&p->uv2)[1] = g[1] - 0x80;
        ((u8 *)&p->uv3)[0] = h[0] - 0x80;
        ((u8 *)&p->uv3)[1] = h[1] - 0x80;
        ((u16 *)&p->uv1)[1] = ((gPieceColor.cd & 0xC) << 3) | 0x97;
        ((u16 *)&p->uv0)[1] = 0x3890;
    }
    p->speedX = (e[0] + f[0] + g[0] + h[0]) >> 2;
    p->speedY = (e[1] + f[1] + g[1] + h[1]) >> 2;
    p->speedZ = (e[2] + f[2] + g[2] + h[2]) >> 2;
    p->speedX = p->speedX * (rand() % 0x400 + 0xC00) >> 12;
    p->speedY = p->speedY * (rand() % 0x400 + 0xC00) >> 12;
    p->speedZ = p->speedZ * (rand() % 0x400 + 0xC00) >> 12;
    p->axis = rand() % 3;
}

/* Command FREEZ: the target begins to freeze. */
void commandFreez() {
    gCommandNow = 0x180;
}

/* Command P_EXPLODE: break the frozen target into pieces. */
void commandPExplode(EffectMsg *msg) {
    gCommandNow = 0x181;
    gPieceSpeed = msg->u[4];
    gPieceGravity = msg->u[5];
    actorUpdateMotion(gWhoActor);
    actorSetFlags(gWhoActor, 0x20);
    gPieces = (Ob *)piecesFromActor(gWhoActor, 1);
    actorClearFlags(gWhoActor, 0x20);
    *(s32 *)((u8 *)gPieces + 8) = 0x646464;
}

/* Start: the freezing begins at point 9 of the target; add the commands and start the scripts. */
void programStart(void) {
    s32 v[4];
    BattleChar *p, *q;
    gFreezeTime = 0;
    p = lookupTarget(0);
    gWho = p;
    gWhoActor = p->actor;
    actorBoneMatrices(gWhoActor);
    actorWorldMatrices(gWhoActor);
    actorGetPointPos(gWhoActor, 9, (VECTOR *)v);
    gFreezeCenter.vx = v[0];
    gFreezeCenter.vy = 0;
    gFreezeCenter.vz = v[2];
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    q = lookupCaster(0);
    gWho = q;
    q->motion = 0x80;
    scriptStart(q->actor, 0x80, q->partner);
    semaphoreUp();
}

/* Every frame: draw the target, which freezes from one point on, or its pieces once it has burst. */
void programFrame(void) {
    Mt m = gIdentity;
    s32 t;

    gEffectTime += gFrames;
    if (gCommandNow == 0x180) {
        gFreezeTime += gFrames;
        gFreezeRadius = (gFreezeTime << 3) * 9000 >> 12;
    }
    actorClearFlags(gWhoActor, ACTOR_HIDDEN);
    gActorCamera = gCameraMatrix;
    if (gCommandNow == 0x180) {
        actorSetMotionSpeed(gWhoActor, 0);
    } else {
        s32 k = gFrames;
        actorSetMotionSpeed(gWhoActor, k << 6);
    }
    if (gCommandNow == 0x181) {
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        if (gPieces->c.r - gFrames * 2 < 0) {
            *(s32 *)&gPieces->c.r = 0;
        } else {
            gPieces->c.r -= gFrames * 2;
            gPieces->c.g -= gFrames * 2;
            gPieces->c.b -= gFrames * 2;
        }
        piecesDraw(gPieces, gPieceSpeed, gPieceGravity, (s32)gOt);
        actorClearFlags(gWhoActor, ACTOR_HIDDEN);
    } else {
        actorUpdateMotion(gWhoActor);
        gParentMatrix = 0;
        actorSetFlags(gWhoActor, 0x40);
        actorDrawShaded(gWhoActor, gOt);
        actorClearFlags(gWhoActor, 0x40);
        actorSetFlags(gWhoActor, ACTOR_HIDDEN);
    }
    gUnused93F4 += gFrames;
}

/* End: show the target again and give back the memory of the pieces. */
void programEnd(void) {
    actorClearFlags(gWhoActor, ACTOR_HIDDEN);
    if (gPieces != 0) {
        piecesFree(gPieces);
    }
    toolsRemoveCommands(gEffectCommands);
}

/* Shade a vertex by its distance from the centre. */
void vertexColor(SVECTOR *v, CVECTOR *c) {
    SVECTOR d;
    s32 r, k;

    d.vy = gFreezeCenter.vy - v->vy;
    d.vz = gFreezeCenter.vz - v->vz;
    r = d.vy * d.vy + d.vz * d.vz;
    r = SquareRoot0(r);
    if (r < gFreezeRadius / 2) {
        k = 100;
    } else {
        k = (r < gFreezeRadius) ? 64 : 0;
    }
    c->r = k;
    c->g = k;
    c->b = k;
}

/* Draw an actor with the drawParts of this effect, which colors the vertices one by one. */
void actorDrawShaded(Actor *actor, u32 *ot) {
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorGetBox(actor, &actor->min, &actor->max);
    shadowDraw(actor, ot);
    actorSkin(actor, gVertBuffer, gDepthBuffer);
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
                    drawTris(verts, normals, p->a, (Prim3 *)p->b);
                    break;
                case 0x2C:
                    drawQuads(verts, normals, p->a, (Prim4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim3 *p) {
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

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsz3c(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

/* Draw one textured triangle; vertexColor gives the colors of its corners. */
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2) {
    s32 sz[4];
    s32 flg, otz;
    Pk3 *p;

    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    if (otz <= 0) return;
    if (flg < 0) return;
    p = (Pk3 *)gPacket;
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
        p->uv0.u = (s8)n0->r - 0x80;
        p->uv0.v = (s8)n0->g - 0x80;
        p->uv1.u = (s8)n1->r - 0x80;
        p->uv1.v = (s8)n1->g - 0x80;
        p->uv2.u = (s8)n2->r - 0x80;
        p->uv2.v = (s8)n2->g - 0x80;
        if (!(gMeshColor.cd & 0x80)) {
            p->uv1.c = ((gMeshColor.cd & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3890;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&gMeshOt[otz], p);
            p = (Pk3 *)gPacket;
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
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim4 *p) {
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
    Pk4 *p;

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
    p = (Pk4 *)gPacket;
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
        p->uv0.u = (s8)n0->r - 0x80;
        p->uv0.v = (s8)n0->g - 0x80;
        p->uv1.u = (s8)n1->r - 0x80;
        p->uv1.v = (s8)n1->g - 0x80;
        p->uv2.u = (s8)n2->r - 0x80;
        p->uv2.v = (s8)n2->g - 0x80;
        p->uv3.u = (s8)n3->r - 0x80;
        p->uv3.v = (s8)n3->g - 0x80;
        if (!(gMeshColor.cd & 0x80)) {
            p->uv1.c = ((gMeshColor.cd & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3890;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&gMeshOt[otz], p);
            p = (Pk4 *)gPacket;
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
