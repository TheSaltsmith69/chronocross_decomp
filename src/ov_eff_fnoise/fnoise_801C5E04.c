#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b2_b707(s32, s32) asm("func_8002CEB4");
void func_801CAEDC_b0_b2_1C7B2C_b707(void) asm("func_801C7B2C");
void func_801CAE9C_b0_b2_1C7A90_b707(s32) asm("func_801C7A90");
void func_801CAEBC_b0_b2_1C7AA0_b707(s32) asm("func_801C7AA0");
void func_801CB014_b0_b2_1C7BF0_b707(void) asm("func_801C7BF0");
void func_801CB01C_b0_b2_1C7E50_b707(void) asm("func_801C7E50");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEDC_b0_b2_1C7B2C_b707();
        break;
    case 0x180:
        func_801CAE9C_b0_b2_1C7A90_b707(arg1);
        break;
    case 0x181:
        func_801CAEBC_b0_b2_1C7AA0_b707(arg1);
        break;
    case 1:
        func_801CB014_b0_b2_1C7BF0_b707();
        break;
    case 2:
        func_801CB01C_b0_b2_1C7E50_b707();
        ret = func_8002CEB4_b0_b2_b707(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b2_b707(mode, arg1);
        break;
    }
    return ret;
}

s32 func_8003D504_b117(u8 *) asm("func_8003D504");

