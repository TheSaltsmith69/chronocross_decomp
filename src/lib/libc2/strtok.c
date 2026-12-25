#include "common.h"

extern char *gStrtokNext_hrtok asm("gStrtokNext");
char *strtok(char *s, char *delim) {
    char *p, *tok;
    char c;
    s32 hit;

    if (s == 0) {
        s = gStrtokNext_hrtok;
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
        gStrtokNext_hrtok = 0;
        return 0;
    }
    tok = s - 1;
    while ((c = *s++) != 0) {
        for (p = delim; *p != 0; p++) {
            if (*p == c) {
                s[-1] = 0;
                gStrtokNext_hrtok = s;
                return tok;
            }
        }
    }
    gStrtokNext_hrtok = 0;
    return tok;
}
