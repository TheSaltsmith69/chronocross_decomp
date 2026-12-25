#include "common.h"

/* twin of CdFlush */
void _padChkVsync(void);
void PadChkVsync(void) {
    _padChkVsync();
}

/* twin of CdFlush */
void _padStartCom(void);
void PadStartCom(void) {
    _padStartCom();
}

/* twin of CdFlush */
void _padStopCom(void);
void PadStopCom(void) {
    _padStopCom();
}

extern s32 _padInfoDir_b2 asm("_padInfoDir");
extern s32 gPadActsAllowed_b2 asm("gPadActsAllowed");
s32 PadChkMtap(s32 arg0)
{
  if (gPadActsAllowed_b2 != 0) {
        return (*((u8 *) (((u8 *) (((arg0 >> 4) * 0xF0) + _padInfoDir_b2)) + 0xE8))) == 8;
    }
return 0;
}

extern u8 *(*_padFuncInfoOfPort)();
u8 PadGetState(void)
{
  s32 temp_a0;
  u8 var_v0;
  u8 *temp_v0;
  temp_v0 = _padFuncInfoOfPort();
  if (((((*((u8 *) (temp_v0 + 0x37))) != 0) || ((*((u8 *) (temp_v0 + 0x38))) != 0)) || ((temp_v0 != (*((s32 *) (temp_v0 + 0x10)))) && ((*((u8 *) (temp_v0 + 0x39))) != 0))) || ((*(*((u8 **) (temp_v0 + 0x30)))) != 0))
  {
    temp_a0 = *((u8 *) (temp_v0 + 0x49));
    switch (temp_a0) {
      case 3:
        return 1;
      case 2:
        return 1;
      case 6:
        return 4;
    }
  }
  block_12:
  var_v0 = *((u8 *) (temp_v0 + 0x49));
  return var_v0;
}

extern u8 *(*_padFuncInfoOfPort)();
s32 PadInfoMode(s32 pad, s32 mode, s32 idx) {
    u8 *p = _padFuncInfoOfPort();

    switch (mode) {
    case 1:
        return *(u8 *)(p + 0xE8);
    case 2:
        return *(u16 *)(p + 0xE6);
    case 3:
        return *(u8 *)(p + 0xE4);
    case 4:
        if (idx < 0)
            return *(u8 *)(p + 0xE3);
        if (idx < (s32) *(u8 *)(p + 0xE3))
            return *(u16 *)(*(s32 *)p + idx * 2);
        return 0;
    case 100:
        return *(s32 *)(p + 0x4C);
    default:
        return 0;
    }
}

extern u8 *(*_padFuncInfoOfPort_hoAct)(s32) asm("_padFuncInfoOfPort");
u8 PadInfoAct(s32 port, s32 act, s32 term) {
    u8 *p = _padFuncInfoOfPort_hoAct(port);
    if (act < 0) {
        return p[0xE9];
    }
    if (act < p[0xE9]) {
        u8 *q = *(u8 **)(p + 4) + act * 5;
        switch (term) {
        case 1:
            return q[0];
        case 2:
            return q[1];
        case 3:
            return q[2];
        case 4:
            return q[3];
        case 5:
            return q[4];
        }
    }
    return 0;
}

/* the object's .rodata is padded to 16 bytes after the jump table */
__asm__(".section .rodata\n\t.word 0, 0, 0\n\t.text");

extern u8 *(*_padFuncInfoOfPort)();

u8 PadInfoComb(s32 arg0, s32 arg1, s32 arg2) {
    u8 *temp_v1;
    u8 *temp_v1_2;

    temp_v1_2 = _padFuncInfoOfPort();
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

extern void *(*_padFuncInfoOfPort_hlign)(s32) asm("_padFuncInfoOfPort");
extern s32 _padSetActAlign_hlign(void *, u8 *) asm("_padSetActAlign");
s32 PadSetActAlign(s32 port, u8 *data) {
    return _padSetActAlign_hlign(_padFuncInfoOfPort_hlign(port), data);
}

extern void *(*_padFuncInfoOfPort_hMode)(s32) asm("_padFuncInfoOfPort");
extern s32 _padSetMainMode_hMode(void *, u8, u8) asm("_padSetMainMode");
s32 PadSetMainMode(s32 port, s32 offs, s32 lock) {
    return _padSetMainMode_hMode(_padFuncInfoOfPort_hMode(port), offs, lock);
}

s32 _padSetAct(u8 *, s32, s32);

void PadSetAct(s32 arg0, s32 arg1, s32 arg2) {
    _padSetAct(_padFuncInfoOfPort(), arg1, arg2);
}

/* the original object ends with three words of padding after PadSetAct */
__asm__(".word 0, 0, 0");
