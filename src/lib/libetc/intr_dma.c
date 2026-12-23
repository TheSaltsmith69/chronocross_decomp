#include "common.h"

extern u8 D_8006AD4C[];
extern volatile u32 *D_8006AD48_r asm("D_8006AD48");
void func_8002859C_r(void *, s32) asm("func_8002859C");
void *InterruptCallback_r(s32, void *) asm("InterruptCallback");
void func_80028370(void);
void *func_800284F0();
void *func_80028324(void) {
    func_8002859C_r(D_8006AD4C, 8);
    *D_8006AD48_r = 0;
    InterruptCallback_r(3, func_80028370);
    return func_800284F0;
}

typedef void (*Fn_h8370)(void);
extern volatile u32 *D_8006AD48_h8370 asm("D_8006AD48");
extern Fn_h8370 D_8006AD4C_h8370[] asm("D_8006AD4C");
extern volatile u32 *D_8006AD6C_h8370 asm("D_8006AD6C");
extern char D_8006280C_h8370[] asm("D_8006280C");
extern char D_80062828_h8370[] asm("D_80062828");
extern void func_80043B28_h8370(char *, ...) asm("func_80043B28");
void func_80028370(void) {
    s32 i;
    u32 m;

    while ((m = (*D_8006AD48_h8370 >> 24) & 0x7F) != 0) {
        for (i = 0; m != 0 && i < 7; i++, m >>= 1) {
            if (m & 1) {
                *D_8006AD48_h8370 &= (1 << (i + 24)) | 0xFFFFFF;
                if (D_8006AD4C_h8370[i] != 0) {
                    D_8006AD4C_h8370[i]();
                }
            }
        }
    }
    if ((*D_8006AD48_h8370 & 0xFF000000) == 0x80000000 || (*D_8006AD48_h8370 & 0x8000)) {
        func_80043B28_h8370(D_8006280C_h8370, *D_8006AD48_h8370);
        for (i = 0; i < 7; i++) {
            func_80043B28_h8370(D_80062828_h8370, i, D_8006AD6C_h8370[i * 4]);
        }
    }
}

extern void *D_8006AD4C_h84F0[] asm("D_8006AD4C");
extern volatile u32 *D_8006AD48_h84F0 asm("D_8006AD48");
void *func_800284F0(s32 i, void *f) {
    void *old = D_8006AD4C_h84F0[i];
    if (f != old) {
        if (f != 0) {
            D_8006AD4C_h84F0[i] = f;
            *D_8006AD48_h84F0 = (*D_8006AD48_h84F0 & 0xFFFFFF) | 0x800000 | (1 << (i + 16));
        } else {
            D_8006AD4C_h84F0[i] = 0;
            *D_8006AD48_h84F0 = ((*D_8006AD48_h84F0 & 0xFFFFFF) | 0x800000) & ~(1 << (i + 16));
        }
    }
    return old;
}

void func_8002859C(s32 *p, s32 n) {
    while (--n != -1) {
        *p++ = 0;
    }
}
