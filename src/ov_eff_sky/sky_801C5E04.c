#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2; u8 b4, b5, b6, b7, b8, b9, bA, bB; Ac_h5E04 *wC; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C6088_h5E04() asm("func_801C6088");
extern void func_801C6208_h5E04() asm("func_801C6208");
extern void func_801C64BC_h5E04() asm("func_801C64BC");
extern Ac_h5E04 *func_8003099C_h5E04(s32) asm("func_8003099C");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C5F44_h5E04() asm("func_801C5F44");
extern void func_801C6214_h5E04(s32, Ev_h5E04 *) asm("func_801C6214");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Tk_h5E04 *t;
    Ac_h5E04 *ac;
    Kz_h5E04 *k;

    switch (mode) {
    case 0x101:
        t = func_8003C630_h5E04(0x10, func_801C5F44_h5E04);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->b8 = a->b[8];
        t->b9 = a->b[9];
        t->bA = a->b[10];
        ac = func_8003099C_h5E04(-1);
        t->wC = ac;
        k = ac->m;
        t->b4 = k->b2C;
        t->b5 = k->b2D;
        t->b6 = k->b2E;
        func_801C5F44_h5E04(t);
        break;
    case 0x100:
        func_801C6214_h5E04(mode, a);
        break;
    case 0:
        func_801C6088_h5E04();
        break;
    case 1:
        func_801C6208_h5E04();
        break;
    case 2:
        func_801C64BC_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

typedef struct { u8 r, g, b, a; } C2C334_h5F44;
extern s16 D_1F800010_h5F44 asm("D_1F800010");
void f_33F20_h5F44(void *) asm("func_80033F20");
typedef struct { s16 cur; s16 total; C2C334_h5F44 from; C2C334_h5F44 to; u8 **obj; } F2CD70_h5F44;
void func_801C5F44(F2CD70_h5F44 *arg0) {
    C2C334_h5F44 c;
    u8 *o;
    if (D_1F800010_h5F44 != 0) {
        o = *arg0->obj;
        if (arg0->total != 0) {
            c.r = arg0->from.r + (arg0->to.r - arg0->from.r) * arg0->cur / arg0->total;
            c.g = arg0->from.g + (arg0->to.g - arg0->from.g) * arg0->cur / arg0->total;
            c.b = arg0->from.b + (arg0->to.b - arg0->from.b) * arg0->cur / arg0->total;
        }
        arg0->cur += D_1F800010_h5F44;
        if (arg0->total < arg0->cur) {
            c = arg0->to;
            f_33F20_h5F44(arg0);
        }
        o[0x2C] = c.r;
        o[0x2D] = c.g;
        o[0x2E] = c.b;
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h6088;
typedef struct { Kz_h6088 *m; s16 h4, h6, h8, hA, hC, hE; s16 h10, h12; u32 w14; u16 h18; u8 b1A, b1B; } Ac_h6088;
typedef struct { s32 w0, w4, w8; } El_h6088;
extern s32 D_801C6508_h6088[] asm("D_801C6508");
extern void func_80029C68_h6088(void *) asm("func_80029C68");
extern void func_8002E5B8_h6088() asm("func_8002E5B8");
extern void func_800B4058_h6088(s32) asm("func_800B4058");
extern void func_800B417C_h6088() asm("func_800B417C");
extern El_h6088 *func_80041F0C_h6088(s32, s32) asm("func_80041F0C");
extern Kz_h6088 *func_80041F6C_h6088(El_h6088 *) asm("func_80041F6C");
extern Ac_h6088 *func_8003099C_h6088(s32) asm("func_8003099C");
extern void func_800961E4_h6088(Kz_h6088 *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_h6088(Kz_h6088 *, s32, s32) asm("func_80096238");
extern void func_8009B0D8_h6088(Kz_h6088 *, s32, s32) asm("func_8009B0D8");
extern Kz_h6088 *D_8006B480_h6088 asm("D_8006B480");
extern void func_800A9EE0_h6088(Kz_h6088 *, s32) asm("func_800A9EE0");
void func_801C6088(void) {
    El_h6088 *e;
    Kz_h6088 *k;
    Ac_h6088 *ac;
    s32 i;

    func_80029C68_h6088(D_801C6508_h6088);
    func_8002E5B8_h6088();
    func_800B4058_h6088(1);
    func_800B417C_h6088();
    func_80041F0C_h6088(0x1A, 0x627573);
    if (!((func_8003099C_h6088(0)->w14 >> 13) & 1)) {
        e = func_80041F0C_h6088(0x14, 0x30746361);
        if (e != 0) {
            k = func_80041F6C_h6088(e);
            func_800961E4_h6088(k, 1, 0, 0x1C0, 0x100);
            func_80096238_h6088(k, 0x100, 0xE2);
            func_8009B0D8_h6088(k, 0, 0);
            D_8006B480_h6088 = k;
            func_800A9EE0_h6088(k, 0);
        }
    } else {
        e = func_80041F0C_h6088(0x14, 0x31746361);
        if (e != 0) {
            k = func_80041F6C_h6088(e);
            func_800961E4_h6088(k, 1, 0, 0x200, 0x100);
            func_80096238_h6088(k, 0x100, 0xE3);
            func_8009B0D8_h6088(k, 0, 0);
            D_8006B480_h6088 = k;
            func_800A9EE0_h6088(k, 0);
        }
    }
    if (func_80041F0C_h6088(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((ac = func_8003099C_h6088(i)) != 0) {
            ac->hC = 0x80;
            func_8009B0D8_h6088(ac->m, 0x80, ac->b1A);
            i++;
        }
    }
}

/* Empty except for an unused buffer; the dead test keeps the delay slot filled. */
void func_801C6208(void) {
    u8 unused[0x68];
    s32 a = 1;
    long long c = a;

    if (c) {
    }
}

u16 *func_8003C630_b11(s32, s32 *) asm("func_8003C630");
void func_801C6250_b11() asm("func_801C6250");
void func_801C6214(s32 arg0, u8 *arg1)
{
  *func_8003C630_b11(4, func_801C6250_b11) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h6250;
typedef struct { Rect_h5FDC_h6250 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h6250;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h6250;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h6250;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h6250;
extern s32 D_8007EE0C_h6250 asm("D_8007EE0C");
extern u16 D_1F800010_h6250 asm("D_1F800010");
extern u8 *D_1F800014_h6250 asm("D_1F800014");
void GetDispEnv_h5FDC_h6250(DispEnv_h5FDC_h6250 *) asm("GetDispEnv");
void func_80033F20_h6250(s16 *) asm("func_80033F20");
void func_80011574_h6250(void *) asm("func_80011574");
void func_80011554_h6250(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h6250(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h6250(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h6250(void *, Rect_h5FDC_h6250 *, s32, s32) asm("SetDrawMove");
void func_801C6250(s16 *a0) {
    DispEnv_h5FDC_h6250 env;
    Rect_h5FDC_h6250 rc;
    FT4_h5FDC_h6250 *p;
    F4_h5FDC_h6250 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h6250;
    GetDispEnv_h5FDC_h6250(&env);
    a0[0] -= D_1F800010_h6250;
    if (a0[0] < 0) {
        func_80033F20_h6250(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h6250 *)D_1F800014_h6250;
        D_1F800014_h6250 += sizeof(FT4_h5FDC_h6250);
        func_80011574_h6250(p);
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
        p->tpage = GetTPage_h5FDC_h6250(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h6250(ot, p);
        f = (F4_h5FDC_h6250 *)D_1F800014_h6250;
        D_1F800014_h6250 += sizeof(F4_h5FDC_h6250);
        func_80011554_h6250(f);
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
        AddPrim_h5FDC_h6250(ot, f);
        {
            Stp_h5FDC_h6250 *s = (Stp_h5FDC_h6250 *)D_1F800014_h6250;
            D_1F800014_h6250 += sizeof(Stp_h5FDC_h6250);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h6250(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h6250;
        D_1F800014_h6250 += 0x18;
        SetDrawMove_h5FDC_h6250(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h6250(ot, m);
        {
            Stp_h5FDC_h6250 *s = (Stp_h5FDC_h6250 *)D_1F800014_h6250;
            D_1F800014_h6250 += sizeof(Stp_h5FDC_h6250);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h6250(ot, s);
        }
    }
}

s32 func_80029C94_b201(s32 *) asm("func_80029C94");
s32 func_800B409C_b201() asm("func_800B409C");
extern s32 D_801C6508_b201 asm("D_801C6508");

void func_801C64BC(void) {
    func_80029C94_b201(&D_801C6508_b201);
    func_800B409C_b201();
}
