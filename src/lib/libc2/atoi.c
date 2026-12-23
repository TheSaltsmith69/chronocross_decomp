#include "common.h"

extern u8 D_80063CA1_hatoi[] asm("D_80063CA1");
extern s32 func_80010D04_hatoi(char) asm("func_80010D04");
s32 atoi(char *s) {
    s32 sign = 1;
    u32 base = 10;
    s32 n = 0;
    s32 d;

    if (s == 0) {
        return 0;
    }
    while (D_80063CA1_hatoi[(u8)*s++] & 8) {
    }
    s--;
    while (*s == '-') {
        s++;
        sign = -sign;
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
        default:
            base = 8;
            break;
        }
    }
    while (1) {
        d = func_80010D04_hatoi(*s++);
        if ((u32)d >= base) {
            break;
        }
        n *= base;
        n += d;
    }
    return n * sign;
}

/* atol */
s32 atoi(char *);
s32 func_80010220(char *s) {
    return atoi(s);
}
