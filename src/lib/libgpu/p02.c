#include "common.h"

extern s32 (*GPU_printf_g)(char *, ...) asm("GPU_printf");
extern char gTPageFormat[];
void DumpTPage(u16 tp) {
    GPU_printf_g(gTPageFormat, (tp >> 7) & 3, (tp >> 5) & 3, (tp << 6) & 0x7C0,
                 ((tp << 4) & 0x100) | ((tp >> 2) & 0x200));
}
