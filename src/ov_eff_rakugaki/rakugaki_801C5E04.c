#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b2_b711(s32, s32) asm("func_8002CEB4");
void func_801CAEDC_b0_b2_1C6058_b711(void) asm("func_801C6058");
void func_801CAE9C_b0_b2_1C5ECC_b711(s32) asm("func_801C5ECC");
void func_801CAEBC_b0_b2_1C5FB8_b711(s32) asm("func_801C5FB8");
void func_801CB014_b0_b2_1C61B0_b711(void) asm("func_801C61B0");
void func_801CB01C_b0_b2_1C63E4_b711(void) asm("func_801C63E4");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CAEDC_b0_b2_1C6058_b711();
        break;
    case 0x180:
        func_801CAE9C_b0_b2_1C5ECC_b711(arg1);
        break;
    case 0x181:
        func_801CAEBC_b0_b2_1C5FB8_b711(arg1);
        break;
    case 1:
        func_801CB014_b0_b2_1C61B0_b711();
        break;
    case 2:
        func_801CB01C_b0_b2_1C63E4_b711();
        ret = func_8002CEB4_b0_b2_b711(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b2_b711(mode, arg1);
        break;
    }
    return ret;
}

extern u16 D_801C7C48_h5ECC[] asm("D_801C7C48");
extern s32 D_801C7BE4_h5ECC asm("D_801C7BE4");
extern s32 D_801C7BE8_h5ECC asm("D_801C7BE8");
extern s32 D_801C7C30_h5ECC asm("D_801C7C30");
extern s32 rand_h5ECC() asm("rand");
void func_801C5ECC(s16 *a0) {
    s32 i;
    s32 a, b;
    u16 t;
    D_801C7BE4_h5ECC = 0x180;
    D_801C7BE8_h5ECC = 0;
    D_801C7C30_h5ECC = a0[2];
    for (i = 0xFF; i >= 0; i--) {
        D_801C7C48_h5ECC[i] = i;
    }
    for (i = 0; i < 0x400; i++) {
        a = rand_h5ECC() % 256;
        b = rand_h5ECC() % 256;
        t = D_801C7C48_h5ECC[a];
        D_801C7C48_h5ECC[a] = D_801C7C48_h5ECC[b];
        D_801C7C48_h5ECC[b] = t;
    }
}

extern s32 D_801C7BE4_h5FB8 asm("D_801C7BE4");
extern s32 D_801C7BE8_h5FB8 asm("D_801C7BE8");
extern s32 D_801C7C30_h5FB8 asm("D_801C7C30");
extern s32 D_801C7C34_h5FB8 asm("D_801C7C34");
extern s32 D_801C7C38_h5FB8 asm("D_801C7C38");
extern s32 *D_801C7BFC_h5FB8 asm("D_801C7BFC");
extern s32 *func_800309D0_h5FB8() asm("func_800309D0");
extern void func_80094140_h5FB8() asm("func_80094140");
extern void func_80094318_h5FB8() asm("func_80094318");
extern void func_8009789C_h5FB8() asm("func_8009789C");
void func_801C5FB8(s16 *a0) {
    s32 v[4];
    s32 *p;
    s32 q;
    D_801C7BE4_h5FB8 = 0x181;
    D_801C7BE8_h5FB8 = 0;
    D_801C7C30_h5FB8 = a0[2];
    p = func_800309D0_h5FB8(0);
    q = *p;
    D_801C7BFC_h5FB8 = p;
    func_80094140_h5FB8(q);
    func_80094318_h5FB8(q);
    func_8009789C_h5FB8(q, 0xE, v);
    D_801C7C34_h5FB8 = v[1];
    D_801C7C38_h5FB8 = (-v[1] << 12) / D_801C7C30_h5FB8;
}

