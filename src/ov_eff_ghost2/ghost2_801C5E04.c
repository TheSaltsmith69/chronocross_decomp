#include "common.h"

s32 func_8002CEB4_b2(s32, s32) asm("func_8002CEB4");
void func_801CAEA8_b2(void) asm("func_801CAEA8");
void func_801CAFCC_b2(void) asm("func_801CAFCC");
void func_801CB138_b2(void) asm("func_801CB138");
void func_801CAE84_b2(s32) asm("func_801CAE84");

/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEA8_b2();
        break;
    case 0x180:
        func_801CAE84_b2(arg1);
        break;
    case 1:
        func_801CAFCC_b2();
        break;
    case 2:
        func_801CB138_b2();
        ret = func_8002CEB4_b2(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b2(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1[] asm("D_801CB260");

/* Store a 32-byte record in slot N. */
void func_801C5EB4(s32 n, Slot_g *src) {
    D_801CB260_b1[n] = *src;
}

/* twin of func_801C5F4C */
extern s32 D_801CB66C_b7_1CB2A0_b5 asm("D_801CB2A0");
void func_801C5F08(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7_1CB2A0_b5)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB1D0_b125 asm("D_801CB1D0");

void func_801C5F20(s32 arg0) {
    D_801CB1D0_b125 = arg0;
}

/* near-twin of func_801C5F88 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_f;
typedef struct { s32 vx, vy, vz, pad; } Vec_f;
extern SVec_f D_801CB8D4_f_1CB164_b702 asm("D_801CB164");
extern Vec_f D_801CB8DC_f_1CB16C_b702 asm("D_801CB16C");
extern SVec_f D_801CBA94_f_1CB2A8_b702 asm("D_801CB2A8");
extern s32 D_800A123C_f_b702 asm("D_800A123C");
extern s32 D_800A1240_f_b702 asm("D_800A1240");
extern void *D_800A1274_f_b702 asm("D_800A1274");
void *memset_f_b702(void *, s32, s32) asm("memset");
void func_80094140_f_b702(u8 *) asm("func_80094140");
void func_80094318_f_b702(u8 *) asm("func_80094318");
void func_80097918_f_b702(u8 *, u8 *, u8 *) asm("func_80097918");
void func_800AB82C_f_b702(u8 *, s32) asm("func_800AB82C");
void func_80020E94_f_b702(u8 *, s32, s32) asm("func_80020E94");
void SetRotMatrix_f_b702(void *) asm("SetRotMatrix");
void SetTransMatrix_f_b702(void *) asm("SetTransMatrix");
void func_801C60CC_f_1C6070_b702(u8 *, s32) asm("func_801C6070");
/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void func_801C5F2C(u8 *obj, s32 arg1) {
    SVec_f a;
    SVec_f b;
    Vec_f c;
    Vec_f d;

    a = D_801CB8D4_f_1CB164_b702;
    memset_f_b702(&b, 0, sizeof(b));
    c = D_801CB8DC_f_1CB16C_b702;
    memset_f_b702(&d, 0, sizeof(d));
    func_80094140_f_b702(obj);
    func_80094318_f_b702(obj);
    func_80097918_f_b702(obj, obj + 0x1E4, obj + 0x1EC);
    func_800AB82C_f_b702(obj, arg1);
    func_80020E94_f_b702(obj, D_800A123C_f_b702, D_800A1240_f_b702);
    SetRotMatrix_f_b702(D_800A1274_f_b702);
    SetTransMatrix_f_b702(D_800A1274_f_b702);
    func_801C60CC_f_1C6070_b702(obj, arg1);
    D_801CBA94_f_1CB2A8_b702.vx = *(s32 *)(obj + 0x84) >> 12;
    D_801CBA94_f_1CB2A8_b702.vy = *(s32 *)(obj + 0x88) >> 12;
    D_801CBA94_f_1CB2A8_b702.vz = *(s32 *)(obj + 0x8C) >> 12;
}

typedef struct { u8 r, g, b, cd; } Col_h6070;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h6070 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h6070;
extern s32 D_800A123C_h6070 asm("D_800A123C");
extern s32 D_800A1240_h6070 asm("D_800A1240");
extern s32 D_801CB1C8_h6070 asm("D_801CB1C8");
extern s32 D_801CB24C_h6070 asm("D_801CB24C");
extern u16 D_801CB240_h6070 asm("D_801CB240");
extern u16 D_801CB242_h6070 asm("D_801CB242");
extern Col_h6070 D_801CB244_h6070 asm("D_801CB244");
void func_8009583C_h6070(Obj_h6070 *, s32, void *) asm("func_8009583C");
void func_801C6330_h6070(s32, s32, s32, s32) asm("func_801C6330");
void func_801C6B1C_h6070(s32, s32, s32, s32) asm("func_801C6B1C");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C6070(Obj_h6070 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB24C_h6070 = arg1;
    D_801CB1C8_h6070 = 0;
    m0 = D_800A123C_h6070;
    nparts = *obj->model[1];
    m1 = D_800A1240_h6070;
    for (i = 0; i < nparts; i++) {
        D_801CB244_h6070 = obj->cols[i];
        D_801CB244_h6070.r = D_801CB244_h6070.r * obj->r / 128;
        D_801CB244_h6070.g = D_801CB244_h6070.g * obj->g / 128;
        D_801CB244_h6070.b = D_801CB244_h6070.b * obj->b / 128;
        D_801CB242_h6070 = obj->clut;
        D_801CB240_h6070 = obj->tpage & 0xFF9F;
        cd = D_801CB244_h6070.cd;
        D_801CB240_h6070 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CB244_h6070.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CB244_h6070.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CB244_h6070.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CB244_h6070.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CB244_h6070.cd |= 0x80;
        }
        func_8009583C_h6070(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CB244_h6070.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6330_h6070(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C6B1C_h6070(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6330;
typedef struct { u8 r, g, b, cd; } Col_h6330;
typedef struct { s32 col; u32 a; u32 b; } Prim_h6330;
extern u16 D_801CB24A_h6330 asm("D_801CB24A");
extern u16 D_801CB248_h6330 asm("D_801CB248");
void func_801C76B4_h6330(SVec_h6330 *, SVec_h6330 *, SVec_h6330 *, Col_h6330 *, Col_h6330 *, Col_h6330 *, s32, u16) asm("func_801C76B4");
extern s32 D_801CB1CC_h6330 asm("D_801CB1CC");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6330(u8 *verts, u8 *cols, s16 count, Prim_h6330 *p) {
    SVec_h6330 cache[32];
    SVec_h6330 v0, v1, v2;
    Col_h6330 c0, c1, c2;
    SVec_h6330 *s;
    s32 pos;
    SVec_h6330 *d0, *d1, *d2;
    Col_h6330 *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB1CC_h6330 = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CB24A_h6330 = f0;
        D_801CB248_h6330 = f1;
        cur = tex;
        D_801CB1CC_h6330++;
        if (i0 < 0) {
            v0 = *(SVec_h6330 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h6330 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h6330 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6330 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h6330 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6330 *)(verts + i2);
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
        d0 = (SVec_h6330 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h6330 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6330 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h6330 *)(cols + (w0 >> 1));
        c1 = *(Col_h6330 *)(cols + (w1 >> 1));
        c2 = *(Col_h6330 *)(cols + (w2 >> 1));
        func_801C76B4_h6330(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h6678;
typedef struct { s32 vx, vy, vz, pad; } VV_h6678;
typedef struct { u8 r, g, b, cd; } CV_h6678;
typedef struct { u8 tag[3]; u8 len; CV_h6678 c0; s16 x0, y0; u8 u0, v0; u16 clut; CV_h6678 c1; s16 x1, y1; u8 u1, v1; u16 tpage; CV_h6678 c2; s16 x2, y2; u8 u2, v2; u16 pad2; } Gt3_h6678;
#define gte_ldv3_h6678(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h6678() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_h6678() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h6678() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_h6678(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_h6678(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h6678(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h6678(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3c_h6678(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
extern CV_h6678 D_801CB244_h6678 asm("D_801CB244");
extern Gt3_h6678 *D_1F800014_h6678 asm("D_1F800014");
extern Gt3_h6678 *D_1F80000C_h6678 asm("D_1F80000C");
extern s32 D_800A1204_h6678 asm("D_800A1204");
extern u16 D_801CB242_h6678 asm("D_801CB242");
extern u16 D_801CB240_h6678 asm("D_801CB240");
extern s16 D_801CB24A_h6678 asm("D_801CB24A");
extern s16 D_801CB248_h6678 asm("D_801CB248");
extern u32 *D_801CB24C_h6678 asm("D_801CB24C");
void func_80011474_h6678(void *, s32) asm("func_80011474");
void AddPrim_h6678(void *, void *) asm("AddPrim");
/* Draw one gouraud textured triangle; normals give environment-map coordinates when requested. */
void func_801C6678(SV_h6678 *a, SV_h6678 *b, SV_h6678 *c, CV_h6678 *n0, CV_h6678 *n1, CV_h6678 *n2, u32 uv01, u16 uv2) {
    s32 sz[4];
    s32 flag;
    s32 otz;
    Gt3_h6678 *p;

    gte_ldv3_h6678(a, b, c);
    gte_rtpt_h6678();
    gte_stflg_h6678(&flag);
    gte_nclip_h6678();
    gte_stopz_h6678(&otz);
    if (otz <= 0 || flag < 0) {
        return;
    }
    if (D_1F800014_h6678 + 2 > D_1F80000C_h6678) {
        return;
    }
    p = D_1F800014_h6678;
    D_1F800014_h6678 = p + 1;
    gte_stopz_h6678(&otz);
    gte_stsxy3_h6678(&p->x0, &p->x1, &p->x2);
    if (D_801CB244_h6678.cd & 0x10) {
        gte_stsz3c_h6678(sz);
        otz = sz[0];
        if (otz < sz[1]) {
            otz = sz[1];
        }
        if (otz < sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h6678();
        gte_stotz_h6678(&otz);
    }
    otz >>= D_800A1204_h6678;
    p->c0 = D_801CB244_h6678;
    p->c1 = D_801CB244_h6678;
    p->c2 = D_801CB244_h6678;
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801CB244_h6678.cd & 2) {
        func_80011474_h6678(p, 1);
    } else {
        func_80011474_h6678(p, 0);
    }
    *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CB242_h6678 + (D_801CB24A_h6678 << 6)) << 16);
    *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CB240_h6678 + D_801CB248_h6678) << 16);
    *(u16 *)&p->u2 = uv2;
    if (D_801CB244_h6678.cd & 0x60) {
        p->u0 = ((s8)n0->r >> 1) + 0x40;
        p->v0 = ((s8)n0->g >> 1) - 0x40;
        p->u1 = ((s8)n1->r >> 1) + 0x40;
        p->v1 = ((s8)n1->g >> 1) - 0x40;
        p->u2 = ((s8)n2->r >> 1) + 0x40;
        p->v2 = ((s8)n2->g >> 1) - 0x40;
        if (!(D_801CB244_h6678.cd & 0x80)) {
            p->tpage = ((D_801CB244_h6678.cd & 0xC) << 3) | 0x95;
            p->clut = 0x3BC0;
        }
        if (D_801CB244_h6678.cd & 0x40) {
            func_80011474_h6678(p, 1);
            AddPrim_h6678(&D_801CB24C_h6678[otz], p);
            p = D_1F800014_h6678;
            D_1F800014_h6678 = p + 1;
            gte_stsxy3_h6678(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801CB244_h6678;
            p->c1 = D_801CB244_h6678;
            p->c2 = D_801CB244_h6678;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801CB244_h6678.cd & 2) {
                func_80011474_h6678(p, 1);
            } else {
                func_80011474_h6678(p, 0);
            }
            *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CB242_h6678 + (D_801CB24A_h6678 << 6)) << 16);
            *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CB240_h6678 + D_801CB248_h6678) << 16);
            *(u16 *)&p->u2 = uv2;
        }
    }
    AddPrim_h6678(&D_801CB24C_h6678[otz], p);
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C;
typedef struct { u8 r, g, b, cd; } Col_h6B1C;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C;
extern u16 D_801CB24A_h6B1C asm("D_801CB24A");
extern u16 D_801CB248_h6B1C asm("D_801CB248");
void func_801C8040_h6B1C(SVec_h6B1C *, SVec_h6B1C *, SVec_h6B1C *, SVec_h6B1C *, Col_h6B1C *, Col_h6B1C *, Col_h6B1C *, Col_h6B1C *, s32, s32) asm("func_801C8040");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6B1C(u8 *verts, u8 *cols, s16 count, Prim_h6B1C *p) {
    SVec_h6B1C cache[32];
    SVec_h6B1C v0, v1, v2, v3;
    Col_h6B1C c0, c1, c2, c3;
    SVec_h6B1C *s;
    SVec_h6B1C *d0, *d1, *d2, *d3;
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
        D_801CB24A_h6B1C = f0;
        D_801CB248_h6B1C = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C *)(verts + j3);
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
        d0 = (SVec_h6B1C *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C *)(cols + (j3 >> 1));
        func_801C8040_h6B1C(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h6F14;
typedef struct { u8 r, g, b, cd; } Col_h6F14;
typedef struct {
    u8 addr[3];
    u8 len;
    Col_h6F14 c0;
    s32 xy0;
    u32 uvclut;
    Col_h6F14 c1;
    s32 xy1;
    u32 uvtpage;
    Col_h6F14 c2;
    s32 xy2;
    u16 uv2;
    u16 pad26;
    Col_h6F14 c3;
    s32 xy3;
    u16 uv3;
    u16 pad32;
} PolyGT4_h6F14;
extern PolyGT4_h6F14 *D_1F800014_h6F14 asm("D_1F800014");
extern u8 *D_1F80000C_h6F14 asm("D_1F80000C");
extern s32 D_800A1204_h6F14 asm("D_800A1204");
extern u16 D_801CB240_h6F14 asm("D_801CB240");
extern u16 D_801CB242_h6F14 asm("D_801CB242");
extern Col_h6F14 D_801CB244_h6F14 asm("D_801CB244");
extern s16 D_801CB248_h6F14 asm("D_801CB248");
extern s16 D_801CB24A_h6F14 asm("D_801CB24A");
extern u32 *D_801CB24C_h6F14 asm("D_801CB24C");
void func_80011474_h6F14(PolyGT4_h6F14 *, s32) asm("func_80011474");
void AddPrim_h6F14(void *, void *) asm("AddPrim");
#define gte_ldv0_h6F14(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldv3_h6F14(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtps_h6F14() __asm__ volatile ("nop; nop; rtps")
#define gte_rtpt_h6F14() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_h6F14() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h6F14() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_h6F14(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_h6F14(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h6F14(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy_h6F14(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_h6F14(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h6F14(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
/* Draws a textured, gouraud-shaded quad (two GT4 prims when the draw flags ask for an extra
   environment-mapped pass, with UVs taken from the vertex normals). */
void func_801C6F14(SVec_h6F14 *v0, SVec_h6F14 *v1, SVec_h6F14 *v2, SVec_h6F14 *v3, s8 *n0, s8 *n1, s8 *n2,
                   s8 *n3, u32 uv01, u32 uv23) {
    s32 sxy[3];
    s32 sz[3];
    s32 flg;
    s32 otz;
    PolyGT4_h6F14 *prim;
    u32 tp;

    gte_ldv3_h6F14(v0, v1, v2);
    gte_rtpt_h6F14();
    gte_stflg_h6F14(&flg);
    gte_nclip_h6F14();
    gte_stopz_h6F14(&otz);
    gte_stsxy3c_h6F14(sxy);
    gte_ldv0_h6F14(v3);
    gte_rtps_h6F14();
    if (otz <= 0) {
        gte_nclip_h6F14();
        gte_stopz_h6F14(&otz);
        if (otz >= 0) {
            return;
        }
    }
    gte_stflg_h6F14(&flg);
    if (flg < 0) {
        return;
    }
    if ((u8 *)(D_1F800014_h6F14 + 2) > D_1F80000C_h6F14) {
        return;
    }
    prim = D_1F800014_h6F14;
    D_1F800014_h6F14 = prim + 1;
    *(s32 *)((u8 *)prim + 0x8) = sxy[0];
    *(s32 *)((u8 *)prim + 0x14) = sxy[1];
    *(s32 *)((u8 *)prim + 0x20) = sxy[2];
    gte_stsxy_h6F14(&prim->xy3);
    if (D_801CB244_h6F14.cd & 0x10) {
        gte_stsz3c_h6F14(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h6F14();
        gte_stotz_h6F14(&otz);
    }
    otz >>= D_800A1204_h6F14;
    if (otz >> (14 - D_800A1204_h6F14)) {
        return;
    }
    prim->c0 = D_801CB244_h6F14;
    prim->c1 = D_801CB244_h6F14;
    prim->c2 = D_801CB244_h6F14;
    prim->c3 = D_801CB244_h6F14;
    prim->len = 0xC;
    prim->c0.cd = 0x3C;
    if (D_801CB244_h6F14.cd & 2) {
            func_80011474_h6F14(prim, 1);
        } else {
            func_80011474_h6F14(prim, 0);
        }
    *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CB242_h6F14 + (D_801CB24A_h6F14 << 6)) << 16);
    tp = (uv01 >> 16) | ((D_801CB240_h6F14 + D_801CB248_h6F14) << 16);
    *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
    *(u16 *)((u8 *)prim + 0x24) = uv23;
    *(u32 *)((u8 *)prim + 0x18) = tp;
    if (D_801CB244_h6F14.cd & 0x60) {
        ((u8 *)&prim->uvclut)[0] = (n0[0] >> 1) + 0x40;
        ((u8 *)&prim->uvclut)[1] = (n0[1] >> 1) - 0x40;
        ((u8 *)&prim->uvtpage)[0] = (n1[0] >> 1) + 0x40;
        ((u8 *)&prim->uvtpage)[1] = (n1[1] >> 1) - 0x40;
        ((u8 *)&prim->uv2)[0] = (n2[0] >> 1) + 0x40;
        ((u8 *)&prim->uv2)[1] = (n2[1] >> 1) - 0x40;
        ((u8 *)&prim->uv3)[0] = (n3[0] >> 1) + 0x40;
        ((u8 *)&prim->uv3)[1] = (n3[1] >> 1) - 0x40;
        if (!(D_801CB244_h6F14.cd & 0x80)) {
            ((u16 *)&prim->uvtpage)[1] = ((D_801CB244_h6F14.cd & 0xC) << 3) | 0x95;
            ((u16 *)&prim->uvclut)[1] = 0x3BC0;
        }
        if (D_801CB244_h6F14.cd & 0x40) {
            func_80011474_h6F14(prim, 1);
            AddPrim_h6F14(D_801CB24C_h6F14 + otz, prim);
            prim = D_1F800014_h6F14;
            D_1F800014_h6F14 = prim + 1;
            *(s32 *)((u8 *)prim + 0x8) = sxy[0];
            *(s32 *)((u8 *)prim + 0x14) = sxy[1];
            *(s32 *)((u8 *)prim + 0x20) = sxy[2];
            gte_stsxy_h6F14(&prim->xy3);
            prim->c0 = D_801CB244_h6F14;
            prim->c1 = D_801CB244_h6F14;
            prim->c2 = D_801CB244_h6F14;
            prim->c3 = D_801CB244_h6F14;
            prim->len = 0xC;
            prim->c0.cd = 0x3C;
            if (D_801CB244_h6F14.cd & 2) {
            func_80011474_h6F14(prim, 1);
        } else {
            func_80011474_h6F14(prim, 0);
        }
            *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CB242_h6F14 + (D_801CB24A_h6F14 << 6)) << 16);
            tp = (uv01 >> 16) | ((D_801CB240_h6F14 + D_801CB248_h6F14) << 16);
            *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
            *(u16 *)((u8 *)prim + 0x24) = uv23;
            *(u32 *)((u8 *)prim + 0x18) = tp;
        }
    }
    AddPrim_h6F14(D_801CB24C_h6F14 + otz, prim);
}

