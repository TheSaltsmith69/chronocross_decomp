#include "common.h"

typedef struct { u32 mask; s32 mode; s16 l, r; s32 delay, fb; } Rat_hInit;
extern s32 ResetCallback_hInit(void) asm("ResetCallback");
extern void _spu_init_hInit(s32) asm("_spu_init");
extern u16 D_8006ADCC_hInit[] asm("D_8006ADFA-46");
extern void SpuStart_hInit(void) asm("SpuStart");
extern s32 D_8006ADA4_hInit asm("D_8006ADA4");
extern s32 D_8006ADA8_hInit asm("D_8006ADA8");
extern Rat_hInit D_8006ADB0_hInit asm("D_8006ADB4-4");
extern s32 D_8006ADAC_hInit asm("D_8006ADAC");
extern s32 D_8006AE80_hInit asm("D_8006AE80");
extern void _spu_FsetRXX_hInit(s32, s32, s32) asm("_spu_FsetRXX");
extern s32 D_8006AE70_hInit asm("D_8006AE70");
extern s32 D_8006AE74_hInit asm("D_8006AE74");
extern s32 D_8006AE78_hInit asm("D_8006AE78");
extern s32 D_8006ADA0_hInit asm("D_8006ADA0");
extern s32 D_8006AE2C_hInit asm("D_8006AE2C");
extern s32 D_8006AD9C_hInit asm("D_8006AD9C");
extern s32 D_8006ADC8_hInit asm("D_8006ADC8");
extern s32 D_8006ADC4_hInit asm("D_8006ADC4");
extern s32 D_8006ADFC_hInit asm("D_8006ADFC");
void _SpuInit(s32 hot) {
    s32 i;
    ResetCallback_hInit();
    _spu_init_hInit(hot);
    if (hot == 0) {
        for (i = 0; i < 24; i++) {
            D_8006ADCC_hInit[i] = 0xC000;
        }
    }
    SpuStart_hInit();
    D_8006ADA4_hInit = 0;
    D_8006ADA8_hInit = 0;
    D_8006ADB0_hInit.mode = 0;
    D_8006ADB0_hInit.l = 0;
    D_8006ADB0_hInit.r = 0;
    D_8006ADB0_hInit.delay = 0;
    D_8006ADB0_hInit.fb = 0;
    D_8006ADAC_hInit = D_8006AE80_hInit;
    _spu_FsetRXX_hInit(0xD1, D_8006AE80_hInit, 0);
    D_8006AE70_hInit = 0;
    D_8006AE74_hInit = 0;
    D_8006AE78_hInit = 0;
    D_8006ADA0_hInit = 0;
    D_8006AE2C_hInit = 0;
    D_8006AD9C_hInit = 0;
    D_8006ADC8_hInit = 0;
    D_8006ADC4_hInit = 0;
    D_8006ADFC_hInit = 0;
}

extern s32 D_8006AE00_s asm("D_8006AE00");
extern s32 D_8006AD98_s asm("D_8006AD98");
s32 EnterCriticalSection_s2(void) asm("EnterCriticalSection");
s32 ExitCriticalSection_s2(void) asm("ExitCriticalSection");
void _SpuDataCallback_s(void *) asm("_SpuDataCallback");
void _spu_FiDMA(void);
s32 OpenEvent_s(u32, s32, s32, s32) asm("OpenEvent");
s32 EnableEvent_s(s32) asm("EnableEvent");
void SpuStart(void) {
    s32 ev;
    if (D_8006AE00_s == 0) {
        D_8006AE00_s = 1;
        EnterCriticalSection_s2();
        _SpuDataCallback_s(_spu_FiDMA);
        ev = OpenEvent_s(0xF0000009, 0x20, 0x2000, 0);
        D_8006AD98_s = ev;
        EnableEvent_s(ev);
        ExitCriticalSection_s2();
    }
}
