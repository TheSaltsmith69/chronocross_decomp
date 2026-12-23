#include "common.h"

typedef s32 (*IFN_a)();
extern IFN_a *D_8006ACF8_a asm("D_8006ACF8");
s32 ResetCallback(void) {
    return D_8006ACF8_a[3]();
}

typedef struct { void *f0; s32 (*dma)(s32, void *); s32 (*intr)(s32, void *); } IntrFuncs;
extern IntrFuncs *D_8006ACF8;
s32 InterruptCallback(s32 i, void *f) {
    return D_8006ACF8->intr(i, f);
}

s32 DMACallback(s32 i, void *f) {
    return D_8006ACF8->dma(i, f);
}

typedef s32 (*IFN_e)();
extern IFN_e *D_8006ACF8_e asm("D_8006ACF8");
s32 VSyncCallback(void *f) {
    return D_8006ACF8_e[5](4, f);
}

typedef s32 (*IFN_c)();
extern IFN_c *D_8006ACF8_c asm("D_8006ACF8");
s32 VSyncCallbacks(s32 i, void *f) {
    return D_8006ACF8_c[5](i, f);
}

/* StopCallback */
typedef s32 (*IFN_d)();
extern IFN_d *D_8006ACF8_d asm("D_8006ACF8");
s32 func_80027BE8(void) {
    return D_8006ACF8_d[4]();
}

typedef s32 (*IFN_b)();
extern IFN_b *D_8006ACF8_b asm("D_8006ACF8");
s32 RestartCallback(void) {
    return D_8006ACF8_b[6]();
}

extern u16 D_80069C72;
s32 CheckCallback(void) {
    return D_80069C72;
}

extern volatile u16 *D_8006AD00;
s32 GetIntrMask(void) {
    return *D_8006AD00;
}

s32 SetIntrMask(s32 mask) {
    s32 old = *D_8006AD00;
    *D_8006AD00 = mask;
    return old;
}

typedef struct { u16 on; u16 in; void (*cb[11])(void); u16 en; u16 mask; u32 dpcr; s32 jb[12]; s32 stack[1024]; } Ie_h7C88;
extern Ie_h7C88 D_80069C70_h7C88 asm("D_80069C70");
extern volatile u16 *D_8006ACFC_h7C88 asm("D_8006ACFC");
extern volatile u16 *D_8006AD00_h7C88 asm("D_8006AD00");
extern volatile u32 *D_8006AD04_h7C88 asm("D_8006AD04");
extern void func_80028190_h7C88(s32 *, s32) asm("func_80028190");
extern s32 setjmp(s32 *);
extern s32 HookEntryInt_h7C88(s32 *) asm("HookEntryInt");
extern void func_80027D60_h7C88(void) asm("func_80027D60");
extern s32 startIntrVSync_h7C88(void) asm("startIntrVSync");
extern s32 func_80028324_h7C88(void) asm("func_80028324");
extern void func_800281BC_h7C88() asm("func_800281BC");
extern void func_80022974_h7C88(void) asm("func_80022974");
extern s32 *D_8006ACF8_h7C88 asm("D_8006ACF8");
void *func_80027C88(void) {
    if (D_80069C70_h7C88.on != 0) {
        return 0;
    }
    *D_8006ACFC_h7C88 = *D_8006AD00_h7C88 = 0;
    *D_8006AD04_h7C88 = 0x33333333;
    func_80028190_h7C88((s32 *)&D_80069C70_h7C88, sizeof(D_80069C70_h7C88) / 4);
    if (setjmp(D_80069C70_h7C88.jb) != 0) {
        func_80027D60_h7C88();
    }
    D_80069C70_h7C88.jb[1] = (s32)&D_80069C70_h7C88.stack[1004];
    HookEntryInt_h7C88(D_80069C70_h7C88.jb);
    D_80069C70_h7C88.on = 1;
    D_8006ACF8_h7C88[5] = startIntrVSync_h7C88();
    D_8006ACF8_h7C88[1] = func_80028324_h7C88();
    func_800281BC_h7C88(D_8006ACF8_h7C88);
    func_80022974_h7C88();
    return (void *)&D_80069C70_h7C88;
}

typedef struct { u16 on, in; void (*cb[11])(); u16 mask; } Ie_h7D60;
extern Ie_h7D60 D_80069C70_h7D60 asm("D_80069C70");
extern volatile u16 *D_8006ACFC_h7D60 asm("D_8006ACFC");
extern volatile u16 *D_8006AD00_h7D60 asm("D_8006AD00");
extern s32 D_8006AD08_h7D60 asm("D_8006AD08");
extern char D_800627D0_h7D60[] asm("D_800627D0");
extern char D_800627EC_h7D60[] asm("D_800627EC");
extern s32 func_80043B28_h7D60() asm("func_80043B28");
extern void ReturnFromException_h7D60() asm("ReturnFromException");
extern void ChangeClearPAD_h7D60(s32) asm("ChangeClearPAD");
extern void ChangeClearRCnt_h7D60(s32, s32) asm("ChangeClearRCnt");
void func_80027D60(void) {
    s32 i;
    u16 m;
    if (!D_80069C70_h7D60.on) {
        func_80043B28_h7D60(D_800627D0_h7D60, *D_8006ACFC_h7D60);
        ReturnFromException_h7D60();
    }
    D_80069C70_h7D60.in = 1;
    while ((m = D_80069C70_h7D60.mask & *D_8006ACFC_h7D60 & *D_8006AD00_h7D60) != 0) {
        for (i = 0; m && i < 11; ++i, m >>= 1) {
            if (m & 1) {
                *D_8006ACFC_h7D60 = ~(1 << i);
                if (D_80069C70_h7D60.cb[i]) {
                    D_80069C70_h7D60.cb[i]();
                }
            }
        }
    }
    if (*D_8006ACFC_h7D60 & *D_8006AD00_h7D60) {
        if (D_8006AD08_h7D60++ > 0x800) {
            func_80043B28_h7D60(D_800627EC_h7D60, *D_8006ACFC_h7D60, *D_8006AD00_h7D60);
            D_8006AD08_h7D60 = 0;
            *D_8006ACFC_h7D60 = 0;
        }
    } else {
        D_8006AD08_h7D60 = 0;
    }
    D_80069C70_h7D60.in = 0;
    ReturnFromException_h7D60();
}

