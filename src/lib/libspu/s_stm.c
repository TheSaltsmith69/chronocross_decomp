#include "common.h"

extern s32 _spu_trans_mode;
extern s32 _spu_transMode;
void SpuSetTransferMode(s32 mode) {
    s32 v;
    switch (mode) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    default:
        v = 0;
        break;
    }
    _spu_trans_mode = mode;
    _spu_transMode = v;
}