typedef struct { s32 x0; u8 pad[8]; s16 xC; u8 pad2[0xC]; u8 x1A; } O6058_h6058;
typedef struct { u8 pad[0x84]; s32 x, y, z; } S6058_h6058;
typedef struct { s16 x, y, z, w; } H6058_h6058;
extern O6058_h6058 *D_801C7BFC_h6058 asm("D_801C7BFC");
extern O6058_h6058 *func_8003099C_h6058() asm("func_8003099C");
extern S6058_h6058 *D_801C7BF8_h6058 asm("D_801C7BF8");
extern O6058_h6058 *func_800309D0_h6058() asm("func_800309D0");
extern s32 D_801C7BD4_h6058 asm("D_801C7BD4");
extern H6058_h6058 D_801C7C10_h6058 asm("D_801C7C10");
extern u8 D_801C7B8C_h6058[] asm("D_801C7B8C");
extern void func_80094140_h6058() asm("func_80094140");
extern void func_80094318_h6058() asm("func_80094318");
extern void func_8009789C_h6058() asm("func_8009789C");
extern void func_80029C68_h6058() asm("func_80029C68");
extern void func_8002E5B8_h6058() asm("func_8002E5B8");
extern void func_8009B0D8_h6058() asm("func_8009B0D8");
void func_801C6058(void) {
    s32 v[4];
    O6058_h6058 *p;
    S6058_h6058 *s;
    O6058_h6058 *q;
    D_801C7BD4_h6058 = 0;
    p = func_800309D0_h6058(0);
    D_801C7BFC_h6058 = p;
    D_801C7BF8_h6058 = (S6058_h6058 *)p->x0;
    func_80094140_h6058(D_801C7BF8_h6058);
    func_80094318_h6058(D_801C7BF8_h6058);
    func_8009789C_h6058(D_801C7BF8_h6058, 9, v);
    s = D_801C7BF8_h6058;
    D_801C7C10_h6058.x = s->x >> 12;
    D_801C7C10_h6058.y = s->y >> 12;
    D_801C7C10_h6058.z = s->z >> 12;
    func_80029C68_h6058(D_801C7B8C_h6058);
    func_8002E5B8_h6058();
    q = func_8003099C_h6058(0);
    D_801C7BFC_h6058 = q;
    q->xC = 0x80;
    func_8009B0D8_h6058(q->x0, 0x80, q->x1A);
}

typedef struct { s16 x, y, w, h; } RECT_r;
void AddPrim_r(void *, void *) asm("AddPrim");
void SetDrawMove_r(void *, RECT_r *, s32, s32) asm("SetDrawMove");
extern u32 *D_8007EE0C_r asm("D_8007EE0C");
extern u8 *D_1F800014_r asm("D_1F800014");
void func_801C6128(s32 x, s32 y, u16 id) { RECT_r r; u8 *p; s32 u, v; v = (id / 16) * 8; u = (id % 16) * 4; r.y = v + y; r.x = u + x; r.w = 4; r.h = 8; p = D_1F800014_r; D_1F800014_r = p + 0x18; SetDrawMove_r(p, &r, u | 0x2C0, v + 0x100); AddPrim_r(D_8007EE0C_r + 10, p); }

