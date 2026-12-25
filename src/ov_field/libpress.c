#include "common.h"

/*
 * PsyQ libpress (MDEC decoding): the first object in the field overlay.
 * Sony built it with gcc 2.7.2, so the Makefile compiles this file with
 * 2.7.2 instead of the game's 2.8.1.
 */

/* Pointers to the MDEC and DMA registers (filled in by the data section). */
extern volatile u32 *gMdecInAddress; /* DMA0 (MDEC in) MADR */
extern volatile u32 *gMdecInBlocks; /* DMA0 BCR */
extern volatile u32 *gMdecInControl; /* DMA0 CHCR */
extern volatile u32 *gMdecOutAddress; /* DMA1 (MDEC out) MADR */
extern volatile u32 *gMdecOutBlocks; /* DMA1 BCR */
extern volatile u32 *gMdecOutControl; /* DMA1 CHCR */
extern volatile u32 *gMdecData; /* MDEC0 command/data */
extern volatile u32 *gMdecStatus; /* MDEC1 control/status */
extern volatile u32 *gDmaControl; /* DPCR */

extern u8 gVlcPacked[];

/* Unpack the table for DecDCTvlc2: runs of bytes, new or from before; then each value is XORed with the one four
 * before it. */
void DecDCTvlcBuild(u8 *table) {
    s32 o = 0;
    u8 *s = gVlcPacked;
    u8 *d = table;
    s32 i, n;
    u8 c;
    u16 *p;

    do {
        c = *s++;
        n = c;
        if ((u32)n < 0xF0) {
            if (o != 0) {
                for (; n >= 0; n--) {
                    *d = *(d - o);
                    d++;
                }
            } else {
                for (; n >= 0; n--) {
                    *d++ = *s++;
                }
            }
        } else {
            o = 0;
            if (n != 0xF0) {
                o = ((n << 8) | *s++) - 0xF0FF;
            }
        }
    } while (o != 0xF00);
    p = (u16 *)table;
    for (i = 4; i < 0x8800; i++) {
        p[i] ^= p[i - 4];
    }
}
asm("nop\nnop\nnop");

void ResetCallback(void);
void MDEC_reset(s32);

/* PsyQ libpress DecDCTReset */
void DecDCTReset(s32 mode) {
    if (mode == 0) {
        ResetCallback();
    }
    MDEC_reset(mode);
}

extern u32 gMdecQuantY[], gMdecQuantC[], gMdecIdctTable[];
/* PsyQ libpress DecDCTGetEnv */
u32 *DecDCTGetEnv(u32 *env) {
    u32 *dest, *src;
    s32 i;
    dest = env;
    src = gMdecQuantY;
    for (i = 15; i != -1; i--)
        *dest++ = *src++;
    dest = env + 16;
    src = gMdecQuantC;
    for (i = 15; i != -1; i--)
        *dest++ = *src++;
    dest = env + 32;
    src = gMdecIdctTable;
    for (i = 31; i != -1; i--)
        *dest++ = *src++;
    return env;
}

extern u32 gMdecQuantY[], gMdecQuantC[];
extern u32 gMdecQuantCommand[], gMdecIdctCommand[];
void MDEC_in(u32 *, u32);
/* PsyQ libpress DecDCTPutEnv */
u32 *DecDCTPutEnv(u32 *env) {
    u32 *dest, *src;
    s32 i;
    dest = gMdecQuantY;
    src = env;
    for (i = 15; i != -1; i--)
        *dest++ = *src++;
    dest = gMdecQuantC;
    src = env + 16;
    for (i = 15; i != -1; i--)
        *dest++ = *src++;
    MDEC_in(gMdecQuantCommand, 0x20);
    MDEC_in(gMdecIdctCommand, 0x20);
    return env;
}

void MDEC_in(u32 *, u32);
/* PsyQ libpress DecDCTin */
void DecDCTin(u32 *buf, s32 mode) {
    if (mode & 1) {
        *buf &= ~0x08000000;
    } else {
        *buf |= 0x08000000;
    }
    if (mode & 2) {
        *buf |= 0x02000000;
    } else {
        *buf &= ~0x02000000;
    }
    MDEC_in(buf, *(u16 *)buf);
}

void MDEC_out(u32 *, u32);

/* PsyQ libpress DecDCTout */
void DecDCTout(u32 *buf, u32 size) {
    MDEC_out(buf, size);
}

