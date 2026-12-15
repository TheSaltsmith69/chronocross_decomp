#include "common.h"

s32 SetDQA_b10(s32) asm("SetDQA");
s32 SetDQB_b10(s32) asm("SetDQB");

void SetFogNear(s32 arg0, s32 arg1) {
    SetDQA_b10((s32) -(arg0 * 0x140) / arg1);
    SetDQB_b10(0x01400000);
}
