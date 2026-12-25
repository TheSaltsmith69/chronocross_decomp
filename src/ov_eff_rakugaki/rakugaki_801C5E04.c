#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C7B8C, see
 * docs/effect_commands.md). */
enum {
    EFC_RAKUGAKI = 0x180,   /* s DMY, s DMY */
    EFC_PAINT = 0x181,      /* s DMY, s DMY */
};

typedef struct {
    s32 a[8];
} M8;
typedef struct {
    s32 w0;
    s32 *w4;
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

extern s32 D_800A1204;
extern s32 D_800A1258;
extern M8 D_801C7B6C;
extern u8 D_801C7B8C[];
extern s32 D_801C7BD4;
extern s32 D_801C7BE4;
extern s32 D_801C7BE8;
extern u16 D_801C7BEC;
extern s32 D_801C7BF0;
extern Actor *D_801C7BF8;
extern BattleChar *D_801C7BFC;
extern u16 D_801C7C08;
extern u16 D_801C7C0A;
extern s32 D_801C7C0C;
extern SVECTOR D_801C7C10;
extern SVECTOR D_801C7C18;
extern s32 D_801C7C20;
extern SVECTOR D_801C7C28;
extern s32 D_801C7C30;
extern s32 D_801C7C34;
extern s32 D_801C7C38;
extern u16 D_801C7C48[];
extern CVECTOR D_801C7E48;
extern u16 D_801C7E4C;
extern u16 D_801C7E4E;
extern s32 *D_801C7E50;

void commandRakugaki(EffectMsg *a0);
void commandPaint(EffectMsg *a0);
void programStart(void);
void tileCopy(s32 x, s32 y, u16 id);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *arg0, CVECTOR *arg1);
void vertexToUv(s8 *ox, s8 *oy, SVECTOR *in);
void vertsBox(Oj **o, SVECTOR *v, SVECTOR *lo, SVECTOR *hi);
void actorDrawShaded(Actor *arg0, u32 *arg1);
void drawParts(Actor *obj, u32 *arg1);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_RAKUGAKI/EFC_PAINT run the effects, others go to the
 * default handler. Modes 0, EFC_RAKUGAKI, EFC_PAINT, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_RAKUGAKI:
        commandRakugaki(arg1);
        break;
    case EFC_PAINT:
        commandPaint(arg1);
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

void commandRakugaki(EffectMsg *a0) {
    s32 i;
    s32 a, b;
    u16 t;
    D_801C7BE4 = EFC_RAKUGAKI;
    D_801C7BE8 = 0;
    D_801C7C30 = a0->h[2];
    for (i = 0xFF; i >= 0; i--) {
        D_801C7C48[i] = i;
    }
    for (i = 0; i < 0x400; i++) {
        a = rand() % 256;
        b = rand() % 256;
        t = D_801C7C48[a];
        D_801C7C48[a] = D_801C7C48[b];
        D_801C7C48[b] = t;
    }
}

void commandPaint(EffectMsg *a0) {
    s32 v[4];
    BattleChar *p;
    Actor *q;
    D_801C7BE4 = EFC_PAINT;
    D_801C7BE8 = 0;
    D_801C7C30 = a0->h[2];
    p = lookupTarget(0);
    q = p->actor;
    D_801C7BFC = p;
    actorBoneMatrices(q);
    actorWorldMatrices(q);
    actorGetPointPos(q, 0xE, (VECTOR *)v);
    D_801C7C34 = v[1];
    D_801C7C38 = (-v[1] << 12) / D_801C7C30;
}

void programStart(void) {
    s32 v[4];
    BattleChar *p;
    Actor *s;
    BattleChar *q;
    D_801C7BD4 = 0;
    p = lookupTarget(0);
    D_801C7BFC = p;
    D_801C7BF8 = p->actor;
    actorBoneMatrices(D_801C7BF8);
    actorWorldMatrices(D_801C7BF8);
    actorGetPointPos(D_801C7BF8, 9, (VECTOR *)v);
    s = D_801C7BF8;
    D_801C7C10.vx = s->pos.vx >> 12;
    D_801C7C10.vy = s->pos.vy >> 12;
    D_801C7C10.vz = s->pos.vz >> 12;
    toolsAddCommands(D_801C7B8C);
    effectScriptStart();
    q = lookupCaster(0);
    D_801C7BFC = q;
    q->hC = 0x80;
    scriptStart(q->actor, 0x80, q->b1A);
}

