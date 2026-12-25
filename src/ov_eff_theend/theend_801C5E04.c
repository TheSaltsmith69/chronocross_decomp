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
} U3;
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
    U3 vel;
    s16 ncorners;         /* 0x46 */
    SVec3 acc;
    s16 pad4E;            /* 0x4E */
} Tr;
typedef struct {
    u32 n;
    Tr *t;
    s32 color;            /* 0x08 */
} H;
typedef struct {
    CVECTOR c[4];
    SVECTOR v[4];
    u32 uv0, uv1;
    u16 uv2, uv3;
} Sh;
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
} Pk;
typedef struct {
    CVECTOR c[4];
    SVECTOR v[4];
    u32 uv0, uv1;
    u16 uv2, uv3;
} Sh2;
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
} Pk2;
typedef struct {
    u8 a, b, c, d;
} C4_t;
typedef struct {
    CVECTOR c[3];
    s32 c3;               /* 0x0C */
    SVECTOR v[3];
    u8 pad28[0x8];
    s32 uv0, uv1;         /* 0x30 */
    s16 uv2, uv3, wait, flyFrames; /* 0x38 */
    SVECTOR vel;
    SVECTOR acc;
} Pt;
typedef struct {
    s32 c, uv0, uv1;
    u16 uv2, i2, i0, i1; /* 0x0C */
} En;
typedef struct {
    CVECTOR c[3];
    s32 c3;               /* 0x0C */
    SVECTOR v[3];
    u8 pad28[0x8];
    s32 uv0, uv1;         /* 0x30 */
    s16 uv2, uv3, wait, flyFrames; /* 0x38 */
    SVECTOR vel;
    SVECTOR acc;
} Pt2;
typedef struct {
    CVECTOR c[3];
    s32 uv0, uv1;
    u16 uv2, i2, i0, i1; /* 0x0C */
} En2;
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
} Pt3;
typedef struct {
    union { s32 w; u16 h[2]; } uv0;
    union { s32 w; u16 h[2]; } uv1;
    u16 uv2, uv3;          /* 0x08 */
    CVECTOR c[4];
} En3;

extern s32 gDepthShift;
extern u8 gEffectCommands[];
extern s32 gUnused7E54;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern SVECTOR gCenterPoint;
extern s32 gFlyFrames;
extern s32 gPieceCount;
extern H *gPiecesMade;
extern Tr *gPieceNext; /* free place for the next piece */
extern s16 gPieceDepth;
extern s16 gPieceTranslucent;
extern s16 gPieceBlend;
extern C4_t gPieceColor;
extern Actor *gTargetActors[];
extern VECTOR gTargetPlaces[];
extern SVECTOR gTargetTurns[];
extern SVECTOR gTargetTurnSpeeds[];
extern SVECTOR gTargetSpeeds[];
extern s32 gTargetWaits[];
extern BattleChar *gWho; /* the character being worked on */
extern s32 gCommandFrames; /* and how many it takes */
extern s32 gCommandTime; /* its frames so far */
extern H *gPieces;
extern Ground *gGround;
void DpqColor(CVECTOR *, s32, CVECTOR *);
void VectorNormalSS(SVECTOR *, SVECTOR *);
void colorMul(CVECTOR *, s32 *, En *);
void piecesDraw(H *, s32, s32, s32);
void piecesFromFT3(SVECTOR *, u16, En *);
void piecesFromGT3(SVECTOR *, u16, En2 *);

void piecesFree(H *pieces);
s32 rotatePoint(SVec3 *p, SVec3 *c, s16 angle, s16 axis);
void pieceDrawTri(H *a, Sh *s, s32 *ot);
void pieceDrawQuad(H *a, Sh2 *s, s32 *ot);
Tr *pieceNext(void);
H *piecesFromGround(Ground *ground, s32 top);
void piecesFromGroundParts(u8 *ground);
void piecesFromCells(En3 *a, void *b);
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
void piecesFree(H *pieces) {
    memFree(pieces->t);
    memFree(pieces);
}

