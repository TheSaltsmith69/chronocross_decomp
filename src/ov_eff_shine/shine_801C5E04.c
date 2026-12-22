#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2; u8 b4, b5, b6, b7, b8, b9, bA, bB; Ac_h5E04 *wC; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5F88_h5E04() asm("func_801C5F88");
extern void func_801C6010_h5E04() asm("func_801C6010");
extern void func_801C615C_h5E04() asm("func_801C615C");
extern Ac_h5E04 *func_8003099C_h5E04(s32) asm("func_8003099C");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C6018_h5E04() asm("func_801C6018");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Tk_h5E04 *t;
    Ac_h5E04 *ac;
    Kz_h5E04 *k;

    switch (mode) {
    case 0x101:
        if (func_8003099C_h5E04(1) != 0) {
            t = func_8003C630_h5E04(0x10, func_801C6018_h5E04);
            t->h0 = 0;
            t->h2 = a->u[2];
            t->b8 = a->b[8];
            t->b9 = a->b[9];
            t->bA = a->b[10];
            ac = func_8003099C_h5E04(1);
            t->wC = ac;
            k = ac->m;
            t->b4 = k->b2C;
            t->b5 = k->b2D;
            t->b6 = k->b2E;
            func_801C6018_h5E04(t);
        }
        break;
    case 0x100:
        t = func_8003C630_h5E04(0x10, func_801C6018_h5E04);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->b8 = a->b[8];
        t->b9 = a->b[9];
        t->bA = a->b[10];
        ac = func_8003099C_h5E04(0);
        t->wC = ac;
        k = ac->m;
        t->b4 = k->b2C;
        t->b5 = k->b2D;
        t->b6 = k->b2E;
        func_801C6018_h5E04(t);
        break;
    case 0:
        func_801C5F88_h5E04();
        break;
    case 1:
        func_801C6010_h5E04();
        break;
    case 2:
        func_801C615C_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80029C68_b8(s32 *) asm("func_80029C68");
u8 *func_8003099C_b8(s32) asm("func_8003099C");
s32 func_80041F0C_b8(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b8(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b8(s32) asm("func_800B4058");
s32 func_800B417C_b8() asm("func_800B417C");
extern s32 D_801C61C0_b8 asm("D_801C61C0");
void func_801C5F88(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b8(&D_801C61C0_b8);
  func_800B4058_b8(1);
  func_800B417C_b8();
  if (func_80041F0C_b8(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b8(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b8(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C6010(void) {
}

typedef struct { u8 r, g, b, a; } C2C334_h6018;
extern s16 D_1F800010_h6018 asm("D_1F800010");
void f_33F20_h6018(void *) asm("func_80033F20");
typedef struct { s16 cur; s16 total; C2C334_h6018 from; C2C334_h6018 to; u8 **obj; } F2CD70_h6018;
void func_801C6018(F2CD70_h6018 *arg0) {
    C2C334_h6018 c;
    u8 *o;
    if (D_1F800010_h6018 != 0) {
        o = *arg0->obj;
        if (arg0->total != 0) {
            c.r = arg0->from.r + (arg0->to.r - arg0->from.r) * arg0->cur / arg0->total;
            c.g = arg0->from.g + (arg0->to.g - arg0->from.g) * arg0->cur / arg0->total;
            c.b = arg0->from.b + (arg0->to.b - arg0->from.b) * arg0->cur / arg0->total;
        }
        arg0->cur += D_1F800010_h6018;
        if (arg0->total < arg0->cur) {
            c = arg0->to;
            f_33F20_h6018(arg0);
        }
        o[0x2C] = c.r;
        o[0x2D] = c.g;
        o[0x2E] = c.b;
    }
}

s32 func_80029C94_b197(s32 *) asm("func_80029C94");
s32 func_800B409C_b197() asm("func_800B409C");
extern s32 D_801C61C0_b197 asm("D_801C61C0");

void func_801C615C(void) {
    func_80029C94_b197(&D_801C61C0_b197);
    func_800B409C_b197();
}
