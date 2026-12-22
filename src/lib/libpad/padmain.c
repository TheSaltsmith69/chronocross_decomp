#include "common.h"

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", PadEnableCom);

extern s32 D_8006E7D4_b0 asm("D_8006E7D4");
s32 func_80016398_b0(void) asm("func_80016398");
void func_80016400_b0() asm("func_80016400");
void _padSetVsyncParam(void)
{
  *((s32 **) ((u8 *) (&D_8006E7D4_b0))) = func_80016400_b0;
 do { } while (0);
  *((s32 **) (((u8 *) (&D_8006E7D4_b0)) + 4)) = func_80016398_b0;
  *((s32 *) (((u8 *) (&D_8006E7D4_b0)) + (-4))) = 0;
  *((s32 *) (((u8 *) (&D_8006E7D4_b0)) + 8)) = 0;
}

s32 func_80016398_b0(void);

extern volatile u32 *D_80063FC8_p asm("D_80063FC8");
extern void (*D_80063F90_p)(void) asm("D_80063F90");
s32 func_80016398(void) {
    volatile u32 *r = D_80063FC8_p;
    if (!(r[1] & 1)) {
        return 0;
    }
    if (!(r[0] & 1)) {
        return 0;
    }
    if (D_80063F90_p != 0) {
        D_80063F90_p();
    }
    return 1;
}

typedef struct { u8 p[0xA]; volatile u16 hA, hC, hE; } Sio_h6400;
typedef void (*Fp_h6400)(s32);
typedef struct { u8 b[0xF0]; } Pd_h6400;
extern volatile Sio_h6400 *D_80063FCC_h6400 asm("D_80063FCC");
extern s32 D_80063FB8_h6400 asm("D_80063FB8");
extern s32 D_80063FD0_h6400 asm("D_80063FD0");
extern s32 D_8006E7E0_h6400 asm("D_8006E7E0");
extern s32 D_8006E7E4_h6400 asm("D_8006E7E4");
extern s32 D_80063FBC_h6400 asm("D_80063FBC");
extern s32 D_80063FA0_h6400 asm("D_80063FA0");
extern Pd_h6400 *D_80063F9C_h6400 asm("D_80063F9C");
extern s32 D_80063FAC_h6400 asm("D_80063FAC");
extern s32 D_80063FA8_h6400 asm("D_80063FA8");
extern s32 _padInitSioMode_h6400(Pd_h6400 *) asm("_padInitSioMode");
extern Fp_h6400 D_80063F68_h6400 asm("D_80063F68");
extern s32 D_80063FB0_h6400 asm("D_80063FB0");
extern void func_800169E8_h6400(Pd_h6400 *) asm("func_800169E8");
s32 func_80016400(void) {
    if (D_80063FCC_h6400->hA & 2) {
        D_80063FCC_h6400->hA = 0;
    } else {
        D_80063FD0_h6400 = 1;
        if (D_80063FB8_h6400 != 0) {
            s32 *p = &D_8006E7E0_h6400;

            if (*p < 0x96) {
                (*p)++;
            }
        }
        if (D_80063FBC_h6400 == 0) {
            s32 *p = &D_8006E7E4_h6400;

            if (*p < 0x96) {
                (*p)++;
            }
        }
        if (D_80063FA0_h6400 != 0 && D_80063FB8_h6400 <= D_80063FBC_h6400) {
            D_80063FAC_h6400 = 0;
            D_80063FA8_h6400 = D_80063FB8_h6400;
            if (_padInitSioMode_h6400(&D_80063F9C_h6400[D_80063FB8_h6400]) == 0) {
                D_80063F68_h6400(0xFFFF);
            }
            D_80063FB0_h6400 = 0;
            while (D_80063FA8_h6400 <= D_80063FBC_h6400) {
                func_800169E8_h6400(&D_80063F9C_h6400[D_80063FA8_h6400]);
            }
            D_80063FCC_h6400->hE = 0x88;
        }
    }
    return 0;
}

extern s32 D_80063FD0;
s32 _padChkVsync(void) {
    s32 old = D_80063FD0;
    D_80063FD0 = 0;
    return old;
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", func_800165A4);

extern u8 D_8006E7D0[];
s32 func_80022964_p(void) asm("func_80022964");
s32 func_80022974_p(void) asm("func_80022974");
s32 ChangeClearRCnt_p(s32, s32) asm("ChangeClearRCnt");
s32 SysDeqIntRP_p(s32, void *) asm("SysDeqIntRP");
void func_80016670(void) {
    func_80022964_p();
    ChangeClearRCnt_p(3, 1);
    SysDeqIntRP_p(2, D_8006E7D0);
    func_80022974_p();
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", _padInitSioMode);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", func_800169E8);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", func_80016AD8);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", func_80016CE8);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", func_80016F60);

extern volatile u16 *D_80063FCC;
void _padWaitRXready(void) {
    while (!(D_80063FCC[2] & 2)) {
    }
}
