#include "common.h"

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_hinit;
extern volatile Spu_hinit *_spu_RXX_hinit asm("_spu_RXX");
extern volatile u32 *_spu_dma_madr_hinit asm("_spu_dma_madr");
extern volatile u32 *_spu_dma_bcr_hinit asm("_spu_dma_bcr");
extern volatile u32 *_spu_dma_chcr_hinit asm("_spu_dma_chcr");
extern volatile u32 *_spu_dma_dpcr_hinit asm("_spu_dma_dpcr");
extern u16 _spu_tsa_hinit asm("_spu_tsa");
extern s32 _spu_transMode_hinit asm("_spu_transMode");
extern s32 _spu_addrMode_hinit asm("_spu_addrMode");
extern s32 _spu_mem_mode_hinit asm("_spu_mem_mode");
extern s32 _spu_mem_mode_plus_hinit asm("_spu_mem_mode_plus");
extern s32 _spu_mem_mode_unit_hinit asm("_spu_mem_mode_unit");
extern s32 _spu_mem_mode_unitM_hinit asm("_spu_mem_mode_unitM");
extern s32 _spu_inTransfer_hinit asm("_spu_inTransfer");
extern void (*volatile _spu_transferCallback_hinit)() asm("_spu_transferCallback");
extern volatile s32 _spu_IRQCallback_hinit asm("_spu_IRQCallback");
extern u16 _spu_silent_block_hinit[] asm("_spu_silent_block");
extern s32 _spu_dma_mode_hinit asm("_spu_dma_mode");
extern u32 _spu_dma_addr_hinit asm("_spu_dma_addr");
extern u32 _spu_dma_blocks_hinit asm("_spu_dma_blocks");
extern s32 _spu_rev_startaddr_hinit[] asm("_spu_rev_startaddr");
extern s32 _spu_EVdma_hinit asm("_spu_EVdma");
extern u8 _spu_zerobuf_hinit[] asm("_spu_zerobuf");
extern volatile u16 _spu_RQ_hinit[] asm("_spu_RQ");
extern char gSpuTimeoutFormat_hinit[] asm("gSpuTimeoutFormat");
extern char gSpuWaitResetText_hinit[] asm("gSpuWaitResetText");
extern char gSpuWaitWriteReadyText_hinit[] asm("gSpuWaitWriteReadyText");
extern char gSpuWaitWriteEndText_hinit[] asm("gSpuWaitWriteEndText");
extern char gSpuIrqTimeoutFormat_hinit[] asm("gSpuIrqTimeoutFormat");
extern char gSpuWaitIrqOnText_hinit[] asm("gSpuWaitIrqOnText");
extern char gSpuWaitIrqOffText_hinit[] asm("gSpuWaitIrqOffText");
extern void _spu_Fw1ts_hinit(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_hinit(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_hinit(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_hinit(void *, s32) asm("_spu_writeByIO");
extern s32 _spu_t_hinit(s32, ...) asm("_spu_t");
extern s32 func_80043B28_hinit() asm("printfStub");
extern s32 WaitEvent_hinit(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__hinit(s32) asm("_SpuIsInAllocateArea_");
s32 _spu_init(s32 mode) {
    u32 i;
    s32 j;

    *_spu_dma_dpcr_hinit |= 0xB0000;
    _spu_transMode_hinit = 0;
    _spu_addrMode_hinit = 0;
    _spu_tsa_hinit = 0;
    _spu_RXX_hinit->h180 = 0;
    _spu_RXX_hinit->h182 = 0;
    _spu_RXX_hinit->h1AA = 0;
    _spu_Fw1ts_hinit();
    _spu_RXX_hinit->h180 = 0;
    _spu_RXX_hinit->h182 = 0;
    i = 0;
    while (_spu_RXX_hinit->h1AE & 0x7FF) {
        if (++i > 0xF00) {
            func_80043B28_hinit(gSpuTimeoutFormat_hinit, gSpuWaitResetText_hinit);
            break;
        }
    }
    _spu_mem_mode_hinit = 2;
    _spu_mem_mode_plus_hinit = 3;
    _spu_mem_mode_unit_hinit = 8;
    _spu_mem_mode_unitM_hinit = 7;
    _spu_RXX_hinit->h1AC = 4;
    _spu_RXX_hinit->h184 = 0;
    _spu_RXX_hinit->h186 = 0;
    _spu_RXX_hinit->h18C = 0xFFFF;
    _spu_RXX_hinit->h18E = 0xFFFF;
    _spu_RXX_hinit->h198 = 0;
    _spu_RXX_hinit->h19A = 0;
    for (j = 0; j < 10; j++) {
        _spu_RQ_hinit[j] = 0;
    }
    if (mode == 0) {
        _spu_tsa_hinit = 0x200;
        _spu_RXX_hinit->h190 = 0;
        _spu_RXX_hinit->h192 = 0;
        _spu_RXX_hinit->h194 = 0;
        _spu_RXX_hinit->h196 = 0;
        _spu_RXX_hinit->h1B0 = 0;
        _spu_RXX_hinit->h1B2 = 0;
        _spu_RXX_hinit->h1B4 = 0;
        _spu_RXX_hinit->h1B6 = 0;
        _spu_writeByIO_hinit(_spu_silent_block_hinit, 16);
        for (j = 0; j < 24; j++) {
            _spu_RXX_hinit->v[j][0] = 0;
            _spu_RXX_hinit->v[j][1] = 0;
            _spu_RXX_hinit->v[j][2] = 0x3FFF;
            _spu_RXX_hinit->v[j][3] = 0x200;
            _spu_RXX_hinit->v[j][4] = 0;
            _spu_RXX_hinit->v[j][5] = 0;
        }
        _spu_RXX_hinit->h188 = 0xFFFF;
        _spu_RXX_hinit->h18A = 0xFF;
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_RXX_hinit->h18C = 0xFFFF;
        _spu_RXX_hinit->h18E = 0xFF;
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
    }
    _spu_inTransfer_hinit = 1;
    _spu_RXX_hinit->h1AA = 0xC000;
    _spu_transferCallback_hinit = 0;
    _spu_IRQCallback_hinit = 0;
    return 0;
}

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_h8BB4;
extern volatile Spu_h8BB4 *_spu_RXX_h8BB4 asm("_spu_RXX");
extern volatile u32 *_spu_dma_madr_h8BB4 asm("_spu_dma_madr");
extern volatile u32 *_spu_dma_bcr_h8BB4 asm("_spu_dma_bcr");
extern volatile u32 *_spu_dma_chcr_h8BB4 asm("_spu_dma_chcr");
extern volatile u32 *_spu_dma_dpcr_h8BB4 asm("_spu_dma_dpcr");
extern u16 _spu_tsa_h8BB4 asm("_spu_tsa");
extern s32 _spu_transMode_h8BB4 asm("_spu_transMode");
extern s32 _spu_addrMode_h8BB4 asm("_spu_addrMode");
extern s32 _spu_mem_mode_h8BB4 asm("_spu_mem_mode");
extern s32 _spu_mem_mode_plus_h8BB4 asm("_spu_mem_mode_plus");
extern s32 _spu_mem_mode_unit_h8BB4 asm("_spu_mem_mode_unit");
extern s32 _spu_mem_mode_unitM_h8BB4 asm("_spu_mem_mode_unitM");
extern s32 _spu_inTransfer_h8BB4 asm("_spu_inTransfer");
extern void (*_spu_transferCallback_h8BB4)() asm("_spu_transferCallback");
extern s32 _spu_IRQCallback_h8BB4 asm("_spu_IRQCallback");
extern u16 _spu_silent_block_h8BB4[] asm("_spu_silent_block");
extern s32 _spu_dma_mode_h8BB4 asm("_spu_dma_mode");
extern u32 _spu_dma_addr_h8BB4 asm("_spu_dma_addr");
extern u32 _spu_dma_blocks_h8BB4 asm("_spu_dma_blocks");
extern s32 _spu_rev_startaddr_h8BB4[] asm("_spu_rev_startaddr");
extern s32 _spu_EVdma_h8BB4 asm("_spu_EVdma");
extern u8 _spu_zerobuf_h8BB4[] asm("_spu_zerobuf");
extern u16 _spu_RQ_h8BB4[] asm("_spu_RQ");
extern char gSpuTimeoutFormat_h8BB4[] asm("gSpuTimeoutFormat");
extern char gSpuWaitResetText_h8BB4[] asm("gSpuWaitResetText");
extern char gSpuWaitWriteReadyText_h8BB4[] asm("gSpuWaitWriteReadyText");
extern char gSpuWaitWriteEndText_h8BB4[] asm("gSpuWaitWriteEndText");
extern char gSpuIrqTimeoutFormat_h8BB4[] asm("gSpuIrqTimeoutFormat");
extern char gSpuWaitIrqOnText_h8BB4[] asm("gSpuWaitIrqOnText");
extern char gSpuWaitIrqOffText_h8BB4[] asm("gSpuWaitIrqOffText");
extern void _spu_Fw1ts_h8BB4(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_h8BB4(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_h8BB4(void) asm("_spu_FsetDelayW");
extern s32 _spu_t_h8BB4(s32, ...) asm("_spu_t");
extern s32 printfStub_h8BB4() asm("printfStub");
extern s32 WaitEvent_h8BB4(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__h8BB4(s32) asm("_SpuIsInAllocateArea_");
void _spu_writeByIO(u16 *p0, u32 n) {
    u32 i;
    s32 j, k;
    u16 c;
    u16 *p = p0;
    u16 st = _spu_RXX_h8BB4->h1AE & 0x7FF;

    _spu_RXX_h8BB4->h1A6 = _spu_tsa_h8BB4;
    _spu_Fw1ts_h8BB4();
    while (n) {
        k = n > 64 ? 64 : n;
        for (j = 0; j < k; j += 2) {
            _spu_RXX_h8BB4->h1A8 = *p++;
        }
        c = _spu_RXX_h8BB4->h1AA;
        c &= ~0x30;
        c |= 0x10;
        _spu_RXX_h8BB4->h1AA = c;
        _spu_Fw1ts_h8BB4();
        i = 0;
        while (_spu_RXX_h8BB4->h1AE & 0x400) {
            if (++i > 0xF00) {
                printfStub_h8BB4(gSpuTimeoutFormat_h8BB4, gSpuWaitWriteReadyText_h8BB4);
                break;
            }
        }
        _spu_Fw1ts_h8BB4();
        _spu_Fw1ts_h8BB4();
        n -= k;
    }
    c = _spu_RXX_h8BB4->h1AA;
    c &= ~0x30;
    _spu_RXX_h8BB4->h1AA = c;
    i = 0;
    while ((_spu_RXX_h8BB4->h1AE & 0x7FF) != st) {
        if (++i > 0xF00) {
            printfStub_h8BB4(gSpuTimeoutFormat_h8BB4, gSpuWaitWriteEndText_h8BB4);
            break;
        }
    }
}

typedef struct { u16 h[0x100]; } Spr_hiDMA;
extern s32 _spu_dma_mode_hiDMA asm("_spu_dma_mode");
extern void _spu_Fw1ts_hiDMA(void) asm("_spu_Fw1ts");
extern volatile Spr_hiDMA *_spu_RXX_hiDMA asm("_spu_RXX");
extern void (*volatile _spu_transferCallback_hiDMA)(void) asm("_spu_transferCallback");
extern void DeliverEvent_hiDMA(u32, u32) asm("DeliverEvent");
void _spu_FiDMA(void) {
    u32 i;
    if (_spu_dma_mode_hiDMA == 0) {
        _spu_Fw1ts_hiDMA();
    }
    _spu_RXX_hiDMA->h[0xD5] &= ~0x30;
    i = 0;
    while (_spu_RXX_hiDMA->h[0xD5] & 0x30) {
        if (++i > 0xF00) {
            break;
        }
    }
    if (_spu_transferCallback_hiDMA != 0) {
        _spu_transferCallback_hiDMA();
    } else {
        DeliverEvent_hiDMA(0xF0000009, 0x20);
    }
}

typedef struct { u8 p[0x1A6]; u16 h1A6, h1A8, h1AA; } Sp_h_Fr_;
extern volatile Sp_h_Fr_ *_spu_RXX_h_Fr_ asm("_spu_RXX");
extern void _spu_Fw1ts_h_Fr_(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_h_Fr_(void) asm("_spu_FsetDelayR");
extern volatile u32 *_spu_dma_madr_h_Fr_ asm("_spu_dma_madr");
extern volatile u32 *_spu_dma_bcr_h_Fr_ asm("_spu_dma_bcr");
extern volatile u32 *_spu_dma_chcr_h_Fr_ asm("_spu_dma_chcr");
extern s32 _spu_dma_mode_h_Fr_ asm("_spu_dma_mode");
void _spu_Fr_(u32 a, u16 b, u32 n) {
    _spu_RXX_h_Fr_->h1A6 = b;
    _spu_Fw1ts_h_Fr_();
    _spu_RXX_h_Fr_->h1AA |= 0x30;
    _spu_Fw1ts_h_Fr_();
    _spu_FsetDelayR_h_Fr_();
    *_spu_dma_madr_h_Fr_ = a;
    *_spu_dma_bcr_h_Fr_ = (n << 16) | 0x10;
    _spu_dma_mode_h_Fr_ = 1;
    *_spu_dma_chcr_h_Fr_ = 0x01000200;
}

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_hpu_t;
extern volatile Spu_hpu_t *_spu_RXX_hpu_t asm("_spu_RXX");
extern volatile u32 *_spu_dma_madr_hpu_t asm("_spu_dma_madr");
extern volatile u32 *_spu_dma_bcr_hpu_t asm("_spu_dma_bcr");
extern volatile u32 *_spu_dma_chcr_hpu_t asm("_spu_dma_chcr");
extern volatile u32 *_spu_dma_dpcr_hpu_t asm("_spu_dma_dpcr");
extern u16 _spu_tsa_hpu_t asm("_spu_tsa");
extern s32 _spu_transMode_hpu_t asm("_spu_transMode");
extern s32 _spu_addrMode_hpu_t asm("_spu_addrMode");
extern s32 _spu_mem_mode_hpu_t asm("_spu_mem_mode");
extern s32 _spu_mem_mode_plus_hpu_t asm("_spu_mem_mode_plus");
extern s32 _spu_mem_mode_unit_hpu_t asm("_spu_mem_mode_unit");
extern s32 _spu_mem_mode_unitM_hpu_t asm("_spu_mem_mode_unitM");
extern s32 _spu_inTransfer_hpu_t asm("_spu_inTransfer");
extern void (*_spu_transferCallback_hpu_t)() asm("_spu_transferCallback");
extern s32 _spu_IRQCallback_hpu_t asm("_spu_IRQCallback");
extern u16 _spu_silent_block_hpu_t[] asm("_spu_silent_block");
extern s32 _spu_dma_mode_hpu_t asm("_spu_dma_mode");
extern u32 _spu_dma_addr_hpu_t asm("_spu_dma_addr");
extern u32 _spu_dma_blocks_hpu_t asm("_spu_dma_blocks");
extern s32 _spu_rev_startaddr_hpu_t[] asm("_spu_rev_startaddr");
extern s32 _spu_EVdma_hpu_t asm("_spu_EVdma");
extern u8 _spu_zerobuf_hpu_t[] asm("_spu_zerobuf");
extern u16 _spu_RQ_hpu_t[] asm("_spu_RQ");
extern char gSpuTimeoutFormat_hpu_t[] asm("gSpuTimeoutFormat");
extern char gSpuWaitResetText_hpu_t[] asm("gSpuWaitResetText");
extern char gSpuWaitWriteReadyText_hpu_t[] asm("gSpuWaitWriteReadyText");
extern char gSpuWaitWriteEndText_hpu_t[] asm("gSpuWaitWriteEndText");
extern char gSpuIrqTimeoutFormat_hpu_t[] asm("gSpuIrqTimeoutFormat");
extern char gSpuWaitIrqOnText_hpu_t[] asm("gSpuWaitIrqOnText");
extern char gSpuWaitIrqOffText_hpu_t[] asm("gSpuWaitIrqOffText");
extern void _spu_Fw1ts_hpu_t(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_hpu_t(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_hpu_t(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_hpu_t(void *, s32) asm("_spu_writeByIO");
extern s32 func_80043B28_hpu_t() asm("printfStub");
extern s32 WaitEvent_hpu_t(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__hpu_t(s32) asm("_SpuIsInAllocateArea_");
s32 _spu_t(s32 mode, ...) {
    u32 i;
    u16 ck;
    u32 sz;
    u32 c;
    char *ap = (char *)&mode + 4;
    u32 a;

    switch (mode) {
    case 2:
        a = (ap += 4, *(u32 *)(ap - 4));
        _spu_tsa_hpu_t = a >> _spu_mem_mode_plus_hpu_t;
        _spu_RXX_hpu_t->h1A6 = _spu_tsa_hpu_t;
        break;
    case 1:
        _spu_dma_mode_hpu_t = 0;
        i = 0;
        while (_spu_RXX_hpu_t->h1A6 != _spu_tsa_hpu_t) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        _spu_RXX_hpu_t->h1AA = (_spu_RXX_hpu_t->h1AA & ~0x30) | 0x20;
        break;
    case 0:
        _spu_dma_mode_hpu_t = 1;
        i = 0;
        while (_spu_RXX_hpu_t->h1A6 != _spu_tsa_hpu_t) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        _spu_RXX_hpu_t->h1AA |= 0x30;
        break;
    case 3:
        ck = _spu_dma_mode_hpu_t == 1 ? 0x30 : 0x20;
        i = 0;
        while ((_spu_RXX_hpu_t->h1AA & 0x30) != (u16)ck) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        if (_spu_dma_mode_hpu_t == 1) {
            _spu_FsetDelayR_hpu_t();
        } else {
            _spu_FsetDelayW_hpu_t();
        }
        a = (ap += 4, *(u32 *)(ap - 4));
        _spu_dma_addr_hpu_t = a;
        a = (ap += 4, *(u32 *)(ap - 4));
        _spu_dma_blocks_hpu_t = (a >> 6) + ((a & 0x3F) ? 1 : 0);
        *_spu_dma_madr_hpu_t = _spu_dma_addr_hpu_t;
        *_spu_dma_bcr_hpu_t = (_spu_dma_blocks_hpu_t << 16) | 0x10;
        c = 0x01000201;
        if (_spu_dma_mode_hpu_t == 1) {
            c = 0x01000200;
        }
        *_spu_dma_chcr_hpu_t = c;
        break;
    }
    return 0;
}

extern s32 _spu_transMode_w asm("_spu_transMode");
extern u16 _spu_tsa_w asm("_spu_tsa");
extern s32 _spu_mem_mode_plus;
void _spu_t_w(s32, ...) asm("_spu_t");
void _spu_writeByIO_w(void *, s32) asm("_spu_writeByIO");
s32 _spu_Fw(void *addr, s32 size) {
    if (_spu_transMode_w == 0) {
        _spu_t_w(2, _spu_tsa_w << _spu_mem_mode_plus);
        _spu_t_w(1);
        _spu_t_w(3, addr, size);
    } else {
        _spu_writeByIO_w(addr, size);
    }
    return size;
}

extern u16 _spu_tsa_q asm("_spu_tsa");
extern s32 _spu_mem_mode_plus;
void _spu_t_q(s32, ...) asm("_spu_t");
s32 _spu_Fr(void *addr, s32 size) {
    _spu_t_q(2, _spu_tsa_q << _spu_mem_mode_plus);
    _spu_t_q(0);
    _spu_t_q(3, addr, size);
    return size;
}

extern u16 *_spu_RXX_n asm("_spu_RXX");
extern s32 _spu_mem_mode_plus;
void _spu_FsetRXX(s32 reg, u32 val, s32 mode) {
    if (mode == 0) {
        _spu_RXX_n[reg] = val;
    } else {
        _spu_RXX_n[reg] = val >> _spu_mem_mode_plus;
    }
}

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_hRXXa;
extern volatile Spu_hRXXa *_spu_RXX_hRXXa asm("_spu_RXX");
extern volatile u32 *_spu_dma_madr_hRXXa asm("_spu_dma_madr");
extern volatile u32 *_spu_dma_bcr_hRXXa asm("_spu_dma_bcr");
extern volatile u32 *_spu_dma_chcr_hRXXa asm("_spu_dma_chcr");
extern volatile u32 *_spu_dma_dpcr_hRXXa asm("_spu_dma_dpcr");
extern u16 _spu_tsa_hRXXa asm("_spu_tsa");
extern s32 _spu_transMode_hRXXa asm("_spu_transMode");
extern s32 _spu_addrMode_hRXXa asm("_spu_addrMode");
extern s32 _spu_mem_mode_hRXXa asm("_spu_mem_mode");
extern s32 _spu_mem_mode_plus_hRXXa asm("_spu_mem_mode_plus");
extern s32 _spu_mem_mode_unit_hRXXa asm("_spu_mem_mode_unit");
extern s32 _spu_mem_mode_unitM_hRXXa asm("_spu_mem_mode_unitM");
extern s32 _spu_inTransfer_hRXXa asm("_spu_inTransfer");
extern void (*_spu_transferCallback_hRXXa)() asm("_spu_transferCallback");
extern s32 _spu_IRQCallback_hRXXa asm("_spu_IRQCallback");
extern u16 _spu_silent_block_hRXXa[] asm("_spu_silent_block");
extern s32 _spu_dma_mode_hRXXa asm("_spu_dma_mode");
extern u32 _spu_dma_addr_hRXXa asm("_spu_dma_addr");
extern u32 _spu_dma_blocks_hRXXa asm("_spu_dma_blocks");
extern s32 _spu_rev_startaddr_hRXXa[] asm("_spu_rev_startaddr");
extern s32 _spu_EVdma_hRXXa asm("_spu_EVdma");
extern u8 _spu_zerobuf_hRXXa[] asm("_spu_zerobuf");
extern u16 _spu_RQ_hRXXa[] asm("_spu_RQ");
extern char gSpuTimeoutFormat_hRXXa[] asm("gSpuTimeoutFormat");
extern char gSpuWaitResetText_hRXXa[] asm("gSpuWaitResetText");
extern char gSpuWaitWriteReadyText_hRXXa[] asm("gSpuWaitWriteReadyText");
extern char gSpuWaitWriteEndText_hRXXa[] asm("gSpuWaitWriteEndText");
extern char gSpuIrqTimeoutFormat_hRXXa[] asm("gSpuIrqTimeoutFormat");
extern char gSpuWaitIrqOnText_hRXXa[] asm("gSpuWaitIrqOnText");
extern char gSpuWaitIrqOffText_hRXXa[] asm("gSpuWaitIrqOffText");
extern void _spu_Fw1ts_hRXXa(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_hRXXa(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_hRXXa(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_hRXXa(void *, s32) asm("_spu_writeByIO");
extern s32 _spu_t_hRXXa(s32, ...) asm("_spu_t");
extern s32 func_80043B28_hRXXa() asm("printfStub");
extern s32 WaitEvent_hRXXa(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__hRXXa(s32) asm("_SpuIsInAllocateArea_");
s32 _spu_FsetRXXa(s32 reg, u32 val) {
    u32 s; u16 v;

    if (_spu_mem_mode_hRXXa) {
        if (val % (u32)_spu_mem_mode_unit_hRXXa) {
            val += _spu_mem_mode_unit_hRXXa;
            val &= ~_spu_mem_mode_unitM_hRXXa;
        }
    }
    v = s = val >> _spu_mem_mode_plus_hRXXa;
    switch (reg) {
    case -1:
        return v;
    case -2:
        return val;
    default:
        ((volatile u16 *)_spu_RXX_hRXXa)[reg] = s;
        return val;
    }
}

extern u16 *_spu_RXX_n asm("_spu_RXX");
extern s32 _spu_mem_mode_plus;
s32 _spu_FgetRXXa(s32 reg, s32 mode) {
    u16 v = _spu_RXX_n[reg];
    if (mode == -1) {
        return v;
    }
    return v << _spu_mem_mode_plus;
}

extern u32 *_spu_dma_dpcr_r asm("_spu_dma_dpcr");
void _spu_FsetPCR(s32 on) {
    *_spu_dma_dpcr_r &= 0xFFF8FFFF;
    if (on) {
        *_spu_dma_dpcr_r |= 0x30000;
    } else {
        *_spu_dma_dpcr_r |= 0x50000;
    }
}

extern volatile u32 *_spu_delay;
void _spu_FsetDelayW(void) {
    *_spu_delay = (*_spu_delay & 0xF0FFFFFF) | 0x20000000;
}

void _spu_FsetDelayR(void) {
    *_spu_delay = (*_spu_delay & 0xF0FFFFFF) | 0x22000000;
}

void _spu_Fw1ts(void) {
    volatile s32 i;
    volatile s32 x;

    x = 13;
    for (i = 0; i < 60; i += 1) {
        x = x * 13;
    }
}
