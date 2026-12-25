#include "gpu.h"

void SetSprt16(SPRT_16 *p) {
    p->tag.len = 3;
    p->code = 0x7C;
}
