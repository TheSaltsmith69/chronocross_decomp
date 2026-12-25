#include "common.h"

extern s32 _spu_rev_attr_depth_b2 asm("_spu_rev_attr_depth");
extern u8 *_spu_RXX_b2 asm("_spu_RXX");
void SpuSetReverbModeDepth(s16 arg0, s16 arg1)
{
  *((s16 *) (_spu_RXX_b2 + 0x184)) = arg0;
  *((s16 *) (_spu_RXX_b2 + 0x186)) = arg1;
  *((s16 *) ((u8 *) (&_spu_rev_attr_depth_b2))) = arg0;
 do { } while (0);
  *((s16 *) (((u8 *) (&_spu_rev_attr_depth_b2)) + 2)) = arg1;
}
