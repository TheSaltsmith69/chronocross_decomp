#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C5E04);

u16 *func_8003C630_b10(s32, s32 *) asm("func_8003C630");
void func_801C60C0_b10() asm("func_801C60C0");
void func_801C6084(s32 arg0, u8 *arg1)
{
  *func_8003C630_b10(4, func_801C60C0_b10) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h60C0;
typedef struct { Rect_h5FDC_h60C0 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h60C0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h60C0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h60C0;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h60C0;
extern s32 D_8007EE0C_h60C0 asm("D_8007EE0C");
extern u16 D_1F800010_h60C0 asm("D_1F800010");
extern u8 *D_1F800014_h60C0 asm("D_1F800014");
void GetDispEnv_h5FDC_h60C0(DispEnv_h5FDC_h60C0 *) asm("GetDispEnv");
void func_80033F20_h60C0(s16 *) asm("func_80033F20");
void func_80011574_h60C0(void *) asm("func_80011574");
void func_80011554_h60C0(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h60C0(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h60C0(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h60C0(void *, Rect_h5FDC_h60C0 *, s32, s32) asm("SetDrawMove");
void func_801C60C0(s16 *a0) {
    DispEnv_h5FDC_h60C0 env;
    Rect_h5FDC_h60C0 rc;
    FT4_h5FDC_h60C0 *p;
    F4_h5FDC_h60C0 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h60C0;
    GetDispEnv_h5FDC_h60C0(&env);
    a0[0] -= D_1F800010_h60C0;
    if (a0[0] < 0) {
        func_80033F20_h60C0(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h60C0 *)D_1F800014_h60C0;
        D_1F800014_h60C0 += sizeof(FT4_h5FDC_h60C0);
        func_80011574_h60C0(p);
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
        p->tpage = GetTPage_h5FDC_h60C0(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h60C0(ot, p);
        f = (F4_h5FDC_h60C0 *)D_1F800014_h60C0;
        D_1F800014_h60C0 += sizeof(F4_h5FDC_h60C0);
        func_80011554_h60C0(f);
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
        AddPrim_h5FDC_h60C0(ot, f);
        {
            Stp_h5FDC_h60C0 *s = (Stp_h5FDC_h60C0 *)D_1F800014_h60C0;
            D_1F800014_h60C0 += sizeof(Stp_h5FDC_h60C0);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h60C0(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h60C0;
        D_1F800014_h60C0 += 0x18;
        SetDrawMove_h5FDC_h60C0(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h60C0(ot, m);
        {
            Stp_h5FDC_h60C0 *s = (Stp_h5FDC_h60C0 *)D_1F800014_h60C0;
            D_1F800014_h60C0 += sizeof(Stp_h5FDC_h60C0);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h60C0(ot, s);
        }
    }
}

typedef struct { u8 pad[0x7E]; u16 x7E; } T632C_h632C;
typedef struct { s16 x0, x2, x4, x6; s16 x8, xA; T632C_h632C **xC; s16 x10, x12, x14; } S632C_h632C;
extern s16 D_1F800010_h632C asm("D_1F800010");
extern void func_80033F20_h632C() asm("func_80033F20");
extern void func_80096888_h632C() asm("func_80096888");
extern void func_80094140_h632C() asm("func_80094140");
extern void func_80094318_h632C() asm("func_80094318");
extern void func_801C6BBC_h632C() asm("func_801C6BBC");
void func_801C632C(S632C_h632C *a0) {
    T632C_h632C *q = *a0->xC;
    s32 s;
    a0->x0 += D_1F800010_h632C;
    if (a0->x2 < a0->x0) {
        func_80033F20_h632C(a0);
    } else {
        s = a0->x4 * a0->x0 / a0->x2;
        func_80096888_h632C(q);
        func_80094140_h632C(q);
        func_80094318_h632C(q);
        func_801C6BBC_h632C(q, s + a0->x6, a0->x6, a0->x8, a0->xA, a0->x10, a0->x12, a0->x14);
    }
}

/* near-twin of func_801C6388 (0 immediates changed) */
typedef struct { s16 x, y, w, h; } Rect_e3;
extern u8 D_801C8C40_e3_1C8DFC_b709[] asm("D_801C8DFC");
extern s32 D_801C8C38_e3_1C8DF4_b709 asm("D_801C8DF4");
extern s32 D_801C8C3C_e3_1C8DF8_b709 asm("D_801C8DF8");
extern u16 D_801C8D38_e3_1C8F3C_b709[] asm("D_801C8F3C");
void func_80029C68_e3_b709(u8 *) asm("func_80029C68");
void func_8002E5B8_e3_b709(void) asm("func_8002E5B8");
s32 func_80041F0C_e3_b709(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_e3_b709(s32) asm("func_80041F6C");
u8 **func_800309D0_e3_b709(s32) asm("func_800309D0");
void StoreImage_e3_b709(Rect_e3 *, u16 *) asm("StoreImage");
/* Effect setup: loads the "kie0"/"kie1" resources and saves the palette row from VRAM. */
void func_801C6414(void) {
    Rect_e3 rect;
    s32 res;

    func_80029C68_e3_b709(D_801C8C40_e3_1C8DFC_b709);
    func_8002E5B8_e3_b709();
    res = func_80041F0C_e3_b709(10, 0x3065696B);
    if (res != 0) {
        D_801C8C38_e3_1C8DF4_b709 = func_80041F6C_e3_b709(res);
    }
    res = func_80041F0C_e3_b709(10, 0x3165696B);
    if (res != 0) {
        D_801C8C3C_e3_1C8DF8_b709 = func_80041F6C_e3_b709(res);
    }
    *(s16 *)(*func_800309D0_e3_b709(0) + 0x146) = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage_e3_b709(&rect, D_801C8D38_e3_1C8F3C_b709);
}

void func_801C64D0(void) {
}

typedef struct { s16 x, y, w, h; } Rect_h64D8;
extern u16 D_1F800010_h64D8 asm("D_1F800010");
extern u16 D_801C8F3C_h64D8[] asm("D_801C8F3C");
extern u16 D_801C913C_h64D8[] asm("D_801C913C");
void func_80033F20_h64D8(s16 *) asm("func_80033F20");
void LoadImage_h64D8(Rect_h64D8 *, u16 *) asm("LoadImage");
#define gte_lddp_h64D8(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")
#define gte_ldlvl_h64D8(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")
#define gte_gpf12_h64D8() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl_h64D8(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")
/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void func_801C64D8(s16 *obj) {
    s32 c[3];
    Rect_h64D8 rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj[0] += D_1F800010_h64D8;
    if (obj[1] < t) {
        level = 0;
        func_80033F20_h64D8(obj);
    } else {
        level = 0x100 - (t << 8) / obj[1];
    }
    src = D_801C8F3C_h64D8;
    dst = D_801C913C_h64D8;
    gte_lddp_h64D8(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_h64D8(c);
        gte_gpf12_h64D8();
        gte_stlvl_h64D8(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage_h64D8(&rect, D_801C913C_h64D8);
}

s32 func_80029C94_b166(s32 *) asm("func_80029C94");
extern s32 D_801C8DFC_b166 asm("D_801C8DFC");

void func_801C662C(void) {
    func_80029C94_b166(&D_801C8DFC_b166);
}

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C6650);

INCLUDE_ASM("asm/ov_eff_lasdes3/nonmatchings/lasdes3_801C5E04", func_801C6BBC);
