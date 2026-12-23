#include "common.h"

char *strcat(char *, const char *); char *strcpy(char *, const char *); u32 strlen(const char *);
extern s32 atoi_h9684(char *) asm("atoi");
extern s32 D_8007EC1C_h9684 asm("D_8007EC1C");
extern char D_8006AED4_h9684[] asm("D_8006AED4");
extern u32 D_8006AEB0_h9684[] asm("D_8006AEB0");
static __inline__ void num2str(s32 val, u8 *buf, s32 n, u8 flag, s32 base) {
    u32 *tbl;
    u32 *q;
    u8 *p;
    s32 len;
    u8 d;

    len = 0;
    p = buf + 1;
    if (val < 0) {
        len = 1;
        *p++ = 0x2D;
        val = val - val * 2; /* FAKE: -val; one more use decides the registers */
        n--;
    }
    tbl = D_8006AEB0_h9684;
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
void func_80029684(char *out, ...) {
    char num[0x40];
    char buf[0x40];
    s32 *ap = (s32 *)&out + 1;
    char *f, *o = out;
    u8 zero, c, width;
    char ch;
    u32 v;
    char *q;

    ap++;
    f = (char *)ap[-1];

    while (*f != 0) {
        if (*f == '%') {
            zero = 0;
            f++;
            q = num;
            if (*f == '0') {
                zero = 1;
                f++;
            }
            ch = *f;
            while ((u32)(ch - '0') < 10) {
                f++;
                *q = ch;
                ch = *f;
                q++;
            }
            c = *f;
            *q = 0;
            width = atoi_h9684(num);
            strcpy(buf, "");
            f++;
            switch (c) {
            case 'C':
            case 'c':
                ap++;
                v = ap[-1];
                D_8007EC1C_h9684 = v;
                break;
            case 'B':
                ap++;
                v = ap[-1];
                if (v) {
 strcpy(buf, "ON!");
 } else {
 strcpy(buf, "OFF");
 }
                break;
            case 'b':
                ap++;
                v = ap[-1];
                if (v) {
 strcpy(buf, "TRUE!");
 } else {
 strcpy(buf, "FALSE");
 }
                break;
            case 'S':
            case 's':
                ap++;
                strcpy(buf, (char *)ap[-1]);
                break;
            case 'X':
            case 'x': {
                s32 n, i;
                char *p;
                ap++;
                v = ap[-1];
                n = 0;
                p = buf;
                for (i = 0; i != 8; i++) {
                    if (v >> 28) {
                        goto nz;
                    }
                    v <<= 4;
                }
                n++;
                p[0] = '0';
                p[1] = 0;
                goto done;
nz:
                for (; i != 8; i++) {
                    n++;
                    *p++ = D_8006AED4_h9684[v >> 28];
                    v <<= 4;
                }
                *p = 0;
done:
                num[0] = 0;
                p = num;
                for (; n < width; n++) {
                    if (zero) {
                        *p++ = '0';
                    } else {
                        *p++ = ' ';
                    }
                }
                *p = 0;
                strcat(num, buf);
                strcpy(buf, num);
                break;
            }
            case 'D':
            case 'd': {
                s32 i, k;
                char *p, *w;
                ap++;
                num2str(ap[-1], num, 8, 0, '0');
                p = num + 1;
                w = buf;
                i = num[0];
                for (; i < width; i++) {
                    if (zero) {
                        *w++ = '0';
                    } else {
                        s32 t = ' ';
                        *w++ = t;
                    }
                }
                for (k = 0; k != num[0]; k++) {
                    *w++ = *p++;
                }
                *w = 0;
                break;
            }
            default:
                strcpy(num, buf);
                break;
            }
            *o = 0;
            strcat(o, buf);
            o += strlen(buf);
        } else {
            *o = *f;
            f++;
            o++;
        }
    }
    *o = 0;
}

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

void func_8002A284_hF04(void *) asm("func_8002A284");
void func_80033F20_hF04(void *) asm("func_80033F20");
extern void *D_8006AEE4_hF04 asm("D_8006AEE4");
/* Unlink and free every scheduler task. */
void func_80029F04(void) {
    void *t = D_8006AEE4_hF04;

    while (t != 0) {
        func_8002A284_hF04(t);
        func_80033F20_hF04(t);
        t = D_8006AEE4_hF04;
    }
}

typedef struct Tk_hF58 { struct Tk_hF58 *next; s32 w4, w8, wC, w10; } Tk_hF58;
void func_8002A284_hF58(Tk_hF58 *) asm("func_8002A284");
void func_80033F20_hF58(Tk_hF58 *) asm("func_80033F20");
s32 func_80041F6C_hF58(Tk_hF58 *) asm("func_80041F6C");
void func_8003F9AC(void);
extern Tk_hF58 *D_8006AEE4_hF58 asm("D_8006AEE4");
extern u8 D_8006B454, D_8006B47B, D_8006B47C, D_8006B238;
/* Free the scheduler tasks of one script, or all but the pooled ones. */
void func_80029F58(Tk_hF58 *id) {
    Tk_hF58 *t;

    if (id == 0) {
        func_8003F9AC();
        D_8006B454 = 0;
        D_8006B47B = 0;
        D_8006B47C = 0;
        D_8006B238 = 0;
    }
restart:
    for (t = D_8006AEE4_hF58; t != 0; t = t->next) {
        if (id == 0) {
            /* (reads address 4: id is NULL here) */
            if (id->w4 == 0x706F6F6C) {
                continue;
            }
        } else if (func_80041F6C_hF58(id) != t->w4 && id->w4 != t->w10) {
            continue;
        }
        func_8002A284_hF58(t);
        func_80033F20_hF58(t);
        goto restart;
    }
}

typedef struct Tk_hA040 { struct Tk_hA040 *next; s32 w4, w8, wC, w10; } Tk_hA040;
extern Tk_hA040 *D_8006AEE4_hA040 asm("D_8006AEE4");
/* Is a scheduler task with this id (0: any but the pooled ones) running? */
s32 func_8002A040(s32 id) {
    Tk_hA040 *t = D_8006AEE4_hA040;

    if (t == 0) {
        return 0;
    }
    do {
        if (id != 0) {
            if (t->w10 == id) {
                return 1;
            }
        } else {
            if (t->w10 != 0x706F6F6C) {
                return 1;
            }
        }
        t = t->next;
    } while (t != 0);
    return 0;
}

extern s16 D_8006B476;
extern u8 D_80043A20[];
extern u8 *D_8007E9E0_hA0A8 asm("D_8007E9E0");
void func_8002A300_hA0A8(u8 *) asm("func_8002A300");
/* Run the current task on a stack of its own. */
void func_8002A0A8(void) {
    if (D_8006B476 == 0) {
        __asm__ volatile("addu $8,%0,$0\n\tsw $29,0($8)\n\taddiu $8,$8,-4\n\taddu $29,$8,$0" : : "r"(D_80043A20) : "$2", "$3", "$4", "$8", "memory");
    }
    D_8006B476++;
    func_8002A300_hA0A8(D_8007E9E0_hA0A8);
    D_8006B476--;
    if (D_8006B476 == 0) {
        __asm__ volatile("addiu $29,$29,4\n\tlw $29,0($29)" : : : "memory");
    }
    if (D_8006B476 < 0) {
        D_8006B476 = 0;
    }
}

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
void func_8002A300();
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

typedef struct { u32 k : 9; u32 n : 6; u32 lk : 1; s32 z : 16; } Nk_hA300;
typedef struct { s32 p[4]; Nk_hA300 *w10; Nk_hA300 n[1]; } Bo_hA300;
typedef struct { u16 x, y; } Pos_hA300;
typedef struct { s32 w0; } Ob_hA300;
typedef struct { u8 p[0x108]; s32 w108; } En_hA300;
typedef struct { En_hA300 *w0; } Ent_hA300;
typedef struct { s32 w0; Ob_hA300 *w4; Nk_hA300 *w8, *wC; s32 w10; s16 h14, h16, h18, h1A, h1C, h1E, h20, h22, h24; } Task_hA300;

static __inline__ Nk_hA300 *nx(Nk_hA300 *p) {
    if (p->lk) {
        return *(Nk_hA300 **)((s32)p + ((p->n + 3) & ~3));
    }
    return (Nk_hA300 *)((s32)p + p->n);
}
extern void func_80030784_hA300(Pos_hA300 *) asm("func_80030784");
extern void func_80321164_hA300(s32) asm("func_80321164");
extern void func_800307AC_hA300(Pos_hA300) asm("func_800307AC");
extern void func_8002FE30_hA300(char *, s32) asm("func_8002FE30");
extern void func_8002A284_hA300(Task_hA300 *) asm("func_8002A284");
extern void func_80033F20_hA300(Task_hA300 *) asm("func_80033F20");
extern void *func_800309D0_hA300(s32) asm("func_800309D0");
extern Ent_hA300 *func_8003099C_hA300(s32) asm("func_8003099C");
extern void func_8002BB1C_hA300(void *, s32, s32) asm("func_8002BB1C");
extern void func_8002E238_hA300(s32, Nk_hA300 *) asm("func_8002E238");
extern s32 func_80044DD4_hA300(void) asm("func_80044DD4");
extern s32 func_8001AAB8_hA300(void) asm("func_8001AAB8");
extern s32 rand_hA300(void) asm("rand");
extern Task_hA300 *D_8006AEE8_hA300 asm("D_8006AEE8");
extern u8 D_8006B3F4_hA300 asm("D_8006B3F4");
extern void *D_803DEFD0_hA300 asm("D_803DEFD0");
extern s32 D_80347F34_hA300 asm("D_80347F34");
extern u8 D_8007E9E8_hA300[] asm("D_8007E9E8");
extern s16 D_1F800010_hA300 asm("D_1F800010");
/* Run one step of a scheduler task: play the due script nodes. */
void func_8002A300(Task_hA300 *t) {
    Ob_hA300 *o;
    s32 over = 0;
    Nk_hA300 *q;
    Nk_hA300 *p = t->w8;

    D_8006AEE8_hA300 = t;
    t->h18 -= D_1F800010_hA300;
    o = t->w4;
    t->h14 += D_1F800010_hA300;
    if (D_8006B3F4_hA300 != 0 && (void *)t->w4 == D_803DEFD0_hA300) {
        Pos_hA300 a, b;
        func_80030784_hA300(&a);
        func_80321164_hA300(t->h14);
        D_80347F34_hA300 = t->h14;
        b.x = 8;
        b.y = 0;
        func_800307AC_hA300(b);
        func_8002FE30_hA300("vib_l:%x\n", t->h1E >> 7);
        func_800307AC_hA300(a);
    }
    do {
        if (t->h18 < 0) {
            over = -t->h18;
            t->h18 = 0;
        }
        if (p == 0 && t->h18 == 0) {
            Ob_hA300 *q = t->w4;
            if (t->w10 == 0x706F6F6C) {
                if (D_8006B3F4_hA300 != 0 && (void *)q == D_803DEFD0_hA300) {
                    goto kill;
                }
                t->w8 = t->wC;
                t->h14 = 0;
                t->h18 = 0;
                p = t->w8;
            } else {
                if (q->w0 & 1) {
                    t->h1A++;
                    if (func_800309D0_hA300(t->h1A)) {
                        t->w8 = t->wC;
                        t->h14 = 0;
                        t->h18 = 0;
                        t->h20 = 0;
                        t->h1E = 0;
                        t->h22 = 0;
                        t->h24 = 0;
                        return;
                    }
                }
kill:
                func_8002A284_hA300(t);
                func_80033F20_hA300(t);
                return;
            }
        }
        func_8002BB1C_hA300(D_8007E9E8_hA300, 0, t->h1E >> 7);
        if (t->h22 != 0) {
            t->h1E += t->h20 * D_1F800010_hA300;
            t->h22 -= D_1F800010_hA300;
            if (t->h22 < 0) {
                t->h1E += t->h20 * t->h22;
                t->h22 = 0;
                t->h20 = 0;
            }
            if (t->h1E < 0) {
                t->h1E = 0;
            }
        }
        if (t->h24 != 0) {
            func_8002BB1C_hA300(D_8007E9E8_hA300, 1, 0);
            t->h24 -= D_1F800010_hA300;
            if (t->h24 < 0) {
                t->h24 = 0;
            }
        }
        D_8006AEE8_hA300 = t;
        if (t->h18 == 0) {
            while (p != 0) {
                t->h18 += p->z;
                switch (p->k) {
                default:
                    D_8006AEE8_hA300 = t;
                    func_8002E238_hA300(p->k, p);
                    break;
                case 0x67:
                    p = nx(p);
                    t->h18 = 1;
                    t->h14 -= D_1F800010_hA300;
                    goto out;
                case 0x42:
                    if (func_80044DD4_hA300() != 0) {
                    t->h18 = 1;
                    t->h14 -= D_1F800010_hA300;
                    goto out;
                    }
                    break;
                case 0x7A:
                    if (func_8001AAB8_hA300() == 0) {
                    t->h18 = 1;
                    t->h14 -= D_1F800010_hA300;
                    goto out;
                    }
                    break;
                case 0x50: {
                    Ent_hA300 *r = func_8003099C_hA300(0);
                    if (r != 0 && r->w0->w108 != 0) {
                    t->h18 = 1;
                    t->h14 -= D_1F800010_hA300;
                    goto out;
                    }
                    break;
                }
                case 0x4E:
                    if (p->lk) {
                        t->wC = *(Nk_hA300 **)((s32)p + ((p->n + 3) & ~3));
                    } else {
                        t->wC = (Nk_hA300 *)((s32)p + p->n);
                    }
                    t->h1A = 0;
                    t->h16 = t->h14;
                    break;
                case 0x4D:
                    if ((o->w0 & 1) && func_800309D0_hA300(t->h1A + 1) && (o->w0 & 1)) {
                        t->h1A++;
                        if (func_800309D0_hA300(t->h1A)) {
                            t->h14 = t->h16;
                            t->h18 = 0;
                            t->w8 = t->wC;
                            return;
                        }
                    }
                    break;
                case 0x21:
                    t->w8 = 0;
                    return;
                case 0x23: {
                    s32 n = 0, i;
                    Nk_hA300 *e;
                    q = p;
                    while (1) {
                        s32 k = q->k;
                        if (k == 0x23) {
                            e = q;
                            n++;
                        } else {
                            e = q;
                            D_8006AEE8_hA300 = t;
                            func_8002E238_hA300(q->k, q);
                        }
                        if (e->z != 0) {
                            break;
                        }
                        q = nx(q);
                    }
                    i = rand_hA300() % n;
                    q = p;
                    while (1) {
                        if (q->k == 0x23) {
                            if (i == 0) {
                                D_8006AEE8_hA300 = t;
                                func_8002E238_hA300(q->k, q);
                                break;
                            }
                            i--;
                        }
                        q = nx(q);
                    }
if (p != e) {
t->h18 += e->z;
}
/* FAKE: the empty loops only raise the register priority of e */
do {
do {
do {
do {
p = e;
} while (0);
} while (0);
} while (0);
} while (0);
                    break;
                }
                }
                q = p; /* FAKE: q must live longer than e */
                p = nx(q);
                if (t->h18 != 0) {
                    t->h18 -= over;
                    break;
                }
            }
        }
out:
        t->w8 = p;
    } while (t->h18 < 0);
}

void func_8002AA00(Bo_hA300 *b) {
    if (b->w10 == 0) {
        b->w10 = b->n;
    }
}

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
