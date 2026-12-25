#include "gpu.h"

void DumpClut(u16 clut) {
    GPU_printf(gClutFormat, (clut & 0x3F) << 4, clut >> 6);
}
