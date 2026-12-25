#include "common.h"

typedef s32 (*IFN_a)();
extern IFN_a *gIntrFuncs_a asm("gIntrFuncs");
s32 ResetCallback(void) {
    return gIntrFuncs_a[3]();
}

typedef struct { void *f0; s32 (*dma)(s32, void *); s32 (*intr)(s32, void *); } IntrFuncs;
extern IntrFuncs *gIntrFuncs;
s32 InterruptCallback(s32 i, void *f) {
    return gIntrFuncs->intr(i, f);
}

s32 DMACallback(s32 i, void *f) {
    return gIntrFuncs->dma(i, f);
}

typedef s32 (*IFN_e)();
extern IFN_e *gIntrFuncs_e asm("gIntrFuncs");
s32 VSyncCallback(void *f) {
    return gIntrFuncs_e[5](4, f);
}

typedef s32 (*IFN_c)();
extern IFN_c *gIntrFuncs_c asm("gIntrFuncs");
s32 VSyncCallbacks(s32 i, void *f) {
    return gIntrFuncs_c[5](i, f);
}

typedef s32 (*IFN_d)();
extern IFN_d *gIntrFuncs_d asm("gIntrFuncs");
s32 StopCallback(void) {
    return gIntrFuncs_d[4]();
}

typedef s32 (*IFN_b)();
extern IFN_b *gIntrFuncs_b asm("gIntrFuncs");
s32 RestartCallback(void) {
    return gIntrFuncs_b[6]();
}

extern u16 gIntrInCallback;
s32 CheckCallback(void) {
    return gIntrInCallback;
}

extern volatile u16 *gIntrMaskReg;
s32 GetIntrMask(void) {
    return *gIntrMaskReg;
}

s32 SetIntrMask(s32 mask) {
    s32 old = *gIntrMaskReg;
    *gIntrMaskReg = mask;
    return old;
}

typedef struct { u16 on; u16 in; void (*cb[11])(void); u16 en; u16 mask; u32 dpcr; s32 jb[12]; s32 stack[1024]; } Ie_h7C88;
extern Ie_h7C88 intrEnv_h7C88 asm("intrEnv");
extern volatile u16 *gIntrStatusReg_h7C88 asm("gIntrStatusReg");
extern volatile u16 *gIntrMaskReg_h7C88 asm("gIntrMaskReg");
extern volatile u32 *gIntrDpcr_h7C88 asm("gIntrDpcr");
extern void intrMemClear_h7C88(s32 *, s32) asm("intrMemClear");
extern s32 setjmp(s32 *);
extern s32 HookEntryInt_h7C88(s32 *) asm("HookEntryInt");
extern void trapIntr_h7C88(void) asm("trapIntr");
extern s32 startIntrVSync_h7C88(void) asm("startIntrVSync");
extern s32 startIntrDMA_h7C88(void) asm("startIntrDMA");
extern void _96_remove_h7C88() asm("_96_remove");
extern void ExitCriticalSection_h7C88(void) asm("ExitCriticalSection");
extern s32 *gIntrFuncs_h7C88 asm("gIntrFuncs");
void *startIntr(void) {
    if (intrEnv_h7C88.on != 0) {
        return 0;
    }
    *gIntrStatusReg_h7C88 = *gIntrMaskReg_h7C88 = 0;
    *gIntrDpcr_h7C88 = 0x33333333;
    intrMemClear_h7C88((s32 *)&intrEnv_h7C88, sizeof(intrEnv_h7C88) / 4);
    if (setjmp(intrEnv_h7C88.jb) != 0) {
        trapIntr_h7C88();
    }
    intrEnv_h7C88.jb[1] = (s32)&intrEnv_h7C88.stack[1004];
    HookEntryInt_h7C88(intrEnv_h7C88.jb);
    intrEnv_h7C88.on = 1;
    gIntrFuncs_h7C88[5] = startIntrVSync_h7C88();
    gIntrFuncs_h7C88[1] = startIntrDMA_h7C88();
    _96_remove_h7C88(gIntrFuncs_h7C88);
    ExitCriticalSection_h7C88();
    return (void *)&intrEnv_h7C88;
}

typedef struct { u16 on, in; void (*cb[11])(); u16 mask; } Ie_h7D60;
extern Ie_h7D60 intrEnv_h7D60 asm("intrEnv");
extern volatile u16 *gIntrStatusReg_h7D60 asm("gIntrStatusReg");
extern volatile u16 *gIntrMaskReg_h7D60 asm("gIntrMaskReg");
extern s32 gIntrStuckCount_h7D60 asm("gIntrStuckCount");
extern char gIntrUnexpectedFormat_h7D60[] asm("gIntrUnexpectedFormat");
extern char gIntrTimeoutFormat_h7D60[] asm("gIntrTimeoutFormat");
extern s32 printfStub_h7D60() asm("printfStub");
extern void ReturnFromException_h7D60() asm("ReturnFromException");
extern void ChangeClearPAD_h7D60(s32) asm("ChangeClearPAD");
extern void ChangeClearRCnt_h7D60(s32, s32) asm("ChangeClearRCnt");
void trapIntr(void) {
    s32 i;
    u16 m;
    if (!intrEnv_h7D60.on) {
        printfStub_h7D60(gIntrUnexpectedFormat_h7D60, *gIntrStatusReg_h7D60);
        ReturnFromException_h7D60();
    }
    intrEnv_h7D60.in = 1;
    while ((m = intrEnv_h7D60.mask & *gIntrStatusReg_h7D60 & *gIntrMaskReg_h7D60) != 0) {
        for (i = 0; m && i < 11; ++i, m >>= 1) {
            if (m & 1) {
                *gIntrStatusReg_h7D60 = ~(1 << i);
                if (intrEnv_h7D60.cb[i]) {
                    intrEnv_h7D60.cb[i]();
                }
            }
        }
    }
    if (*gIntrStatusReg_h7D60 & *gIntrMaskReg_h7D60) {
        if (gIntrStuckCount_h7D60++ > 0x800) {
            printfStub_h7D60(gIntrTimeoutFormat_h7D60, *gIntrStatusReg_h7D60, *gIntrMaskReg_h7D60);
            gIntrStuckCount_h7D60 = 0;
            *gIntrStatusReg_h7D60 = 0;
        }
    } else {
        gIntrStuckCount_h7D60 = 0;
    }
    intrEnv_h7D60.in = 0;
    ReturnFromException_h7D60();
}

