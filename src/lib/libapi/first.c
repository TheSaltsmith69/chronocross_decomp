#include "common.h"

/* An entry of the kernel's device table. */
typedef struct {
    char *name;
    s32 pad4[12];
    s32 (*firstfile)();
    s32 pad38[6];
} DeviceControl;

#define DEVICE_TABLE (*(DeviceControl **)0x150)
#define DEVICE_TABLE_SIZE (*(u32 *)0x154)

extern s32 (*gFirstFileFunc)();
extern char gFirstFileName[];
extern s32 strcmp(char *, char *);

s32 firstfile2();
s32 firstfileHook();

static __inline__ s32 get_hfile(void) {
    DeviceControl *p, *e; u32 n;

    p = DEVICE_TABLE;
    n = DEVICE_TABLE_SIZE / sizeof(DeviceControl);
    e = p;
    for (; p < e + n; p++) {
        if (p->name && strcmp(p->name, gFirstFileName) == 0) {
            gFirstFileFunc = p->firstfile;
            return 1;
        }
    }
    return 0;
}

static __inline__ void set_hfile(s32 (*f)()) {
    DeviceControl *p, *e; u32 n;

    p = DEVICE_TABLE;
    n = DEVICE_TABLE_SIZE / sizeof(DeviceControl);
    e = p;
    for (; p < e + n; p++) {
        if (p->name && strcmp(p->name, gFirstFileName) == 0) {
            p->firstfile = f;
            break;
        }
    }
}

s32 firstfile(char *name, void *d) {
    char *p = name;
    char *q = gFirstFileName;

    while (*p > ':') {
        *q++ = *p++;
    }
    *q = 0;
    if (!get_hfile()) {
        return 0;
    }
    set_hfile(firstfileHook);
    return firstfile2(name, d);
}

s32 firstfileHook(s32 *a, s32 b, s32 c) {
    DeviceControl *p, *p0;
    u32 n;
    s32 (*cb)();
    if (*a == 0) {
        *a = 1;
    }
    p = DEVICE_TABLE;
    n = DEVICE_TABLE_SIZE / sizeof(DeviceControl);
    p0 = p;
    cb = gFirstFileFunc;
    for (; p < p0 + n; p++) {
        if (p->name && strcmp(p->name, gFirstFileName) == 0) {
            p->firstfile = cb;
            break;
        }
    }
    return gFirstFileFunc(a, b, c);
}
