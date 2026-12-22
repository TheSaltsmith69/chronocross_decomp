#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0/1/2 run hooks, 0x100/0x101 do nothing, anything else goes to the default
 * handler. Modes 0, 1, 0x100 and 0x101 return `ret` unset (the original returns $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5F84();
        break;
    case 1:
        func_801C6110();
        break;
    case 2:
        func_801C6118();
        ret = func_8002CEB4(2, arg1);
        break;
    case 0x100:
    case 0x101:
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

/* twin of func_801C5EAC */
u8 *func_800A9E48_b1_b0() asm("func_800A9E48");
extern s8 D_8006B479_b1_b0 asm("D_8006B479");
extern s32 D_801C620C_b1_1C6184_b0 asm("D_801C6184");
extern u8 D_801C625C_b1_1C61D4_b0[] asm("D_801C61D4");
u8 *func_801C5EAC(s32 arg0)
{
  D_8006B479_b1_b0 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b1_b0();
  }
  if (arg0 >= D_801C620C_b1_1C6184_b0) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C625C_b1_1C61D4_b0);
}

/* twin of func_801C5EAC */
u8 *func_800A9E48_b1_0A9E24_b6() asm("func_800A9E24");
extern s8 D_8006B479_b1_b6 asm("D_8006B479");
extern s32 D_801C620C_b1_1C6188_b6 asm("D_801C6188");
extern u8 D_801C625C_b1_1C64D4_b6[] asm("D_801C64D4");
u8 *func_801C5F18(s32 arg0)
{
  D_8006B479_b1_b6 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b1_0A9E24_b6();
  }
  if (arg0 >= D_801C620C_b1_1C6188_b6) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C625C_b1_1C64D4_b6);
}

typedef struct { s32 w[12]; } Ac_h5F84;
extern s32 D_801C618C_h5F84[] asm("D_801C618C");
extern void func_80029C68_h5F84(void *) asm("func_80029C68");
extern s32 D_801C6184_h5F84 asm("D_801C6184");
extern Ac_h5F84 D_801C61D4_h5F84[] asm("D_801C61D4");
extern s32 D_8006B1F8_h5F84 asm("D_8006B1F8");
extern s32 D_801C67D8_h5F84 asm("D_801C67D8");
extern s32 D_8006B1FC_h5F84 asm("D_8006B1FC");
extern s32 D_801C67D4_h5F84 asm("D_801C67D4");
extern Ac_h5F84 *func_800309D0_h5F84(s32) asm("func_800309D0");
extern s32 D_801C6188_h5F84 asm("D_801C6188");
extern Ac_h5F84 D_801C64D4_h5F84[] asm("D_801C64D4");
extern Ac_h5F84 *func_8003099C_h5F84(s32) asm("func_8003099C");
extern void func_800308F8_h5F84(void *) asm("func_800308F8");
extern void func_80030904_h5F84(void *) asm("func_80030904");
extern void func_801C5F18_h5F84() asm("func_801C5F18");
extern void func_801C5EAC_h5F84() asm("func_801C5EAC");
extern void func_8002E5B8_h5F84() asm("func_8002E5B8");
void func_801C5F84(void) {
    func_80029C68_h5F84(D_801C618C_h5F84);
    D_801C6184_h5F84 = 0;
    D_801C67D8_h5F84 = D_8006B1F8_h5F84;
    D_801C67D4_h5F84 = D_8006B1FC_h5F84;
    while (func_800309D0_h5F84(D_801C6184_h5F84) != 0) {
        D_801C61D4_h5F84[D_801C6184_h5F84] = *func_800309D0_h5F84(D_801C6184_h5F84);
        D_801C6184_h5F84++;
    }
    D_801C6188_h5F84 = 0;
    while (func_8003099C_h5F84(D_801C6188_h5F84) != 0) {
        D_801C64D4_h5F84[D_801C6188_h5F84] = *func_8003099C_h5F84(D_801C6188_h5F84);
        D_801C6188_h5F84++;
    }
    func_800308F8_h5F84(func_801C5F18_h5F84);
    func_80030904_h5F84(func_801C5EAC_h5F84);
    func_8002E5B8_h5F84();
}

void func_801C6110(void) {
}

s32 func_80029C94_b116(s32 *) asm("func_80029C94");
s32 func_800308F8_b116(s32) asm("func_800308F8");
s32 func_80030904_b116(s32) asm("func_80030904");
extern s32 D_801C618C_b116 asm("D_801C618C");
extern s32 D_801C67D4_b116 asm("D_801C67D4");
extern s32 D_801C67D8_b116 asm("D_801C67D8");

void func_801C6118(void) {
    func_80029C94_b116(&D_801C618C_b116);
    func_800308F8_b116(D_801C67D8_b116);
    func_80030904_b116(D_801C67D4_b116);
}