/* Copy tile `id` (4x8) of a picture. */
void tileCopy(s32 x, s32 y, u16 id) { RECT r; DR_MOVE *p; s32 u, v; v = (id / 16) * 8; u = (id % 16) * 4; r.y = v + y; r.x = u + x; r.w = 4; r.h = 8; p = (DR_MOVE *)D_1F800014; D_1F800014 = (u8 *)p + 0x18; SetDrawMove(p, &r, u | 0x2C0, v + 0x100); AddPrim(D_8007EE0C + 10, p); }

void programFrame(void) {
    M8 m = D_801C7B6C;
    s32 i;

    D_801C7BF0 += D_1F800010;
    actorClearFlags(D_801C7BF8, ACTOR_HIDDEN);
    D_800A1274 = D_8007ED6C;
    actorSetMotionSpeed(D_801C7BF8, 0);
    actorUpdateMotion(D_801C7BF8);
    D_800A1258 = 0;
    switch (D_801C7BE4) {
    case EFC_PAINT:
        D_801C7BE8 += D_1F800010;
        D_801C7C0C = D_801C7C34 + (D_801C7C38 * D_801C7BE8 >> 12);
        actorSetFlags(D_801C7BF8, 0x40);
        actorDrawShaded(D_801C7BF8, D_8007EE0C);
        actorClearFlags(D_801C7BF8, 0x40);
        actorSetFlags(D_801C7BF8, ACTOR_HIDDEN);
        break;
    case EFC_RAKUGAKI:
        D_801C7BE8 += D_1F800010;
        if (D_801C7C30 < D_801C7BE8) {
            D_801C7BE4 = 0;
            actorClearFlags(D_801C7BF8, ACTOR_HIDDEN);
        }
        for (i = 0; i < D_1F800010; i++) {
            if (D_801C7BEC < 0x100) {
                tileCopy(0x280, 0x100, D_801C7C48[D_801C7BEC]);
                D_801C7BEC++;
            }
        }
        actorSetFlags(D_801C7BF8, 0x20);
        actorDrawShaded(D_801C7BF8, D_8007EE0C);
        actorClearFlags(D_801C7BF8, 0x20);
        actorSetFlags(D_801C7BF8, ACTOR_HIDDEN);
        break;
    }
}

void programEnd(void) {
    actorClearFlags(D_801C7BF8, ACTOR_HIDDEN);
    toolsRemoveCommands(D_801C7B8C);
}

void vertexColor(SVECTOR *arg0, CVECTOR *arg1)
{
    u8 __repair_frame[8];
  u8 var_a2;
  var_a2 = 0;
  if (D_801C7BE4 == EFC_PAINT)
  {
    if ((arg0->vy) < D_801C7C0C)
    {
      var_a2 = 0xFF;
    }
  }
  else
  {
    var_a2 = 0x80;
  }
  arg1->r = var_a2;
  arg1->g = var_a2;
  arg1->b = var_a2;
}

void vertexToUv(s8 *ox, s8 *oy, SVECTOR *in) { SVECTOR v; v.vx = in->vx; v.vy = in->vy; v.vz = in->vz; *ox = (v.vz - D_801C7C18.vz) * 127 / D_801C7C28.vz; *oy = (v.vy - D_801C7C18.vy) * 127 / D_801C7C28.vy; }

