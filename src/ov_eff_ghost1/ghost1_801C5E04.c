#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b702(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b702(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5FC0_b702(void) asm("func_801C5FC0");
void func_801C6248_b0_1C6270_b702(void) asm("func_801C6270");
void func_801C5FA0_b0_1C5FC8_b702(s32, u8 *) asm("func_801C5FC8");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C5FC8_b702(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b702();
        break;
    case 1:
        func_801C5F98_b0_1C5FC0_b702();
        break;
    case 2:
        func_801C6248_b0_1C6270_b702();
        ret = func_8002CEB4_b0_b702(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b702(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { u8 p[0x2A]; u16 h2A; } Kz_h5EB0;
typedef struct { Kz_h5EB0 *m; s16 h4, h6, h8, hA, hC, hE; u8 p10[4]; u32 w14; u16 h18; u8 b1A, b1B; } Ac_h5EB0;
extern u8 D_801C62E8_h5EB0[] asm("D_801C62E8");
extern u16 D_1F800010_h5EB0 asm("D_1F800010");
extern void func_80029C68_h5EB0(void *) asm("func_80029C68");
extern void func_800B4058_h5EB0(s32) asm("func_800B4058");
extern void func_800B417C_h5EB0() asm("func_800B417C");
extern s32 func_80041F0C_h5EB0(s32, s32) asm("func_80041F0C");
extern Kz_h5EB0 *func_80041F6C_h5EB0(s32) asm("func_80041F6C");
extern void func_800961E4_h5EB0(Kz_h5EB0 *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80096238_h5EB0(Kz_h5EB0 *, s32, s32) asm("func_80096238");
extern void func_80096354_h5EB0(Kz_h5EB0 *, s16) asm("func_80096354");
extern void func_8009B0D8_h5EB0() asm("func_8009B0D8");
extern Ac_h5EB0 *func_8003099C_h5EB0(s32) asm("func_8003099C");
void func_801C5EB0(void) {
    s32 e, i;
    Kz_h5EB0 *k;
    Ac_h5EB0 *ac;

    func_80029C68_h5EB0(D_801C62E8_h5EB0);
    func_800B4058_h5EB0(1);
    func_800B417C_h5EB0();
    e = func_80041F0C_h5EB0(0x14, 0x30746361);
    if (e != 0) {
        k = func_80041F6C_h5EB0(e);
        func_800961E4_h5EB0(k, 1, 0, 0x1C0, 0x100);
        func_80096238_h5EB0(k, 0x100, 0xE2);
        func_80096354_h5EB0(k, D_1F800010_h5EB0 * k->h2A);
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
}

void func_801C5FC0(void) {
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b15(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C6004_b15() asm("func_801C6004");
void func_801C5FC8(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b15(4, func_801C6610_b13_1C6004_b15) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h6004;
typedef struct { Rect_h5FDC_h6004 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h6004;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h6004;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h6004;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h6004;
extern s32 D_8007EE0C_h6004 asm("D_8007EE0C");
extern u16 D_1F800010_h6004 asm("D_1F800010");
extern u8 *D_1F800014_h6004 asm("D_1F800014");
void GetDispEnv_h5FDC_h6004(DispEnv_h5FDC_h6004 *) asm("GetDispEnv");
void func_80033F20_h6004(s16 *) asm("func_80033F20");
void func_80011574_h6004(void *) asm("func_80011574");
void func_80011554_h6004(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h6004(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h6004(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h6004(void *, Rect_h5FDC_h6004 *, s32, s32) asm("SetDrawMove");
void func_801C6004(s16 *a0) {
    DispEnv_h5FDC_h6004 env;
    Rect_h5FDC_h6004 rc;
    FT4_h5FDC_h6004 *p;
    F4_h5FDC_h6004 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h6004;
    GetDispEnv_h5FDC_h6004(&env);
    a0[0] -= D_1F800010_h6004;
    if (a0[0] < 0) {
        func_80033F20_h6004(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h6004 *)D_1F800014_h6004;
        D_1F800014_h6004 += sizeof(FT4_h5FDC_h6004);
        func_80011574_h6004(p);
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
        p->tpage = GetTPage_h5FDC_h6004(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h6004(ot, p);
        f = (F4_h5FDC_h6004 *)D_1F800014_h6004;
        D_1F800014_h6004 += sizeof(F4_h5FDC_h6004);
        func_80011554_h6004(f);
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
        AddPrim_h5FDC_h6004(ot, f);
        {
            Stp_h5FDC_h6004 *s = (Stp_h5FDC_h6004 *)D_1F800014_h6004;
            D_1F800014_h6004 += sizeof(Stp_h5FDC_h6004);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h6004(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h6004;
        D_1F800014_h6004 += 0x18;
        SetDrawMove_h5FDC_h6004(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h6004(ot, m);
        {
            Stp_h5FDC_h6004 *s = (Stp_h5FDC_h6004 *)D_1F800014_h6004;
            D_1F800014_h6004 += sizeof(Stp_h5FDC_h6004);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h6004(ot, s);
        }
    }
}

typedef struct { void *a, *b; s32 c; } E6270_h6270;
typedef struct { u8 pad[0x148]; E6270_h6270 e[8]; } S6270_h6270;
extern S6270_h6270 *D_8006B480_h6270 asm("D_8006B480");
extern u8 D_801C62E8_h6270[] asm("D_801C62E8");
extern void func_800B409C_h6270() asm("func_800B409C");
extern void func_80029C94_h6270() asm("func_80029C94");
void func_801C6270(void) {
    S6270_h6270 *p = D_8006B480_h6270;
    s32 i;
    func_800B409C_h6270();
    for (i = 0; i < 8; i++) {
        p->e[i].a = &p->e[i];
        p->e[i].b = &p->e[i];
        p->e[i].c = 0;
    }
    func_80029C94_h6270(D_801C62E8_h6270);
}
