#include "common.h"

s32 func_8002CEB4_b0_b1(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1(void) asm("func_801CB49C");
void func_801CB178_b0_b1(s32) asm("func_801CB178");
void func_801CB19C_b0_b1(s32) asm("func_801CB19C");
void func_801CB1C0_b0_b1(s32) asm("func_801CB1C0");
void func_801CB1E0_b0_b1(s32) asm("func_801CB1E0");
void func_801CB624_b0_b1(void) asm("func_801CB624");
void func_801CB8A0_b0_b1(void) asm("func_801CB8A0");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1();
        break;
    case 0x180:
        func_801CB178_b0_b1(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1(arg1);
        break;
    case 1:
        func_801CB624_b0_b1();
        break;
    case 2:
        func_801CB8A0_b0_b1();
        ret = func_8002CEB4_b0_b1(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801C5EB4 (0 immediates changed) */
typedef struct { s32 w[8]; } Slot_g;
extern Slot_g D_801CB260_b1_1CBA4C_b703[] asm("D_801CBA4C");
/* Store a 32-byte record in slot N. */
void func_801C5F10(s32 n, Slot_g *src) {
    D_801CB260_b1_1CBA4C_b703[n] = *src;
}

/* twin of func_801C5F4C */
extern s32 D_801CB66C_b7_1CBA8C_b9 asm("D_801CBA8C");
void func_801C5F64(s32 arg0, s32 arg1)
{
  *(arg0 + (&D_801CB66C_b7_1CBA8C_b9)) = arg1;
  arg0 = (arg0 * 2) * 2;
}

extern s32 D_801CB970_b135 asm("D_801CB970");

void func_801C5F7C(s32 arg0) {
    D_801CB970_b135 = arg0;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_f;
typedef struct { s32 vx, vy, vz, pad; } Vec_f;
extern SVec_f D_801CB8D4_f asm("D_801CB8D4");
extern Vec_f D_801CB8DC_f asm("D_801CB8DC");
extern SVec_f D_801CBA94_f asm("D_801CBA94");
extern s32 D_800A123C_f asm("D_800A123C");
extern s32 D_800A1240_f asm("D_800A1240");
extern void *D_800A1274_f asm("D_800A1274");
void *memset_f(void *, s32, s32) asm("memset");
void func_80094140_f(u8 *) asm("func_80094140");
void func_80094318_f(u8 *) asm("func_80094318");
void func_80097918_f(u8 *, u8 *, u8 *) asm("func_80097918");
void func_800AB82C_f(u8 *, s32) asm("func_800AB82C");
void func_80020E94_f(u8 *, s32, s32) asm("func_80020E94");
void SetRotMatrix_f(void *) asm("SetRotMatrix");
void SetTransMatrix_f(void *) asm("SetTransMatrix");
void func_801C60CC_f(u8 *, s32) asm("func_801C60CC");

/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void func_801C5F88(u8 *obj, s32 arg1) {
    SVec_f a;
    SVec_f b;
    Vec_f c;
    Vec_f d;

    a = D_801CB8D4_f;
    memset_f(&b, 0, sizeof(b));
    c = D_801CB8DC_f;
    memset_f(&d, 0, sizeof(d));
    func_80094140_f(obj);
    func_80094318_f(obj);
    func_80097918_f(obj, obj + 0x1E4, obj + 0x1EC);
    func_800AB82C_f(obj, arg1);
    func_80020E94_f(obj, D_800A123C_f, D_800A1240_f);
    SetRotMatrix_f(D_800A1274_f);
    SetTransMatrix_f(D_800A1274_f);
    func_801C60CC_f(obj, arg1);
    D_801CBA94_f.vx = *(s32 *)(obj + 0x84) >> 12;
    D_801CBA94_f.vy = *(s32 *)(obj + 0x88) >> 12;
    D_801CBA94_f.vz = *(s32 *)(obj + 0x8C) >> 12;
}

typedef struct { u8 r, g, b, cd; } Col_h60CC;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h60CC cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h60CC;
extern s32 D_800A123C_h60CC asm("D_800A123C");
extern s32 D_800A1240_h60CC asm("D_800A1240");
extern s32 D_801CB968_h60CC asm("D_801CB968");
extern s32 D_801CBA38_h60CC asm("D_801CBA38");
extern u16 D_801CBA2C_h60CC asm("D_801CBA2C");
extern u16 D_801CBA2E_h60CC asm("D_801CBA2E");
extern Col_h60CC D_801CBA30_h60CC asm("D_801CBA30");
void func_8009583C_h60CC(Obj_h60CC *, s32, void *) asm("func_8009583C");
void func_801C638C_h60CC(s32, s32, s32, s32) asm("func_801C638C");
void func_801C6B78_h60CC(s32, s32, s32, s32) asm("func_801C6B78");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C60CC(Obj_h60CC *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CBA38_h60CC = arg1;
    D_801CB968_h60CC = 0;
    m0 = D_800A123C_h60CC;
    nparts = *obj->model[1];
    m1 = D_800A1240_h60CC;
    for (i = 0; i < nparts; i++) {
        D_801CBA30_h60CC = obj->cols[i];
        D_801CBA30_h60CC.r = D_801CBA30_h60CC.r * obj->r / 128;
        D_801CBA30_h60CC.g = D_801CBA30_h60CC.g * obj->g / 128;
        D_801CBA30_h60CC.b = D_801CBA30_h60CC.b * obj->b / 128;
        D_801CBA2E_h60CC = obj->clut;
        D_801CBA2C_h60CC = obj->tpage & 0xFF9F;
        cd = D_801CBA30_h60CC.cd;
        D_801CBA2C_h60CC |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CBA30_h60CC.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CBA30_h60CC.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CBA30_h60CC.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CBA30_h60CC.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CBA30_h60CC.cd |= 0x80;
        }
        func_8009583C_h60CC(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CBA30_h60CC.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C638C_h60CC(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C6B78_h60CC(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h638C;
typedef struct { u8 r, g, b, cd; } Col_h638C;
typedef struct { s32 col; u32 a; u32 b; } Prim_h638C;
extern u16 D_801CBA36_h638C asm("D_801CBA36");
extern u16 D_801CBA34_h638C asm("D_801CBA34");
void func_801C7710_h638C(SVec_h638C *, SVec_h638C *, SVec_h638C *, Col_h638C *, Col_h638C *, Col_h638C *, s32, u16) asm("func_801C7710");
extern s32 D_801CB96C_h638C asm("D_801CB96C");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C638C(u8 *verts, u8 *cols, s16 count, Prim_h638C *p) {
    SVec_h638C cache[32];
    SVec_h638C v0, v1, v2;
    Col_h638C c0, c1, c2;
    SVec_h638C *s;
    s32 pos;
    SVec_h638C *d0, *d1, *d2;
    Col_h638C *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB96C_h638C = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CBA36_h638C = f0;
        D_801CBA34_h638C = f1;
        cur = tex;
        D_801CB96C_h638C++;
        if (i0 < 0) {
            v0 = *(SVec_h638C *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h638C *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h638C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h638C *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h638C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h638C *)(verts + i2);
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
        d0 = (SVec_h638C *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h638C *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h638C *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h638C *)(cols + (w0 >> 1));
        c1 = *(Col_h638C *)(cols + (w1 >> 1));
        c2 = *(Col_h638C *)(cols + (w2 >> 1));
        func_801C7710_h638C(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h66D4;
typedef struct { u8 r, g, b, cd; } CV_h66D4;
typedef struct { u8 tag[3]; u8 len; CV_h66D4 c0; s16 x0, y0; u8 u0, v0; u16 clut; CV_h66D4 c1; s16 x1, y1; u8 u1, v1; u16 tpage; CV_h66D4 c2; s16 x2, y2; u8 u2, v2; u16 pad2; } Gt3_h66D4;
#define gte_ldv3_h66D4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h66D4() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_h66D4() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h66D4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_h66D4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_h66D4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h66D4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h66D4(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3c_h66D4(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
extern CV_h66D4 D_801CBA30_h66D4 asm("D_801CBA30");
extern Gt3_h66D4 *D_1F800014_h66D4 asm("D_1F800014");
extern Gt3_h66D4 *D_1F80000C_h66D4 asm("D_1F80000C");
extern s32 D_800A1204_h66D4 asm("D_800A1204");
extern u16 D_801CBA2E_h66D4 asm("D_801CBA2E");
extern u16 D_801CBA2C_h66D4 asm("D_801CBA2C");
extern s16 D_801CBA36_h66D4 asm("D_801CBA36");
extern s16 D_801CBA34_h66D4 asm("D_801CBA34");
extern u32 *D_801CBA38_h66D4 asm("D_801CBA38");
void func_80011474_h66D4(void *, s32) asm("func_80011474");
void AddPrim_h66D4(void *, void *) asm("AddPrim");
/* Draw one gouraud textured triangle; normals give environment-map coordinates when requested. */
void func_801C66D4(SV_h66D4 *a, SV_h66D4 *b, SV_h66D4 *c, CV_h66D4 *n0, CV_h66D4 *n1, CV_h66D4 *n2, u32 uv01, u16 uv2) {
    s32 sz[4];
    s32 flag;
    s32 otz;
    Gt3_h66D4 *p;

    gte_ldv3_h66D4(a, b, c);
    gte_rtpt_h66D4();
    gte_stflg_h66D4(&flag);
    gte_nclip_h66D4();
    gte_stopz_h66D4(&otz);
    if (otz <= 0 || flag < 0) {
        return;
    }
    if (D_1F800014_h66D4 + 2 > D_1F80000C_h66D4) {
        return;
    }
    p = D_1F800014_h66D4;
    D_1F800014_h66D4 = p + 1;
    gte_stopz_h66D4(&otz);
    gte_stsxy3_h66D4(&p->x0, &p->x1, &p->x2);
    if (D_801CBA30_h66D4.cd & 0x10) {
        gte_stsz3c_h66D4(sz);
        otz = sz[0];
        if (otz < sz[1]) {
            otz = sz[1];
        }
        if (otz < sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h66D4();
        gte_stotz_h66D4(&otz);
    }
    otz >>= D_800A1204_h66D4;
    p->c0 = D_801CBA30_h66D4;
    p->c1 = D_801CBA30_h66D4;
    p->c2 = D_801CBA30_h66D4;
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801CBA30_h66D4.cd & 2) {
        func_80011474_h66D4(p, 1);
    } else {
        func_80011474_h66D4(p, 0);
    }
    *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CBA2E_h66D4 + (D_801CBA36_h66D4 << 6)) << 16);
    *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CBA2C_h66D4 + D_801CBA34_h66D4) << 16);
    *(u16 *)&p->u2 = uv2;
    if (D_801CBA30_h66D4.cd & 0x60) {
        p->u0 = ((s8)n0->r >> 1) + 0x40;
        p->v0 = ((s8)n0->g >> 1) - 0x40;
        p->u1 = ((s8)n1->r >> 1) + 0x40;
        p->v1 = ((s8)n1->g >> 1) - 0x40;
        p->u2 = ((s8)n2->r >> 1) + 0x40;
        p->v2 = ((s8)n2->g >> 1) - 0x40;
        if (!(D_801CBA30_h66D4.cd & 0x80)) {
            p->tpage = ((D_801CBA30_h66D4.cd & 0xC) << 3) | 0x95;
            p->clut = 0x3BC0;
        }
        if (D_801CBA30_h66D4.cd & 0x40) {
            func_80011474_h66D4(p, 1);
            AddPrim_h66D4(&D_801CBA38_h66D4[otz], p);
            p = D_1F800014_h66D4;
            D_1F800014_h66D4 = p + 1;
            gte_stsxy3_h66D4(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801CBA30_h66D4;
            p->c1 = D_801CBA30_h66D4;
            p->c2 = D_801CBA30_h66D4;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801CBA30_h66D4.cd & 2) {
                func_80011474_h66D4(p, 1);
            } else {
                func_80011474_h66D4(p, 0);
            }
            *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CBA2E_h66D4 + (D_801CBA36_h66D4 << 6)) << 16);
            *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CBA2C_h66D4 + D_801CBA34_h66D4) << 16);
            *(u16 *)&p->u2 = uv2;
        }
    }
    AddPrim_h66D4(&D_801CBA38_h66D4[otz], p);
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h6B78;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h6B78;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h6B78;
extern u16 D_801CBA36_h6B78 asm("D_801CBA36");
extern u16 D_801CBA34_h6B78 asm("D_801CBA34");
void func_801C809C_h6B78(SVec_h6B1C_h6B78 *, SVec_h6B1C_h6B78 *, SVec_h6B1C_h6B78 *, SVec_h6B1C_h6B78 *, Col_h6B1C_h6B78 *, Col_h6B1C_h6B78 *, Col_h6B1C_h6B78 *, Col_h6B1C_h6B78 *, s32, s32) asm("func_801C809C");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6B78(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h6B78 *p) {
    SVec_h6B1C_h6B78 cache[32];
    SVec_h6B1C_h6B78 v0, v1, v2, v3;
    Col_h6B1C_h6B78 c0, c1, c2, c3;
    SVec_h6B1C_h6B78 *s;
    SVec_h6B1C_h6B78 *d0, *d1, *d2, *d3;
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
        D_801CBA36_h6B78 = f0;
        D_801CBA34_h6B78 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h6B78 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B78 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h6B78 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B78 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h6B78 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B78 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h6B78 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6B78 *)(verts + j3);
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
        d0 = (SVec_h6B1C_h6B78 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h6B78 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h6B78 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h6B78 *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h6B78 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h6B78 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h6B78 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h6B78 *)(cols + (j3 >> 1));
        func_801C809C_h6B78(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h6F70;
typedef struct { u8 r, g, b, cd; } Col_h6F70;
typedef struct {
    u8 addr[3];
    u8 len;
    Col_h6F70 c0;
    s32 xy0;
    u32 uvclut;
    Col_h6F70 c1;
    s32 xy1;
    u32 uvtpage;
    Col_h6F70 c2;
    s32 xy2;
    u16 uv2;
    u16 pad26;
    Col_h6F70 c3;
    s32 xy3;
    u16 uv3;
    u16 pad32;
} PolyGT4_h6F70;
extern PolyGT4_h6F70 *D_1F800014_h6F70 asm("D_1F800014");
extern u8 *D_1F80000C_h6F70 asm("D_1F80000C");
extern s32 D_800A1204_h6F70 asm("D_800A1204");
extern u16 D_801CBA2C_h6F70 asm("D_801CBA2C");
extern u16 D_801CBA2E_h6F70 asm("D_801CBA2E");
extern Col_h6F70 D_801CBA30_h6F70 asm("D_801CBA30");
extern s16 D_801CBA34_h6F70 asm("D_801CBA34");
extern s16 D_801CBA36_h6F70 asm("D_801CBA36");
extern u32 *D_801CBA38_h6F70 asm("D_801CBA38");
void func_80011474_h6F70(PolyGT4_h6F70 *, s32) asm("func_80011474");
void AddPrim_h6F70(void *, void *) asm("AddPrim");
#define gte_ldv0_h6F70(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldv3_h6F70(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtps_h6F70() __asm__ volatile ("nop; nop; rtps")
#define gte_rtpt_h6F70() __asm__ volatile ("nop; nop; rtpt")
#define gte_nclip_h6F70() __asm__ volatile ("nop; nop; nclip")
#define gte_avsz3_h6F70() __asm__ volatile ("nop; nop; avsz3")
#define gte_stflg_h6F70(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stopz_h6F70(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stotz_h6F70(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy_h6F70(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_h6F70(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h6F70(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
/* Draws a textured, gouraud-shaded quad (two GT4 prims when the draw flags ask for an extra
   environment-mapped pass, with UVs taken from the vertex normals). */
void func_801C6F70(SVec_h6F70 *v0, SVec_h6F70 *v1, SVec_h6F70 *v2, SVec_h6F70 *v3, s8 *n0, s8 *n1, s8 *n2,
                   s8 *n3, u32 uv01, u32 uv23) {
    s32 sxy[3];
    s32 sz[3];
    s32 flg;
    s32 otz;
    PolyGT4_h6F70 *prim;
    u32 tp;

    gte_ldv3_h6F70(v0, v1, v2);
    gte_rtpt_h6F70();
    gte_stflg_h6F70(&flg);
    gte_nclip_h6F70();
    gte_stopz_h6F70(&otz);
    gte_stsxy3c_h6F70(sxy);
    gte_ldv0_h6F70(v3);
    gte_rtps_h6F70();
    if (otz <= 0) {
        gte_nclip_h6F70();
        gte_stopz_h6F70(&otz);
        if (otz >= 0) {
            return;
        }
    }
    gte_stflg_h6F70(&flg);
    if (flg < 0) {
        return;
    }
    if ((u8 *)(D_1F800014_h6F70 + 2) > D_1F80000C_h6F70) {
        return;
    }
    prim = D_1F800014_h6F70;
    D_1F800014_h6F70 = prim + 1;
    *(s32 *)((u8 *)prim + 0x8) = sxy[0];
    *(s32 *)((u8 *)prim + 0x14) = sxy[1];
    *(s32 *)((u8 *)prim + 0x20) = sxy[2];
    gte_stsxy_h6F70(&prim->xy3);
    if (D_801CBA30_h6F70.cd & 0x10) {
        gte_stsz3c_h6F70(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h6F70();
        gte_stotz_h6F70(&otz);
    }
    otz >>= D_800A1204_h6F70;
    if (otz >> (14 - D_800A1204_h6F70)) {
        return;
    }
    prim->c0 = D_801CBA30_h6F70;
    prim->c1 = D_801CBA30_h6F70;
    prim->c2 = D_801CBA30_h6F70;
    prim->c3 = D_801CBA30_h6F70;
    prim->len = 0xC;
    prim->c0.cd = 0x3C;
    if (D_801CBA30_h6F70.cd & 2) {
            func_80011474_h6F70(prim, 1);
        } else {
            func_80011474_h6F70(prim, 0);
        }
    *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CBA2E_h6F70 + (D_801CBA36_h6F70 << 6)) << 16);
    tp = (uv01 >> 16) | ((D_801CBA2C_h6F70 + D_801CBA34_h6F70) << 16);
    *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
    *(u16 *)((u8 *)prim + 0x24) = uv23;
    *(u32 *)((u8 *)prim + 0x18) = tp;
    if (D_801CBA30_h6F70.cd & 0x60) {
        ((u8 *)&prim->uvclut)[0] = (n0[0] >> 1) + 0x40;
        ((u8 *)&prim->uvclut)[1] = (n0[1] >> 1) - 0x40;
        ((u8 *)&prim->uvtpage)[0] = (n1[0] >> 1) + 0x40;
        ((u8 *)&prim->uvtpage)[1] = (n1[1] >> 1) - 0x40;
        ((u8 *)&prim->uv2)[0] = (n2[0] >> 1) + 0x40;
        ((u8 *)&prim->uv2)[1] = (n2[1] >> 1) - 0x40;
        ((u8 *)&prim->uv3)[0] = (n3[0] >> 1) + 0x40;
        ((u8 *)&prim->uv3)[1] = (n3[1] >> 1) - 0x40;
        if (!(D_801CBA30_h6F70.cd & 0x80)) {
            ((u16 *)&prim->uvtpage)[1] = ((D_801CBA30_h6F70.cd & 0xC) << 3) | 0x95;
            ((u16 *)&prim->uvclut)[1] = 0x3BC0;
        }
        if (D_801CBA30_h6F70.cd & 0x40) {
            func_80011474_h6F70(prim, 1);
            AddPrim_h6F70(D_801CBA38_h6F70 + otz, prim);
            prim = D_1F800014_h6F70;
            D_1F800014_h6F70 = prim + 1;
            *(s32 *)((u8 *)prim + 0x8) = sxy[0];
            *(s32 *)((u8 *)prim + 0x14) = sxy[1];
            *(s32 *)((u8 *)prim + 0x20) = sxy[2];
            gte_stsxy_h6F70(&prim->xy3);
            prim->c0 = D_801CBA30_h6F70;
            prim->c1 = D_801CBA30_h6F70;
            prim->c2 = D_801CBA30_h6F70;
            prim->c3 = D_801CBA30_h6F70;
            prim->len = 0xC;
            prim->c0.cd = 0x3C;
            if (D_801CBA30_h6F70.cd & 2) {
            func_80011474_h6F70(prim, 1);
        } else {
            func_80011474_h6F70(prim, 0);
        }
            *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CBA2E_h6F70 + (D_801CBA36_h6F70 << 6)) << 16);
            tp = (uv01 >> 16) | ((D_801CBA2C_h6F70 + D_801CBA34_h6F70) << 16);
            *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
            *(u16 *)((u8 *)prim + 0x24) = uv23;
            *(u32 *)((u8 *)prim + 0x18) = tp;
        }
    }
    AddPrim_h6F70(D_801CBA38_h6F70 + otz, prim);
}

/* near-twin of func_801C74C4 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_r4;
void LoadAverageShort12_r4_b725(SVec_r4 *, SVec_r4 *, s32, s32, SVec_r4 *) asm("LoadAverageShort12");
/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 func_801C7508(SVec_r4 *p0, SVec_r4 *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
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
        LoadAverageShort12_r4_b725(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h76B4_h7710;
typedef struct { u8 r, g, b, cd; } CV_h76B4_h7710;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h76B4_h7710;
extern s32 D_801CB970_h7710 asm("D_801CB970");
extern s32 D_801CB974_h7710[2] asm("D_801CB974");
extern s32 D_801CB97C_h7710 asm("D_801CB97C");
extern s32 D_801CB980_h7710 asm("D_801CB980");
extern SV_h76B4_h7710 D_801CBA9C_h7710[4] asm("D_801CBA9C");
extern CV_h76B4_h7710 D_801CBABC_h7710[4] asm("D_801CBABC");
extern u16 D_801CBACC_h7710[8] asm("D_801CBACC");
extern SV_h76B4_h7710 *D_801CBADC_h7710[2][5] asm("D_801CBADC");
extern CV_h76B4_h7710 *D_801CBB0C_h7710[2][5] asm("D_801CBB0C");
extern u16 D_801CBB3C_h7710[2][5] asm("D_801CBB3C");
extern u16 D_801CBB50_h7710 asm("D_801CBB50");
extern u16 D_801CB366_h7710 asm("D_801CBB50+2");
extern Mx_h76B4_h7710 D_801CBA4C_h7710[2] asm("D_801CBA4C");
extern s32 D_801CBA8C_h7710[2] asm("D_801CBA8C");
s32 func_801C7508_h7710(SV_h76B4_h7710 *, SV_h76B4_h7710 *, CV_h76B4_h7710 *, CV_h76B4_h7710 *, u16, u16, s32, SV_h76B4_h7710 *, CV_h76B4_h7710 *, u16 *) asm("func_801C7508");
void SetRotMatrix_h76B4_h7710(Mx_h76B4_h7710 *) asm("SetRotMatrix");
void SetTransMatrix_h76B4_h7710(Mx_h76B4_h7710 *) asm("SetTransMatrix");
void func_801C66D4_h7710(SV_h76B4_h7710 *, SV_h76B4_h7710 *, SV_h76B4_h7710 *, CV_h76B4_h7710 *, CV_h76B4_h7710 *, CV_h76B4_h7710 *, u32, u16) asm("func_801C66D4");
void func_801C6F70_h7710(SV_h76B4_h7710 *, SV_h76B4_h7710 *, SV_h76B4_h7710 *, SV_h76B4_h7710 *, CV_h76B4_h7710 *, CV_h76B4_h7710 *, CV_h76B4_h7710 *, CV_h76B4_h7710 *, u32, u32) asm("func_801C6F70");
#define CNT_h76B4_h7710 D_801CB974_h7710[D_801CB97C_h7710]
#define EDGE_h76B4_h7710(pa, pb, ca, cb, uva, uvb) \
    D_801CBB50_h7710 = uva; \
    D_801CBADC_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = pa; \
    D_801CB366_h7710 = uvb; \
    D_801CBB0C_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = ca; \
    D_801CBB3C_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = uva; \
    CNT_h76B4_h7710++; \
    if (func_801C7508_h7710(pa, pb, ca, cb, D_801CBB50_h7710, D_801CB366_h7710, y, &D_801CBA9C_h7710[D_801CB980_h7710], &D_801CBABC_h7710[D_801CB980_h7710], &D_801CBACC_h7710[D_801CB980_h7710])) { \
        D_801CBADC_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = &D_801CBA9C_h7710[D_801CB980_h7710]; \
        D_801CBB0C_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = &D_801CBABC_h7710[D_801CB980_h7710]; \
        D_801CBB3C_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = D_801CBACC_h7710[D_801CB980_h7710]; \
        CNT_h76B4_h7710++; \
        D_801CB97C_h7710 = (D_801CB97C_h7710 + 1) & 1; \
        D_801CBADC_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = &D_801CBA9C_h7710[D_801CB980_h7710]; \
        D_801CBB0C_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = &D_801CBABC_h7710[D_801CB980_h7710]; \
        D_801CBB3C_h7710[D_801CB97C_h7710][CNT_h76B4_h7710] = D_801CBACC_h7710[D_801CB980_h7710]; \
        D_801CB980_h7710++; \
        CNT_h76B4_h7710++; \
    }
/* Draw a triangle that may straddle the split height, each part with its own matrix. */
s32 func_801C7710(SV_h76B4_h7710 *v0, SV_h76B4_h7710 *v1, SV_h76B4_h7710 *v2, CV_h76B4_h7710 *c0, CV_h76B4_h7710 *c1, CV_h76B4_h7710 *c2, u32 uv01, u16 uv2) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB97C_h7710 = 0;
    D_801CB974_h7710[1] = 0;
    y = D_801CB970_h7710;
    D_801CB974_h7710[0] = 0;
    D_801CB980_h7710 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        SetRotMatrix_h76B4_h7710(&D_801CBA4C_h7710[0]);
        SetTransMatrix_h76B4_h7710(&D_801CBA4C_h7710[0]);
        if (D_801CBA8C_h7710[0] == 0) {
            func_801C66D4_h7710(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        SetRotMatrix_h76B4_h7710(&D_801CBA4C_h7710[1]);
        SetTransMatrix_h76B4_h7710(&D_801CBA4C_h7710[1]);
        if (D_801CBA8C_h7710[1] == 0) {
            func_801C66D4_h7710(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 2;
    }
    EDGE_h76B4_h7710(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h76B4_h7710(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h76B4_h7710(v2, v0, c2, c0, uv2, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CBADC_h7710[i][0]->vy >= y - 2 && D_801CBADC_h7710[i][1]->vy >= y - 2 && D_801CBADC_h7710[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CBA8C_h7710[side] == 0) {
            SetRotMatrix_h76B4_h7710(&D_801CBA4C_h7710[side]);
            SetTransMatrix_h76B4_h7710(&D_801CBA4C_h7710[side]);
            if (D_801CB974_h7710[i] == 3) {
                uv0 = D_801CBB3C_h7710[i][0] | (D_801CBB3C_h7710[i][1] << 16);
                uvs = D_801CBB3C_h7710[i][2];
                func_801C66D4_h7710(D_801CBADC_h7710[i][0], D_801CBADC_h7710[i][1], D_801CBADC_h7710[i][2], D_801CBB0C_h7710[i][0], D_801CBB0C_h7710[i][1], D_801CBB0C_h7710[i][2], uv0, uvs);
            } else {
                uv0 = D_801CBB3C_h7710[i][0] | (D_801CBB3C_h7710[i][1] << 16);
                uv1 = D_801CBB3C_h7710[i][3] | (D_801CBB3C_h7710[i][2] << 16);
                func_801C6F70_h7710(D_801CBADC_h7710[i][0], D_801CBADC_h7710[i][1], D_801CBADC_h7710[i][3], D_801CBADC_h7710[i][2], D_801CBB0C_h7710[i][0], D_801CBB0C_h7710[i][1], D_801CBB0C_h7710[i][3], D_801CBB0C_h7710[i][2], uv0, uv1);
            }
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h809C;
typedef struct { u8 r, g, b, cd; } CV_h809C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h809C;
extern s32 D_801CB970_h809C asm("D_801CB970");
extern s32 D_801CB974_h809C[2] asm("D_801CB974");
extern s32 D_801CB97C_h809C asm("D_801CB97C");
extern s32 D_801CB980_h809C asm("D_801CB980");
extern SV_h809C D_801CBA9C_h809C[4] asm("D_801CBA9C");
extern CV_h809C D_801CBABC_h809C[4] asm("D_801CBABC");
extern u16 D_801CBACC_h809C[8] asm("D_801CBACC");
extern SV_h809C *D_801CBADC_h809C[2][5] asm("D_801CBADC");
extern CV_h809C *D_801CBB0C_h809C[2][5] asm("D_801CBB0C");
extern u16 D_801CBB3C_h809C[2][5] asm("D_801CBB3C");
extern u16 D_801CBB50_h809C asm("D_801CBB50");
extern u16 D_801CB366_h809C asm("D_801CBB50+2");
extern Mx_h809C D_801CBA4C_h809C[2] asm("D_801CBA4C");
extern s32 D_801CBA8C_h809C[2] asm("D_801CBA8C");
s32 func_801C7508_h809C(SV_h809C *, SV_h809C *, CV_h809C *, CV_h809C *, u16, u16, s32, SV_h809C *, CV_h809C *, u16 *) asm("func_801C7508");
void SetRotMatrix_h809C(Mx_h809C *) asm("SetRotMatrix");
void SetTransMatrix_h809C(Mx_h809C *) asm("SetTransMatrix");
void func_801C66D4_h809C(SV_h809C *, SV_h809C *, SV_h809C *, CV_h809C *, CV_h809C *, CV_h809C *, u32, u16) asm("func_801C66D4");
void func_801C6F70_h809C(SV_h809C *, SV_h809C *, SV_h809C *, SV_h809C *, CV_h809C *, CV_h809C *, CV_h809C *, CV_h809C *, u32, u32) asm("func_801C6F70");
#define CNT_h809C D_801CB974_h809C[D_801CB97C_h809C]
#define EDGE_h809C(pa, pb, ca, cb, uva, uvb) \
    D_801CBB50_h809C = uva; \
    D_801CBADC_h809C[D_801CB97C_h809C][CNT_h809C] = pa; \
    D_801CB366_h809C = uvb; \
    D_801CBB0C_h809C[D_801CB97C_h809C][CNT_h809C] = ca; \
    D_801CBB3C_h809C[D_801CB97C_h809C][CNT_h809C] = uva; \
    CNT_h809C++; \
    if (func_801C7508_h809C(pa, pb, ca, cb, D_801CBB50_h809C, D_801CB366_h809C, y, &D_801CBA9C_h809C[D_801CB980_h809C], &D_801CBABC_h809C[D_801CB980_h809C], &D_801CBACC_h809C[D_801CB980_h809C])) { \
        D_801CBADC_h809C[D_801CB97C_h809C][CNT_h809C] = &D_801CBA9C_h809C[D_801CB980_h809C]; \
        D_801CBB0C_h809C[D_801CB97C_h809C][CNT_h809C] = &D_801CBABC_h809C[D_801CB980_h809C]; \
        D_801CBB3C_h809C[D_801CB97C_h809C][CNT_h809C] = D_801CBACC_h809C[D_801CB980_h809C]; \
        CNT_h809C++; \
        D_801CB97C_h809C = (D_801CB97C_h809C + 1) & 1; \
        D_801CBADC_h809C[D_801CB97C_h809C][CNT_h809C] = &D_801CBA9C_h809C[D_801CB980_h809C]; \
        D_801CBB0C_h809C[D_801CB97C_h809C][CNT_h809C] = &D_801CBABC_h809C[D_801CB980_h809C]; \
        D_801CBB3C_h809C[D_801CB97C_h809C][CNT_h809C] = D_801CBACC_h809C[D_801CB980_h809C]; \
        D_801CB980_h809C++; \
        CNT_h809C++; \
    }
/* Draw a quad that may straddle the split height, each part with its own matrix. */
s32 func_801C809C(SV_h809C *v0, SV_h809C *v1, SV_h809C *v2, SV_h809C *v3, CV_h809C *c0, CV_h809C *c1, CV_h809C *c2, CV_h809C *c3, u32 uv01, u32 uv23) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB97C_h809C = 0;
    D_801CB974_h809C[1] = 0;
    y = D_801CB970_h809C;
    D_801CB974_h809C[0] = 0;
    D_801CB980_h809C = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        SetRotMatrix_h809C(&D_801CBA4C_h809C[0]);
        SetTransMatrix_h809C(&D_801CBA4C_h809C[0]);
        if (D_801CBA8C_h809C[0] == 0) {
            func_801C6F70_h809C(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        SetRotMatrix_h809C(&D_801CBA4C_h809C[1]);
        SetTransMatrix_h809C(&D_801CBA4C_h809C[1]);
        if (D_801CBA8C_h809C[1] == 0) {
            func_801C6F70_h809C(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 2;
    }
    EDGE_h809C(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h809C(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h809C(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h809C(v2, v0, c2, c0, uv23, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CBADC_h809C[i][0]->vy >= y - 2 && D_801CBADC_h809C[i][1]->vy >= y - 2 && D_801CBADC_h809C[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CBA8C_h809C[side] == 0) {
            SetRotMatrix_h809C(&D_801CBA4C_h809C[side]);
            SetTransMatrix_h809C(&D_801CBA4C_h809C[side]);
            switch (D_801CB974_h809C[i]) {
            case 3:
                uv0 = D_801CBB3C_h809C[i][0] | (D_801CBB3C_h809C[i][1] << 16);
                uvs = D_801CBB3C_h809C[i][2];
                func_801C66D4_h809C(D_801CBADC_h809C[i][0], D_801CBADC_h809C[i][1], D_801CBADC_h809C[i][2], D_801CBB0C_h809C[i][0], D_801CBB0C_h809C[i][1], D_801CBB0C_h809C[i][2], uv0, uvs);
                break;
            case 4:
                uv0 = D_801CBB3C_h809C[i][0] | (D_801CBB3C_h809C[i][1] << 16);
                uv1 = D_801CBB3C_h809C[i][3] | (D_801CBB3C_h809C[i][2] << 16);
                func_801C6F70_h809C(D_801CBADC_h809C[i][0], D_801CBADC_h809C[i][1], D_801CBADC_h809C[i][3], D_801CBADC_h809C[i][2], D_801CBB0C_h809C[i][0], D_801CBB0C_h809C[i][1], D_801CBB0C_h809C[i][3], D_801CBB0C_h809C[i][2], uv0, uv1);
                break;
            case 5:
                uv0 = D_801CBB3C_h809C[i][0] | (D_801CBB3C_h809C[i][1] << 16);
                uvs = D_801CBB3C_h809C[i][2];
                func_801C66D4_h809C(D_801CBADC_h809C[i][0], D_801CBADC_h809C[i][1], D_801CBADC_h809C[i][2], D_801CBB0C_h809C[i][0], D_801CBB0C_h809C[i][1], D_801CBB0C_h809C[i][2], uv0, uvs);
                uv0 = D_801CBB3C_h809C[i][0] | (D_801CBB3C_h809C[i][2] << 16);
                uv1 = D_801CBB3C_h809C[i][4] | (D_801CBB3C_h809C[i][3] << 16);
                func_801C6F70_h809C(D_801CBADC_h809C[i][0], D_801CBADC_h809C[i][2], D_801CBADC_h809C[i][4], D_801CBADC_h809C[i][3], D_801CBB0C_h809C[i][0], D_801CBB0C_h809C[i][2], D_801CBB0C_h809C[i][4], D_801CBB0C_h809C[i][3], uv0, uv1);
                break;
            }
        }
    }
}

typedef struct { u8 r, g, b, cd; } Col_h8D44;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h8D44 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h8D44;
extern s32 D_800A123C_h8D44 asm("D_800A123C");
extern s32 D_800A1240_h8D44 asm("D_800A1240");
extern s32 D_801CB968_h8D44 asm("D_801CB968");
extern s32 D_801CB984_h8D44 asm("D_801CB984");
extern u16 D_801CBA2C_h8D44 asm("D_801CBA2C");
extern u16 D_801CBA2E_h8D44 asm("D_801CBA2E");
extern Col_h8D44 D_801CBA30_h8D44 asm("D_801CBA30");
void func_8009583C_h8D44(Obj_h8D44 *, s32, void *) asm("func_8009583C");
void func_801C900C_h8D44(s32, s32, s32, s32) asm("func_801C900C");
void func_801C9354_h8D44(s32, s32, s32, s32) asm("func_801C9354");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C8D44(Obj_h8D44 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB984_h8D44 = arg1;
    D_801CB968_h8D44 = 0;
    m0 = D_800A123C_h8D44;
    nparts = *obj->model[1];
    m1 = D_800A1240_h8D44;
    for (i = 0; i < nparts; i++) {
        D_801CBA30_h8D44 = obj->cols[i];
        D_801CBA30_h8D44.r = D_801CBA30_h8D44.r * obj->r / 128;
        D_801CBA30_h8D44.g = D_801CBA30_h8D44.g * obj->g / 128;
        D_801CBA30_h8D44.b = D_801CBA30_h8D44.b * obj->b / 128;
        D_801CBA2E_h8D44 = obj->clut;
        D_801CBA2C_h8D44 = obj->tpage & 0xFF9F;
        cd = D_801CBA30_h8D44.cd;
        D_801CBA30_h8D44.cd = cd & 0xF2;
        D_801CBA2C_h8D44 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CBA30_h8D44.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CBA30_h8D44.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CBA30_h8D44.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CBA30_h8D44.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CBA30_h8D44.cd |= 0x80;
        }
        func_8009583C_h8D44(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CBA30_h8D44.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C900C_h8D44(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C9354_h8D44(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h900C;
typedef struct { u8 r, g, b, cd; } Col_h900C;
typedef struct { s32 col; u32 a; u32 b; } Prim_h900C;
extern u16 D_801CBA36_h900C asm("D_801CBA36");
extern u16 D_801CBA34_h900C asm("D_801CBA34");
void func_801C974C_h900C(SVec_h900C *, SVec_h900C *, SVec_h900C *, Col_h900C *, Col_h900C *, Col_h900C *, s32, u16) asm("func_801C974C");
extern s32 D_801CB96C_h900C asm("D_801CB96C");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C900C(u8 *verts, u8 *cols, s16 count, Prim_h900C *p) {
    SVec_h900C cache[32];
    SVec_h900C v0, v1, v2;
    Col_h900C c0, c1, c2;
    SVec_h900C *s;
    s32 pos;
    SVec_h900C *d0, *d1, *d2;
    Col_h900C *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB96C_h900C = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CBA36_h900C = f0;
        D_801CBA34_h900C = f1;
        cur = tex;
        D_801CB96C_h900C++;
        if (i0 < 0) {
            v0 = *(SVec_h900C *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h900C *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h900C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h900C *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h900C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h900C *)(verts + i2);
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
        d0 = (SVec_h900C *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h900C *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h900C *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h900C *)(cols + (w0 >> 1));
        c1 = *(Col_h900C *)(cols + (w1 >> 1));
        c2 = *(Col_h900C *)(cols + (w2 >> 1));
        func_801C974C_h900C(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h9354;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h9354;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h9354;
extern u16 D_801CBA36_h9354 asm("D_801CBA36");
extern u16 D_801CBA34_h9354 asm("D_801CBA34");
void func_801C9E2C_h9354(SVec_h6B1C_h9354 *, SVec_h6B1C_h9354 *, SVec_h6B1C_h9354 *, SVec_h6B1C_h9354 *, Col_h6B1C_h9354 *, Col_h6B1C_h9354 *, Col_h6B1C_h9354 *, Col_h6B1C_h9354 *, s32, s32) asm("func_801C9E2C");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C9354(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h9354 *p) {
    SVec_h6B1C_h9354 cache[32];
    SVec_h6B1C_h9354 v0, v1, v2, v3;
    Col_h6B1C_h9354 c0, c1, c2, c3;
    SVec_h6B1C_h9354 *s;
    SVec_h6B1C_h9354 *d0, *d1, *d2, *d3;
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
        D_801CBA36_h9354 = f0;
        D_801CBA34_h9354 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h9354 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h9354 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h9354 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h9354 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h9354 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h9354 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h9354 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h9354 *)(verts + j3);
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
        d0 = (SVec_h6B1C_h9354 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h9354 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h9354 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h9354 *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h9354 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h9354 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h9354 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h9354 *)(cols + (j3 >> 1));
        func_801C9E2C_h9354(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h96F0_h974C;
typedef struct { u8 r, g, b, cd; } CV_h96F0_h974C;
extern s32 D_801CB970_h974C asm("D_801CB970");
extern s32 D_801CB974_h974C[2] asm("D_801CB974");
extern s32 D_801CB97C_h974C asm("D_801CB97C");
extern s32 D_801CB980_h974C asm("D_801CB980");
extern SV_h96F0_h974C D_801CBA9C_h974C[4] asm("D_801CBA9C");
extern CV_h96F0_h974C D_801CBABC_h974C[4] asm("D_801CBABC");
extern u16 D_801CBACC_h974C[8] asm("D_801CBACC");
extern SV_h96F0_h974C *D_801CBADC_h974C[2][5] asm("D_801CBADC");
extern CV_h96F0_h974C *D_801CBB0C_h974C[2][5] asm("D_801CBB0C");
extern u16 D_801CBB3C_h974C[2][5] asm("D_801CBB3C");
extern u16 D_801CBB50_h974C asm("D_801CBB50");
extern u16 D_801CB366_h974C asm("D_801CBB50+2");
s32 func_801C7508_h974C(SV_h96F0_h974C *, SV_h96F0_h974C *, CV_h96F0_h974C *, CV_h96F0_h974C *, u16, u16, s32, SV_h96F0_h974C *, CV_h96F0_h974C *, u16 *) asm("func_801C7508");
s32 func_801CAD74_h974C(void) asm("func_801CAD74");
#define CNT_h96F0_h974C D_801CB974_h974C[D_801CB97C_h974C]
#define EDGE_h96F0_h974C(pa, pb, ca, cb, uva, uvb) \
    D_801CBB50_h974C = uva; \
    D_801CBADC_h974C[D_801CB97C_h974C][CNT_h96F0_h974C] = pa; \
    D_801CB366_h974C = uvb; \
    D_801CBB3C_h974C[D_801CB97C_h974C][CNT_h96F0_h974C] = uva; \
    CNT_h96F0_h974C++; \
    if (func_801C7508_h974C(pa, pb, ca, cb, D_801CBB50_h974C, D_801CB366_h974C, y, &D_801CBA9C_h974C[D_801CB980_h974C], &D_801CBABC_h974C[D_801CB980_h974C], &D_801CBACC_h974C[D_801CB980_h974C])) { \
        D_801CBADC_h974C[D_801CB97C_h974C][CNT_h96F0_h974C] = &D_801CBA9C_h974C[D_801CB980_h974C]; \
        D_801CBB0C_h974C[D_801CB97C_h974C][CNT_h96F0_h974C] = &D_801CBABC_h974C[D_801CB980_h974C]; \
        D_801CBB3C_h974C[D_801CB97C_h974C][CNT_h96F0_h974C] = D_801CBACC_h974C[D_801CB980_h974C]; \
        CNT_h96F0_h974C++; \
        D_801CB97C_h974C = (D_801CB97C_h974C + 1) & 1; \
        D_801CBADC_h974C[D_801CB97C_h974C][CNT_h96F0_h974C] = &D_801CBA9C_h974C[D_801CB980_h974C]; \
        D_801CBB0C_h974C[D_801CB97C_h974C][CNT_h96F0_h974C] = &D_801CBABC_h974C[D_801CB980_h974C]; \
        D_801CBB3C_h974C[D_801CB97C_h974C][CNT_h96F0_h974C] = D_801CBACC_h974C[D_801CB980_h974C]; \
        D_801CB980_h974C++; \
        CNT_h96F0_h974C++; \
    }
/* Triangle version of func_801C9DD0: split at height D_801CB970 into the polygons above and below. */
s32 func_801C974C(SV_h96F0_h974C *v0, SV_h96F0_h974C *v1, SV_h96F0_h974C *v2, CV_h96F0_h974C *c0, CV_h96F0_h974C *c1, CV_h96F0_h974C *c2, u32 uv01, u16 uv2) {
    s32 y;

    D_801CB97C_h974C = 0;
    D_801CB974_h974C[1] = 0;
    y = D_801CB970_h974C;
    D_801CB974_h974C[0] = 0;
    D_801CB980_h974C = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        return 2;
    }
    EDGE_h96F0_h974C(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h96F0_h974C(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h96F0_h974C(v2, v0, c2, c0, uv2, uv01);
    return func_801CAD74_h974C();
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h9E2C;
typedef struct { u8 r, g, b, cd; } Col_h9E2C;
extern s32 D_801CB970_h9E2C asm("D_801CB970");
extern s32 D_801CB974_h9E2C[2] asm("D_801CB974");
extern s32 D_801CB97C_h9E2C asm("D_801CB97C");
extern s32 D_801CB980_h9E2C asm("D_801CB980");
extern SVec_h9E2C D_801CBA9C_h9E2C[4] asm("D_801CBA9C");
extern Col_h9E2C D_801CBABC_h9E2C[4] asm("D_801CBABC");
extern u16 D_801CBACC_h9E2C[8] asm("D_801CBACC");
extern SVec_h9E2C *D_801CBADC_h9E2C[2][5] asm("D_801CBADC");
extern Col_h9E2C *D_801CBB0C_h9E2C[2][5] asm("D_801CBB0C");
extern u16 D_801CBB3C_h9E2C[2][5] asm("D_801CBB3C");
extern u16 D_801CBB50_h9E2C asm("D_801CBB50");
extern u16 D_801CB226_h9E2C asm("D_801CBB50+2");
s32 func_801C7508_h9E2C(SVec_h9E2C *, SVec_h9E2C *, Col_h9E2C *, Col_h9E2C *, u16, u16, s32, SVec_h9E2C *, Col_h9E2C *,
                     u16 *) asm("func_801C7508");
s32 func_801CAD74_h9E2C(void) asm("func_801CAD74");
#define CNT_h9E2C D_801CB974_h9E2C[D_801CB97C_h9E2C]
#define EDGE_h9E2C(pa, pb, ca, cb, uva, uvb)                                                        \
    D_801CBB50_h9E2C = uva;                                                                    \
    D_801CBADC_h9E2C[D_801CB97C_h9E2C][CNT_h9E2C] = pa;                                                 \
    D_801CB226_h9E2C = uvb;                                                                    \
    D_801CBB3C_h9E2C[D_801CB97C_h9E2C][CNT_h9E2C] = uva;                                                \
    CNT_h9E2C++;                                                                                  \
    if (func_801C7508_h9E2C(pa, pb, ca, cb, D_801CBB50_h9E2C, D_801CB226_h9E2C, y,                 \
                         &D_801CBA9C_h9E2C[D_801CB980_h9E2C], &D_801CBABC_h9E2C[D_801CB980_h9E2C],         \
                         &D_801CBACC_h9E2C[D_801CB980_h9E2C])) {                                     \
        D_801CBADC_h9E2C[D_801CB97C_h9E2C][CNT_h9E2C] = &D_801CBA9C_h9E2C[D_801CB980_h9E2C];                  \
        D_801CBB0C_h9E2C[D_801CB97C_h9E2C][CNT_h9E2C] = &D_801CBABC_h9E2C[D_801CB980_h9E2C];                  \
        D_801CBB3C_h9E2C[D_801CB97C_h9E2C][CNT_h9E2C] = D_801CBACC_h9E2C[D_801CB980_h9E2C];                   \
        CNT_h9E2C++;                                                                              \
        D_801CB97C_h9E2C = (D_801CB97C_h9E2C + 1) & 1;                                               \
        D_801CBADC_h9E2C[D_801CB97C_h9E2C][CNT_h9E2C] = &D_801CBA9C_h9E2C[D_801CB980_h9E2C];                  \
        D_801CBB0C_h9E2C[D_801CB97C_h9E2C][CNT_h9E2C] = &D_801CBABC_h9E2C[D_801CB980_h9E2C];                  \
        D_801CBB3C_h9E2C[D_801CB97C_h9E2C][CNT_h9E2C] = D_801CBACC_h9E2C[D_801CB980_h9E2C];                   \
        D_801CB980_h9E2C++;                                                                       \
        CNT_h9E2C++;                                                                              \
    }
/* Splits quad v0 v1 v3 v2 at height D_801CB970 into the polygons above and below it (two vertex
   lists, switching list at each crossing). Returns 1 if the quad is wholly at or above the line,
   2 if wholly below. */
s32 func_801C9E2C(SVec_h9E2C *v0, SVec_h9E2C *v1, SVec_h9E2C *v2, SVec_h9E2C *v3, Col_h9E2C *c0, Col_h9E2C *c1,
                  Col_h9E2C *c2, Col_h9E2C *c3, u32 uv01, u32 uv23) {
    s32 y;

    D_801CB97C_h9E2C = 0;
    D_801CB974_h9E2C[1] = 0;
    y = D_801CB970_h9E2C;
    D_801CB974_h9E2C[0] = 0;
    D_801CB980_h9E2C = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        return 2;
    }
    EDGE_h9E2C(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h9E2C(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h9E2C(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h9E2C(v2, v0, c2, c0, uv23, uv01);
    return func_801CAD74_h9E2C();
}

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b707(s32) asm("func_80025114");
s32 rsin_d6_b707(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801CA714(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b707(angle) - d.vz * rsin_d6_b707(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b707(angle) + d.vz * rcos_d6_b707(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b707(angle) + d.vx * rcos_d6_b707(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b707(angle) - d.vx * rsin_d6_b707(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b707(angle) - d.vy * rsin_d6_b707(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b707(angle) + d.vy * rcos_d6_b707(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_hA9B0;
typedef struct {
    SVec_hA9B0 p0;
    SVec_hA9B0 p1;
    s32 vel[3];
    u8 pad1c[4];
    u16 uv0;
    u16 uv1;
    u16 tpage;
    u16 clut;
    s32 t;
    s32 tmax;
} Spark_hA9B0;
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
} PolyFT3_hA9B0;
extern s32 D_801CB984_hA9B0 asm("D_801CB984");
extern void *D_8007ED6C_hA9B0 asm("D_8007ED6C");
extern u32 *D_8007EE0C_hA9B0 asm("D_8007EE0C");
extern PolyFT3_hA9B0 *D_1F800014_hA9B0 asm("D_1F800014");
extern s32 D_800A1204_hA9B0 asm("D_800A1204");
void func_80033F20_hA9B0(Spark_hA9B0 *) asm("func_80033F20");
void func_801CA714_hA9B0(SVec_hA9B0 *, SVec_hA9B0 *, s32, s32) asm("func_801CA714");
void SetRotMatrix_hA9B0(void *) asm("SetRotMatrix");
void SetTransMatrix_hA9B0(void *) asm("SetTransMatrix");
void func_80011474_hA9B0(PolyFT3_hA9B0 *, s32) asm("func_80011474");
void AddPrim_hA9B0(void *, void *) asm("AddPrim");
#define gte_ldv3_hA9B0(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hA9B0() __asm__ volatile ("nop; nop; rtpt")
#define gte_avsz3_hA9B0() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hA9B0(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_ft3_hA9B0(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
/* Spark update and draw: steps the timer (forwards or backwards; the spark ends at either end),
   bends a small triangle around the segment midpoint, moves it along its velocity and draws it
   as a textured triangle that darkens with time. */
void func_801CA9B0(Spark_hA9B0 *sp) {
    SVec_hA9B0 v0;
    SVec_hA9B0 v1;
    SVec_hA9B0 v2;
    SVec_hA9B0 mid;
    u8 unused[0x10];
    s32 otz;
    s32 ang;
    s32 col;
    PolyFT3_hA9B0 *prim;

    if (D_801CB984_hA9B0 != 0) {
        if (--sp->t < 0) {
            func_80033F20_hA9B0(sp);
        }
    } else if (++sp->t >= sp->tmax) {
        func_80033F20_hA9B0(sp);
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
    func_801CA714_hA9B0(&v0, &mid, ang, 2);
    func_801CA714_hA9B0(&v1, &mid, ang, 2);
    func_801CA714_hA9B0(&v2, &mid, ang, 2);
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
    SetRotMatrix_hA9B0(D_8007ED6C_hA9B0);
    SetTransMatrix_hA9B0(D_8007ED6C_hA9B0);
    prim = D_1F800014_hA9B0;
    D_1F800014_hA9B0 = prim + 1;
    gte_ldv3_hA9B0(&v0, &v1, &v2);
    gte_rtpt_hA9B0();
    gte_stsxy3_ft3_hA9B0(prim);
    gte_avsz3_hA9B0();
    gte_stotz_hA9B0(&otz);
    *(u16 *)((u8 *)prim + 0x16) = sp->tpage;
    *(u16 *)((u8 *)prim + 0xE) = sp->clut;
    *(u16 *)((u8 *)prim + 0xC) = sp->uv0;
    *(u16 *)((u8 *)prim + 0x14) = sp->uv1;
    *(u16 *)((u8 *)prim + 0x1C) = sp->uv1;
    otz >>= D_800A1204_hA9B0;
    *(u8 *)((u8 *)prim + 0x3) = 7;
    *(u8 *)((u8 *)prim + 0x4) = col;
    *(u8 *)((u8 *)prim + 0x5) = col;
    *(u8 *)((u8 *)prim + 0x6) = col;
    *(u8 *)((u8 *)prim + 0x7) = 0x24;
    func_80011474_hA9B0(prim, 1);
    AddPrim_hA9B0(D_8007EE0C_hA9B0 + otz, prim);
}

typedef struct { s16 vx, vy, vz, pad; } SVec_hAD74;
typedef struct { s16 a, b; } Pair_hAD74;
typedef struct {
    SVec_hAD74 pos;
    SVec_hAD74 pos2;
    s32 dx, dy, dz;
    s32 pad1C;
    Pair_hAD74 uv;
    u16 attr;
    u16 clut;
    s32 timer;
    s32 delay;
} Spark_hAD74;
s32 rand_hAD74(void) asm("rand");
Spark_hAD74 *func_80033D80_hAD74(s32, void (*)()) asm("func_80033D80");
void func_801CA9B0_hAD74() asm("func_801CA9B0");
extern s32 D_801CB980_hAD74 asm("D_801CB980");
extern s32 D_801CB984_hAD74 asm("D_801CB984");
extern u16 D_801CBA2C_hAD74 asm("D_801CBA2C");
extern u16 D_801CBA2E_hAD74 asm("D_801CBA2E");
extern SVec_hAD74 D_801CBA9C_hAD74[2] asm("D_801CBA9C");
extern Pair_hAD74 D_801CBACC_hAD74 asm("D_801CBACC");
/* Spawn one spark task (once the effect is past stage 1) with a random X/Z drift. */
void func_801CAD74(void) {
    Spark_hAD74 *s;

    if (D_801CB980_hAD74 >= 2) {
        s = func_80033D80_hAD74(0x30, func_801CA9B0_hAD74);
        if (s != NULL) {
            s->timer = 0;
            s->pos = D_801CBA9C_hAD74[0];
            s->pos2 = D_801CBA9C_hAD74[1];
            s->uv.a = D_801CBACC_hAD74.a;
            s->uv.b = D_801CBACC_hAD74.b;
            s->attr = (D_801CBA2C_hAD74 & 0xFF9F) | 0x20;
            s->clut = D_801CBA2E_hAD74;
            s->dx = (rand_hAD74() % 3 - 1) * 3;
            s->dy = -1;
            s->dz = (rand_hAD74() % 3 - 1) * 3;
            if (D_801CB984_hAD74 != 0) {
                s->timer = 10;
                s->delay = 0;
            } else {
                s->timer = 0;
                s->delay = 10;
            }
        }
    }
}

typedef struct { s32 v[4]; } B16_hAEE0;
typedef struct { u8 v[8]; } B8_hAEE0;
typedef struct { u8 p[0x84]; B16_hAEE0 m84; u8 p1[0x10]; B8_hAEE0 mA4; } Mo_hAEE0;
typedef struct { s32 w0, w4; } Bf_hAEE0;
typedef struct { Mo_hAEE0 *q; } Mp_hAEE0;
extern void func_801CAEE0_hAEE0(s32) asm("func_801CAEE0");
extern void func_8004582C_hAEE0(s32) asm("func_8004582C");
extern s32 func_80044924_hAEE0(s32) asm("func_80044924");
extern Bf_hAEE0 *func_8003D8F4_hAEE0(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hAEE0(s32, Bf_hAEE0 *, s32) asm("func_80045F14");
extern void func_80044EE0_hAEE0(s32) asm("func_80044EE0");
extern void func_8003332C_hAEE0(Bf_hAEE0 *, s32, s32, s32, s32, s32, s32) asm("func_8003332C");
extern void func_8003D504_hAEE0(Bf_hAEE0 *) asm("func_8003D504");
extern Bf_hAEE0 *D_801CBB9C_hAEE0 asm("D_801CBB9C");
extern Mp_hAEE0 D_801CBB98_hAEE0 asm("D_801CBB98");
extern Mp_hAEE0 D_801CBB5C_hAEE0 asm("D_801CBB5C");
extern void func_80094C38_hAEE0(Bf_hAEE0 *) asm("func_80094C38");
extern Mo_hAEE0 *func_800954BC_hAEE0(Bf_hAEE0 *, s32) asm("func_800954BC");
extern void func_800961E4_hAEE0(Mo_hAEE0 *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_hAEE0(Mo_hAEE0 *, s32, s32) asm("func_80096238");
extern void func_80096354_hAEE0(Mo_hAEE0 *, s32) asm("func_80096354");
extern void func_80096120_hAEE0(Mo_hAEE0 *) asm("func_80096120");
extern void func_800961A4_hAEE0(Mo_hAEE0 *, s32) asm("func_800961A4");
extern void func_8009635C_hAEE0(Mo_hAEE0 *, s32, s32) asm("func_8009635C");
extern void func_80094140_hAEE0(Mo_hAEE0 *) asm("func_80094140");
extern void func_80094318_hAEE0(Mo_hAEE0 *) asm("func_80094318");
extern void func_80096888_hAEE0(Mo_hAEE0 *) asm("func_80096888");
extern void func_8009789C_hAEE0(Mo_hAEE0 *, s32, s32 *) asm("func_8009789C");
extern s32 D_801CBA24_hAEE0 asm("D_801CBA24");
extern s32 D_801CBB94_hAEE0 asm("D_801CBB94");
void func_801CAEE0_hAEE0(s32 n)
{
  Mo_hAEE0 **new_var;
  s32 v[4];
  s32 k;
  Bf_hAEE0 *b;
  func_8004582C_hAEE0(0xE);
  k = n << 1;
  k += n;
  k += 2;
  b = func_8003D8F4_hAEE0(func_80044924_hAEE0(k), 1, 6);
  func_80045F14_hAEE0(k, b, 0);
  func_80044EE0_hAEE0(0);
  if (n >= 0x40)
  {
    func_8003332C_hAEE0(b, 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
  }
  else
  {
    func_8003332C_hAEE0((Bf_hAEE0 *) (b->w4 + ((s32) b)), 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
  }
  func_8003D504_hAEE0(b);
  k = n << 1;
  k += n;
  k += 3;
  D_801CBB9C_hAEE0 = func_8003D8F4_hAEE0(func_80044924_hAEE0(k), 1, 6);
  func_80045F14_hAEE0(k, D_801CBB9C_hAEE0, 0);
  func_80044EE0_hAEE0(0);
  func_80094C38_hAEE0(D_801CBB9C_hAEE0);
  new_var = &D_801CBB98_hAEE0.q;
  func_800961E4_hAEE0(D_801CBB98_hAEE0.q = func_800954BC_hAEE0(D_801CBB9C_hAEE0, 1), 1, 0, 0x1C0, 0x100);
  func_80096238_hAEE0(*new_var, 0x100, 0xEA);
  func_80096354_hAEE0(*new_var, 0x40);
  func_80096120_hAEE0(*new_var);
  func_800961A4_hAEE0(*new_var, 0x200);
  func_8009635C_hAEE0(D_801CBB98_hAEE0.q, 0xD, 0);
  func_80094140_hAEE0(D_801CBB98_hAEE0.q);
  func_80094318_hAEE0(D_801CBB98_hAEE0.q);
  func_80096888_hAEE0(D_801CBB98_hAEE0.q);
  func_8009789C_hAEE0(*new_var, 0xE, (D_801CBB98_hAEE0.q->m84 = D_801CBB5C_hAEE0.q->m84, D_801CBB98_hAEE0.q->mA4 = D_801CBB5C_hAEE0.q->mA4, v));
  D_801CBA24_hAEE0 = 1;
  D_801CBB94_hAEE0 = -v[1];
}

s32 func_8003D504_b136(s32) asm("func_8003D504");
s32 func_80095578_b136(s32) asm("func_80095578");
extern s32 D_801CBA24_b136 asm("D_801CBA24");
extern s32 D_801CBB98_b136 asm("D_801CBB98");
extern s32 D_801CBB9C_b136 asm("D_801CBB9C");

void func_801CB128(void) {
    if (D_801CBA24_b136 != 0) {
        func_80095578_b136(D_801CBB98_b136);
        func_8003D504_b136(D_801CBB9C_b136);
    }
    D_801CBA24_b136 = 0;
}

/* near-twin of func_801CAE84 (0 immediates changed) */
extern s32 D_801CB22C_b0_1CBA14_b704 asm("D_801CBA14");
extern s32 D_801CB230_b0_1CBA18_b704 asm("D_801CBA18");
extern s32 D_801CB234_b0_1CBA1C_b704 asm("D_801CBA1C");
/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CB178(u8 *arg) {
    s32 v;

    D_801CB22C_b0_1CBA14_b704 = 0x180;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0_1CBA18_b704 = 0;
    D_801CB234_b0_1CBA1C_b704 = v;
}

/* near-twin of func_801CAE84 (1 immediates changed) */
extern s32 D_801CB22C_b0_1CBA14_b705 asm("D_801CBA14");
extern s32 D_801CB230_b0_1CBA18_b705 asm("D_801CBA18");
extern s32 D_801CB234_b0_1CBA1C_b705 asm("D_801CBA1C");
/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801CB19C(u8 *arg) {
    s32 v;

    D_801CB22C_b0_1CBA14_b705 = 0x181;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0_1CBA18_b705 = 0;
    D_801CB234_b0_1CBA1C_b705 = v;
}

/* twin of func_8003DD14 */
void f_3D504_t_0BA100(void) asm("func_800BA100");
void func_801CB1C0(void) {
    f_3D504_t_0BA100();
}

s32 func_800961A4_b137(s32, s32) asm("func_800961A4");
s32 func_800BA14C_b137() asm("func_800BA14C");
s32 func_801CB128_b137() asm("func_801CB128");
extern s32 D_801CBA14_b137 asm("D_801CBA14");
extern s32 D_801CBB5C_b137 asm("D_801CBB5C");

void func_801CB1E0(void) {
    func_801CB128_b137();
    func_800961A4_b137(D_801CBB5C_b137, 1);
    func_800BA14C_b137();
    D_801CBA14_b137 = 0;
}

typedef struct { s32 x, y, z, w; } Vc_hB21C;
typedef struct { s16 x, y, z, w; } Sv_hB21C;
typedef struct { s32 w0, w4; } Bf_hB21C;
typedef struct { s32 w0, w4; Bf_hB21C *w8; } Hn_hB21C;
typedef struct { u8 p[0x84]; Vc_hB21C v84; u8 p1[0x10]; Sv_hB21C vA4; } Mo_hB21C;
typedef struct { Mo_hB21C *q; } Mp_hB21C;
extern Mp_hB21C D_801CBB98_hB21C asm("D_801CBB98");
extern Mp_hB21C D_801CBB5C_hB21C asm("D_801CBB5C");
extern s32 D_801CBB94_hB21C asm("D_801CBB94");
extern s32 D_801CBA24_hB21C asm("D_801CBA24");
extern Bf_hB21C *D_801CBB9C_hB21C asm("D_801CBB9C");
extern char D_801CB920_hB21C[] asm("D_801CB920");
extern void DrawSync_hB21C(s32) asm("DrawSync");
extern s32 func_80044DD4_hB21C(void) asm("func_80044DD4");
extern void func_8003332C_hB21C(Bf_hB21C *, s32, s32, s32, s32, s32, s32) asm("func_8003332C");
extern void func_8003D504_hB21C(Bf_hB21C *) asm("func_8003D504");
extern void func_8004582C_hB21C(s32) asm("func_8004582C");
extern s32 func_80044924_hB21C(s32) asm("func_80044924");
extern void func_8003DB78_hB21C(char *) asm("func_8003DB78");
extern Bf_hB21C *func_8003D8F4_hB21C(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hB21C(s32, Bf_hB21C *, s32) asm("func_80045F14");
extern void func_80094C38_hB21C(Bf_hB21C *) asm("func_80094C38");
extern Mo_hB21C *func_800954BC_hB21C(Bf_hB21C *, s32) asm("func_800954BC");
extern void func_800961E4_hB21C(Mo_hB21C *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_hB21C(Mo_hB21C *, s32, s32) asm("func_80096238");
extern void func_80096354_hB21C(Mo_hB21C *, s32) asm("func_80096354");
extern void func_80096120_hB21C(Mo_hB21C *) asm("func_80096120");
extern void func_800961A4_hB21C(Mo_hB21C *, s32) asm("func_800961A4");
extern void func_8009635C_hB21C(Mo_hB21C *, s32, s32) asm("func_8009635C");
extern void func_80096888_hB21C(Mo_hB21C *) asm("func_80096888");
extern void func_80094140_hB21C(Mo_hB21C *) asm("func_80094140");
extern void func_80094318_hB21C(Mo_hB21C *) asm("func_80094318");
extern void func_8009789C_hB21C(Mo_hB21C *, s32, Vc_hB21C *) asm("func_8009789C");
extern void func_8002E5B8_hB21C(void) asm("func_8002E5B8");
extern void func_80033F20_hB21C(Hn_hB21C *) asm("func_80033F20");
extern void func_8002B434_hB21C(void) asm("func_8002B434");
void func_801CB21C(Hn_hB21C *p) {
    Vc_hB21C v;
    s32 n;
    Mo_hB21C **nv;

    if (func_80044DD4_hB21C() == 0) {
        if (p->w4 == 0) {
            if (p->w0 >= 0x40) {
                func_8003332C_hB21C(p->w8, 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
            } else {
                func_8003332C_hB21C((Bf_hB21C *)(p->w8->w4 + (s32)p->w8), 1, 0x1C0, 0x100, 1, 0x100, 0xEA);
            }
            DrawSync_hB21C(0);
            func_8003D504_hB21C(p->w8);
            p->w4++;
            func_8004582C_hB21C(0xE);
            n = func_80044924_hB21C(p->w0 * 3 + 3);
            func_8003DB78_hB21C(D_801CB920_hB21C);
            p->w8 = func_8003D8F4_hB21C(n, 1, 6);
            func_80045F14_hB21C(p->w0 * 3 + 3, p->w8, 0);
        } else {
            func_80094C38_hB21C(p->w8);
            func_800961E4_hB21C(D_801CBB98_hB21C.q = func_800954BC_hB21C(p->w8, 1), 1, 0, 0x1C0, 0x100);
            nv = &D_801CBB98_hB21C.q;
            func_80096238_hB21C(D_801CBB98_hB21C.q, 0x100, 0xEA);
            func_80096354_hB21C(D_801CBB98_hB21C.q, 0x40);
            func_80096120_hB21C(D_801CBB98_hB21C.q);
            func_800961A4_hB21C(D_801CBB98_hB21C.q, 0x200);
            func_8009635C_hB21C(D_801CBB98_hB21C.q, 0xD, 0);
            func_80096888_hB21C(D_801CBB98_hB21C.q);
            func_80094140_hB21C(D_801CBB98_hB21C.q);
            func_80094318_hB21C(D_801CBB98_hB21C.q);
            func_8009789C_hB21C(*nv, 0xE, (D_801CBB98_hB21C.q->v84 = D_801CBB5C_hB21C.q->v84, D_801CBB98_hB21C.q->vA4 = D_801CBB5C_hB21C.q->vA4, &v));
            D_801CBB94_hB21C = -v.y;
            func_8002E5B8_hB21C();
            D_801CBA24_hB21C = 1;
            D_801CBB9C_hB21C = p->w8;
            func_80033F20_hB21C(p);
            func_8002B434_hB21C();
        }
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_hB49C;
typedef struct { Kz_hB49C *m; s16 h4, h6, h8, hA, hC, hE; } Ac_hB49C;
typedef struct { s32 w0, w4, w8; } El_hB49C;
typedef struct { u8 p[0x12]; s16 h12; } Tg_hB49C;
typedef struct { s32 w0, w4; void *w8; } Tk_hB49C;
typedef struct { s32 x, y, z, w; } V4_hB49C;
extern s32 D_801CBA00_hB49C asm("D_801CBA00");
extern Tg_hB49C *D_801CBB8C_hB49C asm("D_801CBB8C");
extern El_hB49C *func_8004208C_hB49C(El_hB49C *, s32, s32) asm("func_8004208C");
extern Tg_hB49C *func_80041F6C_hB49C(El_hB49C *) asm("func_80041F6C");
extern Kz_hB49C *D_801CBB5C_hB49C[] asm("D_801CBB5C");
extern Ac_hB49C *D_801CBB84_hB49C asm("D_801CBB84");
extern Ac_hB49C *func_8003099C_hB49C(s32) asm("func_8003099C");
extern s32 D_801CBA08_hB49C asm("D_801CBA08");
extern void func_80094140_hB49C(Kz_hB49C *) asm("func_80094140");
extern void func_80094318_hB49C(Kz_hB49C *) asm("func_80094318");
extern void func_8009789C_hB49C(Kz_hB49C *, s32, V4_hB49C *) asm("func_8009789C");
extern s32 D_801CBB90_hB49C asm("D_801CBB90");
extern void func_801CB21C_hB49C() asm("func_801CB21C");
extern void func_8002C9C0_hB49C(void *) asm("func_8002C9C0");
extern Tk_hB49C *func_8003C630_hB49C(s32, void *) asm("func_8003C630");
extern u16 *func_80030968_hB49C() asm("func_80030968");
extern void func_8004582C_hB49C(s32) asm("func_8004582C");
extern void func_8002B41C_hB49C() asm("func_8002B41C");
extern s32 func_80044924_hB49C(s32) asm("func_80044924");
extern u8 D_801CB92C_hB49C[] asm("D_801CB92C");
extern u8 D_801CB988_hB49C[] asm("D_801CB988");
extern void func_8003DB78_hB49C(void *) asm("func_8003DB78");
extern void *func_8003D8F4_hB49C(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hB49C(s32, void *, s32) asm("func_80045F14");
extern s32 D_801CBA0C_hB49C asm("D_801CBA0C");
extern void func_80029C68_hB49C(void *) asm("func_80029C68");
void func_801CB49C(void) {
    V4_hB49C v;
    El_hB49C *e;
    Tk_hB49C *t;
    s32 i, n;
    s32 unused[2];

    D_801CBA00_hB49C = 0;
    e = 0;
    while ((e = func_8004208C_hB49C(e, 0x13, 0)) != 0) {
        D_801CBB8C_hB49C = func_80041F6C_hB49C(e);
        D_801CBB8C_hB49C->h12 = 0;
    }
    for (i = 0; i < 1; i++) {
        D_801CBB84_hB49C = func_8003099C_hB49C(i);
        D_801CBB5C_hB49C[i] = D_801CBB84_hB49C->m;
    }
    D_801CBA08_hB49C = i;
    func_80094140_hB49C(D_801CBB5C_hB49C[0]);
    func_80094318_hB49C(D_801CBB5C_hB49C[0]);
    func_8009789C_hB49C(D_801CBB5C_hB49C[0], 0xE, &v);
    D_801CBB90_hB49C = -v.y;
    func_8002C9C0_hB49C(func_801CB21C_hB49C);
    t = func_8003C630_hB49C(0xC, func_801CB21C_hB49C);
    t->w4 = 0;
    t->w0 = func_80030968_hB49C()[1] & 0x7FFF;
    func_8004582C_hB49C(0xE);
    func_8002B41C_hB49C();
    n = func_80044924_hB49C(t->w0 * 3 + 2);
    func_8003DB78_hB49C(D_801CB92C_hB49C);
    t->w8 = func_8003D8F4_hB49C(n, 1, 6);
    func_80045F14_hB49C(t->w0 * 3 + 2, t->w8, 0);
    D_801CBA0C_hB49C = 0;
    func_80029C68_hB49C(D_801CB988_hB49C);
}

typedef struct { s32 v[8]; } B32_hB624;
extern void func_801CB624_hB624(void) asm("func_801CB624");
extern const B32_hB624 D_801CB938_hB624 asm("D_801CB938");
extern s32 D_8007ED6C_hB624 asm("D_8007ED6C");
extern s16 D_1F800010_hB624 asm("D_1F800010");
extern s32 D_801CBA28_hB624 asm("D_801CBA28");
extern void func_801C5F10_hB624(s32, s32) asm("func_801C5F10");
extern s32 D_801CBA14_hB624 asm("D_801CBA14");
extern s32 D_801CBA18_hB624 asm("D_801CBA18");
extern s32 D_801CBB90_hB624 asm("D_801CBB90");
extern s32 D_801CBB94_hB624 asm("D_801CBB94");
extern s32 D_801CBA1C_hB624 asm("D_801CBA1C");
extern s32 D_801CBA00_hB624 asm("D_801CBA00");
extern void func_801C5F64_hB624(s32, s32) asm("func_801C5F64");
extern s32 D_801CBB5C_hB624 asm("D_801CBB5C");
extern s32 D_801CBB98_hB624 asm("D_801CBB98");
extern void func_800961A4_hB624(s32, s32) asm("func_800961A4");
extern s32 D_800A1274_hB624 asm("D_800A1274");
extern s32 D_800A1258_hB624 asm("D_800A1258");
extern void func_80096354_hB624(s32, s32) asm("func_80096354");
extern void func_80096888_hB624(s32) asm("func_80096888");
extern void func_801C5F7C_hB624(s32) asm("func_801C5F7C");
extern void func_801C5F88_hB624(s32, s32) asm("func_801C5F88");
extern s32 D_8007EE0C_hB624 asm("D_8007EE0C");
extern void func_801C8D44_hB624(s32, s32) asm("func_801C8D44");
extern void func_80096190_hB624(s32, s32) asm("func_80096190");
void func_801CB624_hB624(void) {
    B32_hB624 m = D_801CB938_hB624;
    s32 t;

    D_801CBA28_hB624 += D_1F800010_hB624;
    func_801C5F10_hB624(0, D_8007ED6C_hB624);
    func_801C5F10_hB624(1, D_8007ED6C_hB624);
    switch (D_801CBA14_hB624) {
    case 0x180:
        D_801CBA18_hB624 += D_1F800010_hB624;
        D_801CBA00_hB624 = D_801CBA18_hB624 * D_801CBB90_hB624 / D_801CBA1C_hB624;
        func_801C5F64_hB624(0, 1);
        func_801C5F64_hB624(1, 0);
        func_800961A4_hB624(D_801CBB5C_hB624, 1);
        D_800A1274_hB624 = D_8007ED6C_hB624;
        func_80096354_hB624(D_801CBB5C_hB624, 0);
        func_80096888_hB624(D_801CBB5C_hB624);
        t = D_801CBB90_hB624;
        D_800A1258_hB624 = 0;
        func_801C5F7C_hB624(D_801CBA00_hB624 - t);
        func_801C5F88_hB624(D_801CBB5C_hB624, D_8007EE0C_hB624);
        func_801C8D44_hB624(D_801CBB5C_hB624, 0);
        func_80096190_hB624(D_801CBB5C_hB624, 1);
        break;
    case 0x181:
        D_801CBA18_hB624 += D_1F800010_hB624;
        D_801CBA00_hB624 = D_801CBA18_hB624 * D_801CBB94_hB624 / D_801CBA1C_hB624;
        func_801C5F64_hB624(0, 1);
        func_801C5F64_hB624(1, 0);
        func_80096190_hB624(D_801CBB5C_hB624, 1);
        D_800A1274_hB624 = D_8007ED6C_hB624;
        func_80096354_hB624(D_801CBB98_hB624, 0);
        func_80096888_hB624(D_801CBB98_hB624);
        D_800A1258_hB624 = 0;
        func_801C5F7C_hB624(100 - D_801CBA00_hB624);
        func_801C5F88_hB624(D_801CBB98_hB624, D_8007EE0C_hB624);
        func_801C5F7C_hB624(-D_801CBA00_hB624);
        func_801C8D44_hB624(D_801CBB98_hB624, 1);
        break;
    }
}

s32 func_80029C94_b138(s32 *) asm("func_80029C94");
extern s32 D_800A125C_b138 asm("D_800A125C");
extern s32 D_800D9B1C_b138 asm("D_800D9B1C");
extern s32 D_801CB988_b138 asm("D_801CB988");

void func_801CB8A0(void) {
    D_800D9B1C_b138 = D_800A125C_b138;
    func_80029C94_b138(&D_801CB988_b138);
}
