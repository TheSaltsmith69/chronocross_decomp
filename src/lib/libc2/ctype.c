#include "common.h"

extern u8 _ctype_[];
char toupper(char c) {
    if (_ctype_[(u8)c] & 2) {
        c -= 0x20;
    }
    return c;
}

extern u8 _ctype_[];
char tolower(char c) {
    if (_ctype_[(u8)c] & 1) {
        c += 0x20;
    }
    return c;
}
