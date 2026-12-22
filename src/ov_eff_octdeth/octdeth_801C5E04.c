#include "common.h"

s32 func_8002CEB4_b0_b0(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0(void) asm("func_801CB108");
void func_801CAEC8_b0_b0(s32) asm("func_801CAEC8");
void func_801CB008_b0_b0(s32) asm("func_801CB008");
void func_801CB0C0_b0_b0(s32) asm("func_801CB0C0");
void func_801CB134_b0_b0(void) asm("func_801CB134");
void func_801CB4CC_b0_b0(void) asm("func_801CB4CC");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0();
        break;
    case 0x180:
        func_801CAEC8_b0_b0(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0(arg1);
        break;
    case 1:
        func_801CB134_b0_b0();
        break;
    case 2:
        func_801CB4CC_b0_b0();
        ret = func_8002CEB4_b0_b0(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801C5EB4 (0 immediates changed) */
typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1_1CB62C_b701[] asm("D_801CB62C");
/* Store a 32-byte record in slot N. */
void func_801C5EF8(s32 n, Slot_g *src) {
    D_801CB260_b1_1CB62C_b701[n] = *src;
}

extern s32 D_801CB66C_b7 asm("D_801CB66C");
void func_801C5F4C(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB580_b185 asm("D_801CB580");

void func_801C5F64(s32 arg0) {
    D_801CB580_b185 = arg0;
}

/* near-twin of func_801C5F88 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_f;
typedef struct { s32 vx, vy, vz, pad; } Vec_f;
extern SVec_f D_801CB8D4_f_1CB520_b704 asm("D_801CB520");
extern Vec_f D_801CB8DC_f_1CB528_b704 asm("D_801CB528");
extern SVec_f D_801CBA94_f_1CB674_b704 asm("D_801CB674");
extern s32 D_800A123C_f_b704 asm("D_800A123C");
extern s32 D_800A1240_f_b704 asm("D_800A1240");
extern void *D_800A1274_f_b704 asm("D_800A1274");
void *memset_f_b704(void *, s32, s32) asm("memset");
void func_80094140_f_b704(u8 *) asm("func_80094140");
void func_80094318_f_b704(u8 *) asm("func_80094318");
void func_80097918_f_b704(u8 *, u8 *, u8 *) asm("func_80097918");
void func_800AB82C_f_b704(u8 *, s32) asm("func_800AB82C");
void func_80020E94_f_b704(u8 *, s32, s32) asm("func_80020E94");
void SetRotMatrix_f_b704(void *) asm("SetRotMatrix");
void SetTransMatrix_f_b704(void *) asm("SetTransMatrix");
void func_801C60CC_f_1C60B4_b704(u8 *, s32) asm("func_801C60B4");
/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void func_801C5F70(u8 *obj, s32 arg1) {
    SVec_f a;
    SVec_f b;
    Vec_f c;
    Vec_f d;

    a = D_801CB8D4_f_1CB520_b704;
    memset_f_b704(&b, 0, sizeof(b));
    c = D_801CB8DC_f_1CB528_b704;
    memset_f_b704(&d, 0, sizeof(d));
    func_80094140_f_b704(obj);
    func_80094318_f_b704(obj);
    func_80097918_f_b704(obj, obj + 0x1E4, obj + 0x1EC);
    func_800AB82C_f_b704(obj, arg1);
    func_80020E94_f_b704(obj, D_800A123C_f_b704, D_800A1240_f_b704);
    SetRotMatrix_f_b704(D_800A1274_f_b704);
    SetTransMatrix_f_b704(D_800A1274_f_b704);
    func_801C60CC_f_1C60B4_b704(obj, arg1);
    D_801CBA94_f_1CB674_b704.vx = *(s32 *)(obj + 0x84) >> 12;
    D_801CBA94_f_1CB674_b704.vy = *(s32 *)(obj + 0x88) >> 12;
    D_801CBA94_f_1CB674_b704.vz = *(s32 *)(obj + 0x8C) >> 12;
}

typedef struct { u8 r, g, b, cd; } Col_h60B4;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h60B4 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h60B4;
extern s32 D_800A123C_h60B4 asm("D_800A123C");
extern s32 D_800A1240_h60B4 asm("D_800A1240");
extern s32 D_801CB578_h60B4 asm("D_801CB578");
extern s32 D_801CB618_h60B4 asm("D_801CB618");
extern u16 D_801CB60C_h60B4 asm("D_801CB60C");
extern u16 D_801CB60E_h60B4 asm("D_801CB60E");
extern Col_h60B4 D_801CB610_h60B4 asm("D_801CB610");
void func_8009583C_h60B4(Obj_h60B4 *, s32, void *) asm("func_8009583C");
void func_801C6374_h60B4(s32, s32, s32, s32) asm("func_801C6374");
void func_801C6B60_h60B4(s32, s32, s32, s32) asm("func_801C6B60");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C60B4(Obj_h60B4 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB618_h60B4 = arg1;
    D_801CB578_h60B4 = 0;
    m0 = D_800A123C_h60B4;
    nparts = *obj->model[1];
    m1 = D_800A1240_h60B4;
    for (i = 0; i < nparts; i++) {
        D_801CB610_h60B4 = obj->cols[i];
        D_801CB610_h60B4.r = D_801CB610_h60B4.r * obj->r / 128;
        D_801CB610_h60B4.g = D_801CB610_h60B4.g * obj->g / 128;
        D_801CB610_h60B4.b = D_801CB610_h60B4.b * obj->b / 128;
        D_801CB60E_h60B4 = obj->clut;
        D_801CB60C_h60B4 = obj->tpage & 0xFF9F;
        cd = D_801CB610_h60B4.cd;
        D_801CB60C_h60B4 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CB610_h60B4.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CB610_h60B4.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CB610_h60B4.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CB610_h60B4.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CB610_h60B4.cd |= 0x80;
        }
        func_8009583C_h60B4(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CB610_h60B4.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6374_h60B4(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C6B60_h60B4(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6374;
typedef struct { u8 r, g, b, cd; } Col_h6374;
typedef struct { s32 col; u32 a; u32 b; } Prim_h6374;
extern u16 D_801CB616_h6374 asm("D_801CB616");
extern u16 D_801CB614_h6374 asm("D_801CB614");
void func_801C76F8_h6374(SVec_h6374 *, SVec_h6374 *, SVec_h6374 *, Col_h6374 *, Col_h6374 *, Col_h6374 *, s32, u16) asm("func_801C76F8");
extern s32 D_801CB57C_h6374 asm("D_801CB57C");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6374(u8 *verts, u8 *cols, s16 count, Prim_h6374 *p) {
    SVec_h6374 cache[32];
    SVec_h6374 v0, v1, v2;
    Col_h6374 c0, c1, c2;
    SVec_h6374 *s;
    s32 pos;
    SVec_h6374 *d0, *d1, *d2;
    Col_h6374 *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB57C_h6374 = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CB616_h6374 = f0;
        D_801CB614_h6374 = f1;
        cur = tex;
        D_801CB57C_h6374++;
        if (i0 < 0) {
            v0 = *(SVec_h6374 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h6374 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h6374 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6374 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h6374 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6374 *)(verts + i2);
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
        d0 = (SVec_h6374 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h6374 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6374 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h6374 *)(cols + (w0 >> 1));
        c1 = *(Col_h6374 *)(cols + (w1 >> 1));
        c2 = *(Col_h6374 *)(cols + (w2 >> 1));
        func_801C76F8_h6374(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h66BC;
typedef struct { u8 r, g, b, cd; } CV_h66BC;
typedef struct { u8 tag[3]; u8 len; CV_h66BC c0; s16 x0, y0; u8 u0, v0; u16 clut; CV_h66BC c1; s16 x1, y1; u8 u1, v1; u16 tpage; CV_h66BC c2; s16 x2, y2; u8 u2, v2; u16 pad2; } Gt3_h66BC;
#define gte_ldv3_h66BC(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h66BC() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_h66BC() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h66BC() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_h66BC(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_h66BC(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h66BC(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h66BC(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3c_h66BC(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
extern CV_h66BC D_801CB610_h66BC asm("D_801CB610");
extern Gt3_h66BC *D_1F800014_h66BC asm("D_1F800014");
extern Gt3_h66BC *D_1F80000C_h66BC asm("D_1F80000C");
extern s32 D_800A1204_h66BC asm("D_800A1204");
extern u16 D_801CB60E_h66BC asm("D_801CB60E");
extern u16 D_801CB60C_h66BC asm("D_801CB60C");
extern s16 D_801CB616_h66BC asm("D_801CB616");
extern s16 D_801CB614_h66BC asm("D_801CB614");
extern u32 *D_801CB618_h66BC asm("D_801CB618");
void func_80011474_h66BC(void *, s32) asm("func_80011474");
void AddPrim_h66BC(void *, void *) asm("AddPrim");
/* Draw one gouraud textured triangle; normals give environment-map coordinates when requested. */
void func_801C66BC(SV_h66BC *a, SV_h66BC *b, SV_h66BC *c, CV_h66BC *n0, CV_h66BC *n1, CV_h66BC *n2, u32 uv01, u16 uv2) {
    s32 sz[4];
    s32 flag;
    s32 otz;
    Gt3_h66BC *p;

    gte_ldv3_h66BC(a, b, c);
    gte_rtpt_h66BC();
    gte_stflg_h66BC(&flag);
    gte_nclip_h66BC();
    gte_stopz_h66BC(&otz);
    if (otz <= 0 || flag < 0) {
        return;
    }
    if (D_1F800014_h66BC + 2 > D_1F80000C_h66BC) {
        return;
    }
    p = D_1F800014_h66BC;
    D_1F800014_h66BC = p + 1;
    gte_stopz_h66BC(&otz);
    gte_stsxy3_h66BC(&p->x0, &p->x1, &p->x2);
    if (D_801CB610_h66BC.cd & 0x10) {
        gte_stsz3c_h66BC(sz);
        otz = sz[0];
        if (otz < sz[1]) {
            otz = sz[1];
        }
        if (otz < sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h66BC();
        gte_stotz_h66BC(&otz);
    }
    otz >>= D_800A1204_h66BC;
    p->c0 = D_801CB610_h66BC;
    p->c1 = D_801CB610_h66BC;
    p->c2 = D_801CB610_h66BC;
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801CB610_h66BC.cd & 2) {
        func_80011474_h66BC(p, 1);
    } else {
        func_80011474_h66BC(p, 0);
    }
    *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CB60E_h66BC + (D_801CB616_h66BC << 6)) << 16);
    *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CB60C_h66BC + D_801CB614_h66BC) << 16);
    *(u16 *)&p->u2 = uv2;
    if (D_801CB610_h66BC.cd & 0x60) {
        p->u0 = ((s8)n0->r >> 1) + 0x40;
        p->v0 = ((s8)n0->g >> 1) - 0x40;
        p->u1 = ((s8)n1->r >> 1) + 0x40;
        p->v1 = ((s8)n1->g >> 1) - 0x40;
        p->u2 = ((s8)n2->r >> 1) + 0x40;
        p->v2 = ((s8)n2->g >> 1) - 0x40;
        if (!(D_801CB610_h66BC.cd & 0x80)) {
            p->tpage = ((D_801CB610_h66BC.cd & 0xC) << 3) | 0x95;
            p->clut = 0x3BC0;
        }
        if (D_801CB610_h66BC.cd & 0x40) {
            func_80011474_h66BC(p, 1);
            AddPrim_h66BC(&D_801CB618_h66BC[otz], p);
            p = D_1F800014_h66BC;
            D_1F800014_h66BC = p + 1;
            gte_stsxy3_h66BC(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801CB610_h66BC;
            p->c1 = D_801CB610_h66BC;
            p->c2 = D_801CB610_h66BC;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801CB610_h66BC.cd & 2) {
                func_80011474_h66BC(p, 1);
            } else {
                func_80011474_h66BC(p, 0);
            }
            *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CB60E_h66BC + (D_801CB616_h66BC << 6)) << 16);
            *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CB60C_h66BC + D_801CB614_h66BC) << 16);
            *(u16 *)&p->u2 = uv2;
        }
    }
    AddPrim_h66BC(&D_801CB618_h66BC[otz], p);
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h6B60;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h6B60;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h6B60;
extern u16 D_801CB616_h6B60 asm("D_801CB616");
extern u16 D_801CB614_h6B60 asm("D_801CB614");
void func_801C8084_h6B60(SVec_h6B1C_h6B60 *, SVec_h6B1C_h6B60 *, SVec_h6B1C_h6B60 *, SVec_h6B1C_h6B60 *, Col_h6B1C_h6B60 *, Col_h6B1C_h6B60 *, Col_h6B1C_h6B60 *, Col_h6B1C_h6B60 *, s32, s32) asm("func_801C8084");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6B60(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h6B60 *p) {
    SVec_h6B1C_h6B60 cache[32];
    SVec_h6B1C_h6B60 v0, v1, v2, v3;
    Col_h6B1C_h6B60 c0, c1, c2, c3;
    SVec_h6B1C_h6B60 *s;
    SVec_h6B1C_h6B60 *d0, *d1, *d2, *d3;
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
        D_801CB616_h6B60 = f0;
        D_801CB614_h6B60 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h6B60 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B60 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h6B60 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B60 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h6B60 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B60 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h6B60 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B60 *)(verts + j3);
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
        d0 = (SVec_h6B1C_h6B60 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h6B60 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h6B60 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h6B60 *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h6B60 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h6B60 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h6B60 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h6B60 *)(cols + (j3 >> 1));
        func_801C8084_h6B60(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h6F58;
typedef struct { u8 r, g, b, cd; } Col_h6F58;
typedef struct {
    u8 addr[3];
    u8 len;
    Col_h6F58 c0;
    s32 xy0;
    u32 uvclut;
    Col_h6F58 c1;
    s32 xy1;
    u32 uvtpage;
    Col_h6F58 c2;
    s32 xy2;
    u16 uv2;
    u16 pad26;
    Col_h6F58 c3;
    s32 xy3;
    u16 uv3;
    u16 pad32;
} PolyGT4_h6F58;
extern PolyGT4_h6F58 *D_1F800014_h6F58 asm("D_1F800014");
extern u8 *D_1F80000C_h6F58 asm("D_1F80000C");
extern s32 D_800A1204_h6F58 asm("D_800A1204");
extern u16 D_801CB60C_h6F58 asm("D_801CB60C");
extern u16 D_801CB60E_h6F58 asm("D_801CB60E");
extern Col_h6F58 D_801CB610_h6F58 asm("D_801CB610");
extern s16 D_801CB614_h6F58 asm("D_801CB614");
extern s16 D_801CB616_h6F58 asm("D_801CB616");
extern u32 *D_801CB618_h6F58 asm("D_801CB618");
void func_80011474_h6F58(PolyGT4_h6F58 *, s32) asm("func_80011474");
void AddPrim_h6F58(void *, void *) asm("AddPrim");
#define gte_ldv0_h6F58(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldv3_h6F58(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtps_h6F58() __asm__ volatile ("nop; nop; rtps")
#define gte_rtpt_h6F58() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_h6F58() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h6F58() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_h6F58(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_h6F58(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h6F58(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy_h6F58(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_h6F58(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h6F58(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
/* Draws a textured, gouraud-shaded quad (two GT4 prims when the draw flags ask for an extra
   environment-mapped pass, with UVs taken from the vertex normals). */
void func_801C6F58(SVec_h6F58 *v0, SVec_h6F58 *v1, SVec_h6F58 *v2, SVec_h6F58 *v3, s8 *n0, s8 *n1, s8 *n2,
                   s8 *n3, u32 uv01, u32 uv23) {
    s32 sxy[3];
    s32 sz[3];
    s32 flg;
    s32 otz;
    PolyGT4_h6F58 *prim;
    u32 tp;

    gte_ldv3_h6F58(v0, v1, v2);
    gte_rtpt_h6F58();
    gte_stflg_h6F58(&flg);
    gte_nclip_h6F58();
    gte_stopz_h6F58(&otz);
    gte_stsxy3c_h6F58(sxy);
    gte_ldv0_h6F58(v3);
    gte_rtps_h6F58();
    if (otz <= 0) {
        gte_nclip_h6F58();
        gte_stopz_h6F58(&otz);
        if (otz >= 0) {
            return;
        }
    }
    gte_stflg_h6F58(&flg);
    if (flg < 0) {
        return;
    }
    if ((u8 *)(D_1F800014_h6F58 + 2) > D_1F80000C_h6F58) {
        return;
    }
    prim = D_1F800014_h6F58;
    D_1F800014_h6F58 = prim + 1;
    *(s32 *)((u8 *)prim + 0x8) = sxy[0];
    *(s32 *)((u8 *)prim + 0x14) = sxy[1];
    *(s32 *)((u8 *)prim + 0x20) = sxy[2];
    gte_stsxy_h6F58(&prim->xy3);
    if (D_801CB610_h6F58.cd & 0x10) {
        gte_stsz3c_h6F58(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h6F58();
        gte_stotz_h6F58(&otz);
    }
    otz >>= D_800A1204_h6F58;
    if (otz >> (14 - D_800A1204_h6F58)) {
        return;
    }
    prim->c0 = D_801CB610_h6F58;
    prim->c1 = D_801CB610_h6F58;
    prim->c2 = D_801CB610_h6F58;
    prim->c3 = D_801CB610_h6F58;
    prim->len = 0xC;
    prim->c0.cd = 0x3C;
    if (D_801CB610_h6F58.cd & 2) {
            func_80011474_h6F58(prim, 1);
        } else {
            func_80011474_h6F58(prim, 0);
        }
    *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CB60E_h6F58 + (D_801CB616_h6F58 << 6)) << 16);
    tp = (uv01 >> 16) | ((D_801CB60C_h6F58 + D_801CB614_h6F58) << 16);
    *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
    *(u16 *)((u8 *)prim + 0x24) = uv23;
    *(u32 *)((u8 *)prim + 0x18) = tp;
    if (D_801CB610_h6F58.cd & 0x60) {
        ((u8 *)&prim->uvclut)[0] = (n0[0] >> 1) + 0x40;
        ((u8 *)&prim->uvclut)[1] = (n0[1] >> 1) - 0x40;
        ((u8 *)&prim->uvtpage)[0] = (n1[0] >> 1) + 0x40;
        ((u8 *)&prim->uvtpage)[1] = (n1[1] >> 1) - 0x40;
        ((u8 *)&prim->uv2)[0] = (n2[0] >> 1) + 0x40;
        ((u8 *)&prim->uv2)[1] = (n2[1] >> 1) - 0x40;
        ((u8 *)&prim->uv3)[0] = (n3[0] >> 1) + 0x40;
        ((u8 *)&prim->uv3)[1] = (n3[1] >> 1) - 0x40;
        if (!(D_801CB610_h6F58.cd & 0x80)) {
            ((u16 *)&prim->uvtpage)[1] = ((D_801CB610_h6F58.cd & 0xC) << 3) | 0x95;
            ((u16 *)&prim->uvclut)[1] = 0x3BC0;
        }
        if (D_801CB610_h6F58.cd & 0x40) {
            func_80011474_h6F58(prim, 1);
            AddPrim_h6F58(D_801CB618_h6F58 + otz, prim);
            prim = D_1F800014_h6F58;
            D_1F800014_h6F58 = prim + 1;
            *(s32 *)((u8 *)prim + 0x8) = sxy[0];
            *(s32 *)((u8 *)prim + 0x14) = sxy[1];
            *(s32 *)((u8 *)prim + 0x20) = sxy[2];
            gte_stsxy_h6F58(&prim->xy3);
            prim->c0 = D_801CB610_h6F58;
            prim->c1 = D_801CB610_h6F58;
            prim->c2 = D_801CB610_h6F58;
            prim->c3 = D_801CB610_h6F58;
            prim->len = 0xC;
            prim->c0.cd = 0x3C;
            if (D_801CB610_h6F58.cd & 2) {
            func_80011474_h6F58(prim, 1);
        } else {
            func_80011474_h6F58(prim, 0);
        }
            *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CB60E_h6F58 + (D_801CB616_h6F58 << 6)) << 16);
            tp = (uv01 >> 16) | ((D_801CB60C_h6F58 + D_801CB614_h6F58) << 16);
            *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
            *(u16 *)((u8 *)prim + 0x24) = uv23;
            *(u32 *)((u8 *)prim + 0x18) = tp;
        }
    }
    AddPrim_h6F58(D_801CB618_h6F58 + otz, prim);
}

