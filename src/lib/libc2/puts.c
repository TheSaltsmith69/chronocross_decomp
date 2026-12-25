#include "common.h"

extern char D_80056540[];
void putcharBuffered_p(char) asm("putcharBuffered");
void putcharFlush(void);
void puts(u8 *s) {
    char c;
    if (s == 0) {
        s = (u8 *)D_80056540;
    }
    while ((c = *s++) != 0) {
        putcharBuffered_p(c);
    }
    putcharFlush();
}
