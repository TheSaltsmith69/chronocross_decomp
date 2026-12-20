#include "common.h"

s32 GetTPage_b1(s32, s32, s32, s32) asm("GetTPage");
s32 LoadImage_b1(s16 *, s32) asm("LoadImage");
s32 LoadTPage(unsigned int arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
  struct 
  {
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
  } __repair_frame;
  s32 var_v0;
  __repair_frame.f10 = (s16) arg3;
  __repair_frame.f12 = (s16) arg4;
  __repair_frame.f16 = (s16) arg6;
  switch (arg1)
  {
    case 0:
      var_v0 = arg5;
      if (arg5 < 0)
    {
      var_v0 = arg5 + 3;
    }
      __repair_frame.f14 = (s16) (var_v0 >> 2);
      break;

    case 1:
      __repair_frame.f14 = (s16) (arg5 / 2);
      break;

    case 2:
      __repair_frame.f14 = (s16) arg5;
      break;

  }

  LoadImage_b1(&__repair_frame, arg0);
  return GetTPage_b1(arg1, arg2, arg3, arg4) & 0xFFFF;
}
