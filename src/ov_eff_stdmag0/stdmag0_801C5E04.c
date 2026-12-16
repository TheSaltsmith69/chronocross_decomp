#include "common.h"

s32 func_8002CEB4(s32, s32);
void func_801C5EAC(void);
void func_801C5ED8(void);
void func_801C5EE0(void);

/* Effect entry: mode 0/1/2 run hooks, 0x100/0x101 do nothing, anything else goes to the default
 * handler. Modes 0, 1, 0x100 and 0x101 return `ret` unset (the original returns $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5EAC();
        break;
    case 1:
        func_801C5ED8();
        break;
    case 2:
        func_801C5EE0();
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

s32 func_80029C68_b204(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b204() asm("func_8002E5B8");
extern s32 D_801C5F2C_b204 asm("D_801C5F2C");

void func_801C5EAC(void) {
    func_80029C68_b204(&D_801C5F2C_b204);
    func_8002E5B8_b204();
}

void func_801C5ED8(void) {
}

s32 func_80029C94_b205(s32 *) asm("func_80029C94");
extern s32 D_801C5F2C_b205 asm("D_801C5F2C");

void func_801C5EE0(void) {
    func_80029C94_b205(&D_801C5F2C_b205);
}
