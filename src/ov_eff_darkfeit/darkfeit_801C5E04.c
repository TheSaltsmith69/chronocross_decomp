#include "common.h"

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C5E04);

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b17(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C604C_b17() asm("func_801C604C");
void func_801C6010(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b17(4, func_801C6610_b13_1C604C_b17) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h604C;
typedef struct { Rect_h5FDC_h604C disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h604C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h604C;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h604C;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h604C;
extern s32 D_8007EE0C_h604C asm("D_8007EE0C");
extern u16 D_1F800010_h604C asm("D_1F800010");
extern u8 *D_1F800014_h604C asm("D_1F800014");
void GetDispEnv_h5FDC_h604C(DispEnv_h5FDC_h604C *) asm("GetDispEnv");
void func_80033F20_h604C(s16 *) asm("func_80033F20");
void func_80011574_h604C(void *) asm("func_80011574");
void func_80011554_h604C(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h604C(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h604C(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h604C(void *, Rect_h5FDC_h604C *, s32, s32) asm("SetDrawMove");
void func_801C604C(s16 *a0) {
    DispEnv_h5FDC_h604C env;
    Rect_h5FDC_h604C rc;
    FT4_h5FDC_h604C *p;
    F4_h5FDC_h604C *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h604C;
    GetDispEnv_h5FDC_h604C(&env);
    a0[0] -= D_1F800010_h604C;
    if (a0[0] < 0) {
        func_80033F20_h604C(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h604C *)D_1F800014_h604C;
        D_1F800014_h604C += sizeof(FT4_h5FDC_h604C);
        func_80011574_h604C(p);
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
        p->tpage = GetTPage_h5FDC_h604C(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h604C(ot, p);
        f = (F4_h5FDC_h604C *)D_1F800014_h604C;
        D_1F800014_h604C += sizeof(F4_h5FDC_h604C);
        func_80011554_h604C(f);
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
        AddPrim_h5FDC_h604C(ot, f);
        {
            Stp_h5FDC_h604C *s = (Stp_h5FDC_h604C *)D_1F800014_h604C;
            D_1F800014_h604C += sizeof(Stp_h5FDC_h604C);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h604C(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h604C;
        D_1F800014_h604C += 0x18;
        SetDrawMove_h5FDC_h604C(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h604C(ot, m);
        {
            Stp_h5FDC_h604C *s = (Stp_h5FDC_h604C *)D_1F800014_h604C;
            D_1F800014_h604C += sizeof(Stp_h5FDC_h604C);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h604C(ot, s);
        }
    }
}

typedef struct { u8 pad[0x7E]; u16 x7E; } T62B8_h62B8;
typedef struct { s16 x0, x2, x4, x6; s16 x8, xA; T62B8_h62B8 **xC; s16 x10; } S62B8_h62B8;
extern s16 D_1F800010_h62B8 asm("D_1F800010");
extern void func_80033F20_h62B8() asm("func_80033F20");
extern void func_80096888_h62B8() asm("func_80096888");
extern void func_80094140_h62B8() asm("func_80094140");
extern void func_80094318_h62B8() asm("func_80094318");
extern void func_801C6B30_h62B8() asm("func_801C6B30");
void func_801C62B8(S62B8_h62B8 *a0) {
    T62B8_h62B8 *q = *a0->xC;
    s32 s;
    a0->x0 += D_1F800010_h62B8;
    if (a0->x2 < a0->x0) {
        func_80033F20_h62B8(a0);
    } else {
        s = a0->x4 * a0->x0 / a0->x2;
        func_80096888_h62B8(q);
        func_80094140_h62B8(q);
        func_80094318_h62B8(q);
        func_801C6B30_h62B8(q, s + a0->x6, a0->x6, a0->x8, a0->xA, a0->x10);
    }
}

typedef struct { s16 x, y, w, h; } Rect_e3;
extern u8 D_801C8C40_e3[] asm("D_801C8C40");
extern s32 D_801C8C38_e3 asm("D_801C8C38");
extern s32 D_801C8C3C_e3 asm("D_801C8C3C");
extern u16 D_801C8D38_e3[] asm("D_801C8D38");
void func_80029C68_e3(u8 *) asm("func_80029C68");
void func_8002E5B8_e3(void) asm("func_8002E5B8");
s32 func_80041F0C_e3(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_e3(s32) asm("func_80041F6C");
u8 **func_800309D0_e3(s32) asm("func_800309D0");
void StoreImage_e3(Rect_e3 *, u16 *) asm("StoreImage");

/* Effect setup: loads the "kie0"/"kie1" resources and saves the palette row from VRAM. */
void func_801C6388(void) {
    Rect_e3 rect;
    s32 res;

    func_80029C68_e3(D_801C8C40_e3);
    func_8002E5B8_e3();
    res = func_80041F0C_e3(10, 0x3065696B);
    if (res != 0) {
        D_801C8C38_e3 = func_80041F6C_e3(res);
    }
    res = func_80041F0C_e3(10, 0x3165696B);
    if (res != 0) {
        D_801C8C3C_e3 = func_80041F6C_e3(res);
    }
    *(s16 *)(*func_800309D0_e3(0) + 0x146) = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage_e3(&rect, D_801C8D38_e3);
}

void func_801C6444(void) {
}

typedef struct { s16 x, y, w, h; } Rect_d3;
extern u16 D_1F800010_d3 asm("D_1F800010");
extern u16 D_801C8D38_d3[] asm("D_801C8D38");
extern u16 D_801C8F38_d3[] asm("D_801C8F38");
void func_80033F20_d3(s16 *) asm("func_80033F20");
void LoadImage_d3(Rect_d3 *, u16 *) asm("LoadImage");

#define gte_lddp_d3(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")
#define gte_ldlvl_d3(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")
#define gte_gpf12_d3() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl_d3(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")

/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void func_801C644C(s16 *obj) {
    s32 c[3];
    Rect_d3 rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj[0] += D_1F800010_d3;
    if (obj[1] < t) {
        level = 0;
        func_80033F20_d3(obj);
    } else {
        level = 0x100 - (t << 8) / obj[1];
    }
    src = D_801C8D38_d3;
    dst = D_801C8F38_d3;
    gte_lddp_d3(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_d3(c);
        gte_gpf12_d3();
        gte_stlvl_d3(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage_d3(&rect, D_801C8F38_d3);
}

s32 func_80029C94_b108(s32 *) asm("func_80029C94");
extern s32 D_801C8C40_b108 asm("D_801C8C40");

void func_801C65A0(void) {
    func_80029C94_b108(&D_801C8C40_b108);
}

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C65C4);

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C6B30);
