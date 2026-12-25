#include "common.h"

extern s32 (*GPU_printf)(char *, ...);
extern char gClutFormat[];
void DumpClut(u16 clut) {
    GPU_printf(gClutFormat, (clut & 0x3F) << 4, clut >> 6);
}
