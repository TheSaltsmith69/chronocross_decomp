#include "common.h"

extern s32 _SN_read_hread(s32, s32, s32, u8 *) asm("_SN_read");
s32 PCread(s32 fd, u8 *buf, u32 n) {
    s32 total = 0;
    while (n != 0) {
        s32 c = n <= 0x8000 ? n : 0x8000;
        s32 r = _SN_read_hread(0, fd, c, buf);
        total += r;
        if (r == -1) {
            return -1;
        }
        buf += r;
        n -= r;
        if (r < c) {
            return total;
        }
    }
    return total;
}
