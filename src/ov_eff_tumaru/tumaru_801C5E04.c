#include "common.h"

s32 func_8002CEB4_b0_b2(s32, s32) asm("func_8002CEB4");
void func_801CAEDC_b0_b2(void) asm("func_801CAEDC");
void func_801CAE9C_b0_b2(s32) asm("func_801CAE9C");
void func_801CAEBC_b0_b2(s32) asm("func_801CAEBC");
void func_801CB014_b0_b2(void) asm("func_801CB014");
void func_801CB01C_b0_b2(void) asm("func_801CB01C");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEDC_b0_b2();
        break;
    case 0x180:
        func_801CAE9C_b0_b2(arg1);
        break;
    case 0x181:
        func_801CAEBC_b0_b2(arg1);
        break;
    case 1:
        func_801CB014_b0_b2();
        break;
    case 2:
        func_801CB01C_b0_b2();
        ret = func_8002CEB4_b0_b2(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b2(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801C5EB4 (0 immediates changed) */
typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1_1CB120_b700[] asm("D_801CB120");
/* Store a 32-byte record in slot N. */
void func_801C5ECC(s32 n, Slot_g *src) {
    D_801CB260_b1_1CB120_b700[n] = *src;
}

extern s32 D_801CB160_b34[] asm("D_801CB160");
void func_801C5F20(s32 arg0, s32 arg1) {
    D_801CB160_b34[arg0] = arg1;
}

extern s32 D_801CB094_b222 asm("D_801CB094");

void func_801C5F38(s32 arg0) {
    D_801CB094_b222 = arg0;
}

/* near-twin of func_801C5F88 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_f;
typedef struct { s32 vx, vy, vz, pad; } Vec_f;
extern SVec_f D_801CB8D4_f_1CB040_b703 asm("D_801CB040");
extern Vec_f D_801CB8DC_f_1CB048_b703 asm("D_801CB048");
extern SVec_f D_801CBA94_f_1CB168_b703 asm("D_801CB168");
extern s32 D_800A123C_f_b703 asm("D_800A123C");
extern s32 D_800A1240_f_b703 asm("D_800A1240");
extern void *D_800A1274_f_b703 asm("D_800A1274");
void *memset_f_b703(void *, s32, s32) asm("memset");
void func_80094140_f_b703(u8 *) asm("func_80094140");
void func_80094318_f_b703(u8 *) asm("func_80094318");
void func_80097918_f_b703(u8 *, u8 *, u8 *) asm("func_80097918");
void func_800AB82C_f_b703(u8 *, s32) asm("func_800AB82C");
void func_80020E94_f_b703(u8 *, s32, s32) asm("func_80020E94");
void SetRotMatrix_f_b703(void *) asm("SetRotMatrix");
void SetTransMatrix_f_b703(void *) asm("SetTransMatrix");
void func_801C60CC_f_1C6088_b703(u8 *, s32) asm("func_801C6088");
/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void func_801C5F44(u8 *obj, s32 arg1) {
    SVec_f a;
    SVec_f b;
    Vec_f c;
    Vec_f d;

    a = D_801CB8D4_f_1CB040_b703;
    memset_f_b703(&b, 0, sizeof(b));
    c = D_801CB8DC_f_1CB048_b703;
    memset_f_b703(&d, 0, sizeof(d));
    func_80094140_f_b703(obj);
    func_80094318_f_b703(obj);
    func_80097918_f_b703(obj, obj + 0x1E4, obj + 0x1EC);
    func_800AB82C_f_b703(obj, arg1);
    func_80020E94_f_b703(obj, D_800A123C_f_b703, D_800A1240_f_b703);
    SetRotMatrix_f_b703(D_800A1274_f_b703);
    SetTransMatrix_f_b703(D_800A1274_f_b703);
    func_801C60CC_f_1C6088_b703(obj, arg1);
    D_801CBA94_f_1CB168_b703.vx = *(s32 *)(obj + 0x84) >> 12;
    D_801CBA94_f_1CB168_b703.vy = *(s32 *)(obj + 0x88) >> 12;
    D_801CBA94_f_1CB168_b703.vz = *(s32 *)(obj + 0x8C) >> 12;
}

typedef struct { u8 r, g, b, cd; } Col_h6088;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h6088 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h6088;
extern s32 D_800A123C_h6088 asm("D_800A123C");
extern s32 D_800A1240_h6088 asm("D_800A1240");
extern s32 D_801CB08C_h6088 asm("D_801CB08C");
extern s32 D_801CB10C_h6088 asm("D_801CB10C");
extern u16 D_801CB100_h6088 asm("D_801CB100");
extern u16 D_801CB102_h6088 asm("D_801CB102");
extern Col_h6088 D_801CB104_h6088 asm("D_801CB104");
void func_8009583C_h6088(Obj_h6088 *, s32, void *) asm("func_8009583C");
void func_801C6348_h6088(s32, s32, s32, s32) asm("func_801C6348");
void func_801C6B34_h6088(s32, s32, s32, s32) asm("func_801C6B34");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C6088(Obj_h6088 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB10C_h6088 = arg1;
    D_801CB08C_h6088 = 0;
    m0 = D_800A123C_h6088;
    nparts = *obj->model[1];
    m1 = D_800A1240_h6088;
    for (i = 0; i < nparts; i++) {
        D_801CB104_h6088 = obj->cols[i];
        D_801CB104_h6088.r = D_801CB104_h6088.r * obj->r / 128;
        D_801CB104_h6088.g = D_801CB104_h6088.g * obj->g / 128;
        D_801CB104_h6088.b = D_801CB104_h6088.b * obj->b / 128;
        D_801CB102_h6088 = obj->clut;
        D_801CB100_h6088 = obj->tpage & 0xFF9F;
        cd = D_801CB104_h6088.cd;
        D_801CB100_h6088 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CB104_h6088.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CB104_h6088.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CB104_h6088.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CB104_h6088.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CB104_h6088.cd |= 0x80;
        }
        func_8009583C_h6088(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CB104_h6088.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6348_h6088(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C6B34_h6088(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6348;
typedef struct { u8 r, g, b, cd; } Col_h6348;
typedef struct { s32 col; u32 a; u32 b; } Prim_h6348;
extern u16 D_801CB10A_h6348 asm("D_801CB10A");
extern u16 D_801CB108_h6348 asm("D_801CB108");
void func_801C76CC_h6348(SVec_h6348 *, SVec_h6348 *, SVec_h6348 *, Col_h6348 *, Col_h6348 *, Col_h6348 *, s32, u16) asm("func_801C76CC");
extern s32 D_801CB090_h6348 asm("D_801CB090");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6348(u8 *verts, u8 *cols, s16 count, Prim_h6348 *p) {
    SVec_h6348 cache[32];
    SVec_h6348 v0, v1, v2;
    Col_h6348 c0, c1, c2;
    SVec_h6348 *s;
    s32 pos;
    SVec_h6348 *d0, *d1, *d2;
    Col_h6348 *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB090_h6348 = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CB10A_h6348 = f0;
        D_801CB108_h6348 = f1;
        cur = tex;
        D_801CB090_h6348++;
        if (i0 < 0) {
            v0 = *(SVec_h6348 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h6348 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h6348 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6348 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h6348 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6348 *)(verts + i2);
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
        d0 = (SVec_h6348 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h6348 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6348 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h6348 *)(cols + (w0 >> 1));
        c1 = *(Col_h6348 *)(cols + (w1 >> 1));
        c2 = *(Col_h6348 *)(cols + (w2 >> 1));
        func_801C76CC_h6348(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h6690;
typedef struct { u8 r, g, b, cd; } CV_h6690;
typedef struct { u8 tag[3]; u8 len; CV_h6690 c0; s16 x0, y0; u8 u0, v0; u16 clut; CV_h6690 c1; s16 x1, y1; u8 u1, v1; u16 tpage; CV_h6690 c2; s16 x2, y2; u8 u2, v2; u16 pad2; } Gt3_h6690;
#define gte_ldv3_h6690(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h6690() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_h6690() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h6690() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_h6690(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_h6690(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h6690(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h6690(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3c_h6690(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
extern CV_h6690 D_801CB104_h6690 asm("D_801CB104");
extern Gt3_h6690 *D_1F800014_h6690 asm("D_1F800014");
extern Gt3_h6690 *D_1F80000C_h6690 asm("D_1F80000C");
extern s32 D_800A1204_h6690 asm("D_800A1204");
extern u16 D_801CB102_h6690 asm("D_801CB102");
extern u16 D_801CB100_h6690 asm("D_801CB100");
extern s16 D_801CB10A_h6690 asm("D_801CB10A");
extern s16 D_801CB108_h6690 asm("D_801CB108");
extern u32 *D_801CB10C_h6690 asm("D_801CB10C");
void func_80011474_h6690(void *, s32) asm("func_80011474");
void AddPrim_h6690(void *, void *) asm("AddPrim");
/* Draw one gouraud textured triangle; normals give environment-map coordinates when requested. */
void func_801C6690(SV_h6690 *a, SV_h6690 *b, SV_h6690 *c, CV_h6690 *n0, CV_h6690 *n1, CV_h6690 *n2, u32 uv01, u16 uv2) {
    s32 sz[4];
    s32 flag;
    s32 otz;
    Gt3_h6690 *p;

    gte_ldv3_h6690(a, b, c);
    gte_rtpt_h6690();
    gte_stflg_h6690(&flag);
    gte_nclip_h6690();
    gte_stopz_h6690(&otz);
    if (otz <= 0 || flag < 0) {
        return;
    }
    if (D_1F800014_h6690 + 2 > D_1F80000C_h6690) {
        return;
    }
    p = D_1F800014_h6690;
    D_1F800014_h6690 = p + 1;
    gte_stopz_h6690(&otz);
    gte_stsxy3_h6690(&p->x0, &p->x1, &p->x2);
    if (D_801CB104_h6690.cd & 0x10) {
        gte_stsz3c_h6690(sz);
        otz = sz[0];
        if (otz < sz[1]) {
            otz = sz[1];
        }
        if (otz < sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h6690();
        gte_stotz_h6690(&otz);
    }
    otz >>= D_800A1204_h6690;
    p->c0 = D_801CB104_h6690;
    p->c1 = D_801CB104_h6690;
    p->c2 = D_801CB104_h6690;
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801CB104_h6690.cd & 2) {
        func_80011474_h6690(p, 1);
    } else {
        func_80011474_h6690(p, 0);
    }
    *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CB102_h6690 + (D_801CB10A_h6690 << 6)) << 16);
    *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CB100_h6690 + D_801CB108_h6690) << 16);
    *(u16 *)&p->u2 = uv2;
    if (D_801CB104_h6690.cd & 0x60) {
        p->u0 = ((s8)n0->r >> 1) + 0x40;
        p->v0 = ((s8)n0->g >> 1) - 0x40;
        p->u1 = ((s8)n1->r >> 1) + 0x40;
        p->v1 = ((s8)n1->g >> 1) - 0x40;
        p->u2 = ((s8)n2->r >> 1) + 0x40;
        p->v2 = ((s8)n2->g >> 1) - 0x40;
        if (!(D_801CB104_h6690.cd & 0x80)) {
            p->tpage = ((D_801CB104_h6690.cd & 0xC) << 3) | 0x95;
            p->clut = 0x3BC0;
        }
        if (D_801CB104_h6690.cd & 0x40) {
            func_80011474_h6690(p, 1);
            AddPrim_h6690(&D_801CB10C_h6690[otz], p);
            p = D_1F800014_h6690;
            D_1F800014_h6690 = p + 1;
            gte_stsxy3_h6690(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801CB104_h6690;
            p->c1 = D_801CB104_h6690;
            p->c2 = D_801CB104_h6690;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801CB104_h6690.cd & 2) {
                func_80011474_h6690(p, 1);
            } else {
                func_80011474_h6690(p, 0);
            }
            *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CB102_h6690 + (D_801CB10A_h6690 << 6)) << 16);
            *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CB100_h6690 + D_801CB108_h6690) << 16);
            *(u16 *)&p->u2 = uv2;
        }
    }
    AddPrim_h6690(&D_801CB10C_h6690[otz], p);
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h6B34;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h6B34;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h6B34;
extern u16 D_801CB10A_h6B34 asm("D_801CB10A");
extern u16 D_801CB108_h6B34 asm("D_801CB108");
void func_801C8058_h6B34(SVec_h6B1C_h6B34 *, SVec_h6B1C_h6B34 *, SVec_h6B1C_h6B34 *, SVec_h6B1C_h6B34 *, Col_h6B1C_h6B34 *, Col_h6B1C_h6B34 *, Col_h6B1C_h6B34 *, Col_h6B1C_h6B34 *, s32, s32) asm("func_801C8058");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6B34(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h6B34 *p) {
    SVec_h6B1C_h6B34 cache[32];
    SVec_h6B1C_h6B34 v0, v1, v2, v3;
    Col_h6B1C_h6B34 c0, c1, c2, c3;
    SVec_h6B1C_h6B34 *s;
    SVec_h6B1C_h6B34 *d0, *d1, *d2, *d3;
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
        D_801CB10A_h6B34 = f0;
        D_801CB108_h6B34 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h6B34 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B34 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h6B34 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B34 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h6B34 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B34 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h6B34 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B34 *)(verts + j3);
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
        d0 = (SVec_h6B1C_h6B34 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h6B34 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h6B34 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h6B34 *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h6B34 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h6B34 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h6B34 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h6B34 *)(cols + (j3 >> 1));
        func_801C8058_h6B34(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SVec_x4;
typedef struct { u8 r, g, b, cd; } Col_x4;
typedef struct {
    u8 addr[3];
    u8 len;
    Col_x4 c0;
    s32 xy0;
    u32 uvclut;
    Col_x4 c1;
    s32 xy1;
    u32 uvtpage;
    Col_x4 c2;
    s32 xy2;
    u16 uv2;
    u16 pad26;
    Col_x4 c3;
    s32 xy3;
    u16 uv3;
    u16 pad32;
} PolyGT4_x4;
extern PolyGT4_x4 *D_1F800014_x4 asm("D_1F800014");
extern u8 *D_1F80000C_x4 asm("D_1F80000C");
extern s32 D_800A1204_x4 asm("D_800A1204");
extern u16 D_801CB100_x4 asm("D_801CB100");
extern u16 D_801CB102_x4 asm("D_801CB102");
extern Col_x4 D_801CB104_x4 asm("D_801CB104");
extern s16 D_801CB108_x4 asm("D_801CB108");
extern s16 D_801CB10A_x4 asm("D_801CB10A");
extern u32 *D_801CB10C_x4 asm("D_801CB10C");
void func_80011474_x4(PolyGT4_x4 *, s32) asm("func_80011474");
void AddPrim_x4(void *, void *) asm("AddPrim");

#define gte_ldv0_x4(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldv3_x4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtps_x4() __asm__ volatile ("nop; nop; rtps")
#define gte_rtpt_x4() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_x4() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_x4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_x4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_x4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_x4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy_x4(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_x4(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_x4(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

/* Draws a textured, gouraud-shaded quad (two GT4 prims when the draw flags ask for an extra
   environment-mapped pass, with UVs taken from the vertex normals). */
void func_801C6F2C(SVec_x4 *v0, SVec_x4 *v1, SVec_x4 *v2, SVec_x4 *v3, s8 *n0, s8 *n1, s8 *n2,
                   s8 *n3, u32 uv01, u32 uv23) {
    s32 sxy[3];
    s32 sz[3];
    s32 flg;
    s32 otz;
    PolyGT4_x4 *prim;
    u32 tp;

    gte_ldv3_x4(v0, v1, v2);
    gte_rtpt_x4();
    gte_stflg_x4(&flg);
    gte_nclip_x4();
    gte_stopz_x4(&otz);
    gte_stsxy3c_x4(sxy);
    gte_ldv0_x4(v3);
    gte_rtps_x4();
    if (otz <= 0) {
        gte_nclip_x4();
        gte_stopz_x4(&otz);
        if (otz >= 0) {
            return;
        }
    }
    gte_stflg_x4(&flg);
    if (flg < 0) {
        return;
    }
    if ((u8 *)(D_1F800014_x4 + 2) > D_1F80000C_x4) {
        return;
    }
    prim = D_1F800014_x4;
    D_1F800014_x4 = prim + 1;
    *(s32 *)((u8 *)prim + 0x8) = sxy[0];
    *(s32 *)((u8 *)prim + 0x14) = sxy[1];
    *(s32 *)((u8 *)prim + 0x20) = sxy[2];
    gte_stsxy_x4(&prim->xy3);
    if (D_801CB104_x4.cd & 0x10) {
        gte_stsz3c_x4(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_x4();
        gte_stotz_x4(&otz);
    }
    otz >>= D_800A1204_x4;
    if (otz >> (14 - D_800A1204_x4)) {
        return;
    }
    prim->c0 = D_801CB104_x4;
    prim->c1 = D_801CB104_x4;
    prim->c2 = D_801CB104_x4;
    prim->c3 = D_801CB104_x4;
    prim->len = 0xC;
    prim->c0.cd = 0x3C;
    if (D_801CB104_x4.cd & 2) {
            func_80011474_x4(prim, 1);
        } else {
            func_80011474_x4(prim, 0);
        }
    *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CB102_x4 + (D_801CB10A_x4 << 6)) << 16);
    tp = (uv01 >> 16) | ((D_801CB100_x4 + D_801CB108_x4) << 16);
    *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
    *(u16 *)((u8 *)prim + 0x24) = uv23;
    *(u32 *)((u8 *)prim + 0x18) = tp;
    if (D_801CB104_x4.cd & 0x60) {
        ((u8 *)&prim->uvclut)[0] = (n0[0] >> 1) + 0x40;
        ((u8 *)&prim->uvclut)[1] = (n0[1] >> 1) - 0x40;
        ((u8 *)&prim->uvtpage)[0] = (n1[0] >> 1) + 0x40;
        ((u8 *)&prim->uvtpage)[1] = (n1[1] >> 1) - 0x40;
        ((u8 *)&prim->uv2)[0] = (n2[0] >> 1) + 0x40;
        ((u8 *)&prim->uv2)[1] = (n2[1] >> 1) - 0x40;
        ((u8 *)&prim->uv3)[0] = (n3[0] >> 1) + 0x40;
        ((u8 *)&prim->uv3)[1] = (n3[1] >> 1) - 0x40;
        if (!(D_801CB104_x4.cd & 0x80)) {
            ((u16 *)&prim->uvtpage)[1] = ((D_801CB104_x4.cd & 0xC) << 3) | 0x95;
            ((u16 *)&prim->uvclut)[1] = 0x3BC0;
        }
        if (D_801CB104_x4.cd & 0x40) {
            func_80011474_x4(prim, 1);
            AddPrim_x4(D_801CB10C_x4 + otz, prim);
            prim = D_1F800014_x4;
            D_1F800014_x4 = prim + 1;
            *(s32 *)((u8 *)prim + 0x8) = sxy[0];
            *(s32 *)((u8 *)prim + 0x14) = sxy[1];
            *(s32 *)((u8 *)prim + 0x20) = sxy[2];
            gte_stsxy_x4(&prim->xy3);
            prim->c0 = D_801CB104_x4;
            prim->c1 = D_801CB104_x4;
            prim->c2 = D_801CB104_x4;
            prim->c3 = D_801CB104_x4;
            prim->len = 0xC;
            prim->c0.cd = 0x3C;
            if (D_801CB104_x4.cd & 2) {
            func_80011474_x4(prim, 1);
        } else {
            func_80011474_x4(prim, 0);
        }
            *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CB102_x4 + (D_801CB10A_x4 << 6)) << 16);
            tp = (uv01 >> 16) | ((D_801CB100_x4 + D_801CB108_x4) << 16);
            *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
            *(u16 *)((u8 *)prim + 0x24) = uv23;
            *(u32 *)((u8 *)prim + 0x18) = tp;
        }
    }
    AddPrim_x4(D_801CB10C_x4 + otz, prim);
}

