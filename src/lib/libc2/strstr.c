#include "common.h"

s8 *strstr(s8 *a0, s8 *a1)
{
    s32 a3 = 0;
    s8 *a2 = a1;
    s8 *t0 = a0;

    for (; *a0; a0++) {
        if (*a0 == *a2) {
            a2++;
            if (*a2 == 0)
                return t0;
            if (a3 == 0) {
                t0 = a0;
                a3 = 1;
            }
        } else {
            a2 = a1;
            a3 = 0;
        }
    }
    return 0;
}
