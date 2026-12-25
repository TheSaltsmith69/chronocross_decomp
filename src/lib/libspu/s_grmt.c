#include "common.h"

extern s32 _spu_rev_attr_mode;
void SpuGetReverbModeType(s32 *p) {
    *p = _spu_rev_attr_mode;
}
