#include "common.h"

extern s32 _spu_transferCallback;
void SpuSetTransferCallback(s32 v) {
    if (v != _spu_transferCallback) {
        _spu_transferCallback = v;
    }
}
