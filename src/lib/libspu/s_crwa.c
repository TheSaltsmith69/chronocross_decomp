#include "spu.h"

s32 SpuClearReverbWorkArea(s32 mode) {
    s32 size, addr, n, go, old;
    s32 flag = 0;
    void (*volatile cb)() = 0;

    if ((u32)mode >= 10 || _SpuIsInAllocateArea_(_spu_rev_startaddr[mode])) {
        return -1;
    }
    if (mode == 0) {
        size = 0x10 << _spu_mem_mode_plus;
        addr = 0xFFF0 << _spu_mem_mode_plus;
    } else {
        size = (0x10000 - _spu_rev_startaddr[mode]) << _spu_mem_mode_plus;
        addr = _spu_rev_startaddr[mode] << _spu_mem_mode_plus;
    }
    old = _spu_transMode;
    if (old == 1) {
        _spu_transMode = 0;
        flag = 1;
    }
    go = 1;
    if (_spu_transferCallback) {
        cb = _spu_transferCallback;
        _spu_transferCallback = 0;
    }
    while (go) {
        if ((u32)size > 0x400) {
            n = 0x400;
        } else {
            n = size;
            go = 0;
        }
        _spu_t(2, addr);
        _spu_t(1);
        _spu_t(3, _spu_zerobuf, n);
        WaitEvent(_spu_EVdma);
        size -= 0x400;
        addr += 0x400;
    }
    if (flag) {
        _spu_transMode = old;
    }
    if (cb) {
        _spu_transferCallback = cb;
    }
    return 0;
}
__asm__(".word 0, 0, 0");
