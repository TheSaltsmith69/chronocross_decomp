#include "common.h"

extern s32 func_800309D0_h5E04(s32) asm("func_800309D0");
extern s16 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C61AC_h5E04() asm("func_801C61AC");
extern s32 func_8002CEB4_h5E04(s32, u8 *) asm("func_8002CEB4");
extern void func_801C5F04_h5E04() asm("func_801C5F04");
extern void func_801C6268_h5E04() asm("func_801C6268");
extern void func_801C62D0_h5E04() asm("func_801C62D0");
extern void func_801C62D8_h5E04() asm("func_801C62D8");
/* Effect entry point: dispatches setup, start/end hooks and script commands. */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;
    s32 h;
    s16 *t;

    switch (mode) {
    case 0x101:
        func_801C5F04_h5E04(mode, arg1);
        break;
    case 0x100:
        h = func_800309D0_h5E04(0);
        t = func_8003C630_h5E04(0xC, func_801C61AC_h5E04);
        t[0] = 0;
        t[1] = *(u16 *)(arg1 + 4);
        *(s32 *)(t + 4) = h;
        t[2] = *(u16 *)(arg1 + 8);
        t[3] = *(u16 *)(arg1 + 0xA);
        break;
    case 0:
        func_801C6268_h5E04();
        break;
    case 1:
        func_801C62D0_h5E04();
        break;
    case 2:
        func_801C62D8_h5E04();
        ret = func_8002CEB4_h5E04(2, arg1);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, arg1);
        break;
    }
    return ret;
}

u16 *func_8003C630_b5(s32, s32 *) asm("func_8003C630");
void func_801C5F40_b5() asm("func_801C5F40");
void func_801C5F04(s32 arg0, u8 *arg1)
{
  *func_8003C630_b5(4, func_801C5F40_b5) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h5F40;
typedef struct { Rect_h5FDC_h5F40 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h5F40;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h5F40;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h5F40;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h5F40;
extern s32 D_8007EE0C_h5F40 asm("D_8007EE0C");
extern u16 D_1F800010_h5F40 asm("D_1F800010");
extern u8 *D_1F800014_h5F40 asm("D_1F800014");
void GetDispEnv_h5FDC_h5F40(DispEnv_h5FDC_h5F40 *) asm("GetDispEnv");
void func_80033F20_h5F40(s16 *) asm("func_80033F20");
void func_80011574_h5F40(void *) asm("func_80011574");
void func_80011554_h5F40(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h5F40(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h5F40(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h5F40(void *, Rect_h5FDC_h5F40 *, s32, s32) asm("SetDrawMove");
void func_801C5F40(s16 *a0) {
    DispEnv_h5FDC_h5F40 env;
    Rect_h5FDC_h5F40 rc;
    FT4_h5FDC_h5F40 *p;
    F4_h5FDC_h5F40 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h5F40;
    GetDispEnv_h5FDC_h5F40(&env);
    a0[0] -= D_1F800010_h5F40;
    if (a0[0] < 0) {
        func_80033F20_h5F40(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h5F40 *)D_1F800014_h5F40;
        D_1F800014_h5F40 += sizeof(FT4_h5FDC_h5F40);
        func_80011574_h5F40(p);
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
        p->tpage = GetTPage_h5FDC_h5F40(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h5F40(ot, p);
        f = (F4_h5FDC_h5F40 *)D_1F800014_h5F40;
        D_1F800014_h5F40 += sizeof(F4_h5FDC_h5F40);
        func_80011554_h5F40(f);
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
        AddPrim_h5FDC_h5F40(ot, f);
        {
            Stp_h5FDC_h5F40 *s = (Stp_h5FDC_h5F40 *)D_1F800014_h5F40;
            D_1F800014_h5F40 += sizeof(Stp_h5FDC_h5F40);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h5F40(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h5F40;
        D_1F800014_h5F40 += 0x18;
        SetDrawMove_h5FDC_h5F40(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h5F40(ot, m);
        {
            Stp_h5FDC_h5F40 *s = (Stp_h5FDC_h5F40 *)D_1F800014_h5F40;
            D_1F800014_h5F40 += sizeof(Stp_h5FDC_h5F40);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h5F40(ot, s);
        }
    }
}

/* near-twin of func_801C61AC (0 immediates changed) */
typedef struct { s16 t, end, scale, base; void **model; } Fade_b7;
extern s16 D_1F800010_b7_b707 asm("D_1F800010");
void func_80033F20_b7_b707(Fade_b7 *) asm("func_80033F20");
void func_80096888_b7_b707(void *) asm("func_80096888");
void func_80094140_b7_b707(void *) asm("func_80094140");
void func_80094318_b7_b707(void *) asm("func_80094318");
void func_801C62FC_b7_b707(void *, s32, s32) asm("func_801C62FC");
/* Advances the timer; until it runs out, redraws the model with a value interpolated from base. */
void func_801C61AC(Fade_b7 *arg0) {
    void *model;
    s32 v;

    model = *arg0->model;
    arg0->t += D_1F800010_b7_b707;
    if (arg0->end < arg0->t) {
        func_80033F20_b7_b707(arg0);
        return;
    }
    v = arg0->scale * arg0->t / arg0->end;
    func_80096888_b7_b707(model);
    func_80094140_b7_b707(model);
    func_80094318_b7_b707(model);
    func_801C62FC_b7_b707(model, v + arg0->base, arg0->base);
}

s32 func_80029C68_b195(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b195() asm("func_8002E5B8");
u8 **func_800309D0_b195(s32) asm("func_800309D0");
s32 func_80041F0C_b195(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b195(s32) asm("func_80041F6C");
extern s32 D_801C7E84_b195 asm("D_801C7E84");
extern s32 D_801C7E88_b195 asm("D_801C7E88");

void func_801C6268(void) {
    s32 temp_v0;

    func_80029C68_b195(&D_801C7E88_b195);
    func_8002E5B8_b195();
    temp_v0 = func_80041F0C_b195(0xA, 0x3065696B);
    if (temp_v0 != 0) {
        D_801C7E84_b195 = func_80041F6C_b195(temp_v0);
    }
    *(s16 *)((u8 *)(*func_800309D0_b195(0)) + 0x146) = 8;
}

void func_801C62D0(void) {
}

s32 func_80029C94_b196(s32 *) asm("func_80029C94");
extern s32 D_801C7E88_b196 asm("D_801C7E88");

void func_801C62D8(void) {
    func_80029C94_b196(&D_801C7E88_b196);
}

INCLUDE_ASM("asm/ov_eff_sfin/nonmatchings/sfin_801C5E04", func_801C62FC);
