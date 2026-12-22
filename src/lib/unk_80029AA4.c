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

typedef struct { u16 k : 9; u16 n : 6; u16 lk : 1; u16 z; } Nk_hAA1C;
typedef struct { s32 w0; u16 h4, h6; s32 w8, wC; Nk_hAA1C *w10; Nk_hAA1C n[1]; } Bo_hAA1C;
typedef struct { s32 w0, w4; u32 k : 6; u32 b6 : 1; u32 b : 1; u32 pk : 6; u32 r : 17; u32 f31 : 1; Bo_hAA1C *wC; Bo_hAA1C b1; } Tw_hAA1C;
extern Bo_hAA1C *func_80041F6C_hAA1C(Tw_hAA1C *) asm("func_80041F6C");
extern Tw_hAA1C *func_8003D8F4_hAA1C(s32, s32, s32) asm("func_8003D8F4");
extern void func_80041F94_hAA1C(Tw_hAA1C *) asm("func_80041F94");
extern void func_80041EB4_hAA1C(Tw_hAA1C *, s32) asm("func_80041EB4");
extern void memcpy_hAA1C(void *, void *, s32) asm("memcpy");
extern Tw_hAA1C *func_80040DD0_hAA1C(Tw_hAA1C *) asm("func_80040DD0");
static __inline__ Nk_hAA1C *nx_hAA1C(Nk_hAA1C *p) {
    if (p->lk) {
        return *(Nk_hAA1C **)((s32)p + (((*(u32 *)p >> 9 & 0x3F) + 3) & ~3));
    }
    return (Nk_hAA1C *)((s32)p + p->n);
}
s32 func_8002AA1C(Bo_hAA1C *o) {
    Nk_hAA1C *p = o->w10;
    s32 sz = 0x14;

    if (p != 0) {
        do {
            sz += p->n;
            p = nx_hAA1C(p);
            if (p->k == 0x21) {
                sz += p->n;
                break;
            }
        } while (p != 0);
    }
    return sz;
}
Tw_hAA1C *func_8002AAAC(Tw_hAA1C *a, s32 b) {
    Bo_hAA1C *o = func_80041F6C_hAA1C(a);
    Bo_hAA1C *q;
    Nk_hAA1C *p, *d;
    Tw_hAA1C *t;

    t = func_8003D8F4_hAA1C(func_8002AA1C(o) + 0x18, b, 1);
    func_80041F94_hAA1C(t);
    q = &t->b1;
    t->wC = q;
    t->pk = a->pk;
    t->k = a->k;
    t->b = 1;
    t->w4 = 0x6F646173;
    t->f31 = 0;
    func_80041EB4_hAA1C(t, 0);
    t->b1.w0 = o->w0;
    q->h4 = o->h4;
    q->h6 = o->h6;
    q->w8 = o->w8;
    q->wC = o->wC;
    q->w10 = q->n;
    d = q->n;
    p = o->w10;
    if (p != 0) {
        do {
            memcpy_hAA1C(d, p, p->n);
            d->lk = 0;
            p = nx_hAA1C(p);
            if (d->k == 0x21) {
                break;
            }
            d = (Nk_hAA1C *)((s32)d + d->n);
        } while (p != 0);
    }
    func_80040DD0_hAA1C(t);
    return t;
}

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
