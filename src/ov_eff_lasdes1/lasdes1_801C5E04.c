#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u16 h0, h2, h4, h6, h8, hA, hC, hE, h10, h12, h14, h16; } Tk_h5E04;
typedef struct { u16 x, y, z; } SV_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C659C_h5E04() asm("func_801C659C");
extern void func_801C6728_h5E04() asm("func_801C6728");
extern void func_801C6880_h5E04() asm("func_801C6880");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C61F0_h5E04() asm("func_801C61F0");
extern void func_8002C9C0_h5E04(void *) asm("func_8002C9C0");
extern u16 D_801C8010_h5E04 asm("D_801C8010");
extern SV_h5E04 D_801C8060_h5E04 asm("D_801C8060");
extern void func_801C5F48_h5E04(s32, Ev_h5E04 *) asm("func_801C5F48");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Tk_h5E04 *t;

    switch (mode) {
    case 0x101:
        func_8002C9C0_h5E04(func_801C61F0_h5E04);
        t = func_8003C630_h5E04(0x18, func_801C61F0_h5E04);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->h14 = D_801C8010_h5E04;
        t->h16 = a->u[7];
        t->h4 = D_801C8060_h5E04.x;
        t->h6 = D_801C8060_h5E04.y;
        t->h8 = D_801C8060_h5E04.z;
        t->hC = a->u[4];
        t->hE = a->u[5];
        t->h10 = a->u[6];
        break;
    case 0x100:
        func_801C5F48_h5E04(mode, a);
        break;
    case 0:
        func_801C659C_h5E04();
        break;
    case 1:
        func_801C6728_h5E04();
        break;
    case 2:
        func_801C6880_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b8(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C5F84_b8() asm("func_801C5F84");
void func_801C5F48(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b8(4, func_801C6610_b13_1C5F84_b8) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h5F84;
typedef struct { Rect_h5FDC_h5F84 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h5F84;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h5F84;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h5F84;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h5F84;
extern s32 D_8007EE0C_h5F84 asm("D_8007EE0C");
extern u16 D_1F800010_h5F84 asm("D_1F800010");
extern u8 *D_1F800014_h5F84 asm("D_1F800014");
void GetDispEnv_h5FDC_h5F84(DispEnv_h5FDC_h5F84 *) asm("GetDispEnv");
void func_80033F20_h5F84(s16 *) asm("func_80033F20");
void func_80011574_h5F84(void *) asm("func_80011574");
void func_80011554_h5F84(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h5F84(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h5F84(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h5F84(void *, Rect_h5FDC_h5F84 *, s32, s32) asm("SetDrawMove");
void func_801C5F84(s16 *a0) {
    DispEnv_h5FDC_h5F84 env;
    Rect_h5FDC_h5F84 rc;
    FT4_h5FDC_h5F84 *p;
    F4_h5FDC_h5F84 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h5F84;
    GetDispEnv_h5FDC_h5F84(&env);
    a0[0] -= D_1F800010_h5F84;
    if (a0[0] < 0) {
        func_80033F20_h5F84(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h5F84 *)D_1F800014_h5F84;
        D_1F800014_h5F84 += sizeof(FT4_h5FDC_h5F84);
        func_80011574_h5F84(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code |= 2;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 64;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = env.disp.h;
        p->u3 = 64;
        p->v3 = env.disp.h;
        p->x0 = i * 64;
        p->y0 = 0;
        p->x1 = i * 64 + 64;
        p->y1 = 0;
        p->x2 = i * 64;
        p->y2 = env.disp.h;
        p->x3 = i * 64 + 64;
        p->y3 = env.disp.h;
        p->tpage = GetTPage_h5FDC_h5F84(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h5F84(ot, p);
        f = (F4_h5FDC_h5F84 *)D_1F800014_h5F84;
        D_1F800014_h5F84 += sizeof(F4_h5FDC_h5F84);
        func_80011554_h5F84(f);
        f->r0 = 0xFF;
        f->g0 = 0xFF;
        f->b0 = 0xFF;
        f->x0 = i * 64;
        f->y0 = 0;
        f->x1 = i * 64 + 64;
        f->y1 = 0;
        f->x2 = i * 64;
        f->y2 = env.disp.h;
        f->x3 = i * 64 + 64;
        f->y3 = env.disp.h;
        AddPrim_h5FDC_h5F84(ot, f);
        {
            Stp_h5FDC_h5F84 *s = (Stp_h5FDC_h5F84 *)D_1F800014_h5F84;
            D_1F800014_h5F84 += sizeof(Stp_h5FDC_h5F84);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h5F84(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h5F84;
        D_1F800014_h5F84 += 0x18;
        SetDrawMove_h5FDC_h5F84(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h5F84(ot, m);
        {
            Stp_h5FDC_h5F84 *s = (Stp_h5FDC_h5F84 *)D_1F800014_h5F84;
            D_1F800014_h5F84 += sizeof(Stp_h5FDC_h5F84);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h5F84(ot, s);
        }
    }
}

typedef struct { s16 x, y, z, w; } Sv_h61F0;
typedef struct { s16 h0, h2; Sv_h61F0 a, b; s16 h14, h16; } Tk_h61F0;
extern s16 D_1F800010_h61F0 asm("D_1F800010");
extern void func_80033F20_h61F0(Tk_h61F0 *) asm("func_80033F20");
extern s32 D_801C8010_h61F0 asm("D_801C8010");
extern Sv_h61F0 D_801C8060_h61F0 asm("D_801C8060");
void func_801C61F0(Tk_h61F0 *t) {
    Sv_h61F0 v;
    s32 s;

    if (D_1F800010_h61F0 != 0) {
        if (t->h2 != 0) {
            v.x = t->a.x + (t->b.x - t->a.x) * t->h0 / t->h2;
            v.y = t->a.y + (t->b.y - t->a.y) * t->h0 / t->h2;
            v.z = t->a.z + (t->b.z - t->a.z) * t->h0 / t->h2;
            s = t->h14 + (t->h16 - t->h14) * t->h0 / t->h2;
        }
        t->h0 += D_1F800010_h61F0;
        if (t->h2 < t->h0) {
            v = t->b;
            s = t->h16;
            func_80033F20_h61F0(t);
        }
        D_801C8010_h61F0 = s;
        D_801C8060_h61F0.x = v.x;
        D_801C8060_h61F0.y = v.y;
        D_801C8060_h61F0.z = v.z;
    }
}

typedef struct { s16 x, y, z, w; } Sv_h6380;
typedef struct { s32 x, y, z, w; } V4_h6380;
typedef struct { u8 b[4]; } Qd_h6380;
typedef struct { s32 w0, w4, w8; } El_h6380;
typedef struct { s32 w0, w4, w8; u8 p[0x10]; El_h6380 *w1C; u8 p1[0x30]; s16 h50; u8 p2[0x16]; s16 h68, h6A, h6C; } Ob_h6380;
extern s32 D_801C800C_h6380 asm("D_801C800C");
extern Qd_h6380 *D_801C8000_h6380 asm("D_801C8000");
extern Sv_h6380 *D_801C8004_h6380 asm("D_801C8004");
extern void Square0_h6380(V4_h6380 *, V4_h6380 *) asm("Square0");
extern s32 SquareRoot0_h6380(s32) asm("SquareRoot0");
extern void func_8003944C_h6380(Ob_h6380 *) asm("func_8003944C");
void func_801C6380(Ob_h6380 *o) {
    u8 unused[0x20];
    Sv_h6380 v;
    V4_h6380 a, b;
    Sv_h6380 *s;
    s32 i, d, c;
    s32 q;
    s32 r;

    v.x = o->w0 >> 16;
    v.y = o->w4 >> 16;
    v.z = o->w8 >> 16;
    r = (s16)(o->h50 / 6);
    q = -0x80;
    for (i = 0; i != D_801C800C_h6380; i++) {
        s = &D_801C8004_h6380[i];
        a.x = s->x - v.x;
        a.z = s->z - v.z;
        a.y = s->y - v.y;
        Square0_h6380(&a, &b);
        d = SquareRoot0_h6380(b.x + b.z + b.y) - r;
        if (d < 0) {
            d = -d;
            d = d * q;
            d /= r;
            c = d + 0x80;
            if (c < D_801C8000_h6380[i].b[0]) {
                D_801C8000_h6380[i].b[0] = (o->h68 >> 4) * c / 128;
                D_801C8000_h6380[i].b[1] = (o->h6A >> 4) * c / 128;
                d = (o->h6C >> 4) * c;
                D_801C8000_h6380[i].b[2] = d / 128;
            }
        }
    }
    if ((o->w1C->w8 & 0x3F) == 3) {
        func_8003944C_h6380(o);
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h659C;
typedef struct { Kz_h659C *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h659C;
typedef struct { s32 w0, w4, w8; } El_h659C;
typedef struct { u8 p[0x14]; s32 w14; } Tg_h659C;
typedef struct { u8 b[4]; } Qd_h659C;
typedef struct { s16 h0, h2; u16 h4, h6; } Op_h659C;
extern s32 D_801C8018_h659C[] asm("D_801C8018");
extern void func_80029C68_h659C(void *) asm("func_80029C68");
extern void func_8002E5B8_h659C() asm("func_8002E5B8");
extern Ac_h659C *func_800309D0_h659C(s32) asm("func_800309D0");
extern Kz_h659C *D_801C8008_h659C asm("D_801C8008");
extern s32 D_801C800C_h659C asm("D_801C800C");
extern void func_80095928_h659C(Kz_h659C *, s32 *) asm("func_80095928");
extern Qd_h659C *D_801C8000_h659C asm("D_801C8000");
extern void *D_801C8004_h659C asm("D_801C8004");
extern void *func_8003D8F4_h659C(s32, s32, s32) asm("func_8003D8F4");
extern El_h659C *D_8006AF4C_h659C asm("D_8006AF4C");
extern El_h659C *func_800422E8_h659C(El_h659C *, s32, s32, s32) asm("func_800422E8");
extern Tg_h659C *func_80041F6C_h659C(El_h659C *) asm("func_80041F6C");
extern Op_h659C *func_80030814_h659C(s32, s32) asm("func_80030814");
extern void func_801C6380_h659C() asm("func_801C6380");
void func_801C659C(void) {
    Qd_h659C *p;
    El_h659C *e;
    Op_h659C *o;
    s32 i, n;
    u32 f;

    func_80029C68_h659C(D_801C8018_h659C);
    func_8002E5B8_h659C();
    D_801C8008_h659C = func_800309D0_h659C(0)->m;
    func_80095928_h659C(D_801C8008_h659C, &D_801C800C_h659C);
    D_801C8000_h659C = func_8003D8F4_h659C((D_801C800C_h659C + 0x14) * 4, 1, 1);
    D_801C8004_h659C = func_8003D8F4_h659C((D_801C800C_h659C + 0x14) * 8, 1, 1);
    i = 0;
    p = D_801C8000_h659C;
    D_801C8008_h659C->h7E |= 1;
    for (; i != D_801C800C_h659C;) {
        i++;
        p->b[0] = 0x80;
        p->b[1] = 0x80;
        p->b[2] = 0x80;
        p++;
    }
    f = (u32)func_801C6380_h659C;
    e = 0;
    n = D_8006AF4C_h659C->w8 & 0x3F;
    while ((e = func_800422E8_h659C(e, 0xA, 0, n)) != 0) {
        if ((e->w4 & 0xFFFFFF) == 0x2D2D2D) {
            o = func_80030814_h659C(func_80041F6C_h659C(e)->w14, 0x48);
            if (o != 0) {
                o->h4 = f;
                o->h6 = f >> 16;
            }
        }
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h6728;
typedef struct { u16 x, y, z; } Uv_h6728;
extern Kz_h6728 *D_801C8008_h6728 asm("D_801C8008");
extern u16 D_1F800010_h6728 asm("D_1F800010");
extern Uv_h6728 D_801C8060_h6728 asm("D_801C8060");
extern Uv_h6728 D_801C8068_h6728 asm("D_801C8068");
extern u32 *D_801C8000_h6728 asm("D_801C8000");
extern s32 D_801C800C_h6728 asm("D_801C800C");
extern void func_80096354_h6728(Kz_h6728 *, s16) asm("func_80096354");
extern void func_80096888_h6728(Kz_h6728 *) asm("func_80096888");
extern void func_80094140_h6728(Kz_h6728 *) asm("func_80094140");
extern void func_80094318_h6728(Kz_h6728 *) asm("func_80094318");
extern void func_801C68F0_h6728(Kz_h6728 *) asm("func_801C68F0");
void func_801C6728(void) {
    s32 x, y, z, i;
    u32 *p;
    u32 c;

    D_801C8008_h6728->h7E &= 0xFFFE;
    func_80096354_h6728(D_801C8008_h6728, D_1F800010_h6728 * D_801C8008_h6728->h2A);
    func_80096888_h6728(D_801C8008_h6728);
    func_80094140_h6728(D_801C8008_h6728);
    func_80094318_h6728(D_801C8008_h6728);
    func_801C68F0_h6728(D_801C8008_h6728);
    D_801C8008_h6728->h7E |= 1;
    x = D_801C8060_h6728.x * D_1F800010_h6728;
    y = D_801C8060_h6728.y * D_1F800010_h6728;
    z = D_801C8060_h6728.z * D_1F800010_h6728;
    D_801C8068_h6728.x += x;
    D_801C8068_h6728.y += y;
    D_801C8068_h6728.z += z;
    p = D_801C8000_h6728;
    c = D_801C8008_h6728->b2C + (D_801C8008_h6728->b2D << 8) + (D_801C8008_h6728->b2E << 16);
    for (i = 0; i != D_801C800C_h6728; ) {
        i++;
        *p++ = c;
    }
}

s32 func_80029C94_b162(s32 *) asm("func_80029C94");
s32 func_8003D504_b162(s32) asm("func_8003D504");
extern s32 D_801C8000_b162 asm("D_801C8000");
extern s32 D_801C8004_b162 asm("D_801C8004");
extern u8 *D_801C8008_b162 asm("D_801C8008");
extern s32 D_801C8018_b162 asm("D_801C8018");

void func_801C6880(void) {
    if (D_801C8000_b162 != 0) {
        func_8003D504_b162(D_801C8000_b162);
    }
    if (D_801C8004_b162 != 0) {
        func_8003D504_b162(D_801C8004_b162);
    }
    func_80029C94_b162(&D_801C8018_b162);
    *(u16 *)(D_801C8008_b162 + 0x7E) = (u16) (*(u16 *)(D_801C8008_b162 + 0x7E) & 0xFFFE);
}

INCLUDE_ASM("asm/ov_eff_lasdes1/nonmatchings/lasdes1_801C5E04", func_801C68F0);
