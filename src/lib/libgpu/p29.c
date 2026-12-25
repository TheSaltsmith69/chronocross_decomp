#include "gpu.h"

void SetLineF3(LINE_F3 *p) {
    p->tag.len = 5;
    p->code = 0x48;
    p->pad = 0x55555555;
}
