#include "common.h"

extern u8 _ctype_[];
char tolower(char c);
s32 todigit(char c) {
    u8 t = _ctype_[(u8)c];
    if (t & 4) {
        return c - '0';
    }
    if (!(t & 3)) {
        return 9999999;
    }
    return tolower(c) - 'a' + 10;
}
