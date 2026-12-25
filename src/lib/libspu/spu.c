#include "spu.h"

s32 _spu_init(s32 mode) {
    u32 i;
    s32 j;

    *_spu_dma_dpcr |= 0xB0000;
    _spu_transMode = 0;
    _spu_addrMode = 0;
    _spu_tsa = 0;
    _spu_RXX->mainVolL = 0;
    _spu_RXX->mainVolR = 0;
    _spu_RXX->control = 0;
    _spu_Fw1ts();
    _spu_RXX->mainVolL = 0;
    _spu_RXX->mainVolR = 0;
    i = 0;
    while (_spu_RXX->status & 0x7FF) {
        if (++i > SPU_TIMEOUT) {
            printfStub(gSpuTimeoutFormat, gSpuWaitResetText);
            break;
        }
    }
    _spu_mem_mode = 2;
    _spu_mem_mode_plus = 3;
    _spu_mem_mode_unit = 8;
    _spu_mem_mode_unitM = 7;
    _spu_RXX->transferControl = 4;
    _spu_RXX->reverbVolL = 0;
    _spu_RXX->reverbVolR = 0;
    _spu_RXX->keyOff0 = 0xFFFF;
    _spu_RXX->keyOff1 = 0xFFFF;
    _spu_RXX->reverb0 = 0;
    _spu_RXX->reverb1 = 0;
    for (j = 0; j < 10; j++) {
        _spu_RQ[j] = 0;
    }
    if (mode == 0) {
        _spu_tsa = 0x200;
        _spu_RXX->fm0 = 0;
        _spu_RXX->fm1 = 0;
        _spu_RXX->noise0 = 0;
        _spu_RXX->noise1 = 0;
        _spu_RXX->cdVolL = 0;
        _spu_RXX->cdVolR = 0;
        _spu_RXX->extVolL = 0;
        _spu_RXX->extVolR = 0;
        _spu_writeByIO(_spu_silent_block, 16);
        for (j = 0; j < 24; j++) {
            _spu_RXX->voice[j].volL = 0;
            _spu_RXX->voice[j].volR = 0;
            _spu_RXX->voice[j].pitch = 0x3FFF;
            _spu_RXX->voice[j].addr = 0x200;
            _spu_RXX->voice[j].adsr1 = 0;
            _spu_RXX->voice[j].adsr2 = 0;
        }
        _spu_RXX->keyOn0 = 0xFFFF;
        _spu_RXX->keyOn1 = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_RXX->keyOff0 = 0xFFFF;
        _spu_RXX->keyOff1 = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    _spu_inTransfer = 1;
    _spu_RXX->control = SPU_ON;
    _spu_transferCallback = 0;
    _spu_IRQCallback = 0;
    return 0;
}

void _spu_writeByIO(u16 *p0, u32 n) {
    u32 i;
    s32 j, k;
    u16 c;
    u16 *p = p0;
    u16 st = _spu_RXX->status & 0x7FF;

    _spu_RXX->transferAddr = _spu_tsa;
    _spu_Fw1ts();
    while (n) {
        k = n > 64 ? 64 : n;
        for (j = 0; j < k; j += 2) {
            _spu_RXX->transferData = *p++;
        }
        c = _spu_RXX->control;
        c &= ~SPU_TRANSFER;
        c |= SPU_BY_CPU;
        _spu_RXX->control = c;
        _spu_Fw1ts();
        i = 0;
        while (_spu_RXX->status & 0x400) {
            if (++i > SPU_TIMEOUT) {
                printfStub(gSpuTimeoutFormat, gSpuWaitWriteReadyText);
                break;
            }
        }
        _spu_Fw1ts();
        _spu_Fw1ts();
        n -= k;
    }
    c = _spu_RXX->control;
    c &= ~SPU_TRANSFER;
    _spu_RXX->control = c;
    i = 0;
    while ((_spu_RXX->status & 0x7FF) != st) {
        if (++i > SPU_TIMEOUT) {
            printfStub(gSpuTimeoutFormat, gSpuWaitWriteEndText);
            break;
        }
    }
}

void _spu_FiDMA(void) {
    u32 i;
    if (_spu_dma_mode == 0) {
        _spu_Fw1ts();
    }
    _spu_RXX->control &= ~SPU_TRANSFER;
    i = 0;
    while (_spu_RXX->control & SPU_TRANSFER) {
        if (++i > SPU_TIMEOUT) {
            break;
        }
    }
    if (_spu_transferCallback != 0) {
        _spu_transferCallback();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

void _spu_Fr_(u32 a, u16 b, u32 n) {
    _spu_RXX->transferAddr = b;
    _spu_Fw1ts();
    _spu_RXX->control |= SPU_DMA_READ;
    _spu_Fw1ts();
    _spu_FsetDelayR();
    *_spu_dma_madr = a;
    *_spu_dma_bcr = (n << 16) | 0x10;
    _spu_dma_mode = 1;
    *_spu_dma_chcr = 0x01000200;
}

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
        _spu_tsa = a >> _spu_mem_mode_plus;
        _spu_RXX->transferAddr = _spu_tsa;
        break;
    case 1:
        _spu_dma_mode = 0;
        i = 0;
        while (_spu_RXX->transferAddr != _spu_tsa) {
            if (++i > SPU_TIMEOUT) {
                return -2;
            }
        }
        _spu_RXX->control = (_spu_RXX->control & ~SPU_TRANSFER) | SPU_DMA_WRITE;
        break;
    case 0:
        _spu_dma_mode = 1;
        i = 0;
        while (_spu_RXX->transferAddr != _spu_tsa) {
            if (++i > SPU_TIMEOUT) {
                return -2;
            }
        }
        _spu_RXX->control |= SPU_DMA_READ;
        break;
    case 3:
        ck = _spu_dma_mode == 1 ? SPU_DMA_READ : SPU_DMA_WRITE;
        i = 0;
        while ((_spu_RXX->control & SPU_TRANSFER) != (u16)ck) {
            if (++i > SPU_TIMEOUT) {
                return -2;
            }
        }
        if (_spu_dma_mode == 1) {
            _spu_FsetDelayR();
        } else {
            _spu_FsetDelayW();
        }
        a = (ap += 4, *(u32 *)(ap - 4));
        _spu_dma_addr = a;
        a = (ap += 4, *(u32 *)(ap - 4));
        _spu_dma_blocks = (a >> 6) + ((a & 0x3F) ? 1 : 0);
        *_spu_dma_madr = _spu_dma_addr;
        *_spu_dma_bcr = (_spu_dma_blocks << 16) | 0x10;
        c = 0x01000201;
        if (_spu_dma_mode == 1) {
            c = 0x01000200;
        }
        *_spu_dma_chcr = c;
        break;
    }
    return 0;
}

s32 _spu_Fw(void *addr, s32 size) {
    if (_spu_transMode == 0) {
        _spu_t(2, _spu_tsa << _spu_mem_mode_plus);
        _spu_t(1);
        _spu_t(3, addr, size);
    } else {
        _spu_writeByIO(addr, size);
    }
    return size;
}

s32 _spu_Fr(void *addr, s32 size) {
    _spu_t(2, _spu_tsa << _spu_mem_mode_plus);
    _spu_t(0);
    _spu_t(3, addr, size);
    return size;
}

void _spu_FsetRXX(s32 reg, u32 val, s32 mode) {
    if (mode == 0) {
        ((u16 *)_spu_RXX)[reg] = val;
    } else {
        ((u16 *)_spu_RXX)[reg] = val >> _spu_mem_mode_plus;
    }
}

s32 _spu_FsetRXXa(s32 reg, u32 val) {
    u32 s; u16 v;

    if (_spu_mem_mode) {
        if (val % (u32)_spu_mem_mode_unit) {
            val += _spu_mem_mode_unit;
            val &= ~_spu_mem_mode_unitM;
        }
    }
    v = s = val >> _spu_mem_mode_plus;
    switch (reg) {
    case -1:
        return v;
    case -2:
        return val;
    default:
        ((volatile u16 *)_spu_RXX)[reg] = s;
        return val;
    }
}

s32 _spu_FgetRXXa(s32 reg, s32 mode) {
    u16 v = ((u16 *)_spu_RXX)[reg];
    if (mode == -1) {
        return v;
    }
    return v << _spu_mem_mode_plus;
}

void _spu_FsetPCR(s32 on) {
    *_spu_dma_dpcr &= 0xFFF8FFFF;
    if (on) {
        *_spu_dma_dpcr |= 0x30000;
    } else {
        *_spu_dma_dpcr |= 0x50000;
    }
}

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
