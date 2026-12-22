#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b1_b706(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1_1C6170_b706(void) asm("func_801C6170");
void func_801CB178_b0_b1_1C5F10_b706(s32) asm("func_801C5F10");
void func_801CB19C_b0_b1_1C5F34_b706(s32) asm("func_801C5F34");
void func_801CB1C0_b0_b1_1C5F44_b706(s32) asm("func_801C5F44");
void func_801CB1E0_b0_b1_1C5F54_b706(s32) asm("func_801C5F54");
void func_801CB624_b0_b1_1C61D0_b706(void) asm("func_801C61D0");
void func_801CB8A0_b0_b1_1C6288_b706(void) asm("func_801C6288");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1_1C6170_b706();
        break;
    case 0x180:
        func_801CB178_b0_b1_1C5F10_b706(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1_1C5F34_b706(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1_1C5F44_b706(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1_1C5F54_b706(arg1);
        break;
    case 1:
        func_801CB624_b0_b1_1C61D0_b706();
        break;
    case 2:
        func_801CB8A0_b0_b1_1C6288_b706();
        ret = func_8002CEB4_b0_b1_b706(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1_b706(mode, arg1);
        break;
    }
    return ret;
}

/* near-twin of func_801CAE84 (0 immediates changed) */
extern s32 D_801CB22C_b0_1C7FF4_b702 asm("D_801C7FF4");
extern s32 D_801CB230_b0_1C7FF8_b702 asm("D_801C7FF8");
extern s32 D_801CB234_b0_1C7FFC_b702 asm("D_801C7FFC");
/* Mode 0x180 handler: remember the mode and the effect's s16 at +4, clear the counter. */
void func_801C5F10(u8 *arg) {
    s32 v;

    D_801CB22C_b0_1C7FF4_b702 = 0x180;
    v = *(s16 *)(arg + 4);
    D_801CB230_b0_1C7FF8_b702 = 0;
    D_801CB234_b0_1C7FFC_b702 = v;
}

void func_801C5F34(void)
{
  volatile unsigned int new_var;
 ; do { } while (0);
}

/* twin of func_800DC308 */
extern s32 D_801C888C;
void func_801C5F44(void) {
    D_801C888C = 1;
}

typedef struct { s32 x0, x4, x8; u8 pad[0x10]; s16 x1C, x1E; } S5F54_h5F54;
extern S5F54_h5F54 D_801C801C_h5F54[] asm("D_801C801C");
void func_801C5F54(s16 *a0) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_801C801C_h5F54[i].x4 == 0) {
            D_801C801C_h5F54[i].x4 = a0[2];
            D_801C801C_h5F54[i].x0 = 0;
            D_801C801C_h5F54[i].x1C = a0[4];
            D_801C801C_h5F54[i].x1E = a0[5];
            D_801C801C_h5F54[i].x8 = a0[6] * a0[6];
            return;
        }
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h5FC0;
typedef struct { Kz_h5FC0 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5FC0;
typedef struct { s32 x, y, z, w; } V4_h5FC0;
typedef struct { s32 w0, w4, w8, x, y, z, w18; s16 h1C, h1E; } Rg_h5FC0;
extern Ac_h5FC0 *D_801C8010_h5FC0 asm("D_801C8010");
extern Rg_h5FC0 D_801C801C_h5FC0[] asm("D_801C801C");
extern Ac_h5FC0 *func_8003099C_h5FC0(s32) asm("func_8003099C");
extern void func_8009789C_h5FC0(Kz_h5FC0 *, s32, V4_h5FC0 *) asm("func_8009789C");
extern s16 D_1F800010_h5FC0 asm("D_1F800010");
void func_801C5FC0(void) {
    V4_h5FC0 a, b, d;
    s32 i;
    Kz_h5FC0 *k;

    D_801C8010_h5FC0 = func_8003099C_h5FC0(0);
    k = D_801C8010_h5FC0->m;
    for (i = 0; i < 5; i++) {
        Rg_h5FC0 *p = &D_801C801C_h5FC0[i];

        if (p->w4 != 0) {
            func_8009789C_h5FC0(k, p->h1C, &a);
            func_8009789C_h5FC0(k, p->h1E, &b);
            d.x = (b.x - a.x) * p->w0 / p->w4;
            d.y = (b.y - a.y) * p->w0 / p->w4;
            d.z = (b.z - a.z) * p->w0 / p->w4;
            p->x = a.x + d.x;
            p->y = a.y + d.y;
            p->z = a.z + d.z;
            p->w0 += D_1F800010_h5FC0;
            if (p->w4 < p->w0) {
                p->w4 = 0;
            }
        }
    }
}

extern s32 D_801C801C_b3 asm("D_801C801C");
void func_801C6120(void)
{
  s32 var_v1;
  u8 *var_v0;
  var_v1 = 4;
  var_v0 = &D_801C801C_b3;
  var_v0 = var_v0 + 0x80;
  do
  {
    *((s32 *) (var_v0 + 4)) = 0;
    var_v1 -= 1;
    var_v0 -= 0x20;
  }
  while (var_v1 >= 0);
}

extern u8 D_801C80BC[];

/* Clear the 2000-byte work buffer, walking it from the end. */
void func_801C6148(void) {
    s32 i = 1999;
    u8 *p = D_801C80BC + i;

    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}

extern s32 *D_801C8010_h6170 asm("D_801C8010");
extern u8 D_801C7F78_h6170[] asm("D_801C7F78");
extern s32 D_801C888C_h6170 asm("D_801C888C");
extern s32 *func_8003099C_h6170() asm("func_8003099C");
extern void func_800961A4_h6170() asm("func_800961A4");
extern void func_80029C68_h6170() asm("func_80029C68");
extern void func_8002E5B8_h6170() asm("func_8002E5B8");
extern void func_801C6148_h6170() asm("func_801C6148");
extern void func_801C6120_h6170() asm("func_801C6120");
void func_801C6170(void) {
    s32 *p = func_8003099C_h6170(0);
    s32 q = *p;
    D_801C8010_h6170 = p;
    func_800961A4_h6170(q, 1);
    func_801C6148_h6170();
    func_801C6120_h6170();
    D_801C888C_h6170 = 0;
    func_80029C68_h6170(D_801C7F78_h6170);
    func_8002E5B8_h6170();
}

extern s32 D_801C7FF0_h61D0 asm("D_801C7FF0");
extern s16 D_1F800010_h61D0 asm("D_1F800010");
extern s32 *D_801C8010_h61D0 asm("D_801C8010");
extern s32 D_800A1258_h61D0 asm("D_800A1258");
extern s32 D_800A1274_h61D0 asm("D_800A1274");
extern s32 D_8007ED6C_h61D0 asm("D_8007ED6C");
extern s32 D_8007EE0C_h61D0 asm("D_8007EE0C");
extern void func_801C5FC0_h61D0() asm("func_801C5FC0");
extern s32 *func_8003099C_h61D0() asm("func_8003099C");
extern void func_800961A4_h61D0() asm("func_800961A4");
extern void func_80096888_h61D0() asm("func_80096888");
extern void func_80094140_h61D0() asm("func_80094140");
extern void func_80094318_h61D0() asm("func_80094318");
extern void func_801C63E0_h61D0() asm("func_801C63E0");
extern void func_80096190_h61D0() asm("func_80096190");
void func_801C61D0(void) {
    s32 *p;
    s32 q;
    s32 i;
    s32 pad[2];
    D_801C7FF0_h61D0 += D_1F800010_h61D0;
    func_801C5FC0_h61D0();
    p = func_8003099C_h61D0(0);
    q = *p;
    D_801C8010_h61D0 = p;
    func_800961A4_h61D0(q, 1);
    D_800A1258_h61D0 = 0;
    D_800A1274_h61D0 = D_8007ED6C_h61D0;
    func_80096888_h61D0(q);
    func_80094140_h61D0(q);
    func_80094318_h61D0(q);
    func_801C63E0_h61D0(q, D_8007EE0C_h61D0);
    func_80096190_h61D0(q, 1);
    i = 5;
    do {
        i--;
    } while (i >= 0);
}

s32 func_80029C94_b113(s32 *) asm("func_80029C94");
u8 **func_8003099C_b113(s32) asm("func_8003099C");
s32 func_8009635C_b113(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7F78_b113 asm("D_801C7F78");
extern u8 **D_801C8010_b113 asm("D_801C8010");

void func_801C6288(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b113(0);
    temp_s0 = *temp_v0;
    D_801C8010_b113 = temp_v0;
    func_8009635C_b113(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b113(&D_801C7F78_b113);
}

void func_801C62DC(s32 arg0, u8 *arg1, u8 *arg2) {
    u8 unused[4];

    arg1[0] = arg2[0];
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
}

typedef struct { s16 x, y, z, w; } H6308_h6308;
typedef struct { s32 x0, x4, x8, xC, x10, x14, x18, x1C; } E6308_h6308;
extern E6308_h6308 D_801C801C_h6308[] asm("D_801C801C");
extern s32 D_801C888C_h6308 asm("D_801C888C");
s32 func_801C6308(s16 *a0) {
    H6308_h6308 v;
    s32 i;
    if (D_801C888C_h6308 != 0) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (D_801C801C_h6308[i].x4 != 0) {
            v.x = a0[0] - D_801C801C_h6308[i].xC;
            v.y = a0[1] - D_801C801C_h6308[i].x10;
            v.z = a0[2] - D_801C801C_h6308[i].x14;
            if (v.x * v.x + v.y * v.y + v.z * v.z < D_801C801C_h6308[i].x8) {
                return 1;
            }
        }
    }
    return 0;
}

s32 func_80097918_b0(s32, s32, s32) asm("func_80097918");
s32 SetRotMatrix_b0(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b0(s32) asm("SetTransMatrix");
s32 func_80020E94_b0(s32, s32, s32) asm("func_80020E94");
s32 func_801C6460_b0(s32, s32) asm("func_801C6460");
extern s32 D_800A123C_b0 asm("D_800A123C");
extern s32 D_800A1240_b0 asm("D_800A1240");
extern s32 D_800A1274_b0 asm("D_800A1274");

void func_801C63E0(s32 arg0, s32 arg1) {
    func_80097918_b0(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
    func_80020E94_b0(arg0, D_800A123C_b0, D_800A1240_b0);
    SetRotMatrix_b0(D_800A1274_b0);
    SetTransMatrix_b0(D_800A1274_b0);
    func_801C6460_b0(arg0, arg1);
}

typedef struct { u8 r, g, b, cd; } Col_h6460;
typedef struct { s32 **model; u8 pad4[0x28]; u8 r, g, b, pad2f; u8 pad30[4]; Col_h6460 cols[16]; u16 tpage; u16 clut; u8 pad78[6]; u16 flags; } Obj_h6460;
extern s32 D_801C88AC_h6460 asm("D_801C88AC");
extern s32 D_801C88A4_h6460 asm("D_801C88A4");
extern s32 D_800A123C_h6460 asm("D_800A123C");
extern s32 D_800A1240_h6460 asm("D_800A1240");
extern Col_h6460 D_801C889C_h6460 asm("D_801C889C");
extern u16 D_801C889A_h6460 asm("D_801C889A");
extern u16 D_801C8898_h6460 asm("D_801C8898");
extern s32 D_801C8004_h6460 asm("D_801C8004");
extern void func_8009583C_h6460(Obj_h6460 *, s32, void *) asm("func_8009583C");
extern void func_801C673C_h6460(s32, s32, s32, s32) asm("func_801C673C");
extern void func_801C6CF8_h6460(s32, s32, s32, s32) asm("func_801C6CF8");
void func_801C6460(Obj_h6460 *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    s32 m0, m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801C88A4_h6460 = arg1;
    D_801C88AC_h6460 = 0;
    m0 = D_800A123C_h6460;
    nparts = *obj->model[1];
    m1 = D_800A1240_h6460;
    for (i = 0; i < nparts; i++) {
        D_801C889C_h6460 = obj->cols[i];
        D_801C889C_h6460.r = D_801C889C_h6460.r * obj->r / 128;
        D_801C889C_h6460.g = D_801C889C_h6460.g * obj->g / 128;
        D_801C889C_h6460.b = D_801C889C_h6460.b * obj->b / 128;
        D_801C889A_h6460 = obj->clut;
        D_801C8898_h6460 = obj->tpage;
        if (!(obj->flags & 2)) {
            D_801C8898_h6460 &= 0xFF9F;
            cd = D_801C889C_h6460.cd;
            D_801C8898_h6460 |= (cd & 0xC) << 3;
        }
        D_801C889C_h6460.cd &= 0xF2;
        if (obj->flags & 2) {
            D_801C889C_h6460.cd |= 2;
        }
        if (obj->flags & 0x20) {
            D_801C889C_h6460.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C889C_h6460.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C889C_h6460.cd |= 0x80;
        }
        if (i == 1) {
            D_801C8004_h6460 = 1;
        } else {
            D_801C8004_h6460 = 0;
        }
        func_8009583C_h6460(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C889C_h6460.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    func_801C673C_h6460(m0, m1, p->a, p->b);
                    break;
                case 0x2C:
                    func_801C6CF8_h6460(m0, m1, p->a, p->b);
                    break;
                }
            }
            p++;
        }
    }
}

typedef struct { s16 x, y, z, w; } SV_h673C;
typedef struct { u8 r, g, b, cd; } Cl_h673C;
typedef struct { s32 col; u32 a; u32 b; } Pr_h673C;
extern void func_801C673C_h673C(u8 *, u8 *, s16, Pr_h673C *) asm("func_801C673C");
extern u16 D_801C88A2_h673C asm("D_801C88A2");
extern u16 D_801C88A0_h673C asm("D_801C88A0");
extern u8 D_801C80BC_h673C[] asm("D_801C80BC");
extern s32 D_801C88AC_h673C asm("D_801C88AC");
extern void func_801C6A98_h673C(SV_h673C *, SV_h673C *, SV_h673C *, Cl_h673C *, Cl_h673C *, Cl_h673C *, s32, u16) asm("func_801C6A98");
void func_801C673C_h673C(u8 *verts, u8 *cols, s16 count, Pr_h673C *p) {
    SV_h673C cache[32];
    SV_h673C v0, v1, v2;
    Cl_h673C c0, c1, c2;
    SV_h673C *s;
    s32 pos, n, k, col;
    u32 a, b;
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
        D_801C88A2_h673C = f0;
        D_801C88A0_h673C = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SV_h673C *)((u8 *)cache + ((pos + i0) & 0xF8));
        } else {
            s = (SV_h673C *)(verts + i0);
            s->w = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SV_h673C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SV_h673C *)(verts + i1);
            s->w = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SV_h673C *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SV_h673C *)(verts + i2);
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
        *(SV_h673C *)((u8 *)cache + (pos & 0xF8)) = v0;
        *(SV_h673C *)((u8 *)cache + ((pos + 8) & 0xF8)) = v1;
        *(SV_h673C *)((u8 *)cache + ((pos + 16) & 0xF8)) = v2;
        pos += 32;
        w0 = v0.w;
        col = p->col;
        w1 = v1.w;
        w2 = v2.w;
        c0 = *(Cl_h673C *)(cols + (w0 >> 1));
        c1 = *(Cl_h673C *)(cols + (w1 >> 1));
        c2 = *(Cl_h673C *)(cols + (w2 >> 1));
        if (D_801C80BC_h673C[D_801C88AC_h673C] == 0) {
            func_801C6A98_h673C(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        }
        D_801C88AC_h673C++;
        n--;
        p++;
    }
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C6A98);

