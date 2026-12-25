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
} Piece;
typedef struct {
    u32 n;
    Piece *t;
    CVECTOR c;
} Pieces;
typedef struct {
    SVECTOR v[4];
    u32 uv0, uv1;
    u16 uv2, uv3;
} PieceCorners;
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
} PolyFT4;
typedef struct {
    s32 col;
    u32 a, b;
} FaceFT3;
typedef struct {
    SVECTOR v[4];
    union { struct { u8 u; u8 v; u16 h; } b; u32 w; } uv01[2];
    union { s16 h; u8 b[2]; } uv2;
    s16 uv3;              /* 0x2A */
    s8 speedX, speedY, speedZ, ncorners; /* 0x2C */
} PieceTri;
typedef struct {
    s32 col, col2;
    u32 b, a;
} FaceFT4;
typedef struct {
    u8 u, v;
    u16 c;
} Uv;
typedef struct {
    SVECTOR a;
    SVECTOR b;
    s16 cx, cy, cz, axis; /* 0x10 */
    SVECTOR d;
    Uv uv0, uv1;         /* 0x20 */
    u8 u2, v2, u3, v3;    /* 0x28 */
    s8 speedX, speedY, speedZ;  /* 0x2C */
    u8 ncorners;          /* 0x2F */
} PieceQuad;
typedef struct {
    s32 w[8];
} MatrixWords;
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
} PolyGT3;
typedef struct {
    s16 x, y;
} Point;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    Point x0;
    Uv uv0;
    CVECTOR c1;
    Point x1;
    Uv uv1;
    CVECTOR c2;
    Point x2;
    Uv uv2;
    CVECTOR c3;
    s32 x3;
    Uv uv3;
} PolyGT4;

extern s32 gDepthShift;
extern s32 gParentMatrix;
extern MatrixWords gIdentity;
extern u8 gEffectCommands[];
extern s32 gFreezeTime;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern Pieces *gPieces;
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
void piecesDraw(Pieces *, u16, u16, s32);
void pieceMakeQuad(SVECTOR *, SVECTOR *, SVECTOR *, SVECTOR *, s8 *, s8 *, s8 *, s8 *, u32, u32);

void piecesFree(Pieces *pieces);
void rotatePoint(SVec3 *point, SVec3 *center, s16 angle, s16 axis);
void pieceDrawTri(Pieces *pieces, PieceCorners *corners, s32 *ot);
void pieceDrawQuad(Pieces *pieces, PieceCorners *corners, s32 *ot);
s32 pieceNext(void);
s32 piecesFromActor(Actor *actor, s32 top);
void piecesFromParts(Actor *actor, s32 unusedArg);
void piecesFromTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces);
void pieceMakeTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2);
void piecesFromQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces);
void commandFreez();
void commandPExplode(EffectMsg *msg);
void programStart(void);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *pos, CVECTOR *out);
void actorDrawShaded(Actor *actor, u32 *ot);
void drawParts(Actor *actor, u32 *ot);
void drawTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces);
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces);
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23);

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
void piecesFree(Pieces *pieces) {
    memFree(pieces->t);
    memFree(pieces);
}

