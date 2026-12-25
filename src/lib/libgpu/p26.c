#include "gpu.h"

void SetTile(TILE *p) {
    p->tag.len = 3;
    p->code = 0x60;
}
