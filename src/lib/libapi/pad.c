#include "common.h"

extern s32 D_800641E8_b0 asm("D_800641E8");

void SetInitPadFlag(s32 arg0) {
    D_800641E8_b0 = arg0;
}

extern s32 D_800641E8_b1 asm("D_800641E8");

s32 ReadInitPadFlag(void) {
    return D_800641E8_b1;
}

s32 ChangeClearPAD_b2(s32) asm("ChangeClearPAD");
s32 PAD_init2_b2(s32, s32, s32, s32) asm("PAD_init2");
s32 _remove_ChgclrPAD_b2() asm("_remove_ChgclrPAD");
s32 func_80022964_b2() asm("func_80022964");
s32 func_80022974_b2() asm("func_80022974");
s32 func_80022E88_b2() asm("func_80022E88");
s32 func_8002304C_b2() asm("func_8002304C");
extern s32 D_800641E8_b2 asm("D_800641E8");

void PAD_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    _remove_ChgclrPAD_b2();
    func_80022964_b2();
    func_8002304C_b2();
    func_80022974_b2();
    ChangeClearPAD_b2(0);
    func_80022E88_b2();
    PAD_init2_b2(arg0, arg1, arg2, arg3);
    D_800641E8_b2 = 1;
}

s32 ChangeClearPAD_b3(s32) asm("ChangeClearPAD");
s32 InitPAD2_b3(s32, s32, s32, s32) asm("InitPAD2");
s32 _remove_ChgclrPAD_b3() asm("_remove_ChgclrPAD");
s32 func_80022964_b3() asm("func_80022964");
s32 func_80022974_b3() asm("func_80022974");
s32 func_80022E88_b3() asm("func_80022E88");
s32 func_8002304C_b3() asm("func_8002304C");
extern s32 D_800641E8_b3 asm("D_800641E8");

void InitPAD(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    _remove_ChgclrPAD_b3();
    func_80022964_b3();
    func_8002304C_b3();
    func_80022974_b3();
    ChangeClearPAD_b3(0);
    func_80022E88_b3();
    InitPAD2_b3(arg0, arg1, arg2, arg3);
    D_800641E8_b3 = 1;
}

s32 ChangeClearPAD_b4(s32) asm("ChangeClearPAD");
s32 EnablePAD_b4() asm("EnablePAD");
s32 func_80022FF4_b4() asm("func_80022FF4");

s32 func_80022E20(void) {
    func_80022FF4_b4();
    ChangeClearPAD_b4(0);
    EnablePAD_b4();
    return 1;
}

s32 DisablePAD_b5() asm("DisablePAD");
s32 func_80022F00_b5() asm("func_80022F00");
s32 func_80023004_b5() asm("func_80023004");
extern s32 D_800641E8_b5 asm("D_800641E8");

void func_80022E50(void) {
    DisablePAD_b5();
    func_80023004_b5();
    func_80022F00_b5();
    D_800641E8_b5 = 0;
}

INCLUDE_ASM("asm/nonmatchings/lib/libapi/pad", func_80022E88);

s32 SysDeqIntRP_b6(s32, s32 *) asm("SysDeqIntRP");
s32 func_80022964_b6() asm("func_80022964");
s32 func_80022974_b6() asm("func_80022974");
extern s32 D_8007E950_b6 asm("D_8007E950");

s32 func_80022F00(void) {
    func_80022964_b6();
    SysDeqIntRP_b6(1, &D_8007E950_b6);
    func_80022974_b6();
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/lib/libapi/pad", func_80022F38);

INCLUDE_ASM("asm/nonmatchings/lib/libapi/pad", func_80022FA0);
