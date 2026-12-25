#include "spu.h"

s32 SpuSetReverb(s32 on) {
    switch (on) {
    case 0:
        _spu_rev_flag = 0;
        ((SpuRegs *)_spu_RXX)->control &= ~SPU_REVERB_ON;
        break;
    case 1:
        if (_spu_rev_reserve_wa != on && _SpuIsInAllocateArea_(_spu_rev_offsetaddr)) {
            _spu_rev_flag = 0;
            ((SpuRegs *)_spu_RXX)->control &= ~SPU_REVERB_ON;
        } else {
            _spu_rev_flag = on;
            ((SpuRegs *)_spu_RXX)->control |= SPU_REVERB_ON;
        }
        break;
    }
    return _spu_rev_flag;
}
