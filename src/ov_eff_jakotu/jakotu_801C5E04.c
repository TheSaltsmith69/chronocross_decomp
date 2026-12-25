#include "effect.h"

typedef struct {
    s32 w[8];
} Mt;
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
extern Mt D_801C76F8;
extern s32 D_801C7718;
extern s32 D_801C7724;
extern s32 D_801C7728;
extern Actor *D_801C772C;
extern BattleChar *D_801C7730;
extern u16 D_801C773C;
extern u16 D_801C773E;
extern s32 D_801C7740;
extern SVECTOR D_801C7744;
extern CVECTOR D_801C774C;
extern u16 D_801C7750;
extern u16 D_801C7752;
extern s32 *D_801C7754;

void func_801C5E9C(void);
void func_801C5F4C(void);
void func_801C61E0(void);
void func_801C6208(SVECTOR *a, CVECTOR *c);
void func_801C6324(Actor *arg0, u32 *arg1);
void func_801C63C0(Actor *obj, u32 *arg1);
void func_801C6660(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void func_801C6990(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2);
void func_801C6DD4(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void func_801C71CC(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2);

/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5E9C();
        break;
    case 1:
        func_801C5F4C();
        break;
    case 2:
        func_801C61E0();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

void func_801C5E9C(void) {
    VECTOR v;

    D_801C7718 = 0;
    D_801C7730 = func_8003099C(0);
    D_801C772C = D_801C7730->actor;
    actorBoneMatrices(D_801C772C);
    actorWorldMatrices(D_801C772C);
    actorGetPointPos(D_801C772C, 9, &v);
    D_801C7744.vx = v.vx;
    D_801C7744.vy = v.vy;
    D_801C7744.vz = v.vz;
    func_8002E5B8();
    D_801C7730 = func_8003099C(0);
    D_801C7730->hC = 0x80;
    scriptStart(D_801C7730->actor, 0x80, D_801C7730->b1A);
}

void func_801C5F4C(void) {
    Mt m = D_801C76F8;
    RECT r;
    s32 n, t;
    s32 h;
    void *p;

    D_801C7728 += D_1F800010;
    if (D_801C7728 > 600) {
        D_801C7718 += D_1F800010;
        if (D_801C7724 == 0) {
            D_801C7740 = (D_801C7718 << 3) * 6000 >> 12;
            if (D_801C7740 > 880) {
                D_801C7724 = 1;
                D_801C7718 = 0;
            }
        } else if (D_801C7724 == 2) {
            D_801C7740 = (D_801C7718 << 3) * 11000 >> 12;
        } else if (D_801C7718 > 50) {
            D_801C7724 = 2;
            D_801C7718 = 0;
        }
    }
    actorClearFlags(D_801C772C, ACTOR_HIDDEN);
    D_800A1274 = D_8007ED6C;
    t = D_1F800010;
    actorSetMotionSpeed(D_801C772C, (s16)(t << 6));
    actorUpdateMotion(D_801C772C);
    actorSetFlags(D_801C772C, 0x40);
    func_801C6324(D_801C772C, D_8007EE0C);
    actorClearFlags(D_801C772C, 0x40);
    actorSetFlags(D_801C772C, ACTOR_HIDDEN);
    n = D_1F800010;
    if (n != 0) {
        p = func_8003D8F4(n << 9, 1, (h = n << 1, 6));
        r.x = 0x1C0;
        r.y = 0x100;
        r.w = 0x80;
        r.h = h;
        StoreImage(&r, p);
        DrawSync(0);
        r.x = 0x1C0;
        r.y = h + 0x100;
        r.w = 0x80;
        r.h = 0x100 - h;
        MoveImage(&r, 0x1C0, 0x100);
        DrawSync(0);
        r.x = 0x1C0;
        r.y = 0x200 - h;
        r.w = 0x80;
        r.h = h;
        LoadImage(&r, p);
        DrawSync(0);
        func_8003D504(p);
    }
}

void func_801C61E0(void) {
    actorClearFlags(D_801C772C, ACTOR_HIDDEN);
}

/* Grey level for a point from its distance to the ring centre. */
void func_801C6208(SVECTOR *a, CVECTOR *c) {
    SVECTOR d;
    s32 r;
    s32 n = 0;

    d.vy = D_801C7744.vy - a->vy;
    d.vz = D_801C7744.vz - a->vz;
    r = SquareRoot0(d.vy * d.vy + d.vz * d.vz);
    switch (D_801C7724) {
    case 0:
    case 1:
        if (r < D_801C7740 / 2) {
            n = 0xC8;
        } else {
            n = r < D_801C7740 ? 0x80 : 0;
        }
        break;
    case 2:
        if (r >= D_801C7740 / 2) {
            n = 0xC8;
            if (r < D_801C7740) {
                n = 0x80;
            }
        }
        break;
    }
    c->r = n;
    c->g = n;
    c->b = n;
}

void func_801C6324(Actor *arg0, u32 *arg1) {
    actorBoneMatrices(arg0);
    actorWorldMatrices(arg0);
    actorGetBox(arg0, (SVECTOR *)((s32)arg0 + 0x1E4), (SVECTOR *)((s32)arg0 + 0x1EC));
    func_800AB82C(arg0, arg1);
    func_80020E94(arg0, D_800A123C, D_800A1240);
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    func_801C63C0(arg0, arg1);
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C63C0(Actor *obj, u32 *arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *m0, *m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801C7754 = (s32 *)arg1;
    m0 = D_800A123C;
    nparts = *obj->model->meshes;
    m1 = D_800A1240;
    for (i = 0; i < nparts; i++) {
        D_801C774C = obj->colors[i];
        D_801C774C.r = D_801C774C.r * obj->color.r / 128;
        D_801C774C.g = D_801C774C.g * obj->color.g / 128;
        D_801C774C.b = D_801C774C.b * obj->color.b / 128;
        D_801C773E = obj->clut;
        D_801C773C = obj->tpage & 0xFF9F;
        cd = D_801C774C.cd;
        D_801C774C.cd = (cd & 0xF2) | 4;
        D_801C773C |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801C774C.cd |= 2;
        }
        if (obj->flags & 0x20) {
            D_801C774C.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C774C.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C774C.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C774C.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6660(m0, m1, p->a, (Prim *)p->b);
                    break;
                case 0x2C:
                    func_801C6DD4(m0, m1, p->a, (Prim2 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6660(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p) {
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
        D_801C7752 = f0;
        D_801C7750 = f1;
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
        func_801C6990(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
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

void func_801C6990(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2) {
    s32 sz[4];
    s32 flg, otz;
    Pk *p = (Pk *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    if (otz <= 0) return;
    if (flg < 0) return;
    gte_stopz(&otz);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    if (D_801C774C.cd & 0x10) {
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
    func_801C6208(a, &p->c0);
    func_801C6208(b, &p->c1);
    func_801C6208(c, &p->c2);
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801C774C.cd & 2) {
        func_80011474(p, 1);
    } else {
        func_80011474(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C773E + ((s16)D_801C7752 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C773C + (s16)D_801C7750) << 16);
    *(u16 *)&p->uv2 = uv2;
    if (D_801C774C.cd & 0x60) {
        p->uv0.u = (s8)n0->r - 0x80;
        p->uv0.v = (s8)n0->g - 0x80;
        p->uv1.u = (s8)n1->r - 0x80;
        p->uv1.v = (s8)n1->g - 0x80;
        p->uv2.u = (s8)n2->r - 0x80;
        p->uv2.v = (s8)n2->g - 0x80;
        if (!(D_801C774C.cd & 0x80)) {
            p->uv1.c = ((D_801C774C.cd & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3AD0;
        }
        if (D_801C774C.cd & 0x40) {
            func_80011474(p, 1);
            AddPrim(&D_801C7754[otz], p);
            p = (Pk *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801C774C;
            p->c1 = D_801C774C;
            p->c2 = D_801C774C;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801C774C.cd & 2) {
                func_80011474(p, 1);
            } else {
                func_80011474(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C773E + ((s16)D_801C7752 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C773C + (s16)D_801C7750) << 16);
            *(u16 *)&p->uv2 = uv2;
        }
    }
    AddPrim(&D_801C7754[otz], p);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6DD4(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p) {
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
        D_801C7752 = f0;
        D_801C7750 = f1;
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
        func_801C71CC(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

void func_801C71CC(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2) {
    Xy sxy[4];
    s32 sz[4];
    s32 flg, otz;
    Pk2 *p = (Pk2 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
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
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&p->x3);
    if (D_801C774C.cd & 0x10) {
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
    func_801C6208(a, &p->c0);
    func_801C6208(b, &p->c1);
    func_801C6208(c, &p->c2);
    func_801C6208(d, &p->c3);
    p->len = 0xC;
    p->c0.cd = 0x3C;
    if (D_801C774C.cd & 2) {
        func_80011474(p, 1);
    } else {
        func_80011474(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C773E + ((s16)D_801C7752 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C773C + (s16)D_801C7750) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    if (D_801C774C.cd & 0x60) {
        p->uv0.u = (s8)n0->r - 0x80;
        p->uv0.v = (s8)n0->g - 0x80;
        p->uv1.u = (s8)n1->r - 0x80;
        p->uv1.v = (s8)n1->g - 0x80;
        p->uv2.u = (s8)n2->r - 0x80;
        p->uv2.v = (s8)n2->g - 0x80;
        p->uv3.u = (s8)n3->r - 0x80;
        p->uv3.v = (s8)n3->g - 0x80;
        if (!(D_801C774C.cd & 0x80)) {
            p->uv1.c = ((D_801C774C.cd & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3AD0;
        }
        if (D_801C774C.cd & 0x40) {
            func_80011474(p, 1);
            AddPrim(&D_801C7754[otz], p);
            p = (Pk2 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            *(s32 *)&p->x0 = *(s32 *)&sxy[0];
            *(s32 *)&p->x1 = *(s32 *)&sxy[1];
            *(s32 *)&p->x2 = *(s32 *)&sxy[2];
            gte_stsxy(&p->x3);
            p->c0 = D_801C774C;
            p->c1 = D_801C774C;
            p->c2 = D_801C774C;
            p->c3 = D_801C774C;
            p->len = 0xC;
            p->c0.cd = 0x3C;
            if (D_801C774C.cd & 2) {
                func_80011474(p, 1);
            } else {
                func_80011474(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C773E + ((s16)D_801C7752 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C773C + (s16)D_801C7750) << 16);
            *(u16 *)&p->uv2 = uv2;
            *(u16 *)&p->uv3 = uv2 >> 16;
        }
    }
    AddPrim(&D_801C7754[otz], p);
}
