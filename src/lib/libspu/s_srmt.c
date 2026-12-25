#include "spu.h"

s32 SpuSetReverbModeType(s32 mode) {
    SpuReverbParam a;
    s32 clr, on, t;

    clr = 0;
    if (mode & 0x100) {
        mode &= ~0x100;
        clr = 1;
    }
    if ((u32)mode >= 10 || _SpuIsInAllocateArea_(_spu_rev_startaddr[mode])) {
        return -1;
    }
    _spu_rev_attr.mode = mode;
    _spu_rev_offsetaddr = _spu_rev_startaddr[mode];
    {
        u8 *d = (u8 *)&a, *s = (u8 *)&_spu_rev_param[mode];
        s32 n = sizeof(SpuReverbParam);
        for (n--; n != -1; n--) {
            *d++ = *s++;
        }
    }
    a.mask = 0;
    switch (mode) {
    case 7:
        _spu_rev_attr.feedback = 0x7F;
        _spu_rev_attr.delay = 0x7F;
        break;
    case 8:
        _spu_rev_attr.feedback = 0;
        _spu_rev_attr.delay = 0x7F;
        break;
    default:
        _spu_rev_attr.feedback = 0;
        _spu_rev_attr.delay = 0;
        break;
    }
    t = (_spu_RXX->control >> 7) & 1;
    on = t;
    if (t) {
        _spu_RXX->control &= 0xFF7F;
    }
    _spu_RXX->reverbVolL = 0;
    _spu_RXX->reverbVolR = 0;
    _spu_rev_attr.depthL = 0;
    _spu_rev_attr.depthR = 0;
    _spu_setReverbAttr(&a);
    if (clr) {
        SpuClearReverbWorkArea(mode);
    }
    _spu_FsetRXX(SPU_REG_REVERB_ADDR, _spu_rev_offsetaddr, 0);
    if (on) {
        _spu_RXX->control |= SPU_REVERB_ON;
    }
    return 0;
}