s32 MDEC_in_sync(void);
u32 MDEC_status(void);
/* PsyQ libpress DecDCTinSync */
s32 DecDCTinSync(s32 mode) {
    if (mode != 0) {
        return (MDEC_status() >> 29) & 1;
    }
    return MDEC_in_sync();
}

s32 MDEC_out_sync(void);
u32 MDEC_status(void);
/* PsyQ libpress DecDCToutSync */
s32 DecDCToutSync(s32 mode) {
    if (mode != 0) {
        return (MDEC_status() >> 24) & 1;
    }
    return MDEC_out_sync();
}

void DMACallback(s32, s32);

/* PsyQ libpress DecDCTinCallback */
void DecDCTinCallback(s32 func) {
    DMACallback(0, func);
}

/* PsyQ libpress DecDCToutCallback */
void DecDCToutCallback(s32 func) {
    DMACallback(1, func);
}

extern u32 gMdecQuantCommand[], gMdecIdctCommand[];
void MDEC_in(u32 *, u32);
s32 printfStub(const char *, ...);
/* PsyQ libpress MDEC_reset */
void MDEC_reset(s32 mode) {
    switch (mode) {
    case 0:
        *gMdecStatus = 0x80000000;
        *gMdecInControl = 0;
        *gMdecOutControl = 0;
        *gMdecStatus = 0x60000000;
        MDEC_in(gMdecQuantCommand, 0x20);
        MDEC_in(gMdecIdctCommand, 0x20);
        break;
    case 1:
        *gMdecStatus = 0x80000000;
        *gMdecInControl = 0;
        *gMdecOutControl = 0;
        *gMdecOutControl;
        *gMdecStatus = 0x60000000;
        break;
    default:
        printfStub("MDEC_rest:bad option(%d)\n", mode);
        break;
    }
}

s32 MDEC_in_sync(void);
/* Start a DMA transfer into the MDEC */
void MDEC_in(u32 *buf, u32 size) {
    MDEC_in_sync();
    *gDmaControl |= 0x88;
    *gMdecInAddress = (u32)(buf + 1);
    *gMdecInBlocks = ((size >> 5) << 16) | 0x20;
    *gMdecData = *buf;
    *gMdecInControl = 0x01000201;
}

s32 MDEC_out_sync(void);
/* Start a DMA transfer out of the MDEC */
void MDEC_out(u32 *buf, u32 size) {
    MDEC_out_sync();
    *gDmaControl |= 0x88;
    *gMdecOutControl = 0;
    *gMdecOutAddress = (u32)buf;
    *gMdecOutBlocks = ((size >> 5) << 16) | 0x20;
    *gMdecOutControl = 0x01000200;
}

s32 MDEC_timeout(const char *);
/* PsyQ libpress MDEC_in_sync */
s32 MDEC_in_sync(void) {
    volatile s32 cnt = 0x100000;
    while (*gMdecStatus & 0x20000000) {
        if (--cnt == -1) {
            MDEC_timeout("MDEC_in_sync");
            return -1;
        }
    }
    return 0;
}

s32 MDEC_timeout(const char *);
/* PsyQ libpress MDEC_out_sync */
s32 MDEC_out_sync(void) {
    volatile s32 cnt = 0x100000;
    while (*gMdecOutControl & 0x01000000) {
        if (--cnt == -1) {
            MDEC_timeout("MDEC_out_sync");
            return -1;
        }
    }
    return 0;
}

/* The status register of the MDEC. */
u32 MDEC_status(void) {
    return *gMdecStatus;
}

/* PsyQ libpress: report a timeout and reset the MDEC */
s32 MDEC_timeout(const char *name) {
    printfStub("%s timeout:\n", name);
    /* FAKE: the same reset in both branches; the compiler merges them */
    if (gMdecStatus) {
        *gMdecStatus = 0x80000000;
        *gMdecInControl = 0;
        *gMdecOutControl = 0;
        *gMdecOutControl;
        *gMdecStatus = 0x60000000;
        return 0;
    }
    *gMdecStatus = 0x80000000;
    *gMdecInControl = 0;
    *gMdecOutControl = 0;
    *gMdecOutControl;
    *gMdecStatus = 0x60000000;
    return 0;
}
asm("nop");

/* The last two are hand-written assembly (DecDCTvlcSize, DecDCTvlc). */
INCLUDE_ASM("asm/ov_field/nonmatchings/libpress", DecDCTvlcSize);

INCLUDE_ASM("asm/ov_field/nonmatchings/libpress", DecDCTvlc);