typedef struct { u16 on, in; void (*volatile cb[11])(); u16 mask; } Ie_h7F30;
extern Ie_h7F30 D_80069C70_h7F30 asm("D_80069C70");
extern volatile u16 *D_8006ACFC_h7F30 asm("D_8006ACFC");
extern volatile u16 *D_8006AD00_h7F30 asm("D_8006AD00");
extern s32 D_8006AD08_h7F30 asm("D_8006AD08");
extern char D_800627D0_h7F30[] asm("D_800627D0");
extern char D_800627EC_h7F30[] asm("D_800627EC");
extern s32 func_80043B28_h7F30() asm("func_80043B28");
extern void ReturnFromException_h7F30() asm("ReturnFromException");
extern void ChangeClearPAD_h7F30(s32) asm("ChangeClearPAD");
extern void ChangeClearRCnt_h7F30(s32, s32) asm("ChangeClearRCnt");
void *func_80027F30(s32 irq, void (*cb)()) {
    void (*old)() = D_80069C70_h7F30.cb[irq];
    s32 m;
    if (cb != old && D_80069C70_h7F30.on) {
        m = *D_8006AD00_h7F30;
        *D_8006AD00_h7F30 = 0;
        if (cb) {
            D_80069C70_h7F30.cb[irq] = cb;
            m |= 1 << irq;
            D_80069C70_h7F30.mask |= 1 << irq;
        } else {
            D_80069C70_h7F30.cb[irq] = 0;
            m &= ~(1 << irq);
            D_80069C70_h7F30.mask &= ~(1 << irq);
        }
        if (irq == 0) {
            ChangeClearPAD_h7F30(cb == 0);
            ChangeClearRCnt_h7F30(3, cb == 0);
        }
        if (irq == 4) {
            ChangeClearRCnt_h7F30(0, cb == 0);
        }
        if (irq == 5) {
            ChangeClearRCnt_h7F30(1, cb == 0);
        }
        if (irq == 6) {
            ChangeClearRCnt_h7F30(2, cb == 0);
        }
        *D_8006AD00_h7F30 = m;
    }
    return old;
}

typedef struct { u16 on; u16 in; void (*cb[11])(void); u16 en; u16 mask; u32 dpcr; s32 jb[12]; s32 stack[1024]; } Ie_h8078;
extern Ie_h8078 D_80069C70_h8078 asm("D_80069C70");
extern void ResetEntryInt_h8078(void) asm("ResetEntryInt");
extern volatile u16 *D_8006AD00_h8078 asm("D_8006AD00");
extern volatile u32 *D_8006AD04_h8078 asm("D_8006AD04");
extern volatile u16 *D_8006ACFC_h8078 asm("D_8006ACFC");
extern void func_80022964_h8078(void) asm("func_80022964");
void *func_80028078(void) {
    if (D_80069C70_h8078.on == 0) {
        return 0;
    }
    func_80022964_h8078();
    D_80069C70_h8078.mask = *D_8006AD00_h8078;
    D_80069C70_h8078.dpcr = *D_8006AD04_h8078;
    *D_8006ACFC_h8078 = *D_8006AD00_h8078 = 0;
    *D_8006AD04_h8078 &= 0x77777777;
    ResetEntryInt_h8078();
    {
        Ie_h8078 *p = &D_80069C70_h8078;
        p->on = 0;
        return (void *)p;
    }
}

typedef struct { u16 on; u16 in; void (*cb[11])(void); u16 en; u16 mask; u32 dpcr; s32 jb[12]; s32 stack[1024]; } Ie_h8118;
extern Ie_h8118 D_80069C70_h8118 asm("D_80069C70");
extern s32 HookEntryInt_h8118(s32 *) asm("HookEntryInt");
extern volatile u16 *D_8006AD00_h8118 asm("D_8006AD00");
extern volatile u32 *D_8006AD04_h8118 asm("D_8006AD04");
extern void func_80022974_h8118(void) asm("func_80022974");
void *func_80028118(void) {
    if (D_80069C70_h8118.on != 0) {
        return 0;
    }
    HookEntryInt_h8118((s32 *)D_80069C70_h8118.jb);
    D_80069C70_h8118.on = 1;
    *D_8006AD00_h8118 = D_80069C70_h8118.mask;
    *D_8006AD04_h8118 = D_80069C70_h8118.dpcr;
    func_80022974_h8118();
    return (void *)&D_80069C70_h8118;
}

void func_80028190(s32 *p, s32 n) {
    while (--n != -1) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", func_800281B4);

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", func_800281BC);
