#include "spu.h"

void SpuSetReverbModeDepth(s16 left, s16 right) {
    _spu_RXX->reverbVolL = left;
    _spu_RXX->reverbVolR = right;
    _spu_rev_attr.depthL = left;
    _spu_rev_attr.depthR = right;
}
