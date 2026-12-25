#include "gpu.h"

void SetSprt8(SPRT_8 *p) {
    p->tag.len = 3;
    p->code = 0x74;
}
