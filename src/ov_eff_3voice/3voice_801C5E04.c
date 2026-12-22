#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { s32 w0, w4; } El_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5F00_h5E04() asm("func_801C5F00");
extern void func_801C5F90_h5E04() asm("func_801C5F90");
extern void func_801C5F98_h5E04() asm("func_801C5F98");
extern El_h5E04 *func_80041F0C_h5E04(s32, s32) asm("func_80041F0C");
extern El_h5E04 *func_8002AAAC_h5E04(El_h5E04 *, s32) asm("func_8002AAAC");
extern void *func_80041F6C_h5E04(El_h5E04 *) asm("func_80041F6C");
extern void func_8002AD1C_h5E04(void *, s32, s32) asm("func_8002AD1C");
extern void func_8002A1DC_h5E04(void *, s32) asm("func_8002A1DC");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    El_h5E04 *e;

    switch (mode) {
    case 0x100:
        if (a->w[2] != 0) {
            e = func_8002AAAC_h5E04(func_80041F0C_h5E04(0x10, a->w[2]), 1);
            func_8002AD1C_h5E04(func_80041F6C_h5E04(e), a->h[6], 0);
            func_8002A1DC_h5E04(func_80041F6C_h5E04(e), e->w4);
        }
        break;
    case 0:
        func_801C5F00_h5E04();
        break;
    case 1:
        func_801C5F90_h5E04();
        break;
    case 2:
        func_801C5F98_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

/* twin of func_801C5F14 */
s32 func_80029C68_b4_b3(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b4_b3() asm("func_8002E5B8");
u8 *func_8003099C_b4_b3(s32) asm("func_8003099C");
s32 func_80041F0C_b4_b3(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b4_b3(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b4_b3(s32) asm("func_800B4058");
s32 func_800B417C_b4_b3() asm("func_800B417C");
extern s32 D_801C6004_b4_1C5FEC_b3 asm("D_801C5FEC");
void func_801C5F00(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b4_b3(&D_801C6004_b4_1C5FEC_b3);
  func_8002E5B8_b4_b3();
  func_800B4058_b4_b3(1);
  func_800B417C_b4_b3();
  if (func_80041F0C_b4_b3(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b4_b3(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b4_b3(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C5F90(void) {
}

s32 func_80029C94_b88(s32 *) asm("func_80029C94");
s32 func_800B409C_b88() asm("func_800B409C");
extern s32 D_801C5FEC_b88 asm("D_801C5FEC");

void func_801C5F98(void) {
    func_80029C94_b88(&D_801C5FEC_b88);
    func_800B409C_b88();
}