/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
s32 rotatePoint(SVec3 *p, SVec3 *c, s16 angle, s16 axis) {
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

/* Move, turn and draw the pieces, each once its wait is over. */
void piecesDraw(H *h, s32 a, s32 g, s32 a3) {
    SVec3 d, c;
    Tr *t = h->t;
    u32 i;

    for (i = 0; i < h->n; i++) {
        t->time += gFrames;
        if (t->time > t->wait) {
            if (t->flyFrames + t->wait < t->time) {
                goto next;
            }
            d.vx = gFrames * ((s16)t->vel.x >> 4);
            d.vy = gFrames * ((s16)t->vel.y >> 4);
            d.vz = gFrames * ((s16)t->vel.z >> 4);
            t->vel.x += t->acc.vx * gFrames;
            t->vel.y += t->acc.vy * gFrames;
            t->vel.z += t->acc.vz * gFrames;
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
                rotatePoint(&t->v0, &c, gFrames * 50, t->axis);
                rotatePoint(&t->v1, &c, gFrames * 50, t->axis);
                rotatePoint(&t->v2, &c, gFrames * 50, t->axis);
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
                rotatePoint(&t->v0, &c, gFrames * 50, t->axis);
                rotatePoint(&t->v1, &c, gFrames * 50, t->axis);
                rotatePoint(&t->v2, &c, gFrames * 50, t->axis);
                rotatePoint(&t->v3, &c, gFrames * 50, t->axis);
            }
        }
        if (t->ncorners == 3) {
            pieceDrawTri(h, (Sh *)t, (s32 *)a3);
        } else {
            pieceDrawQuad(h, (Sh2 *)t, (s32 *)a3);
        }
next:
        t++;
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

/* Draw a piece with three corners. */
void pieceDrawTri(H *a, Sh *s, s32 *ot) {
    s32 flg, otz, dp;
    Pk *p = (Pk *)gPacket;

    gPacket += 0x28;
    gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_avsz3();
        gte_stotz(&otz);
        do { otz >>= gDepthShift; } while (0);
        p->uv0 = s->uv0;
        p->uv1 = s->uv1;
        p->uv2 = s->uv2;
        gte_stdp(&dp);
        DpqColor(&s->c[0], dp, &p->c0);
        DpqColor(&s->c[1], dp, &p->c1);
        DpqColor(&s->c[2], dp, &p->c2);
        p->len = 9;
        p->c0.cd = 0x34;
        AddPrim(&ot[otz], p);
    }
}

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Draw a piece with four corners. */
void pieceDrawQuad(H *a, Sh2 *s, s32 *ot) {
    s32 flg, otz;
    Pk2 *p = (Pk2 *)gPacket;

    gPacket += 0x34;
    gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_ldv0(&s->v[3]);
        gte_rtps();
        gte_stsxy(&p->x3);
        gte_avsz4();
        gte_stotz(&otz);
        do { otz >>= gDepthShift; } while (0);
        p->uv0 = s->uv0;
        p->uv1 = s->uv1;
        p->uv2 = s->uv2;
        p->uv3 = s->uv3;
        p->c0 = s->c[0];
        p->c1 = s->c[1];
        p->c2 = s->c[2];
        p->c3 = s->c[3];
        p->len = 0xC;
        p->c0.cd = 0x3C;
        AddPrim(&ot[otz], p);
    }
}

/* The next free piece of the list. */
Tr *pieceNext(void) {
    Tr *r = gPieceNext;
    gPieceCount++;
    gPieceNext = (Tr *)((s32)r + 0x50);
    return r;
}

/* Make a list of loose pieces out of the ground. */
H *piecesFromGround(Ground *ground, s32 top) {
    H *pieces = memAlloc(0x10, top, 6);
    pieces->t = memAlloc(0xBB80, top, 6);
    gPieceCount = 0;
    gPiecesMade = pieces;
    gPieceNext = pieces->t;
    piecesFromGroundParts((u8 *)ground);
    pieces->n = gPieceCount;
    return pieces;
}