typedef struct { s32 a[8]; } M8_h61B0;
extern s32 D_801C7BF8_h61B0 asm("D_801C7BF8");
extern s16 D_1F800010_h61B0 asm("D_1F800010");
extern s32 D_801C7BF0_h61B0 asm("D_801C7BF0");
extern M8_h61B0 D_801C7B6C_h61B0 asm("D_801C7B6C");
extern void func_800961A4_h61B0(s32, s32) asm("func_800961A4");
extern s32 D_8007ED6C_h61B0 asm("D_8007ED6C");
extern s32 D_800A1274_h61B0 asm("D_800A1274");
extern void func_80096354_h61B0(s32, s32) asm("func_80096354");
extern void func_80096888_h61B0(s32) asm("func_80096888");
extern s32 D_801C7BE4_h61B0 asm("D_801C7BE4");
extern s32 D_800A1258_h61B0 asm("D_800A1258");
extern s32 D_801C7BE8_h61B0 asm("D_801C7BE8");
extern s32 D_801C7C38_h61B0 asm("D_801C7C38");
extern s32 D_801C7C34_h61B0 asm("D_801C7C34");
extern s32 D_801C7C0C_h61B0 asm("D_801C7C0C");
extern void func_80096190_h61B0(s32, s32) asm("func_80096190");
extern s32 D_8007EE0C_h61B0 asm("D_8007EE0C");
extern void func_801C6774_h61B0(s32, s32) asm("func_801C6774");
extern s32 D_801C7C30_h61B0 asm("D_801C7C30");
extern u16 D_801C7BEC_h61B0 asm("D_801C7BEC");
extern u16 D_801C7C48_h61B0[] asm("D_801C7C48");
extern void func_801C6128_h61B0(s32, s32, u16) asm("func_801C6128");
void func_801C61B0(void) {
    M8_h61B0 m = D_801C7B6C_h61B0;
    s32 i;

    D_801C7BF0_h61B0 += D_1F800010_h61B0;
    func_800961A4_h61B0(D_801C7BF8_h61B0, 1);
    D_800A1274_h61B0 = D_8007ED6C_h61B0;
    func_80096354_h61B0(D_801C7BF8_h61B0, 0);
    func_80096888_h61B0(D_801C7BF8_h61B0);
    D_800A1258_h61B0 = 0;
    switch (D_801C7BE4_h61B0) {
    case 0x181:
        D_801C7BE8_h61B0 += D_1F800010_h61B0;
        D_801C7C0C_h61B0 = D_801C7C34_h61B0 + (D_801C7C38_h61B0 * D_801C7BE8_h61B0 >> 12);
        func_80096190_h61B0(D_801C7BF8_h61B0, 0x40);
        func_801C6774_h61B0(D_801C7BF8_h61B0, D_8007EE0C_h61B0);
        func_800961A4_h61B0(D_801C7BF8_h61B0, 0x40);
        func_80096190_h61B0(D_801C7BF8_h61B0, 1);
        break;
    case 0x180:
        D_801C7BE8_h61B0 += D_1F800010_h61B0;
        if (D_801C7C30_h61B0 < D_801C7BE8_h61B0) {
            D_801C7BE4_h61B0 = 0;
            func_800961A4_h61B0(D_801C7BF8_h61B0, 1);
        }
        for (i = 0; i < D_1F800010_h61B0; i++) {
            if (D_801C7BEC_h61B0 < 0x100) {
                func_801C6128_h61B0(0x280, 0x100, D_801C7C48_h61B0[D_801C7BEC_h61B0]);
                D_801C7BEC_h61B0++;
            }
        }
        func_80096190_h61B0(D_801C7BF8_h61B0, 0x20);
        func_801C6774_h61B0(D_801C7BF8_h61B0, D_8007EE0C_h61B0);
        func_800961A4_h61B0(D_801C7BF8_h61B0, 0x20);
        func_80096190_h61B0(D_801C7BF8_h61B0, 1);
        break;
    }
}

s32 func_80029C94_b190(s32 *) asm("func_80029C94");
s32 func_800961A4_b190(s32, s32) asm("func_800961A4");
extern s32 D_801C7B8C_b190 asm("D_801C7B8C");
extern s32 D_801C7BF8_b190 asm("D_801C7BF8");

void func_801C63E4(void) {
    func_800961A4_b190(D_801C7BF8_b190, 1);
    func_80029C94_b190(&D_801C7B8C_b190);
}

extern s32 D_801C7BE4_b29 asm("D_801C7BE4");
extern s32 D_801C7C0C_b29 asm("D_801C7C0C");
void func_801C6418(u8 *arg0, u8 *arg1)
{
    u8 __repair_frame[8];
  u8 var_a2;
  var_a2 = 0;
  if (D_801C7BE4_b29 == 0x181)
  {
    if ((*((s16 *) (arg0 + 2))) < D_801C7C0C_b29)
    {
      var_a2 = 0xFF;
    }
  }
  else
  {
    var_a2 = 0x80;
  }
  *((s8 *) arg1) = var_a2;
  *((s8 *) (arg1 + 1)) = var_a2;
  *((s8 *) (arg1 + 2)) = var_a2;
}

