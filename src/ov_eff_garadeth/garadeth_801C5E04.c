#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b708(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C5F98_b708(void) asm("func_801C5F98");
void func_801CAEC8_b0_b0_1C5EF8_b708(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F50_b708(s32) asm("func_801C5F50");
void func_801CB0C0_b0_b0_1C5F74_b708(s32) asm("func_801C5F74");
void func_801CB134_b0_b0_1C608C_b708(void) asm("func_801C608C");
void func_801CB4CC_b0_b0_1C6220_b708(void) asm("func_801C6220");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C5F98_b708();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b708(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F50_b708(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C5F74_b708(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C608C_b708();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C6220_b708();
        ret = func_8002CEB4_b0_b0_b708(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b708(mode, arg1);
        break;
    }
    return ret;
}

extern s32 D_801C77D8_h5EF8 asm("D_801C77D8");
extern s32 D_801C77DC_h5EF8 asm("D_801C77DC");
extern s32 D_801C77E0_h5EF8 asm("D_801C77E0");
extern s32 D_801C7A1C_h5EF8 asm("D_801C7A1C");
extern s32 *D_801C77EC_h5EF8 asm("D_801C77EC");
s32 *func_8003099C_h5EF8(s32) asm("func_8003099C");
void func_80096190_h5EF8(s32, s32) asm("func_80096190");
void func_801C5EF8(s16 *a0) {
    s32 *p;
    s32 q;

    D_801C77D8_h5EF8 = 0x180;
    D_801C77DC_h5EF8 = 0;
    D_801C77E0_h5EF8 = a0[2];
    p = func_8003099C_h5EF8(0);
    q = *p;
    D_801C77EC_h5EF8 = p;
    func_80096190_h5EF8(q, 2);
    D_801C7A1C_h5EF8 = 0;
}

extern s32 D_801C7A0C_b122 asm("D_801C7A0C");
extern s32 D_801C7A14_b122 asm("D_801C7A14");
extern s32 D_801C7A1C_b122 asm("D_801C7A1C");

void func_801C5F50(u8 *arg0) {
    D_801C7A0C_b122 = 0;
    D_801C7A1C_b122 = 1;
    D_801C7A14_b122 = (s32) *(s16 *)(arg0 + 8);
}

extern s32 D_801C7A10_b123 asm("D_801C7A10");
extern s32 D_801C7A18_b123 asm("D_801C7A18");
extern s32 D_801C7A1C_b123 asm("D_801C7A1C");

void func_801C5F74(u8 *arg0) {
    D_801C7A10_b123 = 0;
    D_801C7A1C_b123 = 2;
    D_801C7A18_b123 = (s32) *(s16 *)(arg0 + 8);
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5F98;
typedef struct { Kz_h5F98 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5F98;
typedef struct { s16 x, y, w, h; } Rc_h5F98;
typedef struct { s32 x, y, z; } V3_h5F98;
extern Ac_h5F98 *D_801C77EC_h5F98 asm("D_801C77EC");
extern V3_h5F98 D_801C7A28_h5F98 asm("D_801C7A28");
extern u16 D_801C77F8_h5F98[] asm("D_801C77F8");
extern u8 D_801C7774_h5F98[] asm("D_801C7774");
extern Ac_h5F98 *func_8003099C_h5F98(s32) asm("func_8003099C");
extern void func_800961A4_h5F98(Kz_h5F98 *, s32) asm("func_800961A4");
extern void LoadImage_h5F98(Rc_h5F98 *, u16 *) asm("LoadImage");
extern void DrawSync_h5F98(s32) asm("DrawSync");
extern void func_80029C68_h5F98(void *) asm("func_80029C68");
extern void func_8002E5B8_h5F98() asm("func_8002E5B8");
void func_801C5F98(void) {
    Rc_h5F98 r;
    Kz_h5F98 *k;
    u16 w;
    s32 i;

    D_801C77EC_h5F98 = func_8003099C_h5F98(0);
    k = D_801C77EC_h5F98->m;
    D_801C7A28_h5F98.x = k->x84 >> 12;
    D_801C7A28_h5F98.y = k->y84 >> 12;
    D_801C7A28_h5F98.z = k->z84 >> 12;
    func_800961A4_h5F98(k, 0x40);
    w = 0xFFFF;
    for (i = 0xFF; i >= 0; i--) {
        D_801C77F8_h5F98[i] = w;
    }
    r.x = 0x100;
    r.y = 0xEC;
    r.w = 0x100;
    r.h = 1;
    LoadImage_h5F98(&r, D_801C77F8_h5F98);
    DrawSync_h5F98(0);
    r.y++;
    LoadImage_h5F98(&r, D_801C77F8_h5F98);
    DrawSync_h5F98(0);
    func_80029C68_h5F98(D_801C7774_h5F98);
    func_8002E5B8_h5F98();
}

extern s16 D_1F800010_q3 asm("D_1F800010");
extern s32 D_801C77D4_q3 asm("D_801C77D4");
extern s32 D_801C77D8_q3 asm("D_801C77D8");
extern s32 D_801C77DC_q3 asm("D_801C77DC");
extern s32 D_801C77E0_q3 asm("D_801C77E0");
extern u8 **D_801C77EC_q3 asm("D_801C77EC");
extern s32 D_801C7A0C_q3 asm("D_801C7A0C");
extern s32 D_801C7A10_q3 asm("D_801C7A10");
extern s32 D_801C7A14_q3 asm("D_801C7A14");
extern s32 D_801C7A18_q3 asm("D_801C7A18");
extern s32 D_801C7A1C_q3 asm("D_801C7A1C");
extern s32 D_800A1258_q3 asm("D_800A1258");
extern s32 D_800A1274_q3 asm("D_800A1274");
extern s32 D_8007ED6C_q3 asm("D_8007ED6C");
extern s32 D_8007EE0C_q3 asm("D_8007EE0C");
u8 **func_8003099C_q3(s32) asm("func_8003099C");
void func_800961A4_q3(u8 *, s32) asm("func_800961A4");
void func_80096888_q3(u8 *) asm("func_80096888");
void func_80094140_q3(u8 *) asm("func_80094140");
void func_80094318_q3(u8 *) asm("func_80094318");
void func_800961C8_q3(u8 *, s32) asm("func_800961C8");
void func_801C634C_q3(u8 *, s32) asm("func_801C634C");
void func_80096190_q3(u8 *, s32) asm("func_80096190");

/* Per-frame update: advances the timer, moves the actor along the active axis and draws it twice,
   the second time with the effect CLUT. */
void func_801C608C(void) {
    u8 **h;
    u8 *obj;
    u16 clut;
    u8 unused[8];

    D_801C77D4_q3 += D_1F800010_q3;
    h = func_8003099C_q3(0);
    D_801C77EC_q3 = h;
    obj = *h;
    if (D_801C77D8_q3 == 0x180) {
        D_801C77DC_q3 += D_1F800010_q3;
        if (D_801C77E0_q3 < D_801C77DC_q3) {
            D_801C77D8_q3 = 0;
            func_800961A4_q3(obj, 2);
            return;
        }
        if (D_801C7A1C_q3 == 1) {
            D_801C7A0C_q3 -= D_801C7A14_q3 * D_1F800010_q3;
        } else if (D_801C7A1C_q3 == 2) {
            D_801C7A10_q3 += D_801C7A18_q3 * D_1F800010_q3;
        }
        func_800961A4_q3(obj, 1);
        D_800A1258_q3 = 0;
        D_800A1274_q3 = D_8007ED6C_q3;
        func_80096888_q3(obj);
        func_80094140_q3(obj);
        func_80094318_q3(obj);
        func_800961C8_q3(obj, 1);
        func_801C634C_q3(obj, D_8007EE0C_q3);
        clut = *(u16 *)(obj + 0x76);
        *(u16 *)(obj + 0x76) = 0x3B10;
        func_800961C8_q3(obj, 2);
        func_801C634C_q3(obj, D_8007EE0C_q3);
        *(u16 *)(obj + 0x76) = clut;
        func_80096190_q3(obj, 1);
    }
}

s32 func_80029C94_b124(s32 *) asm("func_80029C94");
u8 **func_8003099C_b124(s32) asm("func_8003099C");
s32 func_8009635C_b124(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7774_b124 asm("D_801C7774");
extern u8 **D_801C77EC_b124 asm("D_801C77EC");

void func_801C6220(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b124(0);
    temp_s0 = *temp_v0;
    D_801C77EC_b124 = temp_v0;
    func_8009635C_b124(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b124(&D_801C7774_b124);
}

/* near-twin of func_801C6298 (0 immediates changed) */
extern s32 D_801C7808_w4_1C77D8_b708 asm("D_801C77D8");
extern s32 D_801C7A3C_w4_1C7A0C_b708 asm("D_801C7A0C");
extern s32 D_801C7A40_w4_1C7A10_b708 asm("D_801C7A10");
extern s32 D_801C7A4C_w4_1C7A1C_b708 asm("D_801C7A1C");
extern s32 D_801C7A60_w4_1C7A30_b708 asm("D_801C7A30");
/* Vertex colour for the effect: full brightness unless effect 0x180 hides vertices above the
   current height, or (in phase 2) within a band around the sweep position. */
void func_801C6274(s16 *pos, u8 *out, u8 *in) {
    u8 unused[8];
    s32 scale;
    s32 sweep, z, band, d;

    scale = 0x80;
    if (D_801C7808_w4_1C77D8_b708 == 0x180) {
        scale = (pos[1] <= D_801C7A3C_w4_1C7A0C_b708) << 7;
        if (D_801C7A4C_w4_1C7A1C_b708 == 2) {
            sweep = D_801C7A60_w4_1C7A30_b708;
            z = pos[2];
            band = D_801C7A40_w4_1C7A10_b708;
            d = sweep - z;
            if ((d < 0 ? z - sweep : d) < band) {
                scale = 0;
            }
        }
    }
    out[0] = (scale * in[0]) >> 7;
    out[1] = (scale * in[1]) >> 7;
    out[2] = (scale * in[2]) >> 7;
}

/* twin of func_801C6370 */
s32 SetRotMatrix_b16_b22(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b16_b22(s32) asm("SetTransMatrix");
s32 func_80020E94_b16_b22(s32, s32, s32) asm("func_80020E94");
s32 func_80097918_b16_b22(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b16_b22(s32, s32) asm("func_800AB82C");
s32 func_801C63FC_b16_1C63D8_b22(s32, s32) asm("func_801C63D8");
extern s32 D_800A123C_b16_b22 asm("D_800A123C");
extern s32 D_800A1240_b16_b22 asm("D_800A1240");
extern s32 D_800A1274_b16_b22 asm("D_800A1274");
void func_801C634C(s32 arg0, s32 arg1)
{
  func_80097918_b16_b22(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
  func_800AB82C_b16_b22(arg0, arg1);
  func_80020E94_b16_b22(arg0, D_800A123C_b16_b22, D_800A1240_b16_b22);
  SetRotMatrix_b16_b22(D_800A1274_b16_b22);
  SetTransMatrix_b16_b22(D_800A1274_b16_b22);
  func_801C63FC_b16_1C63D8_b22(arg0, arg1);
}

typedef struct { u8 r, g, b, cd; } Col_h63FC_h63D8;
extern s32 D_801C7A44_h63D8 asm("D_801C7A44");
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h63FC_h63D8 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h63FC_h63D8;
extern s32 D_800A123C_h63D8 asm("D_800A123C");
extern s32 D_800A1240_h63D8 asm("D_800A1240");
extern s32 D_801C7A44_h63D8 asm("D_801C7A44");
extern u16 D_801C7A38_h63D8 asm("D_801C7A38");
extern u16 D_801C7A3A_h63D8 asm("D_801C7A3A");
extern Col_h63FC_h63D8 D_801C7A3C_h63D8 asm("D_801C7A3C");
void func_8009583C_h63D8(Obj_h63FC_h63D8 *, s32, void *) asm("func_8009583C");
void func_801C6690_h63D8(s32, s32, s32, s32) asm("func_801C6690");
void func_801C6E1C_h63D8(s32, s32, s32, s32) asm("func_801C6E1C");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C63D8(Obj_h63FC_h63D8 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;

    D_801C7A44_h63D8 = arg1;
    m0 = D_800A123C_h63D8;
    nparts = *obj->model[1];
    m1 = D_800A1240_h63D8;
    for (i = 0; i < nparts; i++) {
        D_801C7A3C_h63D8 = obj->cols[i];
        D_801C7A3C_h63D8.r = D_801C7A3C_h63D8.r * obj->r / 128;
        D_801C7A3C_h63D8.g = D_801C7A3C_h63D8.g * obj->g / 128;
        D_801C7A3C_h63D8.b = D_801C7A3C_h63D8.b * obj->b / 128;
        D_801C7A3A_h63D8 = obj->clut;
        D_801C7A38_h63D8 = obj->tpage;
        if (!(obj->flags & 2)) {
            D_801C7A38_h63D8 &= 0xFF9F;
            D_801C7A38_h63D8 |= (D_801C7A3C_h63D8.cd & 0xC) << 3;
        }
        D_801C7A3C_h63D8.cd &= 0xF2;
        if (obj->flags & 2) {
            D_801C7A3C_h63D8.cd |= 2;
        }
        if (obj->flags & 0x20) {
            D_801C7A3C_h63D8.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C7A3C_h63D8.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C7A3C_h63D8.cd |= 0x80;
        }
        func_8009583C_h63D8(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C7A3C_h63D8.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6690_h63D8(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C6E1C_h63D8(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6690;
typedef struct { u8 r, g, b, cd; } Col_h6690;
typedef struct { s32 col; u32 a; u32 b; } Prim_h6690;
extern u16 D_801C7A42_h6690 asm("D_801C7A42");
extern u16 D_801C7A40_h6690 asm("D_801C7A40");
void func_801C69C0_h6690(SVec_h6690 *, SVec_h6690 *, SVec_h6690 *, Col_h6690 *, Col_h6690 *, Col_h6690 *, s32, u16) asm("func_801C69C0");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6690(u8 *verts, u8 *cols, s16 count, Prim_h6690 *p) {
    SVec_h6690 cache[32];
    SVec_h6690 v0, v1, v2;
    Col_h6690 c0, c1, c2;
    SVec_h6690 *s;
    s32 pos;
    SVec_h6690 *d0, *d1, *d2;
    Col_h6690 *e0, *e1, *e2;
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
        D_801C7A42_h6690 = f0;
        D_801C7A40_h6690 = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SVec_h6690 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h6690 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h6690 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6690 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h6690 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6690 *)(verts + i2);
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
        d0 = (SVec_h6690 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h6690 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6690 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h6690 *)(cols + (w0 >> 1));
        c1 = *(Col_h6690 *)(cols + (w1 >> 1));
        c2 = *(Col_h6690 *)(cols + (w2 >> 1));
        func_801C69C0_h6690(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

#define gte_ldv3_h69C0(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h69C0() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h69C0(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h69C0() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h69C0(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h69C0(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3c_h69C0(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h69C0() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h69C0(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h69C0;
typedef struct { u8 r, g, b, c; } Col_h69C0;
typedef struct { u8 u, v; u16 c; } Uv_h69C0;
extern u8 *D_1F800014_h69C0 asm("D_1F800014");
extern s32 D_800A1204_h69C0 asm("D_800A1204");
extern u16 D_801C7A38_h69C0 asm("D_801C7A38");
extern u16 D_801C7A3A_h69C0 asm("D_801C7A3A");
extern Col_h69C0 D_801C7A3C_h69C0 asm("D_801C7A3C");
extern s16 D_801C7A40_h69C0 asm("D_801C7A40");
extern s16 D_801C7A42_h69C0 asm("D_801C7A42");
extern s32 *D_801C7A44_h69C0 asm("D_801C7A44");
extern void AddPrim_h69C0(s32 *, void *) asm("AddPrim");
extern void func_80011474_h69C0(void *, s32) asm("func_80011474");
typedef struct { u8 p[3]; u8 len; Col_h69C0 c0; s32 x0; Uv_h69C0 uv0; Col_h69C0 c1; s32 x1; Uv_h69C0 uv1; Col_h69C0 c2; s32 x2; Uv_h69C0 uv2; } Pk_h69C0;
extern void func_801C6274_h69C0(Sv_h69C0 *, Col_h69C0 *, Col_h69C0 *) asm("func_801C6274");
void func_801C69C0(Sv_h69C0 *a, Sv_h69C0 *b, Sv_h69C0 *c, s8 *n0, s8 *n1, s8 *n2, u32 uv, u16 uv2) {
    s32 sz[4];
    s32 flg, otz;
    Pk_h69C0 *p;

    gte_ldv3_h69C0(a, b, c);
    gte_rtpt_h69C0();
    gte_stflg_h69C0(&flg);
    gte_nclip_h69C0();
    gte_stopz_h69C0(&otz);
    if (otz <= 0) return;
    if (flg < 0) return;
    p = (Pk_h69C0 *)D_1F800014_h69C0;
    D_1F800014_h69C0 = (u8 *)(p + 1);
    gte_stopz_h69C0(&otz);
    gte_stsxy3_h69C0(&p->x0, &p->x1, &p->x2);
    if (D_801C7A3C_h69C0.c & 0x10) {
        gte_stsz3c_h69C0(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h69C0();
        gte_stotz_h69C0(&otz);
    }
    otz >>= D_800A1204_h69C0;
    func_801C6274_h69C0(a, &p->c0, &D_801C7A3C_h69C0);
    func_801C6274_h69C0(b, &p->c1, &D_801C7A3C_h69C0);
    func_801C6274_h69C0(c, &p->c2, &D_801C7A3C_h69C0);
    p->len = 9;
    p->c0.c = 0x34;
    if (D_801C7A3C_h69C0.c & 2) {
        func_80011474_h69C0(p, 1);
    } else {
        func_80011474_h69C0(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7A3A_h69C0 + (D_801C7A42_h69C0 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7A38_h69C0 + D_801C7A40_h69C0) << 16);
    *(u16 *)&p->uv2 = uv2;
    if (D_801C7A3C_h69C0.c & 0x60) {
        p->uv0.u = n0[0] - 0x80;
        p->uv0.v = n0[1] - 0x80;
        p->uv1.u = n1[0] - 0x80;
        p->uv1.v = n1[1] - 0x80;
        p->uv2.u = n2[0] - 0x80;
        p->uv2.v = n2[1] - 0x80;
        if (!(D_801C7A3C_h69C0.c & 0x80)) {
            p->uv1.c = ((D_801C7A3C_h69C0.c & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3AD0;
        }
        if (D_801C7A3C_h69C0.c & 0x40) {
            func_80011474_h69C0(p, 1);
            AddPrim_h69C0(&D_801C7A44_h69C0[otz], p);
            p = (Pk_h69C0 *)D_1F800014_h69C0;
            D_1F800014_h69C0 = (u8 *)(p + 1);
            gte_stsxy3_h69C0(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801C7A3C_h69C0;
            p->c1 = D_801C7A3C_h69C0;
            p->c2 = D_801C7A3C_h69C0;
            p->len = 9;
            p->c0.c = 0x34;
            if (D_801C7A3C_h69C0.c & 2) {
                func_80011474_h69C0(p, 1);
            } else {
                func_80011474_h69C0(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7A3A_h69C0 + (D_801C7A42_h69C0 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7A38_h69C0 + D_801C7A40_h69C0) << 16);
            *(u16 *)&p->uv2 = uv2;
        }
    }
    AddPrim_h69C0(&D_801C7A44_h69C0[otz], p);
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h6E1C;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h6E1C;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h6E1C;
extern u16 D_801C7A42_h6E1C asm("D_801C7A42");
extern u16 D_801C7A40_h6E1C asm("D_801C7A40");
void func_801C7214_h6E1C(SVec_h6B1C_h6E1C *, SVec_h6B1C_h6E1C *, SVec_h6B1C_h6E1C *, SVec_h6B1C_h6E1C *, Col_h6B1C_h6E1C *, Col_h6B1C_h6E1C *, Col_h6B1C_h6E1C *, Col_h6B1C_h6E1C *, s32, s32) asm("func_801C7214");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6E1C(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h6E1C *p) {
    SVec_h6B1C_h6E1C cache[32];
    SVec_h6B1C_h6E1C v0, v1, v2, v3;
    Col_h6B1C_h6E1C c0, c1, c2, c3;
    SVec_h6B1C_h6E1C *s;
    SVec_h6B1C_h6E1C *d0, *d1, *d2, *d3;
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
        D_801C7A42_h6E1C = f0;
        D_801C7A40_h6E1C = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h6E1C *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6E1C *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h6E1C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6E1C *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h6E1C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6E1C *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h6E1C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h6E1C *)(verts + j3);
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
        d0 = (SVec_h6B1C_h6E1C *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h6E1C *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h6E1C *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h6E1C *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h6E1C *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h6E1C *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h6E1C *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h6E1C *)(cols + (j3 >> 1));
        func_801C7214_h6E1C(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define gte_ldv3_h7214(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h7214() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h7214(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h7214() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h7214(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_h7214(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h7214(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h7214() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h7214(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h7214(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h7214() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h7214(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h7214;
typedef struct { u8 r, g, b, c; } Col_h7214;
typedef struct { u8 u, v; u16 c; } Uv_h7214;
extern u8 *D_1F800014_h7214 asm("D_1F800014");
extern s32 D_800A1204_h7214 asm("D_800A1204");
extern u16 D_801C7A38_h7214 asm("D_801C7A38");
extern u16 D_801C7A3A_h7214 asm("D_801C7A3A");
extern Col_h7214 D_801C7A3C_h7214 asm("D_801C7A3C");
extern s16 D_801C7A40_h7214 asm("D_801C7A40");
extern s16 D_801C7A42_h7214 asm("D_801C7A42");
extern s32 *D_801C7A44_h7214 asm("D_801C7A44");
extern void AddPrim_h7214(s32 *, void *) asm("AddPrim");
extern void func_80011474_h7214(void *, s32) asm("func_80011474");
typedef struct { s16 x, y; } Xy_h7214;
typedef struct { u8 p[3]; u8 len; Col_h7214 c0; Xy_h7214 x0; Uv_h7214 uv0; Col_h7214 c1; Xy_h7214 x1; Uv_h7214 uv1; Col_h7214 c2; Xy_h7214 x2; Uv_h7214 uv2; Col_h7214 c3; s32 x3; Uv_h7214 uv3; } Pk_h7214;
extern void func_801C6274_h7214(Sv_h7214 *, Col_h7214 *, Col_h7214 *) asm("func_801C6274");
void func_801C7214(Sv_h7214 *a, Sv_h7214 *b, Sv_h7214 *c, Sv_h7214 *d, s8 *n0, s8 *n1, s8 *n2, s8 *n3, u32 uv, u32 uv2) {
    Xy_h7214 sxy[4];
    s32 sz[4];
    s32 flg, otz;
    Pk_h7214 *p;

    gte_ldv3_h7214(a, b, c);
    gte_rtpt_h7214();
    gte_stflg_h7214(&flg);
    gte_nclip_h7214();
    gte_stopz_h7214(&otz);
    gte_stsxy3c_h7214(sxy);
    gte_ldv0_h7214(d);
    gte_rtps_h7214();
    if (otz <= 0) {
        gte_nclip_h7214();
        gte_stopz_h7214(&otz);
        if (otz >= 0) return;
    }
    gte_stflg_h7214(&flg);
    if (flg < 0) return;
    p = (Pk_h7214 *)D_1F800014_h7214;
    D_1F800014_h7214 = (u8 *)(p + 1);
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy_h7214(&p->x3);
    if (D_801C7A3C_h7214.c & 0x10) {
        gte_stsz3c_h7214(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h7214();
        gte_stotz_h7214(&otz);
    }
    otz >>= D_800A1204_h7214;
    if (otz >> (0xE - D_800A1204_h7214)) return;
    func_801C6274_h7214(a, &p->c0, &D_801C7A3C_h7214);
    func_801C6274_h7214(b, &p->c1, &D_801C7A3C_h7214);
    func_801C6274_h7214(c, &p->c2, &D_801C7A3C_h7214);
    func_801C6274_h7214(d, &p->c3, &D_801C7A3C_h7214);
    p->len = 0xC;
    p->c0.c = 0x3C;
    if (D_801C7A3C_h7214.c & 2) {
        func_80011474_h7214(p, 1);
    } else {
        func_80011474_h7214(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7A3A_h7214 + (D_801C7A42_h7214 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7A38_h7214 + D_801C7A40_h7214) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    if (D_801C7A3C_h7214.c & 0x60) {
        p->uv0.u = n0[0] - 0x80;
        p->uv0.v = n0[1] - 0x80;
        p->uv1.u = n1[0] - 0x80;
        p->uv1.v = n1[1] - 0x80;
        p->uv2.u = n2[0] - 0x80;
        p->uv2.v = n2[1] - 0x80;
        p->uv3.u = n3[0] - 0x80;
        p->uv3.v = n3[1] - 0x80;
        if (!(D_801C7A3C_h7214.c & 0x80)) {
            p->uv1.c = ((D_801C7A3C_h7214.c & 0xC) << 3) | 0x97;
            p->uv0.c = 0x3AD0;
        }
        if (D_801C7A3C_h7214.c & 0x40) {
            func_80011474_h7214(p, 1);
            AddPrim_h7214(&D_801C7A44_h7214[otz], p);
            p = (Pk_h7214 *)D_1F800014_h7214;
            D_1F800014_h7214 = (u8 *)(p + 1);
            *(s32 *)&p->x0 = *(s32 *)&sxy[0];
            *(s32 *)&p->x1 = *(s32 *)&sxy[1];
            *(s32 *)&p->x2 = *(s32 *)&sxy[2];
            gte_stsxy_h7214(&p->x3);
            p->c0 = D_801C7A3C_h7214;
            p->c1 = D_801C7A3C_h7214;
            p->c2 = D_801C7A3C_h7214;
            p->c3 = D_801C7A3C_h7214;
            p->len = 0xC;
            p->c0.c = 0x3C;
            if (D_801C7A3C_h7214.c & 2) {
                func_80011474_h7214(p, 1);
            } else {
                func_80011474_h7214(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7A3A_h7214 + (D_801C7A42_h7214 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7A38_h7214 + D_801C7A40_h7214) << 16);
            *(u16 *)&p->uv2 = uv2;
            *(u16 *)&p->uv3 = uv2 >> 16;
        }
    }
    AddPrim_h7214(&D_801C7A44_h7214[otz], p);
}
