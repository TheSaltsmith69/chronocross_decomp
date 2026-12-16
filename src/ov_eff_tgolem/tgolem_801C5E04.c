#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b713(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b713(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5EDC_b713(void) asm("func_801C5EDC");
void func_801C6248_b0_1C6510_b713(void) asm("func_801C6510");
void func_801C5FA0_b0_1C5EE4_b713(s32, u8 *) asm("func_801C5EE4");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C5EE4_b713(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b713();
        break;
    case 1:
        func_801C5F98_b0_1C5EDC_b713();
        break;
    case 2:
        func_801C6248_b0_1C6510_b713();
        ret = func_8002CEB4_b0_b713(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b713(mode, arg1);
        break;
    }
    return ret;
}

s32 func_80029C68_b217(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b217() asm("func_8002E5B8");
extern s32 D_801C655C_b217 asm("D_801C655C");

void func_801C5EB0(void) {
    func_80029C68_b217(&D_801C655C_b217);
    func_8002E5B8_b217();
}

void func_801C5EDC(void) {
}

s32 func_8002A228_b4(s32) asm("func_8002A228");
u8 *func_8003C630_b4(s32, s32 *) asm("func_8003C630");
s32 func_80041F6C_b4(s32) asm("func_80041F6C");
s32 func_8004227C_b4(s32, s32, s32) asm("func_8004227C");
extern u8 *D_8006AF4C_b4 asm("D_8006AF4C");
void func_801C5F7C_b4() asm("func_801C5F7C");
void func_801C5EE4(s32 arg0, u8 *arg1)
{
  s32 temp_s1;
  u8 *temp_v0;
  temp_s1 = func_8004227C_b4(0x14, 0, (*((s32 *) (D_8006AF4C_b4 + 8))) & 0x3F);
  temp_v0 = func_8003C630_b4(0x14, func_801C5F7C_b4);
  *((s16 *) temp_v0) = 0;
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) (arg1 + 4)));
  *((s32 *) (temp_v0 + 0xC)) = func_80041F6C_b4(temp_s1);
  *((u16 *) (temp_v0 + 0x10)) = (u16) (*((u16 *) (arg1 + 8)));
  *((u16 *) (temp_v0 + 0x12)) = (u16) (*((u16 *) (arg1 + 0xA)));
  func_8002A228_b4(0x70617274);
}

INCLUDE_ASM("asm/ov_eff_tgolem/nonmatchings/tgolem_801C5E04", func_801C5F7C);

s32 func_80029C94_b218(s32 *) asm("func_80029C94");
extern s32 D_801C655C_b218 asm("D_801C655C");

void func_801C6510(void) {
    func_80029C94_b218(&D_801C655C_b218);
}
