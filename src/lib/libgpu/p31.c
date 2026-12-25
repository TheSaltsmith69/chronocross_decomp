#include "gpu.h"

void SetLineF4(LINE_F4 *p) {
    p->tag.len = 6;
    p->code = 0x4C;
    p->pad = 0x55555555;
}
