#include "common.h"

extern char gItoaText[];
extern char gItoaFormat[];
s32 sprintfStub(char *, char *, ...);
char *itoa(s32 n) {
    sprintfStub(gItoaText, gItoaFormat, n);
    return gItoaText;
}
