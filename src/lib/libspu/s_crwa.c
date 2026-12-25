#include "common.h"

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_hArea;
extern volatile Spu_hArea *_spu_RXX_hArea asm("_spu_RXX");
extern volatile u32 *_spu_dma_madr_hArea asm("_spu_dma_madr");
extern volatile u32 *_spu_dma_bcr_hArea asm("_spu_dma_bcr");
extern volatile u32 *_spu_dma_chcr_hArea asm("_spu_dma_chcr");
extern volatile u32 *_spu_dma_dpcr_hArea asm("_spu_dma_dpcr");
extern u16 _spu_tsa_hArea asm("_spu_tsa");
extern s32 _spu_transMode_hArea asm("_spu_transMode");
extern s32 _spu_addrMode_hArea asm("_spu_addrMode");
extern s32 _spu_mem_mode_hArea asm("_spu_mem_mode");
extern s32 _spu_mem_mode_plus_hArea asm("_spu_mem_mode_plus");
extern s32 _spu_mem_mode_unit_hArea asm("_spu_mem_mode_unit");
extern s32 _spu_mem_mode_unitM_hArea asm("_spu_mem_mode_unitM");
extern s32 _spu_inTransfer_hArea asm("_spu_inTransfer");
extern void (*volatile _spu_transferCallback_hArea)() asm("_spu_transferCallback");
extern s32 _spu_IRQCallback_hArea asm("_spu_IRQCallback");
extern u16 _spu_silent_block_hArea[] asm("_spu_silent_block");
extern s32 _spu_dma_mode_hArea asm("_spu_dma_mode");
extern u32 _spu_dma_addr_hArea asm("_spu_dma_addr");
extern u32 _spu_dma_blocks_hArea asm("_spu_dma_blocks");
extern s32 _spu_rev_startaddr_hArea[] asm("_spu_rev_startaddr");
extern s32 _spu_EVdma_hArea asm("_spu_EVdma");
extern u8 _spu_zerobuf_hArea[] asm("_spu_zerobuf");
extern u16 _spu_RQ_hArea[] asm("_spu_RQ");
extern char gSpuTimeoutFormat_hArea[] asm("gSpuTimeoutFormat");
extern char gSpuWaitResetText_hArea[] asm("gSpuWaitResetText");
extern char gSpuWaitWriteReadyText_hArea[] asm("gSpuWaitWriteReadyText");
extern char gSpuWaitWriteEndText_hArea[] asm("gSpuWaitWriteEndText");
extern char gSpuIrqTimeoutFormat_hArea[] asm("gSpuIrqTimeoutFormat");
extern char gSpuWaitIrqOnText_hArea[] asm("gSpuWaitIrqOnText");
extern char gSpuWaitIrqOffText_hArea[] asm("gSpuWaitIrqOffText");
extern void _spu_Fw1ts_hArea(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_hArea(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_hArea(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_hArea(void *, s32) asm("_spu_writeByIO");
extern s32 _spu_t_hArea(s32, ...) asm("_spu_t");
extern s32 printfStub_hArea() asm("printfStub");
extern s32 WaitEvent_hArea(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__hArea(s32) asm("_SpuIsInAllocateArea_");
s32 SpuClearReverbWorkArea(s32 mode) {
    s32 size, addr, n, go, old;
    s32 flag = 0;
    void (*volatile cb)() = 0;

    if ((u32)mode >= 10 || _SpuIsInAllocateArea__hArea(_spu_rev_startaddr_hArea[mode])) {
        return -1;
    }
    if (mode == 0) {
        size = 0x10 << _spu_mem_mode_plus_hArea;
        addr = 0xFFF0 << _spu_mem_mode_plus_hArea;
    } else {
        size = (0x10000 - _spu_rev_startaddr_hArea[mode]) << _spu_mem_mode_plus_hArea;
        addr = _spu_rev_startaddr_hArea[mode] << _spu_mem_mode_plus_hArea;
    }
    old = _spu_transMode_hArea;
    if (old == 1) {
        _spu_transMode_hArea = 0;
        flag = 1;
    }
    go = 1;
    if (_spu_transferCallback_hArea) {
        cb = _spu_transferCallback_hArea;
        _spu_transferCallback_hArea = 0;
    }
    while (go) {
        if ((u32)size > 0x400) {
            n = 0x400;
        } else {
            n = size;
            go = 0;
        }
        _spu_t_hArea(2, addr);
        _spu_t_hArea(1);
        _spu_t_hArea(3, _spu_zerobuf_hArea, n);
        WaitEvent_hArea(_spu_EVdma_hArea);
        size -= 0x400;
        addr += 0x400;
    }
    if (flag) {
        _spu_transMode_hArea = old;
    }
    if (cb) {
        _spu_transferCallback_hArea = cb;
    }
    return 0;
}
__asm__(".word 0, 0, 0");
