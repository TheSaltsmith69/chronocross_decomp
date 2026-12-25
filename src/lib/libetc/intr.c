#include "common.h"

/* What the interrupts call, by the functions of this file. */
typedef struct {
    char *id;
    s32 (*dma)();
    s32 (*intr)();
    s32 (*reset)();
    s32 (*stop)();
    s32 (*vsync)();
    s32 (*restart)();
} IntrFuncs;

typedef struct {
    u16 on;
    u16 inCallback;
    void (*callbacks[11])();
    u16 handled;                /* a bit for each interrupt that has a callback */
    u16 savedMask;              /* the registers while stopped (stopIntr) */
    u32 savedDpcr;
    s32 jumpBuf[12];            /* where the exception goes on */
    s32 stack[1024];
} IntrEnv;

extern IntrFuncs *gIntrFuncs;
extern u16 gIntrInCallback;
extern volatile u16 *gIntrMaskReg;
extern IntrEnv intrEnv;
extern volatile u16 *gIntrStatusReg;
extern volatile u32 *gIntrDpcr;
extern void intrMemClear(s32 *, s32);
extern s32 HookEntryInt(s32 *);
extern s32 gIntrStuckCount;
extern char gIntrUnexpectedFormat[];
extern char gIntrTimeoutFormat[];

s32 setjmp(s32 *);
void trapIntr(void);
s32 startIntrVSync(void);
s32 startIntrDMA(void);
void _96_remove();
void ExitCriticalSection(void);
s32 printfStub();
void ReturnFromException();
void ChangeClearPAD(s32);
void ChangeClearRCnt(s32, s32);
void ResetEntryInt(void);
void EnterCriticalSection(void);

s32 ResetCallback(void) {
    return gIntrFuncs->reset();
}

s32 InterruptCallback(s32 i, void *f) {
    return gIntrFuncs->intr(i, f);
}

s32 DMACallback(s32 i, void *f) {
    return gIntrFuncs->dma(i, f);
}

s32 VSyncCallback(void *f) {
    return gIntrFuncs->vsync(4, f);
}

s32 VSyncCallbacks(s32 i, void *f) {
    return gIntrFuncs->vsync(i, f);
}

s32 StopCallback(void) {
    return gIntrFuncs->stop();
}

s32 RestartCallback(void) {
    return gIntrFuncs->restart();
}

s32 CheckCallback(void) {
    return gIntrInCallback;
}

s32 GetIntrMask(void) {
    return *gIntrMaskReg;
}

s32 SetIntrMask(s32 mask) {
    s32 old = *gIntrMaskReg;
    *gIntrMaskReg = mask;
    return old;
}

void *startIntr(void) {
    if (intrEnv.on != 0) {
        return 0;
    }
    *gIntrStatusReg = *gIntrMaskReg = 0;
    *gIntrDpcr = 0x33333333;
    intrMemClear((s32 *)&intrEnv, sizeof(intrEnv) / 4);
    if (setjmp(intrEnv.jumpBuf) != 0) {
        trapIntr();
    }
    intrEnv.jumpBuf[1] = (s32)&intrEnv.stack[1004];
    HookEntryInt(intrEnv.jumpBuf);
    intrEnv.on = 1;
    gIntrFuncs->vsync = (s32 (*)())startIntrVSync();
    gIntrFuncs->dma = (s32 (*)())startIntrDMA();
    _96_remove(gIntrFuncs);
    ExitCriticalSection();
    return (void *)&intrEnv;
}

void trapIntr(void) {
    s32 i;
    u16 m;
    if (!intrEnv.on) {
        printfStub(gIntrUnexpectedFormat, *gIntrStatusReg);
        ReturnFromException();
    }
    intrEnv.inCallback = 1;
    while ((m = intrEnv.handled & *gIntrStatusReg & *gIntrMaskReg) != 0) {
        for (i = 0; m && i < 11; ++i, m >>= 1) {
            if (m & 1) {
                *gIntrStatusReg = ~(1 << i);
                if (intrEnv.callbacks[i]) {
                    intrEnv.callbacks[i]();
                }
            }
        }
    }
    if (*gIntrStatusReg & *gIntrMaskReg) {
        if (gIntrStuckCount++ > 0x800) {
            printfStub(gIntrTimeoutFormat, *gIntrStatusReg, *gIntrMaskReg);
            gIntrStuckCount = 0;
            *gIntrStatusReg = 0;
        }
    } else {
        gIntrStuckCount = 0;
    }
    intrEnv.inCallback = 0;
    ReturnFromException();
}

void *setIntr(s32 irq, void (*cb)()) {
    void (*old)() = intrEnv.callbacks[irq];
    s32 m;
    if (cb != old && intrEnv.on) {
        m = *gIntrMaskReg;
        *gIntrMaskReg = 0;
        if (cb) {
            intrEnv.callbacks[irq] = cb;
            m |= 1 << irq;
            intrEnv.handled |= 1 << irq;
        } else {
            intrEnv.callbacks[irq] = 0;
            m &= ~(1 << irq);
            intrEnv.handled &= ~(1 << irq);
        }
        if (irq == 0) {
            ChangeClearPAD(cb == 0);
            ChangeClearRCnt(3, cb == 0);
        }
        if (irq == 4) {
            ChangeClearRCnt(0, cb == 0);
        }
        if (irq == 5) {
            ChangeClearRCnt(1, cb == 0);
        }
        if (irq == 6) {
            ChangeClearRCnt(2, cb == 0);
        }
        *gIntrMaskReg = m;
    }
    return old;
}

void *stopIntr(void) {
    if (intrEnv.on == 0) {
        return 0;
    }
    EnterCriticalSection();
    intrEnv.savedMask = *gIntrMaskReg;
    intrEnv.savedDpcr = *gIntrDpcr;
    *gIntrStatusReg = *gIntrMaskReg = 0;
    *gIntrDpcr &= 0x77777777;
    ResetEntryInt();
    {
        IntrEnv *p = &intrEnv;
        p->on = 0;
        return (void *)p;
    }
}

void *restartIntr(void) {
    if (intrEnv.on != 0) {
        return 0;
    }
    HookEntryInt((s32 *)intrEnv.jumpBuf);
    intrEnv.on = 1;
    *gIntrMaskReg = intrEnv.savedMask;
    *gIntrDpcr = intrEnv.savedDpcr;
    ExitCriticalSection();
    return (void *)&intrEnv;
}

void intrMemClear(s32 *p, s32 n) {
    while (--n != -1) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", libetcId);

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", _96_remove);
