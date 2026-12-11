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

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadInfoComb);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadSetActAlign);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadSetMainMode);

INCLUDE_ASM("asm/nonmatchings/lib/libpad/padentry", PadSetAct);
