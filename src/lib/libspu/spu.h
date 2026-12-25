/* The sound library (libspu): the state shared by its files. */
#ifndef SPU_H
#define SPU_H

#include "spureg.h"

/* The settings of one reverb type; mask: which are to be set, 0 = all. */
typedef struct {
    u32 mask;
    SpuReverbRegs regs;
} SpuReverbParam;

typedef struct {
    u32 mask;
    s32 mode;
    s16 depthL, depthR;
    s32 delay, feedback;
} SpuReverbAttr;

/* A block of SpuInitMalloc's list. */
typedef struct {
    u32 addr;                   /* SPU_MEM_... in the top bits */
    u32 size;
} SpuMemBlock;

#define SPU_MEM_FREE 0x80000000
#define SPU_MEM_LAST 0x40000000
#define SPU_MEM_ADDR 0x0FFFFFFF

extern volatile SpuRegs *_spu_RXX;
extern volatile u32 *_spu_dma_madr;
extern volatile u32 *_spu_dma_bcr;
extern volatile u32 *_spu_dma_chcr;
extern volatile u32 *_spu_dma_dpcr;
extern volatile u32 *_spu_delay;
extern u16 _spu_tsa;
extern s32 _spu_transMode;
extern s32 _spu_trans_mode;
extern s32 _spu_addrMode;
extern s32 _spu_mem_mode;
extern s32 _spu_mem_mode_plus;
extern s32 _spu_mem_mode_unit;
extern s32 _spu_mem_mode_unitM;
extern s32 _spu_inTransfer;
extern void (*volatile _spu_transferCallback)();
extern void (*volatile _spu_IRQCallback)();
extern u16 _spu_silent_block[];
extern u8 _spu_zerobuf[];
extern s32 _spu_dma_mode;
extern u32 _spu_dma_addr;
extern u32 _spu_dma_blocks;
extern volatile s32 _spu_isCalled;
extern s32 _spu_EVdma;
extern s32 _spu_keystat;
extern volatile u16 _spu_RQ[];
extern s32 _spu_RQmask;
extern s32 _spu_RQvoice;
extern s32 _spu_env;
extern s32 _spu_rev_flag;
extern s32 _spu_rev_reserve_wa;
extern s32 _spu_rev_offsetaddr;
extern s32 _spu_rev_startaddr[];
extern SpuReverbParam _spu_rev_param[];
extern SpuReverbAttr _spu_rev_attr;
extern SpuMemBlock *_spu_memList;
extern s32 _spu_AllocBlockNum;
extern s32 _spu_AllocLastNum;

extern char gSpuTimeoutFormat[];
extern char gSpuWaitResetText[];
extern char gSpuWaitWriteReadyText[];
extern char gSpuWaitWriteEndText[];
extern char gSpuIrqTimeoutFormat[];
extern char gSpuWaitIrqOnText[];
extern char gSpuWaitIrqOffText[];

/* s_cb.c */
void _SpuCallback(void *f);

/* s_crwa.c */
s32 SpuClearReverbWorkArea(s32 mode);

/* s_dcb.c */
void _SpuDataCallback(void *f);

/* s_grmt.c */
void SpuGetReverbModeType(s32 *p);

/* s_gvex.c */
void SpuGetVoiceEnvelope(s32 voice, u16 *env);

/* s_ini.c */
void _SpuInit(s32 hot);
void SpuStart(void);

/* s_m_init.c */
s32 SpuInitMalloc(s32 num, SpuMemBlock *top);

/* s_m_util.c */
s32 _SpuIsInAllocateArea(u32 a);
s32 _SpuIsInAllocateArea_(u32 a);

/* s_q.c */
void SpuQuit(void);

/* s_r.c */
u32 SpuRead(void *addr, u32 size);

/* s_si.c */
s32 SpuSetIRQ(s32 on);

/* s_sia.c */
s32 SpuSetIRQAddr(u32 addr);

/* s_sic.c */
void (*SpuSetIRQCallback(void (*f)()))();

/* s_snc.c */
s32 SpuSetNoiseClock(s32 arg0);

/* s_sr.c */
s32 SpuSetReverb(s32 on);

/* s_sra.c */
void _spu_setReverbAttr(SpuReverbParam *param);

/* s_srmd.c */
void SpuSetReverbModeDepth(s16 left, s16 right);

/* s_srmt.c */
s32 SpuSetReverbModeType(s32 mode);

/* s_stc.c */
void SpuSetTransferCallback(void (*f)());

/* s_stm.c */
void SpuSetTransferMode(s32 mode);

/* s_stsa.c */
u32 SpuSetTransferStartAddr(u32 addr);

/* s_w.c */
u32 SpuWrite(void *addr, u32 size);

/* spu.c */
s32 _spu_init(s32 mode);
void _spu_writeByIO(u16 *p0, u32 n);
void _spu_FiDMA(void);
void _spu_Fr_(u32 a, u16 b, u32 n);
s32 _spu_t(s32 mode, ...);
s32 _spu_Fw(void *addr, s32 size);
s32 _spu_Fr(void *addr, s32 size);
void _spu_FsetRXX(s32 reg, u32 val, s32 mode);
s32 _spu_FsetRXXa(s32 reg, u32 val);
s32 _spu_FgetRXXa(s32 reg, s32 mode);
void _spu_FsetPCR(s32 on);
void _spu_FsetDelayW(void);
void _spu_FsetDelayR(void);
void _spu_Fw1ts(void);

/* other libraries */
s32 printfStub();
s32 ResetCallback(void);
s32 InterruptCallback(s32, void *);
s32 DMACallback(s32, void *);
s32 EnterCriticalSection(void);
s32 ExitCriticalSection(void);
s32 OpenEvent(u32, s32, s32, s32);
s32 EnableEvent(s32);
s32 DisableEvent(s32);
s32 CloseEvent(s32);
s32 WaitEvent(s32);
void DeliverEvent(u32, u32);

#endif
