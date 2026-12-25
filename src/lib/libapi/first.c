#include "common.h"

typedef struct { char *name; s32 p4[12]; s32 (*w34)(); s32 p38[6]; } Dv_hfile;
extern s32 (*D_8007E920_hfile)() asm("D_8007E920");
extern char D_8007E928_hfile[] asm("D_8007E928");
extern s32 strcmp_hfile(char *, char *) asm("strcmp");
extern s32 firstfile2_hfile() asm("firstfile2");
extern s32 firstfileHook_hfile() asm("firstfileHook");
static __inline__ s32 get_hfile(void) {
    Dv_hfile *p, *e; u32 n;

    p = *(Dv_hfile **)0x150;
    n = *(u32 *)0x154 / 80;
    e = p;
    for (; p < e + n; p++) {
        if (p->name && strcmp_hfile(p->name, D_8007E928_hfile) == 0) {
            D_8007E920_hfile = p->w34;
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
        if (p->name && strcmp_hfile(p->name, D_8007E928_hfile) == 0) {
            p->w34 = f;
            break;
        }
    }
}
s32 firstfile(char *name, void *d) {
    char *p = name;
    char *q = D_8007E928_hfile;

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
extern s32 (*D_8007E920_h2BD0)() asm("D_8007E920");
extern char D_8007E928_h2BD0[] asm("D_8007E928");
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
    cb = D_8007E920_h2BD0;
    for (; p < p0 + n; p++) {
        if (p->name && strcmp_h2BD0(p->name, D_8007E928_h2BD0) == 0) {
            p->w34 = cb;
            break;
        }
    }
    return D_8007E920_h2BD0(a, b, c);
}
