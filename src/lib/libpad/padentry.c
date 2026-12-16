#include "common.h"

/* twin of CdFlush */
void _padChkVsync(void);
void PadChkVsync(void) {
    _padChkVsync();
}

/* twin of CdFlush */
void func_800165A4(void);
void PadStartCom(void) {
    func_800165A4();
}

/* twin of CdFlush */
void func_80016670(void);
void PadStopCom(void) {
    func_80016670();
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadChkMtap);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadGetState);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadInfoMode);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadInfoAct);

extern u8 *(*D_80063F7C)();

u8 PadInfoComb(s32 arg0, s32 arg1, s32 arg2) {
    u8 *temp_v1;
    u8 *temp_v1_2;

    temp_v1_2 = D_80063F7C();
    if (arg1 < 0) {
        return *(u8 *)(temp_v1_2 + 0xEA);
    }
    if (arg1 < (s32) *(u8 *)(temp_v1_2 + 0xEA)) {
        temp_v1 = *(s32 *)(temp_v1_2 + 8) + (arg1 * 8);
        if (arg2 < 0) {
            return *(u8 *)temp_v1;
        }
        if (arg2 < (s32) *(u8 *)temp_v1) {
            return *(s32 *)(*(s32 *)(temp_v1 + 4) + arg2); /* m2c-fix */
        }
        /* Duplicate return node #8. Try simplifying control flow for better match */
        return 0U;
    }
    return 0U;
}

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadSetActAlign);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadSetMainMode);

s32 _padSetAct(u8 *, s32, s32);

void PadSetAct(s32 arg0, s32 arg1, s32 arg2) {
    _padSetAct(D_80063F7C(), arg1, arg2);
}

/* the original object ends with three words of padding after PadSetAct */
__asm__(".word 0, 0, 0");