typedef struct { s16 x, y, z, w; } SV_h6CF8;
typedef struct { u8 r, g, b, cd; } Cl_h6CF8;
typedef struct { s32 col, col2; u32 b, a; } Pr_h6CF8;
extern void func_801C6CF8_h6CF8(u8 *, u8 *, s16, Pr_h6CF8 *) asm("func_801C6CF8");
extern u8 D_801C80BC_h6CF8[] asm("D_801C80BC");
extern s32 D_801C88AC_h6CF8 asm("D_801C88AC");
extern u16 D_801C88A2_h6CF8 asm("D_801C88A2");
extern u16 D_801C88A0_h6CF8 asm("D_801C88A0");
extern void func_801C7198_h6CF8(SV_h6CF8 *, SV_h6CF8 *, SV_h6CF8 *, SV_h6CF8 *, Cl_h6CF8 *, Cl_h6CF8 *, Cl_h6CF8 *, Cl_h6CF8 *, s32, s32) asm("func_801C7198");
void func_801C6CF8_h6CF8(u8 *verts, u8 *cols, s16 count, Pr_h6CF8 *p) {
    SV_h6CF8 cache[32];
    SV_h6CF8 v0, v1, v2, v3;
    Cl_h6CF8 c0, c1, c2, c3;
    SV_h6CF8 *s;
    SV_h6CF8 *d0, *d1, *d2, *d3;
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
        D_801C88A2_h6CF8 = f0;
        D_801C88A0_h6CF8 = f1;
        if (j0 < 0) {
            v0 = *(SV_h6CF8 *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SV_h6CF8 *)(verts + j0);
            s->w = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SV_h6CF8 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SV_h6CF8 *)(verts + j1);
            s->w = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SV_h6CF8 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SV_h6CF8 *)(verts + j2);
            s->w = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SV_h6CF8 *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SV_h6CF8 *)(verts + j3);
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
        *(SV_h6CF8 *)((u8 *)cache + ((pos) & 0xF8)) = v0;
        *(SV_h6CF8 *)((u8 *)cache + ((pos + 8) & 0xF8)) = v1;
        *(SV_h6CF8 *)((u8 *)cache + ((pos + 16) & 0xF8)) = v2;
        *(SV_h6CF8 *)((u8 *)cache + ((pos + 24) & 0xF8)) = v3;
        pos += 32;
        j0 = v0.w;
        j1 = v1.w;
        j2 = v2.w;
        j3 = v3.w;
        col = p->col;
        col2 = p->col2;
        c0 = *(Cl_h6CF8 *)(cols + (j0 >> 1));
        c1 = *(Cl_h6CF8 *)(cols + (j1 >> 1));
        c2 = *(Cl_h6CF8 *)(cols + (j2 >> 1));
        c3 = *(Cl_h6CF8 *)(cols + (j3 >> 1));
        if (v0.y > 0) {
            v0.y = 0;
        }
        if (v1.y > 0) {
            v1.y = 0;
        }
        if (v2.y > 0) {
            v2.y = 0;
        }
        if (v3.y > 0) {
            v3.y = 0;
        }
        if (D_801C80BC_h6CF8[D_801C88AC_h6CF8] == 0) {
            func_801C7198_h6CF8(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        }
        n--;
        D_801C88AC_h6CF8++;
        p++;
    }
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C7198);

typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6(s32) asm("func_80025114");
s32 rsin_d6(s32) asm("func_80025044");

/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801C7458(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6(angle) - d.vz * rsin_d6(angle)) >> 12;
        p->vz = (d.vy * rsin_d6(angle) + d.vz * rcos_d6(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6(angle) + d.vx * rcos_d6(angle)) >> 12;
        p->vz = (d.vz * rcos_d6(angle) - d.vx * rsin_d6(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6(angle) - d.vy * rsin_d6(angle)) >> 12;
        p->vy = (d.vx * rsin_d6(angle) + d.vy * rcos_d6(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

INCLUDE_ASM("asm/ov_eff_drg_deth/nonmatchings/drg_deth_801C5E04", func_801C76F4);

typedef struct { s16 x, y, z, w; } Sv_h7C50;
typedef struct { s16 h0, h2, h4, h6; Sv_h7C50 a, b, c; u8 p[8]; u16 h28, h2A, h2C, h2E, h30, h32; s32 w34, w38; } Tk_h7C50;
typedef struct { u16 h[16]; } Pq_h7C50;
extern Tk_h7C50 *func_80033D80_h7C50(s32, void *) asm("func_80033D80");
extern void func_801C76F4_h7C50() asm("func_801C76F4");
extern s32 rand_h7C50() asm("rand");
void func_801C7C50(Sv_h7C50 *a, Sv_h7C50 *b, Sv_h7C50 *c, Pq_h7C50 *d) {
    Tk_h7C50 *t = func_80033D80_h7C50(0x3C, func_801C76F4_h7C50);

    if (t != 0) {
        t->w34 = 0;
        t->w38 = 0x3C;
        t->a = *a;
        t->b = *b;
        t->c = *c;
        t->h2E = d->h[11];
        t->h2A = d->h[7];
        t->h28 = d->h[6];
        t->h2C = d->h[10];
        t->h30 = d->h[14];
        t->h0 = 0;
        t->h4 = 0;
        t->h2 = -(rand_h7C50() % 5) - 5;
        t->a.w = 3;
    }
}

typedef struct { s16 x, y, z, w; } Sv_h7D9C;
typedef struct { s16 h0, h2, h4, h6; Sv_h7D9C a, b, c, d; u16 h28, h2A, h2C, h2E, h30, h32; s32 w34, w38; } Tk_h7D9C;
typedef struct { u8 p[0xC]; u16 hC, hE; s32 w10; u16 h14, h16; s32 w18; u16 h1C, h1E; s32 w20; u16 h24; } Ar_h7D9C;
extern Tk_h7D9C *func_80033D80_h7D9C(s32, void *) asm("func_80033D80");
extern void func_801C76F4_h7D9C() asm("func_801C76F4");
extern s32 rand_h7D9C() asm("rand");
void func_801C7D9C(Sv_h7D9C *a, Sv_h7D9C *b, Sv_h7D9C *c, Sv_h7D9C *d, Ar_h7D9C *r) {
    Tk_h7D9C *t = func_80033D80_h7D9C(0x3C, func_801C76F4_h7D9C);

    if (t != 0) {
        t->w34 = 0;
        t->w38 = 0x3C;
        t->a = *a;
        t->b = *b;
        t->c = *c;
        t->d = *d;
        t->h2E = r->h16;
        t->h2A = r->hE;
        t->h28 = r->hC;
        t->h2C = r->h14;
        t->h30 = r->h1C;
        t->h32 = r->h24;
        t->h0 = 0;
        t->h4 = 0;
        t->h2 = -(rand_h7D9C() % 5) - 5;
        t->a.w = 4;
    }
}
