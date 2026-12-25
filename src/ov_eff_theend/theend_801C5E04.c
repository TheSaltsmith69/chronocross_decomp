#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C7DF4, see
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
    s16 h16;
    SVec3 v1;
    s16 h1E;
    SVec3 v2;
    s16 h26;
    SVec3 v3;
    s16 h2E;
    u8 pad30[0xC];
    u16 h3C, h3E;
    U3 vel;
    s16 h46;
    SVec3 acc;
    s16 h4E;
} Tr;
typedef struct {
    u32 n;
    Tr *t;
    s32 w8;
    u8 padC[0x6];
    s16 h12;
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
    s32 wC;
    SVECTOR v[3];
    u8 pad28[0x8];
    s32 w30, w34;
    s16 h38, h3A, h3C, h3E;
    SVECTOR d;
    SVECTOR n;
} Pt;
typedef struct {
    s32 w0, w4, w8;
    u16 hC, hE, h10, h12;
} En;
typedef struct {
    CVECTOR c[3];
    s32 wC;
    SVECTOR v[3];
    u8 pad28[0x8];
    s32 w30, w34;
    s16 h38, h3A, h3C, h3E;
    SVECTOR d;
    SVECTOR n;
} Pt2;
typedef struct {
    CVECTOR c[3];
    s32 w4, w8;
    u16 hC, hE, h10, h12;
} En2;
typedef struct {
    CVECTOR c[3];
    s32 wC;
    SVECTOR v[3];
    u8 pad28[0x8];
    union { s32 w; u16 h[2]; } u30;
    union { s32 w; u16 h[2]; } u34;
    u16 h38, h3A;
    s16 h3C, h3E;
    SVECTOR d;
    SVECTOR n;
} Pt3;
typedef struct {
    union { s32 w; u16 h[2]; } u0;
    union { s32 w; u16 h[2]; } u4;
    u16 h8, hA;
    CVECTOR c[4];
} En3;

extern s32 D_800A1204;
extern u8 D_801C7DF4[];
extern s32 D_801C7E54;
extern s32 D_801C7E58;
extern SVECTOR D_801C7E5C;
extern s32 D_801C7E64;
extern s32 D_801C7E68;
extern H *D_801C7E6C;
extern Tr *D_801C7E70;
extern s16 D_801C7E84;
extern s16 D_801C7E86;
extern s16 D_801C7E88;
extern C4_t D_801C7E8C;
extern Actor *D_801C7E9C[];
extern VECTOR D_801C7EBC[];
extern SVECTOR D_801C7F1C[];
extern SVECTOR D_801C7F4C[];
extern SVECTOR D_801C7F7C[];
extern s32 D_801C7FAC[];
extern BattleChar *D_801C7FC4;
extern s32 D_801C7FCC;
extern s32 D_801C7FD0;
extern H *D_801C7FD4;
extern H *D_801C7FD8;
void DpqColor(CVECTOR *, s32, CVECTOR *);
void VectorNormalSS(SVECTOR *, SVECTOR *);
void colorMul(CVECTOR *, s32 *, En *);
void piecesDraw(H *, s32, s32, s32);
void piecesFromFT3(SVECTOR *, u16, En *);
void piecesFromGT3(SVECTOR *, u16, En2 *);

void piecesFree(H *arg0);
s32 rotatePoint(SVec3 *p, SVec3 *c, s16 angle, s16 axis);
void pieceDrawTri(H *a, Sh *s, s32 *ot);
void pieceDrawQuad(H *a, Sh2 *s, s32 *ot);
Tr *pieceNext(void);
H *piecesFromGround(H *arg0, s32 arg1);
void piecesFromGroundParts(u8 *p);
void piecesFromCells(En3 *a, void *b);
void commandSetPos(EffectMsg *arg0);
void commandDestruct(EffectMsg *a);
void commandReturn(EffectMsg *e);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: modes 0/1 and EFC_SET_POS-EFC_RETURN run hooks, 2 runs a hook then the default handler, others go to
 * the default handler. The hook modes return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_RETURN:
        commandReturn(arg1);
        break;
    case EFC_SET_POS:
        commandSetPos(arg1);
        break;
    case EFC_DESTRUCT:
        commandDestruct(arg1);
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

