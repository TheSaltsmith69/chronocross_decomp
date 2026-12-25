#include "common.h"

extern void *D_8006AE4C;
void _SpuCallback(void *);
void *SpuSetIRQCallback(void *f) {
    void *old = D_8006AE4C;
    if (f != old) {
        D_8006AE4C = f;
        _SpuCallback(f);
    }
    return old;
}
