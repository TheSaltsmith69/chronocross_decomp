#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2, h4, h6; void *w8; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C62B0_h5E04() asm("func_801C62B0");
extern void func_801C6304_h5E04() asm("func_801C6304");
extern void func_801C630C_h5E04() asm("func_801C630C");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Ac_h5E04 *func_8003099C_h5E04(s32) asm("func_8003099C");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C61E8_h5E04() asm("func_801C61E8");
extern void func_801C7BF4_h5E04(Kz_h5E04 *, s32) asm("func_801C7BF4");
extern void func_801C5F40_h5E04(s32, Ev_h5E04 *) asm("func_801C5F40");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ac_h5E04 *ac;
    Tk_h5E04 *t;

    switch (mode) {
    case 0x102:
        func_801C7BF4_h5E04(func_8003099C_h5E04(0)->m, a->w[2]);
        break;
    case 0x101:
        func_801C5F40_h5E04(mode, a);
        break;
    case 0x100:
        ac = func_800309D0_h5E04(0);
        t = func_8003C630_h5E04(0xC, func_801C61E8_h5E04);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->w8 = ac;
        t->h4 = a->u[4];
        t->h6 = a->u[5];
        break;
    case 0:
        func_801C62B0_h5E04();
        break;
    case 1:
        func_801C6304_h5E04();
        break;
    case 2:
        func_801C630C_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

u16 *func_8003C630_b6(s32, s32 *) asm("func_8003C630");
void func_801C5F7C_b6() asm("func_801C5F7C");
void func_801C5F40(s32 arg0, u8 *arg1)
{
  *func_8003C630_b6(4, func_801C5F7C_b6) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h5F7C;
typedef struct { Rect_h5FDC_h5F7C disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h5F7C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h5F7C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h5F7C;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h5F7C;
extern s32 D_8007EE0C_h5F7C asm("D_8007EE0C");
extern u16 D_1F800010_h5F7C asm("D_1F800010");
extern u8 *D_1F800014_h5F7C asm("D_1F800014");
void GetDispEnv_h5FDC_h5F7C(DispEnv_h5FDC_h5F7C *) asm("GetDispEnv");
void func_80033F20_h5F7C(s16 *) asm("func_80033F20");
void func_80011574_h5F7C(void *) asm("func_80011574");
void func_80011554_h5F7C(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h5F7C(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h5F7C(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h5F7C(void *, Rect_h5FDC_h5F7C *, s32, s32) asm("SetDrawMove");
void func_801C5F7C(s16 *a0) {
    DispEnv_h5FDC_h5F7C env;
    Rect_h5FDC_h5F7C rc;
    FT4_h5FDC_h5F7C *p;
    F4_h5FDC_h5F7C *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h5F7C;
    GetDispEnv_h5FDC_h5F7C(&env);
    a0[0] -= D_1F800010_h5F7C;
    if (a0[0] < 0) {
        func_80033F20_h5F7C(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h5F7C *)D_1F800014_h5F7C;
        D_1F800014_h5F7C += sizeof(FT4_h5FDC_h5F7C);
        func_80011574_h5F7C(p);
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
        p->tpage = GetTPage_h5FDC_h5F7C(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h5F7C(ot, p);
        f = (F4_h5FDC_h5F7C *)D_1F800014_h5F7C;
        D_1F800014_h5F7C += sizeof(F4_h5FDC_h5F7C);
        func_80011554_h5F7C(f);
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
        AddPrim_h5FDC_h5F7C(ot, f);
        {
            Stp_h5FDC_h5F7C *s = (Stp_h5FDC_h5F7C *)D_1F800014_h5F7C;
            D_1F800014_h5F7C += sizeof(Stp_h5FDC_h5F7C);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h5F7C(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h5F7C;
        D_1F800014_h5F7C += 0x18;
        SetDrawMove_h5FDC_h5F7C(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h5F7C(ot, m);
        {
            Stp_h5FDC_h5F7C *s = (Stp_h5FDC_h5F7C *)D_1F800014_h5F7C;
            D_1F800014_h5F7C += sizeof(Stp_h5FDC_h5F7C);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h5F7C(ot, s);
        }
    }
}

typedef struct { u8 pad[0x7E]; u16 x7E; } T61E8_h61E8;
typedef struct { s16 x0, x2, x4, x6; T61E8_h61E8 **x8; } S61E8_h61E8;
extern s16 D_1F800010_h61E8 asm("D_1F800010");
extern void func_80033F20_h61E8() asm("func_80033F20");
extern void func_80096888_h61E8() asm("func_80096888");
extern void func_80094140_h61E8() asm("func_80094140");
extern void func_80094318_h61E8() asm("func_80094318");
extern void func_801C6330_h61E8() asm("func_801C6330");
void func_801C61E8(S61E8_h61E8 *a0) {
    T61E8_h61E8 *q = *a0->x8;
    s32 s;
    a0->x0 += D_1F800010_h61E8;
    if (a0->x2 < a0->x0) {
        q->x7E &= 0xFFFE;
        func_80033F20_h61E8(a0);
    } else {
        s = a0->x4 * a0->x0 / a0->x2;
        func_80096888_h61E8(q);
        func_80094140_h61E8(q);
        func_80094318_h61E8(q);
        func_801C6330_h61E8(q, s + a0->x6, a0->x6);
    }
}

s32 func_80029C68_b199(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b199() asm("func_8002E5B8");
s32 func_80041F0C_b199(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b199(s32) asm("func_80041F6C");
extern s32 D_801C8B38_b199 asm("D_801C8B38");
extern s32 D_801C8B3C_b199 asm("D_801C8B3C");

void func_801C62B0(void) {
    s32 temp_v0;

    func_80029C68_b199(&D_801C8B3C_b199);
    func_8002E5B8_b199();
    temp_v0 = func_80041F0C_b199(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C8B38_b199 = func_80041F6C_b199(temp_v0);
    }
}

void func_801C6304(void) {
}

s32 func_80029C94_b200(s32 *) asm("func_80029C94");
extern s32 D_801C8B3C_b200 asm("D_801C8B3C");

void func_801C630C(void) {
    func_80029C94_b200(&D_801C8B3C_b200);
}

INCLUDE_ASM("asm/ov_eff_skadeth/nonmatchings/skadeth_801C5E04", func_801C6330);

INCLUDE_ASM("asm/ov_eff_skadeth/nonmatchings/skadeth_801C5E04", func_801C7BF4);