/* The box around all vertices. */
void vertsBox(Oj **o, SVECTOR *v, SVECTOR *lo, SVECTOR *hi) {
    s32 *p = (*o)->w4;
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

void actorDrawShaded(Actor *arg0, u32 *arg1) {
    SVECTOR *temp_s1;

    actorBoneMatrices(arg0);
    actorWorldMatrices(arg0);
    actorGetBox(arg0, (SVECTOR *)((s32)arg0 + 0x1E4), (SVECTOR *)((s32)arg0 + 0x1EC));
    shadowDraw(arg0, arg1);
    temp_s1 = D_800A123C;
    actorSkin(arg0, temp_s1, D_800A1240);
    vertsBox((Oj **)arg0, temp_s1, (SVECTOR *)(s32) &*(s32 *)&D_801C7C18, (SVECTOR *)(s32) &D_801C7C20);
    D_801C7C28.vx = (s16) (*(u16 *)(u8 *)(&D_801C7C20) - (u16)D_801C7C18.vx);
    D_801C7C28.vy = (s16) (*(u16 *)((u8 *)(&D_801C7C20) + 2) - (u16)D_801C7C18.vy);
    D_801C7C28.vz = (s16) (*(u16 *)((u8 *)(&D_801C7C20) + 4) - (u16)D_801C7C18.vz);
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

    D_801C7E50 = (s32 *)arg1;
    m0 = D_800A123C;
    nparts = *obj->model->meshes;
    m1 = D_800A1240;
    for (i = 0; i < nparts; i++) {
        D_801C7E48 = obj->colors[i];
        D_801C7E48.r = D_801C7E48.r * obj->color.r / 128;
        D_801C7E48.g = D_801C7E48.g * obj->color.g / 128;
        D_801C7E48.b = D_801C7E48.b * obj->color.b / 128;
        D_801C7C0A = obj->clut;
        D_801C7C08 = obj->tpage & 0xFF9F;
        cd = D_801C7E48.cd;
        D_801C7E48.cd = cd & 0xF2;
        D_801C7E48.cd |= 4;
        D_801C7C08 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801C7E48.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801C7E48.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801C7E48.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C7E48.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C7E48.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C7E48.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    drawTris(m0, m1, p->a, (Prim *)p->b);
                    break;
                case 0x2C:
                    drawQuads(m0, m1, p->a, (Prim2 *)p->b);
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
        D_801C7E4E = f0;
        D_801C7E4C = f1;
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
    p = (Pk *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    gte_stopz(&otz);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    if (D_801C7E48.cd & 0x10) {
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
    if (D_801C7E48.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7C0A + ((s16)D_801C7E4E << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7C08 + (s16)D_801C7E4C) << 16);
    *(u16 *)&p->uv2 = uv2;
    if (D_801C7E48.cd & 0x60) {
        vertexToUv((s8 *)&p->uv0.u, (s8 *)&p->uv0.v, a);
        vertexToUv((s8 *)&p->uv1.u, (s8 *)&p->uv1.v, b);
        vertexToUv((s8 *)&p->uv2.u, (s8 *)&p->uv2.v, c);
        if (!(D_801C7E48.cd & 0x80)) {
            p->uv1.c = ((D_801C7E48.cd & 0xC) << 3) | 0x9B;
            p->uv0.c = 0x3B90;
        }
        if (D_801C7E48.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&D_801C7E50[otz], p);
            p = (Pk *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801C7E48;
            p->c1 = D_801C7E48;
            p->c2 = D_801C7E48;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801C7E48.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7C0A + ((s16)D_801C7E4E << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7C08 + (s16)D_801C7E4C) << 16);
            *(u16 *)&p->uv2 = uv2;
        }
    }
    AddPrim(&D_801C7E50[otz], p);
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
        D_801C7E4E = f0;
        D_801C7E4C = f1;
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
    p = (Pk2 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&p->x3);
    if (D_801C7E48.cd & 0x10) {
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
    if (D_801C7E48.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7C0A + ((s16)D_801C7E4E << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7C08 + (s16)D_801C7E4C) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    if (D_801C7E48.cd & 0x60) {
        vertexToUv((s8 *)&p->uv0.u, (s8 *)&p->uv0.v, a);
        vertexToUv((s8 *)&p->uv1.u, (s8 *)&p->uv1.v, b);
        vertexToUv((s8 *)&p->uv2.u, (s8 *)&p->uv2.v, c);
        vertexToUv((s8 *)&p->uv3.u, (s8 *)&p->uv3.v, d);
        if (!(D_801C7E48.cd & 0x80)) {
            p->uv1.c = ((D_801C7E48.cd & 0xC) << 3) | 0x9B;
            p->uv0.c = 0x3B90;
        }
        if (D_801C7E48.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&D_801C7E50[otz], p);
            p = (Pk2 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            *(s32 *)&p->x0 = *(s32 *)&sxy[0];
            *(s32 *)&p->x1 = *(s32 *)&sxy[1];
            *(s32 *)&p->x2 = *(s32 *)&sxy[2];
            gte_stsxy(&p->x3);
            p->c0 = D_801C7E48;
            p->c1 = D_801C7E48;
            p->c2 = D_801C7E48;
            p->c3 = D_801C7E48;
            p->len = 0xC;
            p->c0.cd = 0x3C;
            if (D_801C7E48.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7C0A + ((s16)D_801C7E4E << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7C08 + (s16)D_801C7E4C) << 16);
            *(u16 *)&p->uv2 = uv2;
            *(u16 *)&p->uv3 = uv2 >> 16;
        }
    }
    AddPrim(&D_801C7E50[otz], p);
}
