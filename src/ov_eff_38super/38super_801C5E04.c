#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2; s32 w4, w8, wC; Kz_h5E04 *w10; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C661C_h5E04() asm("func_801C661C");
extern void func_801C6660_h5E04() asm("func_801C6660");
extern void func_801C6668_h5E04() asm("func_801C6668");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C6134_h5E04() asm("func_801C6134");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ev_h5E04 *e = a;
    Ac_h5E04 *ac;
    Tk_h5E04 *t;
    s32 i;

    switch (mode) {
    case 0x100:
        i = 0;
        while ((ac = func_800309D0_h5E04(i++)) != 0) {
            t = func_8003C630_h5E04(0x14, func_801C6134_h5E04);
            t->h0 = 0;
            t->h2 = e->u[2];
            t->w10 = ac->m;
            t->w4 = e->h[4];
        }
        break;
    case 0:
        func_801C661C_h5E04();
        break;
    case 1:
        func_801C6660_h5E04();
        break;
    case 2:
        func_801C6668_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80095928_b0(s32, s32) asm("func_80095928");
s32 func_80025044_b0(s32) asm("func_80025044");
extern s32 D_8007EE10_b0 asm("D_8007EE10");
extern s16 *D_800A123C_b0 asm("D_800A123C");
void func_801C5F04(s32 arg0)
{
  s32 sp10;
  s32 temp_v0;
  s16 *var_s0;
  s16 *var_s1;
  s32 var_s2;
  func_80095928_b0(arg0, (s32) (&sp10));
  var_s1 = D_800A123C_b0;
  var_s2 = 0;
  if (sp10 != 0)
  {
    do
    {
      var_s2 += 1;
      var_s0 = (void *) (2 + ((s32) var_s1));
      temp_v0 = *var_s1;
      *var_s0 = ((u16) (*var_s0)) + (func_80025044_b0((temp_v0 * 0x10) + (D_8007EE10_b0 * 8)) >> 6);
      var_s1 = (void *) (8 + ((s32) var_s1));
      var_s0 += 8;
    }
    while (var_s2 != sp10);
  }
}

INCLUDE_ASM("asm/ov_eff_38super/nonmatchings/38super_801C5E04", func_801C5F9C);

INCLUDE_ASM("asm/ov_eff_38super/nonmatchings/38super_801C5E04", func_801C6134);

s32 func_80029C68_b85(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b85() asm("func_8002E5B8");
extern s32 D_801C66AC_b85 asm("D_801C66AC");
extern s32 D_801C66DC_b85 asm("D_801C66DC");

void func_801C661C(void) {
    func_80029C68_b85(&D_801C66AC_b85);
    func_8002E5B8_b85();
    *(s16 *)(u8 *)(&D_801C66DC_b85) = 0;
    *(s16 *)((u8 *)(&D_801C66DC_b85) + 2) = -0x6C0;
    *(s16 *)((u8 *)(&D_801C66DC_b85) + 4) = 0;
}

void func_801C6660(void) {
}

s32 func_80029C94_b86(s32 *) asm("func_80029C94");
extern s32 D_801C66AC_b86 asm("D_801C66AC");

void func_801C6668(void) {
    func_80029C94_b86(&D_801C66AC_b86);
}