typedef struct { u16 on, in; void (*volatile cb[11])(); u16 mask; } Ie_h7F30;
extern Ie_h7F30 intrEnv_h7F30 asm("intrEnv");
extern volatile u16 *gIntrStatusReg_h7F30 asm("gIntrStatusReg");
extern volatile u16 *gIntrMaskReg_h7F30 asm("gIntrMaskReg");
extern s32 gIntrStuckCount_h7F30 asm("gIntrStuckCount");
extern char gIntrUnexpectedFormat_h7F30[] asm("gIntrUnexpectedFormat");
extern char gIntrTimeoutFormat_h7F30[] asm("gIntrTimeoutFormat");
extern s32 printfStub_h7F30() asm("printfStub");
extern void ReturnFromException_h7F30() asm("ReturnFromException");
extern void ChangeClearPAD_h7F30(s32) asm("ChangeClearPAD");
extern void ChangeClearRCnt_h7F30(s32, s32) asm("ChangeClearRCnt");
void *setIntr(s32 irq, void (*cb)()) {
    void (*old)() = intrEnv_h7F30.cb[irq];
    s32 m;
    if (cb != old && intrEnv_h7F30.on) {
        m = *gIntrMaskReg_h7F30;
        *gIntrMaskReg_h7F30 = 0;
        if (cb) {
            intrEnv_h7F30.cb[irq] = cb;
            m |= 1 << irq;
            intrEnv_h7F30.mask |= 1 << irq;
        } else {
            intrEnv_h7F30.cb[irq] = 0;
            m &= ~(1 << irq);
            intrEnv_h7F30.mask &= ~(1 << irq);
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
        *gIntrMaskReg_h7F30 = m;
    }
    return old;
}

typedef struct { u16 on; u16 in; void (*cb[11])(void); u16 en; u16 mask; u32 dpcr; s32 jb[12]; s32 stack[1024]; } Ie_h8078;
extern Ie_h8078 intrEnv_h8078 asm("intrEnv");
extern void ResetEntryInt_h8078(void) asm("ResetEntryInt");
extern volatile u16 *gIntrMaskReg_h8078 asm("gIntrMaskReg");
extern volatile u32 *gIntrDpcr_h8078 asm("gIntrDpcr");
extern volatile u16 *gIntrStatusReg_h8078 asm("gIntrStatusReg");
extern void EnterCriticalSection_h8078(void) asm("EnterCriticalSection");
void *stopIntr(void) {
    if (intrEnv_h8078.on == 0) {
        return 0;
    }
    EnterCriticalSection_h8078();
    intrEnv_h8078.mask = *gIntrMaskReg_h8078;
    intrEnv_h8078.dpcr = *gIntrDpcr_h8078;
    *gIntrStatusReg_h8078 = *gIntrMaskReg_h8078 = 0;
    *gIntrDpcr_h8078 &= 0x77777777;
    ResetEntryInt_h8078();
    {
        Ie_h8078 *p = &intrEnv_h8078;
        p->on = 0;
        return (void *)p;
    }
}

typedef struct { u16 on; u16 in; void (*cb[11])(void); u16 en; u16 mask; u32 dpcr; s32 jb[12]; s32 stack[1024]; } Ie_h8118;
extern Ie_h8118 intrEnv_h8118 asm("intrEnv");
extern s32 HookEntryInt_h8118(s32 *) asm("HookEntryInt");
extern volatile u16 *gIntrMaskReg_h8118 asm("gIntrMaskReg");
extern volatile u32 *gIntrDpcr_h8118 asm("gIntrDpcr");
extern void ExitCriticalSection_h8118(void) asm("ExitCriticalSection");
void *restartIntr(void) {
    if (intrEnv_h8118.on != 0) {
        return 0;
    }
    HookEntryInt_h8118((s32 *)intrEnv_h8118.jb);
    intrEnv_h8118.on = 1;
    *gIntrMaskReg_h8118 = intrEnv_h8118.mask;
    *gIntrDpcr_h8118 = intrEnv_h8118.dpcr;
    ExitCriticalSection_h8118();
    return (void *)&intrEnv_h8118;
}

void intrMemClear(s32 *p, s32 n) {
    while (--n != -1) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", libetcId);

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", _96_remove);
