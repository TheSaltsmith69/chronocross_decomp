#include "common.h"

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_hArea;
extern volatile Spu_hArea *D_8006AE10_hArea asm("D_8006AE10");
extern volatile u32 *D_8006AE14_hArea asm("D_8006AE14");
extern volatile u32 *D_8006AE18_hArea asm("D_8006AE18");
extern volatile u32 *D_8006AE1C_hArea asm("D_8006AE1C");
extern volatile u32 *D_8006AE20_hArea asm("D_8006AE20");
extern u16 D_8006AE28_hArea asm("D_8006AE28");
extern s32 D_8006AE2C_hArea asm("D_8006AE2C");
extern s32 D_8006AE30_hArea asm("D_8006AE30");
extern s32 D_8006AE34_hArea asm("D_8006AE34");
extern s32 D_8006AE38_hArea asm("D_8006AE38");
extern s32 D_8006AE3C_hArea asm("D_8006AE3C");
extern s32 D_8006AE40_hArea asm("D_8006AE40");
extern s32 D_8006AE44_hArea asm("D_8006AE44");
extern void (*volatile D_8006AE48_hArea)() asm("D_8006AE48");
extern s32 D_8006AE4C_hArea asm("D_8006AE4C");
extern u16 D_8006AE50_hArea[] asm("D_8006AE50");
extern s32 D_8006AE60_hArea asm("D_8006AE60");
extern u32 D_8006AE64_hArea asm("D_8006AE64");
extern u32 D_8006AE68_hArea asm("D_8006AE68");
extern s32 D_8006AE80_hArea[] asm("D_8006AE80");
extern s32 D_8006AD98_hArea asm("D_8006AD98");
extern u8 D_8006C56C_hArea[] asm("D_8006C56C");
extern u16 D_8007E9C8_hArea[] asm("D_8007E9C8");
extern char D_8006283C_hArea[] asm("D_8006283C");
extern char D_8006284C_hArea[] asm("D_8006284C");
extern char D_8006285C_hArea[] asm("D_8006285C");
extern char D_80062870_hArea[] asm("D_80062870");
extern char D_80063B70_hArea[] asm("D_80063B70");
extern char D_80063B80_hArea[] asm("D_80063B80");
extern char D_80063B90_hArea[] asm("D_80063B90");
extern void _spu_Fw1ts_hArea(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_hArea(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_hArea(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_hArea(void *, s32) asm("_spu_writeByIO");
extern s32 _spu_t_hArea(s32, ...) asm("_spu_t");
extern s32 printfStub_hArea() asm("printfStub");
extern s32 WaitEvent_hArea(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__hArea(s32) asm("_SpuIsInAllocateArea_");
s32 SpuClearReverbWorkArea(s32 mode) {
    s32 size, addr, n, go, old;
    s32 flag = 0;
    void (*volatile cb)() = 0;

    if ((u32)mode >= 10 || _SpuIsInAllocateArea__hArea(D_8006AE80_hArea[mode])) {
        return -1;
    }
    if (mode == 0) {
        size = 0x10 << D_8006AE38_hArea;
        addr = 0xFFF0 << D_8006AE38_hArea;
    } else {
        size = (0x10000 - D_8006AE80_hArea[mode]) << D_8006AE38_hArea;
        addr = D_8006AE80_hArea[mode] << D_8006AE38_hArea;
    }
    old = D_8006AE2C_hArea;
    if (old == 1) {
        D_8006AE2C_hArea = 0;
        flag = 1;
    }
    go = 1;
    if (D_8006AE48_hArea) {
        cb = D_8006AE48_hArea;
        D_8006AE48_hArea = 0;
    }
    while (go) {
        if ((u32)size > 0x400) {
            n = 0x400;
        } else {
            n = size;
            go = 0;
        }
        _spu_t_hArea(2, addr);
        _spu_t_hArea(1);
        _spu_t_hArea(3, D_8006C56C_hArea, n);
        WaitEvent_hArea(D_8006AD98_hArea);
        size -= 0x400;
        addr += 0x400;
    }
    if (flag) {
        D_8006AE2C_hArea = old;
    }
    if (cb) {
        D_8006AE48_hArea = cb;
    }
    return 0;
}
__asm__(".word 0, 0, 0");
