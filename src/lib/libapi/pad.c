#include "common.h"

extern s32 gInitPadFlag_b0 asm("gInitPadFlag");

void SetInitPadFlag(s32 arg0) {
    gInitPadFlag_b0 = arg0;
}

extern s32 gInitPadFlag_b1 asm("gInitPadFlag");

s32 ReadInitPadFlag(void) {
    return gInitPadFlag_b1;
}

s32 ChangeClearPAD_b2(s32) asm("ChangeClearPAD");
s32 PAD_init2_b2(s32, s32, s32, s32) asm("PAD_init2");
s32 _remove_ChgclrPAD_b2() asm("_remove_ChgclrPAD");
s32 EnterCriticalSection_b2() asm("EnterCriticalSection");
s32 ExitCriticalSection_b2() asm("ExitCriticalSection");
s32 padHandlerInstall_b2() asm("padHandlerInstall");
s32 _patch_pad_b2() asm("_patch_pad");
extern s32 gInitPadFlag_b2 asm("gInitPadFlag");

void PAD_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    _remove_ChgclrPAD_b2();
    EnterCriticalSection_b2();
    _patch_pad_b2();
    ExitCriticalSection_b2();
    ChangeClearPAD_b2(0);
    padHandlerInstall_b2();
    PAD_init2_b2(arg0, arg1, arg2, arg3);
    gInitPadFlag_b2 = 1;
}

s32 ChangeClearPAD_b3(s32) asm("ChangeClearPAD");
s32 InitPAD2_b3(s32, s32, s32, s32) asm("InitPAD2");
s32 _remove_ChgclrPAD_b3() asm("_remove_ChgclrPAD");
s32 EnterCriticalSection_b3() asm("EnterCriticalSection");
s32 ExitCriticalSection_b3() asm("ExitCriticalSection");
s32 padHandlerInstall_b3() asm("padHandlerInstall");
s32 _patch_pad_b3() asm("_patch_pad");
extern s32 gInitPadFlag_b3 asm("gInitPadFlag");

void InitPAD(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    _remove_ChgclrPAD_b3();
    EnterCriticalSection_b3();
    _patch_pad_b3();
    ExitCriticalSection_b3();
    ChangeClearPAD_b3(0);
    padHandlerInstall_b3();
    InitPAD2_b3(arg0, arg1, arg2, arg3);
    gInitPadFlag_b3 = 1;
}

s32 ChangeClearPAD_b4(s32) asm("ChangeClearPAD");
s32 EnablePAD_b4() asm("EnablePAD");
s32 StartPAD2_b4() asm("StartPAD2");

s32 StartPAD(void) {
    StartPAD2_b4();
    ChangeClearPAD_b4(0);
    EnablePAD_b4();
    return 1;
}

s32 DisablePAD_b5() asm("DisablePAD");
s32 padHandlerRemove_b5() asm("padHandlerRemove");
s32 StopPAD2_b5() asm("StopPAD2");
extern s32 gInitPadFlag_b5 asm("gInitPadFlag");

void StopPAD(void) {
    DisablePAD_b5();
    StopPAD2_b5();
    padHandlerRemove_b5();
    gInitPadFlag_b5 = 0;
}

s32 SysDeqIntRP_h2E88(s32, u8 *) asm("SysDeqIntRP");
s32 SysEnqIntRP_h2E88(s32, u8 *) asm("SysEnqIntRP");
s32 EnterCriticalSection_h2E88() asm("EnterCriticalSection");
s32 ExitCriticalSection_h2E88() asm("ExitCriticalSection");
extern s32 gPadIntrNext_h2E88 asm("gPadIntrNext");
extern s32 gPadIntrRun_h2E88 asm("gPadIntrRun");
extern s32 gPadIntrEnd_h2E88 asm("gPadIntrEnd");
void padHandlerRun_h2E88() asm("padHandlerRun");
void padHandlerCheck_h2E88() asm("padHandlerCheck");
s32 padHandlerInstall(void) {
    u8 *p;
    u8 *next;
    u8 *q;
    p = (u8 *)&gPadIntrRun_h2E88;
    EnterCriticalSection_h2E88();
    q = p - 4;
    next = (u8 *)&gPadIntrRun_h2E88 + 4;
    *(s32 **)(u8 *)&gPadIntrRun_h2E88 = (s32 *)padHandlerRun_h2E88;
    p = next;
    *(s32 **)p = (s32 *)padHandlerCheck_h2E88;
    gPadIntrNext_h2E88 = 0;
    gPadIntrEnd_h2E88 = 0;
    SysDeqIntRP_h2E88(1, q);
    SysEnqIntRP_h2E88(1, q);
    ExitCriticalSection_h2E88();
    return 1;
}

s32 SysDeqIntRP_b6(s32, s32 *) asm("SysDeqIntRP");
s32 EnterCriticalSection_b6() asm("EnterCriticalSection");
s32 ExitCriticalSection_b6() asm("ExitCriticalSection");
extern s32 gPadIntrNext_b6 asm("gPadIntrNext");

s32 padHandlerRemove(void) {
    EnterCriticalSection_b6();
    SysDeqIntRP_b6(1, &gPadIntrNext_b6);
    ExitCriticalSection_b6();
    return 1;
}

typedef struct { u16 h[8]; } Sio_h2F38;
extern volatile Sio_h2F38 *gJoyRegs_h2F38 asm("gJoyRegs");
static __inline__ void dl_h2F38(volatile s32 n) {
    while (--n != -1) {
    }
}
s32 padHandlerRun(void) {
    gJoyRegs_h2F38->h[5] = 0;
    dl_h2F38(10);
    return 0;
}

extern volatile s32 *gJoyIntrRegs_h2FA0 asm("gJoyIntrRegs");
s32 padHandlerCheck(void) {
    volatile s32 *p = gJoyIntrRegs_h2FA0;
    if (!(p[1] & 1) || !(p[0] & 1)) {
        return 0;
    }
    return 1;
}
