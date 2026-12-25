#include "common.h"

typedef struct { u32 mask; u8 p[0x40]; } Rv_hType;
typedef struct { s32 mode; s16 l, r; s32 delay, feedback; } Ra_hType;
typedef struct { u16 p[0xC2]; u16 h184, h186; u16 q[0x11]; u16 h1AA; } Spu_hType;
extern s32 _SpuIsInAllocateArea__hType(s32) asm("_SpuIsInAllocateArea_");
extern void _spu_setReverbAttr_hType(Rv_hType *) asm("_spu_setReverbAttr");
extern s32 SpuClearReverbWorkArea_hType(s32) asm("SpuClearReverbWorkArea");
extern void _spu_FsetRXX_hType(s32, s32, s32) asm("_spu_FsetRXX");
extern s32 _spu_rev_startaddr_hType[] asm("_spu_rev_startaddr");
extern Rv_hType _spu_rev_param_hType[] asm("_spu_rev_param");
extern s32 _spu_rev_offsetaddr_hType asm("_spu_rev_offsetaddr");
extern Ra_hType _spu_rev_attr_mode_hType asm("_spu_rev_attr_mode");
extern volatile Spu_hType *_spu_RXX_hType asm("_spu_RXX");
s32 SpuSetReverbModeType(s32 mode) {
    Rv_hType a;
    s32 clr, on, t;

    clr = 0;
    if (mode & 0x100) {
        mode &= ~0x100;
        clr = 1;
    }
    if ((u32)mode >= 10 || _SpuIsInAllocateArea__hType(_spu_rev_startaddr_hType[mode])) {
        return -1;
    }
    _spu_rev_attr_mode_hType.mode = mode;
    _spu_rev_offsetaddr_hType = _spu_rev_startaddr_hType[mode];
    {
        u8 *d = (u8 *)&a, *s = (u8 *)&_spu_rev_param_hType[mode];
        s32 n = 0x44;
        for (n--; n != -1; n--) {
            *d++ = *s++;
        }
    }
    a.mask = 0;
    switch (mode) {
    case 7:
        _spu_rev_attr_mode_hType.feedback = 0x7F;
        _spu_rev_attr_mode_hType.delay = 0x7F;
        break;
    case 8:
        _spu_rev_attr_mode_hType.feedback = 0;
        _spu_rev_attr_mode_hType.delay = 0x7F;
        break;
    default:
        _spu_rev_attr_mode_hType.feedback = 0;
        _spu_rev_attr_mode_hType.delay = 0;
        break;
    }
    t = (_spu_RXX_hType->h1AA >> 7) & 1;
    on = t;
    if (t) {
        _spu_RXX_hType->h1AA &= 0xFF7F;
    }
    _spu_RXX_hType->h184 = 0;
    _spu_RXX_hType->h186 = 0;
    _spu_rev_attr_mode_hType.l = 0;
    _spu_rev_attr_mode_hType.r = 0;
    _spu_setReverbAttr_hType(&a);
    if (clr) {
        SpuClearReverbWorkArea_hType(mode);
    }
    _spu_FsetRXX_hType(0xD1, _spu_rev_offsetaddr_hType, 0);
    if (on) {
        _spu_RXX_hType->h1AA |= 0x80;
    }
    return 0;
}