/* Rotate a point about center by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void rotatePoint(SVec3 *point, SVec3 *center, s16 angle, s16 axis) {
    SVec3 way;

    way.vx = point->vx - center->vx;
    way.vy = point->vy - center->vy;
    way.vz = point->vz - center->vz;
    switch (axis) {
    case 0:
        point->vy = (way.vy * rcos(angle) - way.vz * rsin(angle)) >> 12;
        point->vz = (way.vy * rsin(angle) + way.vz * rcos(angle)) >> 12;
        point->vx = way.vx;
        break;
    case 1:
        point->vx = (way.vz * rsin(angle) + way.vx * rcos(angle)) >> 12;
        point->vz = (way.vz * rcos(angle) - way.vx * rsin(angle)) >> 12;
        point->vy = way.vy;
        break;
    case 2:
        point->vx = (way.vx * rcos(angle) - way.vy * rsin(angle)) >> 12;
        point->vy = (way.vx * rsin(angle) + way.vy * rcos(angle)) >> 12;
        point->vz = way.vz;
        break;
    }
    point->vx += center->vx;
    point->vy += center->vy;
    point->vz += center->vz;
}

/* Move, turn and draw the pieces: speed is the part of their speed that they fly with (4096 = all). */
void piecesDraw(Pieces *h, u16 speed, u16 gravity, s32 ot) {
    SVec3 step, center;
    Piece *t = h->t;
    u32 i;

    for (i = 0; i < h->n; i++) {
        t->time += gFrames;
        step.vx = t->speedX * gFrames;
        step.vy = t->speedY * gFrames;
        step.vz = t->speedZ * gFrames;
        step.vx = (step.vx * *&speed) >> 12;
        step.vy = (step.vy * *&speed) >> 12;
        step.vz = (step.vz * *&speed) >> 12;
        step.vy += *&gravity * gFrames;
        t->v0.vx += step.vx;
        t->v0.vy += step.vy;
        t->v0.vz += step.vz;
        t->v1.vx += step.vx;
        t->v1.vy += step.vy;
        t->v1.vz += step.vz;
        t->v2.vx += step.vx;
        t->v2.vy += step.vy;
        t->v2.vz += step.vz;
        center.vx = t->v0.vx + t->v1.vx + t->v2.vx;
        center.vy = t->v0.vy + t->v1.vy + t->v2.vy;
        center.vz = t->v0.vz + t->v1.vz + t->v2.vz;
        if (t->ncorners == 3) {
            center.vx /= 3;
            center.vy /= 3;
            center.vz /= 3;
            rotatePoint(&t->v0, &center, gFrames * 100, t->axis);
            rotatePoint(&t->v1, &center, gFrames * 100, t->axis);
            rotatePoint(&t->v2, &center, gFrames * 100, t->axis);
            pieceDrawTri(h, (PieceCorners *)t, (s32 *)ot);
        } else {
            t->v3.vx += step.vx;
            t->v3.vy += step.vy;
            t->v3.vz += step.vz;
            center.vx += t->v3.vx;
            center.vy += t->v3.vy;
            center.vz += t->v3.vz;
            center.vx >>= 2;
            center.vy >>= 2;
            center.vz >>= 2;
            rotatePoint(&t->v0, &center, gFrames * 100, t->axis);
            rotatePoint(&t->v1, &center, gFrames * 100, t->axis);
            rotatePoint(&t->v2, &center, gFrames * 100, t->axis);
            rotatePoint(&t->v3, &center, gFrames * 100, t->axis);
            pieceDrawQuad(h, (PieceCorners *)t, (s32 *)ot);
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
void pieceDrawTri(Pieces *pieces, PieceCorners *corners, s32 *ot) {
    s32 flg, otz;
    PolyFT4 *poly;
    PolyFT4 *firstPoly = (PolyFT4 *)gPacket;

    poly = firstPoly;
    gPacket = (u8 *)firstPoly + 0x20;
    gte_ldv3(&corners->v[0], &corners->v[1], &corners->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3(&firstPoly->x0, &firstPoly->x1, &firstPoly->x2);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz < 0) {
            otz = 0;
        }
        if (otz >= 0x1000) {
            otz = 0xFFF;
        }
        poly->u0 = corners->uv0;
        *(u32 *)&poly->u1 = corners->uv1;
        poly->u2 = corners->uv2;
        poly->col = pieces->c;
        poly->len = 7;
        poly->col.cd = 0x26;
        poly->tp = (poly->tp & 0xFF9F) | 0x20;
        AddPrim(&ot[otz], poly);
    }
}

/* Draw a piece with four corners. */
void pieceDrawQuad(Pieces *pieces, PieceCorners *corners, s32 *ot) {
    s32 flg, otz;
    PolyFT4 *poly;
    PolyFT4 *firstPoly = (PolyFT4 *)gPacket;

    poly = firstPoly;
    gPacket = (u8 *)(firstPoly + 1);
    gte_ldv3(&corners->v[0], &corners->v[1], &corners->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3(&firstPoly->x0, &firstPoly->x1, &firstPoly->x2);
        gte_ldv0(&corners->v[3]);
        gte_rtps();
        gte_stsxy(&firstPoly->x3);
        gte_avsz4();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        if (otz < 0) {
            otz = 0;
        }
        if (otz >= 0x1000) {
            otz = 0xFFF;
        }
        poly->u0 = corners->uv0;
        *(u32 *)&poly->u1 = corners->uv1;
        poly->u2 = corners->uv2;
        poly->u3 = corners->uv3;
        poly->col = pieces->c;
        poly->len = 9;
        poly->col.cd = 0x2E;
        poly->tp = (poly->tp & 0xFF9F) | 0x20;
        AddPrim(&ot[otz], poly);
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
    u8 code;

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
        code = gPieceColor.cd;
        gPieceColor.cd = code & 0xF2;
        *(s16 *)gPieceTPage |= (code & 0xC) << 3;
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
                    piecesFromTris(verts, normals, p->a, (FaceFT3 *)p->b);
                    break;
                case 0x2C:
                    piecesFromQuads(verts, normals, p->a, (FaceFT4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void piecesFromTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR normal0, normal1, normal2;
    SVECTOR *vert;
    s32 pos;
    SVECTOR *slot0, *slot1, *slot2;
    s32 n;
    u32 word0, word1;
    s32 k, col;
    s16 offset0, offset1, offset2;
    u16 tex, cur;
    u16 clutAdd, tpageAdd;
    s16 index0, index1, index2;

    pos = 0;
    n = count;
    word1 = faces[0].b;
    word0 = faces[0].a;
    index2 = word0 >> 16;
    tex = word0;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    index0 = (s16)word1 >> 1;
    index1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        gPieceClutAdd = clutAdd;
        gPieceTPageAdd[0] = tpageAdd;
        cur = tex;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (index0)) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            index2 = word0 >> 16;
            tex = word0;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            index0 = (s16)word1 >> 1;
            index1 = (s16)(word1 >> 16) >> 1;
        }
        slot0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        offset0 = v0.pad;
        col = faces->col;
        offset1 = v1.pad;
        offset2 = v2.pad;
        normal0 = *(CVECTOR *)((u8 *)normals + (offset0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (offset1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (offset2 >> 1));
        pieceMakeTri(&v0, &v1, &v2, &normal0, &normal1, &normal2, col, cur);
        faces++;
    }
}

/* Make a piece with three corners. */
void pieceMakeTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2) {
    PieceTri *piece = (PieceTri *)pieceNext();

    piece->v[0] = *vert0;
    piece->v[1] = *vert1;
    piece->v[2] = *vert2;
    piece->ncorners = 3;
    piece->uv01[0].w = (uv01 & 0xFFFF) | ((gPieceClut[0] + ((s16)gPieceClutAdd << 6)) << 16);
    {
        s32 v = (gPieceTPage[0] + (s16)*(u16 *)gPieceTPageAdd) << 16;
        piece->uv2.h = uv2;
        piece->uv01[1].w = (uv01 >> 16) | v;
    }
    if (gPieceColor.cd & 0x60) {
        piece->uv01[0].b.u = (s8)normal0->r - 0x80;
        piece->uv01[0].b.v = (s8)normal0->g - 0x80;
        piece->uv01[1].b.u = (s8)normal1->r - 0x80;
        piece->uv01[1].b.v = (s8)normal1->g - 0x80;
        piece->uv2.b[0] = (s8)normal2->r - 0x80;
        piece->uv2.b[1] = (s8)normal2->g - 0x80;
        piece->uv01[1].b.h = ((gPieceColor.cd & 0xC) << 3) | 0x97;
        piece->uv01[0].b.h = 0x3890;
    }
    piece->speedX = ((s8)normal0->r + (s8)normal1->r + (s8)normal2->r) / 3;
    piece->speedY = ((s8)normal0->g + (s8)normal1->g + (s8)normal2->g) / 3;
    piece->speedZ = ((s8)normal0->b + (s8)normal1->b + (s8)normal2->b) / 3;
    piece->speedX = piece->speedX * (rand() % 1024 + 0xC00) >> 12;
    piece->speedY = piece->speedY * (rand() % 1024 + 0xC00) >> 12;
    piece->speedZ = piece->speedZ * (rand() % 1024 + 0xC00) >> 12;
    piece->v[2].pad = rand() % 3;
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void piecesFromQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR normal0, normal1, normal2, normal3;
    SVECTOR *vert;
    SVECTOR *slot0, *slot1, *slot2, *slot3;
    s32 pos, n, k, col, col2;
    u32 word0, word1;
    u16 clutAdd, tpageAdd;
    s16 next0, next1, next2, next3, index0, index1, index2, index3;

    pos = 0;
    n = count;
    word1 = faces[0].b;
    word0 = faces[0].a;
    next2 = word0;
    next3 = word0 >> 16;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    next0 = (s16)word1 >> 1;
    next1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        index0 = next0;
        index1 = next1;
        index2 = next2;
        index3 = next3;
        gPieceClutAdd = clutAdd;
        gPieceTPageAdd[0] = tpageAdd;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + index0) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (index3 < 0) {
            k = index3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index3);
            vert->pad = index3;
            v3 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            next2 = word0;
            next3 = word0 >> 16;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            next0 = (s16)word1 >> 1;
            next1 = (s16)(word1 >> 16) >> 1;
        }
        slot0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        slot3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        *slot3 = v3;
        pos += 32;
        n--;
        col2 = faces->col2;
        index0 = v0.pad;
        index1 = v1.pad;
        index2 = v2.pad;
        index3 = v3.pad;
        col = faces->col;
        normal0 = *(CVECTOR *)((u8 *)normals + (index0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (index1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (index2 >> 1));
        normal3 = *(CVECTOR *)((u8 *)normals + (index3 >> 1));
        pieceMakeQuad(&v0, &v1, &v2, &v3, (s8 *)&normal0, (s8 *)&normal1, (s8 *)&normal2, (s8 *)&normal3, col, col2);
        faces++;
    }
}

/* Make a piece with four corners. */
void pieceMakeQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, s8 *normal0, s8 *normal1, s8 *normal2, s8 *normal3, u32 uv01, u32 uv23) {
    s32 pad[4];
    PieceQuad *quad;

    quad = (PieceQuad *)pieceNext();
    quad->a = *vert0;
    quad->b = *vert1;
    *(SVECTOR *)&quad->cx = *vert2;
    quad->d = *vert3;
    quad->ncorners = 4;
    *(u32 *)&quad->uv0 = (uv01 & 0xFFFF) | (((u16)*(s16 *)gPieceClut + ((s16)gPieceClutAdd << 6)) << 16);
    *(u32 *)&quad->uv1 = (uv01 >> 16) | ((gPieceTPage[0] + gPieceTPageAdd[0]) << 16);
    *(u16 *)&quad->u2 = uv23;
    *(u16 *)&quad->u3 = uv23 >> 16;
    if (gPieceColor.cd & 0x60) {
        quad->uv0.u = normal0[0] - 0x80;
        quad->uv0.v = normal0[1] - 0x80;
        quad->uv1.u = normal1[0] - 0x80;
        quad->uv1.v = normal1[1] - 0x80;
        quad->u2 = normal2[0] - 0x80;
        quad->v2 = normal2[1] - 0x80;
        quad->u3 = normal3[0] - 0x80;
        quad->v3 = normal3[1] - 0x80;
        quad->uv1.c = ((gPieceColor.cd & 0xC) << 3) | 0x97;
        quad->uv0.c = 0x3890;
    }
    quad->speedX = (normal0[0] + normal1[0] + normal2[0] + normal3[0]) >> 2;
    quad->speedY = (normal0[1] + normal1[1] + normal2[1] + normal3[1]) >> 2;
    quad->speedZ = (normal0[2] + normal1[2] + normal2[2] + normal3[2]) >> 2;
    quad->speedX = quad->speedX * (rand() % 0x400 + 0xC00) >> 12;
    quad->speedY = quad->speedY * (rand() % 0x400 + 0xC00) >> 12;
    quad->speedZ = quad->speedZ * (rand() % 0x400 + 0xC00) >> 12;
    quad->axis = rand() % 3;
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
    gPieces = (Pieces *)piecesFromActor(gWhoActor, 1);
    actorClearFlags(gWhoActor, 0x20);
    *(s32 *)((u8 *)gPieces + 8) = 0x646464;
}

/* Start: the freezing begins at point 9 of the target; add the commands and start the scripts. */
void programStart(void) {
    s32 v[4];
    BattleChar *target, *caster;
    gFreezeTime = 0;
    target = lookupTarget(0);
    gWho = target;
    gWhoActor = target->actor;
    actorBoneMatrices(gWhoActor);
    actorWorldMatrices(gWhoActor);
    actorGetPointPos(gWhoActor, 9, (VECTOR *)v);
    gFreezeCenter.vx = v[0];
    gFreezeCenter.vy = 0;
    gFreezeCenter.vz = v[2];
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    caster = lookupCaster(0);
    gWho = caster;
    caster->motion = 0x80;
    scriptStart(caster->actor, 0x80, caster->partner);
    semaphoreUp();
}

/* Every frame: draw the target, which freezes from one point on, or its pieces once it has burst. */
void programFrame(void) {
    MatrixWords identity = gIdentity;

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
void vertexColor(SVECTOR *pos, CVECTOR *out) {
    SVECTOR delta;
    s32 r, k;

    delta.vy = gFreezeCenter.vy - pos->vy;
    delta.vz = gFreezeCenter.vz - pos->vz;
    r = delta.vy * delta.vy + delta.vz * delta.vz;
    r = SquareRoot0(r);
    if (r < gFreezeRadius / 2) {
        k = 100;
    } else {
        k = (r < gFreezeRadius) ? 64 : 0;
    }
    out->r = k;
    out->g = k;
    out->b = k;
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
    u8 code;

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
        code = gMeshColor.cd;
        gMeshColor.cd = code & 0xF2;
        gMeshColor.cd |= 4;
        gMeshTPage |= (code & 0xC) << 3;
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
                    drawTris(verts, normals, p->a, (FaceFT3 *)p->b);
                    break;
                case 0x2C:
                    drawQuads(verts, normals, p->a, (FaceFT4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR normal0, normal1, normal2;
    SVECTOR *vert;
    s32 pos;
    SVECTOR *slot0, *slot1, *slot2;
    s32 n;
    u32 word0, word1;
    s32 k, col;
    s16 offset0, offset1, offset2;
    u16 tex, cur;
    u16 clutAdd, tpageAdd;
    s16 index0, index1, index2;

    pos = 0;
    n = count;
    word1 = faces[0].b;
    word0 = faces[0].a;
    index2 = word0 >> 16;
    tex = word0;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    index0 = (s16)word1 >> 1;
    index1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        gMeshClutAdd = clutAdd;
        gMeshTPageAdd = tpageAdd;
        cur = tex;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (index0)) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            index2 = word0 >> 16;
            tex = word0;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            index0 = (s16)word1 >> 1;
            index1 = (s16)(word1 >> 16) >> 1;
        }
        slot0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        offset0 = v0.pad;
        col = faces->col;
        offset1 = v1.pad;
        offset2 = v2.pad;
        normal0 = *(CVECTOR *)((u8 *)normals + (offset0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (offset1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (offset2 >> 1));
        drawTri(&v0, &v1, &v2, &normal0, &normal1, &normal2, col, cur);
        faces++;
    }
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsz3c(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

/* Draw one textured triangle; vertexColor gives the colors of its corners. */
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2) {
    s32 depths[4];
    s32 flg, otz;
    PolyGT3 *poly;

    gte_ldv3(vert0, vert1, vert2);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    if (otz <= 0) return;
    if (flg < 0) return;
    poly = (PolyGT3 *)gPacket;
    gPacket = (u8 *)(poly + 1);
    gte_stopz(&otz);
    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(depths);
        otz = depths[0];
        if (depths[1] < otz) {
            otz = depths[1];
        }
        if (otz > depths[2]) {
            otz = depths[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    vertexColor(vert0, &poly->c0);
    vertexColor(vert1, &poly->c1);
    vertexColor(vert2, &poly->c2);
    poly->len = 9;
    poly->c0.cd = 0x34;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&poly->uv1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->uv2 = uv2;
    if (gMeshColor.cd & 0x60) {
        poly->uv0.u = (s8)normal0->r - 0x80;
        poly->uv0.v = (s8)normal0->g - 0x80;
        poly->uv1.u = (s8)normal1->r - 0x80;
        poly->uv1.v = (s8)normal1->g - 0x80;
        poly->uv2.u = (s8)normal2->r - 0x80;
        poly->uv2.v = (s8)normal2->g - 0x80;
        if (!(gMeshColor.cd & 0x80)) {
            poly->uv1.c = ((gMeshColor.cd & 0xC) << 3) | 0x97;
            poly->uv0.c = 0x3890;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(poly, 1);
            AddPrim(&gMeshOt[otz], poly);
            poly = (PolyGT3 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            poly->c0 = gMeshColor;
            poly->c1 = gMeshColor;
            poly->c2 = gMeshColor;
            poly->len = 9;
            poly->c0.cd = 0x34;
            if (gMeshColor.cd & 2) {
                SetSemiTrans(poly, 1);
            } else {
                SetSemiTrans(poly, 0);
            }
            *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
            *(u32 *)&poly->uv1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
            *(u16 *)&poly->uv2 = uv2;
        }
    }
    AddPrim(&gMeshOt[otz], poly);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR normal0, normal1, normal2, normal3;
    SVECTOR *vert;
    SVECTOR *slot0, *slot1, *slot2, *slot3;
    s32 pos, n, k, col, col2;
    u32 word0, word1;
    u16 clutAdd, tpageAdd;
    s16 next0, next1, next2, next3, index0, index1, index2, index3;

    pos = 0;
    n = count;
    word1 = faces[0].b;
    word0 = faces[0].a;
    next2 = word0;
    next3 = word0 >> 16;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    next0 = (s16)word1 >> 1;
    next1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        index0 = next0;
        index1 = next1;
        index2 = next2;
        index3 = next3;
        gMeshClutAdd = clutAdd;
        gMeshTPageAdd = tpageAdd;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + index0) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (index3 < 0) {
            k = index3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index3);
            vert->pad = index3;
            v3 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            next2 = word0;
            next3 = word0 >> 16;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            next0 = (s16)word1 >> 1;
            next1 = (s16)(word1 >> 16) >> 1;
        }
        slot0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        slot3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        *slot3 = v3;
        pos += 32;
        n--;
        col2 = faces->col2;
        index0 = v0.pad;
        index1 = v1.pad;
        index2 = v2.pad;
        index3 = v3.pad;
        col = faces->col;
        normal0 = *(CVECTOR *)((u8 *)normals + (index0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (index1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (index2 >> 1));
        normal3 = *(CVECTOR *)((u8 *)normals + (index3 >> 1));
        drawQuad(&v0, &v1, &v2, &v3, &normal0, &normal1, &normal2, &normal3, col, col2);
        faces++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

/* Draw one textured quad; vertexColor gives the colors of its corners. */
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23) {
    Point sxy[4];
    s32 depths[4];
    s32 flg, otz;
    PolyGT4 *poly;

    gte_ldv3(vert0, vert1, vert2);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3c(sxy);
    gte_ldv0(vert3);
    gte_rtps();
    if (otz <= 0) {
        gte_nclip();
        gte_stopz(&otz);
        if (otz >= 0) return;
    }
    gte_stflg(&flg);
    if (flg < 0) return;
    poly = (PolyGT4 *)gPacket;
    gPacket = (u8 *)(poly + 1);
    *(s32 *)&poly->x0 = *(s32 *)&sxy[0];
    *(s32 *)&poly->x1 = *(s32 *)&sxy[1];
    *(s32 *)&poly->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&poly->x3);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(depths);
        otz = depths[0];
        if (depths[1] < otz) {
            otz = depths[1];
        }
        if (otz > depths[2]) {
            otz = depths[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    if (otz >> (0xE - gDepthShift)) return;
    vertexColor(vert0, &poly->c0);
    vertexColor(vert1, &poly->c1);
    vertexColor(vert2, &poly->c2);
    vertexColor(vert3, &poly->c3);
    poly->len = 0xC;
    poly->c0.cd = 0x3C;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&poly->uv1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->uv2 = uv23;
    *(u16 *)&poly->uv3 = uv23 >> 16;
    if (gMeshColor.cd & 0x60) {
        poly->uv0.u = (s8)normal0->r - 0x80;
        poly->uv0.v = (s8)normal0->g - 0x80;
        poly->uv1.u = (s8)normal1->r - 0x80;
        poly->uv1.v = (s8)normal1->g - 0x80;
        poly->uv2.u = (s8)normal2->r - 0x80;
        poly->uv2.v = (s8)normal2->g - 0x80;
        poly->uv3.u = (s8)normal3->r - 0x80;
        poly->uv3.v = (s8)normal3->g - 0x80;
        if (!(gMeshColor.cd & 0x80)) {
            poly->uv1.c = ((gMeshColor.cd & 0xC) << 3) | 0x97;
            poly->uv0.c = 0x3890;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(poly, 1);
            AddPrim(&gMeshOt[otz], poly);
            poly = (PolyGT4 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            *(s32 *)&poly->x0 = *(s32 *)&sxy[0];
            *(s32 *)&poly->x1 = *(s32 *)&sxy[1];
            *(s32 *)&poly->x2 = *(s32 *)&sxy[2];
            gte_stsxy(&poly->x3);
            poly->c0 = gMeshColor;
            poly->c1 = gMeshColor;
            poly->c2 = gMeshColor;
            poly->c3 = gMeshColor;
            poly->len = 0xC;
            poly->c0.cd = 0x3C;
            if (gMeshColor.cd & 2) {
                SetSemiTrans(poly, 1);
            } else {
                SetSemiTrans(poly, 0);
            }
            *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
            *(u32 *)&poly->uv1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
            *(u16 *)&poly->uv2 = uv23;
            *(u16 *)&poly->uv3 = uv23 >> 16;
        }
    }
    AddPrim(&gMeshOt[otz], poly);
}
