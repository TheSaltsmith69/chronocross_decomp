#include "common.h"

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_htIRQ;
extern volatile Spu_htIRQ *D_8006AE10_htIRQ asm("D_8006AE10");
extern volatile u32 *D_8006AE14_htIRQ asm("D_8006AE14");
extern volatile u32 *D_8006AE18_htIRQ asm("D_8006AE18");
extern volatile u32 *D_8006AE1C_htIRQ asm("D_8006AE1C");
extern volatile u32 *D_8006AE20_htIRQ asm("D_8006AE20");
extern u16 D_8006AE28_htIRQ asm("D_8006AE28");
extern s32 D_8006AE2C_htIRQ asm("D_8006AE2C");
extern s32 D_8006AE30_htIRQ asm("D_8006AE30");
extern s32 D_8006AE34_htIRQ asm("D_8006AE34");
extern s32 D_8006AE38_htIRQ asm("D_8006AE38");
extern s32 D_8006AE3C_htIRQ asm("D_8006AE3C");
extern s32 D_8006AE40_htIRQ asm("D_8006AE40");
extern s32 D_8006AE44_htIRQ asm("D_8006AE44");
extern void (*D_8006AE48_htIRQ)() asm("D_8006AE48");
extern s32 D_8006AE4C_htIRQ asm("D_8006AE4C");
extern u16 D_8006AE50_htIRQ[] asm("D_8006AE50");
extern s32 D_8006AE60_htIRQ asm("D_8006AE60");
extern u32 D_8006AE64_htIRQ asm("D_8006AE64");
extern u32 D_8006AE68_htIRQ asm("D_8006AE68");
extern s32 D_8006AE80_htIRQ[] asm("D_8006AE80");
extern s32 D_8006AD98_htIRQ asm("D_8006AD98");
extern u8 D_8006C56C_htIRQ[] asm("D_8006C56C");
extern u16 D_8007E9C8_htIRQ[] asm("D_8007E9C8");
extern char D_8006283C_htIRQ[] asm("D_8006283C");
extern char D_8006284C_htIRQ[] asm("D_8006284C");
extern char D_8006285C_htIRQ[] asm("D_8006285C");
extern char D_80062870_htIRQ[] asm("D_80062870");
extern char D_80063B70_htIRQ[] asm("D_80063B70");
extern char D_80063B80_htIRQ[] asm("D_80063B80");
extern char D_80063B90_htIRQ[] asm("D_80063B90");
extern void _spu_Fw1ts_htIRQ(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_htIRQ(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_htIRQ(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_htIRQ(void *, s32) asm("_spu_writeByIO");
extern s32 _spu_t_htIRQ(s32, ...) asm("_spu_t");
extern s32 func_80043B28_htIRQ() asm("printfStub");
extern s32 WaitEvent_htIRQ(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__htIRQ(s32) asm("_SpuIsInAllocateArea_");
s32 SpuSetIRQ(s32 on) {
    u32 i;

    if (on == 0 || on == 3) {
        D_8006AE10_htIRQ->h1AA &= ~0x40;
        i = 0;
        while (D_8006AE10_htIRQ->h1AA & 0x40) {
            if (++i > 0xF00) {
                func_80043B28_htIRQ(D_80063B70_htIRQ, D_80063B80_htIRQ);
                return -1;
            }
        }
    }
    if (on == 1 || on == 3) {
        D_8006AE10_htIRQ->h1AA |= 0x40;
        i = 0;
        while (!(D_8006AE10_htIRQ->h1AA & 0x40)) {
            if (++i > 0xF00) {
                func_80043B28_htIRQ(D_80063B70_htIRQ, D_80063B90_htIRQ);
                return -1;
            }
        }
    }
    return on;
}
__asm__(".word 0");
