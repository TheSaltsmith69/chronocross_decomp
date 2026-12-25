#include "common.h"

extern void *_spu_IRQCallback;
void _SpuCallback(void *);
void *SpuSetIRQCallback(void *f) {
    void *old = _spu_IRQCallback;
    if (f != old) {
        _spu_IRQCallback = f;
        _SpuCallback(f);
    }
    return old;
}