typedef struct { s16 x, y, z; } SV3_r;
extern SV3_r D_801C7C18_r asm("D_801C7C18");
extern SV3_r D_801C7C28_r asm("D_801C7C28");
void func_801C646C(s8 *ox, s8 *oy, SV3_r *in) { SV3_r v; v.x = in->x; v.y = in->y; v.z = in->z; *ox = (v.z - D_801C7C18_r.z) * 127 / D_801C7C28_r.z; *oy = (v.y - D_801C7C18_r.y) * 127 / D_801C7C28_r.y; }

typedef struct { s16 x, y, z, w; } S4_h64F8;
typedef struct { s32 w0; s32 *w4; } Oj_h64F8;
void func_801C64F8(Oj_h64F8 **o, S4_h64F8 *v, S4_h64F8 *lo, S4_h64F8 *hi) {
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
                if (v->x < lo->x) {
                    lo->x = v->x;
                }
                if (v->y < lo->y) {
                    lo->y = v->y;
                }
                if (v->z < lo->z) {
                    lo->z = v->z;
                }
                if (v->x > hi->x) {
                    hi->x = v->x;
                }
                if (v->y > hi->y) {
                    hi->y = v->y;
                }
                if (v->z > hi->z) {
                    hi->z = v->z;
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
                if (v->x < lo->x) {
                    lo->x = v->x;
                }
                if (v->y < lo->y) {
                    lo->y = v->y;
                }
                if (v->z < lo->z) {
                    lo->z = v->z;
                }
                if (v->x > hi->x) {
                    hi->x = v->x;
                }
                if (v->y > hi->y) {
                    hi->y = v->y;
                }
                if (v->z > hi->z) {
                    hi->z = v->z;
                }
                v++;
            } while (--k != 0);
        }
    }
}

