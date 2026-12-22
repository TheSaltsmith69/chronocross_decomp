#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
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

typedef struct { s32 *m; u8 p[8]; s16 hC; u8 p2[0xC]; u8 b1A; } Ac_h5E9C;
typedef struct { s16 x, y, z; } SV_h5E9C;
typedef struct { s32 x, y, z, pad; } V3_h5E9C;
extern s32 D_801C7718_h5E9C asm("D_801C7718");
extern Ac_h5E9C *D_801C7730_h5E9C asm("D_801C7730");
extern s32 *D_801C772C_h5E9C asm("D_801C772C");
extern SV_h5E9C D_801C7744_h5E9C asm("D_801C7744");
extern Ac_h5E9C *func_8003099C_h5E9C(s32) asm("func_8003099C");
extern void func_80094140_h5E9C(s32 *) asm("func_80094140");
extern void func_80094318_h5E9C(s32 *) asm("func_80094318");
extern void func_8009789C_h5E9C(s32 *, s32, V3_h5E9C *) asm("func_8009789C");
extern void func_8002E5B8_h5E9C() asm("func_8002E5B8");
extern void func_8009B0D8_h5E9C(s32 *, s32, s32) asm("func_8009B0D8");
void func_801C5E9C(void) {
    V3_h5E9C v;

    D_801C7718_h5E9C = 0;
    D_801C7730_h5E9C = func_8003099C_h5E9C(0);
    D_801C772C_h5E9C = D_801C7730_h5E9C->m;
    func_80094140_h5E9C(D_801C772C_h5E9C);
    func_80094318_h5E9C(D_801C772C_h5E9C);
    func_8009789C_h5E9C(D_801C772C_h5E9C, 9, &v);
    D_801C7744_h5E9C.x = v.x;
    D_801C7744_h5E9C.y = v.y;
    D_801C7744_h5E9C.z = v.z;
    func_8002E5B8_h5E9C();
    D_801C7730_h5E9C = func_8003099C_h5E9C(0);
    D_801C7730_h5E9C->hC = 0x80;
    func_8009B0D8_h5E9C(D_801C7730_h5E9C->m, 0x80, D_801C7730_h5E9C->b1A);
}

