/* The registers of the sound chip (also used by libcd). */
#ifndef SPUREG_H
#define SPUREG_H

#include "common.h"

typedef struct {
    u16 volL, volR;
    u16 pitch;
    u16 addr;
    u16 adsr1, adsr2;
    u16 envelope;               /* the volume it has now */
    u16 loopAddr;
} SpuVoice;

/* The reverb: d... distances, v... volumes, m... addresses in the work area. */
typedef struct {
    u16 dAPF1, dAPF2;
    u16 vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL, vAPF1, vAPF2;
    u16 mLSAME, mRSAME, mLCOMB1, mRCOMB1, mLCOMB2, mRCOMB2;
    u16 dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4;
    u16 dLDIFF, dRDIFF, mLAPF1, mRAPF1, mLAPF2, mRAPF2;
    u16 vLIN, vRIN;
} SpuReverbRegs;

/* 0x1F801C00 */
typedef struct {
    SpuVoice voice[24];
    u16 mainVolL, mainVolR;     /* 0x180 */
    u16 reverbVolL, reverbVolR; /* 0x184 */
    u16 keyOn0, keyOn1;         /* 0x188, a bit for each voice */
    u16 keyOff0, keyOff1;       /* 0x18C */
    u16 fm0, fm1;               /* 0x190, pitch from the voice before */
    u16 noise0, noise1;         /* 0x194 */
    u16 reverb0, reverb1;       /* 0x198 */
    u16 ended0, ended1;         /* 0x19C */
    u16 unknown1A0;
    u16 reverbAddr;             /* 0x1A2 */
    u16 irqAddr;                /* 0x1A4 */
    u16 transferAddr;           /* 0x1A6 */
    u16 transferData;           /* 0x1A8 */
    u16 control;                /* 0x1AA, SPU_... */
    u16 transferControl;        /* 0x1AC */
    u16 status;                 /* 0x1AE, 0x400: a transfer is going on */
    u16 cdVolL, cdVolR;         /* 0x1B0 */
    u16 extVolL, extVolR;       /* 0x1B4 */
    u16 mainVolNowL, mainVolNowR; /* 0x1B8 */
    u16 unknown1BC, unknown1BE;
    SpuReverbRegs reverb;       /* 0x1C0 */
} SpuRegs;

/* Bits of SpuRegs.control. */
#define SPU_TRANSFER 0x30       /* how data is sent: */
#define SPU_BY_CPU 0x10
#define SPU_DMA_WRITE 0x20
#define SPU_DMA_READ 0x30
#define SPU_IRQ_ON 0x40
#define SPU_REVERB_ON 0x80
#define SPU_ON 0xC000

/* Registers as _spu_FsetRXX takes them, in half words. */
#define SPU_REG_REVERB_ADDR 0xD1
#define SPU_REG_IRQ_ADDR 0xD2

#define SPU_TIMEOUT 0xF00

#endif