/* The three kinds of polygons of the ground: plain triangles, shaded triangles and the grid of cells. */
void piecesFromGroundParts(u8 *ground) {
    u8 buf[8];
    u8 c[4];
    u16 f;
    memset(buf, 0, 8);
    f = *(u16 *)(ground + 0x12);
    if (!(f & 1)) {
        gPieceTranslucent = f & 2;
        gPieceBlend = 0;
        c[0] = ground[0x14];
        c[1] = ground[0x15];
        c[2] = ground[0x16];
        gPieceDepth = 100;
        {
            SVECTOR *x = (SVECTOR *)*(s32 *)ground;
            s32 y = *(u16 *)(ground + 0x10);
            En *z = (En *)*(s32 *)(ground + 4);
            *(s32 *)&gPieceColor = *(s32 *)c;
            piecesFromFT3(x, y, z);
        }
        piecesFromGT3((SVECTOR *)*(s32 *)ground, *(u16 *)(ground + 0x1E), (En2 *)*(s32 *)(ground + 0x20));
        piecesFromCells((En3 *)*(s32 *)(ground + 8), buf);
    }
}

/* Make pieces out of plain textured triangles. They fly to the center; the farther along, the longer they wait. */
void piecesFromFT3(SVECTOR *vv, u16 n, En *e) {
    CVECTOR c;
    SVECTOR m;
    SVECTOR v[3];
    s32 un[12];
    s32 col = *(s32 *)&gPieceColor;
    s32 i, z, t;
    Pt *p;
    s32 x1, x3;
    u16 x2;

    i = n;
    if (i != 0) do {
        p = (Pt *)pieceNext();
        v[0] = vv[e->i0];
        v[1] = vv[e->i1];
        v[2] = vv[e->i2];
        p->v[0] = v[0];
        p->v[1] = v[1];
        p->v[2] = v[2];
        p->vel.pad = 3;
        p->uv0 = e->uv0;
        p->uv1 = e->uv1;
        p->uv2 = e->uv2;
        colorMul(&c, &col, e);
        p->c[0] = c;
        p->c[1] = c;
        p->c[2] = c;
        m.vx = (v[0].vx + v[1].vx + v[2].vx) / 3;
        m.vy = (v[0].vy + v[1].vy + v[2].vy) / 3;
        m.vz = (v[0].vz + v[1].vz + v[2].vz) / 3;
        p->vel.vx = (gCenterPoint.vx - m.vx) / gFlyFrames * 16;
        p->vel.vy = (gCenterPoint.vy - m.vy) / gFlyFrames * 16;
        p->vel.vz = (gCenterPoint.vz - m.vz) / gFlyFrames * 16;
        VectorNormalSS(&p->vel, &p->acc);
        p->acc.vx >>= 8;
        p->acc.vy >>= 8;
        p->acc.vz >>= 8;
        t = 0x1C49 - m.vx;
        z = m.vz >> 2;
        x1 = (u32)(z >= 0 ? t - z : t + z) >> 6;
        x2 = gFlyFrames;
        p->wait = x1;
        p->flyFrames = x2;
        x3 = rand();
        i--;
        p->v[1].pad = 0;
        p->v[2].pad = x3 % 3;
        e++;
    } while (i != 0);
}

/* The same for shaded textured triangles. */
void piecesFromGT3(SVECTOR *vv, u16 n, En2 *e) {
    CVECTOR c, c1, c2;
    SVECTOR m;
    SVECTOR v[3];
    s32 un[12];
    s32 col = *(s32 *)&gPieceColor;
    s32 i, z, t;
    Pt2 *p;
    s32 x1, x3;
    u16 x2;

    i = n;
    if (i != 0) do {
        p = (Pt2 *)pieceNext();
        v[0] = vv[e->i0];
        v[1] = vv[e->i1];
        v[2] = vv[e->i2];
        p->v[0] = v[0];
        p->v[1] = v[1];
        p->v[2] = v[2];
        p->vel.pad = 3;
        p->uv0 = e->uv0;
        p->uv1 = e->uv1;
        p->uv2 = e->uv2;
        colorMul(&c, &col, (En *)&e->c[0]);
        colorMul(&c1, &col, (En *)&e->c[1]);
        colorMul(&c2, &col, (En *)&e->c[2]);
        p->c[0] = c;
        p->c[1] = c1;
        p->c[2] = c2;
        m.vx = (v[0].vx + v[1].vx + v[2].vx) / 3;
        m.vy = (v[0].vy + v[1].vy + v[2].vy) / 3;
        m.vz = (v[0].vz + v[1].vz + v[2].vz) / 3;
        p->vel.vx = (gCenterPoint.vx - m.vx) / gFlyFrames * 16;
        p->vel.vy = (gCenterPoint.vy - m.vy) / gFlyFrames * 16;
        p->vel.vz = (gCenterPoint.vz - m.vz) / gFlyFrames * 16;
        VectorNormalSS(&p->vel, &p->acc);
        p->acc.vx >>= 8;
        p->acc.vy >>= 8;
        p->acc.vz >>= 8;
        t = 0x1C49 - m.vx;
        z = m.vz >> 2;
        x1 = (u32)(z >= 0 ? t - z : t + z) >> 6;
        x2 = gFlyFrames;
        p->wait = x1;
        p->flyFrames = x2;
        x3 = rand();
        i--;
        e++;
        p->v[1].pad = 0;
        p->v[2].pad = x3 % 3;
    } while (i != 0);
}

