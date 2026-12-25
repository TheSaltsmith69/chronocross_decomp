#include "common.h"

void ChangeClearPAD_i(s32) asm("ChangeClearPAD");
s32 VSync_i(s32) asm("VSync");
s32 EnterCriticalSection_i(void) asm("EnterCriticalSection");
s32 ExitCriticalSection_i(void) asm("ExitCriticalSection");
s32 ReadInitPadFlag_i(void) asm("ReadInitPadFlag");
void InitCARD2_i(s32) asm("InitCARD2");
void _copy_memcard_patch_i(void) asm("_copy_memcard_patch");
void _patch_card_i(void) asm("_patch_card");
void _patch_card2_i(void) asm("_patch_card2");
void _patch_card_info_i(void) asm("_patch_card_info");
void InitCARD(s32 val) {
    s32 s;
    ChangeClearPAD_i(0);
    VSync_i(0);
    s = EnterCriticalSection_i();
    if (ReadInitPadFlag_i() == 0) {
        val = 0;
    }
    InitCARD2_i(val);
    _copy_memcard_patch_i();
    _patch_card_i();
    _patch_card2_i();
    _patch_card_info_i();
    if (s == 1) {
        ExitCriticalSection_i();
    }
}

s32 EnterCriticalSection_q(void) asm("EnterCriticalSection");
s32 ExitCriticalSection_q(void) asm("ExitCriticalSection");
s32 StartCARD2_q(void) asm("StartCARD2");
s32 ChangeClearPAD_q(s32) asm("ChangeClearPAD");
s32 StartCARD(void) {
    s32 s = EnterCriticalSection_q();
    StartCARD2_q();
    ChangeClearPAD_q(0);
    if (s == 1) {
        ExitCriticalSection_q();
    }
    return 0;
}

void StopCARD2(void);
void _ExitCard(void);
s32 StopCARD(void) {
    StopCARD2();
    _ExitCard();
    return 0;
}
