#include "common.h"

extern s32 D_8006ADB8_b2 asm("D_8006ADB8");
extern u8 *D_8006AE10_b2 asm("D_8006AE10");
void SpuSetReverbModeDepth(s16 arg0, s16 arg1)
{
  *((s16 *) (D_8006AE10_b2 + 0x184)) = arg0;
  *((s16 *) (D_8006AE10_b2 + 0x186)) = arg1;
  *((s16 *) ((u8 *) (&D_8006ADB8_b2))) = arg0;
 do { } while (0);
  *((s16 *) (((u8 *) (&D_8006ADB8_b2)) + 2)) = arg1;
}
