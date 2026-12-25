#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C7774, see
 * docs/effect_commands.md). */
enum {
    EFC_ERASE = 0x180,
    EFC_HMODE = 0x181,   /* s VEL, s DMY */
    EFC_WMODE = 0x182,   /* s VEL, s DMY */
};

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
extern u8 D_801C7774[];
extern s32 D_801C77D4;
extern s32 D_801C77D8;
extern s32 D_801C77DC;
extern s32 D_801C77E0;
extern BattleChar *D_801C77EC;
extern u16 D_801C77F8[];
extern s32 D_801C7A0C;
extern s32 D_801C7A10;
extern s32 D_801C7A14;
extern s32 D_801C7A18;
extern s32 D_801C7A1C;
extern VECTOR D_801C7A28;
extern s32 D_801C7A30;
extern u16 D_801C7A38;
extern u16 D_801C7A3A;
extern CVECTOR D_801C7A3C;
extern u16 D_801C7A40;
extern u16 D_801C7A42;
extern s32 *D_801C7A44;

void commandErase(EffectMsg *a0);
void commandHmode(EffectMsg *arg0);
void commandWmode(EffectMsg *arg0);
void programStart(void);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *pos, CVECTOR *out, CVECTOR *in);
void actorDrawShaded(Actor *arg0, u32 *arg1);
void drawParts(Actor *obj, u32 *arg1);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_ERASE/EFC_HMODE/EFC_WMODE run the effects, others
 * go to the default handler. Modes 0, EFC_ERASE, EFC_HMODE, EFC_WMODE, 1 return `ret` unset (the original returns
 * $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_ERASE:
        commandErase(arg1);
        break;
    case EFC_HMODE:
        commandHmode(arg1);
        break;
    case EFC_WMODE:
        commandWmode(arg1);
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

void commandErase(EffectMsg *a0) {
    BattleChar *p;
    Actor *q;

    D_801C77D8 = 0x180;
    D_801C77DC = 0;
    D_801C77E0 = a0->h[2];
    p = lookupCaster(0);
    q = p->actor;
    D_801C77EC = p;
    actorSetFlags(q, ACTOR_TRANSLUCENT);
    D_801C7A1C = 0;
}

void commandHmode(EffectMsg *arg0) {
    D_801C7A0C = 0;
    D_801C7A1C = 1;
    D_801C7A14 = (s32) arg0->h[4];
}

void commandWmode(EffectMsg *arg0) {
    D_801C7A10 = 0;
    D_801C7A1C = 2;
    D_801C7A18 = (s32) arg0->h[4];
}

void programStart(void) {
    RECT r;
    Actor *k;
    u16 w;
    s32 i;

    D_801C77EC = lookupCaster(0);
    k = D_801C77EC->actor;
    D_801C7A28.vx = k->pos.vx >> 12;
    D_801C7A28.vy = k->pos.vy >> 12;
    D_801C7A28.vz = k->pos.vz >> 12;
    actorClearFlags(k, 0x40);
    w = 0xFFFF;
    for (i = 0xFF; i >= 0; i--) {
        D_801C77F8[i] = w;
    }
    r.x = 0x100;
    r.y = 0xEC;
    r.w = 0x100;
    r.h = 1;
    LoadImage(&r, D_801C77F8);
    DrawSync(0);
    r.y++;
    LoadImage(&r, D_801C77F8);
    DrawSync(0);
    toolsAddCommands(D_801C7774);
    effectScriptStart();
}

/* Per-frame update: advances the timer, moves the actor along the active axis and draws it twice,
   the second time with the effect CLUT. */
void programFrame(void) {
    BattleChar *h;
    Actor *obj;
    u16 clut;
    u8 unused[8];

    D_801C77D4 += D_1F800010;
    h = lookupCaster(0);
    D_801C77EC = h;
    obj = h->actor;
    if (D_801C77D8 == 0x180) {
        D_801C77DC += D_1F800010;
        if (D_801C77E0 < D_801C77DC) {
            D_801C77D8 = 0;
            actorClearFlags(obj, ACTOR_TRANSLUCENT);
            return;
        }
        if (D_801C7A1C == 1) {
            D_801C7A0C -= D_801C7A14 * D_1F800010;
        } else if (D_801C7A1C == 2) {
            D_801C7A10 += D_801C7A18 * D_1F800010;
        }
        actorClearFlags(obj, ACTOR_HIDDEN);
        D_800A1258 = 0;
        D_800A1274 = D_8007ED6C;
        actorUpdateMotion(obj);
        actorBoneMatrices(obj);
        actorWorldMatrices(obj);
        actorSetBlend(obj, 1);
        actorDrawShaded(obj, D_8007EE0C);
        clut = obj->clut;
        obj->clut = 0x3B10;
        actorSetBlend(obj, 2);
        actorDrawShaded(obj, D_8007EE0C);
        obj->clut = clut;
        actorSetFlags(obj, ACTOR_HIDDEN);
    }
}

void programEnd(void) {
    Actor *temp_s0;
    BattleChar *temp_v0;

    temp_v0 = lookupCaster(0);
    temp_s0 = temp_v0->actor;
    D_801C77EC = temp_v0;
    actorStartMotion(temp_s0, 1, 1);
    temp_s0->loop = 1;
    toolsRemoveCommands(D_801C7774);
}

/* Vertex colour for the effect: full brightness unless EFC_ERASE hides vertices above the
   current height, or (in phase 2) within a band around the sweep position. */
void vertexColor(SVECTOR *pos, CVECTOR *out, CVECTOR *in) {
    u8 unused[8];
    s32 scale;
    s32 sweep, z, band, d;

    scale = 0x80;
    if (D_801C77D8 == 0x180) {
        scale = (pos->vy <= D_801C7A0C) << 7;
        if (D_801C7A1C == 2) {
            sweep = D_801C7A30;
            z = pos->vz;
            band = D_801C7A10;
            d = sweep - z;
            if ((d < 0 ? z - sweep : d) < band) {
                scale = 0;
            }
        }
    }
    out->r = (scale * in->r) >> 7;
    out->g = (scale * in->g) >> 7;
    out->b = (scale * in->b) >> 7;
}

void actorDrawShaded(Actor *arg0, u32 *arg1)
{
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

    D_801C7A44 = (s32 *)arg1;
    m0 = D_800A123C;
    nparts = *obj->model->meshes;
    m1 = D_800A1240;
    for (i = 0; i < nparts; i++) {
        D_801C7A3C = obj->colors[i];
        D_801C7A3C.r = D_801C7A3C.r * obj->color.r / 128;
        D_801C7A3C.g = D_801C7A3C.g * obj->color.g / 128;
        D_801C7A3C.b = D_801C7A3C.b * obj->color.b / 128;
        D_801C7A3A = obj->clut;
        D_801C7A38 = obj->tpage;
        if (!(obj->flags & 2)) {
            D_801C7A38 &= 0xFF9F;
            D_801C7A38 |= (D_801C7A3C.cd & 0xC) << 3;
        }
        D_801C7A3C.cd &= 0xF2;
        if (obj->flags & 2) {
            D_801C7A3C.cd |= 2;
        }
        if (obj->flags & 0x20) {
            D_801C7A3C.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C7A3C.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C7A3C.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C7A3C.cd & 1)) {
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
        D_801C7A42 = f0;
        D_801C7A40 = f1;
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
    if (D_801C7A3C.cd & 0x10) {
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
    vertexColor(a, &p->c0, &D_801C7A3C);
    vertexColor(b, &p->c1, &D_801C7A3C);
    vertexColor(c, &p->c2, &D_801C7A3C);
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801C7A3C.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7A3A + ((s16)D_801C7A42 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7A38 + (s16)D_801C7A40) << 16);
    *(u16 *)&p->uv2 = uv2;
    if (D_801C7A3C.cd & 0x60) {
        p->uv0.u = (s8)n0->r - 0x80;
        p->uv0.v = (s8)n0->g - 0x80;
        p->uv1.u = (s8)n1->r - 0x80;
        p->uv1.v = (s8)n1->g - 0x80;
        p->uv2.u = (s8)n2->r - 0x80;
        p->uv2.v = (s8)n2->g - 0x80;
        if (!(D_801C7A3C.cd & 0x80)) {
            p->uv1.c = ((D_801C7A3C.cd & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3AD0;
        }
        if (D_801C7A3C.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&D_801C7A44[otz], p);
            p = (Pk *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801C7A3C;
            p->c1 = D_801C7A3C;
            p->c2 = D_801C7A3C;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801C7A3C.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7A3A + ((s16)D_801C7A42 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7A38 + (s16)D_801C7A40) << 16);
            *(u16 *)&p->uv2 = uv2;
        }
    }
    AddPrim(&D_801C7A44[otz], p);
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
        D_801C7A42 = f0;
        D_801C7A40 = f1;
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
    if (D_801C7A3C.cd & 0x10) {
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
    vertexColor(a, &p->c0, &D_801C7A3C);
    vertexColor(b, &p->c1, &D_801C7A3C);
    vertexColor(c, &p->c2, &D_801C7A3C);
    vertexColor(d, &p->c3, &D_801C7A3C);
    p->len = 0xC;
    p->c0.cd = 0x3C;
    if (D_801C7A3C.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7A3A + ((s16)D_801C7A42 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7A38 + (s16)D_801C7A40) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    if (D_801C7A3C.cd & 0x60) {
        p->uv0.u = (s8)n0->r - 0x80;
        p->uv0.v = (s8)n0->g - 0x80;
        p->uv1.u = (s8)n1->r - 0x80;
        p->uv1.v = (s8)n1->g - 0x80;
        p->uv2.u = (s8)n2->r - 0x80;
        p->uv2.v = (s8)n2->g - 0x80;
        p->uv3.u = (s8)n3->r - 0x80;
        p->uv3.v = (s8)n3->g - 0x80;
        if (!(D_801C7A3C.cd & 0x80)) {
            p->uv1.c = ((D_801C7A3C.cd & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3AD0;
        }
        if (D_801C7A3C.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&D_801C7A44[otz], p);
            p = (Pk2 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            *(s32 *)&p->x0 = *(s32 *)&sxy[0];
            *(s32 *)&p->x1 = *(s32 *)&sxy[1];
            *(s32 *)&p->x2 = *(s32 *)&sxy[2];
            gte_stsxy(&p->x3);
            p->c0 = D_801C7A3C;
            p->c1 = D_801C7A3C;
            p->c2 = D_801C7A3C;
            p->c3 = D_801C7A3C;
            p->len = 0xC;
            p->c0.cd = 0x3C;
            if (D_801C7A3C.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7A3A + ((s16)D_801C7A42 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7A38 + (s16)D_801C7A40) << 16);
            *(u16 *)&p->uv2 = uv2;
            *(u16 *)&p->uv3 = uv2 >> 16;
        }
    }
    AddPrim(&D_801C7A44[otz], p);
}
