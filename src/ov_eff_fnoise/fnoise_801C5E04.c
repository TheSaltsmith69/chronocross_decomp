#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C9390, see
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
    s16 h6;
    SVec3 v1;
    s16 hE;
    SVec3 v2;
    s16 h16;
    SVec3 v3;
    s16 h1E;
    u8 pad20[0xC];
    s8 b2C, b2D, b2E, b2F;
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
    union { struct { u8 u; u8 v; u16 h; } b; u32 w; } a[2];
    union { s16 h; u8 b[2]; } c;
    s16 h2A;
    s8 b2C, b2D, b2E, b2F;
} Tr2;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim2;
typedef struct {
    SVECTOR a;
    SVECTOR b;
    s16 h10, h12, h14, h16;
    SVECTOR d;
    u32 w20, w24;
    u16 h28, h2A;
    s8 b2C, b2D, b2E;
    u8 b2F;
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

extern s32 D_800A1204;
extern s32 D_800A1258;
extern Mt D_801C9370;
extern u8 D_801C9390[];
extern s32 D_801C93D8;
extern s32 D_801C93E8;
extern Ob *D_801C93EC;
extern s32 D_801C93F0;
extern s32 D_801C93F4;
extern s32 D_801C93F8;
extern s32 D_801C93FC;
extern s32 D_801C9400;
extern u16 D_801C9404[];
extern u16 D_801C9406[];
extern CVECTOR D_801C9408;
extern s16 D_801C940C[];
extern u16 D_801C940E;
extern Actor *D_801C9414;
extern BattleChar *D_801C9418;
extern u16 D_801C9424;
extern u16 D_801C9426;
extern s32 D_801C9428;
extern SVECTOR D_801C9430;
extern u16 D_801C9438;
extern u16 D_801C943A;
extern CVECTOR D_801C943C;
extern u16 D_801C9440;
extern u16 D_801C9442;
extern s32 *D_801C9444;
s32 memShrink(s32, s32);
void piecesDraw(Ob *, u16, u16, s32);
void pieceMakeQuad(SVECTOR *, SVECTOR *, SVECTOR *, SVECTOR *, s8 *, s8 *, s8 *, s8 *, u32, u32);

void piecesFree(Ob *arg0);
void rotatePoint(SVec3 *p, SVec3 *c, s16 angle, s16 axis);
void pieceDrawTri(Ob *o, Sh *s, s32 *ot);
void pieceDrawQuad(Ob *o, Sh2 *s, s32 *ot);
s32 pieceNext(void);
s32 piecesFromActor(Actor *arg0, s32 arg1);
void piecesFromParts(Actor *obj, s32 arg1);
void piecesFromTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void pieceMakeTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *d, CVECTOR *e, CVECTOR *f, u32 uv, u16 t);
void piecesFromQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void commandFreez();
void commandPExplode(EffectMsg *arg0);
void programStart(void);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *v, CVECTOR *c);
void actorDrawShaded(Actor *arg0, u32 *arg1);
void drawParts(Actor *obj, u32 *arg1);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim3 *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim4 *p);
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_FREEZ/EFC_P_EXPLODE run the effects, others go to the
 * default handler. Modes 0, EFC_FREEZ, EFC_P_EXPLODE, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_FREEZ:
        commandFreez(arg1);
        break;
    case EFC_P_EXPLODE:
        commandPExplode(arg1);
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

