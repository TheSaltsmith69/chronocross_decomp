#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_SET_POS = 0x180,    /* s XPOS, s YPOS, s ZPOS, s DUMMY */
    EFC_DESTRUCT = 0x181,   /* s dmy, s dmy, s dmy, s dmy */
    EFC_RETURN = 0x182,
};

typedef struct {
    s16 vx, vy, vz;
} SVec3;
typedef struct {
    u16 x, y, z;
} Speed;
typedef struct {
    u8 pad0[0x10];
    SVec3 v0;
    s16 pad16;            /* 0x16 */
    SVec3 v1;
    s16 time;             /* 0x1E */
    SVec3 v2;
    s16 axis;             /* 0x26 */
    SVec3 v3;
    s16 pad2E;            /* 0x2E */
    u8 pad30[0xC];
    u16 wait, flyFrames;        /* 0x3C */
    Speed vel;
    s16 ncorners;         /* 0x46 */
    SVec3 acc;
    s16 pad4E;            /* 0x4E */
} Piece;
typedef struct {
    u32 n;
    Piece *t;
    s32 color;            /* 0x08 */
} Pieces;
typedef struct {
    CVECTOR c[4];
    SVECTOR v[4];
    u32 uv0, uv1;
    u16 uv2, uv3;
} PieceCorners;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    u32 uv0;
    CVECTOR c1;
    s32 x1;
    u32 uv1;
    CVECTOR c2;
    s32 x2;
    u16 uv2, p2;
    CVECTOR c3;
    s32 x3;
    u16 uv3, p3;
} PolyGT4;
typedef struct {
    u8 a, b, c, d;
} ColorBytes;
typedef struct {
    CVECTOR c[3];
    s32 c3;               /* 0x0C */
    SVECTOR v[3];
    u8 pad28[0x8];
    s32 uv0, uv1;         /* 0x30 */
    s16 uv2, uv3, wait, flyFrames; /* 0x38 */
    SVECTOR vel;
    SVECTOR acc;
} PieceTri;
typedef struct {
    s32 c, uv0, uv1;
    u16 uv2, i2, i0, i1; /* 0x0C */
} FaceFT3;
typedef struct {
    CVECTOR c[3];
    s32 uv0, uv1;
    u16 uv2, i2, i0, i1; /* 0x0C */
} FaceGT3;
typedef struct {
    CVECTOR c[3];
    s32 c3;               /* 0x0C */
    SVECTOR v[3];
    u8 pad28[0x8];
    union { s32 w; u16 h[2]; } uv0;
    union { s32 w; u16 h[2]; } uv1;
    u16 uv2, uv3;         /* 0x38 */
    s16 wait, flyFrames;        /* 0x3C */
    SVECTOR vel;
    SVECTOR acc;
} PieceQuad;
typedef struct {
    union { s32 w; u16 h[2]; } uv0;
    union { s32 w; u16 h[2]; } uv1;
    u16 uv2, uv3;          /* 0x08 */
    CVECTOR c[4];
} Cell;

extern s32 gDepthShift;
extern u8 gEffectCommands[];
extern s32 gUnused7E54;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern SVECTOR gCenterPoint;
extern s32 gFlyFrames;
extern s32 gPieceCount;
extern Pieces *gPiecesMade;
extern Piece *gPieceNext; /* free place for the next piece */
extern s16 gPieceDepth;
extern s16 gPieceTranslucent;
extern s16 gPieceBlend;
extern ColorBytes gPieceColor;
extern Actor *gTargetActors[];
extern VECTOR gTargetPlaces[];
extern SVECTOR gTargetTurns[];
extern SVECTOR gTargetTurnSpeeds[];
extern SVECTOR gTargetSpeeds[];
extern s32 gTargetWaits[];
extern BattleChar *gWho; /* the character being worked on */
extern s32 gCommandFrames; /* and how many it takes */
extern s32 gCommandTime; /* its frames so far */
extern Pieces *gPieces;
extern Ground *gGround;
void DpqColor(CVECTOR *, s32, CVECTOR *);
void VectorNormalSS(SVECTOR *, SVECTOR *);
void colorMul(CVECTOR *, s32 *, FaceFT3 *);
void piecesDraw(Pieces *, s32, s32, s32);
void piecesFromFT3(SVECTOR *, u16, FaceFT3 *);
void piecesFromGT3(SVECTOR *, u16, FaceGT3 *);