s32 func_80094140_b1(s32) asm("func_80094140");
s32 func_80094318_b1(s32) asm("func_80094318");
s32 func_80097918_b1(s32, s32, s32) asm("func_80097918");
s32 func_801C64F8_b1(s32, s32, s32, s32) asm("func_801C64F8");
s32 SetRotMatrix_b1(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b1(s32) asm("SetTransMatrix");
s32 func_801C688C_b1(s32, s32) asm("func_801C688C");
s32 func_80020E94_b1(s32, s32, s32) asm("func_80020E94");
s32 func_800AB82C_b1(s32, s32) asm("func_800AB82C");
extern s32 D_800A123C_b1 asm("D_800A123C");
extern s32 D_800A1240_b1 asm("D_800A1240");
extern s32 D_800A1274_b1 asm("D_800A1274");
extern s32 D_801C7C18_b1 asm("D_801C7C18");
extern s32 D_801C7C20_b1 asm("D_801C7C20");
extern s32 D_801C7C28_b1 asm("D_801C7C28");

void func_801C6774(s32 arg0, s32 arg1) {
    s32 temp_s1;

    func_80094140_b1(arg0);
    func_80094318_b1(arg0);
    func_80097918_b1(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_800AB82C_b1(arg0, arg1);
    temp_s1 = D_800A123C_b1;
    func_80020E94_b1(arg0, temp_s1, D_800A1240_b1);
    func_801C64F8_b1(arg0, temp_s1, (s32) &D_801C7C18_b1, (s32) &D_801C7C20_b1);
    *(s16 *)(u8 *)(&D_801C7C28_b1) = (s16) (*(u16 *)(u8 *)(&D_801C7C20_b1) - *(u16 *)(u8 *)(&D_801C7C18_b1));
    *(s16 *)((u8 *)(&D_801C7C28_b1) + 2) = (s16) (*(u16 *)((u8 *)(&D_801C7C20_b1) + 2) - *(u16 *)((u8 *)(&D_801C7C18_b1) + 2));
    *(s16 *)((u8 *)(&D_801C7C28_b1) + 4) = (s16) (*(u16 *)((u8 *)(&D_801C7C20_b1) + 4) - *(u16 *)((u8 *)(&D_801C7C18_b1) + 4));
    SetRotMatrix_b1(D_800A1274_b1);
    SetTransMatrix_b1(D_800A1274_b1);
    func_801C688C_b1(arg0, arg1);
}

typedef struct { u8 r, g, b, cd; } Col_h688C;
typedef struct {
    s32 **model;
    u8 pad4[0x28];
    u8 r, g, b, pad2f;
    u8 pad30[4];
    Col_h688C cols[16];
    u16 tpage;
    u16 clut;
    u8 pad78[6];
    u16 flags;
} Obj_h688C;
extern s32 D_800A123C_h688C asm("D_800A123C");
extern s32 D_800A1240_h688C asm("D_800A1240");
extern s32 D_801C7E50_h688C asm("D_801C7E50");
extern s32 D_801CB0A8_h688C asm("D_801CB0A8");
extern u16 D_801C7C08_h688C asm("D_801C7C08");
extern u16 D_801C7C0A_h688C asm("D_801C7C0A");
extern Col_h688C D_801C7E48_h688C asm("D_801C7E48");
void func_8009583C_h688C(Obj_h688C *, s32, void *) asm("func_8009583C");
void func_801C6B50_h688C(s32, s32, s32, s32) asm("func_801C6B50");
void func_801C7284_h688C(s32, s32, s32, s32) asm("func_801C7284");
/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void func_801C688C(Obj_h688C *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801C7E50_h688C = arg1;
    m0 = D_800A123C_h688C;
    nparts = *obj->model[1];
    m1 = D_800A1240_h688C;
    for (i = 0; i < nparts; i++) {
        D_801C7E48_h688C = obj->cols[i];
        D_801C7E48_h688C.r = D_801C7E48_h688C.r * obj->r / 128;
        D_801C7E48_h688C.g = D_801C7E48_h688C.g * obj->g / 128;
        D_801C7E48_h688C.b = D_801C7E48_h688C.b * obj->b / 128;
        D_801C7C0A_h688C = obj->clut;
        D_801C7C08_h688C = obj->tpage & 0xFF9F;
        cd = D_801C7E48_h688C.cd;
        D_801C7E48_h688C.cd = cd & 0xF2;
        D_801C7E48_h688C.cd |= 4;
        D_801C7C08_h688C |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801C7E48_h688C.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801C7E48_h688C.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801C7E48_h688C.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C7E48_h688C.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C7E48_h688C.cd |= 0x80;
        }
        func_8009583C_h688C(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C7E48_h688C.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C6B50_h688C(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C7284_h688C(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SVec_h6B50;
typedef struct { u8 r, g, b, cd; } Col_h6B50;
typedef struct { s32 col; u32 a; u32 b; } Prim_h6B50;
extern u16 D_801C7E4E_h6B50 asm("D_801C7E4E");
extern u16 D_801C7E4C_h6B50 asm("D_801C7E4C");
void func_801C6E80_h6B50(SVec_h6B50 *, SVec_h6B50 *, SVec_h6B50 *, Col_h6B50 *, Col_h6B50 *, Col_h6B50 *, s32, u16) asm("func_801C6E80");
/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C6B50(u8 *verts, u8 *cols, s16 count, Prim_h6B50 *p) {
    SVec_h6B50 cache[32];
    SVec_h6B50 v0, v1, v2;
    Col_h6B50 c0, c1, c2;
    SVec_h6B50 *s;
    s32 pos;
    SVec_h6B50 *d0, *d1, *d2;
    Col_h6B50 *e0, *e1, *e2;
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
        D_801C7E4E_h6B50 = f0;
        D_801C7E4C_h6B50 = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SVec_h6B50 *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVec_h6B50 *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVec_h6B50 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B50 *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVec_h6B50 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B50 *)(verts + i2);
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
        d0 = (SVec_h6B50 *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVec_h6B50 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B50 *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Col_h6B50 *)(cols + (w0 >> 1));
        c1 = *(Col_h6B50 *)(cols + (w1 >> 1));
        c2 = *(Col_h6B50 *)(cols + (w2 >> 1));
        func_801C6E80_h6B50(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

#define gte_ldv3_h6E80(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h6E80() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h6E80(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h6E80() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h6E80(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h6E80(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3c_h6E80(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h6E80() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h6E80(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h6E80;
typedef struct { u8 r, g, b, c; } Col_h6E80;
typedef struct { u8 u, v; u16 c; } Uv_h6E80;
extern u8 *D_1F800014_h6E80 asm("D_1F800014");
extern s32 D_800A1204_h6E80 asm("D_800A1204");
extern u16 D_801C7C08_h6E80 asm("D_801C7C08");
extern u16 D_801C7C0A_h6E80 asm("D_801C7C0A");
extern Col_h6E80 D_801C7E48_h6E80 asm("D_801C7E48");
extern s16 D_801C7E4C_h6E80 asm("D_801C7E4C");
extern s16 D_801C7E4E_h6E80 asm("D_801C7E4E");
extern s32 *D_801C7E50_h6E80 asm("D_801C7E50");
extern void AddPrim_h6E80(s32 *, void *) asm("AddPrim");
extern void func_80011474_h6E80(void *, s32) asm("func_80011474");
typedef struct { u8 p[3]; u8 len; Col_h6E80 c0; s32 x0; Uv_h6E80 uv0; Col_h6E80 c1; s32 x1; Uv_h6E80 uv1; Col_h6E80 c2; s32 x2; Uv_h6E80 uv2; } Pk_h6E80;
extern void func_801C6418_h6E80(Sv_h6E80 *, Col_h6E80 *) asm("func_801C6418");
extern void func_801C646C_h6E80(u8 *, u8 *, Sv_h6E80 *) asm("func_801C646C");
void func_801C6E80(Sv_h6E80 *a, Sv_h6E80 *b, Sv_h6E80 *c, s8 *n0, s8 *n1, s8 *n2, u32 uv, u16 uv2) {
    s32 sz[4];
    s32 flg, otz;
    Pk_h6E80 *p;

    gte_ldv3_h6E80(a, b, c);
    gte_rtpt_h6E80();
    gte_stflg_h6E80(&flg);
    gte_nclip_h6E80();
    gte_stopz_h6E80(&otz);
    if (otz <= 0) return;
    if (flg < 0) return;
    p = (Pk_h6E80 *)D_1F800014_h6E80;
    D_1F800014_h6E80 = (u8 *)(p + 1);
    gte_stopz_h6E80(&otz);
    gte_stsxy3_h6E80(&p->x0, &p->x1, &p->x2);
    if (D_801C7E48_h6E80.c & 0x10) {
        gte_stsz3c_h6E80(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h6E80();
        gte_stotz_h6E80(&otz);
    }
    otz >>= D_800A1204_h6E80;
    func_801C6418_h6E80(a, &p->c0);
    func_801C6418_h6E80(b, &p->c1);
    func_801C6418_h6E80(c, &p->c2);
    p->len = 9;
    p->c0.c = 0x34;
    if (D_801C7E48_h6E80.c & 2) {
        func_80011474_h6E80(p, 1);
    } else {
        func_80011474_h6E80(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7C0A_h6E80 + (D_801C7E4E_h6E80 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7C08_h6E80 + D_801C7E4C_h6E80) << 16);
    *(u16 *)&p->uv2 = uv2;
    if (D_801C7E48_h6E80.c & 0x60) {
        func_801C646C_h6E80(&p->uv0.u, &p->uv0.v, a);
        func_801C646C_h6E80(&p->uv1.u, &p->uv1.v, b);
        func_801C646C_h6E80(&p->uv2.u, &p->uv2.v, c);
        if (!(D_801C7E48_h6E80.c & 0x80)) {
            p->uv1.c = ((D_801C7E48_h6E80.c & 0xC) << 3) | 0x9B;
            p->uv0.c = 0x3B90;
        }
        if (D_801C7E48_h6E80.c & 0x40) {
            func_80011474_h6E80(p, 1);
            AddPrim_h6E80(&D_801C7E50_h6E80[otz], p);
            p = (Pk_h6E80 *)D_1F800014_h6E80;
            D_1F800014_h6E80 = (u8 *)(p + 1);
            gte_stsxy3_h6E80(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801C7E48_h6E80;
            p->c1 = D_801C7E48_h6E80;
            p->c2 = D_801C7E48_h6E80;
            p->len = 9;
            p->c0.c = 0x34;
            if (D_801C7E48_h6E80.c & 2) {
                func_80011474_h6E80(p, 1);
            } else {
                func_80011474_h6E80(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7C0A_h6E80 + (D_801C7E4E_h6E80 << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7C08_h6E80 + D_801C7E4C_h6E80) << 16);
            *(u16 *)&p->uv2 = uv2;
        }
    }
    AddPrim_h6E80(&D_801C7E50_h6E80[otz], p);
}

typedef struct { s16 x, y, z, w; } SVec_h6B1C_h7284;
typedef struct { u8 r, g, b, cd; } Col_h6B1C_h7284;
typedef struct { s32 col, col2; u32 b, a; } Prim_h6B1C_h7284;
extern u16 D_801C7E4E_h7284 asm("D_801C7E4E");
extern u16 D_801C7E4C_h7284 asm("D_801C7E4C");
void func_801C767C_h7284(SVec_h6B1C_h7284 *, SVec_h6B1C_h7284 *, SVec_h6B1C_h7284 *, SVec_h6B1C_h7284 *, Col_h6B1C_h7284 *, Col_h6B1C_h7284 *, Col_h6B1C_h7284 *, Col_h6B1C_h7284 *, s32, s32) asm("func_801C767C");
/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void func_801C7284(u8 *verts, u8 *cols, s16 count, Prim_h6B1C_h7284 *p) {
    SVec_h6B1C_h7284 cache[32];
    SVec_h6B1C_h7284 v0, v1, v2, v3;
    Col_h6B1C_h7284 c0, c1, c2, c3;
    SVec_h6B1C_h7284 *s;
    SVec_h6B1C_h7284 *d0, *d1, *d2, *d3;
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
        D_801C7E4E_h7284 = f0;
        D_801C7E4C_h7284 = f1;
        if (j0 < 0) {
            v0 = *(SVec_h6B1C_h7284 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVec_h6B1C_h7284 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVec_h6B1C_h7284 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h7284 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVec_h6B1C_h7284 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h7284 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVec_h6B1C_h7284 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVec_h6B1C_h7284 *)(verts + j3);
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
        d0 = (SVec_h6B1C_h7284 *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVec_h6B1C_h7284 *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVec_h6B1C_h7284 *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVec_h6B1C_h7284 *)((u8 *)cache + ((pos + 24) & 0xF8));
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
        c0 = *(Col_h6B1C_h7284 *)(cols + (j0 >> 1));
        c1 = *(Col_h6B1C_h7284 *)(cols + (j1 >> 1));
        c2 = *(Col_h6B1C_h7284 *)(cols + (j2 >> 1));
        c3 = *(Col_h6B1C_h7284 *)(cols + (j3 >> 1));
        func_801C767C_h7284(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define gte_ldv3_h767C(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h767C() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h767C(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h767C() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h767C(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3c_h767C(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h767C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h767C() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h767C(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz3c_h767C(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h767C() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h767C(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h767C;
typedef struct { u8 r, g, b, c; } Col_h767C;
typedef struct { u8 u, v; u16 c; } Uv_h767C;
extern u8 *D_1F800014_h767C asm("D_1F800014");
extern s32 D_800A1204_h767C asm("D_800A1204");
extern u16 D_801C7C08_h767C asm("D_801C7C08");
extern u16 D_801C7C0A_h767C asm("D_801C7C0A");
extern Col_h767C D_801C7E48_h767C asm("D_801C7E48");
extern s16 D_801C7E4C_h767C asm("D_801C7E4C");
extern s16 D_801C7E4E_h767C asm("D_801C7E4E");
extern s32 *D_801C7E50_h767C asm("D_801C7E50");
extern void AddPrim_h767C(s32 *, void *) asm("AddPrim");
extern void func_80011474_h767C(void *, s32) asm("func_80011474");
typedef struct { s16 x, y; } Xy_h767C;
typedef struct { u8 p[3]; u8 len; Col_h767C c0; Xy_h767C x0; Uv_h767C uv0; Col_h767C c1; Xy_h767C x1; Uv_h767C uv1; Col_h767C c2; Xy_h767C x2; Uv_h767C uv2; Col_h767C c3; s32 x3; Uv_h767C uv3; } Pk_h767C;
extern void func_801C646C_h767C(u8 *, u8 *, Sv_h767C *) asm("func_801C646C");
extern void func_801C6418_h767C(Sv_h767C *, Col_h767C *) asm("func_801C6418");
void func_801C767C(Sv_h767C *a, Sv_h767C *b, Sv_h767C *c, Sv_h767C *d, s8 *n0, s8 *n1, s8 *n2, s8 *n3, u32 uv, u32 uv2) {
    Xy_h767C sxy[4];
    s32 sz[4];
    s32 flg, otz;
    Pk_h767C *p;

    gte_ldv3_h767C(a, b, c);
    gte_rtpt_h767C();
    gte_stflg_h767C(&flg);
    gte_nclip_h767C();
    gte_stopz_h767C(&otz);
    gte_stsxy3c_h767C(sxy);
    gte_ldv0_h767C(d);
    gte_rtps_h767C();
    if (otz <= 0) {
        gte_nclip_h767C();
        gte_stopz_h767C(&otz);
        if (otz >= 0) return;
    }
    gte_stflg_h767C(&flg);
    if (flg < 0) return;
    p = (Pk_h767C *)D_1F800014_h767C;
    D_1F800014_h767C = (u8 *)(p + 1);
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy_h767C(&p->x3);
    if (D_801C7E48_h767C.c & 0x10) {
        gte_stsz3c_h767C(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_h767C();
        gte_stotz_h767C(&otz);
    }
    otz >>= D_800A1204_h767C;
    if (otz >> (0xE - D_800A1204_h767C)) return;
    func_801C6418_h767C(a, &p->c0);
    func_801C6418_h767C(b, &p->c1);
    func_801C6418_h767C(c, &p->c2);
    func_801C6418_h767C(d, &p->c3);
    p->len = 0xC;
    p->c0.c = 0x3C;
    if (D_801C7E48_h767C.c & 2) {
        func_80011474_h767C(p, 1);
    } else {
        func_80011474_h767C(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7C0A_h767C + (D_801C7E4E_h767C << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7C08_h767C + D_801C7E4C_h767C) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    if (D_801C7E48_h767C.c & 0x60) {
        func_801C646C_h767C(&p->uv0.u, &p->uv0.v, a);
        func_801C646C_h767C(&p->uv1.u, &p->uv1.v, b);
        func_801C646C_h767C(&p->uv2.u, &p->uv2.v, c);
        func_801C646C_h767C(&p->uv3.u, &p->uv3.v, d);
        if (!(D_801C7E48_h767C.c & 0x80)) {
            p->uv1.c = ((D_801C7E48_h767C.c & 0xC) << 3) | 0x9B;
            p->uv0.c = 0x3B90;
        }
        if (D_801C7E48_h767C.c & 0x40) {
            func_80011474_h767C(p, 1);
            AddPrim_h767C(&D_801C7E50_h767C[otz], p);
            p = (Pk_h767C *)D_1F800014_h767C;
            D_1F800014_h767C = (u8 *)(p + 1);
            *(s32 *)&p->x0 = *(s32 *)&sxy[0];
            *(s32 *)&p->x1 = *(s32 *)&sxy[1];
            *(s32 *)&p->x2 = *(s32 *)&sxy[2];
            gte_stsxy_h767C(&p->x3);
            p->c0 = D_801C7E48_h767C;
            p->c1 = D_801C7E48_h767C;
            p->c2 = D_801C7E48_h767C;
            p->c3 = D_801C7E48_h767C;
            p->len = 0xC;
            p->c0.c = 0x3C;
            if (D_801C7E48_h767C.c & 2) {
                func_80011474_h767C(p, 1);
            } else {
                func_80011474_h767C(p, 0);
            }
            *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7C0A_h767C + (D_801C7E4E_h767C << 6)) << 16);
            *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7C08_h767C + D_801C7E4C_h767C) << 16);
            *(u16 *)&p->uv2 = uv2;
            *(u16 *)&p->uv3 = uv2 >> 16;
        }
    }
    AddPrim_h767C(&D_801C7E50_h767C[otz], p);
}
