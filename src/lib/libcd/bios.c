#include "common.h"

INCLUDE_RODATA("asm/nonmatchings/lib/libcd/bios", D_80062668);

INCLUDE_RODATA("asm/nonmatchings/lib/libcd/bios", D_80062678);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", func_80023744);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_sync);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_ready);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_cw);

extern s8 *D_80064544_b7 asm("D_80064544");
extern u8 *D_80064548_b7 asm("D_80064548");
extern u8 *D_8006454C_b7 asm("D_8006454C");
extern u8 *D_80064550_b7 asm("D_80064550");

s32 CD_vol(u8 *arg0) {
    *D_80064544_b7 = 2;
    *D_8006454C_b7 = *(u8 *)arg0;
    *D_80064550_b7 = *(u8 *)(arg0 + 1);
    *D_80064544_b7 = 3;
    *D_80064548_b7 = *(u8 *)(arg0 + 2);
    *D_8006454C_b7 = *(u8 *)(arg0 + 3);
    *D_80064550_b7 = 0x20;
    return 0;
}

typedef struct { u8 b0, b1, b2; } Al_hlush;
extern volatile u8 *D_80064544_hlush asm("D_80064544");
extern volatile u8 *D_80064550_hlush asm("D_80064550");
extern volatile u8 *D_8006454C_hlush asm("D_8006454C");
extern volatile Al_hlush D_8006455C_hlush asm("D_8006455C");
extern volatile u32 *D_80064554_hlush asm("D_80064554");
void CD_flush(void) {
    *D_80064544_hlush = 1;
    while (*D_80064550_hlush & 7) {
        *D_80064544_hlush = 1;
        *D_80064550_hlush = 7;
        *D_8006454C_hlush = 7;
    }
    D_8006455C_hlush.b1 = D_8006455C_hlush.b2 = 0;
    D_8006455C_hlush.b0 = 2;
    *D_80064544_hlush = 0;
    *D_80064550_hlush = 0;
    *D_80064554_hlush = 0x1325;
}

typedef struct { u8 p[0x180]; u16 h180, h182; u8 p1[0x26]; u16 h1AA; u8 p2[4]; u16 h1B0, h1B2; u8 p3[4]; u16 h1B8, h1BA; } Sp_htvol;
extern volatile u8 *D_80064544_htvol asm("D_80064544");
extern volatile u8 *D_80064550_htvol asm("D_80064550");
extern volatile u8 *D_8006454C_htvol asm("D_8006454C");
extern volatile u8 *D_80064548_htvol asm("D_80064548");
extern volatile u32 *D_80064554_htvol asm("D_80064554");
extern volatile u32 *D_80064578_htvol asm("D_80064578");
extern volatile u32 *D_8006457C_htvol asm("D_8006457C");
extern volatile u32 *D_80064580_htvol asm("D_80064580");
extern volatile u32 *D_80064584_htvol asm("D_80064584");
extern volatile u32 *D_80064588_htvol asm("D_80064588");
extern volatile Sp_htvol *D_80064558_htvol asm("D_80064558");
s32 CD_initvol(void) {
    u8 v[4];

    if (D_80064558_htvol->h1B8 == 0 && D_80064558_htvol->h1BA == 0) {
        D_80064558_htvol->h180 = 0x3FFF;
        D_80064558_htvol->h182 = 0x3FFF;
    }
    D_80064558_htvol->h1B0 = 0x3FFF;
    D_80064558_htvol->h1B2 = 0x3FFF;
    D_80064558_htvol->h1AA = 0xC001;
    v[0] = v[2] = 0x80;
    v[1] = v[3] = 0;
    *D_80064544_htvol = 2;
    *D_8006454C_htvol = v[0];
    *D_80064550_htvol = v[1];
    *D_80064544_htvol = 3;
    *D_80064548_htvol = v[2];
    *D_8006454C_htvol = v[3];
    *D_80064550_htvol = 0x20;
    return 0;
}

s32 InterruptCallback_b8(s32, s32 *) asm("InterruptCallback");
s32 ResetCallback_b8() asm("ResetCallback");
extern s32 D_80064280_b8 asm("D_80064280");
extern s32 D_80064284_b8 asm("D_80064284");
extern s32 D_8006428C_b8 asm("D_8006428C");
extern s32 D_80064290_b8 asm("D_80064290");
void func_80024DD4_b8() asm("func_80024DD4");

