#include "common.h"

typedef struct { char *name; s32 p4[12]; s32 (*w34)(); s32 p38[6]; } Dv_hfile;
extern s32 (*gFirstFileFunc_hfile)() asm("gFirstFileFunc");
extern char gFirstFileName_hfile[] asm("gFirstFileName");
extern s32 strcmp_hfile(char *, char *) asm("strcmp");
extern s32 firstfile2_hfile() asm("firstfile2");
extern s32 firstfileHook_hfile() asm("firstfileHook");
static __inline__ s32 get_hfile(void) {
    Dv_hfile *p, *e; u32 n;

    p = *(Dv_hfile **)0x150;
    n = *(u32 *)0x154 / 80;
    e = p;
    for (; p < e + n; p++) {
        if (p->name && strcmp_hfile(p->name, gFirstFileName_hfile) == 0) {
            gFirstFileFunc_hfile = p->w34;
            return 1;
        }
    }
    return 0;
}
static __inline__ void set_hfile(s32 (*f)()) {
    Dv_hfile *p, *e; u32 n;

    p = *(Dv_hfile **)0x150;
    n = *(u32 *)0x154 / 80;
    e = p;
    for (; p < e + n; p++) {
        if (p->name && strcmp_hfile(p->name, gFirstFileName_hfile) == 0) {
            p->w34 = f;
            break;
        }
    }
}
s32 firstfile(char *name, void *d) {
    char *p = name;
    char *q = gFirstFileName_hfile;

    while (*p > ':') {
        *q++ = *p++;
    }
    *q = 0;
    if (!get_hfile()) {
        return 0;
    }
    set_hfile(firstfileHook_hfile);
    return firstfile2_hfile(name, d);
}

typedef struct { char *name; s32 p4[12]; s32 (*w34)(); s32 p38[6]; } Dv_h2BD0;
extern s32 (*gFirstFileFunc_h2BD0)() asm("gFirstFileFunc");
extern char gFirstFileName_h2BD0[] asm("gFirstFileName");
extern s32 strcmp_h2BD0(char *, char *) asm("strcmp");
s32 firstfileHook(s32 *a, s32 b, s32 c) {
    Dv_h2BD0 *p, *p0;
    u32 n;
    s32 (*cb)();
    if (*a == 0) {
        *a = 1;
    }
    p = *(Dv_h2BD0 **)0x150;
    n = *(u32 *)0x154 / 80;
    p0 = p;
    cb = gFirstFileFunc_h2BD0;
    for (; p < p0 + n; p++) {
        if (p->name && strcmp_h2BD0(p->name, gFirstFileName_h2BD0) == 0) {
            p->w34 = cb;
            break;
        }
    }
    return gFirstFileFunc_h2BD0(a, b, c);
}
