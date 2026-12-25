#include "gpu.h"

void DumpTPage(u16 tp) {
    GPU_printf(gTPageFormat, (tp >> 7) & 3, (tp >> 5) & 3, (tp << 6) & 0x7C0,
                 ((tp << 4) & 0x100) | ((tp >> 2) & 0x200));
}
