#include "common.h"

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_htIRQ;
extern volatile Spu_htIRQ *_spu_RXX_htIRQ asm("_spu_RXX");
extern volatile u32 *_spu_dma_madr_htIRQ asm("_spu_dma_madr");
extern volatile u32 *_spu_dma_bcr_htIRQ asm("_spu_dma_bcr");
extern volatile u32 *_spu_dma_chcr_htIRQ asm("_spu_dma_chcr");
extern volatile u32 *_spu_dma_dpcr_htIRQ asm("_spu_dma_dpcr");
extern u16 _spu_tsa_htIRQ asm("_spu_tsa");
extern s32 _spu_transMode_htIRQ asm("_spu_transMode");
extern s32 _spu_addrMode_htIRQ asm("_spu_addrMode");
extern s32 _spu_mem_mode_htIRQ asm("_spu_mem_mode");
extern s32 _spu_mem_mode_plus_htIRQ asm("_spu_mem_mode_plus");
extern s32 _spu_mem_mode_unit_htIRQ asm("_spu_mem_mode_unit");
extern s32 _spu_mem_mode_unitM_htIRQ asm("_spu_mem_mode_unitM");
extern s32 _spu_inTransfer_htIRQ asm("_spu_inTransfer");
extern void (*_spu_transferCallback_htIRQ)() asm("_spu_transferCallback");
extern s32 _spu_IRQCallback_htIRQ asm("_spu_IRQCallback");
extern u16 _spu_silent_block_htIRQ[] asm("_spu_silent_block");
extern s32 _spu_dma_mode_htIRQ asm("_spu_dma_mode");
extern u32 _spu_dma_addr_htIRQ asm("_spu_dma_addr");
extern u32 _spu_dma_blocks_htIRQ asm("_spu_dma_blocks");
extern s32 _spu_rev_startaddr_htIRQ[] asm("_spu_rev_startaddr");
extern s32 _spu_EVdma_htIRQ asm("_spu_EVdma");
extern u8 _spu_zerobuf_htIRQ[] asm("_spu_zerobuf");
extern u16 _spu_RQ_htIRQ[] asm("_spu_RQ");
extern char gSpuTimeoutFormat_htIRQ[] asm("gSpuTimeoutFormat");
extern char gSpuWaitResetText_htIRQ[] asm("gSpuWaitResetText");
extern char gSpuWaitWriteReadyText_htIRQ[] asm("gSpuWaitWriteReadyText");
extern char gSpuWaitWriteEndText_htIRQ[] asm("gSpuWaitWriteEndText");
extern char gSpuIrqTimeoutFormat_htIRQ[] asm("gSpuIrqTimeoutFormat");
extern char gSpuWaitIrqOnText_htIRQ[] asm("gSpuWaitIrqOnText");
extern char gSpuWaitIrqOffText_htIRQ[] asm("gSpuWaitIrqOffText");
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
        _spu_RXX_htIRQ->h1AA &= ~0x40;
        i = 0;
        while (_spu_RXX_htIRQ->h1AA & 0x40) {
            if (++i > 0xF00) {
                func_80043B28_htIRQ(gSpuIrqTimeoutFormat_htIRQ, gSpuWaitIrqOnText_htIRQ);
                return -1;
            }
        }
    }
    if (on == 1 || on == 3) {
        _spu_RXX_htIRQ->h1AA |= 0x40;
        i = 0;
        while (!(_spu_RXX_htIRQ->h1AA & 0x40)) {
            if (++i > 0xF00) {
                func_80043B28_htIRQ(gSpuIrqTimeoutFormat_htIRQ, gSpuWaitIrqOffText_htIRQ);
                return -1;
            }
        }
    }
    return on;
}
__asm__(".word 0");
