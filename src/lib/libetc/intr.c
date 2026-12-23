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

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", func_80027C88);

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", func_80027D60);

INCLUDE_ASM("asm/nonmatchings/lib/libetc/intr", func_80027F30);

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
