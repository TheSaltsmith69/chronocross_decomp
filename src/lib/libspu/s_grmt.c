#include "spu.h"

void SpuGetReverbModeType(s32 *p) {
    *p = _spu_rev_attr.mode;
}
