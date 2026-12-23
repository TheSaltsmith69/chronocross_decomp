#include "common.h"

extern char *D_80063D50_hrtok asm("D_80063D50");
char *strtok(char *s, char *delim) {
    char *p, *tok;
    char c;
    s32 hit;

    if (s == 0) {
        s = D_80063D50_hrtok;
        if (s == 0) {
            return 0;
        }
    }
    while ((c = *s++) != 0) {
        hit = 0;
        for (p = delim; *p != 0; p++) {
            if (*p == c) {
                hit = 1;
                break;
            }
        }
        if (!hit) {
            break;
        }
    }
    if (c == 0) {
        D_80063D50_hrtok = 0;
        return 0;
    }
    tok = s - 1;
    while ((c = *s++) != 0) {
        for (p = delim; *p != 0; p++) {
            if (*p == c) {
                s[-1] = 0;
                D_80063D50_hrtok = s;
                return tok;
            }
        }
    }
    D_80063D50_hrtok = 0;
    return tok;
}
