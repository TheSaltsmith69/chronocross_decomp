#include "spu.h"

void SpuSetTransferCallback(void (*f)()) {
    if (f != _spu_transferCallback) {
        _spu_transferCallback = f;
    }
}