void func_801C5ECC(u8 *arg0) {
    func_8003D504_b117(*(u8 **)(arg0 + 4));
    func_8003D504_b117(arg0);
}

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b700(s32) asm("func_80025114");
s32 rsin_d6_b700(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801C5F00(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b700(angle) - d.vz * rsin_d6_b700(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b700(angle) + d.vz * rcos_d6_b700(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b700(angle) + d.vx * rcos_d6_b700(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b700(angle) - d.vx * rsin_d6_b700(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b700(angle) - d.vy * rsin_d6_b700(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b700(angle) + d.vy * rcos_d6_b700(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C619C);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C6658);

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C67A0);

extern s32 D_801C9400_h6914 asm("D_801C9400");
extern s32 D_801C93F8_h6914 asm("D_801C93F8");
s32 func_801C6914(void) {
    s32 r = D_801C9400_h6914;
    D_801C93F8_h6914++;
    D_801C9400_h6914 = r + 0x30;
    return r;
}

s32 func_8003D8F4_b1(s32, s32, s32) asm("func_8003D8F4");
s32 func_80094140_b1(s32) asm("func_80094140");
s32 func_80094318_b1(s32) asm("func_80094318");
s32 SetRotMatrix_b1(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b1(s32) asm("SetTransMatrix");
s32 func_801C6A18_b1(s32) asm("func_801C6A18");
s32 func_8003D370_b1(s32, s32) asm("func_8003D370");
s32 func_80020E94_b1(s32, s32, s32) asm("func_80020E94");
extern s32 D_800A123C_b1 asm("D_800A123C");
extern s32 D_800A1240_b1 asm("D_800A1240");
extern s32 D_800A1274_b1 asm("D_800A1274");
extern s32 D_801C93F8_b1 asm("D_801C93F8");
extern s32 D_801C93FC_b1 asm("D_801C93FC");
extern s32 D_801C9400_b1 asm("D_801C9400");
s32 func_801C6938(s32 arg0, s32 arg1)
{
  s32 temp_s1;
  s32 new_var2;
  int new_var;
  temp_s1 = func_8003D8F4_b1(0x10, arg1, 6);
  *((s32 *) (temp_s1 + 4)) = func_8003D8F4_b1(0x1D4C0, arg1, 6);
  func_80094140_b1(arg0);
  func_80094318_b1(arg0);
  new_var = 4;
  func_80020E94_b1(arg0, D_800A123C_b1, D_800A1240_b1);
  SetRotMatrix_b1(D_800A1274_b1);
  SetTransMatrix_b1(D_800A1274_b1);
  D_801C9400_b1 = *((s32 *) (temp_s1 + 4));
  D_801C93F8_b1 = 0;
  D_801C93FC_b1 = temp_s1;
  if (1)
  {
    func_801C6A18_b1(arg0);
    new_var2 = D_801C93F8_b1;
    *((s32 *) temp_s1) = (s32) D_801C93F8_b1;
    func_8003D370_b1(*((s32 *) (temp_s1 + new_var)), new_var2 * 0x30);
  }
  return temp_s1;
}

typedef struct { u8 r, g, b, cd; } Col_h6A18;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h6A18 cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h6A18;
extern s32 D_800A123C_h6A18 asm("D_800A123C");
extern s32 D_800A1240_h6A18 asm("D_800A1240");
extern s32 D_801CB08C_h6A18 asm("D_801CB08C");
extern s32 D_801CB0A8_h6A18 asm("D_801CB0A8");
extern u16 D_801C9404_h6A18 asm("D_801C9404");
extern u16 D_801C9406_h6A18 asm("D_801C9406");
extern Col_h6A18 D_801C9408_h6A18 asm("D_801C9408");
void func_8009583C_h6A18(Obj_h6A18 *, s32, void *) asm("func_8009583C");
void func_801C6CD0_h6A18(s32, s32, s32, s32) asm("func_801C6CD0");
void func_801C731C_h6A18(s32, s32, s32, s32) asm("func_801C731C");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C6A18(Obj_h6A18 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    m0 = D_800A123C_h6A18;
    nparts = *obj->model[1];
    m1 = D_800A1240_h6A18;
    for (i = 0; i < nparts; i++) {
        D_801C9408_h6A18 = obj->cols[i];
        D_801C9408_h6A18.r = D_801C9408_h6A18.r * obj->r / 128;
        D_801C9408_h6A18.g = D_801C9408_h6A18.g * obj->g / 128;
        D_801C9408_h6A18.b = D_801C9408_h6A18.b * obj->b / 128;
        D_801C9406_h6A18 = obj->clut;
        D_801C9404_h6A18 = obj->tpage & 0xFF9F;
        cd = D_801C9408_h6A18.cd;
        D_801C9408_h6A18.cd = cd & 0xF2;
        D_801C9404_h6A18 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801C9408_h6A18.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801C9408_h6A18.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801C9408_h6A18.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C9408_h6A18.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C9408_h6A18.cd |= 0x80;
        }
        func_8009583C_h6A18(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C9408_h6A18.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6CD0_h6A18(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C731C_h6A18(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6CD0;
typedef struct { u8 r, g, b, cd; } Col_h6CD0;
typedef struct { s32 col; u32 a; u32 b; } Prim_h6CD0;
extern u16 D_801C940E_h6CD0 asm("D_801C940E");
extern u16 D_801C940C_h6CD0 asm("D_801C940C");
void func_801C7000_h6CD0(SVec_h6CD0 *, SVec_h6CD0 *, SVec_h6CD0 *, Col_h6CD0 *, Col_h6CD0 *, Col_h6CD0 *, s32, u16) asm("func_801C7000");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6CD0(u8 *verts, u8 *cols, s16 count, Prim_h6CD0 *p) {
    SVec_h6CD0 cache[32];
    SVec_h6CD0 v0, v1, v2;
    Col_h6CD0 c0, c1, c2;
    SVec_h6CD0 *s;
    s32 pos;
    SVec_h6CD0 *d0, *d1, *d2;
    Col_h6CD0 *e0, *e1, *e2;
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
        D_801C940E_h6CD0 = f0;
        D_801C940C_h6CD0 = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SVec_h6CD0 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h6CD0 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h6CD0 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6CD0 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h6CD0 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6CD0 *)(verts + i2);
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
        d0 = (SVec_h6CD0 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h6CD0 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6CD0 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h6CD0 *)(cols + (w0 >> 1));
        c1 = *(Col_h6CD0 *)(cols + (w1 >> 1));
        c2 = *(Col_h6CD0 *)(cols + (w2 >> 1));
        func_801C7000_h6CD0(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7000);

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h731C;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h731C;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h731C;
extern u16 D_801C940E_h731C asm("D_801C940E");
extern u16 D_801C940C_h731C asm("D_801C940C");
void func_801C7714_h731C(SVec_h6B1C_h731C *, SVec_h6B1C_h731C *, SVec_h6B1C_h731C *, SVec_h6B1C_h731C *, Col_h6B1C_h731C *, Col_h6B1C_h731C *, Col_h6B1C_h731C *, Col_h6B1C_h731C *, s32, s32) asm("func_801C7714");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C731C(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h731C *p) {
    SVec_h6B1C_h731C cache[32];
    SVec_h6B1C_h731C v0, v1, v2, v3;
    Col_h6B1C_h731C c0, c1, c2, c3;
    SVec_h6B1C_h731C *s;
    SVec_h6B1C_h731C *d0, *d1, *d2, *d3;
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
        D_801C940E_h731C = f0;
        D_801C940C_h731C = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h731C *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h731C *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h731C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h731C *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h731C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h731C *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h731C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h731C *)(verts + j3);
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
        d0 = (SVec_h6B1C_h731C *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h731C *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h731C *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h731C *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h731C *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h731C *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h731C *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h731C *)(cols + (j3 >> 1));
        func_801C7714_h731C(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7714);

extern s32 D_801C93E8_b118 asm("D_801C93E8");

void func_801C7A90(void) {
    D_801C93E8_b118 = 0x180;
}

s32 func_80096190_b119(s32, s32) asm("func_80096190");
s32 func_800961A4_b119(s32, s32) asm("func_800961A4");
s32 func_80096888_b119(s32, u8 *) asm("func_80096888");
u8 *func_801C6938_b119(s32, s32) asm("func_801C6938");
extern s32 D_801C93E8_b119 asm("D_801C93E8");
extern u8 *D_801C93EC_b119 asm("D_801C93EC");
extern s32 D_801C9414_b119 asm("D_801C9414");
extern u16 D_801C9438_b119 asm("D_801C9438");
extern u16 D_801C943A_b119 asm("D_801C943A");

void func_801C7AA0(u8 *arg0) {
    D_801C93E8_b119 = 0x181;
    D_801C9438_b119 = *(u16 *)(arg0 + 8);
    D_801C943A_b119 = *(u16 *)(arg0 + 0xA);
    func_80096888_b119(D_801C9414_b119, arg0);
    func_80096190_b119(D_801C9414_b119, 0x20);
    D_801C93EC_b119 = func_801C6938_b119(D_801C9414_b119, 1);
    func_800961A4_b119(D_801C9414_b119, 0x20);
    *(s32 *)(D_801C93EC_b119 + 8) = 0x646464;
}

typedef struct { s16 x, y, z, w; } H7B2C_h7B2C;
typedef struct { s32 x0; u8 pad[8]; s16 xC; u8 pad2[0xC]; u8 x1A; } S7B2C_h7B2C;
extern S7B2C_h7B2C *D_801C9418_h7B2C asm("D_801C9418");
extern S7B2C_h7B2C *func_800309D0_h7B2C() asm("func_800309D0");
extern S7B2C_h7B2C *func_8003099C_h7B2C() asm("func_8003099C");
extern s32 D_801C93D8_h7B2C asm("D_801C93D8");
extern s32 D_801C9414_h7B2C asm("D_801C9414");
extern H7B2C_h7B2C D_801C9430_h7B2C asm("D_801C9430");
extern u8 D_801C9390_h7B2C[] asm("D_801C9390");
extern void func_80094140_h7B2C() asm("func_80094140");
extern void func_80094318_h7B2C() asm("func_80094318");
extern void func_8009789C_h7B2C() asm("func_8009789C");
extern void func_80029C68_h7B2C() asm("func_80029C68");
extern void func_8002E5B8_h7B2C() asm("func_8002E5B8");
extern void func_8009B0D8_h7B2C() asm("func_8009B0D8");
extern void func_8002B41C_h7B2C() asm("func_8002B41C");
void func_801C7B2C(void) {
    s32 v[4];
    S7B2C_h7B2C *p, *q;
    D_801C93D8_h7B2C = 0;
    p = func_800309D0_h7B2C(0);
    D_801C9418_h7B2C = p;
    D_801C9414_h7B2C = p->x0;
    func_80094140_h7B2C(D_801C9414_h7B2C);
    func_80094318_h7B2C(D_801C9414_h7B2C);
    func_8009789C_h7B2C(D_801C9414_h7B2C, 9, v);
    D_801C9430_h7B2C.x = v[0];
    D_801C9430_h7B2C.y = 0;
    D_801C9430_h7B2C.z = v[2];
    func_80029C68_h7B2C(D_801C9390_h7B2C);
    func_8002E5B8_h7B2C();
    q = func_8003099C_h7B2C(0);
    D_801C9418_h7B2C = q;
    q->xC = 0x80;
    func_8009B0D8_h7B2C(q->x0, 0x80, q->x1A);
    func_8002B41C_h7B2C();
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C7BF0);

s32 func_80029C94_b120(s32 *) asm("func_80029C94");
s32 func_800961A4_b120(s32, s32) asm("func_800961A4");
s32 func_801C5ECC_b120(s32) asm("func_801C5ECC");
extern s32 D_801C9390_b120 asm("D_801C9390");
extern s32 D_801C93EC_b120 asm("D_801C93EC");
extern s32 D_801C9414_b120 asm("D_801C9414");

void func_801C7E50(void) {
    func_800961A4_b120(D_801C9414_b120, 1);
    if (D_801C93EC_b120 != 0) {
        func_801C5ECC_b120(D_801C93EC_b120);
    }
    func_80029C94_b120(&D_801C9390_b120);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h7EA0;
extern SV_h7EA0 D_801C9430_h7EA0 asm("D_801C9430");
extern s32 D_801C9428_h7EA0 asm("D_801C9428");
extern s32 SquareRoot0_h7EA0(s32) asm("SquareRoot0");
/* Shade a vertex by its distance from the centre. */
void func_801C7EA0(SV_h7EA0 *v, u8 *c) {
    SV_h7EA0 d;
    s32 r, k;

    d.vy = D_801C9430_h7EA0.vy - v->vy;
    d.vz = D_801C9430_h7EA0.vz - v->vz;
    r = d.vy * d.vy + d.vz * d.vz;
    r = SquareRoot0_h7EA0(r);
    if (r < D_801C9428_h7EA0 / 2) {
        k = 100;
    } else {
        k = (r < D_801C9428_h7EA0) ? 64 : 0;
    }
    c[0] = k;
    c[1] = k;
    c[2] = k;
}

s32 SetRotMatrix_b121(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b121(s32) asm("SetTransMatrix");
s32 func_80020E94_b121(s32, s32, s32) asm("func_80020E94");
s32 func_80094140_b121() asm("func_80094140");
s32 func_80094318_b121(s32) asm("func_80094318");
s32 func_80097918_b121(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b121(s32, s32) asm("func_800AB82C");
s32 func_801C7FEC_b121(s32, s32) asm("func_801C7FEC");
extern s32 D_800A123C_b121 asm("D_800A123C");
extern s32 D_800A1240_b121 asm("D_800A1240");
extern s32 D_800A1274_b121 asm("D_800A1274");

void func_801C7F50(s32 arg0, s32 arg1) {
    func_80094140_b121();
    func_80094318_b121(arg0);
    func_80097918_b121(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_800AB82C_b121(arg0, arg1);
    func_80020E94_b121(arg0, D_800A123C_b121, D_800A1240_b121);
    SetRotMatrix_b121(D_800A1274_b121);
    SetTransMatrix_b121(D_800A1274_b121);
    func_801C7FEC_b121(arg0, arg1);
}

typedef struct { u8 r, g, b, cd; } Col_h7FEC;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h7FEC cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h7FEC;
extern s32 D_800A123C_h7FEC asm("D_800A123C");
extern s32 D_800A1240_h7FEC asm("D_800A1240");
extern s32 D_801C9444_h7FEC asm("D_801C9444");
extern s32 D_801CB0A8_h7FEC asm("D_801CB0A8");
extern u16 D_801C9424_h7FEC asm("D_801C9424");
extern u16 D_801C9426_h7FEC asm("D_801C9426");
extern Col_h7FEC D_801C943C_h7FEC asm("D_801C943C");
void func_8009583C_h7FEC(Obj_h7FEC *, s32, void *) asm("func_8009583C");
void func_801C82B0_h7FEC(s32, s32, s32, s32) asm("func_801C82B0");
void func_801C8A24_h7FEC(s32, s32, s32, s32) asm("func_801C8A24");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C7FEC(Obj_h7FEC *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801C9444_h7FEC = arg1;
    m0 = D_800A123C_h7FEC;
    nparts = *obj->model[1];
    m1 = D_800A1240_h7FEC;
    for (i = 0; i < nparts; i++) {
        D_801C943C_h7FEC = obj->cols[i];
        D_801C943C_h7FEC.r = D_801C943C_h7FEC.r * obj->r / 128;
        D_801C943C_h7FEC.g = D_801C943C_h7FEC.g * obj->g / 128;
        D_801C943C_h7FEC.b = D_801C943C_h7FEC.b * obj->b / 128;
        D_801C9426_h7FEC = obj->clut;
        D_801C9424_h7FEC = obj->tpage & 0xFF9F;
        cd = D_801C943C_h7FEC.cd;
        D_801C943C_h7FEC.cd = cd & 0xF2;
        D_801C943C_h7FEC.cd |= 4;
        D_801C9424_h7FEC |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801C943C_h7FEC.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801C943C_h7FEC.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801C943C_h7FEC.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C943C_h7FEC.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C943C_h7FEC.cd |= 0x80;
        }
        func_8009583C_h7FEC(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C943C_h7FEC.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C82B0_h7FEC(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C8A24_h7FEC(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h82B0;
typedef struct { u8 r, g, b, cd; } Col_h82B0;
typedef struct { s32 col; u32 a; u32 b; } Prim_h82B0;
extern u16 D_801C9442_h82B0 asm("D_801C9442");
extern u16 D_801C9440_h82B0 asm("D_801C9440");
void func_801C85E0_h82B0(SVec_h82B0 *, SVec_h82B0 *, SVec_h82B0 *, Col_h82B0 *, Col_h82B0 *, Col_h82B0 *, s32, u16) asm("func_801C85E0");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C82B0(u8 *verts, u8 *cols, s16 count, Prim_h82B0 *p) {
    SVec_h82B0 cache[32];
    SVec_h82B0 v0, v1, v2;
    Col_h82B0 c0, c1, c2;
    SVec_h82B0 *s;
    s32 pos;
    SVec_h82B0 *d0, *d1, *d2;
    Col_h82B0 *e0, *e1, *e2;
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
        D_801C9442_h82B0 = f0;
        D_801C9440_h82B0 = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SVec_h82B0 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h82B0 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h82B0 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h82B0 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h82B0 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h82B0 *)(verts + i2);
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
        d0 = (SVec_h82B0 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h82B0 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h82B0 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h82B0 *)(cols + (w0 >> 1));
        c1 = *(Col_h82B0 *)(cols + (w1 >> 1));
        c2 = *(Col_h82B0 *)(cols + (w2 >> 1));
        func_801C85E0_h82B0(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C85E0);

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h8A24;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h8A24;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h8A24;
extern u16 D_801C9442_h8A24 asm("D_801C9442");
extern u16 D_801C9440_h8A24 asm("D_801C9440");
void func_801C8E1C_h8A24(SVec_h6B1C_h8A24 *, SVec_h6B1C_h8A24 *, SVec_h6B1C_h8A24 *, SVec_h6B1C_h8A24 *, Col_h6B1C_h8A24 *, Col_h6B1C_h8A24 *, Col_h6B1C_h8A24 *, Col_h6B1C_h8A24 *, s32, s32) asm("func_801C8E1C");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C8A24(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h8A24 *p) {
    SVec_h6B1C_h8A24 cache[32];
    SVec_h6B1C_h8A24 v0, v1, v2, v3;
    Col_h6B1C_h8A24 c0, c1, c2, c3;
    SVec_h6B1C_h8A24 *s;
    SVec_h6B1C_h8A24 *d0, *d1, *d2, *d3;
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
        D_801C9442_h8A24 = f0;
        D_801C9440_h8A24 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h8A24 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h8A24 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h8A24 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h8A24 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h8A24 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h8A24 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h8A24 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h8A24 *)(verts + j3);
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
        d0 = (SVec_h6B1C_h8A24 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h8A24 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h8A24 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h8A24 *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h8A24 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h8A24 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h8A24 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h8A24 *)(cols + (j3 >> 1));
        func_801C8E1C_h8A24(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

INCLUDE_ASM("asm/ov_eff_fnoise/nonmatchings/fnoise_801C5E04", func_801C8E1C);