void piecesFree(H *arg0) {
    memFree(arg0->t);
    memFree(arg0);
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

void piecesDraw(H *h, s32 a, s32 g, s32 a3) {
    SVec3 d, c;
    Tr *t = h->t;
    u32 i;

    for (i = 0; i < h->n; i++) {
        t->h1E += D_1F800010;
        if (t->h1E > t->h3C) {
            if (t->h3E + t->h3C < t->h1E) {
                goto next;
            }
            d.vx = D_1F800010 * ((s16)t->vel.x >> 4);
            d.vy = D_1F800010 * ((s16)t->vel.y >> 4);
            d.vz = D_1F800010 * ((s16)t->vel.z >> 4);
            t->vel.x += t->acc.vx * D_1F800010;
            t->vel.y += t->acc.vy * D_1F800010;
            t->vel.z += t->acc.vz * D_1F800010;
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
            if (t->h46 == 3) {
                c.vx /= 3;
                c.vy /= 3;
                c.vz /= 3;
                rotatePoint(&t->v0, &c, D_1F800010 * 50, t->h26);
                rotatePoint(&t->v1, &c, D_1F800010 * 50, t->h26);
                rotatePoint(&t->v2, &c, D_1F800010 * 50, t->h26);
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
                rotatePoint(&t->v0, &c, D_1F800010 * 50, t->h26);
                rotatePoint(&t->v1, &c, D_1F800010 * 50, t->h26);
                rotatePoint(&t->v2, &c, D_1F800010 * 50, t->h26);
                rotatePoint(&t->v3, &c, D_1F800010 * 50, t->h26);
            }
        }
        if (t->h46 == 3) {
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

void pieceDrawTri(H *a, Sh *s, s32 *ot) {
    s32 flg, otz, dp;
    Pk *p = (Pk *)D_1F800014;

    D_1F800014 += 0x28;
    gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_avsz3();
        gte_stotz(&otz);
        do { otz >>= D_800A1204; } while (0);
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

void pieceDrawQuad(H *a, Sh2 *s, s32 *ot) {
    s32 flg, otz;
    Pk2 *p = (Pk2 *)D_1F800014;

    D_1F800014 += 0x34;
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
        do { otz >>= D_800A1204; } while (0);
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

Tr *pieceNext(void) {
    Tr *r = D_801C7E70;
    D_801C7E68++;
    D_801C7E70 = (Tr *)((s32)r + 0x50);
    return r;
}

H *piecesFromGround(H *arg0, s32 arg1) { H *p = memAlloc(0x10, arg1, 6); p->t = memAlloc(0xBB80, arg1, 6); D_801C7E68 = 0; D_801C7E6C = p; D_801C7E70 = p->t; piecesFromGroundParts((u8 *)arg0); p->n = D_801C7E68; return p; }

void piecesFromGroundParts(u8 *p) { u8 buf[8]; u8 c[4]; u16 f; memset(buf, 0, 8); f = *(u16 *)(p + 0x12); if (!(f & 1)) { D_801C7E86 = f & 2; D_801C7E88 = 0; c[0] = p[0x14]; c[1] = p[0x15]; c[2] = p[0x16]; D_801C7E84 = 100; { SVECTOR *x = (SVECTOR *)*(s32 *)p; s32 y = *(u16 *)(p + 0x10); En *z = (En *)*(s32 *)(p + 4); *(s32 *)&D_801C7E8C = *(s32 *)c; piecesFromFT3(x, y, z); } piecesFromGT3((SVECTOR *)*(s32 *)p, *(u16 *)(p + 0x1E), (En2 *)*(s32 *)(p + 0x20)); piecesFromCells((En3 *)*(s32 *)(p + 8), buf); } }

void piecesFromFT3(SVECTOR *vv, u16 n, En *e) {
    CVECTOR c;
    SVECTOR m;
    SVECTOR v[3];
    s32 un[12];
    s32 col = *(s32 *)&D_801C7E8C;
    s32 i, z, t;
    Pt *p;
    s32 x1, x3;
    u16 x2;

    i = n;
    if (i != 0) do {
        p = (Pt *)pieceNext();
        v[0] = vv[e->h10];
        v[1] = vv[e->h12];
        v[2] = vv[e->hE];
        p->v[0] = v[0];
        p->v[1] = v[1];
        p->v[2] = v[2];
        p->d.pad = 3;
        p->w30 = e->w4;
        p->w34 = e->w8;
        p->h38 = e->hC;
        colorMul(&c, &col, e);
        p->c[0] = c;
        p->c[1] = c;
        p->c[2] = c;
        m.vx = (v[0].vx + v[1].vx + v[2].vx) / 3;
        m.vy = (v[0].vy + v[1].vy + v[2].vy) / 3;
        m.vz = (v[0].vz + v[1].vz + v[2].vz) / 3;
        p->d.vx = (D_801C7E5C.vx - m.vx) / D_801C7E64 * 16;
        p->d.vy = (D_801C7E5C.vy - m.vy) / D_801C7E64 * 16;
        p->d.vz = (D_801C7E5C.vz - m.vz) / D_801C7E64 * 16;
        VectorNormalSS(&p->d, &p->n);
        p->n.vx >>= 8;
        p->n.vy >>= 8;
        p->n.vz >>= 8;
        t = 0x1C49 - m.vx;
        z = m.vz >> 2;
        x1 = (u32)(z >= 0 ? t - z : t + z) >> 6;
        x2 = D_801C7E64;
        p->h3C = x1;
        p->h3E = x2;
        x3 = rand();
        i--;
        p->v[1].pad = 0;
        p->v[2].pad = x3 % 3;
        e++;
    } while (i != 0);
}

void piecesFromGT3(SVECTOR *vv, u16 n, En2 *e) {
    CVECTOR c, c1, c2;
    SVECTOR m;
    SVECTOR v[3];
    s32 un[12];
    s32 col = *(s32 *)&D_801C7E8C;
    s32 i, z, t;
    Pt2 *p;
    s32 x1, x3;
    u16 x2;

    i = n;
    if (i != 0) do {
        p = (Pt2 *)pieceNext();
        v[0] = vv[e->h10];
        v[1] = vv[e->h12];
        v[2] = vv[e->hE];
        p->v[0] = v[0];
        p->v[1] = v[1];
        p->v[2] = v[2];
        p->d.pad = 3;
        p->w30 = e->w4;
        p->w34 = e->w8;
        p->h38 = e->hC;
        colorMul(&c, &col, (En *)&e->c[0]);
        colorMul(&c1, &col, (En *)&e->c[1]);
        colorMul(&c2, &col, (En *)&e->c[2]);
        p->c[0] = c;
        p->c[1] = c1;
        p->c[2] = c2;
        m.vx = (v[0].vx + v[1].vx + v[2].vx) / 3;
        m.vy = (v[0].vy + v[1].vy + v[2].vy) / 3;
        m.vz = (v[0].vz + v[1].vz + v[2].vz) / 3;
        p->d.vx = (D_801C7E5C.vx - m.vx) / D_801C7E64 * 16;
        p->d.vy = (D_801C7E5C.vy - m.vy) / D_801C7E64 * 16;
        p->d.vz = (D_801C7E5C.vz - m.vz) / D_801C7E64 * 16;
        VectorNormalSS(&p->d, &p->n);
        p->n.vx >>= 8;
        p->n.vy >>= 8;
        p->n.vz >>= 8;
        t = 0x1C49 - m.vx;
        z = m.vz >> 2;
        x1 = (u32)(z >= 0 ? t - z : t + z) >> 6;
        x2 = D_801C7E64;
        p->h3C = x1;
        p->h3E = x2;
        x3 = rand();
        i--;
        e++;
        p->v[1].pad = 0;
        p->v[2].pad = x3 % 3;
    } while (i != 0);
}

void piecesFromCells(En3 *a, void *b) {
    SVECTOR v[4];
    CVECTOR c0, c1, c2, c3;
    SVECTOR m;
    s32 col = *(s32 *)&D_801C7E8C;
    s32 x, z, j, n, t, zz, s, k, r;
    En3 *e;
    SVECTOR *dd;
    Pt3 *p;

    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    dd = &D_801C7E5C;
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
                    p->u30.w = e->u0.w;
                    p->u34.w = e->u4.w;
                    p->h38 = e->h8;
                    p->c[0] = c0;
                    p->c[1] = c1;
                    p->c[2] = c2;
                } else {
                    p->v[0] = v[1];
                    p->v[1] = v[2];
                    p->v[2] = v[3];
                    p->u30.h[0] = e->u4.h[0];
                    p->u34.h[0] = e->h8;
                    p->h38 = e->hA;
                    p->c[0] = c1;
                    p->c[1] = c2;
                    p->c[2] = c3;
                }
                p->d.pad = 3;
                p->u30.h[1] = e->u0.h[1];
                p->u34.h[1] = e->u4.h[1];
                m.vx = (v[0].vx + v[1].vx + v[2].vx + v[3].vx) >> 2;
                m.vy = (v[0].vy + v[1].vy + v[2].vy + v[3].vy) >> 2;
                m.vz = (v[0].vz + v[1].vz + v[2].vz + v[3].vz) >> 2;
                p->d.vx = (D_801C7E5C.vx - m.vx) / D_801C7E64 * 16;
                p->d.vy = (dd->vy - m.vy) / D_801C7E64 * 16;
                p->d.vz = (dd->vz - m.vz) / D_801C7E64 * 16;
                VectorNormalSS(&p->d, &p->n);
                p->n.vx >>= 8;
                p->n.vy >>= 8;
                p->n.vz >>= 8;
                if (zz >= 0) {
                    p->h3C = (t - zz) >> 6;
                } else {
                    p->h3C = s;
                }
                p->h3E = D_801C7E64;
                r = rand();
                p->v[1].pad = 0;
                p->v[2].pad = r % 3;
            }
        }
    }
}

void commandSetPos(EffectMsg *arg0) {
    D_801C7E5C.vx = (u16) arg0->u[4];
    D_801C7E5C.vy = (u16) arg0->u[5];
    D_801C7E5C.vz = (u16) arg0->u[6];
}

void commandDestruct(EffectMsg *a) {
    s32 i;

    i = 0;
    D_801C7E58 = 0x181;
    D_801C7FD0 = 0;
    D_801C7FCC = a->h[2];
    D_801C7E64 = a->h[2];
    D_801C7FD4 = piecesFromGround(D_801C7FD8, 0);
    while ((D_801C7FC4 = lookupTarget(i)) != 0) {
        D_801C7E9C[i] = D_801C7FC4->actor;
        D_801C7FAC[i] = (0x1C49 - (D_801C7E9C[i]->pos.vx >> 12)) >> 6;
        D_801C7F7C[i].vx = (D_801C7E5C.vx - (D_801C7EBC[i].vx >> 12)) / D_801C7E64;
        D_801C7F7C[i].vy = (D_801C7E5C.vy - (D_801C7EBC[i].vy >> 12)) / D_801C7E64;
        D_801C7F7C[i].vz = (D_801C7E5C.vz - (D_801C7EBC[i].vz >> 12)) / D_801C7E64;
        i++;
    }
}

/* Start: put every model at its place on the end screen. */
void commandReturn(EffectMsg *e) {
    s32 i = 0;

    while ((D_801C7FC4 = lookupTarget(i)) != 0) {
        D_801C7E9C[i] = D_801C7FC4->actor;
        D_801C7E9C[i]->pos = D_801C7EBC[i];
        D_801C7E9C[i]->rot = D_801C7F1C[i];
        i++;
    }
    D_801C7E58 = 0x182;
    D_801C7FD0 = 0;
    D_801C7FD8->h12 = 0;
    D_801C7FCC = e->h[2];
}

void programStart(void) {
    s32 i;

    for (i = 0; (D_801C7FC4 = lookupTarget(i)) != 0; i++) {
        D_801C7E9C[i] = D_801C7FC4->actor;
        D_801C7EBC[i] = D_801C7E9C[i]->pos;
        D_801C7F1C[i] = D_801C7E9C[i]->rot;
        D_801C7F4C[i].vx = rand() % 40;
        D_801C7F4C[i].vy = rand() % 40;
        D_801C7F4C[i].vz = rand() % 40;
    }
    D_801C7E54 = 0;
    D_801C7E58 = 0;
    D_801C7FD0 = 0;
    D_801C7FCC = 0;
    D_801C7FD8 = resourceData(resourceFind(0x13, 0));
    toolsAddCommands(D_801C7DF4);
    effectScriptStart();
}

void programFrame(void) {
    s32 i;
    BattleChar *c;

    if (D_801C7E58 == 0x181) {
        i = 0;
        D_801C7FD0 += D_1F800010;
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        D_801C7FD4->w8 = 0x808080;
        piecesDraw(D_801C7FD4, i, i, (s32)D_8007EE0C);
        D_801C7FD8->h12 = 1;
        for (;; i++) {
            c = lookupTarget(i);
            D_801C7FC4 = c;
            if (c == 0) {
                break;
            }
            D_801C7E9C[i] = c->actor;
            if (D_801C7FAC[i] < D_801C7FD0) {
                if (D_801C7FD0 < D_801C7FCC + D_801C7FAC[i]) {
                    D_801C7E9C[i]->pos.vx += D_801C7F7C[i].vx * D_1F800010 << 12;
                    D_801C7E9C[i]->pos.vy += D_801C7F7C[i].vy * D_1F800010 << 12;
                    D_801C7E9C[i]->pos.vz += D_801C7F7C[i].vz * D_1F800010 << 12;
                    D_801C7E9C[i]->rot.vx += D_801C7F4C[i].vx * D_1F800010;
                    D_801C7E9C[i]->rot.vy += D_801C7F4C[i].vy * D_1F800010;
                    D_801C7E9C[i]->rot.vz += D_801C7F4C[i].vz * D_1F800010;
                }
            } else if (D_801C7FAC[i] < D_801C7FD0 - 0x32) {
                D_801C7E9C[i]->pos.vx += D_801C7F7C[i].vx * D_1F800010 << 10;
                D_801C7E9C[i]->pos.vz += D_801C7F7C[i].vz * D_1F800010 << 10;
            }
        }
    }
}

void programEnd(void) {
    piecesFree(D_801C7FD4);
    D_801C7FD8->h12 = 0;
    toolsRemoveCommands(D_801C7DF4);
}