typedef struct { s16 x, y, w, h; } Rc_h5F4C;
typedef struct { s32 w[8]; } Mt_h5F4C;
extern s16 D_1F800010_h5F4C asm("D_1F800010");
extern s32 D_801C7728_h5F4C asm("D_801C7728");
extern Mt_h5F4C D_801C76F8_h5F4C asm("D_801C76F8");
extern s32 D_801C772C_h5F4C asm("D_801C772C");
extern s32 D_801C7718_h5F4C asm("D_801C7718");
extern s32 D_801C7724_h5F4C asm("D_801C7724");
extern s32 D_801C7740_h5F4C asm("D_801C7740");
extern void func_800961A4_h5F4C(s32, s32) asm("func_800961A4");
extern s32 D_8007ED6C_h5F4C asm("D_8007ED6C");
extern s32 D_800A1274_h5F4C asm("D_800A1274");
extern void func_80096354_h5F4C(s32, s32) asm("func_80096354");
extern void func_80096888_h5F4C(s32) asm("func_80096888");
extern void func_80096190_h5F4C(s32, s32) asm("func_80096190");
extern s32 D_8007EE0C_h5F4C asm("D_8007EE0C");
extern void func_801C6324_h5F4C(s32, s32) asm("func_801C6324");
extern void *func_8003D8F4_h5F4C(s32, s32, s32) asm("func_8003D8F4");
extern void StoreImage_h5F4C(Rc_h5F4C *, void *) asm("StoreImage");
extern void LoadImage_h5F4C(Rc_h5F4C *, void *) asm("LoadImage");
extern void MoveImage_h5F4C(Rc_h5F4C *, s32, s32) asm("MoveImage");
extern void func_8003D504_h5F4C(void *) asm("func_8003D504");
extern s32 DrawSync_h5F4C(s32) asm("DrawSync");
void func_801C5F4C(void) {
    Mt_h5F4C m = D_801C76F8_h5F4C;
    Rc_h5F4C r;
    s32 n, t;
    s32 h;
    void *p;

    D_801C7728_h5F4C += D_1F800010_h5F4C;
    if (D_801C7728_h5F4C > 600) {
        D_801C7718_h5F4C += D_1F800010_h5F4C;
        if (D_801C7724_h5F4C == 0) {
            D_801C7740_h5F4C = (D_801C7718_h5F4C << 3) * 6000 >> 12;
            if (D_801C7740_h5F4C > 880) {
                D_801C7724_h5F4C = 1;
                D_801C7718_h5F4C = 0;
            }
        } else if (D_801C7724_h5F4C == 2) {
            D_801C7740_h5F4C = (D_801C7718_h5F4C << 3) * 11000 >> 12;
        } else if (D_801C7718_h5F4C > 50) {
            D_801C7724_h5F4C = 2;
            D_801C7718_h5F4C = 0;
        }
    }
    func_800961A4_h5F4C(D_801C772C_h5F4C, 1);
    D_800A1274_h5F4C = D_8007ED6C_h5F4C;
    t = D_1F800010_h5F4C;
    func_80096354_h5F4C(D_801C772C_h5F4C, (s16)(t << 6));
    func_80096888_h5F4C(D_801C772C_h5F4C);
    func_80096190_h5F4C(D_801C772C_h5F4C, 0x40);
    func_801C6324_h5F4C(D_801C772C_h5F4C, D_8007EE0C_h5F4C);
    func_800961A4_h5F4C(D_801C772C_h5F4C, 0x40);
    func_80096190_h5F4C(D_801C772C_h5F4C, 1);
    n = D_1F800010_h5F4C;
    if (n != 0) {
        p = func_8003D8F4_h5F4C(n << 9, 1, (h = n << 1, 6));
        r.x = 0x1C0;
        r.y = 0x100;
        r.w = 0x80;
        r.h = h;
        StoreImage_h5F4C(&r, p);
        DrawSync_h5F4C(0);
        r.x = 0x1C0;
        r.y = h + 0x100;
        r.w = 0x80;
        r.h = 0x100 - h;
        MoveImage_h5F4C(&r, 0x1C0, 0x100);
        DrawSync_h5F4C(0);
        r.x = 0x1C0;
        r.y = 0x200 - h;
        r.w = 0x80;
        r.h = h;
        LoadImage_h5F4C(&r, p);
        DrawSync_h5F4C(0);
        func_8003D504_h5F4C(p);
    }
}

s32 func_800961A4_b143(s32, s32) asm("func_800961A4");
extern s32 D_801C772C_b143 asm("D_801C772C");

void func_801C61E0(void) {
    func_800961A4_b143(D_801C772C_b143, 1);
}

typedef struct { s16 x, y, z, w; } Sv_h6208;
extern s32 SquareRoot0_h6208(s32) asm("SquareRoot0");
extern Sv_h6208 D_801C7744_h6208 asm("D_801C7744");
extern s32 D_801C7724_h6208 asm("D_801C7724");
extern s32 D_801C7740_h6208 asm("D_801C7740");
/* Grey level for a point from its distance to the ring centre. */
void func_801C6208(Sv_h6208 *a, u8 *c) {
    Sv_h6208 d;
    s32 r;
    s32 n = 0;

    d.y = D_801C7744_h6208.y - a->y;
    d.z = D_801C7744_h6208.z - a->z;
    r = SquareRoot0_h6208(d.y * d.y + d.z * d.z);
    switch (D_801C7724_h6208) {
    case 0:
    case 1:
        if (r < D_801C7740_h6208 / 2) {
            n = 0xC8;
        } else {
            n = r < D_801C7740_h6208 ? 0x80 : 0;
        }
        break;
    case 2:
        if (r >= D_801C7740_h6208 / 2) {
            n = 0xC8;
            if (r < D_801C7740_h6208) {
                n = 0x80;
            }
        }
        break;
    }
    c[0] = n;
    c[1] = n;
    c[2] = n;
}

