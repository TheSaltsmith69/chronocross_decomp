#include "common.h"

extern volatile u32 *D_80069C00_hSync asm("D_80069C00");
extern volatile s32 *D_80069C04_hSync asm("D_80069C04");
extern volatile s32 D_80069C08_hSync asm("D_80069C08");
extern s32 D_80069C0C_hSync asm("D_80069C0C");
extern volatile s32 D_8006AD38_hSync asm("D_8006AD38");
extern void func_80027A5C_hSync(s32, s32) asm("func_80027A5C");
s32 VSync(s32 mode) {
    volatile s32 h;
    u32 st;
    s32 dt;
    s32 t;

    st = *D_80069C00_hSync;
    do {
        h = *D_80069C04_hSync;
    } while (h != *D_80069C04_hSync);
    dt = (h - D_80069C08_hSync) & 0xFFFF;
    if (mode < 0) {
        return D_8006AD38_hSync;
    }
    if (mode == 1) {
        return dt;
    }
    t = mode > 0 ? D_80069C0C_hSync - (1 - mode) : D_80069C0C_hSync;
    func_80027A5C_hSync(t, mode > 0 ? mode - 1 : 0);
    st = *D_80069C00_hSync;
    func_80027A5C_hSync(D_8006AD38_hSync + 1, 1);
    if (st & 0x400000) {
        if ((s32)(st ^ *D_80069C00_hSync) >= 0) {
            do {
            } while (!((st ^ *D_80069C00_hSync) & 0x80000000));
        }
    }
    D_80069C0C_hSync = D_8006AD38_hSync;
    do {
        D_80069C08_hSync = *D_80069C04_hSync;
    } while (D_80069C08_hSync != *D_80069C04_hSync);
    return dt;
}

extern volatile s32 D_8006AD38_w asm("D_8006AD38");
extern char D_8006278C[];
void puts(char *);
void ChangeClearPAD_w(s32) asm("ChangeClearPAD");
void ChangeClearRCnt_w(s32, s32) asm("ChangeClearRCnt");
void func_80027A5C(s32 n, s32 t) {
    volatile s32 cnt = t << 15;
    while (D_8006AD38_w < n) {
        if (--cnt == -1) {
            puts(D_8006278C);
            ChangeClearPAD_w(0);
            ChangeClearRCnt_w(3, 0);
            return;
        }
    }
}