void piecesFree(Pieces *pieces);
s32 rotatePoint(SVec3 *point, SVec3 *center, s16 angle, s16 axis);
void pieceDrawTri(Pieces *pieces, PieceCorners *corners, s32 *ot);
void pieceDrawQuad(Pieces *pieces, PieceCorners *corners, s32 *ot);
Piece *pieceNext(void);
Pieces *piecesFromGround(Ground *ground, s32 top);
void piecesFromGroundParts(Ground *ground);
void piecesFromCells(Cell *cells, void *b);
void commandSetPos(EffectMsg *msg);
void commandDestruct(EffectMsg *msg);
void commandReturn(EffectMsg *msg);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: modes 0/1 and EFC_SET_POS-EFC_RETURN run hooks, 2 runs a hook then the default handler, others go to
 * the default handler. The hook modes return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_RETURN:
        commandReturn(msg);
        break;
    case EFC_SET_POS:
        commandSetPos(msg);
        break;
    case EFC_DESTRUCT:
        commandDestruct(msg);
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
s32 rotatePoint(SVec3 *point, SVec3 *center, s16 angle, s16 axis) {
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

/* Move, turn and draw the pieces, each once its wait is over. */
void piecesDraw(Pieces *h, s32 unusedSpeed, s32 unusedGravity, s32 ot) {
    SVec3 step, center;
    Piece *t = h->t;
    u32 i;

    for (i = 0; i < h->n; t++, i++) {
        t->time += gFrames;
        if (t->time > t->wait) {
            if (t->flyFrames + t->wait < t->time) {
                continue;
            }
            step.vx = gFrames * ((s16)t->vel.x >> 4);
            step.vy = gFrames * ((s16)t->vel.y >> 4);
            step.vz = gFrames * ((s16)t->vel.z >> 4);
            t->vel.x += t->acc.vx * gFrames;
            t->vel.y += t->acc.vy * gFrames;
            t->vel.z += t->acc.vz * gFrames;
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
                rotatePoint(&t->v0, &center, gFrames * 50, t->axis);
                rotatePoint(&t->v1, &center, gFrames * 50, t->axis);
                rotatePoint(&t->v2, &center, gFrames * 50, t->axis);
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
                rotatePoint(&t->v0, &center, gFrames * 50, t->axis);
                rotatePoint(&t->v1, &center, gFrames * 50, t->axis);
                rotatePoint(&t->v2, &center, gFrames * 50, t->axis);
                rotatePoint(&t->v3, &center, gFrames * 50, t->axis);
            }
        }
        if (t->ncorners == 3) {
            pieceDrawTri(h, (PieceCorners *)t, (s32 *)ot);
        } else {
            pieceDrawQuad(h, (PieceCorners *)t, (s32 *)ot);
        }
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

/* Draw a piece with three corners. */
void pieceDrawTri(Pieces *pieces, PieceCorners *corners, s32 *ot) {
    s32 flg, otz, depthPart;
    PolyGT4 *poly = (PolyGT4 *)gPacket;

    gPacket += 0x28;
    gte_ldv3(&corners->v[0], &corners->v[1], &corners->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        gte_stotz(&otz);
        do { otz >>= gDepthShift; } while (0);
        poly->uv0 = corners->uv0;
        poly->uv1 = corners->uv1;
        poly->uv2 = corners->uv2;
        gte_stdp(&depthPart);
        DpqColor(&corners->c[0], depthPart, &poly->c0);
        DpqColor(&corners->c[1], depthPart, &poly->c1);
        DpqColor(&corners->c[2], depthPart, &poly->c2);
        poly->len = 9;
        poly->c0.cd = 0x34;
        AddPrim(&ot[otz], poly);
    }
}

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Draw a piece with four corners. */
void pieceDrawQuad(Pieces *pieces, PieceCorners *corners, s32 *ot) {
    s32 flg, otz;
    PolyGT4 *poly = (PolyGT4 *)gPacket;

    gPacket += 0x34;
    gte_ldv3(&corners->v[0], &corners->v[1], &corners->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_ldv0(&corners->v[3]);
        gte_rtps();
        gte_stsxy(&poly->x3);
        gte_avsz4();
        gte_stotz(&otz);
        do { otz >>= gDepthShift; } while (0);
        poly->uv0 = corners->uv0;
        poly->uv1 = corners->uv1;
        poly->uv2 = corners->uv2;
        poly->uv3 = corners->uv3;
        poly->c0 = corners->c[0];
        poly->c1 = corners->c[1];
        poly->c2 = corners->c[2];
        poly->c3 = corners->c[3];
        poly->len = 0xC;
        poly->c0.cd = 0x3C;
        AddPrim(&ot[otz], poly);
    }
}

/* The next free piece of the list. */
Piece *pieceNext(void) {
    Piece *r = gPieceNext;
    gPieceCount++;
    gPieceNext = r + 1;
    return r;
}

/* Make a list of loose pieces out of the ground. */
Pieces *piecesFromGround(Ground *ground, s32 top) {
    Pieces *pieces = memAlloc(0x10, top, 6);
    pieces->t = memAlloc(0xBB80, top, 6);
    gPieceCount = 0;
    gPiecesMade = pieces;
    gPieceNext = pieces->t;
    piecesFromGroundParts(ground);
    pieces->n = gPieceCount;
    return pieces;
}

/* The three kinds of polygons of the ground: plain triangles, shaded triangles and the grid of cells. */
void piecesFromGroundParts(Ground *ground) {
    u8 buf[8];
    u8 color[4];
    u16 flags;
    memset(buf, 0, 8);
    flags = ground->flags;
    if (!(flags & 1)) {
        gPieceTranslucent = flags & 2;
        gPieceBlend = 0;
        color[0] = ground->color.r;
        color[1] = ground->color.g;
        color[2] = ground->color.b;
        gPieceDepth = 100;
        {
            SVECTOR *x = (SVECTOR *)*(s32 *)&ground->verts;
            s32 y = ground->nprims4;
            FaceFT3 *z = ground->prims4;
            *(s32 *)&gPieceColor = *(s32 *)color;
            piecesFromFT3(x, y, z);
        }
        piecesFromGT3(ground->verts, ground->nprims20, ground->prims20);
        piecesFromCells((Cell *)ground->cells, buf);
    }
}

/* Make pieces out of plain textured triangles. They fly to the center; the farther along, the longer they wait. */
void piecesFromFT3(SVECTOR *verts, u16 n, FaceFT3 *face) {
    CVECTOR color;
    SVECTOR middle;
    SVECTOR v[3];
    s32 unused[12];
    s32 col = *(s32 *)&gPieceColor;
    s32 i, z, t;
    PieceTri *tri;
    s32 wait, number;
    u16 flyFrames;

    i = n;
    if (i != 0) do {
        tri = (PieceTri *)pieceNext();
        v[0] = verts[face->i0];
        v[1] = verts[face->i1];
        v[2] = verts[face->i2];
        tri->v[0] = v[0];
        tri->v[1] = v[1];
        tri->v[2] = v[2];
        tri->vel.pad = 3;
        tri->uv0 = face->uv0;
        tri->uv1 = face->uv1;
        tri->uv2 = face->uv2;
        colorMul(&color, &col, face);
        tri->c[0] = color;
        tri->c[1] = color;
        tri->c[2] = color;
        middle.vx = (v[0].vx + v[1].vx + v[2].vx) / 3;
        middle.vy = (v[0].vy + v[1].vy + v[2].vy) / 3;
        middle.vz = (v[0].vz + v[1].vz + v[2].vz) / 3;
        tri->vel.vx = (gCenterPoint.vx - middle.vx) / gFlyFrames * 16;
        tri->vel.vy = (gCenterPoint.vy - middle.vy) / gFlyFrames * 16;
        tri->vel.vz = (gCenterPoint.vz - middle.vz) / gFlyFrames * 16;
        VectorNormalSS(&tri->vel, &tri->acc);
        tri->acc.vx >>= 8;
        tri->acc.vy >>= 8;
        tri->acc.vz >>= 8;
        t = 0x1C49 - middle.vx;
        z = middle.vz >> 2;
        wait = (u32)(z >= 0 ? t - z : t + z) >> 6;
        flyFrames = gFlyFrames;
        tri->wait = wait;
        tri->flyFrames = flyFrames;
        number = rand();
        i--;
        tri->v[1].pad = 0;
        tri->v[2].pad = number % 3;
        face++;
    } while (i != 0);
}

/* The same for shaded textured triangles. */
void piecesFromGT3(SVECTOR *verts, u16 n, FaceGT3 *face) {
    CVECTOR color, c1, c2;
    SVECTOR middle;
    SVECTOR v[3];
    s32 unused[12];
    s32 col = *(s32 *)&gPieceColor;
    s32 i, z, t;
    PieceTri *tri;
    s32 wait, number;
    u16 flyFrames;

    i = n;
    if (i != 0) do {
        tri = (PieceTri *)pieceNext();
        v[0] = verts[face->i0];
        v[1] = verts[face->i1];
        v[2] = verts[face->i2];
        tri->v[0] = v[0];
        tri->v[1] = v[1];
        tri->v[2] = v[2];
        tri->vel.pad = 3;
        tri->uv0 = face->uv0;
        tri->uv1 = face->uv1;
        tri->uv2 = face->uv2;
        colorMul(&color, &col, (FaceFT3 *)&face->c[0]);
        colorMul(&c1, &col, (FaceFT3 *)&face->c[1]);
        colorMul(&c2, &col, (FaceFT3 *)&face->c[2]);
        tri->c[0] = color;
        tri->c[1] = c1;
        tri->c[2] = c2;
        middle.vx = (v[0].vx + v[1].vx + v[2].vx) / 3;
        middle.vy = (v[0].vy + v[1].vy + v[2].vy) / 3;
        middle.vz = (v[0].vz + v[1].vz + v[2].vz) / 3;
        tri->vel.vx = (gCenterPoint.vx - middle.vx) / gFlyFrames * 16;
        tri->vel.vy = (gCenterPoint.vy - middle.vy) / gFlyFrames * 16;
        tri->vel.vz = (gCenterPoint.vz - middle.vz) / gFlyFrames * 16;
        VectorNormalSS(&tri->vel, &tri->acc);
        tri->acc.vx >>= 8;
        tri->acc.vy >>= 8;
        tri->acc.vz >>= 8;
        t = 0x1C49 - middle.vx;
        z = middle.vz >> 2;
        wait = (u32)(z >= 0 ? t - z : t + z) >> 6;
        flyFrames = gFlyFrames;
        tri->wait = wait;
        tri->flyFrames = flyFrames;
        number = rand();
        i--;
        face++;
        tri->v[1].pad = 0;
        tri->v[2].pad = number % 3;
    } while (i != 0);
}

/* The same for the cells of the grid, two triangles each. */
void piecesFromCells(Cell *cells, void *b) {
    SVECTOR v[4];
    CVECTOR c0, c1, c2, c3;
    SVECTOR middle;
    s32 col = *(s32 *)&gPieceColor;
    s32 x, z, j, n, t, rowTime, wait, k, r;
    Cell *cell;
    SVECTOR *centerPoint;
    PieceQuad *quad;

    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    centerPoint = &gCenterPoint;
    k = 0x1C49;
    n = 0;
    for (z = 0x1400; z >= -0x13FF; z -= 0x400) {
        for (x = -0x1400, rowTime = z >> 2; x < 0x1400; x += 0x400, n++) {
            cell = &cells[n];
            v[0].vx = x;
            v[0].vz = z;
            v[1].vx = x + 0x400;
            v[1].vz = z;
            v[2].vx = x;
            v[2].vz = z - 0x400;
            v[3].vx = x + 0x400;
            v[3].vz = z - 0x400;
            colorMul(&c0, &col, (FaceFT3 *)&cell->c[0]);
            colorMul(&c1, &col, (FaceFT3 *)&cell->c[1]);
            colorMul(&c2, &col, (FaceFT3 *)&cell->c[2]);
            colorMul(&c3, &col, (FaceFT3 *)&cell->c[3]);
            t = k - x;
            for (j = 0; j < 2; j++) {
                wait = (t + rowTime) >> 6;
                quad = (PieceQuad *)pieceNext();
                if (j == 0) {
                    quad->v[0] = v[0];
                    quad->v[1] = v[1];
                    quad->v[2] = v[2];
                    quad->uv0.w = cell->uv0.w;
                    quad->uv1.w = cell->uv1.w;
                    quad->uv2 = cell->uv2;
                    quad->c[0] = c0;
                    quad->c[1] = c1;
                    quad->c[2] = c2;
                } else {
                    quad->v[0] = v[1];
                    quad->v[1] = v[2];
                    quad->v[2] = v[3];
                    quad->uv0.h[0] = cell->uv1.h[0];
                    quad->uv1.h[0] = cell->uv2;
                    quad->uv2 = cell->uv3;
                    quad->c[0] = c1;
                    quad->c[1] = c2;
                    quad->c[2] = c3;
                }
                quad->vel.pad = 3;
                quad->uv0.h[1] = cell->uv0.h[1];
                quad->uv1.h[1] = cell->uv1.h[1];
                middle.vx = (v[0].vx + v[1].vx + v[2].vx + v[3].vx) >> 2;
                middle.vy = (v[0].vy + v[1].vy + v[2].vy + v[3].vy) >> 2;
                middle.vz = (v[0].vz + v[1].vz + v[2].vz + v[3].vz) >> 2;
                quad->vel.vx = (gCenterPoint.vx - middle.vx) / gFlyFrames * 16;
                quad->vel.vy = (centerPoint->vy - middle.vy) / gFlyFrames * 16;
                quad->vel.vz = (centerPoint->vz - middle.vz) / gFlyFrames * 16;
                VectorNormalSS(&quad->vel, &quad->acc);
                quad->acc.vx >>= 8;
                quad->acc.vy >>= 8;
                quad->acc.vz >>= 8;
                if (rowTime >= 0) {
                    quad->wait = (t - rowTime) >> 6;
                } else {
                    quad->wait = wait;
                }
                quad->flyFrames = gFlyFrames;
                r = rand();
                quad->v[1].pad = 0;
                quad->v[2].pad = r % 3;
            }
        }
    }
}

/* Command SET_POS: set the point to which everything flies. */
void commandSetPos(EffectMsg *msg) {
    gCenterPoint.vx = (u16) msg->u[4];
    gCenterPoint.vy = (u16) msg->u[5];
    gCenterPoint.vz = (u16) msg->u[6];
}

/* Command DESTRUCT: break the ground into pieces; they and the targets fly to the center, each after its own wait. */
void commandDestruct(EffectMsg *msg) {
    s32 i;

    i = 0;
    gCommandNow = 0x181;
    gCommandTime = 0;
    gCommandFrames = msg->h[2];
    gFlyFrames = msg->h[2];
    gPieces = piecesFromGround(gGround, 0);
    while ((gWho = lookupTarget(i)) != 0) {
        gTargetActors[i] = gWho->actor;
        gTargetWaits[i] = (0x1C49 - (gTargetActors[i]->pos.vx >> 12)) >> 6;
        gTargetSpeeds[i].vx = (gCenterPoint.vx - (gTargetPlaces[i].vx >> 12)) / gFlyFrames;
        gTargetSpeeds[i].vy = (gCenterPoint.vy - (gTargetPlaces[i].vy >> 12)) / gFlyFrames;
        gTargetSpeeds[i].vz = (gCenterPoint.vz - (gTargetPlaces[i].vz >> 12)) / gFlyFrames;
        i++;
    }
}

/* Start: put every model at its place on the end screen. */
void commandReturn(EffectMsg *msg) {
    s32 i = 0;

    while ((gWho = lookupTarget(i)) != 0) {
        gTargetActors[i] = gWho->actor;
        gTargetActors[i]->pos = gTargetPlaces[i];
        gTargetActors[i]->rot = gTargetTurns[i];
        i++;
    }
    gCommandNow = 0x182;
    gCommandTime = 0;
    gGround->flags = 0;
    gCommandFrames = msg->h[2];
}

/* Start: remember the places of the targets, give each a turn by chance, add the commands and start the script. */
void programStart(void) {
    s32 i;

    for (i = 0; (gWho = lookupTarget(i)) != 0; i++) {
        gTargetActors[i] = gWho->actor;
        gTargetPlaces[i] = gTargetActors[i]->pos;
        gTargetTurns[i] = gTargetActors[i]->rot;
        gTargetTurnSpeeds[i].vx = rand() % 40;
        gTargetTurnSpeeds[i].vy = rand() % 40;
        gTargetTurnSpeeds[i].vz = rand() % 40;
    }
    gUnused7E54 = 0;
    gCommandNow = 0;
    gCommandTime = 0;
    gCommandFrames = 0;
    gGround = resourceData(resourceFind(0x13, 0));
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Every frame: draw the pieces of the ground and let the targets fly to the center after them. */
void programFrame(void) {
    s32 i;
    BattleChar *target;

    if (gCommandNow == 0x181) {
        i = 0;
        gCommandTime += gFrames;
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        gPieces->color = 0x808080;
        piecesDraw(gPieces, i, i, (s32)gOt);
        gGround->flags = 1;
        for (;; i++) {
            target = lookupTarget(i);
            gWho = target;
            if (target == 0) {
                break;
            }
            gTargetActors[i] = target->actor;
            if (gTargetWaits[i] < gCommandTime) {
                if (gCommandTime < gCommandFrames + gTargetWaits[i]) {
                    gTargetActors[i]->pos.vx += gTargetSpeeds[i].vx * gFrames << 12;
                    gTargetActors[i]->pos.vy += gTargetSpeeds[i].vy * gFrames << 12;
                    gTargetActors[i]->pos.vz += gTargetSpeeds[i].vz * gFrames << 12;
                    gTargetActors[i]->rot.vx += gTargetTurnSpeeds[i].vx * gFrames;
                    gTargetActors[i]->rot.vy += gTargetTurnSpeeds[i].vy * gFrames;
                    gTargetActors[i]->rot.vz += gTargetTurnSpeeds[i].vz * gFrames;
                }
            } else if (gTargetWaits[i] < gCommandTime - 0x32) {
                gTargetActors[i]->pos.vx += gTargetSpeeds[i].vx * gFrames << 10;
                gTargetActors[i]->pos.vz += gTargetSpeeds[i].vz * gFrames << 10;
            }
        }
    }
}

/* End: give back the memory of the pieces; the ground is drawn as usual again. */
void programEnd(void) {
    piecesFree(gPieces);
    gGround->flags = 0;
    toolsRemoveCommands(gEffectCommands);
}