/* near-twin of func_801C74C4 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_r4;
void LoadAverageShort12_r4_b723(SVec_r4 *, SVec_r4 *, s32, s32, SVec_r4 *) asm("LoadAverageShort12");
/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 func_801C74AC(SVec_r4 *p0, SVec_r4 *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
                  SVec_r4 *outp, s8 *outc, u16 *outuv) {
    s32 d;
    s16 dy;
    s32 t0, t1;
    u8 u0, u1, v0, v1;
    u8 u, v;

    if (p0->vy < y && p1->vy < y) {
        return 0;
    }
    if (p0->vy > y && p1->vy > y) {
        return 0;
    }
    if (p0->vy == p1->vy) {
        return 0;
    }
    d = p1->vy - p0->vy;
    dy = y - p0->vy;
    if (d != 0) {
        t0 = (dy << 12) / d;
        u0 = uv0 >> 8;
        u1 = uv1 >> 8;
        v0 = uv0;
        v1 = uv1;
        t0 = 0x1000 - t0;
        t1 = 0x1000 - t0;
        LoadAverageShort12_r4_b723(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h76B4;
typedef struct { u8 r, g, b, cd; } CV_h76B4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h76B4;
extern s32 D_801CB1D0_h76B4 asm("D_801CB1D0");
extern s32 D_801CB1D4_h76B4[2] asm("D_801CB1D4");
extern s32 D_801CB1DC_h76B4 asm("D_801CB1DC");
extern s32 D_801CB1E0_h76B4 asm("D_801CB1E0");
extern SV_h76B4 D_801CB2B0_h76B4[4] asm("D_801CB2B0");
extern CV_h76B4 D_801CB2D0_h76B4[4] asm("D_801CB2D0");
extern u16 D_801CB2E0_h76B4[8] asm("D_801CB2E0");
extern SV_h76B4 *D_801CB2F0_h76B4[2][5] asm("D_801CB2F0");
extern CV_h76B4 *D_801CB320_h76B4[2][5] asm("D_801CB320");
extern u16 D_801CB350_h76B4[2][5] asm("D_801CB350");
extern u16 D_801CB364_h76B4 asm("D_801CB364");
extern u16 D_801CB366_h76B4 asm("D_801CB364+2");
extern Mx_h76B4 D_801CB260_h76B4[2] asm("D_801CB260");
extern s32 D_801CB2A0_h76B4[2] asm("D_801CB2A0");
s32 func_801C74AC_h76B4(SV_h76B4 *, SV_h76B4 *, CV_h76B4 *, CV_h76B4 *, u16, u16, s32, SV_h76B4 *, CV_h76B4 *, u16 *) asm("func_801C74AC");
void SetRotMatrix_h76B4(Mx_h76B4 *) asm("SetRotMatrix");
void SetTransMatrix_h76B4(Mx_h76B4 *) asm("SetTransMatrix");
void func_801C6678_h76B4(SV_h76B4 *, SV_h76B4 *, SV_h76B4 *, CV_h76B4 *, CV_h76B4 *, CV_h76B4 *, u32, u16) asm("func_801C6678");
void func_801C6F14_h76B4(SV_h76B4 *, SV_h76B4 *, SV_h76B4 *, SV_h76B4 *, CV_h76B4 *, CV_h76B4 *, CV_h76B4 *, CV_h76B4 *, u32, u32) asm("func_801C6F14");
#define CNT_h76B4 D_801CB1D4_h76B4[D_801CB1DC_h76B4]
#define EDGE_h76B4(pa, pb, ca, cb, uva, uvb) \
    D_801CB364_h76B4 = uva; \
    D_801CB2F0_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = pa; \
    D_801CB366_h76B4 = uvb; \
    D_801CB320_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = ca; \
    D_801CB350_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = uva; \
    CNT_h76B4++; \
    if (func_801C74AC_h76B4(pa, pb, ca, cb, D_801CB364_h76B4, D_801CB366_h76B4, y, &D_801CB2B0_h76B4[D_801CB1E0_h76B4], &D_801CB2D0_h76B4[D_801CB1E0_h76B4], &D_801CB2E0_h76B4[D_801CB1E0_h76B4])) { \
        D_801CB2F0_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = &D_801CB2B0_h76B4[D_801CB1E0_h76B4]; \
        D_801CB320_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = &D_801CB2D0_h76B4[D_801CB1E0_h76B4]; \
        D_801CB350_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = D_801CB2E0_h76B4[D_801CB1E0_h76B4]; \
        CNT_h76B4++; \
        D_801CB1DC_h76B4 = (D_801CB1DC_h76B4 + 1) & 1; \
        D_801CB2F0_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = &D_801CB2B0_h76B4[D_801CB1E0_h76B4]; \
        D_801CB320_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = &D_801CB2D0_h76B4[D_801CB1E0_h76B4]; \
        D_801CB350_h76B4[D_801CB1DC_h76B4][CNT_h76B4] = D_801CB2E0_h76B4[D_801CB1E0_h76B4]; \
        D_801CB1E0_h76B4++; \
        CNT_h76B4++; \
    }
/* Draw a triangle that may straddle the split height, each part with its own matrix. */
s32 func_801C76B4(SV_h76B4 *v0, SV_h76B4 *v1, SV_h76B4 *v2, CV_h76B4 *c0, CV_h76B4 *c1, CV_h76B4 *c2, u32 uv01, u16 uv2) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB1DC_h76B4 = 0;
    D_801CB1D4_h76B4[1] = 0;
    y = D_801CB1D0_h76B4;
    D_801CB1D4_h76B4[0] = 0;
    D_801CB1E0_h76B4 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        SetRotMatrix_h76B4(&D_801CB260_h76B4[0]);
        SetTransMatrix_h76B4(&D_801CB260_h76B4[0]);
        if (D_801CB2A0_h76B4[0] == 0) {
            func_801C6678_h76B4(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        SetRotMatrix_h76B4(&D_801CB260_h76B4[1]);
        SetTransMatrix_h76B4(&D_801CB260_h76B4[1]);
        if (D_801CB2A0_h76B4[1] == 0) {
            func_801C6678_h76B4(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 2;
    }
    EDGE_h76B4(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h76B4(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h76B4(v2, v0, c2, c0, uv2, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CB2F0_h76B4[i][0]->vy >= y - 2 && D_801CB2F0_h76B4[i][1]->vy >= y - 2 && D_801CB2F0_h76B4[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CB2A0_h76B4[side] == 0) {
            SetRotMatrix_h76B4(&D_801CB260_h76B4[side]);
            SetTransMatrix_h76B4(&D_801CB260_h76B4[side]);
            if (D_801CB1D4_h76B4[i] == 3) {
                uv0 = D_801CB350_h76B4[i][0] | (D_801CB350_h76B4[i][1] << 16);
                uvs = D_801CB350_h76B4[i][2];
                func_801C6678_h76B4(D_801CB2F0_h76B4[i][0], D_801CB2F0_h76B4[i][1], D_801CB2F0_h76B4[i][2], D_801CB320_h76B4[i][0], D_801CB320_h76B4[i][1], D_801CB320_h76B4[i][2], uv0, uvs);
            } else {
                uv0 = D_801CB350_h76B4[i][0] | (D_801CB350_h76B4[i][1] << 16);
                uv1 = D_801CB350_h76B4[i][3] | (D_801CB350_h76B4[i][2] << 16);
                func_801C6F14_h76B4(D_801CB2F0_h76B4[i][0], D_801CB2F0_h76B4[i][1], D_801CB2F0_h76B4[i][3], D_801CB2F0_h76B4[i][2], D_801CB320_h76B4[i][0], D_801CB320_h76B4[i][1], D_801CB320_h76B4[i][3], D_801CB320_h76B4[i][2], uv0, uv1);
            }
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h8040;
typedef struct { u8 r, g, b, cd; } CV_h8040;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h8040;
extern s32 D_801CB1D0_h8040 asm("D_801CB1D0");
extern s32 D_801CB1D4_h8040[2] asm("D_801CB1D4");
extern s32 D_801CB1DC_h8040 asm("D_801CB1DC");
extern s32 D_801CB1E0_h8040 asm("D_801CB1E0");
extern SV_h8040 D_801CB2B0_h8040[4] asm("D_801CB2B0");
extern CV_h8040 D_801CB2D0_h8040[4] asm("D_801CB2D0");
extern u16 D_801CB2E0_h8040[8] asm("D_801CB2E0");
extern SV_h8040 *D_801CB2F0_h8040[2][5] asm("D_801CB2F0");
extern CV_h8040 *D_801CB320_h8040[2][5] asm("D_801CB320");
extern u16 D_801CB350_h8040[2][5] asm("D_801CB350");
extern u16 D_801CB364_h8040 asm("D_801CB364");
extern u16 D_801CB366_h8040 asm("D_801CB364+2");
extern Mx_h8040 D_801CB260_h8040[2] asm("D_801CB260");
extern s32 D_801CB2A0_h8040[2] asm("D_801CB2A0");
s32 func_801C74AC_h8040(SV_h8040 *, SV_h8040 *, CV_h8040 *, CV_h8040 *, u16, u16, s32, SV_h8040 *, CV_h8040 *, u16 *) asm("func_801C74AC");
void SetRotMatrix_h8040(Mx_h8040 *) asm("SetRotMatrix");
void SetTransMatrix_h8040(Mx_h8040 *) asm("SetTransMatrix");
void func_801C6678_h8040(SV_h8040 *, SV_h8040 *, SV_h8040 *, CV_h8040 *, CV_h8040 *, CV_h8040 *, u32, u16) asm("func_801C6678");
void func_801C6F14_h8040(SV_h8040 *, SV_h8040 *, SV_h8040 *, SV_h8040 *, CV_h8040 *, CV_h8040 *, CV_h8040 *, CV_h8040 *, u32, u32) asm("func_801C6F14");
#define CNT_h8040 D_801CB1D4_h8040[D_801CB1DC_h8040]
#define EDGE_h8040(pa, pb, ca, cb, uva, uvb) \
    D_801CB364_h8040 = uva; \
    D_801CB2F0_h8040[D_801CB1DC_h8040][CNT_h8040] = pa; \
    D_801CB366_h8040 = uvb; \
    D_801CB320_h8040[D_801CB1DC_h8040][CNT_h8040] = ca; \
    D_801CB350_h8040[D_801CB1DC_h8040][CNT_h8040] = uva; \
    CNT_h8040++; \
    if (func_801C74AC_h8040(pa, pb, ca, cb, D_801CB364_h8040, D_801CB366_h8040, y, &D_801CB2B0_h8040[D_801CB1E0_h8040], &D_801CB2D0_h8040[D_801CB1E0_h8040], &D_801CB2E0_h8040[D_801CB1E0_h8040])) { \
        D_801CB2F0_h8040[D_801CB1DC_h8040][CNT_h8040] = &D_801CB2B0_h8040[D_801CB1E0_h8040]; \
        D_801CB320_h8040[D_801CB1DC_h8040][CNT_h8040] = &D_801CB2D0_h8040[D_801CB1E0_h8040]; \
        D_801CB350_h8040[D_801CB1DC_h8040][CNT_h8040] = D_801CB2E0_h8040[D_801CB1E0_h8040]; \
        CNT_h8040++; \
        D_801CB1DC_h8040 = (D_801CB1DC_h8040 + 1) & 1; \
        D_801CB2F0_h8040[D_801CB1DC_h8040][CNT_h8040] = &D_801CB2B0_h8040[D_801CB1E0_h8040]; \
        D_801CB320_h8040[D_801CB1DC_h8040][CNT_h8040] = &D_801CB2D0_h8040[D_801CB1E0_h8040]; \
        D_801CB350_h8040[D_801CB1DC_h8040][CNT_h8040] = D_801CB2E0_h8040[D_801CB1E0_h8040]; \
        D_801CB1E0_h8040++; \
        CNT_h8040++; \
    }
/* Draw a quad that may straddle the split height, each part with its own matrix. */
s32 func_801C8040(SV_h8040 *v0, SV_h8040 *v1, SV_h8040 *v2, SV_h8040 *v3, CV_h8040 *c0, CV_h8040 *c1, CV_h8040 *c2, CV_h8040 *c3, u32 uv01, u32 uv23) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB1DC_h8040 = 0;
    D_801CB1D4_h8040[1] = 0;
    y = D_801CB1D0_h8040;
    D_801CB1D4_h8040[0] = 0;
    D_801CB1E0_h8040 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        SetRotMatrix_h8040(&D_801CB260_h8040[0]);
        SetTransMatrix_h8040(&D_801CB260_h8040[0]);
        if (D_801CB2A0_h8040[0] == 0) {
            func_801C6F14_h8040(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        SetRotMatrix_h8040(&D_801CB260_h8040[1]);
        SetTransMatrix_h8040(&D_801CB260_h8040[1]);
        if (D_801CB2A0_h8040[1] == 0) {
            func_801C6F14_h8040(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 2;
    }
    EDGE_h8040(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h8040(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h8040(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h8040(v2, v0, c2, c0, uv23, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CB2F0_h8040[i][0]->vy >= y - 2 && D_801CB2F0_h8040[i][1]->vy >= y - 2 && D_801CB2F0_h8040[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CB2A0_h8040[side] == 0) {
            SetRotMatrix_h8040(&D_801CB260_h8040[side]);
            SetTransMatrix_h8040(&D_801CB260_h8040[side]);
            switch (D_801CB1D4_h8040[i]) {
            case 3:
                uv0 = D_801CB350_h8040[i][0] | (D_801CB350_h8040[i][1] << 16);
                uvs = D_801CB350_h8040[i][2];
                func_801C6678_h8040(D_801CB2F0_h8040[i][0], D_801CB2F0_h8040[i][1], D_801CB2F0_h8040[i][2], D_801CB320_h8040[i][0], D_801CB320_h8040[i][1], D_801CB320_h8040[i][2], uv0, uvs);
                break;
            case 4:
                uv0 = D_801CB350_h8040[i][0] | (D_801CB350_h8040[i][1] << 16);
                uv1 = D_801CB350_h8040[i][3] | (D_801CB350_h8040[i][2] << 16);
                func_801C6F14_h8040(D_801CB2F0_h8040[i][0], D_801CB2F0_h8040[i][1], D_801CB2F0_h8040[i][3], D_801CB2F0_h8040[i][2], D_801CB320_h8040[i][0], D_801CB320_h8040[i][1], D_801CB320_h8040[i][3], D_801CB320_h8040[i][2], uv0, uv1);
                break;
            case 5:
                uv0 = D_801CB350_h8040[i][0] | (D_801CB350_h8040[i][1] << 16);
                uvs = D_801CB350_h8040[i][2];
                func_801C6678_h8040(D_801CB2F0_h8040[i][0], D_801CB2F0_h8040[i][1], D_801CB2F0_h8040[i][2], D_801CB320_h8040[i][0], D_801CB320_h8040[i][1], D_801CB320_h8040[i][2], uv0, uvs);
                uv0 = D_801CB350_h8040[i][0] | (D_801CB350_h8040[i][2] << 16);
                uv1 = D_801CB350_h8040[i][4] | (D_801CB350_h8040[i][3] << 16);
                func_801C6F14_h8040(D_801CB2F0_h8040[i][0], D_801CB2F0_h8040[i][2], D_801CB2F0_h8040[i][4], D_801CB2F0_h8040[i][3], D_801CB320_h8040[i][0], D_801CB320_h8040[i][2], D_801CB320_h8040[i][4], D_801CB320_h8040[i][3], uv0, uv1);
                break;
            }
        }
    }
}

typedef struct { u8 r, g, b, cd; } Col_h8CE8;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h8CE8 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h8CE8;
extern s32 D_800A123C_h8CE8 asm("D_800A123C");
extern s32 D_800A1240_h8CE8 asm("D_800A1240");
extern s32 D_801CB1C8_h8CE8 asm("D_801CB1C8");
extern s32 D_801CB1E4_h8CE8 asm("D_801CB1E4");
extern u16 D_801CB240_h8CE8 asm("D_801CB240");
extern u16 D_801CB242_h8CE8 asm("D_801CB242");
extern Col_h8CE8 D_801CB244_h8CE8 asm("D_801CB244");
void func_8009583C_h8CE8(Obj_h8CE8 *, s32, void *) asm("func_8009583C");
void func_801C8FB0_h8CE8(s32, s32, s32, s32) asm("func_801C8FB0");
void func_801C92F8_h8CE8(s32, s32, s32, s32) asm("func_801C92F8");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C8CE8(Obj_h8CE8 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB1E4_h8CE8 = arg1;
    D_801CB1C8_h8CE8 = 0;
    m0 = D_800A123C_h8CE8;
    nparts = *obj->model[1];
    m1 = D_800A1240_h8CE8;
    for (i = 0; i < nparts; i++) {
        D_801CB244_h8CE8 = obj->cols[i];
        D_801CB244_h8CE8.r = D_801CB244_h8CE8.r * obj->r / 128;
        D_801CB244_h8CE8.g = D_801CB244_h8CE8.g * obj->g / 128;
        D_801CB244_h8CE8.b = D_801CB244_h8CE8.b * obj->b / 128;
        D_801CB242_h8CE8 = obj->clut;
        D_801CB240_h8CE8 = obj->tpage & 0xFF9F;
        cd = D_801CB244_h8CE8.cd;
        D_801CB244_h8CE8.cd = cd & 0xF2;
        D_801CB240_h8CE8 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CB244_h8CE8.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CB244_h8CE8.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CB244_h8CE8.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CB244_h8CE8.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CB244_h8CE8.cd |= 0x80;
        }
        func_8009583C_h8CE8(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CB244_h8CE8.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C8FB0_h8CE8(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C92F8_h8CE8(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h8FB0;
typedef struct { u8 r, g, b, cd; } Col_h8FB0;
typedef struct { s32 col; u32 a; u32 b; } Prim_h8FB0;
extern u16 D_801CB24A_h8FB0 asm("D_801CB24A");
extern u16 D_801CB248_h8FB0 asm("D_801CB248");
void func_801C96F0_h8FB0(SVec_h8FB0 *, SVec_h8FB0 *, SVec_h8FB0 *, Col_h8FB0 *, Col_h8FB0 *, Col_h8FB0 *, s32, u16) asm("func_801C96F0");
extern s32 D_801CB1CC_h8FB0 asm("D_801CB1CC");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C8FB0(u8 *verts, u8 *cols, s16 count, Prim_h8FB0 *p) {
    SVec_h8FB0 cache[32];
    SVec_h8FB0 v0, v1, v2;
    Col_h8FB0 c0, c1, c2;
    SVec_h8FB0 *s;
    s32 pos;
    SVec_h8FB0 *d0, *d1, *d2;
    Col_h8FB0 *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB1CC_h8FB0 = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CB24A_h8FB0 = f0;
        D_801CB248_h8FB0 = f1;
        cur = tex;
        D_801CB1CC_h8FB0++;
        if (i0 < 0) {
            v0 = *(SVec_h8FB0 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h8FB0 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h8FB0 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h8FB0 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h8FB0 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h8FB0 *)(verts + i2);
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
        d0 = (SVec_h8FB0 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h8FB0 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h8FB0 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h8FB0 *)(cols + (w0 >> 1));
        c1 = *(Col_h8FB0 *)(cols + (w1 >> 1));
        c2 = *(Col_h8FB0 *)(cols + (w2 >> 1));
        func_801C96F0_h8FB0(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h92F8;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h92F8;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h92F8;
extern u16 D_801CB24A_h92F8 asm("D_801CB24A");
extern u16 D_801CB248_h92F8 asm("D_801CB248");
void func_801C9DD0_h92F8(SVec_h6B1C_h92F8 *, SVec_h6B1C_h92F8 *, SVec_h6B1C_h92F8 *, SVec_h6B1C_h92F8 *, Col_h6B1C_h92F8 *, Col_h6B1C_h92F8 *, Col_h6B1C_h92F8 *, Col_h6B1C_h92F8 *, s32, s32) asm("func_801C9DD0");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C92F8(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h92F8 *p) {
    SVec_h6B1C_h92F8 cache[32];
    SVec_h6B1C_h92F8 v0, v1, v2, v3;
    Col_h6B1C_h92F8 c0, c1, c2, c3;
    SVec_h6B1C_h92F8 *s;
    SVec_h6B1C_h92F8 *d0, *d1, *d2, *d3;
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
        D_801CB24A_h92F8 = f0;
        D_801CB248_h92F8 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h92F8 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h92F8 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h92F8 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h92F8 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h92F8 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h92F8 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h92F8 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h92F8 *)(verts + j3);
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
        d0 = (SVec_h6B1C_h92F8 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h92F8 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h92F8 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h92F8 *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h92F8 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h92F8 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h92F8 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h92F8 *)(cols + (j3 >> 1));
        func_801C9DD0_h92F8(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h96F0;
typedef struct { u8 r, g, b, cd; } CV_h96F0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h96F0;
extern s32 D_801CB1D0_h96F0 asm("D_801CB1D0");
extern s32 D_801CB1D4_h96F0[2] asm("D_801CB1D4");
extern s32 D_801CB1DC_h96F0 asm("D_801CB1DC");
extern s32 D_801CB1E0_h96F0 asm("D_801CB1E0");
extern SV_h96F0 D_801CB2B0_h96F0[4] asm("D_801CB2B0");
extern CV_h96F0 D_801CB2D0_h96F0[4] asm("D_801CB2D0");
extern u16 D_801CB2E0_h96F0[8] asm("D_801CB2E0");
extern SV_h96F0 *D_801CB2F0_h96F0[2][5] asm("D_801CB2F0");
extern CV_h96F0 *D_801CB320_h96F0[2][5] asm("D_801CB320");
extern u16 D_801CB350_h96F0[2][5] asm("D_801CB350");
extern u16 D_801CB364_h96F0 asm("D_801CB364");
extern u16 D_801CB366_h96F0 asm("D_801CB364+2");
extern Mx_h96F0 D_801CB260_h96F0[2] asm("D_801CB260");
extern s32 D_801CB2A0_h96F0[2] asm("D_801CB2A0");
s32 func_801C74AC_h96F0(SV_h96F0 *, SV_h96F0 *, CV_h96F0 *, CV_h96F0 *, u16, u16, s32, SV_h96F0 *, CV_h96F0 *, u16 *) asm("func_801C74AC");
s32 func_801CAD18_h96F0(void) asm("func_801CAD18");
#define CNT_h96F0 D_801CB1D4_h96F0[D_801CB1DC_h96F0]
#define EDGE_h96F0(pa, pb, ca, cb, uva, uvb) \
    D_801CB364_h96F0 = uva; \
    D_801CB2F0_h96F0[D_801CB1DC_h96F0][CNT_h96F0] = pa; \
    D_801CB366_h96F0 = uvb; \
    D_801CB350_h96F0[D_801CB1DC_h96F0][CNT_h96F0] = uva; \
    CNT_h96F0++; \
    if (func_801C74AC_h96F0(pa, pb, ca, cb, D_801CB364_h96F0, D_801CB366_h96F0, y, &D_801CB2B0_h96F0[D_801CB1E0_h96F0], &D_801CB2D0_h96F0[D_801CB1E0_h96F0], &D_801CB2E0_h96F0[D_801CB1E0_h96F0])) { \
        D_801CB2F0_h96F0[D_801CB1DC_h96F0][CNT_h96F0] = &D_801CB2B0_h96F0[D_801CB1E0_h96F0]; \
        D_801CB320_h96F0[D_801CB1DC_h96F0][CNT_h96F0] = &D_801CB2D0_h96F0[D_801CB1E0_h96F0]; \
        D_801CB350_h96F0[D_801CB1DC_h96F0][CNT_h96F0] = D_801CB2E0_h96F0[D_801CB1E0_h96F0]; \
        CNT_h96F0++; \
        D_801CB1DC_h96F0 = (D_801CB1DC_h96F0 + 1) & 1; \
        D_801CB2F0_h96F0[D_801CB1DC_h96F0][CNT_h96F0] = &D_801CB2B0_h96F0[D_801CB1E0_h96F0]; \
        D_801CB320_h96F0[D_801CB1DC_h96F0][CNT_h96F0] = &D_801CB2D0_h96F0[D_801CB1E0_h96F0]; \
        D_801CB350_h96F0[D_801CB1DC_h96F0][CNT_h96F0] = D_801CB2E0_h96F0[D_801CB1E0_h96F0]; \
        D_801CB1E0_h96F0++; \
        CNT_h96F0++; \
    }
/* Triangle version of func_801C9DD0: split at height D_801CB1D0 into the polygons above and below. */
s32 func_801C96F0(SV_h96F0 *v0, SV_h96F0 *v1, SV_h96F0 *v2, CV_h96F0 *c0, CV_h96F0 *c1, CV_h96F0 *c2, u32 uv01, u16 uv2) {
    s32 y;

    D_801CB1DC_h96F0 = 0;
    D_801CB1D4_h96F0[1] = 0;
    y = D_801CB1D0_h96F0;
    D_801CB1D4_h96F0[0] = 0;
    D_801CB1E0_h96F0 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        return 2;
    }
    EDGE_h96F0(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h96F0(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h96F0(v2, v0, c2, c0, uv2, uv01);
    return func_801CAD18_h96F0();
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h9DD0;
typedef struct { u8 r, g, b, cd; } Col_h9DD0;
extern s32 D_801CB1D0_h9DD0 asm("D_801CB1D0");
extern s32 D_801CB1D4_h9DD0[2] asm("D_801CB1D4");
extern s32 D_801CB1DC_h9DD0 asm("D_801CB1DC");
extern s32 D_801CB1E0_h9DD0 asm("D_801CB1E0");
extern SVec_h9DD0 D_801CB2B0_h9DD0[4] asm("D_801CB2B0");
extern Col_h9DD0 D_801CB2D0_h9DD0[4] asm("D_801CB2D0");
extern u16 D_801CB2E0_h9DD0[8] asm("D_801CB2E0");
extern SVec_h9DD0 *D_801CB2F0_h9DD0[2][5] asm("D_801CB2F0");
extern Col_h9DD0 *D_801CB320_h9DD0[2][5] asm("D_801CB320");
extern u16 D_801CB350_h9DD0[2][5] asm("D_801CB350");
extern u16 D_801CB364_h9DD0 asm("D_801CB364");
extern u16 D_801CB226_h9DD0 asm("D_801CB364+2");
s32 func_801C74AC_h9DD0(SVec_h9DD0 *, SVec_h9DD0 *, Col_h9DD0 *, Col_h9DD0 *, u16, u16, s32, SVec_h9DD0 *, Col_h9DD0 *,
                     u16 *) asm("func_801C74AC");
s32 func_801CAD18_h9DD0(void) asm("func_801CAD18");
#define CNT_h9DD0 D_801CB1D4_h9DD0[D_801CB1DC_h9DD0]
#define EDGE_h9DD0(pa, pb, ca, cb, uva, uvb)                                                        \
    D_801CB364_h9DD0 = uva;                                                                    \
    D_801CB2F0_h9DD0[D_801CB1DC_h9DD0][CNT_h9DD0] = pa;                                                 \
    D_801CB226_h9DD0 = uvb;                                                                    \
    D_801CB350_h9DD0[D_801CB1DC_h9DD0][CNT_h9DD0] = uva;                                                \
    CNT_h9DD0++;                                                                                  \
    if (func_801C74AC_h9DD0(pa, pb, ca, cb, D_801CB364_h9DD0, D_801CB226_h9DD0, y,                 \
                         &D_801CB2B0_h9DD0[D_801CB1E0_h9DD0], &D_801CB2D0_h9DD0[D_801CB1E0_h9DD0],         \
                         &D_801CB2E0_h9DD0[D_801CB1E0_h9DD0])) {                                     \
        D_801CB2F0_h9DD0[D_801CB1DC_h9DD0][CNT_h9DD0] = &D_801CB2B0_h9DD0[D_801CB1E0_h9DD0];                  \
        D_801CB320_h9DD0[D_801CB1DC_h9DD0][CNT_h9DD0] = &D_801CB2D0_h9DD0[D_801CB1E0_h9DD0];                  \
        D_801CB350_h9DD0[D_801CB1DC_h9DD0][CNT_h9DD0] = D_801CB2E0_h9DD0[D_801CB1E0_h9DD0];                   \
        CNT_h9DD0++;                                                                              \
        D_801CB1DC_h9DD0 = (D_801CB1DC_h9DD0 + 1) & 1;                                               \
        D_801CB2F0_h9DD0[D_801CB1DC_h9DD0][CNT_h9DD0] = &D_801CB2B0_h9DD0[D_801CB1E0_h9DD0];                  \
        D_801CB320_h9DD0[D_801CB1DC_h9DD0][CNT_h9DD0] = &D_801CB2D0_h9DD0[D_801CB1E0_h9DD0];                  \
        D_801CB350_h9DD0[D_801CB1DC_h9DD0][CNT_h9DD0] = D_801CB2E0_h9DD0[D_801CB1E0_h9DD0];                   \
        D_801CB1E0_h9DD0++;                                                                       \
        CNT_h9DD0++;                                                                              \
    }
/* Splits quad v0 v1 v3 v2 at height D_801CB1D0 into the polygons above and below it (two vertex
   lists, switching list at each crossing). Returns 1 if the quad is wholly at or above the line,
   2 if wholly below. */
s32 func_801C9DD0(SVec_h9DD0 *v0, SVec_h9DD0 *v1, SVec_h9DD0 *v2, SVec_h9DD0 *v3, Col_h9DD0 *c0, Col_h9DD0 *c1,
                  Col_h9DD0 *c2, Col_h9DD0 *c3, u32 uv01, u32 uv23) {
    s32 y;

    D_801CB1DC_h9DD0 = 0;
    D_801CB1D4_h9DD0[1] = 0;
    y = D_801CB1D0_h9DD0;
    D_801CB1D4_h9DD0[0] = 0;
    D_801CB1E0_h9DD0 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        return 2;
    }
    EDGE_h9DD0(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h9DD0(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h9DD0(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h9DD0(v2, v0, c2, c0, uv23, uv01);
    return func_801CAD18_h9DD0();
}

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b704(s32) asm("func_80025114");
s32 rsin_d6_b704(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801CA6B8(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b704(angle) - d.vz * rsin_d6_b704(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b704(angle) + d.vz * rcos_d6_b704(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b704(angle) + d.vx * rcos_d6_b704(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b704(angle) - d.vx * rsin_d6_b704(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b704(angle) - d.vy * rsin_d6_b704(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b704(angle) + d.vy * rcos_d6_b704(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_hA954;
typedef struct {
    SVec_hA954 p0;
    SVec_hA954 p1;
    s32 vel[3];
    u8 pad1c[4];
    u16 uv0;
    u16 uv1;
    u16 tpage;
    u16 clut;
    s32 t;
    s32 tmax;
} Spark_hA954;
typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad;
} PolyFT3_hA954;
extern s32 D_801CB1E4_hA954 asm("D_801CB1E4");
extern void *D_8007ED6C_hA954 asm("D_8007ED6C");
extern u32 *D_8007EE0C_hA954 asm("D_8007EE0C");
extern PolyFT3_hA954 *D_1F800014_hA954 asm("D_1F800014");
extern s32 D_800A1204_hA954 asm("D_800A1204");
void func_80033F20_hA954(Spark_hA954 *) asm("func_80033F20");
void func_801CA6B8_hA954(SVec_hA954 *, SVec_hA954 *, s32, s32) asm("func_801CA6B8");
void SetRotMatrix_hA954(void *) asm("SetRotMatrix");
void SetTransMatrix_hA954(void *) asm("SetTransMatrix");
void func_80011474_hA954(PolyFT3_hA954 *, s32) asm("func_80011474");
void AddPrim_hA954(void *, void *) asm("AddPrim");
#define gte_ldv3_hA954(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hA954() __asm__ volatile ("nop; nop; rtpt")
#define gte_avsz3_hA954() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hA954(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_ft3_hA954(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
/* Spark update and draw: steps the timer (forwards or backwards; the spark ends at either end),
   bends a small triangle around the segment midpoint, moves it along its velocity and draws it
   as a textured triangle that darkens with time. */
void func_801CA954(Spark_hA954 *sp) {
    SVec_hA954 v0;
    SVec_hA954 v1;
    SVec_hA954 v2;
    SVec_hA954 mid;
    u8 unused[0x10];
    s32 otz;
    s32 ang;
    s32 col;
    PolyFT3_hA954 *prim;

    if (D_801CB1E4_hA954 != 0) {
        if (--sp->t < 0) {
            func_80033F20_hA954(sp);
        }
    } else if (++sp->t >= sp->tmax) {
        func_80033F20_hA954(sp);
    }
    ang = (sp->t << 24) >> 16;
    mid.vx = (sp->p0.vx + sp->p1.vx) >> 1;
    mid.vy = (sp->p0.vy + sp->p1.vy) >> 1;
    mid.vz = (sp->p0.vz + sp->p1.vz) >> 1;
    v0 = sp->p0;
    v1 = sp->p1;
    v2.vx = v0.vx + 5;
    v2.vy = v0.vy + 5;
    v2.vz = v0.vz + 5;
    func_801CA6B8_hA954(&v0, &mid, ang, 2);
    func_801CA6B8_hA954(&v1, &mid, ang, 2);
    func_801CA6B8_hA954(&v2, &mid, ang, 2);
    v0.vx += sp->vel[0] * sp->t;
    v0.vy += sp->vel[1] * sp->t;
    v0.vz += sp->vel[2] * sp->t;
    v1.vx += sp->vel[0] * sp->t;
    v1.vy += sp->vel[1] * sp->t;
    v1.vz += sp->vel[2] * sp->t;
    v2.vx += sp->vel[0] * sp->t;
    v2.vy += sp->vel[1] * sp->t;
    v2.vz += sp->vel[2] * sp->t;
    col = -0x70 - sp->t * 14;
    SetRotMatrix_hA954(D_8007ED6C_hA954);
    SetTransMatrix_hA954(D_8007ED6C_hA954);
    prim = D_1F800014_hA954;
    D_1F800014_hA954 = prim + 1;
    gte_ldv3_hA954(&v0, &v1, &v2);
    gte_rtpt_hA954();
    gte_stsxy3_ft3_hA954(prim);
    gte_avsz3_hA954();
    gte_stotz_hA954(&otz);
    *(u16 *)((u8 *)prim + 0x16) = sp->tpage;
    *(u16 *)((u8 *)prim + 0xE) = sp->clut;
    *(u16 *)((u8 *)prim + 0xC) = sp->uv0;
    *(u16 *)((u8 *)prim + 0x14) = sp->uv1;
    *(u16 *)((u8 *)prim + 0x1C) = sp->uv1;
    otz >>= D_800A1204_hA954;
    *(u8 *)((u8 *)prim + 0x3) = 7;
    *(u8 *)((u8 *)prim + 0x4) = col;
    *(u8 *)((u8 *)prim + 0x5) = col;
    *(u8 *)((u8 *)prim + 0x6) = col;
    *(u8 *)((u8 *)prim + 0x7) = 0x24;
    func_80011474_hA954(prim, 1);
    AddPrim_hA954(D_8007EE0C_hA954 + otz, prim);
}

typedef struct { s16 vx, vy, vz, pad; } SVec_hAD18;
typedef struct { s16 a, b; } Pair_hAD18;
typedef struct {
    SVec_hAD18 pos;
    SVec_hAD18 pos2;
    s32 dx, dy, dz;
    s32 pad1C;
    Pair_hAD18 uv;
    u16 attr;
    u16 clut;
    s32 timer;
    s32 delay;
} Spark_hAD18;
s32 rand_hAD18(void) asm("rand");
Spark_hAD18 *func_80033D80_hAD18(s32, void (*)()) asm("func_80033D80");
void func_801CA954_hAD18() asm("func_801CA954");
extern s32 D_801CB1E0_hAD18 asm("D_801CB1E0");
extern s32 D_801CB1E4_hAD18 asm("D_801CB1E4");
extern u16 D_801CB240_hAD18 asm("D_801CB240");
extern u16 D_801CB242_hAD18 asm("D_801CB242");
extern SVec_hAD18 D_801CB2B0_hAD18[2] asm("D_801CB2B0");
extern Pair_hAD18 D_801CB2E0_hAD18 asm("D_801CB2E0");
/* Spawn one spark task (once the effect is past stage 1) with a random X/Z drift. */
void func_801CAD18(void) {
    Spark_hAD18 *s;

    if (D_801CB1E0_hAD18 >= 2) {
        s = func_80033D80_hAD18(0x30, func_801CA954_hAD18);
        if (s != NULL) {
            s->timer = 0;
            s->pos = D_801CB2B0_hAD18[0];
            s->pos2 = D_801CB2B0_hAD18[1];
            s->uv.a = D_801CB2E0_hAD18.a;
            s->uv.b = D_801CB2E0_hAD18.b;
            s->attr = (D_801CB240_hAD18 & 0xFF9F) | 0x20;
            s->clut = D_801CB242_hAD18;
            s->dx = (rand_hAD18() % 3 - 1) * 3;
            s->dy = -1;
            s->dz = (rand_hAD18() % 3 - 1) * 3;
            if (D_801CB1E4_hAD18 != 0) {
                s->timer = 10;
                s->delay = 0;
            } else {
                s->timer = 0;
                s->delay = 10;
            }
        }
    }
}

extern s32 D_801CB22C_b0 asm("D_801CB22C");
extern s32 D_801CB230_b0 asm("D_801CB230");
extern s32 D_801CB234_b0 asm("D_801CB234");

/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CAE84(u8 *arg) {
    s32 v;

    D_801CB22C_b0 = 0x180;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0 = 0;
    D_801CB234_b0 = v;
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_hAEA8;
typedef struct { Kz_hAEA8 *m; s16 h4, h6, h8, hA, hC, hE; u8 p10[4]; u32 w14; u16 h18; u8 b1A, b1B; } Ac_hAEA8;
extern u8 D_801CB1E8_hAEA8[] asm("D_801CB1E8");
extern Ac_hAEA8 *D_801CB370_hAEA8 asm("D_801CB370");
extern Kz_hAEA8 *D_801CB36C_hAEA8 asm("D_801CB36C");
extern void func_80029C68_hAEA8(void *) asm("func_80029C68");
extern void func_8002E5B8_hAEA8() asm("func_8002E5B8");
extern void func_800B4058_hAEA8(s32) asm("func_800B4058");
extern void func_800B417C_hAEA8() asm("func_800B417C");
extern void func_8002B41C_hAEA8() asm("func_8002B41C");
extern s32 func_80041F0C_hAEA8(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_hAEA8(s32) asm("func_80041F6C");
extern void func_800961E4_hAEA8(s32, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_hAEA8(s32, s32, s32) asm("func_80096238");
extern void func_8009B0D8_hAEA8() asm("func_8009B0D8");
extern Ac_hAEA8 *func_8003099C_hAEA8(s32) asm("func_8003099C");
extern void func_80096190_hAEA8(Kz_hAEA8 *, s32) asm("func_80096190");
extern void func_800961A4_hAEA8(Kz_hAEA8 *, s32) asm("func_800961A4");
void func_801CAEA8(void) {
    s32 e, k, i;

    func_80029C68_hAEA8(D_801CB1E8_hAEA8);
    func_8002E5B8_hAEA8();
    func_800B4058_hAEA8(1);
    func_800B417C_hAEA8();
    e = func_80041F0C_hAEA8(0x14, 0x30746361);
    if (e != 0) {
        k = func_80041F6C_hAEA8(e);
        func_800961E4_hAEA8(k, 1, 0, 0x1C0, 0x100);
        func_80096238_hAEA8(k, 0x100, 0xE2);
        func_8009B0D8_hAEA8(k, 0, 0);
    }
    if (func_80041F0C_hAEA8(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((D_801CB370_hAEA8 = func_8003099C_hAEA8(i)) != 0) {
            D_801CB370_hAEA8->hC = 0x80;
            func_8009B0D8_hAEA8(D_801CB370_hAEA8->m, 0x80, D_801CB370_hAEA8->b1A);
            i++;
        }
    }
    D_801CB370_hAEA8 = func_8003099C_hAEA8(-1);
    D_801CB36C_hAEA8 = D_801CB370_hAEA8->m;
    func_80096190_hAEA8(D_801CB36C_hAEA8, 1);
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hAFCC;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_hAFCC;
extern s32 D_8007ED6C_hAFCC asm("D_8007ED6C");
extern Mt_hAFCC D_801CB198_hAFCC asm("D_801CB198");
extern s32 D_801CB23C_hAFCC asm("D_801CB23C");
extern s16 D_1F800010_hAFCC asm("D_1F800010");
extern void func_801C5EB4_hAFCC(s32, s32) asm("func_801C5EB4");
extern s32 D_801CB22C_hAFCC asm("D_801CB22C");
extern s32 D_801CB230_hAFCC asm("D_801CB230");
extern s32 D_801CB234_hAFCC asm("D_801CB234");
extern Kz_hAFCC *D_801CB36C_hAFCC asm("D_801CB36C");
extern void func_800961A4_hAFCC(Kz_hAFCC *, s32) asm("func_800961A4");
extern void func_801C5F08_hAFCC(s32, s32) asm("func_801C5F08");
extern void func_80096190_hAFCC(Kz_hAFCC *, s32) asm("func_80096190");
extern s32 D_800A1274_hAFCC asm("D_800A1274");
extern void func_80096888_hAFCC(Kz_hAFCC *) asm("func_80096888");
extern s32 D_800A1258_hAFCC asm("D_800A1258");
extern void func_801C5F20_hAFCC(s32) asm("func_801C5F20");
extern void func_801C5F2C_hAFCC(Kz_hAFCC *, s32) asm("func_801C5F2C");
extern s32 D_8007EE0C_hAFCC asm("D_8007EE0C");
extern s32 D_801CB218_hAFCC asm("D_801CB218");
void func_801CAFCC(void) {
    Mt_hAFCC m = D_801CB198_hAFCC;

    D_801CB23C_hAFCC += D_1F800010_hAFCC;
    func_801C5EB4_hAFCC(0, D_8007ED6C_hAFCC);
    func_801C5EB4_hAFCC(1, D_8007ED6C_hAFCC);
    if (D_801CB22C_hAFCC == 0x180) {
        D_801CB230_hAFCC += D_1F800010_hAFCC;
        if (D_801CB230_hAFCC > D_801CB234_hAFCC) {
            D_801CB22C_hAFCC = 0;
            func_800961A4_hAFCC(D_801CB36C_hAFCC, 1);
        } else {
            func_801C5F08_hAFCC(1, 1);
            func_801C5F08_hAFCC(0, 0);
            func_80096190_hAFCC(D_801CB36C_hAFCC, 1);
            D_800A1274_hAFCC = D_8007ED6C_hAFCC;
            func_80096888_hAFCC(D_801CB36C_hAFCC);
            D_800A1258_hAFCC = 0;
            func_801C5F20_hAFCC(0);
            func_801C5F2C_hAFCC(D_801CB36C_hAFCC, D_8007EE0C_hAFCC);
            func_801C5F20_hAFCC(-D_801CB218_hAFCC);
            func_80096190_hAFCC(D_801CB36C_hAFCC, 1);
        }
    }
}

s32 func_80029C94_b126(s32 *) asm("func_80029C94");
s32 func_800B409C_b126() asm("func_800B409C");
extern s32 D_801CB1E8_b126 asm("D_801CB1E8");

void func_801CB138(void) {
    func_80029C94_b126(&D_801CB1E8_b126);
    func_800B409C_b126();
}
