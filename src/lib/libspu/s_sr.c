#include "common.h"

extern u16 *_spu_RXX_n asm("_spu_RXX");
extern s32 _spu_rev_flag_r asm("_spu_rev_flag");
extern s32 _spu_rev_reserve_wa_r asm("_spu_rev_reserve_wa");
extern s32 _spu_rev_offsetaddr_r asm("_spu_rev_offsetaddr");
s32 _SpuIsInAllocateArea__r(s32) asm("_SpuIsInAllocateArea_");
s32 SpuSetReverb(s32 on) {
    switch (on) {
    case 0:
        _spu_rev_flag_r = 0;
        _spu_RXX_n[0xD5] &= ~0x80;
        break;
    case 1:
        if (_spu_rev_reserve_wa_r != on && _SpuIsInAllocateArea__r(_spu_rev_offsetaddr_r)) {
            _spu_rev_flag_r = 0;
            _spu_RXX_n[0xD5] &= ~0x80;
        } else {
            _spu_rev_flag_r = on;
            _spu_RXX_n[0xD5] |= 0x80;
        }
        break;
    }
    return _spu_rev_flag_r;
}