typedef struct { s16 vx, vy, vz, pad; } SVec_r4;
void LoadAverageShort12_r4(SVec_r4 *, SVec_r4 *, s32, s32, SVec_r4 *) asm("LoadAverageShort12");

/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 func_801C74C4(SVec_r4 *p0, SVec_r4 *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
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
        LoadAverageShort12_r4(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h76B4_h76CC;
typedef struct { u8 r, g, b, cd; } CV_h76B4_h76CC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h76B4_h76CC;
extern s32 D_801CB094_h76CC asm("D_801CB094");
extern s32 D_801CB098_h76CC[2] asm("D_801CB098");
extern s32 D_801CB0A0_h76CC asm("D_801CB0A0");
extern s32 D_801CB0A4_h76CC asm("D_801CB0A4");
extern SV_h76B4_h76CC D_801CB170_h76CC[4] asm("D_801CB170");
extern CV_h76B4_h76CC D_801CB190_h76CC[4] asm("D_801CB190");
extern u16 D_801CB1A0_h76CC[8] asm("D_801CB1A0");
extern SV_h76B4_h76CC *D_801CB1B0_h76CC[2][5] asm("D_801CB1B0");
extern CV_h76B4_h76CC *D_801CB1E0_h76CC[2][5] asm("D_801CB1E0");
extern u16 D_801CB210_h76CC[2][5] asm("D_801CB210");
extern u16 D_801CB224_h76CC asm("D_801CB224");
extern u16 D_801CB366_h76CC asm("D_801CB224+2");
extern Mx_h76B4_h76CC D_801CB120_h76CC[2] asm("D_801CB120");
extern s32 D_801CB160_h76CC[2] asm("D_801CB160");
s32 func_801C74C4_h76CC(SV_h76B4_h76CC *, SV_h76B4_h76CC *, CV_h76B4_h76CC *, CV_h76B4_h76CC *, u16, u16, s32, SV_h76B4_h76CC *, CV_h76B4_h76CC *, u16 *) asm("func_801C74C4");
void SetRotMatrix_h76B4_h76CC(Mx_h76B4_h76CC *) asm("SetRotMatrix");
void SetTransMatrix_h76B4_h76CC(Mx_h76B4_h76CC *) asm("SetTransMatrix");
void func_801C6690_h76CC(SV_h76B4_h76CC *, SV_h76B4_h76CC *, SV_h76B4_h76CC *, CV_h76B4_h76CC *, CV_h76B4_h76CC *, CV_h76B4_h76CC *, u32, u16) asm("func_801C6690");
void func_801C6F2C_h76CC(SV_h76B4_h76CC *, SV_h76B4_h76CC *, SV_h76B4_h76CC *, SV_h76B4_h76CC *, CV_h76B4_h76CC *, CV_h76B4_h76CC *, CV_h76B4_h76CC *, CV_h76B4_h76CC *, u32, u32) asm("func_801C6F2C");
#define CNT_h76B4_h76CC D_801CB098_h76CC[D_801CB0A0_h76CC]
#define EDGE_h76B4_h76CC(pa, pb, ca, cb, uva, uvb) \
    D_801CB224_h76CC = uva; \
    D_801CB1B0_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = pa; \
    D_801CB366_h76CC = uvb; \
    D_801CB1E0_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = ca; \
    D_801CB210_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = uva; \
    CNT_h76B4_h76CC++; \
    if (func_801C74C4_h76CC(pa, pb, ca, cb, D_801CB224_h76CC, D_801CB366_h76CC, y, &D_801CB170_h76CC[D_801CB0A4_h76CC], &D_801CB190_h76CC[D_801CB0A4_h76CC], &D_801CB1A0_h76CC[D_801CB0A4_h76CC])) { \
        D_801CB1B0_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = &D_801CB170_h76CC[D_801CB0A4_h76CC]; \
        D_801CB1E0_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = &D_801CB190_h76CC[D_801CB0A4_h76CC]; \
        D_801CB210_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = D_801CB1A0_h76CC[D_801CB0A4_h76CC]; \
        CNT_h76B4_h76CC++; \
        D_801CB0A0_h76CC = (D_801CB0A0_h76CC + 1) & 1; \
        D_801CB1B0_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = &D_801CB170_h76CC[D_801CB0A4_h76CC]; \
        D_801CB1E0_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = &D_801CB190_h76CC[D_801CB0A4_h76CC]; \
        D_801CB210_h76CC[D_801CB0A0_h76CC][CNT_h76B4_h76CC] = D_801CB1A0_h76CC[D_801CB0A4_h76CC]; \
        D_801CB0A4_h76CC++; \
        CNT_h76B4_h76CC++; \
    }
/* Draw a triangle that may straddle the split height, each part with its own matrix. */
s32 func_801C76CC(SV_h76B4_h76CC *v0, SV_h76B4_h76CC *v1, SV_h76B4_h76CC *v2, CV_h76B4_h76CC *c0, CV_h76B4_h76CC *c1, CV_h76B4_h76CC *c2, u32 uv01, u16 uv2) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB0A0_h76CC = 0;
    D_801CB098_h76CC[1] = 0;
    y = D_801CB094_h76CC;
    D_801CB098_h76CC[0] = 0;
    D_801CB0A4_h76CC = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        SetRotMatrix_h76B4_h76CC(&D_801CB120_h76CC[0]);
        SetTransMatrix_h76B4_h76CC(&D_801CB120_h76CC[0]);
        if (D_801CB160_h76CC[0] == 0) {
            func_801C6690_h76CC(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        SetRotMatrix_h76B4_h76CC(&D_801CB120_h76CC[1]);
        SetTransMatrix_h76B4_h76CC(&D_801CB120_h76CC[1]);
        if (D_801CB160_h76CC[1] == 0) {
            func_801C6690_h76CC(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 2;
    }
    EDGE_h76B4_h76CC(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h76B4_h76CC(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h76B4_h76CC(v2, v0, c2, c0, uv2, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CB1B0_h76CC[i][0]->vy >= y - 2 && D_801CB1B0_h76CC[i][1]->vy >= y - 2 && D_801CB1B0_h76CC[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CB160_h76CC[side] == 0) {
            SetRotMatrix_h76B4_h76CC(&D_801CB120_h76CC[side]);
            SetTransMatrix_h76B4_h76CC(&D_801CB120_h76CC[side]);
            if (D_801CB098_h76CC[i] == 3) {
                uv0 = D_801CB210_h76CC[i][0] | (D_801CB210_h76CC[i][1] << 16);
                uvs = D_801CB210_h76CC[i][2];
                func_801C6690_h76CC(D_801CB1B0_h76CC[i][0], D_801CB1B0_h76CC[i][1], D_801CB1B0_h76CC[i][2], D_801CB1E0_h76CC[i][0], D_801CB1E0_h76CC[i][1], D_801CB1E0_h76CC[i][2], uv0, uvs);
            } else {
                uv0 = D_801CB210_h76CC[i][0] | (D_801CB210_h76CC[i][1] << 16);
                uv1 = D_801CB210_h76CC[i][3] | (D_801CB210_h76CC[i][2] << 16);
                func_801C6F2C_h76CC(D_801CB1B0_h76CC[i][0], D_801CB1B0_h76CC[i][1], D_801CB1B0_h76CC[i][3], D_801CB1B0_h76CC[i][2], D_801CB1E0_h76CC[i][0], D_801CB1E0_h76CC[i][1], D_801CB1E0_h76CC[i][3], D_801CB1E0_h76CC[i][2], uv0, uv1);
            }
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h8058;
typedef struct { u8 r, g, b, cd; } CV_h8058;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h8058;
extern s32 D_801CB094_h8058 asm("D_801CB094");
extern s32 D_801CB098_h8058[2] asm("D_801CB098");
extern s32 D_801CB0A0_h8058 asm("D_801CB0A0");
extern s32 D_801CB0A4_h8058 asm("D_801CB0A4");
extern SV_h8058 D_801CB170_h8058[4] asm("D_801CB170");
extern CV_h8058 D_801CB190_h8058[4] asm("D_801CB190");
extern u16 D_801CB1A0_h8058[8] asm("D_801CB1A0");
extern SV_h8058 *D_801CB1B0_h8058[2][5] asm("D_801CB1B0");
extern CV_h8058 *D_801CB1E0_h8058[2][5] asm("D_801CB1E0");
extern u16 D_801CB210_h8058[2][5] asm("D_801CB210");
extern u16 D_801CB224_h8058 asm("D_801CB224");
extern u16 D_801CB366_h8058 asm("D_801CB224+2");
extern Mx_h8058 D_801CB120_h8058[2] asm("D_801CB120");
extern s32 D_801CB160_h8058[2] asm("D_801CB160");
s32 func_801C74C4_h8058(SV_h8058 *, SV_h8058 *, CV_h8058 *, CV_h8058 *, u16, u16, s32, SV_h8058 *, CV_h8058 *, u16 *) asm("func_801C74C4");
void SetRotMatrix_h8058(Mx_h8058 *) asm("SetRotMatrix");
void SetTransMatrix_h8058(Mx_h8058 *) asm("SetTransMatrix");
void func_801C6690_h8058(SV_h8058 *, SV_h8058 *, SV_h8058 *, CV_h8058 *, CV_h8058 *, CV_h8058 *, u32, u16) asm("func_801C6690");
void func_801C6F2C_h8058(SV_h8058 *, SV_h8058 *, SV_h8058 *, SV_h8058 *, CV_h8058 *, CV_h8058 *, CV_h8058 *, CV_h8058 *, u32, u32) asm("func_801C6F2C");
#define CNT_h8058 D_801CB098_h8058[D_801CB0A0_h8058]
#define EDGE_h8058(pa, pb, ca, cb, uva, uvb) \
    D_801CB224_h8058 = uva; \
    D_801CB1B0_h8058[D_801CB0A0_h8058][CNT_h8058] = pa; \
    D_801CB366_h8058 = uvb; \
    D_801CB1E0_h8058[D_801CB0A0_h8058][CNT_h8058] = ca; \
    D_801CB210_h8058[D_801CB0A0_h8058][CNT_h8058] = uva; \
    CNT_h8058++; \
    if (func_801C74C4_h8058(pa, pb, ca, cb, D_801CB224_h8058, D_801CB366_h8058, y, &D_801CB170_h8058[D_801CB0A4_h8058], &D_801CB190_h8058[D_801CB0A4_h8058], &D_801CB1A0_h8058[D_801CB0A4_h8058])) { \
        D_801CB1B0_h8058[D_801CB0A0_h8058][CNT_h8058] = &D_801CB170_h8058[D_801CB0A4_h8058]; \
        D_801CB1E0_h8058[D_801CB0A0_h8058][CNT_h8058] = &D_801CB190_h8058[D_801CB0A4_h8058]; \
        D_801CB210_h8058[D_801CB0A0_h8058][CNT_h8058] = D_801CB1A0_h8058[D_801CB0A4_h8058]; \
        CNT_h8058++; \
        D_801CB0A0_h8058 = (D_801CB0A0_h8058 + 1) & 1; \
        D_801CB1B0_h8058[D_801CB0A0_h8058][CNT_h8058] = &D_801CB170_h8058[D_801CB0A4_h8058]; \
        D_801CB1E0_h8058[D_801CB0A0_h8058][CNT_h8058] = &D_801CB190_h8058[D_801CB0A4_h8058]; \
        D_801CB210_h8058[D_801CB0A0_h8058][CNT_h8058] = D_801CB1A0_h8058[D_801CB0A4_h8058]; \
        D_801CB0A4_h8058++; \
        CNT_h8058++; \
    }
/* Draw a quad that may straddle the split height, each part with its own matrix. */
s32 func_801C8058(SV_h8058 *v0, SV_h8058 *v1, SV_h8058 *v2, SV_h8058 *v3, CV_h8058 *c0, CV_h8058 *c1, CV_h8058 *c2, CV_h8058 *c3, u32 uv01, u32 uv23) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB0A0_h8058 = 0;
    D_801CB098_h8058[1] = 0;
    y = D_801CB094_h8058;
    D_801CB098_h8058[0] = 0;
    D_801CB0A4_h8058 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        SetRotMatrix_h8058(&D_801CB120_h8058[0]);
        SetTransMatrix_h8058(&D_801CB120_h8058[0]);
        if (D_801CB160_h8058[0] == 0) {
            func_801C6F2C_h8058(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        SetRotMatrix_h8058(&D_801CB120_h8058[1]);
        SetTransMatrix_h8058(&D_801CB120_h8058[1]);
        if (D_801CB160_h8058[1] == 0) {
            func_801C6F2C_h8058(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 2;
    }
    EDGE_h8058(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h8058(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h8058(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h8058(v2, v0, c2, c0, uv23, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CB1B0_h8058[i][0]->vy >= y - 2 && D_801CB1B0_h8058[i][1]->vy >= y - 2 && D_801CB1B0_h8058[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CB160_h8058[side] == 0) {
            SetRotMatrix_h8058(&D_801CB120_h8058[side]);
            SetTransMatrix_h8058(&D_801CB120_h8058[side]);
            switch (D_801CB098_h8058[i]) {
            case 3:
                uv0 = D_801CB210_h8058[i][0] | (D_801CB210_h8058[i][1] << 16);
                uvs = D_801CB210_h8058[i][2];
                func_801C6690_h8058(D_801CB1B0_h8058[i][0], D_801CB1B0_h8058[i][1], D_801CB1B0_h8058[i][2], D_801CB1E0_h8058[i][0], D_801CB1E0_h8058[i][1], D_801CB1E0_h8058[i][2], uv0, uvs);
                break;
            case 4:
                uv0 = D_801CB210_h8058[i][0] | (D_801CB210_h8058[i][1] << 16);
                uv1 = D_801CB210_h8058[i][3] | (D_801CB210_h8058[i][2] << 16);
                func_801C6F2C_h8058(D_801CB1B0_h8058[i][0], D_801CB1B0_h8058[i][1], D_801CB1B0_h8058[i][3], D_801CB1B0_h8058[i][2], D_801CB1E0_h8058[i][0], D_801CB1E0_h8058[i][1], D_801CB1E0_h8058[i][3], D_801CB1E0_h8058[i][2], uv0, uv1);
                break;
            case 5:
                uv0 = D_801CB210_h8058[i][0] | (D_801CB210_h8058[i][1] << 16);
                uvs = D_801CB210_h8058[i][2];
                func_801C6690_h8058(D_801CB1B0_h8058[i][0], D_801CB1B0_h8058[i][1], D_801CB1B0_h8058[i][2], D_801CB1E0_h8058[i][0], D_801CB1E0_h8058[i][1], D_801CB1E0_h8058[i][2], uv0, uvs);
                uv0 = D_801CB210_h8058[i][0] | (D_801CB210_h8058[i][2] << 16);
                uv1 = D_801CB210_h8058[i][4] | (D_801CB210_h8058[i][3] << 16);
                func_801C6F2C_h8058(D_801CB1B0_h8058[i][0], D_801CB1B0_h8058[i][2], D_801CB1B0_h8058[i][4], D_801CB1B0_h8058[i][3], D_801CB1E0_h8058[i][0], D_801CB1E0_h8058[i][2], D_801CB1E0_h8058[i][4], D_801CB1E0_h8058[i][3], uv0, uv1);
                break;
            }
        }
    }
}

typedef struct { u8 r, g, b, cd; } Col_q4;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_q4 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_q4;
extern s32 D_800A123C_q4 asm("D_800A123C");
extern s32 D_800A1240_q4 asm("D_800A1240");
extern s32 D_801CB08C_q4 asm("D_801CB08C");
extern s32 D_801CB0A8_q4 asm("D_801CB0A8");
extern u16 D_801CB100_q4 asm("D_801CB100");
extern u16 D_801CB102_q4 asm("D_801CB102");
extern Col_q4 D_801CB104_q4 asm("D_801CB104");
void func_8009583C_q4(Obj_q4 *, s32, void *) asm("func_8009583C");
void func_801C8FC8_q4(s32, s32, s32, s32) asm("func_801C8FC8");
void func_801C9310_q4(s32, s32, s32, s32) asm("func_801C9310");

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C8D00(Obj_q4 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB0A8_q4 = arg1;
    D_801CB08C_q4 = 0;
    m0 = D_800A123C_q4;
    nparts = *obj->model[1];
    m1 = D_800A1240_q4;
    for (i = 0; i < nparts; i++) {
        D_801CB104_q4 = obj->cols[i];
        D_801CB104_q4.r = D_801CB104_q4.r * obj->r / 128;
        D_801CB104_q4.g = D_801CB104_q4.g * obj->g / 128;
        D_801CB104_q4.b = D_801CB104_q4.b * obj->b / 128;
        D_801CB102_q4 = obj->clut;
        D_801CB100_q4 = obj->tpage & 0xFF9F;
        cd = D_801CB104_q4.cd;
        D_801CB104_q4.cd = cd & 0xF2;
        D_801CB100_q4 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CB104_q4.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CB104_q4.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CB104_q4.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CB104_q4.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CB104_q4.cd |= 0x80;
        }
        func_8009583C_q4(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CB104_q4.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C8FC8_q4(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C9310_q4(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h8FC8;
typedef struct { u8 r, g, b, cd; } Col_h8FC8;
typedef struct { s32 col; u32 a; u32 b; } Prim_h8FC8;
extern u16 D_801CB10A_h8FC8 asm("D_801CB10A");
extern u16 D_801CB108_h8FC8 asm("D_801CB108");
void func_801C9708_h8FC8(SVec_h8FC8 *, SVec_h8FC8 *, SVec_h8FC8 *, Col_h8FC8 *, Col_h8FC8 *, Col_h8FC8 *, s32, u16) asm("func_801C9708");
extern s32 D_801CB090_h8FC8 asm("D_801CB090");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C8FC8(u8 *verts, u8 *cols, s16 count, Prim_h8FC8 *p) {
    SVec_h8FC8 cache[32];
    SVec_h8FC8 v0, v1, v2;
    Col_h8FC8 c0, c1, c2;
    SVec_h8FC8 *s;
    s32 pos;
    SVec_h8FC8 *d0, *d1, *d2;
    Col_h8FC8 *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB090_h8FC8 = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CB10A_h8FC8 = f0;
        D_801CB108_h8FC8 = f1;
        cur = tex;
        D_801CB090_h8FC8++;
        if (i0 < 0) {
            v0 = *(SVec_h8FC8 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h8FC8 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h8FC8 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h8FC8 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h8FC8 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h8FC8 *)(verts + i2);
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
        d0 = (SVec_h8FC8 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h8FC8 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h8FC8 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h8FC8 *)(cols + (w0 >> 1));
        c1 = *(Col_h8FC8 *)(cols + (w1 >> 1));
        c2 = *(Col_h8FC8 *)(cols + (w2 >> 1));
        func_801C9708_h8FC8(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h9310;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h9310;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h9310;
extern u16 D_801CB10A_h9310 asm("D_801CB10A");
extern u16 D_801CB108_h9310 asm("D_801CB108");
void func_801C9DE8_h9310(SVec_h6B1C_h9310 *, SVec_h6B1C_h9310 *, SVec_h6B1C_h9310 *, SVec_h6B1C_h9310 *, Col_h6B1C_h9310 *, Col_h6B1C_h9310 *, Col_h6B1C_h9310 *, Col_h6B1C_h9310 *, s32, s32) asm("func_801C9DE8");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C9310(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h9310 *p) {
    SVec_h6B1C_h9310 cache[32];
    SVec_h6B1C_h9310 v0, v1, v2, v3;
    Col_h6B1C_h9310 c0, c1, c2, c3;
    SVec_h6B1C_h9310 *s;
    SVec_h6B1C_h9310 *d0, *d1, *d2, *d3;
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
        D_801CB10A_h9310 = f0;
        D_801CB108_h9310 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h9310 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h9310 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h9310 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h9310 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h9310 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h9310 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h9310 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h9310 *)(verts + j3);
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
        d0 = (SVec_h6B1C_h9310 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h9310 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h9310 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h9310 *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h9310 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h9310 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h9310 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h9310 *)(cols + (j3 >> 1));
        func_801C9DE8_h9310(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h96F0_h9708;
typedef struct { u8 r, g, b, cd; } CV_h96F0_h9708;
extern s32 D_801CB094_h9708 asm("D_801CB094");
extern s32 D_801CB098_h9708[2] asm("D_801CB098");
extern s32 D_801CB0A0_h9708 asm("D_801CB0A0");
extern s32 D_801CB0A4_h9708 asm("D_801CB0A4");
extern SV_h96F0_h9708 D_801CB170_h9708[4] asm("D_801CB170");
extern CV_h96F0_h9708 D_801CB190_h9708[4] asm("D_801CB190");
extern u16 D_801CB1A0_h9708[8] asm("D_801CB1A0");
extern SV_h96F0_h9708 *D_801CB1B0_h9708[2][5] asm("D_801CB1B0");
extern CV_h96F0_h9708 *D_801CB1E0_h9708[2][5] asm("D_801CB1E0");
extern u16 D_801CB210_h9708[2][5] asm("D_801CB210");
extern u16 D_801CB224_h9708 asm("D_801CB224");
extern u16 D_801CB366_h9708 asm("D_801CB224+2");
s32 func_801C74C4_h9708(SV_h96F0_h9708 *, SV_h96F0_h9708 *, CV_h96F0_h9708 *, CV_h96F0_h9708 *, u16, u16, s32, SV_h96F0_h9708 *, CV_h96F0_h9708 *, u16 *) asm("func_801C74C4");
s32 func_801CAD30_h9708(void) asm("func_801CAD30");
#define CNT_h96F0_h9708 D_801CB098_h9708[D_801CB0A0_h9708]
#define EDGE_h96F0_h9708(pa, pb, ca, cb, uva, uvb) \
    D_801CB224_h9708 = uva; \
    D_801CB1B0_h9708[D_801CB0A0_h9708][CNT_h96F0_h9708] = pa; \
    D_801CB366_h9708 = uvb; \
    D_801CB210_h9708[D_801CB0A0_h9708][CNT_h96F0_h9708] = uva; \
    CNT_h96F0_h9708++; \
    if (func_801C74C4_h9708(pa, pb, ca, cb, D_801CB224_h9708, D_801CB366_h9708, y, &D_801CB170_h9708[D_801CB0A4_h9708], &D_801CB190_h9708[D_801CB0A4_h9708], &D_801CB1A0_h9708[D_801CB0A4_h9708])) { \
        D_801CB1B0_h9708[D_801CB0A0_h9708][CNT_h96F0_h9708] = &D_801CB170_h9708[D_801CB0A4_h9708]; \
        D_801CB1E0_h9708[D_801CB0A0_h9708][CNT_h96F0_h9708] = &D_801CB190_h9708[D_801CB0A4_h9708]; \
        D_801CB210_h9708[D_801CB0A0_h9708][CNT_h96F0_h9708] = D_801CB1A0_h9708[D_801CB0A4_h9708]; \
        CNT_h96F0_h9708++; \
        D_801CB0A0_h9708 = (D_801CB0A0_h9708 + 1) & 1; \
        D_801CB1B0_h9708[D_801CB0A0_h9708][CNT_h96F0_h9708] = &D_801CB170_h9708[D_801CB0A4_h9708]; \
        D_801CB1E0_h9708[D_801CB0A0_h9708][CNT_h96F0_h9708] = &D_801CB190_h9708[D_801CB0A4_h9708]; \
        D_801CB210_h9708[D_801CB0A0_h9708][CNT_h96F0_h9708] = D_801CB1A0_h9708[D_801CB0A4_h9708]; \
        D_801CB0A4_h9708++; \
        CNT_h96F0_h9708++; \
    }
/* Triangle version of func_801C9DD0: split at height D_801CB094 into the polygons above and below. */
s32 func_801C9708(SV_h96F0_h9708 *v0, SV_h96F0_h9708 *v1, SV_h96F0_h9708 *v2, CV_h96F0_h9708 *c0, CV_h96F0_h9708 *c1, CV_h96F0_h9708 *c2, u32 uv01, u16 uv2) {
    s32 y;

    D_801CB0A0_h9708 = 0;
    D_801CB098_h9708[1] = 0;
    y = D_801CB094_h9708;
    D_801CB098_h9708[0] = 0;
    D_801CB0A4_h9708 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        return 2;
    }
    EDGE_h96F0_h9708(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h96F0_h9708(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h96F0_h9708(v2, v0, c2, c0, uv2, uv01);
    return func_801CAD30_h9708();
}

typedef struct { s16 vx, vy, vz, pad; } SVec_y4;
typedef struct { u8 r, g, b, cd; } Col_y4;
extern s32 D_801CB094_y4 asm("D_801CB094");
extern s32 D_801CB098_y4[2] asm("D_801CB098");
extern s32 D_801CB0A0_y4 asm("D_801CB0A0");
extern s32 D_801CB0A4_y4 asm("D_801CB0A4");
extern SVec_y4 D_801CB170_y4[4] asm("D_801CB170");
extern Col_y4 D_801CB190_y4[4] asm("D_801CB190");
extern u16 D_801CB1A0_y4[8] asm("D_801CB1A0");
extern SVec_y4 *D_801CB1B0_y4[2][5] asm("D_801CB1B0");
extern Col_y4 *D_801CB1E0_y4[2][5] asm("D_801CB1E0");
extern u16 D_801CB210_y4[2][5] asm("D_801CB210");
typedef struct { u16 a, b; } UVp_y4;
extern u16 D_801CB224_y4 asm("D_801CB224");
extern u16 D_801CB226_y4 asm("D_801CB224+2");
s32 func_801C74C4_y4(SVec_y4 *, SVec_y4 *, Col_y4 *, Col_y4 *, u16, u16, s32, SVec_y4 *, Col_y4 *,
                     u16 *) asm("func_801C74C4");
s32 func_801CAD30_y4(void) asm("func_801CAD30");

#define CNT_y4 D_801CB098_y4[D_801CB0A0_y4]
#define EDGE_y4(pa, pb, ca, cb, uva, uvb)                                                        \
    D_801CB224_y4 = uva;                                                                    \
    D_801CB1B0_y4[D_801CB0A0_y4][CNT_y4] = pa;                                                 \
    D_801CB226_y4 = uvb;                                                                    \
    D_801CB210_y4[D_801CB0A0_y4][CNT_y4] = uva;                                                \
    CNT_y4++;                                                                                  \
    if (func_801C74C4_y4(pa, pb, ca, cb, D_801CB224_y4, D_801CB226_y4, y,                 \
                         &D_801CB170_y4[D_801CB0A4_y4], &D_801CB190_y4[D_801CB0A4_y4],         \
                         &D_801CB1A0_y4[D_801CB0A4_y4])) {                                     \
        D_801CB1B0_y4[D_801CB0A0_y4][CNT_y4] = &D_801CB170_y4[D_801CB0A4_y4];                  \
        D_801CB1E0_y4[D_801CB0A0_y4][CNT_y4] = &D_801CB190_y4[D_801CB0A4_y4];                  \
        D_801CB210_y4[D_801CB0A0_y4][CNT_y4] = D_801CB1A0_y4[D_801CB0A4_y4];                   \
        CNT_y4++;                                                                              \
        D_801CB0A0_y4 = (D_801CB0A0_y4 + 1) & 1;                                               \
        D_801CB1B0_y4[D_801CB0A0_y4][CNT_y4] = &D_801CB170_y4[D_801CB0A4_y4];                  \
        D_801CB1E0_y4[D_801CB0A0_y4][CNT_y4] = &D_801CB190_y4[D_801CB0A4_y4];                  \
        D_801CB210_y4[D_801CB0A0_y4][CNT_y4] = D_801CB1A0_y4[D_801CB0A4_y4];                   \
        D_801CB0A4_y4++;                                                                       \
        CNT_y4++;                                                                              \
    }

/* Splits quad v0 v1 v3 v2 at height D_801CB094 into the polygons above and below it (two vertex
   lists, switching list at each crossing). Returns 1 if the quad is wholly at or above the line,
   2 if wholly below. */
s32 func_801C9DE8(SVec_y4 *v0, SVec_y4 *v1, SVec_y4 *v2, SVec_y4 *v3, Col_y4 *c0, Col_y4 *c1,
                  Col_y4 *c2, Col_y4 *c3, u32 uv01, u32 uv23) {
    s32 y;

    D_801CB0A0_y4 = 0;
    D_801CB098_y4[1] = 0;
    y = D_801CB094_y4;
    D_801CB098_y4[0] = 0;
    D_801CB0A4_y4 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        return 2;
    }
    EDGE_y4(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_y4(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_y4(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_y4(v2, v0, c2, c0, uv23, uv01);
    return func_801CAD30_y4();
}

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b705(s32) asm("func_80025114");
s32 rsin_d6_b705(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801CA6D0(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b705(angle) - d.vz * rsin_d6_b705(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b705(angle) + d.vz * rcos_d6_b705(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b705(angle) + d.vx * rcos_d6_b705(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b705(angle) - d.vx * rsin_d6_b705(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b705(angle) - d.vy * rsin_d6_b705(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b705(angle) + d.vy * rcos_d6_b705(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_s4;
typedef struct {
    SVec_s4 p0;
    SVec_s4 p1;
    s32 vel[3];
    u8 pad1c[4];
    u16 uv0;
    u16 uv1;
    u16 tpage;
    u16 clut;
    s32 t;
    s32 tmax;
} Spark_s4;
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
} PolyFT3_s4;
extern s32 D_801CB0A8_s4 asm("D_801CB0A8");
extern void *D_8007ED6C_s4 asm("D_8007ED6C");
extern u32 *D_8007EE0C_s4 asm("D_8007EE0C");
extern PolyFT3_s4 *D_1F800014_s4 asm("D_1F800014");
extern s32 D_800A1204_s4 asm("D_800A1204");
void func_80033F20_s4(Spark_s4 *) asm("func_80033F20");
void func_801CA6D0_s4(SVec_s4 *, SVec_s4 *, s32, s32) asm("func_801CA6D0");
void SetRotMatrix_s4(void *) asm("SetRotMatrix");
void SetTransMatrix_s4(void *) asm("SetTransMatrix");
void func_80011474_s4(PolyFT3_s4 *, s32) asm("func_80011474");
void AddPrim_s4(void *, void *) asm("AddPrim");

#define gte_ldv3_s4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_s4() __asm__ volatile ("nop; nop; rtpt")
#define gte_avsz3_s4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_s4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_ft3_s4(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

/* Spark update and draw: steps the timer (forwards or backwards; the spark ends at either end),
   bends a small triangle around the segment midpoint, moves it along its velocity and draws it
   as a textured triangle that darkens with time. */
void func_801CA96C(Spark_s4 *sp) {
    SVec_s4 v0;
    SVec_s4 v1;
    SVec_s4 v2;
    SVec_s4 mid;
    u8 unused[0x10];
    s32 otz;
    s32 ang;
    s32 col;
    PolyFT3_s4 *prim;

    if (D_801CB0A8_s4 != 0) {
        if (--sp->t < 0) {
            func_80033F20_s4(sp);
        }
    } else if (++sp->t >= sp->tmax) {
        func_80033F20_s4(sp);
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
    func_801CA6D0_s4(&v0, &mid, ang, 2);
    func_801CA6D0_s4(&v1, &mid, ang, 2);
    func_801CA6D0_s4(&v2, &mid, ang, 2);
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
    SetRotMatrix_s4(D_8007ED6C_s4);
    SetTransMatrix_s4(D_8007ED6C_s4);
    prim = D_1F800014_s4;
    D_1F800014_s4 = prim + 1;
    gte_ldv3_s4(&v0, &v1, &v2);
    gte_rtpt_s4();
    gte_stsxy3_ft3_s4(prim);
    gte_avsz3_s4();
    gte_stotz_s4(&otz);
    *(u16 *)((u8 *)prim + 0x16) = sp->tpage;
    *(u16 *)((u8 *)prim + 0xE) = sp->clut;
    *(u16 *)((u8 *)prim + 0xC) = sp->uv0;
    *(u16 *)((u8 *)prim + 0x14) = sp->uv1;
    *(u16 *)((u8 *)prim + 0x1C) = sp->uv1;
    otz >>= D_800A1204_s4;
    *(u8 *)((u8 *)prim + 0x3) = 7;
    *(u8 *)((u8 *)prim + 0x4) = col;
    *(u8 *)((u8 *)prim + 0x5) = col;
    *(u8 *)((u8 *)prim + 0x6) = col;
    *(u8 *)((u8 *)prim + 0x7) = 0x24;
    func_80011474_s4(prim, 1);
    AddPrim_s4(D_8007EE0C_s4 + otz, prim);
}

typedef struct { s16 vx, vy, vz, pad; } SVec_hAD30;
typedef struct { s16 a, b; } Pair_hAD30;
typedef struct {
    SVec_hAD30 pos;
    SVec_hAD30 pos2;
    s32 dx, dy, dz;
    s32 pad1C;
    Pair_hAD30 uv;
    u16 attr;
    u16 clut;
    s32 timer;
    s32 delay;
} Spark_hAD30;
s32 rand_hAD30(void) asm("rand");
Spark_hAD30 *func_80033D80_hAD30(s32, void (*)()) asm("func_80033D80");
void func_801CA96C_hAD30() asm("func_801CA96C");
extern s32 D_801CB0A4_hAD30 asm("D_801CB0A4");
extern s32 D_801CB0A8_hAD30 asm("D_801CB0A8");
extern u16 D_801CB100_hAD30 asm("D_801CB100");
extern u16 D_801CB102_hAD30 asm("D_801CB102");
extern SVec_hAD30 D_801CB170_hAD30[2] asm("D_801CB170");
extern Pair_hAD30 D_801CB1A0_hAD30 asm("D_801CB1A0");
/* Spawn one spark task (once the effect is past stage 1) with a random X/Z drift. */
void func_801CAD30(void) {
    Spark_hAD30 *s;

    if (D_801CB0A4_hAD30 >= 2) {
        s = func_80033D80_hAD30(0x30, func_801CA96C_hAD30);
        if (s != NULL) {
            s->timer = 0;
            s->pos = D_801CB170_hAD30[0];
            s->pos2 = D_801CB170_hAD30[1];
            s->uv.a = D_801CB1A0_hAD30.a;
            s->uv.b = D_801CB1A0_hAD30.b;
            s->attr = (D_801CB100_hAD30 & 0xFF9F) | 0x20;
            s->clut = D_801CB102_hAD30;
            s->dx = (rand_hAD30() % 3 - 1) * 3;
            s->dy = -1;
            s->dz = (rand_hAD30() % 3 - 1) * 3;
            if (D_801CB0A8_hAD30 != 0) {
                s->timer = 10;
                s->delay = 0;
            } else {
                s->timer = 0;
                s->delay = 10;
            }
        }
    }
}

/* twin of func_8003DD14 */
void f_3D504_t_0BA100(void) asm("func_800BA100");
void func_801CAE9C(void) {
    f_3D504_t_0BA100();
}

/* twin of func_8003DD14 */
void f_3D504_t_0BA14C(void) asm("func_800BA14C");
void func_801CAEBC(void) {
    f_3D504_t_0BA14C();
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_hAEDC;
typedef struct { Kz_hAEDC *m; s16 h4, h6, h8, hA, hC, hE; u8 p10[4]; u32 w14; u16 h18; u8 b1A, b1B; } Ac_hAEDC;
extern u8 D_801CB0AC_hAEDC[] asm("D_801CB0AC");
extern Ac_hAEDC *D_801CB230_hAEDC asm("D_801CB230");
extern Kz_hAEDC *D_801CB22C_hAEDC asm("D_801CB22C");
extern void func_80029C68_hAEDC(void *) asm("func_80029C68");
extern void func_8002E5B8_hAEDC() asm("func_8002E5B8");
extern void func_800B4058_hAEDC(s32) asm("func_800B4058");
extern void func_800B417C_hAEDC() asm("func_800B417C");
extern void func_8002B41C_hAEDC() asm("func_8002B41C");
extern s32 func_80041F0C_hAEDC(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_hAEDC(s32) asm("func_80041F6C");
extern void func_800961E4_hAEDC(s32, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_hAEDC(s32, s32, s32) asm("func_80096238");
extern void func_8009B0D8_hAEDC() asm("func_8009B0D8");
extern Ac_hAEDC *func_8003099C_hAEDC(s32) asm("func_8003099C");
extern void func_80096190_hAEDC(Kz_hAEDC *, s32) asm("func_80096190");
extern void func_800961A4_hAEDC(Kz_hAEDC *, s32) asm("func_800961A4");
void func_801CAEDC(void) {
    s32 e, k, i;

    func_80029C68_hAEDC(D_801CB0AC_hAEDC);
    func_8002E5B8_hAEDC();
    e = func_80041F0C_hAEDC(0x14, 0x30746361);
    if (e != 0) {
        k = func_80041F6C_hAEDC(e);
        func_800961E4_hAEDC(k, 1, 0, 0x1C0, 0x100);
        func_80096238_hAEDC(k, 0x100, 0xE2);
        func_8009B0D8_hAEDC(k, 0, 0);
    }
    if (func_80041F0C_hAEDC(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((D_801CB230_hAEDC = func_8003099C_hAEDC(i)) != 0) {
            D_801CB230_hAEDC->hC = 0x80;
            func_8009B0D8_hAEDC(D_801CB230_hAEDC->m, 0x80, D_801CB230_hAEDC->b1A);
            i++;
        }
        func_8002B41C_hAEDC();
    }
    D_801CB230_hAEDC = func_8003099C_hAEDC(-1);
    D_801CB22C_hAEDC = D_801CB230_hAEDC->m;
    func_80096190_hAEDC(D_801CB22C_hAEDC, 1);
    D_801CB230_hAEDC = func_8003099C_hAEDC(0);
    D_801CB22C_hAEDC = D_801CB230_hAEDC->m;
    func_800961A4_hAEDC(D_801CB22C_hAEDC, 1);
}

void func_801CB014(void) {
}

s32 func_80029C94_b223(s32 *) asm("func_80029C94");
extern s32 D_801CB0AC_b223 asm("D_801CB0AC");

void func_801CB01C(void) {
    func_80029C94_b223(&D_801CB0AC_b223);
}
