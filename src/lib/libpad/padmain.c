#include "common.h"

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", PadEnableCom);

typedef struct {
    s32 unk0;
    void (*unk4)();
    void (*unk8)();
    s32 unkC;
} PadIntRP_v;
extern PadIntRP_v D_8006E7D0_v asm("D_8006E7D0");
void func_80016398_v() asm("func_80016398");
void func_80016400_v() asm("func_80016400");
void _padSetVsyncParam(void) {
    D_8006E7D0_v.unk4 = func_80016400_v;
    D_8006E7D0_v.unk8 = func_80016398_v;
    D_8006E7D0_v.unk0 = 0;
    D_8006E7D0_v.unkC = 0;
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

typedef struct { s32 a, b; } Two_h65A4;
extern s32 D_80063FA0_h65A4 asm("D_80063FA0");
extern s32 func_80022964_h65A4(void) asm("func_80022964");
extern s32 func_80022974_h65A4(void) asm("func_80022974");
extern s32 SysDeqIntRP_h65A4(s32, void *) asm("SysDeqIntRP");
extern s32 SysEnqIntRP_h65A4(s32, void *) asm("SysEnqIntRP");
extern s32 ChangeClearRCnt_h65A4(s32, s32) asm("ChangeClearRCnt");
extern s32 D_8006E7D0_h65A4[] asm("D_8006E7D0");
extern volatile s32 *D_80063FC8_h65A4 asm("D_80063FC8");
extern Two_h65A4 D_8006E7E0_h65A4 asm("D_8006E7E0");
extern void (*D_80063F6C_h65A4)(u8 *) asm("D_80063F6C");
extern u8 *D_80063F9C_h65A4 asm("D_80063F9C");
void func_800165A4(void) {
    volatile s32 *r;
    D_80063FA0_h65A4 = 0;
    func_80022964_h65A4();
    SysDeqIntRP_h65A4(2, D_8006E7D0_h65A4);
    SysEnqIntRP_h65A4(2, D_8006E7D0_h65A4);
    r = D_80063FC8_h65A4;
    r[0] = ~1;
    r[1] |= 1;
    ChangeClearRCnt_h65A4(3, 0);
    func_80022974_h65A4();
    D_80063F6C_h65A4(D_80063F9C_h65A4);
    D_80063F6C_h65A4(D_80063F9C_h65A4 + 0xF0);
    D_8006E7E0_h65A4.a = D_8006E7E0_h65A4.b = 0;
    D_80063FA0_h65A4 = 1;
}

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

typedef struct { u8 p[0x3C]; u8 *w3C; } Pd_h69E8;
extern s32 D_80063FAC_h69E8 asm("D_80063FAC");
extern s32 (*D_80063F40_h69E8[])(Pd_h69E8 *) asm("D_80063F40");
extern void setRC2wait_h69E8(s32) asm("setRC2wait");
extern s32 func_80016F60_h69E8(void) asm("func_80016F60");
extern void (*D_80063F68_h69E8)(s32) asm("D_80063F68");
void func_800169E8(Pd_h69E8 *p) {
    s32 r = D_80063F40_h69E8[D_80063FAC_h69E8++](p);
    if (r >= 0) {
        if (D_80063FAC_h69E8 != 0) {
            if (D_80063FAC_h69E8 != 3 || *p->w3C != 0x80) {
                setRC2wait_h69E8(0x3C);
                if (func_80016F60_h69E8() == 0) {
                    D_80063F68_h69E8(-3);
                }
            }
        }
        if (D_80063FAC_h69E8 >= 5) {
            D_80063FAC_h69E8--;
        }
    } else {
        D_80063F68_h69E8(r);
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", func_80016AD8);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", func_80016CE8);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padmain", func_80016F60);

extern volatile u16 *D_80063FCC;
void _padWaitRXready(void) {
    while (!(D_80063FCC[2] & 2)) {
    }
}
