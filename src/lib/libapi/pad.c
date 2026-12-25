#include "common.h"

/* The serial port of the controllers, 0x1F801040 */
typedef struct { u16 data, pad2, status, pad6, mode, control, padC, baud; } JoyRegs;
/* 0x1F801070 */
typedef struct { s32 status, mask; } IntrRegs;

extern s32 gInitPadFlag;
extern s32 gPadIntrNext;
extern s32 gPadIntrRun;
extern s32 gPadIntrEnd;
extern volatile JoyRegs *gJoyRegs;
extern volatile IntrRegs *gJoyIntrRegs;

s32 ChangeClearPAD(s32);
s32 PAD_init2(s32, s32, s32, s32);
s32 _remove_ChgclrPAD();
s32 EnterCriticalSection();
s32 ExitCriticalSection();
s32 padHandlerInstall();
s32 _patch_pad();
s32 InitPAD2(s32, s32, s32, s32);
s32 EnablePAD();
s32 StartPAD2();
s32 DisablePAD();
s32 padHandlerRemove();
s32 StopPAD2();
s32 SysDeqIntRP(s32, void *);
s32 SysEnqIntRP(s32, void *);
s32 padHandlerRun(void);
s32 padHandlerCheck(void);

void SetInitPadFlag(s32 arg0) {
    gInitPadFlag = arg0;
}

s32 ReadInitPadFlag(void) {
    return gInitPadFlag;
}

void PAD_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    padHandlerInstall();
    PAD_init2(arg0, arg1, arg2, arg3);
    gInitPadFlag = 1;
}

void InitPAD(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    padHandlerInstall();
    InitPAD2(arg0, arg1, arg2, arg3);
    gInitPadFlag = 1;
}

s32 StartPAD(void) {
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();
    return 1;
}

void StopPAD(void) {
    DisablePAD();
    StopPAD2();
    padHandlerRemove();
    gInitPadFlag = 0;
}

s32 padHandlerInstall(void) {
    u8 *p;
    u8 *next;
    u8 *q;
    p = (u8 *)&gPadIntrRun;
    EnterCriticalSection();
    q = p - 4;
    next = (u8 *)&gPadIntrRun + 4;
    *(s32 **)(u8 *)&gPadIntrRun = (s32 *)padHandlerRun;
    p = next;
    *(s32 **)p = (s32 *)padHandlerCheck;
    gPadIntrNext = 0;
    gPadIntrEnd = 0;
    SysDeqIntRP(1, q);
    SysEnqIntRP(1, q);
    ExitCriticalSection();
    return 1;
}

s32 padHandlerRemove(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &gPadIntrNext);
    ExitCriticalSection();
    return 1;
}

static __inline__ void delay(volatile s32 n) {
    while (--n != -1) {
    }
}

s32 padHandlerRun(void) {
    gJoyRegs->control = 0;
    delay(10);
    return 0;
}

s32 padHandlerCheck(void) {
    volatile IntrRegs *p = gJoyIntrRegs;
    if (!(p->mask & 1) || !(p->status & 1)) {
        return 0;
    }
    return 1;
}
