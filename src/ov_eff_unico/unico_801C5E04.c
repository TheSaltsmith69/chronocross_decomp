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
        func_801C6198();
        break;
    case 2:
        func_801C61A0();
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

u8 *func_800A9E48_b1() asm("func_800A9E48");
extern s8 D_8006B479_b1 asm("D_8006B479");
extern s32 D_801C620C_b1 asm("D_801C620C");
extern u8 D_801C625C_b1[] asm("D_801C625C");
u8 *func_801C5EAC(s32 arg0)
{
  D_8006B479_b1 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b1();
  }
  if (arg0 >= D_801C620C_b1) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C625C_b1);
}

u8 *func_800A9E24_b5() asm("func_800A9E24");
extern s8 D_8006B479_b5 asm("D_8006B479");
extern s32 D_801C6210_b5 asm("D_801C6210");
extern u8 D_801C655C_b5[] asm("D_801C655C");
u8 *func_801C5F18(s32 arg0)
{
  D_8006B479_b5 = 1;
  if (arg0 < 0)
  {
    return func_800A9E24_b5();
  }
  if (arg0 >= D_801C6210_b5) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C655C_b5);
}

typedef struct { s16 x, y, z, w; } S4_h5F84;
typedef struct { s32 x, y, z, w; } V4_h5F84;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h5F84;
typedef struct { s32 w0; s16 h4, h6, h8, hA; s32 w[9]; } Ac_h5F84;
extern void func_80031AC0_h5F84(Mt_h5F84 *, s32, s32) asm("func_80031AC0");
extern s32 D_801C6210_h5F84 asm("D_801C6210");
extern Ac_h5F84 D_801C655C_h5F84[] asm("D_801C655C");
extern s32 D_8006B1F8_h5F84 asm("D_8006B1F8");
extern s32 D_801C6860_h5F84 asm("D_801C6860");
extern s32 D_8006B1FC_h5F84 asm("D_8006B1FC");
extern s32 D_801C685C_h5F84 asm("D_801C685C");
extern Ac_h5F84 *func_800309D0_h5F84(s32) asm("func_800309D0");
extern Ac_h5F84 *func_80030934_h5F84(s32) asm("func_80030934");
extern void Square0_h5F84(V4_h5F84 *, V4_h5F84 *) asm("Square0");
extern s32 SquareRoot0_h5F84(s32) asm("SquareRoot0");
extern s32 D_801C620C_h5F84 asm("D_801C620C");
extern Ac_h5F84 D_801C625C_h5F84 asm("D_801C625C");
extern void func_801C5F18_h5F84() asm("func_801C5F18");
extern void func_801C5EAC_h5F84() asm("func_801C5EAC");
extern void func_800308F8_h5F84(void *) asm("func_800308F8");
extern void func_80030904_h5F84(void *) asm("func_80030904");
extern u8 D_801C6214_h5F84[] asm("D_801C6214");
extern void func_80029C68_h5F84(void *) asm("func_80029C68");
extern void func_8002E5B8_h5F84(void) asm("func_8002E5B8");
void func_801C5F84(void) {
    S4_h5F84 v;
    s32 unused[6];
    V4_h5F84 d, q;
    Mt_h5F84 m;
    s32 b = 0x7FFF;
    s32 i, r;
    Ac_h5F84 *c, *bc;

    func_80031AC0_h5F84(&m, 0x19, 0);
    D_801C6210_h5F84 = 0;
    v.x = m.t[0];
    v.y = m.t[1];
    v.z = m.t[2];
    D_801C6860_h5F84 = D_8006B1F8_h5F84;
    D_801C685C_h5F84 = D_8006B1FC_h5F84;
    while (func_800309D0_h5F84(D_801C6210_h5F84) != 0) {
        D_801C655C_h5F84[D_801C6210_h5F84] = *func_800309D0_h5F84(D_801C6210_h5F84);
        D_801C6210_h5F84++;
    }
    i = 0;
    while ((c = func_80030934_h5F84(i++)) != 0) {
        d.x = v.x - c->h4;
        d.y = v.y - c->h6;
        d.z = v.z - c->h8;
        Square0_h5F84(&d, &q);
        r = SquareRoot0_h5F84(q.x + q.y + q.z);
        if (r < b) {
            b = r;
            bc = c;
        }
    }
    D_801C620C_h5F84 = 1;
    D_801C625C_h5F84 = *bc;
    func_800308F8_h5F84(func_801C5F18_h5F84);
    func_80030904_h5F84(func_801C5EAC_h5F84);
    func_80029C68_h5F84(D_801C6214_h5F84);
    func_8002E5B8_h5F84();
}

void func_801C6198(void) {
}

s32 func_80029C94_b225(s32 *) asm("func_80029C94");
s32 func_800308F8_b225(s32) asm("func_800308F8");
s32 func_80030904_b225(s32) asm("func_80030904");
extern s32 D_801C6214_b225 asm("D_801C6214");
extern s32 D_801C685C_b225 asm("D_801C685C");
extern s32 D_801C6860_b225 asm("D_801C6860");

void func_801C61A0(void) {
    func_80029C94_b225(&D_801C6214_b225);
    func_800308F8_b225(D_801C6860_b225);
    func_80030904_b225(D_801C685C_b225);
}
