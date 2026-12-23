#include "common.h"

s32 SetDQA(s32);
s32 SetDQB(s32);
/* Depth cueing coefficients for fog from distance a to b, projection h. */
void SetFogNearFar(s32 a, s32 b, s32 h) {
    s32 dqa, dqb;

    if (b - a < 100) {
        return;
    }
    dqa = ((-a * b) / (b - a) << 8) / h;
    dqb = (b << 12) / (b - a) << 12;
    if (dqa < -0x8000) {
        dqa = -0x8000;
    }
    if (dqa > 0x7FFF) {
        dqa = 0x7FFF;
    }
    SetDQA(dqa);
    SetDQB(dqb);
}
__asm__(".word 0, 0, 0");

INCLUDE_ASM("asm/nonmatchings/lib/libgte/fog_02", func_80025694);