/* The same for the cells of the grid, two triangles each. */
void piecesFromCells(En3 *a, void *b) {
    SVECTOR v[4];
    CVECTOR c0, c1, c2, c3;
    SVECTOR m;
    s32 col = *(s32 *)&gPieceColor;
    s32 x, z, j, n, t, zz, s, k, r;
    En3 *e;
    SVECTOR *dd;
    Pt3 *p;

    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    dd = &gCenterPoint;
    k = 0x1C49;
    n = 0;
    for (z = 0x1400; z >= -0x13FF; z -= 0x400) {
        for (x = -0x1400, zz = z >> 2; x < 0x1400; x += 0x400, n++) {
            e = &a[n];
            v[0].vx = x;
            v[0].vz = z;
            v[1].vx = x + 0x400;
            v[1].vz = z;
            v[2].vx = x;
            v[2].vz = z - 0x400;
            v[3].vx = x + 0x400;
            v[3].vz = z - 0x400;
            colorMul(&c0, &col, (En *)&e->c[0]);
            colorMul(&c1, &col, (En *)&e->c[1]);
            colorMul(&c2, &col, (En *)&e->c[2]);
            colorMul(&c3, &col, (En *)&e->c[3]);
            t = k - x;
            for (j = 0; j < 2; j++) {
                s = (t + zz) >> 6;
                p = (Pt3 *)pieceNext();
                if (j == 0) {
                    p->v[0] = v[0];
                    p->v[1] = v[1];
                    p->v[2] = v[2];
                    p->uv0.w = e->uv0.w;
                    p->uv1.w = e->uv1.w;
                    p->uv2 = e->uv2;
                    p->c[0] = c0;
                    p->c[1] = c1;
                    p->c[2] = c2;
                } else {
                    p->v[0] = v[1];
                    p->v[1] = v[2];
                    p->v[2] = v[3];
                    p->uv0.h[0] = e->uv1.h[0];
                    p->uv1.h[0] = e->uv2;
                    p->uv2 = e->uv3;
                    p->c[0] = c1;
                    p->c[1] = c2;
                    p->c[2] = c3;
                }
                p->vel.pad = 3;
                p->uv0.h[1] = e->uv0.h[1];
                p->uv1.h[1] = e->uv1.h[1];
                m.vx = (v[0].vx + v[1].vx + v[2].vx + v[3].vx) >> 2;
                m.vy = (v[0].vy + v[1].vy + v[2].vy + v[3].vy) >> 2;
                m.vz = (v[0].vz + v[1].vz + v[2].vz + v[3].vz) >> 2;
                p->vel.vx = (gCenterPoint.vx - m.vx) / gFlyFrames * 16;
                p->vel.vy = (dd->vy - m.vy) / gFlyFrames * 16;
                p->vel.vz = (dd->vz - m.vz) / gFlyFrames * 16;
                VectorNormalSS(&p->vel, &p->acc);
                p->acc.vx >>= 8;
                p->acc.vy >>= 8;
                p->acc.vz >>= 8;
                if (zz >= 0) {
                    p->wait = (t - zz) >> 6;
                } else {
                    p->wait = s;
                }
                p->flyFrames = gFlyFrames;
                r = rand();
                p->v[1].pad = 0;
                p->v[2].pad = r % 3;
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