void CD_initintr(void) {
    D_80064284_b8 = 0;
    D_80064280_b8 = 0;
    D_80064290_b8 = 0;
    D_8006428C_b8 = 0;
    ResetCallback_b8();
    InterruptCallback_b8(2, func_80024DD4_b8);
}

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_init);

INCLUDE_ASM("asm/nonmatchings/lib/libcd/bios", CD_datasync);

extern volatile u8 *D_80064544_hctor asm("D_80064544");
extern volatile u8 *D_80064550_hctor asm("D_80064550");
extern volatile u8 *D_8006454C_hctor asm("D_8006454C");
extern volatile u8 *D_80064548_hctor asm("D_80064548");
extern volatile u32 *D_80064554_hctor asm("D_80064554");
extern volatile u32 *D_80064578_hctor asm("D_80064578");
extern volatile u32 *D_8006457C_hctor asm("D_8006457C");
extern volatile u32 *D_80064580_hctor asm("D_80064580");
extern volatile u32 *D_80064584_hctor asm("D_80064584");
extern volatile u32 *D_80064588_hctor asm("D_80064588");
s32 CD_getsector(u32 a, u32 n) {
    *D_80064544_hctor = 0;
    *D_80064550_hctor = 0x80;
    *D_80064578_hctor = 0x20943;
    *D_80064554_hctor = 0x1323;
    *D_8006457C_hctor |= 0x8000;
    *D_80064580_hctor = a;
    *D_80064584_hctor = n | 0x10000;
    while (!(*D_80064544_hctor & 0x40)) {
    }
    *D_80064588_hctor = 0x11000000;
    while (*D_80064588_hctor & 0x01000000) {
    }
    *D_80064554_hctor = 0x1325;
    return 0;
}

extern volatile u8 *D_80064544_htor2 asm("D_80064544");
extern volatile u8 *D_80064550_htor2 asm("D_80064550");
extern volatile u8 *D_8006454C_htor2 asm("D_8006454C");
extern volatile u8 *D_80064548_htor2 asm("D_80064548");
extern volatile u32 *D_80064554_htor2 asm("D_80064554");
extern volatile u32 *D_80064578_htor2 asm("D_80064578");
extern volatile u32 *D_8006457C_htor2 asm("D_8006457C");
extern volatile u32 *D_80064580_htor2 asm("D_80064580");
extern volatile u32 *D_80064584_htor2 asm("D_80064584");
extern volatile u32 *D_80064588_htor2 asm("D_80064588");
s32 CD_getsector2(u32 a, u32 n) {
    volatile u32 t;

    *D_80064544_htor2 = 0;
    *D_80064550_htor2 = 0x80;
    *D_80064578_htor2 = 0x21020843;
    *D_80064554_htor2 = 0x1325;
    *D_8006457C_htor2 |= 0x8000;
    *D_80064580_htor2 = a;
    *D_80064584_htor2 = n | 0x10000;
    while (!(*D_80064544_htor2 & 0x40)) {
    }
    *D_80064588_htor2 = 0x11400100;
    t = *D_80064588_htor2;
    return 0;
}

extern s32 D_80064528_b9 asm("D_80064528");

void CD_set_test_parmnum(s32 arg0) {
    D_80064528_b9 = arg0;
}

typedef void (*F_64284_h4DD4)(u8, u8 *);
typedef void (*F_64280_h4DD4)(u8, u8 *);
extern volatile u8 *D_80064544_h4DD4 asm("D_80064544");
extern s32 func_80023744_h4DD4(void) asm("func_80023744");
extern F_64284_h4DD4 D_80064284_h4DD4 asm("D_80064284");
extern F_64280_h4DD4 D_80064280_h4DD4 asm("D_80064280");
typedef struct { volatile u8 sync, ready, c; } Intr_h4DD4;
extern Intr_h4DD4 D_8006455C_h4DD4 asm("D_8006455C");
extern u8 D_8007E988_h4DD4[] asm("D_8007E988");
extern u8 D_8007E980_h4DD4[] asm("D_8007E980");
void func_80024DD4(void) {
    u8 a = *D_80064544_h4DD4 & 3;
    s32 r;

    while ((r = func_80023744_h4DD4()) != 0) {
        if ((r & 4) && D_80064284_h4DD4 != 0) {
            D_80064284_h4DD4(D_8006455C_h4DD4.ready, D_8007E988_h4DD4);
        }
        if ((r & 2) && D_80064280_h4DD4 != 0) {
            D_80064280_h4DD4(D_8006455C_h4DD4.sync, D_8007E980_h4DD4);
        }
    }
    *D_80064544_h4DD4 = a;
}
asm("nop\nnop");