s32 SetRotMatrix_b144(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b144(s32) asm("SetTransMatrix");
s32 func_80020E94_b144(s32, s32, s32) asm("func_80020E94");
s32 func_80094140_b144() asm("func_80094140");
s32 func_80094318_b144(s32) asm("func_80094318");
s32 func_80097918_b144(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b144(s32, s32) asm("func_800AB82C");
s32 func_801C63C0_b144(s32, s32) asm("func_801C63C0");
extern s32 D_800A123C_b144 asm("D_800A123C");
extern s32 D_800A1240_b144 asm("D_800A1240");
extern s32 D_800A1274_b144 asm("D_800A1274");

void func_801C6324(s32 arg0, s32 arg1) {
    func_80094140_b144();
    func_80094318_b144(arg0);
    func_80097918_b144(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_800AB82C_b144(arg0, arg1);
    func_80020E94_b144(arg0, D_800A123C_b144, D_800A1240_b144);
    SetRotMatrix_b144(D_800A1274_b144);
    SetTransMatrix_b144(D_800A1274_b144);
    func_801C63C0_b144(arg0, arg1);
}

typedef struct { u8 r, g, b, cd; } Col_h63C0;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h63C0 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h63C0;
extern s32 D_800A123C_h63C0 asm("D_800A123C");
extern s32 D_800A1240_h63C0 asm("D_800A1240");
extern s32 D_801C7754_h63C0 asm("D_801C7754");
extern u16 D_801C773C_h63C0 asm("D_801C773C");
extern u16 D_801C773E_h63C0 asm("D_801C773E");
extern Col_h63C0 D_801C774C_h63C0 asm("D_801C774C");
void func_8009583C_h63C0(Obj_h63C0 *, s32, void *) asm("func_8009583C");
void func_801C6660_h63C0(s32, s32, s32, s32) asm("func_801C6660");
void func_801C6DD4_h63C0(s32, s32, s32, s32) asm("func_801C6DD4");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C63C0(Obj_h63C0 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801C7754_h63C0 = arg1;
    m0 = D_800A123C_h63C0;
    nparts = *obj->model[1];
    m1 = D_800A1240_h63C0;
    for (i = 0; i < nparts; i++) {
        D_801C774C_h63C0 = obj->cols[i];
        D_801C774C_h63C0.r = D_801C774C_h63C0.r * obj->r / 128;
        D_801C774C_h63C0.g = D_801C774C_h63C0.g * obj->g / 128;
        D_801C774C_h63C0.b = D_801C774C_h63C0.b * obj->b / 128;
        D_801C773E_h63C0 = obj->clut;
        D_801C773C_h63C0 = obj->tpage & 0xFF9F;
        cd = D_801C774C_h63C0.cd;
        D_801C774C_h63C0.cd = (cd & 0xF2) | 4;
        D_801C773C_h63C0 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801C774C_h63C0.cd |= 2;
        }
        if (obj->flags & 0x20) {
            D_801C774C_h63C0.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C774C_h63C0.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C774C_h63C0.cd |= 0x80;
        }
        func_8009583C_h63C0(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C774C_h63C0.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6660_h63C0(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C6DD4_h63C0(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6660;
typedef struct { u8 r, g, b, cd; } Col_h6660;
typedef struct { s32 col; u32 a; u32 b; } Prim_h6660;
extern u16 D_801C7752_h6660 asm("D_801C7752");
extern u16 D_801C7750_h6660 asm("D_801C7750");
void func_801C6990_h6660(SVec_h6660 *, SVec_h6660 *, SVec_h6660 *, Col_h6660 *, Col_h6660 *, Col_h6660 *, s32, u16) asm("func_801C6990");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6660(u8 *verts, u8 *cols, s16 count, Prim_h6660 *p) {
    SVec_h6660 cache[32];
    SVec_h6660 v0, v1, v2;
    Col_h6660 c0, c1, c2;
    SVec_h6660 *s;
    s32 pos;
    SVec_h6660 *d0, *d1, *d2;
    Col_h6660 *e0, *e1, *e2;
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
        D_801C7752_h6660 = f0;
        D_801C7750_h6660 = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SVec_h6660 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h6660 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h6660 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6660 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h6660 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6660 *)(verts + i2);
            s->w = i2;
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
        d0 = (SVec_h6660 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h6660 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6660 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h6660 *)(cols + (w0 >> 1));
        c1 = *(Col_h6660 *)(cols + (w1 >> 1));
        c2 = *(Col_h6660 *)(cols + (w2 >> 1));
        func_801C6990_h6660(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

#define gte_ldv3_h6990(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h6990() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h6990(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h6990() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h6990(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h6990(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3c_h6990(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h6990() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h6990(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h6990;
typedef struct { u8 r, g, b, c; } Col_h6990;
typedef struct { u8 u, v; u16 c; } Uv_h6990;
extern u8 *D_1F800014_h6990 asm("D_1F800014");
extern s32 D_800A1204_h6990 asm("D_800A1204");
extern u16 D_801C773C_h6990 asm("D_801C773C");
extern u16 D_801C773E_h6990 asm("D_801C773E");
extern Col_h6990 D_801C774C_h6990 asm("D_801C774C");
extern s16 D_801C7750_h6990 asm("D_801C7750");
extern s16 D_801C7752_h6990 asm("D_801C7752");
extern s32 *D_801C7754_h6990 asm("D_801C7754");
extern void AddPrim_h6990(s32 *, void *) asm("AddPrim");
extern void func_80011474_h6990(void *, s32) asm("func_80011474");
typedef struct { u8 p[3]; u8 len; Col_h6990 c0; s32 x0; Uv_h6990 uv0; Col_h6990 c1; s32 x1; Uv_h6990 uv1; Col_h6990 c2; s32 x2; Uv_h6990 uv2; } Pk_h6990;
extern void func_801C6208_h6990(Sv_h6990 *, Col_h6990 *) asm("func_801C6208");
void func_801C6990(Sv_h6990 *a, Sv_h6990 *b, Sv_h6990 *c, s8 *n0, s8 *n1, s8 *n2, u32 uv, u16 uv2) {
    s32 sz[4];
    s32 flg, otz;
    Pk_h6990 *p = (Pk_h6990 *)D_1F800014_h6990;

    D_1F800014_h6990 = (u8 *)(p + 1);
    gte_ldv3_h6990(a, b, c);
    gte_rtpt_h6990();
    gte_stflg_h6990(&flg);
    gte_nclip_h6990();
    gte_stopz_h6990(&otz);
    if (otz <= 0) return;
    if (flg < 0) return;
    gte_stopz_h6990(&otz);
    gte_stsxy3_h6990(&p->x0, &p->x1, &p->x2);
    if (D_801C774C_h6990.c & 0x10) {
        gte_stsz3c_h6990(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h6990();
        gte_stotz_h6990(&otz);
    }
    otz >>= D_800A1204_h6990;
    func_801C6208_h6990(a, &p->c0);
    func_801C6208_h6990(b, &p->c1);
    func_801C6208_h6990(c, &p->c2);
    p->len = 9;
    p->c0.c = 0x34;
    if (D_801C774C_h6990.c & 2) {
        func_80011474_h6990(p, 1);
    } else {
        func_80011474_h6990(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C773E_h6990 + (D_801C7752_h6990 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C773C_h6990 + D_801C7750_h6990) << 16);
    *(u16 *)&p->uv2 = uv2;
    if (D_801C774C_h6990.c & 0x60) {
        p->uv0.u = n0[0] - 0x80;
        p->uv0.v = n0[1] - 0x80;
        p->uv1.u = n1[0] - 0x80;
        p->uv1.v = n1[1] - 0x80;
        p->uv2.u = n2[0] - 0x80;
        p->uv2.v = n2[1] - 0x80;
        if (!(D_801C774C_h6990.c & 0x80)) {
            p->uv1.c = ((D_801C774C_h6990.c & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3AD0;
        }
        if (D_801C774C_h6990.c & 0x40) {
            func_80011474_h6990(p, 1);
            AddPrim_h6990(&D_801C7754_h6990[otz], p);
            p = (Pk_h6990 *)D_1F800014_h6990;
            D_1F800014_h6990 = (u8 *)(p + 1);
            gte_stsxy3_h6990(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801C774C_h6990;
            p->c1 = D_801C774C_h6990;
            p->c2 = D_801C774C_h6990;
            p->len = 9;
            p->c0.c = 0x34;
            if (D_801C774C_h6990.c & 2) {
                func_80011474_h6990(p, 1);
            } else {
                func_80011474_h6990(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C773E_h6990 + (D_801C7752_h6990 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C773C_h6990 + D_801C7750_h6990) << 16);
            *(u16 *)&p->uv2 = uv2;
        }
    }
    AddPrim_h6990(&D_801C7754_h6990[otz], p);
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h6DD4;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h6DD4;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h6DD4;
extern u16 D_801C7752_h6DD4 asm("D_801C7752");
extern u16 D_801C7750_h6DD4 asm("D_801C7750");
void func_801C71CC_h6DD4(SVec_h6B1C_h6DD4 *, SVec_h6B1C_h6DD4 *, SVec_h6B1C_h6DD4 *, SVec_h6B1C_h6DD4 *, Col_h6B1C_h6DD4 *, Col_h6B1C_h6DD4 *, Col_h6B1C_h6DD4 *, Col_h6B1C_h6DD4 *, s32, s32) asm("func_801C71CC");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6DD4(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h6DD4 *p) {
    SVec_h6B1C_h6DD4 cache[32];
    SVec_h6B1C_h6DD4 v0, v1, v2, v3;
    Col_h6B1C_h6DD4 c0, c1, c2, c3;
    SVec_h6B1C_h6DD4 *s;
    SVec_h6B1C_h6DD4 *d0, *d1, *d2, *d3;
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
        D_801C7752_h6DD4 = f0;
        D_801C7750_h6DD4 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h6DD4 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6DD4 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h6DD4 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6DD4 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h6DD4 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6DD4 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h6DD4 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6DD4 *)(verts + j3);
            s->w = j3;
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
        d0 = (SVec_h6B1C_h6DD4 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h6DD4 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h6DD4 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h6DD4 *)((u8 *)cache + ((pos + 24) & 0xF8));
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        *d3 = v3;
        pos += 32;
        n--;
        col2 = p->col2;
        j0 = v0.w;
        j1 = v1.w;
        j2 = v2.w;
        j3 = v3.w;
        col = p->col;
        c0 = *(Col_h6B1C_h6DD4 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h6DD4 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h6DD4 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h6DD4 *)(cols + (j3 >> 1));
        func_801C71CC_h6DD4(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define gte_ldv3_h71CC(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h71CC() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h71CC(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h71CC() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h71CC(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_h71CC(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h71CC(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h71CC() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h71CC(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h71CC(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h71CC() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h71CC(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h71CC;
typedef struct { u8 r, g, b, c; } Col_h71CC;
typedef struct { u8 u, v; u16 c; } Uv_h71CC;
extern u8 *D_1F800014_h71CC asm("D_1F800014");
extern s32 D_800A1204_h71CC asm("D_800A1204");
extern u16 D_801C773C_h71CC asm("D_801C773C");
extern u16 D_801C773E_h71CC asm("D_801C773E");
extern Col_h71CC D_801C774C_h71CC asm("D_801C774C");
extern s16 D_801C7750_h71CC asm("D_801C7750");
extern s16 D_801C7752_h71CC asm("D_801C7752");
extern s32 *D_801C7754_h71CC asm("D_801C7754");
extern void AddPrim_h71CC(s32 *, void *) asm("AddPrim");
extern void func_80011474_h71CC(void *, s32) asm("func_80011474");
typedef struct { s16 x, y; } Xy_h71CC;
typedef struct { u8 p[3]; u8 len; Col_h71CC c0; Xy_h71CC x0; Uv_h71CC uv0; Col_h71CC c1; Xy_h71CC x1; Uv_h71CC uv1; Col_h71CC c2; Xy_h71CC x2; Uv_h71CC uv2; Col_h71CC c3; s32 x3; Uv_h71CC uv3; } Pk_h71CC;
extern void func_801C6208_h71CC(Sv_h71CC *, Col_h71CC *) asm("func_801C6208");
void func_801C71CC(Sv_h71CC *a, Sv_h71CC *b, Sv_h71CC *c, Sv_h71CC *d, s8 *n0, s8 *n1, s8 *n2, s8 *n3, u32 uv, u32 uv2) {
    Xy_h71CC sxy[4];
    s32 sz[4];
    s32 flg, otz;
    Pk_h71CC *p = (Pk_h71CC *)D_1F800014_h71CC;

    D_1F800014_h71CC = (u8 *)(p + 1);
    gte_ldv3_h71CC(a, b, c);
    gte_rtpt_h71CC();
    gte_stflg_h71CC(&flg);
    gte_nclip_h71CC();
    gte_stopz_h71CC(&otz);
    gte_stsxy3c_h71CC(sxy);
    gte_ldv0_h71CC(d);
    gte_rtps_h71CC();
    if (otz <= 0) {
        gte_nclip_h71CC();
        gte_stopz_h71CC(&otz);
        if (otz >= 0) return;
    }
    gte_stflg_h71CC(&flg);
    if (flg < 0) return;
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy_h71CC(&p->x3);
    if (D_801C774C_h71CC.c & 0x10) {
        gte_stsz3c_h71CC(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h71CC();
        gte_stotz_h71CC(&otz);
    }
    otz >>= D_800A1204_h71CC;
    if (otz >> (0xE - D_800A1204_h71CC)) return;
    func_801C6208_h71CC(a, &p->c0);
    func_801C6208_h71CC(b, &p->c1);
    func_801C6208_h71CC(c, &p->c2);
    func_801C6208_h71CC(d, &p->c3);
    p->len = 0xC;
    p->c0.c = 0x3C;
    if (D_801C774C_h71CC.c & 2) {
        func_80011474_h71CC(p, 1);
    } else {
        func_80011474_h71CC(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C773E_h71CC + (D_801C7752_h71CC << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C773C_h71CC + D_801C7750_h71CC) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    if (D_801C774C_h71CC.c & 0x60) {
        p->uv0.u = n0[0] - 0x80;
        p->uv0.v = n0[1] - 0x80;
        p->uv1.u = n1[0] - 0x80;
        p->uv1.v = n1[1] - 0x80;
        p->uv2.u = n2[0] - 0x80;
        p->uv2.v = n2[1] - 0x80;
        p->uv3.u = n3[0] - 0x80;
        p->uv3.v = n3[1] - 0x80;
        if (!(D_801C774C_h71CC.c & 0x80)) {
            p->uv1.c = ((D_801C774C_h71CC.c & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3AD0;
        }
        if (D_801C774C_h71CC.c & 0x40) {
            func_80011474_h71CC(p, 1);
            AddPrim_h71CC(&D_801C7754_h71CC[otz], p);
            p = (Pk_h71CC *)D_1F800014_h71CC;
            D_1F800014_h71CC = (u8 *)(p + 1);
            *(s32 *)&p->x0 = *(s32 *)&sxy[0];
            *(s32 *)&p->x1 = *(s32 *)&sxy[1];
            *(s32 *)&p->x2 = *(s32 *)&sxy[2];
            gte_stsxy_h71CC(&p->x3);
            p->c0 = D_801C774C_h71CC;
            p->c1 = D_801C774C_h71CC;
            p->c2 = D_801C774C_h71CC;
            p->c3 = D_801C774C_h71CC;
            p->len = 0xC;
            p->c0.c = 0x3C;
            if (D_801C774C_h71CC.c & 2) {
                func_80011474_h71CC(p, 1);
            } else {
                func_80011474_h71CC(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C773E_h71CC + (D_801C7752_h71CC << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C773C_h71CC + D_801C7750_h71CC) << 16);
            *(u16 *)&p->uv2 = uv2;
            *(u16 *)&p->uv3 = uv2 >> 16;
        }
    }
    AddPrim_h71CC(&D_801C7754_h71CC[otz], p);
}
