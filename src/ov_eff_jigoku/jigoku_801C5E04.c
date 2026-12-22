#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b705(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b705(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5FC8_b705(void) asm("func_801C5FC8");
void func_801C6248_b0_1C62B0_b705(void) asm("func_801C62B0");
void func_801C5FA0_b0_1C6008_b705(s32, u8 *) asm("func_801C6008");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C6008_b705(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b705();
        break;
    case 1:
        func_801C5F98_b0_1C5FC8_b705();
        break;
    case 2:
        func_801C6248_b0_1C62B0_b705();
        ret = func_8002CEB4_b0_b705(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b705(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { u8 p[0x7E]; u16 h7E; } Kq_h5EB0;
typedef struct { u8 p[0x2A]; u16 h2A; } Kz_h5EB0;
typedef struct { Kz_h5EB0 *m; s16 h4, h6, h8, hA, hC, hE; u8 p10[4]; u32 w14; u16 h18; u8 b1A, b1B; } Ac_h5EB0;
extern u8 D_801C62EC_h5EB0[] asm("D_801C62EC");
extern s16 D_1F800010_h5EB0 asm("D_1F800010");
extern void func_80029C68_h5EB0(void *) asm("func_80029C68");
extern void func_800B4058_h5EB0(s32) asm("func_800B4058");
extern void func_800B417C_h5EB0() asm("func_800B417C");
extern s32 func_80041F0C_h5EB0(s32, s32) asm("func_80041F0C");
extern Kz_h5EB0 *func_80041F6C_h5EB0(s32) asm("func_80041F6C");
extern void func_800961E4_h5EB0(Kz_h5EB0 *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_h5EB0(Kz_h5EB0 *, s32, s32) asm("func_80096238");
extern Kq_h5EB0 *D_8006B480_h5EB0 asm("D_8006B480");
extern void func_80096888_h5EB0(Kq_h5EB0 *) asm("func_80096888");
extern void func_8009B0D8_h5EB0() asm("func_8009B0D8");
extern Ac_h5EB0 *func_8003099C_h5EB0(s32) asm("func_8003099C");
void func_801C5EB0(void) {
    s32 e, i;
    Kz_h5EB0 *k;
    Ac_h5EB0 *ac;

    func_80029C68_h5EB0(D_801C62EC_h5EB0);
    func_800B4058_h5EB0(1);
    func_800B417C_h5EB0();
    e = func_80041F0C_h5EB0(0x14, 0x30746361);
    if (e != 0) {
        k = func_80041F6C_h5EB0(e);
        func_800961E4_h5EB0(k, 1, 0, 0x280, 0x100);
        func_80096238_h5EB0(k, 0x100, 0xEE);
        func_8009B0D8_h5EB0(k, 0, 0);
    }
    if (func_80041F0C_h5EB0(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((ac = func_8003099C_h5EB0(i)) != 0) {
            ac->hC = 0x80;
            func_8009B0D8_h5EB0(ac->m, 0x80, ac->b1A);
            i++;
        }
    }
    if (D_8006B480_h5EB0 != 0 && (D_8006B480_h5EB0->h7E & 1)) {
        func_80096888_h5EB0(D_8006B480_h5EB0);
    }
}

s32 func_80096888_b145(u8 *) asm("func_80096888");
extern u8 *D_8006B480_b145 asm("D_8006B480");

void func_801C5FC8(void) {
    if ((D_8006B480_b145 != NULL) && (*(u16 *)(D_8006B480_b145 + 0x7E) & 1)) {
        func_80096888_b145(D_8006B480_b145);
    }
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b16(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C6044_b16() asm("func_801C6044");
void func_801C6008(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b16(4, func_801C6610_b13_1C6044_b16) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h6044;
typedef struct { Rect_h5FDC_h6044 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h6044;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h6044;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h6044;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h6044;
extern s32 D_8007EE0C_h6044 asm("D_8007EE0C");
extern u16 D_1F800010_h6044 asm("D_1F800010");
extern u8 *D_1F800014_h6044 asm("D_1F800014");
void GetDispEnv_h5FDC_h6044(DispEnv_h5FDC_h6044 *) asm("GetDispEnv");
void func_80033F20_h6044(s16 *) asm("func_80033F20");
void func_80011574_h6044(void *) asm("func_80011574");
void func_80011554_h6044(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h6044(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h6044(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h6044(void *, Rect_h5FDC_h6044 *, s32, s32) asm("SetDrawMove");
void func_801C6044(s16 *a0) {
    DispEnv_h5FDC_h6044 env;
    Rect_h5FDC_h6044 rc;
    FT4_h5FDC_h6044 *p;
    F4_h5FDC_h6044 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h6044;
    GetDispEnv_h5FDC_h6044(&env);
    a0[0] -= D_1F800010_h6044;
    if (a0[0] < 0) {
        func_80033F20_h6044(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h6044 *)D_1F800014_h6044;
        D_1F800014_h6044 += sizeof(FT4_h5FDC_h6044);
        func_80011574_h6044(p);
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
        p->tpage = GetTPage_h5FDC_h6044(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h6044(ot, p);
        f = (F4_h5FDC_h6044 *)D_1F800014_h6044;
        D_1F800014_h6044 += sizeof(F4_h5FDC_h6044);
        func_80011554_h6044(f);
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
        AddPrim_h5FDC_h6044(ot, f);
        {
            Stp_h5FDC_h6044 *s = (Stp_h5FDC_h6044 *)D_1F800014_h6044;
            D_1F800014_h6044 += sizeof(Stp_h5FDC_h6044);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h6044(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h6044;
        D_1F800014_h6044 += 0x18;
        SetDrawMove_h5FDC_h6044(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h6044(ot, m);
        {
            Stp_h5FDC_h6044 *s = (Stp_h5FDC_h6044 *)D_1F800014_h6044;
            D_1F800014_h6044 += sizeof(Stp_h5FDC_h6044);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h6044(ot, s);
        }
    }
}

s32 func_80029C94_b146(s32 *) asm("func_80029C94");
s32 func_800B409C_b146() asm("func_800B409C");
extern s32 D_801C62EC_b146 asm("D_801C62EC");

void func_801C62B0(void) {
    func_80029C94_b146(&D_801C62EC_b146);
    func_800B409C_b146();
}
