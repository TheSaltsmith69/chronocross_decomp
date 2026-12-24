#include "effect.h"

extern u8 D_801C5F98[];

void func_801C5EAC(void);
void func_801C5F3C(void);
void func_801C5F44(void);

/* Effect entry: mode 0/1/2 run hooks, 0x100/0x101 do nothing, anything else goes to the default
 * handler. Modes 0, 1, 0x100 and 0x101 return `ret` unset (the original returns $s0). */
s32 func_801C5E04(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5EAC();
        break;
    case 1:
        func_801C5F3C();
        break;
    case 2:
        func_801C5F44();
        ret = func_8002CEB4(2, msg);
        break;
    case 0x100:
    case 0x101:
        break;
    default:
        ret = func_8002CEB4(mode, msg);
        break;
    }
    return ret;
}

void func_801C5EAC(void) {
    BattleChar *c;
    s32 i;

    func_80029C68(D_801C5F98);
    func_8002E5B8();
    func_800B4058(1);
    func_800B417C();
    if (func_80041F0C(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = func_8003099C(i)) != 0) {
            c->hC = 0x80;
            func_8009B0D8(c->actor, 0x80, c->b1A);
            i++;
        }
    }
}

void func_801C5F3C(void) {
}

void func_801C5F44(void) {
    func_80029C94(D_801C5F98);
    func_800B409C();
}
