#include "common.h"

extern u8 D_80063CA1_htoul[] asm("D_80063CA1");
extern s32 func_80010D04_htoul(char) asm("func_80010D04");
extern s8 toupper_htoul(s8) asm("toupper");
u32 strtoul(char *s, char **end, u32 base) {
    u32 n = 0;
    u32 d;

    if (s == 0) {
        return 0;
    }
    while (D_80063CA1_htoul[(u8)*s++] & 8) {
    }
    s--;
    if (base < 2 || base > 36) {
        base = 0;
    }
    if (base == 0) {
        base = 10;
    }
    if (*s == '0') {
        switch (*++s) {
        case 'x':
        case 'X':
            s++;
            base = 16;
            break;
        case 'b':
        case 'B':
            s++;
            base = 2;
            break;
        }
    } else if (toupper_htoul(*s) == 'O') {
        s++;
        base = 8;
    }
    while (1) {
        d = func_80010D04_htoul(*s++);
        if (d >= base) {
            break;
        }
        n *= base;
        n += d;
    }
    s--;
    *end = s;
    return n;
}
