#include "common.h"

extern char D_8006CE30[];
extern char D_80056530[];
s32 sprintfStub(char *, char *, ...);
char *itoa(s32 n) {
    sprintfStub(D_8006CE30, D_80056530, n);
    return D_8006CE30;
}
