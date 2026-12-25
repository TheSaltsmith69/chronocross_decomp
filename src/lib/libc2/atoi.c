#include "common.h"

extern u8 _ctype__hatoi[] asm("_ctype_");
extern s32 todigit_hatoi(char) asm("todigit");
s32 atoi(char *s) {
    s32 sign = 1;
    u32 base = 10;
    s32 n = 0;
    s32 d;

    if (s == 0) {
        return 0;
    }
    while (_ctype__hatoi[(u8)*s++] & 8) {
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
        d = todigit_hatoi(*s++);
        if ((u32)d >= base) {
            break;
        }
        n *= base;
        n += d;
    }
    return n * sign;
}

s32 atoi(char *);
s32 atol(char *s) {
    return atoi(s);
}