void piecesFree(Ob *arg0) {
    memFree(arg0->t);
    memFree(arg0);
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

void piecesDraw(Ob *h, u16 a, u16 g, s32 a3) {
    SVec3 d, c;
    Tr *t = h->t;
    u32 i;

    for (i = 0; i < h->n; i++) {
        t->hE += D_1F800010;
        d.vx = t->b2C * D_1F800010;
        d.vy = t->b2D * D_1F800010;
        d.vz = t->b2E * D_1F800010;
        d.vx = (d.vx * *&a) >> 12;
        d.vy = (d.vy * *&a) >> 12;
        d.vz = (d.vz * *&a) >> 12;
        d.vy += *&g * D_1F800010;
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
        if (t->b2F == 3) {
            c.vx /= 3;
            c.vy /= 3;
            c.vz /= 3;
            rotatePoint(&t->v0, &c, D_1F800010 * 100, t->h16);
            rotatePoint(&t->v1, &c, D_1F800010 * 100, t->h16);
            rotatePoint(&t->v2, &c, D_1F800010 * 100, t->h16);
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
            rotatePoint(&t->v0, &c, D_1F800010 * 100, t->h16);
            rotatePoint(&t->v1, &c, D_1F800010 * 100, t->h16);
            rotatePoint(&t->v2, &c, D_1F800010 * 100, t->h16);
            rotatePoint(&t->v3, &c, D_1F800010 * 100, t->h16);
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

void pieceDrawTri(Ob *o, Sh *s, s32 *ot) {
    s32 flg, otz;
    Pk *p;
    Pk *q = (Pk *)D_1F800014;

    p = q;
    D_1F800014 = (u8 *)q + 0x20;
    gte_ldv3(&s->v[0], &s->v[1], &s->v[2]);
    gte_rtpt();
    gte_stflg(&flg);
    if (flg >= 0) {
        gte_stsxy3((u8 *)q + 8, (u8 *)q + 0x10, (u8 *)q + 0x18);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= D_800A1204;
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

void pieceDrawQuad(Ob *o, Sh2 *s, s32 *ot) {
    s32 flg, otz;
    Pk2 *p;
    Pk2 *q = (Pk2 *)D_1F800014;

    p = q;
    D_1F800014 = (u8 *)q + 0x28;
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
        otz >>= D_800A1204;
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

s32 pieceNext(void) {
    s32 r = D_801C9400;
    D_801C93F8++;
    D_801C9400 = r + 0x30;
    return r;
}

s32 piecesFromActor(Actor *arg0, s32 arg1)
{
  s32 temp_s1;
  s32 new_var2;
  int new_var;
  temp_s1 = (s32)memAlloc(0x10, arg1, 6);
  *((s32 *) (temp_s1 + 4)) = (s32)memAlloc(0x1D4C0, arg1, 6);
  actorBoneMatrices(arg0);
  actorWorldMatrices(arg0);
  new_var = 4;
  actorSkin(arg0, D_800A123C, D_800A1240);
  SetRotMatrix(D_800A1274);
  SetTransMatrix(D_800A1274);
  D_801C9400 = *((s32 *) (temp_s1 + 4));
  D_801C93F8 = 0;
  D_801C93FC = temp_s1;
  if (1)
  {
    ((void (*)())piecesFromParts)(arg0);
    new_var2 = D_801C93F8;
    *((s32 *) temp_s1) = (s32) D_801C93F8;
    memShrink(*((s32 *) (temp_s1 + new_var)), new_var2 * 0x30);
  }
  return temp_s1;
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void piecesFromParts(Actor *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *m0, *m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    m0 = D_800A123C;
    nparts = *obj->model->meshes;
    m1 = D_800A1240;
    for (i = 0; i < nparts; i++) {
        D_801C9408 = obj->colors[i];
        D_801C9408.r = D_801C9408.r * obj->color.r / 128;
        D_801C9408.g = D_801C9408.g * obj->color.g / 128;
        D_801C9408.b = D_801C9408.b * obj->color.b / 128;
        *(s16 *)D_801C9406 = obj->clut;
        *(s16 *)D_801C9404 = obj->tpage & 0xFF9F;
        cd = D_801C9408.cd;
        D_801C9408.cd = cd & 0xF2;
        *(s16 *)D_801C9404 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801C9408.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801C9408.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801C9408.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C9408.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C9408.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C9408.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    piecesFromTris(m0, m1, p->a, (Prim *)p->b);
                    break;
                case 0x2C:
                    piecesFromQuads(m0, m1, p->a, (Prim2 *)p->b);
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
        D_801C940E = f0;
        D_801C940C[0] = f1;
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

#define D_801C9406_h7000 D_801C9406[0]

#define D_801C9404_h7000 D_801C9404[0]

void pieceMakeTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *d, CVECTOR *e, CVECTOR *f, u32 uv, u16 t) {
    Tr2 *p = (Tr2 *)pieceNext();

    p->v[0] = *a;
    p->v[1] = *b;
    p->v[2] = *c;
    p->b2F = 3;
    p->a[0].w = (uv & 0xFFFF) | ((D_801C9406_h7000 + ((s16)D_801C940E << 6)) << 16);
{
s32 v = (D_801C9404_h7000 + (s16)*(u16 *)D_801C940C) << 16;
p->c.h = t;
p->a[1].w = (uv >> 16) | v;
}
    if (D_801C9408.cd & 0x60) {
        p->a[0].b.u = (s8)d->r - 0x80;
        p->a[0].b.v = (s8)d->g - 0x80;
        p->a[1].b.u = (s8)e->r - 0x80;
        p->a[1].b.v = (s8)e->g - 0x80;
        p->c.b[0] = (s8)f->r - 0x80;
        p->c.b[1] = (s8)f->g - 0x80;
        p->a[1].b.h = ((D_801C9408.cd & 0xC) << 3) | 0x97;
        p->a[0].b.h = 0x3890;
    }
    p->b2C = ((s8)d->r + (s8)e->r + (s8)f->r) / 3;
    p->b2D = ((s8)d->g + (s8)e->g + (s8)f->g) / 3;
    p->b2E = ((s8)d->b + (s8)e->b + (s8)f->b) / 3;
    p->b2C = p->b2C * (rand() % 1024 + 0xC00) >> 12;
    p->b2D = p->b2D * (rand() % 1024 + 0xC00) >> 12;
    p->b2E = p->b2E * (rand() % 1024 + 0xC00) >> 12;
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
        D_801C940E = f0;
        D_801C940C[0] = f1;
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

void pieceMakeQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s8 *e, s8 *f, s8 *g, s8 *h, u32 m, u32 n) {
    s32 pad[4];
    Pt *p;

    p = (Pt *)pieceNext();
    p->a = *a;
    p->b = *b;
    *(SVECTOR *)&p->h10 = *c;
    p->d = *d;
    p->b2F = 4;
    *&p->w20 = (m & 0xFFFF) | (((u16)*(s16 *)D_801C9406 + ((s16)D_801C940E << 6)) << 16);
    p->w24 = (m >> 16) | ((D_801C9404[0] + D_801C940C[0]) << 16);
    p->h28 = n;
    p->h2A = n >> 16;
    if (D_801C9408.cd & 0x60) {
        ((u8 *)&p->w20)[0] = e[0] - 0x80;
        ((u8 *)&p->w20)[1] = e[1] - 0x80;
        ((u8 *)&p->w24)[0] = f[0] - 0x80;
        ((u8 *)&p->w24)[1] = f[1] - 0x80;
        ((u8 *)&p->h28)[0] = g[0] - 0x80;
        ((u8 *)&p->h28)[1] = g[1] - 0x80;
        ((u8 *)&p->h2A)[0] = h[0] - 0x80;
        ((u8 *)&p->h2A)[1] = h[1] - 0x80;
        ((u16 *)&p->w24)[1] = ((D_801C9408.cd & 0xC) << 3) | 0x97;
        ((u16 *)&p->w20)[1] = 0x3890;
    }
    p->b2C = (e[0] + f[0] + g[0] + h[0]) >> 2;
    p->b2D = (e[1] + f[1] + g[1] + h[1]) >> 2;
    p->b2E = (e[2] + f[2] + g[2] + h[2]) >> 2;
    p->b2C = p->b2C * (rand() % 0x400 + 0xC00) >> 12;
    p->b2D = p->b2D * (rand() % 0x400 + 0xC00) >> 12;
    p->b2E = p->b2E * (rand() % 0x400 + 0xC00) >> 12;
    p->h16 = rand() % 3;
}

void commandFreez() {
    D_801C93E8 = 0x180;
}

void commandPExplode(EffectMsg *arg0) {
    D_801C93E8 = 0x181;
    D_801C9438 = arg0->u[4];
    D_801C943A = arg0->u[5];
    actorUpdateMotion(D_801C9414);
    actorSetFlags(D_801C9414, 0x20);
    D_801C93EC = (Ob *)piecesFromActor(D_801C9414, 1);
    actorClearFlags(D_801C9414, 0x20);
    *(s32 *)((u8 *)D_801C93EC + 8) = 0x646464;
}

void programStart(void) {
    s32 v[4];
    BattleChar *p, *q;
    D_801C93D8 = 0;
    p = lookupTarget(0);
    D_801C9418 = p;
    D_801C9414 = p->actor;
    actorBoneMatrices(D_801C9414);
    actorWorldMatrices(D_801C9414);
    actorGetPointPos(D_801C9414, 9, (VECTOR *)v);
    D_801C9430.vx = v[0];
    D_801C9430.vy = 0;
    D_801C9430.vz = v[2];
    toolsAddCommands(D_801C9390);
    effectScriptStart();
    q = lookupCaster(0);
    D_801C9418 = q;
    q->hC = 0x80;
    scriptStart(q->actor, 0x80, q->b1A);
    semaphoreUp();
}

void programFrame(void) {
    Mt m = D_801C9370;
    s32 t;

    D_801C93F0 += D_1F800010;
    if (D_801C93E8 == 0x180) {
        D_801C93D8 += D_1F800010;
        D_801C9428 = (D_801C93D8 << 3) * 9000 >> 12;
    }
    actorClearFlags(D_801C9414, ACTOR_HIDDEN);
    D_800A1274 = D_8007ED6C;
    if (D_801C93E8 == 0x180) {
        actorSetMotionSpeed(D_801C9414, 0);
    } else {
        s32 k = D_1F800010;
        actorSetMotionSpeed(D_801C9414, k << 6);
    }
    if (D_801C93E8 == 0x181) {
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        if (D_801C93EC->c.r - D_1F800010 * 2 < 0) {
            *(s32 *)&D_801C93EC->c.r = 0;
        } else {
            D_801C93EC->c.r -= D_1F800010 * 2;
            D_801C93EC->c.g -= D_1F800010 * 2;
            D_801C93EC->c.b -= D_1F800010 * 2;
        }
        piecesDraw(D_801C93EC, D_801C9438, D_801C943A, (s32)D_8007EE0C);
        actorClearFlags(D_801C9414, ACTOR_HIDDEN);
    } else {
        actorUpdateMotion(D_801C9414);
        D_800A1258 = 0;
        actorSetFlags(D_801C9414, 0x40);
        actorDrawShaded(D_801C9414, D_8007EE0C);
        actorClearFlags(D_801C9414, 0x40);
        actorSetFlags(D_801C9414, ACTOR_HIDDEN);
    }
    D_801C93F4 += D_1F800010;
}

void programEnd(void) {
    actorClearFlags(D_801C9414, ACTOR_HIDDEN);
    if (D_801C93EC != 0) {
        piecesFree(D_801C93EC);
    }
    toolsRemoveCommands(D_801C9390);
}

/* Shade a vertex by its distance from the centre. */
void vertexColor(SVECTOR *v, CVECTOR *c) {
    SVECTOR d;
    s32 r, k;

    d.vy = D_801C9430.vy - v->vy;
    d.vz = D_801C9430.vz - v->vz;
    r = d.vy * d.vy + d.vz * d.vz;
    r = SquareRoot0(r);
    if (r < D_801C9428 / 2) {
        k = 100;
    } else {
        k = (r < D_801C9428) ? 64 : 0;
    }
    c->r = k;
    c->g = k;
    c->b = k;
}

void actorDrawShaded(Actor *arg0, u32 *arg1) {
    actorBoneMatrices(arg0);
    actorWorldMatrices(arg0);
    actorGetBox(arg0, (SVECTOR *)((s32)arg0 + 0x1E4), (SVECTOR *)((s32)arg0 + 0x1EC));
    shadowDraw(arg0, arg1);
    actorSkin(arg0, D_800A123C, D_800A1240);
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    drawParts(arg0, arg1);
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void drawParts(Actor *obj, u32 *arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *m0, *m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801C9444 = (s32 *)arg1;
    m0 = D_800A123C;
    nparts = *obj->model->meshes;
    m1 = D_800A1240;
    for (i = 0; i < nparts; i++) {
        D_801C943C = obj->colors[i];
        D_801C943C.r = D_801C943C.r * obj->color.r / 128;
        D_801C943C.g = D_801C943C.g * obj->color.g / 128;
        D_801C943C.b = D_801C943C.b * obj->color.b / 128;
        D_801C9426 = obj->clut;
        D_801C9424 = obj->tpage & 0xFF9F;
        cd = D_801C943C.cd;
        D_801C943C.cd = cd & 0xF2;
        D_801C943C.cd |= 4;
        D_801C9424 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801C943C.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801C943C.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801C943C.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C943C.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C943C.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C943C.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    drawTris(m0, m1, p->a, (Prim3 *)p->b);
                    break;
                case 0x2C:
                    drawQuads(m0, m1, p->a, (Prim4 *)p->b);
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
        D_801C9442 = f0;
        D_801C9440 = f1;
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
    p = (Pk3 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    gte_stopz(&otz);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    if (D_801C943C.cd & 0x10) {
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
    otz >>= D_800A1204;
    vertexColor(a, &p->c0);
    vertexColor(b, &p->c1);
    vertexColor(c, &p->c2);
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801C943C.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C9426 + ((s16)D_801C9442 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C9424 + (s16)D_801C9440) << 16);
    *(u16 *)&p->uv2 = uv2;
    if (D_801C943C.cd & 0x60) {
        p->uv0.u = (s8)n0->r - 0x80;
        p->uv0.v = (s8)n0->g - 0x80;
        p->uv1.u = (s8)n1->r - 0x80;
        p->uv1.v = (s8)n1->g - 0x80;
        p->uv2.u = (s8)n2->r - 0x80;
        p->uv2.v = (s8)n2->g - 0x80;
        if (!(D_801C943C.cd & 0x80)) {
            p->uv1.c = ((D_801C943C.cd & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3890;
        }
        if (D_801C943C.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&D_801C9444[otz], p);
            p = (Pk3 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801C943C;
            p->c1 = D_801C943C;
            p->c2 = D_801C943C;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801C943C.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C9426 + ((s16)D_801C9442 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C9424 + (s16)D_801C9440) << 16);
            *(u16 *)&p->uv2 = uv2;
        }
    }
    AddPrim(&D_801C9444[otz], p);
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
        D_801C9442 = f0;
        D_801C9440 = f1;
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
    p = (Pk4 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&p->x3);
    if (D_801C943C.cd & 0x10) {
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
    otz >>= D_800A1204;
    if (otz >> (0xE - D_800A1204)) return;
    vertexColor(a, &p->c0);
    vertexColor(b, &p->c1);
    vertexColor(c, &p->c2);
    vertexColor(d, &p->c3);
    p->len = 0xC;
    p->c0.cd = 0x3C;
    if (D_801C943C.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C9426 + ((s16)D_801C9442 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C9424 + (s16)D_801C9440) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    if (D_801C943C.cd & 0x60) {
        p->uv0.u = (s8)n0->r - 0x80;
        p->uv0.v = (s8)n0->g - 0x80;
        p->uv1.u = (s8)n1->r - 0x80;
        p->uv1.v = (s8)n1->g - 0x80;
        p->uv2.u = (s8)n2->r - 0x80;
        p->uv2.v = (s8)n2->g - 0x80;
        p->uv3.u = (s8)n3->r - 0x80;
        p->uv3.v = (s8)n3->g - 0x80;
        if (!(D_801C943C.cd & 0x80)) {
            p->uv1.c = ((D_801C943C.cd & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3890;
        }
        if (D_801C943C.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&D_801C9444[otz], p);
            p = (Pk4 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            *(s32 *)&p->x0 = *(s32 *)&sxy[0];
            *(s32 *)&p->x1 = *(s32 *)&sxy[1];
            *(s32 *)&p->x2 = *(s32 *)&sxy[2];
            gte_stsxy(&p->x3);
            p->c0 = D_801C943C;
            p->c1 = D_801C943C;
            p->c2 = D_801C943C;
            p->c3 = D_801C943C;
            p->len = 0xC;
            p->c0.cd = 0x3C;
            if (D_801C943C.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C9426 + ((s16)D_801C9442 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C9424 + (s16)D_801C9440) << 16);
            *(u16 *)&p->uv2 = uv2;
            *(u16 *)&p->uv3 = uv2 >> 16;
        }
    }
    AddPrim(&D_801C9444[otz], p);
}
