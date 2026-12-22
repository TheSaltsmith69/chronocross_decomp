#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5F14_h5E04() asm("func_801C5F14");
extern void func_801C5FA4_h5E04() asm("func_801C5FA4");
extern void func_801C5FAC_h5E04() asm("func_801C5FAC");
extern Ac_h5E04 *func_8003099C_h5E04(s32) asm("func_8003099C");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ac_h5E04 *ac;
    s32 i;

    switch (mode) {
    case 0x100:
        i = 0;
        while ((ac = func_8003099C_h5E04(i++)) != 0) {
            ac->m->h7E &= 0xFDFF;
        }
        break;
    case 0x101:
        i = 0;
        while ((ac = func_8003099C_h5E04(i++)) != 0) {
            ac->m->h7E |= 0x200;
        }
        break;
    case 0:
        func_801C5F14_h5E04();
        break;
    case 1:
        func_801C5FA4_h5E04();
        break;
    case 2:
        func_801C5FAC_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80029C68_b4(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b4() asm("func_8002E5B8");
u8 *func_8003099C_b4(s32) asm("func_8003099C");
s32 func_80041F0C_b4(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b4(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b4(s32) asm("func_800B4058");
s32 func_800B417C_b4() asm("func_800B417C");
extern s32 D_801C6004_b4 asm("D_801C6004");
void func_801C5F14(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b4(&D_801C6004_b4);
  func_8002E5B8_b4();
  func_800B4058_b4(1);
  func_800B417C_b4();
  if (func_80041F0C_b4(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b4(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b4(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C5FA4(void) {
}

s32 func_80029C94_b202(s32 *) asm("func_80029C94");
s32 func_800B409C_b202() asm("func_800B409C");
extern s32 D_801C6004_b202 asm("D_801C6004");

void func_801C5FAC(void) {
    func_80029C94_b202(&D_801C6004_b202);
    func_800B409C_b202();
}
