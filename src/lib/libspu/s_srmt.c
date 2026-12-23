#include "common.h"

typedef struct { u32 mask; u8 p[0x40]; } Rv_hType;
typedef struct { s32 mode; s16 l, r; s32 delay, feedback; } Ra_hType;
typedef struct { u16 p[0xC2]; u16 h184, h186; u16 q[0x11]; u16 h1AA; } Spu_hType;
extern s32 _SpuIsInAllocateArea__hType(s32) asm("_SpuIsInAllocateArea_");
extern void _spu_setReverbAttr_hType(Rv_hType *) asm("_spu_setReverbAttr");
extern s32 SpuClearReverbWorkArea_hType(s32) asm("SpuClearReverbWorkArea");
extern void _spu_FsetRXX_hType(s32, s32, s32) asm("_spu_FsetRXX");
extern s32 D_8006AE80_hType[] asm("D_8006AE80");
extern Rv_hType D_8006C96C_hType[] asm("D_8006C96C");
extern s32 D_8006ADAC_hType asm("D_8006ADAC");
extern Ra_hType D_8006ADB4_hType asm("D_8006ADB4");
extern volatile Spu_hType *D_8006AE10_hType asm("D_8006AE10");
s32 SpuSetReverbModeType(s32 mode) {
    Rv_hType a;
    s32 clr, on, t;

    clr = 0;
    if (mode & 0x100) {
        mode &= ~0x100;
        clr = 1;
    }
    if ((u32)mode >= 10 || _SpuIsInAllocateArea__hType(D_8006AE80_hType[mode])) {
        return -1;
    }
    D_8006ADB4_hType.mode = mode;
    D_8006ADAC_hType = D_8006AE80_hType[mode];
    {
        u8 *d = (u8 *)&a, *s = (u8 *)&D_8006C96C_hType[mode];
        s32 n = 0x44;
        for (n--; n != -1; n--) {
            *d++ = *s++;
        }
    }
    a.mask = 0;
    switch (mode) {
    case 7:
        D_8006ADB4_hType.feedback = 0x7F;
        D_8006ADB4_hType.delay = 0x7F;
        break;
    case 8:
        D_8006ADB4_hType.feedback = 0;
        D_8006ADB4_hType.delay = 0x7F;
        break;
    default:
        D_8006ADB4_hType.feedback = 0;
        D_8006ADB4_hType.delay = 0;
        break;
    }
    t = (D_8006AE10_hType->h1AA >> 7) & 1;
    on = t;
    if (t) {
        D_8006AE10_hType->h1AA &= 0xFF7F;
    }
    D_8006AE10_hType->h184 = 0;
    D_8006AE10_hType->h186 = 0;
    D_8006ADB4_hType.l = 0;
    D_8006ADB4_hType.r = 0;
    _spu_setReverbAttr_hType(&a);
    if (clr) {
        SpuClearReverbWorkArea_hType(mode);
    }
    _spu_FsetRXX_hType(0xD1, D_8006ADAC_hType, 0);
    if (on) {
        D_8006AE10_hType->h1AA |= 0x80;
    }
    return 0;
}
