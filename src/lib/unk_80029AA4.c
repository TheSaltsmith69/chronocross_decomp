#include "common.h"

extern u32 D_8006AEB0_t[] asm("D_8006AEB0");

void func_80029AA4(s32 val, u8 *buf, s32 n, u8 flag, s32 base) {
    u32 *tbl;
    u32 *q;
    u8 *p;
    s32 len;
    u8 d;

    len = 0;
    p = buf + 1;
    if (val < 0) {
        len = 1;
        buf[1] = 0x2D;
        p = buf + 2;
        val = -val;
        n--;
    }
    tbl = D_8006AEB0_t;
    q = &tbl[n];
    while (val = (u32)val % *q, n > 0) {
        q--;
        d = (u32)val / *q;
        n--;
        if (d) {
            flag = 1;
        }
        if (flag) {
            *p++ = d + base;
            len++;
        }
    }
    *p = val + base;
    buf[0] = len + 1;
}

void func_80029B48(void) {
}

INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_80029B50);

INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_80029C3C);

INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_80029D9C);

INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_80029DD8);

void func_80029D9C_t(void) asm("func_80029D9C");
void func_8002A270_t(u8 *) asm("func_8002A270");
u8 *func_8003C630_t(s32, void *) asm("func_8003C630");
void func_8002A300_t() asm("func_8002A300");
extern u8 *D_8007E9E0_t asm("D_8007E9E0");

u8 *func_8002A13C(u8 *arg0, s32 arg1) {
    u8 *t;
    s32 v;

    t = func_8003C630_t(0x28, func_8002A300_t);
    if (t == NULL) {
        func_80029D9C_t();
    }
    *(u8 **)(t + 4) = arg0;
    *(s16 *)(t + 0x14) = 0;
    *(s16 *)(t + 0x18) = 0;
    *(s32 *)(t + 0x10) = arg1;
    v = *(s32 *)(arg0 + 0x10);
    *(s16 *)(t + 0x20) = 0;
    *(s16 *)(t + 0x1E) = 0;
    *(s16 *)(t + 0x22) = 0;
    *(s16 *)(t + 0x24) = 0;
    *(s16 *)(t + 0x1A) = 0;
    *(s16 *)(t + 0x1C) = 0;
    *(s32 *)(t + 8) = v;
    *(s32 *)(t + 0xC) = v;
    func_8002A270_t(t);
    D_8007E9E0_t = t;
    return t;
}

void func_8002A1E0(u8 *arg0, s32 arg1) {
    D_8007E9E0_t = func_8002A13C(arg0, arg1);
}

s32 func_8002A13C_x() asm("func_8002A13C");
s32 func_8002A300(s32);
s32 func_80041F0C(s32, s32);
s32 func_80041F6C(s32);
void func_8002A200_2(s32, s32) asm("func_8002A200");

void func_8002A200(void) {
    func_8002A300(func_8002A13C_x());
}

void func_8002A228(s32 arg0) {
    s32 r = func_80041F0C(0x10, arg0);
    if (r != 0) {
        func_8002A200_2(func_80041F6C(r), arg0);
    }
}

extern void *D_8006AEE4_l asm("D_8006AEE4");
void func_8002A270(void **p)
{
    void *old = D_8006AEE4_l;
    D_8006AEE4_l = p;
    *p = old;
}

typedef struct Task_l { struct Task_l *next; } Task_l;
extern Task_l *D_8006AEE4_t asm("D_8006AEE4");
void func_80029DD8_t(char *) asm("func_80029DD8");

void func_8002A284(Task_l *t) {
    Task_l *prev = NULL;
    Task_l *cur = D_8006AEE4_t;

    while (cur != NULL) {
        if (cur == t) {
            if (prev != NULL) {
                prev->next = cur->next;
            } else {
                D_8006AEE4_t = cur->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        func_80029DD8_t("SchedulerTask unlink\n");
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_8002A300);

INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_8002AA1C);

u8 *func_80030814(s32, s32);
s32 func_8003A1F8(s32, s32);
u8 *func_80041F6C_c(s32) asm("func_80041F6C");
s32 func_80041F0C_c(s32, s32) asm("func_80041F0C");

typedef struct { u32 type : 9; u32 size : 6; u32 link : 1; } TagHdr_l;

s32 func_8002AC64(s32 arg0, s32 arg1, s32 arg2) {
    s32 r;
    u8 *p;

    r = func_8003A1F8(arg0, 0);
    p = func_80030814(*(s32 *)(func_80041F6C_c(r) + 0x14), 0x39);
    if (p != NULL) {
        if (p[2] == 1) p[2] = arg1 + 9;
        if (p[4] == 1) p[4] = arg1 + 9;
        if (p[2] == 2) p[2] = arg2 + 0xD;
        if (p[4] == 2) p[4] = arg2 + 0xD;
    }
    return r;
}

void func_8002AD1C(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p = *(u8 **)(arg0 + 0x10);

    while (p != NULL) {
        switch (((TagHdr_l *)p)->type) {
        case 33:
            return;
        case 88:
            p[0xB] = arg2;
            break;
        case 71:
        case 111:
        case 112:
            *(s16 *)(p + 8) = arg2;
            break;
        case 69:
            *(s16 *)(p + 0xA) = arg1;
            break;
        case 70:
        case 87:
        case 89:
            *(s16 *)(p + 0xA) = arg2;
            break;
        case 34:
            if (*(s32 *)(p + 8) == 0) {
                *(s32 *)(p + 8) = func_80041F0C_c(10, *(s32 *)(p + 0xC));
                if (*(s32 *)(p + 8) == 0) {
                    break;
                }
            }
            *(s32 *)(p + 8) = func_8002AC64(*(s32 *)(p + 8), arg1, arg2);
            break;
        }
        if (((TagHdr_l *)p)->link) {
            p = *(u8 **)(p + ((((TagHdr_l *)p)->size + 3) & 0x7C));
        } else {
            p += ((TagHdr_l *)p)->size;
        }
    }
}
