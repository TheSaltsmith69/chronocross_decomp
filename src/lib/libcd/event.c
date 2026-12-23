#include "common.h"

extern s32 func_80049C80_hInit(void) asm("func_80049C80");
extern s32 func_80049CBC_hInit(void) asm("func_80049CBC");
extern s32 func_80049CE4_hInit(void) asm("func_80049CE4");
extern s32 func_80049D0C_hInit(void) asm("func_80049D0C");
extern void *D_80064280_hInit asm("D_80064280");
extern void *D_80064284_hInit asm("D_80064284");
extern void *D_8006B4D0_hInit asm("D_8006B4D0");
extern s32 D_8006B4D4_hInit asm("D_8006B4D4");
extern s32 func_80043B28_hInit(char *) asm("func_80043B28");
extern char D_80063B50_hInit[] asm("D_80063B50");
s32 CdInit(void) {
    s32 i = 4;
    do {
loop:
    if (func_80049C80_hInit() == 1) {
        D_80064280_hInit = func_80049CBC_hInit;
        D_80064284_hInit = func_80049CE4_hInit;
        D_8006B4D0_hInit = func_80049D0C_hInit;
        D_8006B4D4_hInit = 0;
        return 1;
    }
    } while (0);
    switch (--i) {
    default:
        goto loop;
    case -1:
        break;
    }
    func_80043B28_hInit(D_80063B50_hInit);
    return 0;
}

s32 CD_init(void);
s32 CD_initvol(void);
s32 func_80049C80(void) {
    if (CD_init() != 0) {
        return 0;
    }
    return CD_initvol() == 0;
}

void DeliverEvent(u32, s32);
void func_80049CBC(void) {
    DeliverEvent(0xF0000003, 0x20);
}

void DeliverEvent(u32, s32);
void func_80049CE4(void) {
    DeliverEvent(0xF0000003, 0x40);
}

void DeliverEvent(u32, s32);
void func_80049D0C(void) {
    DeliverEvent(0xF0000003, 0x40);
}
