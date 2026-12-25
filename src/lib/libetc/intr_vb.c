#include "common.h"

extern volatile u32 *D_8006AD3C_r asm("D_8006AD3C");
extern s32 D_8006AD38_r asm("D_8006AD38");
void vsyncMemClear_r(void *, s32) asm("vsyncMemClear");
void *InterruptCallback_v(s32, void *) asm("InterruptCallback");
void trapIntrVSync(void);
extern s32 D_8006AD18[];
void setIntrVSync(s32 i, s32 f);
void *startIntrVSync(void) {
    *D_8006AD3C_r = 0x100;
    D_8006AD38_r = 0;
    vsyncMemClear_r(D_8006AD18, 8);
    InterruptCallback_v(0, trapIntrVSync);
    return setIntrVSync;
}

extern s32 D_8006AD38_c asm("D_8006AD38");
extern void (*D_8006AD18_c[8])(void) asm("D_8006AD18");
void trapIntrVSync(void) {
    s32 i;
    D_8006AD38_c++;
    for (i = 0; i < 8; i++) {
        if (D_8006AD18_c[i] != 0) {
            D_8006AD18_c[i]();
        }
    }
}

extern s32 D_8006AD18[];
void setIntrVSync(s32 i, s32 f) {
    if (f != D_8006AD18[i]) {
        D_8006AD18[i] = f;
    }
}

void vsyncMemClear(s32 *p, s32 n)
{
    s32 i;

    for (i = n - 1; i != -1; i--) {
        *p++ = 0;
    }
}