/* near-twin of func_801C74C4 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_r4;
void LoadAverageShort12_r4_b724(SVec_r4 *, SVec_r4 *, s32, s32, SVec_r4 *) asm("LoadAverageShort12");
/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 func_801C74F0(SVec_r4 *p0, SVec_r4 *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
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
        LoadAverageShort12_r4_b724(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h76B4_h76F8;
typedef struct { u8 r, g, b, cd; } CV_h76B4_h76F8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h76B4_h76F8;
extern s32 D_801CB580_h76F8 asm("D_801CB580");
extern s32 D_801CB584_h76F8[2] asm("D_801CB584");
extern s32 D_801CB58C_h76F8 asm("D_801CB58C");
extern s32 D_801CB590_h76F8 asm("D_801CB590");
extern SV_h76B4_h76F8 D_801CB67C_h76F8[4] asm("D_801CB67C");
extern CV_h76B4_h76F8 D_801CB69C_h76F8[4] asm("D_801CB69C");
extern u16 D_801CB6AC_h76F8[8] asm("D_801CB6AC");
extern SV_h76B4_h76F8 *D_801CB6BC_h76F8[2][5] asm("D_801CB6BC");
extern CV_h76B4_h76F8 *D_801CB6EC_h76F8[2][5] asm("D_801CB6EC");
extern u16 D_801CB71C_h76F8[2][5] asm("D_801CB71C");
extern u16 D_801CB730_h76F8 asm("D_801CB730");
extern u16 D_801CB366_h76F8 asm("D_801CB730+2");
extern Mx_h76B4_h76F8 D_801CB62C_h76F8[2] asm("D_801CB62C");
extern s32 D_801CB66C_h76F8[2] asm("D_801CB66C");
s32 func_801C74F0_h76F8(SV_h76B4_h76F8 *, SV_h76B4_h76F8 *, CV_h76B4_h76F8 *, CV_h76B4_h76F8 *, u16, u16, s32, SV_h76B4_h76F8 *, CV_h76B4_h76F8 *, u16 *) asm("func_801C74F0");
void SetRotMatrix_h76B4_h76F8(Mx_h76B4_h76F8 *) asm("SetRotMatrix");
void SetTransMatrix_h76B4_h76F8(Mx_h76B4_h76F8 *) asm("SetTransMatrix");
void func_801C66BC_h76F8(SV_h76B4_h76F8 *, SV_h76B4_h76F8 *, SV_h76B4_h76F8 *, CV_h76B4_h76F8 *, CV_h76B4_h76F8 *, CV_h76B4_h76F8 *, u32, u16) asm("func_801C66BC");
void func_801C6F58_h76F8(SV_h76B4_h76F8 *, SV_h76B4_h76F8 *, SV_h76B4_h76F8 *, SV_h76B4_h76F8 *, CV_h76B4_h76F8 *, CV_h76B4_h76F8 *, CV_h76B4_h76F8 *, CV_h76B4_h76F8 *, u32, u32) asm("func_801C6F58");
#define CNT_h76B4_h76F8 D_801CB584_h76F8[D_801CB58C_h76F8]
#define EDGE_h76B4_h76F8(pa, pb, ca, cb, uva, uvb) \
    D_801CB730_h76F8 = uva; \
    D_801CB6BC_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = pa; \
    D_801CB366_h76F8 = uvb; \
    D_801CB6EC_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = ca; \
    D_801CB71C_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = uva; \
    CNT_h76B4_h76F8++; \
    if (func_801C74F0_h76F8(pa, pb, ca, cb, D_801CB730_h76F8, D_801CB366_h76F8, y, &D_801CB67C_h76F8[D_801CB590_h76F8], &D_801CB69C_h76F8[D_801CB590_h76F8], &D_801CB6AC_h76F8[D_801CB590_h76F8])) { \
        D_801CB6BC_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = &D_801CB67C_h76F8[D_801CB590_h76F8]; \
        D_801CB6EC_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = &D_801CB69C_h76F8[D_801CB590_h76F8]; \
        D_801CB71C_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = D_801CB6AC_h76F8[D_801CB590_h76F8]; \
        CNT_h76B4_h76F8++; \
        D_801CB58C_h76F8 = (D_801CB58C_h76F8 + 1) & 1; \
        D_801CB6BC_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = &D_801CB67C_h76F8[D_801CB590_h76F8]; \
        D_801CB6EC_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = &D_801CB69C_h76F8[D_801CB590_h76F8]; \
        D_801CB71C_h76F8[D_801CB58C_h76F8][CNT_h76B4_h76F8] = D_801CB6AC_h76F8[D_801CB590_h76F8]; \
        D_801CB590_h76F8++; \
        CNT_h76B4_h76F8++; \
    }
/* Draw a triangle that may straddle the split height, each part with its own matrix. */
s32 func_801C76F8(SV_h76B4_h76F8 *v0, SV_h76B4_h76F8 *v1, SV_h76B4_h76F8 *v2, CV_h76B4_h76F8 *c0, CV_h76B4_h76F8 *c1, CV_h76B4_h76F8 *c2, u32 uv01, u16 uv2) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB58C_h76F8 = 0;
    D_801CB584_h76F8[1] = 0;
    y = D_801CB580_h76F8;
    D_801CB584_h76F8[0] = 0;
    D_801CB590_h76F8 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        SetRotMatrix_h76B4_h76F8(&D_801CB62C_h76F8[0]);
        SetTransMatrix_h76B4_h76F8(&D_801CB62C_h76F8[0]);
        if (D_801CB66C_h76F8[0] == 0) {
            func_801C66BC_h76F8(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        SetRotMatrix_h76B4_h76F8(&D_801CB62C_h76F8[1]);
        SetTransMatrix_h76B4_h76F8(&D_801CB62C_h76F8[1]);
        if (D_801CB66C_h76F8[1] == 0) {
            func_801C66BC_h76F8(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 2;
    }
    EDGE_h76B4_h76F8(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h76B4_h76F8(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h76B4_h76F8(v2, v0, c2, c0, uv2, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CB6BC_h76F8[i][0]->vy >= y - 2 && D_801CB6BC_h76F8[i][1]->vy >= y - 2 && D_801CB6BC_h76F8[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CB66C_h76F8[side] == 0) {
            SetRotMatrix_h76B4_h76F8(&D_801CB62C_h76F8[side]);
            SetTransMatrix_h76B4_h76F8(&D_801CB62C_h76F8[side]);
            if (D_801CB584_h76F8[i] == 3) {
                uv0 = D_801CB71C_h76F8[i][0] | (D_801CB71C_h76F8[i][1] << 16);
                uvs = D_801CB71C_h76F8[i][2];
                func_801C66BC_h76F8(D_801CB6BC_h76F8[i][0], D_801CB6BC_h76F8[i][1], D_801CB6BC_h76F8[i][2], D_801CB6EC_h76F8[i][0], D_801CB6EC_h76F8[i][1], D_801CB6EC_h76F8[i][2], uv0, uvs);
            } else {
                uv0 = D_801CB71C_h76F8[i][0] | (D_801CB71C_h76F8[i][1] << 16);
                uv1 = D_801CB71C_h76F8[i][3] | (D_801CB71C_h76F8[i][2] << 16);
                func_801C6F58_h76F8(D_801CB6BC_h76F8[i][0], D_801CB6BC_h76F8[i][1], D_801CB6BC_h76F8[i][3], D_801CB6BC_h76F8[i][2], D_801CB6EC_h76F8[i][0], D_801CB6EC_h76F8[i][1], D_801CB6EC_h76F8[i][3], D_801CB6EC_h76F8[i][2], uv0, uv1);
            }
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h8084;
typedef struct { u8 r, g, b, cd; } CV_h8084;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h8084;
extern s32 D_801CB580_h8084 asm("D_801CB580");
extern s32 D_801CB584_h8084[2] asm("D_801CB584");
extern s32 D_801CB58C_h8084 asm("D_801CB58C");
extern s32 D_801CB590_h8084 asm("D_801CB590");
extern SV_h8084 D_801CB67C_h8084[4] asm("D_801CB67C");
extern CV_h8084 D_801CB69C_h8084[4] asm("D_801CB69C");
extern u16 D_801CB6AC_h8084[8] asm("D_801CB6AC");
extern SV_h8084 *D_801CB6BC_h8084[2][5] asm("D_801CB6BC");
extern CV_h8084 *D_801CB6EC_h8084[2][5] asm("D_801CB6EC");
extern u16 D_801CB71C_h8084[2][5] asm("D_801CB71C");
extern u16 D_801CB730_h8084 asm("D_801CB730");
extern u16 D_801CB366_h8084 asm("D_801CB730+2");
extern Mx_h8084 D_801CB62C_h8084[2] asm("D_801CB62C");
extern s32 D_801CB66C_h8084[2] asm("D_801CB66C");
s32 func_801C74F0_h8084(SV_h8084 *, SV_h8084 *, CV_h8084 *, CV_h8084 *, u16, u16, s32, SV_h8084 *, CV_h8084 *, u16 *) asm("func_801C74F0");
void SetRotMatrix_h8084(Mx_h8084 *) asm("SetRotMatrix");
void SetTransMatrix_h8084(Mx_h8084 *) asm("SetTransMatrix");
void func_801C66BC_h8084(SV_h8084 *, SV_h8084 *, SV_h8084 *, CV_h8084 *, CV_h8084 *, CV_h8084 *, u32, u16) asm("func_801C66BC");
void func_801C6F58_h8084(SV_h8084 *, SV_h8084 *, SV_h8084 *, SV_h8084 *, CV_h8084 *, CV_h8084 *, CV_h8084 *, CV_h8084 *, u32, u32) asm("func_801C6F58");
#define CNT_h8084 D_801CB584_h8084[D_801CB58C_h8084]
#define EDGE_h8084(pa, pb, ca, cb, uva, uvb) \
    D_801CB730_h8084 = uva; \
    D_801CB6BC_h8084[D_801CB58C_h8084][CNT_h8084] = pa; \
    D_801CB366_h8084 = uvb; \
    D_801CB6EC_h8084[D_801CB58C_h8084][CNT_h8084] = ca; \
    D_801CB71C_h8084[D_801CB58C_h8084][CNT_h8084] = uva; \
    CNT_h8084++; \
    if (func_801C74F0_h8084(pa, pb, ca, cb, D_801CB730_h8084, D_801CB366_h8084, y, &D_801CB67C_h8084[D_801CB590_h8084], &D_801CB69C_h8084[D_801CB590_h8084], &D_801CB6AC_h8084[D_801CB590_h8084])) { \
        D_801CB6BC_h8084[D_801CB58C_h8084][CNT_h8084] = &D_801CB67C_h8084[D_801CB590_h8084]; \
        D_801CB6EC_h8084[D_801CB58C_h8084][CNT_h8084] = &D_801CB69C_h8084[D_801CB590_h8084]; \
        D_801CB71C_h8084[D_801CB58C_h8084][CNT_h8084] = D_801CB6AC_h8084[D_801CB590_h8084]; \
        CNT_h8084++; \
        D_801CB58C_h8084 = (D_801CB58C_h8084 + 1) & 1; \
        D_801CB6BC_h8084[D_801CB58C_h8084][CNT_h8084] = &D_801CB67C_h8084[D_801CB590_h8084]; \
        D_801CB6EC_h8084[D_801CB58C_h8084][CNT_h8084] = &D_801CB69C_h8084[D_801CB590_h8084]; \
        D_801CB71C_h8084[D_801CB58C_h8084][CNT_h8084] = D_801CB6AC_h8084[D_801CB590_h8084]; \
        D_801CB590_h8084++; \
        CNT_h8084++; \
    }
/* Draw a quad that may straddle the split height, each part with its own matrix. */
s32 func_801C8084(SV_h8084 *v0, SV_h8084 *v1, SV_h8084 *v2, SV_h8084 *v3, CV_h8084 *c0, CV_h8084 *c1, CV_h8084 *c2, CV_h8084 *c3, u32 uv01, u32 uv23) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB58C_h8084 = 0;
    D_801CB584_h8084[1] = 0;
    y = D_801CB580_h8084;
    D_801CB584_h8084[0] = 0;
    D_801CB590_h8084 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        SetRotMatrix_h8084(&D_801CB62C_h8084[0]);
        SetTransMatrix_h8084(&D_801CB62C_h8084[0]);
        if (D_801CB66C_h8084[0] == 0) {
            func_801C6F58_h8084(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        SetRotMatrix_h8084(&D_801CB62C_h8084[1]);
        SetTransMatrix_h8084(&D_801CB62C_h8084[1]);
        if (D_801CB66C_h8084[1] == 0) {
            func_801C6F58_h8084(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 2;
    }
    EDGE_h8084(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h8084(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h8084(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h8084(v2, v0, c2, c0, uv23, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CB6BC_h8084[i][0]->vy >= y - 2 && D_801CB6BC_h8084[i][1]->vy >= y - 2 && D_801CB6BC_h8084[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CB66C_h8084[side] == 0) {
            SetRotMatrix_h8084(&D_801CB62C_h8084[side]);
            SetTransMatrix_h8084(&D_801CB62C_h8084[side]);
            switch (D_801CB584_h8084[i]) {
            case 3:
                uv0 = D_801CB71C_h8084[i][0] | (D_801CB71C_h8084[i][1] << 16);
                uvs = D_801CB71C_h8084[i][2];
                func_801C66BC_h8084(D_801CB6BC_h8084[i][0], D_801CB6BC_h8084[i][1], D_801CB6BC_h8084[i][2], D_801CB6EC_h8084[i][0], D_801CB6EC_h8084[i][1], D_801CB6EC_h8084[i][2], uv0, uvs);
                break;
            case 4:
                uv0 = D_801CB71C_h8084[i][0] | (D_801CB71C_h8084[i][1] << 16);
                uv1 = D_801CB71C_h8084[i][3] | (D_801CB71C_h8084[i][2] << 16);
                func_801C6F58_h8084(D_801CB6BC_h8084[i][0], D_801CB6BC_h8084[i][1], D_801CB6BC_h8084[i][3], D_801CB6BC_h8084[i][2], D_801CB6EC_h8084[i][0], D_801CB6EC_h8084[i][1], D_801CB6EC_h8084[i][3], D_801CB6EC_h8084[i][2], uv0, uv1);
                break;
            case 5:
                uv0 = D_801CB71C_h8084[i][0] | (D_801CB71C_h8084[i][1] << 16);
                uvs = D_801CB71C_h8084[i][2];
                func_801C66BC_h8084(D_801CB6BC_h8084[i][0], D_801CB6BC_h8084[i][1], D_801CB6BC_h8084[i][2], D_801CB6EC_h8084[i][0], D_801CB6EC_h8084[i][1], D_801CB6EC_h8084[i][2], uv0, uvs);
                uv0 = D_801CB71C_h8084[i][0] | (D_801CB71C_h8084[i][2] << 16);
                uv1 = D_801CB71C_h8084[i][4] | (D_801CB71C_h8084[i][3] << 16);
                func_801C6F58_h8084(D_801CB6BC_h8084[i][0], D_801CB6BC_h8084[i][2], D_801CB6BC_h8084[i][4], D_801CB6BC_h8084[i][3], D_801CB6EC_h8084[i][0], D_801CB6EC_h8084[i][2], D_801CB6EC_h8084[i][4], D_801CB6EC_h8084[i][3], uv0, uv1);
                break;
            }
        }
    }
}

typedef struct { u8 r, g, b, cd; } Col_h8D2C;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h8D2C cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h8D2C;
extern s32 D_800A123C_h8D2C asm("D_800A123C");
extern s32 D_800A1240_h8D2C asm("D_800A1240");
extern s32 D_801CB578_h8D2C asm("D_801CB578");
extern s32 D_801CB594_h8D2C asm("D_801CB594");
extern u16 D_801CB60C_h8D2C asm("D_801CB60C");
extern u16 D_801CB60E_h8D2C asm("D_801CB60E");
extern Col_h8D2C D_801CB610_h8D2C asm("D_801CB610");
void func_8009583C_h8D2C(Obj_h8D2C *, s32, void *) asm("func_8009583C");
void func_801C8FF4_h8D2C(s32, s32, s32, s32) asm("func_801C8FF4");
void func_801C933C_h8D2C(s32, s32, s32, s32) asm("func_801C933C");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C8D2C(Obj_h8D2C *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB594_h8D2C = arg1;
    D_801CB578_h8D2C = 0;
    m0 = D_800A123C_h8D2C;
    nparts = *obj->model[1];
    m1 = D_800A1240_h8D2C;
    for (i = 0; i < nparts; i++) {
        D_801CB610_h8D2C = obj->cols[i];
        D_801CB610_h8D2C.r = D_801CB610_h8D2C.r * obj->r / 128;
        D_801CB610_h8D2C.g = D_801CB610_h8D2C.g * obj->g / 128;
        D_801CB610_h8D2C.b = D_801CB610_h8D2C.b * obj->b / 128;
        D_801CB60E_h8D2C = obj->clut;
        D_801CB60C_h8D2C = obj->tpage & 0xFF9F;
        cd = D_801CB610_h8D2C.cd;
        D_801CB610_h8D2C.cd = cd & 0xF2;
        D_801CB60C_h8D2C |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CB610_h8D2C.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CB610_h8D2C.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CB610_h8D2C.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CB610_h8D2C.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CB610_h8D2C.cd |= 0x80;
        }
        func_8009583C_h8D2C(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CB610_h8D2C.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C8FF4_h8D2C(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C933C_h8D2C(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h8FF4;
typedef struct { u8 r, g, b, cd; } Col_h8FF4;
typedef struct { s32 col; u32 a; u32 b; } Prim_h8FF4;
extern u16 D_801CB616_h8FF4 asm("D_801CB616");
extern u16 D_801CB614_h8FF4 asm("D_801CB614");
void func_801C9734_h8FF4(SVec_h8FF4 *, SVec_h8FF4 *, SVec_h8FF4 *, Col_h8FF4 *, Col_h8FF4 *, Col_h8FF4 *, s32, u16) asm("func_801C9734");
extern s32 D_801CB57C_h8FF4 asm("D_801CB57C");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C8FF4(u8 *verts, u8 *cols, s16 count, Prim_h8FF4 *p) {
    SVec_h8FF4 cache[32];
    SVec_h8FF4 v0, v1, v2;
    Col_h8FF4 c0, c1, c2;
    SVec_h8FF4 *s;
    s32 pos;
    SVec_h8FF4 *d0, *d1, *d2;
    Col_h8FF4 *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB57C_h8FF4 = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CB616_h8FF4 = f0;
        D_801CB614_h8FF4 = f1;
        cur = tex;
        D_801CB57C_h8FF4++;
        if (i0 < 0) {
            v0 = *(SVec_h8FF4 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h8FF4 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h8FF4 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h8FF4 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h8FF4 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h8FF4 *)(verts + i2);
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
        d0 = (SVec_h8FF4 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h8FF4 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h8FF4 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h8FF4 *)(cols + (w0 >> 1));
        c1 = *(Col_h8FF4 *)(cols + (w1 >> 1));
        c2 = *(Col_h8FF4 *)(cols + (w2 >> 1));
        func_801C9734_h8FF4(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h933C;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h933C;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h933C;
extern u16 D_801CB616_h933C asm("D_801CB616");
extern u16 D_801CB614_h933C asm("D_801CB614");
void func_801C9E14_h933C(SVec_h6B1C_h933C *, SVec_h6B1C_h933C *, SVec_h6B1C_h933C *, SVec_h6B1C_h933C *, Col_h6B1C_h933C *, Col_h6B1C_h933C *, Col_h6B1C_h933C *, Col_h6B1C_h933C *, s32, s32) asm("func_801C9E14");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C933C(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h933C *p) {
    SVec_h6B1C_h933C cache[32];
    SVec_h6B1C_h933C v0, v1, v2, v3;
    Col_h6B1C_h933C c0, c1, c2, c3;
    SVec_h6B1C_h933C *s;
    SVec_h6B1C_h933C *d0, *d1, *d2, *d3;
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
        D_801CB616_h933C = f0;
        D_801CB614_h933C = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h933C *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h933C *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h933C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h933C *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h933C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h933C *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h933C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h933C *)(verts + j3);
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
        d0 = (SVec_h6B1C_h933C *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h933C *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h933C *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h933C *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h933C *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h933C *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h933C *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h933C *)(cols + (j3 >> 1));
        func_801C9E14_h933C(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h96F0_h9734;
typedef struct { u8 r, g, b, cd; } CV_h96F0_h9734;
extern s32 D_801CB580_h9734 asm("D_801CB580");
extern s32 D_801CB584_h9734[2] asm("D_801CB584");
extern s32 D_801CB58C_h9734 asm("D_801CB58C");
extern s32 D_801CB590_h9734 asm("D_801CB590");
extern SV_h96F0_h9734 D_801CB67C_h9734[4] asm("D_801CB67C");
extern CV_h96F0_h9734 D_801CB69C_h9734[4] asm("D_801CB69C");
extern u16 D_801CB6AC_h9734[8] asm("D_801CB6AC");
extern SV_h96F0_h9734 *D_801CB6BC_h9734[2][5] asm("D_801CB6BC");
extern CV_h96F0_h9734 *D_801CB6EC_h9734[2][5] asm("D_801CB6EC");
extern u16 D_801CB71C_h9734[2][5] asm("D_801CB71C");
extern u16 D_801CB730_h9734 asm("D_801CB730");
extern u16 D_801CB366_h9734 asm("D_801CB730+2");
s32 func_801C74F0_h9734(SV_h96F0_h9734 *, SV_h96F0_h9734 *, CV_h96F0_h9734 *, CV_h96F0_h9734 *, u16, u16, s32, SV_h96F0_h9734 *, CV_h96F0_h9734 *, u16 *) asm("func_801C74F0");
s32 func_801CAD5C_h9734(void) asm("func_801CAD5C");
#define CNT_h96F0_h9734 D_801CB584_h9734[D_801CB58C_h9734]
#define EDGE_h96F0_h9734(pa, pb, ca, cb, uva, uvb) \
    D_801CB730_h9734 = uva; \
    D_801CB6BC_h9734[D_801CB58C_h9734][CNT_h96F0_h9734] = pa; \
    D_801CB366_h9734 = uvb; \
    D_801CB71C_h9734[D_801CB58C_h9734][CNT_h96F0_h9734] = uva; \
    CNT_h96F0_h9734++; \
    if (func_801C74F0_h9734(pa, pb, ca, cb, D_801CB730_h9734, D_801CB366_h9734, y, &D_801CB67C_h9734[D_801CB590_h9734], &D_801CB69C_h9734[D_801CB590_h9734], &D_801CB6AC_h9734[D_801CB590_h9734])) { \
        D_801CB6BC_h9734[D_801CB58C_h9734][CNT_h96F0_h9734] = &D_801CB67C_h9734[D_801CB590_h9734]; \
        D_801CB6EC_h9734[D_801CB58C_h9734][CNT_h96F0_h9734] = &D_801CB69C_h9734[D_801CB590_h9734]; \
        D_801CB71C_h9734[D_801CB58C_h9734][CNT_h96F0_h9734] = D_801CB6AC_h9734[D_801CB590_h9734]; \
        CNT_h96F0_h9734++; \
        D_801CB58C_h9734 = (D_801CB58C_h9734 + 1) & 1; \
        D_801CB6BC_h9734[D_801CB58C_h9734][CNT_h96F0_h9734] = &D_801CB67C_h9734[D_801CB590_h9734]; \
        D_801CB6EC_h9734[D_801CB58C_h9734][CNT_h96F0_h9734] = &D_801CB69C_h9734[D_801CB590_h9734]; \
        D_801CB71C_h9734[D_801CB58C_h9734][CNT_h96F0_h9734] = D_801CB6AC_h9734[D_801CB590_h9734]; \
        D_801CB590_h9734++; \
        CNT_h96F0_h9734++; \
    }
/* Triangle version of func_801C9DD0: split at height D_801CB580 into the polygons above and below. */
s32 func_801C9734(SV_h96F0_h9734 *v0, SV_h96F0_h9734 *v1, SV_h96F0_h9734 *v2, CV_h96F0_h9734 *c0, CV_h96F0_h9734 *c1, CV_h96F0_h9734 *c2, u32 uv01, u16 uv2) {
    s32 y;

    D_801CB58C_h9734 = 0;
    D_801CB584_h9734[1] = 0;
    y = D_801CB580_h9734;
    D_801CB584_h9734[0] = 0;
    D_801CB590_h9734 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        return 2;
    }
    EDGE_h96F0_h9734(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h96F0_h9734(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h96F0_h9734(v2, v0, c2, c0, uv2, uv01);
    return func_801CAD5C_h9734();
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h9E14;
typedef struct { u8 r, g, b, cd; } Col_h9E14;
extern s32 D_801CB580_h9E14 asm("D_801CB580");
extern s32 D_801CB584_h9E14[2] asm("D_801CB584");
extern s32 D_801CB58C_h9E14 asm("D_801CB58C");
extern s32 D_801CB590_h9E14 asm("D_801CB590");
extern SVec_h9E14 D_801CB67C_h9E14[4] asm("D_801CB67C");
extern Col_h9E14 D_801CB69C_h9E14[4] asm("D_801CB69C");
extern u16 D_801CB6AC_h9E14[8] asm("D_801CB6AC");
extern SVec_h9E14 *D_801CB6BC_h9E14[2][5] asm("D_801CB6BC");
extern Col_h9E14 *D_801CB6EC_h9E14[2][5] asm("D_801CB6EC");
extern u16 D_801CB71C_h9E14[2][5] asm("D_801CB71C");
extern u16 D_801CB730_h9E14 asm("D_801CB730");
extern u16 D_801CB226_h9E14 asm("D_801CB730+2");
s32 func_801C74F0_h9E14(SVec_h9E14 *, SVec_h9E14 *, Col_h9E14 *, Col_h9E14 *, u16, u16, s32, SVec_h9E14 *, Col_h9E14 *,
                     u16 *) asm("func_801C74F0");
s32 func_801CAD5C_h9E14(void) asm("func_801CAD5C");
#define CNT_h9E14 D_801CB584_h9E14[D_801CB58C_h9E14]
#define EDGE_h9E14(pa, pb, ca, cb, uva, uvb)                                                        \
    D_801CB730_h9E14 = uva;                                                                    \
    D_801CB6BC_h9E14[D_801CB58C_h9E14][CNT_h9E14] = pa;                                                 \
    D_801CB226_h9E14 = uvb;                                                                    \
    D_801CB71C_h9E14[D_801CB58C_h9E14][CNT_h9E14] = uva;                                                \
    CNT_h9E14++;                                                                                  \
    if (func_801C74F0_h9E14(pa, pb, ca, cb, D_801CB730_h9E14, D_801CB226_h9E14, y,                 \
                         &D_801CB67C_h9E14[D_801CB590_h9E14], &D_801CB69C_h9E14[D_801CB590_h9E14],         \
                         &D_801CB6AC_h9E14[D_801CB590_h9E14])) {                                     \
        D_801CB6BC_h9E14[D_801CB58C_h9E14][CNT_h9E14] = &D_801CB67C_h9E14[D_801CB590_h9E14];                  \
        D_801CB6EC_h9E14[D_801CB58C_h9E14][CNT_h9E14] = &D_801CB69C_h9E14[D_801CB590_h9E14];                  \
        D_801CB71C_h9E14[D_801CB58C_h9E14][CNT_h9E14] = D_801CB6AC_h9E14[D_801CB590_h9E14];                   \
        CNT_h9E14++;                                                                              \
        D_801CB58C_h9E14 = (D_801CB58C_h9E14 + 1) & 1;                                               \
        D_801CB6BC_h9E14[D_801CB58C_h9E14][CNT_h9E14] = &D_801CB67C_h9E14[D_801CB590_h9E14];                  \
        D_801CB6EC_h9E14[D_801CB58C_h9E14][CNT_h9E14] = &D_801CB69C_h9E14[D_801CB590_h9E14];                  \
        D_801CB71C_h9E14[D_801CB58C_h9E14][CNT_h9E14] = D_801CB6AC_h9E14[D_801CB590_h9E14];                   \
        D_801CB590_h9E14++;                                                                       \
        CNT_h9E14++;                                                                              \
    }
/* Splits quad v0 v1 v3 v2 at height D_801CB580 into the polygons above and below it (two vertex
   lists, switching list at each crossing). Returns 1 if the quad is wholly at or above the line,
   2 if wholly below. */
s32 func_801C9E14(SVec_h9E14 *v0, SVec_h9E14 *v1, SVec_h9E14 *v2, SVec_h9E14 *v3, Col_h9E14 *c0, Col_h9E14 *c1,
                  Col_h9E14 *c2, Col_h9E14 *c3, u32 uv01, u32 uv23) {
    s32 y;

    D_801CB58C_h9E14 = 0;
    D_801CB584_h9E14[1] = 0;
    y = D_801CB580_h9E14;
    D_801CB584_h9E14[0] = 0;
    D_801CB590_h9E14 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        return 2;
    }
    EDGE_h9E14(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h9E14(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h9E14(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h9E14(v2, v0, c2, c0, uv23, uv01);
    return func_801CAD5C_h9E14();
}

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b706(s32) asm("func_80025114");
s32 rsin_d6_b706(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801CA6FC(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b706(angle) - d.vz * rsin_d6_b706(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b706(angle) + d.vz * rcos_d6_b706(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b706(angle) + d.vx * rcos_d6_b706(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b706(angle) - d.vx * rsin_d6_b706(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b706(angle) - d.vy * rsin_d6_b706(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b706(angle) + d.vy * rcos_d6_b706(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_hA998;
typedef struct {
    SVec_hA998 p0;
    SVec_hA998 p1;
    s32 vel[3];
    u8 pad1c[4];
    u16 uv0;
    u16 uv1;
    u16 tpage;
    u16 clut;
    s32 t;
    s32 tmax;
} Spark_hA998;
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
} PolyFT3_hA998;
extern s32 D_801CB594_hA998 asm("D_801CB594");
extern void *D_8007ED6C_hA998 asm("D_8007ED6C");
extern u32 *D_8007EE0C_hA998 asm("D_8007EE0C");
extern PolyFT3_hA998 *D_1F800014_hA998 asm("D_1F800014");
extern s32 D_800A1204_hA998 asm("D_800A1204");
void func_80033F20_hA998(Spark_hA998 *) asm("func_80033F20");
void func_801CA6FC_hA998(SVec_hA998 *, SVec_hA998 *, s32, s32) asm("func_801CA6FC");
void SetRotMatrix_hA998(void *) asm("SetRotMatrix");
void SetTransMatrix_hA998(void *) asm("SetTransMatrix");
void func_80011474_hA998(PolyFT3_hA998 *, s32) asm("func_80011474");
void AddPrim_hA998(void *, void *) asm("AddPrim");
#define gte_ldv3_hA998(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hA998() __asm__ volatile ("nop; nop; rtpt")
#define gte_avsz3_hA998() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hA998(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_ft3_hA998(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
/* Spark update and draw: steps the timer (forwards or backwards; the spark ends at either end),
   bends a small triangle around the segment midpoint, moves it along its velocity and draws it
   as a textured triangle that darkens with time. */
void func_801CA998(Spark_hA998 *sp) {
    SVec_hA998 v0;
    SVec_hA998 v1;
    SVec_hA998 v2;
    SVec_hA998 mid;
    u8 unused[0x10];
    s32 otz;
    s32 ang;
    s32 col;
    PolyFT3_hA998 *prim;

    if (D_801CB594_hA998 != 0) {
        if (--sp->t < 0) {
            func_80033F20_hA998(sp);
        }
    } else if (++sp->t >= sp->tmax) {
        func_80033F20_hA998(sp);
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
    func_801CA6FC_hA998(&v0, &mid, ang, 2);
    func_801CA6FC_hA998(&v1, &mid, ang, 2);
    func_801CA6FC_hA998(&v2, &mid, ang, 2);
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
    SetRotMatrix_hA998(D_8007ED6C_hA998);
    SetTransMatrix_hA998(D_8007ED6C_hA998);
    prim = D_1F800014_hA998;
    D_1F800014_hA998 = prim + 1;
    gte_ldv3_hA998(&v0, &v1, &v2);
    gte_rtpt_hA998();
    gte_stsxy3_ft3_hA998(prim);
    gte_avsz3_hA998();
    gte_stotz_hA998(&otz);
    *(u16 *)((u8 *)prim + 0x16) = sp->tpage;
    *(u16 *)((u8 *)prim + 0xE) = sp->clut;
    *(u16 *)((u8 *)prim + 0xC) = sp->uv0;
    *(u16 *)((u8 *)prim + 0x14) = sp->uv1;
    *(u16 *)((u8 *)prim + 0x1C) = sp->uv1;
    otz >>= D_800A1204_hA998;
    *(u8 *)((u8 *)prim + 0x3) = 7;
    *(u8 *)((u8 *)prim + 0x4) = col;
    *(u8 *)((u8 *)prim + 0x5) = col;
    *(u8 *)((u8 *)prim + 0x6) = col;
    *(u8 *)((u8 *)prim + 0x7) = 0x24;
    func_80011474_hA998(prim, 1);
    AddPrim_hA998(D_8007EE0C_hA998 + otz, prim);
}

typedef struct { s16 vx, vy, vz, pad; } SVec_o6;
typedef struct { s16 a, b; } Pair_o6;
typedef struct {
    SVec_o6 pos;
    SVec_o6 pos2;
    s32 dx, dy, dz;
    s32 pad1C;
    Pair_o6 uv;
    u16 attr;
    u16 clut;
    s32 timer;
    s32 delay;
} Spark_o6;
s32 rand(void);
Spark_o6 *func_80033D80_o6(s32, void (*)()) asm("func_80033D80");
void func_801CA998();
extern s32 D_801CB590;
extern s32 D_801CB594;
extern u16 D_801CB60C;
extern u16 D_801CB60E;
extern SVec_o6 D_801CB67C_o6[2] asm("D_801CB67C");
extern Pair_o6 D_801CB6AC_o6 asm("D_801CB6AC");

/* Spawn one spark task (once the effect is past stage 1) with a random X/Z drift. */
void func_801CAD5C(void) {
    Spark_o6 *s;

    if (D_801CB590 >= 2) {
        s = func_80033D80_o6(0x30, func_801CA998);
        if (s != NULL) {
            s->timer = 0;
            s->pos = D_801CB67C_o6[0];
            s->pos2 = D_801CB67C_o6[1];
            s->uv.a = D_801CB6AC_o6.a;
            s->uv.b = D_801CB6AC_o6.b;
            s->attr = (D_801CB60C & 0xFF9F) | 0x20;
            s->clut = D_801CB60E;
            s->dx = (rand() % 3 - 1) * 3;
            s->dy = -1;
            s->dz = (rand() % 3 - 1) * 3;
            if (D_801CB594 != 0) {
                s->timer = 10;
                s->delay = 0;
            } else {
                s->timer = 0;
                s->delay = 10;
            }
        }
    }
}

/* near-twin of func_801C5EF8 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_j3;
extern s32 D_801C7BF8_j3_1CB5FC_b726 asm("D_801CB5FC");
extern s32 D_801C7BFC_j3_1CB600_b726 asm("D_801CB600");
extern s32 D_801C7C00_j3_1CB604_b726 asm("D_801CB604");
extern u8 **D_801C7C14_j3_1CB738_b726 asm("D_801CB738");
extern s32 D_801C7E20_j3_1CB73C_b726[2] asm("D_801CB73C");
extern s32 D_801C7E28_j3_1CB744_b726[2] asm("D_801CB744");
extern s32 D_801C7E70_j3_1CB758_b726 asm("D_801CB758");
extern s32 D_801C7E74_j3_1CB75C_b726 asm("D_801CB75C");
u8 **func_8003099C_j3_b726(s32) asm("func_8003099C");
void func_8009635C_j3_b726(u8 *, s32, s32) asm("func_8009635C");
void func_800961A4_j3_b726(u8 *, s32) asm("func_800961A4");
s32 func_8003D8F4_j3_b726(s32, s32, s32) asm("func_8003D8F4");
void StoreImage_j3_b726(Rect_j3 *, s32) asm("StoreImage");
void DrawSync_j3_b726(s32) asm("DrawSync");
/* Effect setup: grabs the target actor, then saves its two palette rows from VRAM. */
void func_801CAEC8(u8 *arg0) {
    Rect_j3 rect;
    u8 **h;
    u8 *obj;
    u16 clut;
    s32 i;
    s32 t;

    t = *(s16 *)(arg0 + 4);
    D_801C7BF8_j3_1CB5FC_b726 = 0x180;
    D_801C7BFC_j3_1CB600_b726 = 0;
    D_801C7C00_j3_1CB604_b726 = t;
    h = func_8003099C_j3_b726(0);
    obj = *h;
    D_801C7C14_j3_1CB738_b726 = h;
    *(s16 *)(obj + 0x22) = 0;
    func_8009635C_j3_b726(obj, 0x80, 0x1E);
    func_800961A4_j3_b726(obj, 1);
    clut = *(u16 *)(obj + 0x76);
    rect.w = 0x100;
    D_801C7E70_j3_1CB758_b726 = (clut & 0x3F) << 4;
    D_801C7E74_j3_1CB75C_b726 = clut >> 6;
    rect.x = D_801C7E70_j3_1CB758_b726;
    rect.y = D_801C7E74_j3_1CB75C_b726;
    rect.h = 1;
    for (i = 0; i < 2; i++) {
        D_801C7E20_j3_1CB73C_b726[i] = func_8003D8F4_j3_b726(0x200, 0, 6);
        D_801C7E28_j3_1CB744_b726[i] = func_8003D8F4_j3_b726(0x200, 0, 6);
        StoreImage_j3_b726(&rect, D_801C7E20_j3_1CB73C_b726[i]);
        DrawSync_j3_b726(0);
        rect.y++;
    }
}

/* near-twin of func_801C6038 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_k3;
extern s32 D_801C7E20_k3_1CB73C_b727[2] asm("D_801CB73C");
extern s32 D_801C7E28_k3_1CB744_b727[2] asm("D_801CB744");
extern u16 D_801C7E70_k3_1CB758_b727 asm("D_801CB758");
extern u16 D_801C7E74_k3_1CB75C_b727 asm("D_801CB75C");
void LoadImage_k3_b727(Rect_k3 *, s32) asm("LoadImage");
void DrawSync_k3_b727(s32) asm("DrawSync");
void func_8003D504_k3_b727(s32) asm("func_8003D504");
/* Uploads two palette rows to VRAM, then frees the source buffers. */
void func_801CB008(void) {
    Rect_k3 rect;

    rect.w = 0x100;
    rect.h = 1;
    rect.x = D_801C7E70_k3_1CB758_b727;
    rect.y = D_801C7E74_k3_1CB75C_b727;
    LoadImage_k3_b727(&rect, D_801C7E20_k3_1CB73C_b727[0]);
    DrawSync_k3_b727(0);
    rect.y++;
    LoadImage_k3_b727(&rect, D_801C7E20_k3_1CB73C_b727[1]);
    DrawSync_k3_b727(0);
    func_8003D504_k3_b727(D_801C7E20_k3_1CB73C_b727[0]);
    func_8003D504_k3_b727(D_801C7E20_k3_1CB73C_b727[1]);
    func_8003D504_k3_b727(D_801C7E28_k3_1CB744_b727[0]);
    func_8003D504_k3_b727(D_801C7E28_k3_1CB744_b727[1]);
}

extern s32 D_801CB5FC_b28 asm("D_801CB5FC");
extern s32 D_801CB600_b28 asm("D_801CB600");
extern s32 D_801CB604_b28 asm("D_801CB604");
extern s32 D_801CB74C_b28 asm("D_801CB74C");
extern s32 D_801CB754_b28 asm("D_801CB754");
void func_801CB0C0(u8 *arg0)
{
  s32 temp_a1;
  temp_a1 = *((s16 *) (arg0 + 4));
  D_801CB5FC_b28 = 0x182;
  D_801CB600_b28 = 0;
  D_801CB74C_b28 = -0x5DC;
  D_801CB604_b28 = (s32) temp_a1;
  D_801CB754_b28 = 0x5DC / ((s32) (temp_a1 - 0xF));
}

s32 func_80029C68_b186(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b186() asm("func_8002E5B8");
extern s32 D_801CB598_b186 asm("D_801CB598");

void func_801CB108(void) {
    func_80029C68_b186(&D_801CB598_b186);
    func_8002E5B8_b186();
}

typedef struct { s16 x, y, z, w; } S4_hB134;
typedef struct { s32 x, y, z, w; } V4_hB134;
typedef struct { u8 p[0x2A]; s16 h2A; u8 p1[0x58]; V4_hB134 t84; u8 p2[0x10]; S4_hB134 sA4; s16 hAC, hAE, hB0; } Mo_hB134;
typedef struct { s16 x, y, w, h; } Rt_hB134;
typedef struct { u16 r : 5, g : 5, b : 5, a : 1; } Px_hB134;
extern void func_801CB134_hB134(void) asm("func_801CB134");
extern s16 D_1F800010_hB134 asm("D_1F800010");
extern s32 D_801CB5F8_hB134 asm("D_801CB5F8");
extern Mo_hB134 **func_8003099C_hB134(s32) asm("func_8003099C");
extern Mo_hB134 **D_801CB738_hB134 asm("D_801CB738");
extern s32 D_801CB5FC_hB134 asm("D_801CB5FC");
extern s32 D_801CB600_hB134 asm("D_801CB600");
extern s32 D_801CB604_hB134 asm("D_801CB604");
extern u16 *D_801CB73C_hB134[] asm("D_801CB73C");
extern u16 *D_801CB744_hB134[] asm("D_801CB744");
extern s32 D_801CB758_hB134 asm("D_801CB758");
extern s32 D_801CB75C_hB134 asm("D_801CB75C");
extern void LoadImage_hB134(Rt_hB134 *, u16 *) asm("LoadImage");
extern void DrawSync_hB134(s32) asm("DrawSync");
extern s32 D_801CB750_hB134 asm("D_801CB750");
extern s32 D_801CB74C_hB134 asm("D_801CB74C");
extern s32 D_801CB754_hB134 asm("D_801CB754");
extern void func_801C5EF8_hB134(s32, s32) asm("func_801C5EF8");
extern void func_801C5F4C_hB134(s32, s32) asm("func_801C5F4C");
extern s32 D_8007ED6C_hB134 asm("D_8007ED6C");
extern void func_800961A4_hB134(Mo_hB134 *, s32) asm("func_800961A4");
extern void func_80096354_hB134(Mo_hB134 *, s16) asm("func_80096354");
extern s32 D_800A1274_hB134 asm("D_800A1274");
extern void func_80096888_hB134(Mo_hB134 *) asm("func_80096888");
extern void func_801C5F64_hB134(s32) asm("func_801C5F64");
extern s32 D_800A1258_hB134 asm("D_800A1258");
extern void func_801C5F70_hB134(Mo_hB134 *, s32) asm("func_801C5F70");
extern s32 D_8007EE0C_hB134 asm("D_8007EE0C");
extern void func_80096190_hB134(Mo_hB134 *, s32) asm("func_80096190");
extern s32 func_80041F0C_hB134(s32, s32) asm("func_80041F0C");
extern void func_8003B490_hB134(s32, S4_hB134 *) asm("func_8003B490");
void func_801CB134_hB134(void) {
    Rt_hB134 rc;
    S4_hB134 v;
    Mo_hB134 *m;
    s32 j, k, p, dt;
    s32 t, n;

    D_801CB5F8_hB134 += D_1F800010_hB134;
    D_801CB738_hB134 = func_8003099C_hB134(0);
    m = *D_801CB738_hB134;
    switch (D_801CB5FC_hB134) {
    case 0x180:
        D_801CB600_hB134 += D_1F800010_hB134;
        if (D_801CB604_hB134 < D_801CB600_hB134) {
            D_801CB5FC_hB134 = 0;
            break;
        }
        t = (D_801CB600_hB134 << 12) / D_801CB604_hB134;
        n = 0x1000 - t;
        rc.w = 0x100;
        rc.x = D_801CB758_hB134;
        rc.y = D_801CB75C_hB134;
        rc.h = 1;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 0x100; k++) {
                u8 r = (D_801CB73C_hB134[j][k] >> 10) & 0x1F;
                u8 g = (D_801CB73C_hB134[j][k] >> 5) & 0x1F;
                u8 b = D_801CB73C_hB134[j][k] & 0x1F;
                u16 s = (s32)(r + g + b) / 3;

                { u8 r2 = (s * t + r * n) >> 12; u8 g2 = (s * t + g * n) >> 12; u8 b2 = (s * t + b * n) >> 12;
                D_801CB744_hB134[j][k] = (r2 << 10) | (g2 << 5) | b2; }

            }
            LoadImage_hB134(&rc, D_801CB744_hB134[j]);
            DrawSync_hB134(0);
            rc.y++;
        }
        break;
    case 0x182:
        D_801CB600_hB134 += D_1F800010_hB134;
        if (D_801CB604_hB134 < D_801CB600_hB134) {
            D_801CB5FC_hB134 = 0;
            break;
        }
        D_801CB750_hB134 = D_801CB74C_hB134 + D_801CB754_hB134 * D_801CB600_hB134;
        func_801C5EF8_hB134(0, D_8007ED6C_hB134);
        func_801C5EF8_hB134(1, D_8007ED6C_hB134);
        func_801C5F4C_hB134(0, 1);
        func_801C5F4C_hB134(1, 0);
        func_800961A4_hB134(m, 1);
        D_800A1274_hB134 = D_8007ED6C_hB134;
        dt = D_1F800010_hB134;
        func_80096354_hB134(m, dt << 6);
        func_80096888_hB134(m);
        D_800A1258_hB134 = 0;
        func_801C5F64_hB134(D_801CB750_hB134);
        func_801C5F70_hB134(m, D_8007EE0C_hB134);
        func_80096190_hB134(m, 1);
        v.x = (m->t84.x >> 12) + 0x190;
        v.z = m->t84.z >> 12;
        v.y = D_801CB750_hB134;
        p = func_80041F0C_hB134(0xA, 0x616B6968);
        if (p) func_8003B490_hB134(p, &v);
        p = func_80041F0C_hB134(0xA, 0x616E6F6B);
        if (p) func_8003B490_hB134(p, &v);
        p = func_80041F0C_hB134(0xA, 0x756D656B);
        if (p) func_8003B490_hB134(p, &v);
        p = func_80041F0C_hB134(0xA, 0x316D656B);
        if (p) func_8003B490_hB134(p, &v);
        break;
    }
}

s32 func_80029C94_b187(s32 *) asm("func_80029C94");
u8 **func_8003099C_b187(s32) asm("func_8003099C");
s32 func_8009635C_b187(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801CB598_b187 asm("D_801CB598");
extern u8 **D_801CB738_b187 asm("D_801CB738");

void func_801CB4CC(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b187(0);
    temp_s0 = *temp_v0;
    D_801CB738_b187 = temp_v0;
    func_8009635C_b187(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b187(&D_801CB598_b187);
}
