#include "common.h"

INCLUDE_ASM("asm/ov_eff_sky/nonmatchings/sky_801C5E04", func_801C5E04);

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

INCLUDE_ASM("asm/ov_eff_sky/nonmatchings/sky_801C5E04", func_801C6088);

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
