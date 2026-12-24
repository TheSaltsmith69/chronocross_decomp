#include "common.h"
#include "ov_battle/battle_800A3E3C.h"
#include "ov_battle/battle_800AA9DC.h"

typedef struct { s16 x, y, w, h; } Rc_h3E58;
typedef struct { u8 p[0x10]; Rc_h3E58 r[2]; s16 h20, h22; u16 h24[2]; s16 h28, h2A, h2C; } Tk_h3E58;
typedef struct { u32 addr : 24; u32 len : 8; } Tg_h3E58;
typedef struct { u8 p[0x18]; } Dm_h3E58;
extern void func_800B3E58_h3E58(Tk_h3E58 *) asm("func_800B3E58");
extern s16 D_1F800010_h3E58 asm("D_1F800010");
extern u8 *D_1F800014_h3E58 asm("D_1F800014");
extern u32 D_1F80000C_h3E58 asm("D_1F80000C");
extern u8 *D_8007EE0C_h3E58 asm("D_8007EE0C");
extern void SetDrawMove_h3E58(Dm_h3E58 *, Rc_h3E58 *, s32, s32) asm("SetDrawMove");
extern void func_8009CA60_h3E58(Tk_h3E58 *) asm("func_8009CA60");
void func_800B3E58_h3E58(Tk_h3E58 *t) {
    Tk_h3E58 *q = t;
    Dm_h3E58 *p;

    t->h2A -= D_1F800010_h3E58;
    if (t->h2A <= 0) {
        p = (Dm_h3E58 *)D_1F800014_h3E58;
        t->h2C ^= 1;
        t->h2A = t->h24[t->h2C];
        if ((u32)(p + 1) < D_1F80000C_h3E58) {
            D_1F800014_h3E58 = (u8 *)(p + 1);
            SetDrawMove_h3E58(p, &t->r[t->h2C], t->h20, t->h22);
            ((Tg_h3E58 *)p)->addr = ((Tg_h3E58 *)(D_8007EE0C_h3E58 + 0x28))->addr;
            ((Tg_h3E58 *)(D_8007EE0C_h3E58 + 0x28))->addr = (u32)p;
        }
    }
    q->h28 -= D_1F800010_h3E58;
    if (q->h28 <= 0) {
        func_8009CA60_h3E58(t);
    }
}

typedef struct { s16 h[4]; } SB20;
extern SB20 D_800D9B20_s asm("D_800D9B20");
extern SB20 D_800D9B28_s asm("D_800D9B28");
void func_800B3E58();
u8 *func_8009C9F4(u8 *, void *);
s32 func_800B3F7C(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *t = func_8009C9F4(a0, func_800B3E58);
    *(u8 **)(t + 0xC) = a0;
    *(SB20 *)(t + 0x10) = D_800D9B20_s;
    *(SB20 *)(t + 0x18) = D_800D9B28_s;
    *(s16 *)(t + 0x20) = D_800D9B30.x;
    *(s16 *)(t + 0x22) = D_800D9B30.y;
    *(s16 *)(t + 0x24) = q[1];
    *(s16 *)(t + 0x26) = q[2];
    *(s16 *)(t + 0x28) = q[3];
    *(s16 *)(t + 0x2A) = 0;
    *(s16 *)(t + 0x2C) = 1;
    return 4;
}

extern s32 D_800D86F4;
void func_8003DB78(char *);
s32 func_8003D8F4(s32, s32, s32);
void func_800B4058(s32 a0) {
    func_8003DB78("AFIMG BUF");
    D_800D86F4 = func_8003D8F4(0x3E80, a0, 4);
}

void func_800B4280(u8 *);
typedef struct SL { struct SL *next; u8 pad[8]; } SL;
typedef struct { u8 pad[0x148]; SL l[8]; } SLB;
void func_800B409C(void) {
    s32 i;
    u8 **o;
    if (D_800D86F4) {
        i = 0;
        while ((o = func_8003099C_(i++))) {
            SLB *b = (SLB *)*o;
            s32 k;
            if (!b) continue;
            for (k = 0; k < 8; k++) {
                SL *n = b->l[k].next;
                while (n != &b->l[k]) {
                    SL *nx = n->next;
                    func_800B4280((u8 *)n);
                    n = nx;
                }
            }
        }
        func_8003D504(D_800D86F4);
        D_800D86F4 = 0;
    }
}

typedef struct L9B38 { struct L9B38 *a; struct L9B38 *b; s32 c; } L9B38;
extern L9B38 D_800D9B38;
void func_800B417C(void) {
    s32 buf[12];
    s32 i = 0;
    u8 *p = (u8 *)D_800D86F4;
    D_800D9B38.a = &D_800D9B38;
    D_800D9B38.b = &D_800D9B38;
    D_800D9B38.c = 0;
    for (; i < 400; i++) {
        func_8009C920((s32)D_800D9B38.b, p);
        *(s32 *)(p + 8) = 0;
        p += 0x28;
    }
}

typedef struct N_h41EC { struct N_h41EC *next, *prev; s32 w8; void *wC; } N_h41EC;
typedef struct { N_h41EC *head; u8 p[8]; } L_h41EC;
typedef struct { u8 p[0x14C]; L_h41EC l[1]; } A_h41EC;
extern N_h41EC D_800D9B38_h41EC asm("D_800D9B38");
void func_8009C944_h41EC(N_h41EC *) asm("func_8009C944");
void func_8009C920_h41EC(N_h41EC *, N_h41EC *) asm("func_8009C920");
void func_80029DD8_h41EC(char *) asm("func_80029DD8");
/* The stray T after the terminator is in the original data. */
const char D_800A38B8[52] = "Kz_afImgProcCreate()\n  \213\363\202\242\202\304\202\351\203\201\203\202\203\212\202\252\202\310\202\242\202\305\202\267\201B\n\0T";

/* Kz_afImgProcCreate: take a free node and put it on list i (the message says there is no free memory). */
N_h41EC *func_800B41EC(A_h41EC *a, s32 i, s32 v) {
    N_h41EC *n = D_800D9B38_h41EC.next;
    N_h41EC *r;

    if (n != &D_800D9B38_h41EC) {
        func_8009C944_h41EC(n);
        func_8009C920_h41EC(a->l[i].head, n);
        r = n;
        r->w8 = v;
        r->wC = a;
    } else {
        func_80029DD8_h41EC(D_800A38B8);
        r = 0;
    }
    return r;
}

extern s32 D_800D9B3C;
void func_8009C944(u8 *);
void func_8009C920(s32, u8 *);
void func_800B4280(u8 *p) {
    func_8009C944(p);
    func_8009C920(D_800D9B3C, p);
    *(s32 *)(p + 8) = 0;
}

typedef struct E42B8 { struct E42B8 *a, *b; void (*fn)(); } E42B8_h42B8;
typedef struct { u8 pad[0x148]; E42B8_h42B8 e[8]; } S42B8_h42B8;
void func_800B42B8(S42B8_h42B8 *a0) {
    s32 i;
    E42B8_h42B8 *p, *n;
    for (i = 0; i < 8; i++) {
        p = a0->e[i].a;
        while (p != &a0->e[i]) {
            n = p->a;
            if (p->fn != 0) {
                p->fn(p);
            }
            p = n;
        }
    }
}

void func_800B4A04();
u8 *func_800B4354(SLB *a0, s32 a1, s16 a2, s16 a3) {
    s32 i;
    for (i = a1 * 4; i < a1 * 4 + 4; i++) {
        if (a0->l[i].next == &a0->l[i]) break;
    }
    if (i >= a1 * 4 + 4) return 0;
    {
        u8 *t = func_8009C9F4((u8 *)a0, func_800B4A04);
        s32 o = a1 * 2;
        *(SLB **)(t + 0xC) = a0;
        *(s16 *)(t + 0x10) = a2;
        *(s16 *)(t + 0x12) = a3;
        *(s32 *)(t + 0x18) = 0;
        *(s32 *)(t + 0x14) = i;
        *(s16 *)((u8 *)a0 + o + 0x1A8) = i;
        return t;
    }
}

void func_800B4434(u8 *p, s32 i) {
    p += i * 2;
    *(s16 *)(p + 0x1A8) = -1;
}

typedef struct { u8 r, g, b, c; } Cl_h4448;
typedef struct { u8 p[0x18]; u16 h18, h1A; u8 p1[6]; s16 h22; u8 p2[6]; s16 h2A; u32 w2C; u8 p3[4]; Cl_h4448 c34[0x35]; s16 *w108; s32 w10C; s16 h110; } Ok_h4448;
typedef struct Nq_h4448 { struct Nq_h4448 *w0, *w4; s32 w8; Ok_h4448 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h4448 c24; } Nq_h4448;
extern s32 func_800B4448_h4448(Ok_h4448 *, s32) asm("func_800B4448");
extern s16 D_1F800010_h4448 asm("D_1F800010");
extern u8 *func_800B4354_h4448(Ok_h4448 *, s32, s16, s16) asm("func_800B4354");
extern void func_800B4740_h4448(u8 *, s16, s16) asm("func_800B4740");
s32 func_800B4448_h4448(Ok_h4448 *k, s32 j) {
    s16 *a = k->w108;
    s16 n, x;
    u8 *p = func_800B4354_h4448(k, j, a[1], a[2]);

    if (p == 0) {
        return 3;
    } else {
        if (k->h110 < 0) {
            n = k->h18 + (k->h110 + D_1F800010_h4448) * k->h2A;
            x = n;
            if (k->h22 != 0) {
                if (n < 0) {
                    x = k->h1A + n;
                } else if (n >= (s16)k->h1A) {
                    x = n - k->h1A;
                }
            } else {
                if (n < 0) {
                    x = 0;
                } else if (n >= (s16)k->h1A - 0x100) {
                    x = k->h1A - 0x100;
                }
            }
            func_800B4740_h4448(p, x, -k->h110 + 1);
        } else {
            n = k->h18 + D_1F800010_h4448 * k->h2A;
            x = n;
            if (k->h22 != 0) {
                if (n < 0) {
                    x = k->h1A + n;
                } else if (n >= (s16)k->h1A) {
                    x = n - k->h1A;
                }
            } else {
                if (n < 0) {
                    x = 0;
                } else if (n >= (s16)k->h1A - 0x100) {
                    x = k->h1A - 0x100;
                }
            }
            func_800B4740_h4448(p, x, 1);
        }
    }
    return 3;
}

s32 func_800B4614(s32 a0, s32 a1) {
    u8 *p = (u8 *)a0;
    s32 o2 = a1 * 2;
    s32 i = *(s16 *)(p + o2 + 0x1A8);
    if (i != -1) {
        s16 h;
        s32 n;
        func_800B4434(p, a1);
        h = *(s16 *)(p + 0x110);
        if (h < 0) {
            n = -h;
            if (n) {
                s32 o = i * 12;
                u8 *e = p + o;
                u8 *head = p + (o + 0x148);
                do {
                    if (*(u8 **)(e + 0x14C) != head) {
                        func_800B4280(*(u8 **)(e + 0x14C));
                    }
                } while (--n);
            }
        }
    }
    return 1;
}

void func_800B4448(s32, s32);
s32 func_800B46C0(s32 a0) {
    func_800B4448(a0, 0);
    return 3;
}

s32 func_800B46E0(s32 a0) {
    func_800B4448(a0, 1);
    return 3;
}

s32 func_800B4614(s32, s32);
s32 func_800B4700(s32 a0) {
    func_800B4614(a0, 0);
    return 1;
}

s32 func_800B4614(s32, s32);
s32 func_800B4720(s32 a0) {
    func_800B4614(a0, 1);
    return 1;
}

typedef struct { s16 x, y, z, w; } Sv_h4740;
typedef struct { u8 p[0x24]; u8 m24[0x48]; } Pt_h4740;
typedef struct { s16 h0, h2, h4, h6; } Jt_h4740;
typedef struct { u8 p[0xC]; Jt_h4740 *wC; } Md_h4740;
typedef struct { Md_h4740 *w0; u8 p[0x16]; s16 h1A; u8 p1[6]; s16 h22; u8 p2[0x90]; Pt_h4740 *wB4; } Ob_h4740;
typedef struct Nd_h4740 { u8 p[0xC]; Ob_h4740 *wC; Sv_h4740 v10, v18; s32 w20; struct Nd_h4740 *w24; } Nd_h4740;
typedef struct { u8 p[0xC]; Ob_h4740 *wC; s16 h10, h12; s32 w14; Nd_h4740 *w18; } Sm_h4740;
extern s16 *func_80094558_h4740(Ob_h4740 *, s32, s16 *) asm("func_80094558");
extern void func_80094654_h4740(Ob_h4740 *, s32, s16 *, s32) asm("func_80094654");
extern void func_800947E8_h4740(Ob_h4740 *, s32, s16 *) asm("func_800947E8");
extern void func_8009493C_h4740(Ob_h4740 *, s32, s16 *, s32) asm("func_8009493C");
extern void SetRotMatrix_h4740(u8 *) asm("SetRotMatrix");
extern void SetTransMatrix_h4740(u8 *) asm("SetTransMatrix");
extern void func_80097854_h4740(Ob_h4740 *, s32, Sv_h4740 **, s32 *) asm("func_80097854");
extern void RotTransSV_h4740(Sv_h4740 *, Sv_h4740 *, s32 *) asm("RotTransSV");
extern Nd_h4740 *func_8009C9F4_h4740(Ob_h4740 *, void *) asm("func_8009C9F4");
extern s32 func_800B4B34_h4740(void) asm("func_800B4B34");
extern void func_8003D504_h4740(s16 *) asm("func_8003D504");
extern s32 func_800B4740_q(Sm_h4740 *, s16, s16) asm("func_800B4740");
s32 func_800B4740_q(Sm_h4740 *p, s16 a1, s16 a2) {
    Sv_h4740 v0;
    Sv_h4740 v1;
    s16 id;
    Sv_h4740 *m;
    s32 k;
    s32 fl;
    Ob_h4740 *o = p->wC;
    s16 j0 = p->h10;
    s16 j1 = p->h12;
    s16 *q;
    s16 n = a2;
    Nd_h4740 *e;

    if (o->w0->wC[p->h10].h6 != o->w0->wC[p->h12].h6 || (q = func_80094558_h4740(o, o->w0->wC[p->h10].h6, &id)) == 0) {
        return 0;
    }
    while (n != 0) {
        func_80094654_h4740(o, id, q, a1);
        func_800947E8_h4740(o, id, q);
        func_8009493C_h4740(o, id, q, (s16)-n);
        SetRotMatrix_h4740(o->wB4[*q].m24);
        SetTransMatrix_h4740(o->wB4[*q].m24);
        func_80097854_h4740(o, j0, &m, &k);
        RotTransSV_h4740(m, &v0, &fl);
        func_80097854_h4740(o, j1, &m, &k);
        RotTransSV_h4740(m, &v1, &fl);
        e = func_8009C9F4_h4740(o, func_800B4B34_h4740);
        e->wC = o;
        e->v10 = v0;
        e->v18 = v1;
        e->w24 = p->w18;
        e->w20 = p->w14;
        p->w18 = e;
        a1 += 0x40;
        if (o->h22 != 0) {
            if (a1 < 0) {
                a1 += o->h1A;
            } else if (a1 >= o->h1A) {
                a1 -= o->h1A;
            }
        } else if (a1 < 0 || a1 >= o->h1A - 0x100) {
            break;
        }
        n--;
    }
    func_8003D504_h4740(q);
    return 1;
}

void func_800B4740(u8 *, s16, s16);
extern s16 D_1F800010_s asm("D_1F800010");
void func_800B4A04(u8 *a0) {
    s32 t = *(s32 *)(a0 + 0x14);
    u8 *p = *(u8 **)(a0 + 0xC);
    s16 n, k;
    s32 o = (t / 4) * 2;
    if (*(s16 *)(p + o + 0x1A8) == t) {
        if (D_1F800010_s != 0) {
            n = *(u16 *)(p + 0x18) + *(u16 *)(p + 0x2A);
            k = n;
            if (*(s16 *)(p + 0x22) != 0) {
                if (n < 0) k = *(u16 *)(p + 0x1A) + n;
                else if (n >= *(s16 *)(p + 0x1A)) k = n - *(u16 *)(p + 0x1A);
            } else {
                if (n < 0) k = 0;
                else if (n >= *(s16 *)(p + 0x1A) - 0x100) k = *(u16 *)(p + 0x1A) - 0x100;
            }
            func_800B4740(a0, k, D_1F800010_s * *(s16 *)(p + 0x2A) / 64);
        }
    } else {
        func_8009CA60(a0);
    }
}

typedef struct { s16 x, y, z, w; } S4_h4B34;
typedef struct { u8 r, g, b, c; } Cl_h4B34;
typedef struct { u8 p[0x1A8]; s16 h1A8[4]; Cl_h4B34 c1B0, c1B4; } Ob_h4B34;
typedef struct Nd_h4B34 { u8 p[0xC]; Ob_h4B34 *wC; S4_h4B34 s10, s18; s32 w20; struct Nd_h4B34 *w24; } Nd_h4B34;
typedef struct { u8 p[0xC]; Ob_h4B34 *wC; S4_h4B34 s10, s18; Cl_h4B34 c20, c24; } Pt_h4B34;
extern void func_8009CA60_h4B34(Nd_h4B34 *) asm("func_8009CA60");
extern void func_800B4E88_h4B34(void) asm("func_800B4E88");
extern Pt_h4B34 *func_800B41EC_h4B34(Ob_h4B34 *, s32, void *) asm("func_800B41EC");
extern void func_8009A8BC_h4B34(s32, S4_h4B34 *, S4_h4B34 *) asm("func_8009A8BC");
void func_800B4B34(Nd_h4B34 *o) {
    S4_h4B34 u[3], v[3];
    Ob_h4B34 *b = o->wC;
    Nd_h4B34 *s, *t;
    Pt_h4B34 *p;

    if (b->h1A8[o->w20 / 4] != o->w20) {
        func_8009CA60_h4B34(o);
        return;
    }
    s = o->w24;
    if (s != 0) {
        t = s->w24;
        if (t != 0) {
            u[0] = t->s10;
            u[1] = s->s10;
            u[2] = o->s10;
            v[0] = t->s18;
            v[1] = s->s18;
            v[2] = o->s18;
            p = func_800B41EC_h4B34(b, o->w20, func_800B4E88_h4B34);
            if (p != 0) {
                p->wC = b;
                p->c20 = b->c1B0;
                p->c24 = b->c1B4;
                func_8009A8BC_h4B34(0, u, &p->s10);
                func_8009A8BC_h4B34(0, v, &p->s18);
                p->s10.w = o->w20;
            }
            p = func_800B41EC_h4B34(b, o->w20, func_800B4E88_h4B34);
            if (p != 0) {
                p->wC = b;
                p->c20 = b->c1B0;
                p->c24 = b->c1B4;
                func_8009A8BC_h4B34(0x800, u, &p->s10);
                func_8009A8BC_h4B34(0x800, v, &p->s18);
                p->s10.w = o->w20;
            }
            s->w24 = 0;
            func_8009CA60_h4B34(t);
        }
    }
}

extern u16 D_1F800010_h4D98 asm("D_1F800010");
s32 func_800B4D98(u8 *a, s32 *b) {
    s16 x, y, z;
    s32 f;

    x = a[0] + (s8)*b * D_1F800010_h4D98;
    f = *b;
    y = a[1] + (s8)(f >> 8) * D_1F800010_h4D98;
    z = a[2] + (s8)(f >> 16) * D_1F800010_h4D98;
    f = 0;

    if (x < 0) {
        x = 0;
        f |= 1;
    } else if (x >= 0x100) {
        x = 0xFF;
        f |= 1;
    }
    if (y < 0) {
        y = 0;
        f |= 2;
    } else if (y >= 0x100) {
        y = 0xFF;
        f |= 2;
    }
    if (z < 0) {
        z = 0;
        f |= 4;
    } else if (z >= 0x100) {
        z = 0xFF;
        f |= 4;
    }
    a[0] = x;
    a[1] = y;
    a[2] = z;
    return f == 7;
}

#define gte_ldv3_h4E88(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h4E88() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h4E88(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stszotz_h4E88(r0) __asm__ volatile ("mfc2 $12, $19; nop; sra $12, $12, 2; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsxy3_h4E88(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h4E88;
typedef struct { s32 x, y, z, w; } Vc_h4E88;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h4E88;
typedef struct { u32 addr : 24, len : 8; } Tg_h4E88;
#define addp_h4E88(ot, p) __asm__ volatile ("lw $12, 0(%0); lui $13, 0x0600; or $12, $12, $13; lui $13, 0x00FF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u32 tag; u32 c0; s32 x0; u32 c1; s32 x1; u32 c2; s32 x2; } G_h4E88;
typedef struct { u32 tag; u32 c; } D_h4E88;
typedef struct { u8 p[0x10]; Sv_h4E88 a, b; s32 c0, c1; } R_h4E88;
typedef struct { u8 p[0x148]; R_h4E88 r[1]; } H_h4E88;
typedef struct { u8 p[0x1AC]; u16 abr; u8 q[10]; u8 k[1]; } K_h4E88;
typedef struct { s32 w0; R_h4E88 *w4; s32 w8; K_h4E88 *wC; s16 h10, h12, h14, h16; Sv_h4E88 b; s32 c0, c1; } E_h4E88;
extern u8 * D_1F800014_h4E88 asm("D_1F800014");
extern u8 * D_1F80000C_h4E88 asm("D_1F80000C");
extern s32 D_800A1204_h4E88 asm("D_800A1204");
extern Mt_h4E88 * D_800A1274_h4E88 asm("D_800A1274");
extern u32 * D_8007EE0C_h4E88 asm("D_8007EE0C");
extern s32 func_800B4D98_h4E88(void *, void *) asm("func_800B4D98");
extern void func_800B4280_h4E88(E_h4E88 *) asm("func_800B4280");
extern void SetRotMatrix_h4E88(Mt_h4E88 *) asm("SetRotMatrix");
extern void SetTransMatrix_h4E88(Mt_h4E88 *) asm("SetTransMatrix");
void func_800B4E88(E_h4E88 *e) {
    s32 flg, otz;
    K_h4E88 *k = e->wC;
    s32 n = e->h16;
    s32 r;
    R_h4E88 *q;
    s32 sh, lim, c0, c1, c2, c3;
    u16 abr;
    Sv_h4E88 *va, *vm, *vb;
    G_h4E88 *p;
    D_h4E88 *d;

    r = func_800B4D98_h4E88(&e->c0, k->k);
    r &= func_800B4D98_h4E88(&e->c1, k->k);
    if (D_1F800014_h4E88 + 0x90 < D_1F80000C_h4E88) {
      q = e->w4;
      if (q != (R_h4E88 *)((u8 *)k + (n * 12 + 0x148))) {
        vb = &e->b;
        SetRotMatrix_h4E88(D_800A1274_h4E88);
        va = &q->b;
        SetTransMatrix_h4E88(D_800A1274_h4E88);
        sh = D_800A1204_h4E88;
        c1 = q->c1;
        c3 = e->c1;
        c2 = e->c0;
        c0 = q->c0;
        abr = k->abr;
        lim = 1 << (0xE - sh);
        vm = (Sv_h4E88 *)&e->h10;
        gte_ldv3_h4E88(va, vm, &q->a);
        gte_rtpt_h4E88();
        gte_stflg_h4E88(&flg);
        if (flg >= 0) {
            gte_stszotz_h4E88(&otz);
            otz >>= sh;
            if (otz >= lim) otz = lim - 1;
            p = (G_h4E88 *)D_1F800014_h4E88;
            D_1F800014_h4E88 = (u8 *)(p + 1);
            gte_stsxy3_h4E88(&p->x0, &p->x1, &p->x2);
            *(s32 *)&p->c0 = c1 | 0x32000000;
            *(s32 *)&p->c1 = c2;
            *(s32 *)&p->c2 = c0;
            addp_h4E88(D_8007EE0C_h4E88 + otz, p);
            d = (D_h4E88 *)D_1F800014_h4E88;
            D_1F800014_h4E88 = (u8 *)(d + 1);
            ((Tg_h4E88 *)d)->len = 1;
            d->c = 0xE1000200 | (((abr - 1) << 5) & 0x9FF);
            ((Tg_h4E88 *)d)->addr = ((Tg_h4E88 *)(D_8007EE0C_h4E88 + otz))->addr;
            ((Tg_h4E88 *)(D_8007EE0C_h4E88 + otz))->addr = (u32)d;
            if (abr != 3) {
            p = (G_h4E88 *)D_1F800014_h4E88;
            D_1F800014_h4E88 = (u8 *)(p + 1);
            gte_stsxy3_h4E88(&p->x0, &p->x1, &p->x2);
            *(s32 *)&p->c0 = c1 | 0x32000000;
            *(s32 *)&p->c1 = c2;
            *(s32 *)&p->c2 = c0;
            addp_h4E88(D_8007EE0C_h4E88 + otz, p);
            d = (D_h4E88 *)D_1F800014_h4E88;
            D_1F800014_h4E88 = (u8 *)(d + 1);
            ((Tg_h4E88 *)d)->len = 1;
            d->c = 0xE1000240;
            ((Tg_h4E88 *)d)->addr = ((Tg_h4E88 *)(D_8007EE0C_h4E88 + otz))->addr;
            ((Tg_h4E88 *)(D_8007EE0C_h4E88 + otz))->addr = (u32)d;
            }
        }
        gte_ldv3_h4E88(vb, vm, va);
        __asm__(""); /* FAKE: only lengthens the life of lim */
        gte_rtpt_h4E88();
        gte_stflg_h4E88(&flg);
        if (flg >= 0) {
            gte_stszotz_h4E88(&otz);
            otz >>= sh;
            if (otz >= lim) otz = lim - 1;
            p = (G_h4E88 *)D_1F800014_h4E88;
            D_1F800014_h4E88 = (u8 *)(p + 1);
            gte_stsxy3_h4E88(&p->x0, &p->x1, &p->x2);
            *(s32 *)&p->c0 = c3 | 0x32000000;
            *(s32 *)&p->c1 = c2;
            *(s32 *)&p->c2 = c1;
            addp_h4E88(D_8007EE0C_h4E88 + otz, p);
            d = (D_h4E88 *)D_1F800014_h4E88;
            D_1F800014_h4E88 = (u8 *)(d + 1);
            ((Tg_h4E88 *)d)->len = 1;
            d->c = 0xE1000200 | (((abr - 1) << 5) & 0x9FF);
            ((Tg_h4E88 *)d)->addr = ((Tg_h4E88 *)(D_8007EE0C_h4E88 + otz))->addr;
            ((Tg_h4E88 *)(D_8007EE0C_h4E88 + otz))->addr = (u32)d;
            if (abr != 3) {
            p = (G_h4E88 *)D_1F800014_h4E88;
            D_1F800014_h4E88 = (u8 *)(p + 1);
            gte_stsxy3_h4E88(&p->x0, &p->x1, &p->x2);
            *(s32 *)&p->c0 = c3 | 0x32000000;
            *(s32 *)&p->c1 = c2;
            *(s32 *)&p->c2 = c1;
            addp_h4E88(D_8007EE0C_h4E88 + otz, p);
            d = (D_h4E88 *)D_1F800014_h4E88;
            D_1F800014_h4E88 = (u8 *)(d + 1);
            ((Tg_h4E88 *)d)->len = 1;
            d->c = 0xE1000240;
            ((Tg_h4E88 *)d)->addr = ((Tg_h4E88 *)(D_8007EE0C_h4E88 + otz))->addr;
            ((Tg_h4E88 *)(D_8007EE0C_h4E88 + otz))->addr = (u32)d;
            }
        }
      }
    }
    if (r) func_800B4280_h4E88(e);
}

s32 func_800B53FC(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    *(s32 *)(p + 0x1B0) = *(u16 *)(q + 2) | (*(s16 *)(q + 4) << 16);
    *(s32 *)(p + 0x1B4) = *(u16 *)(q + 6) | (*(s16 *)(q + 8) << 16);
    return 5;
}

s32 func_800B5434(u8 *p) {
    *(u16 *)(p + 0x1AC) = *(u16 *)(*(u8 **)(p + 0x108) + 2);
    return 2;
}

s32 func_800B5450(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    *(s32 *)(p + 0x1B8) = *(u16 *)(q + 2) | (*(s16 *)(q + 4) << 16);
    return 3;
}

void **func_80030934(s32);
s32 func_800B5474(void) {
    s32 i = 0;
    u8 **r;
    while ((r = (u8 **)func_80030934(i)) != 0) {
        if (*r && *(s32 *)(*r + 0x108)) {
            return 1;
        }
        i++;
    }
    return 0;
}

void **func_8003099C(s32);
void *func_800B54D0(u8 *a0) {
    s32 i = 0;
    u8 **r;
    while ((r = (u8 **)func_80030934(i)) != 0) {
        i++;
        if (*r == a0) {
            return r;
        }
    }
    r = (u8 **)func_8003099C(-1);
    if (r && *r == a0) {
        return r;
    }
    return 0;
}

void **func_8003099C(s32);
void *func_800B5550(u8 *a0) {
    s32 i = 0;
    u8 **r;
    while ((r = (u8 **)func_8003099C(i)) != 0) {
        i++;
        if (*r == a0) {
            return r;
        }
    }
    r = (u8 **)func_8003099C(-1);
    if (r && *r == a0) {
        return r;
    }
    return 0;
}

void *func_800309D0(s32);
s32 *func_800B55D0(s32 a0) {
    s32 i = 0;
    s32 *r;
    while ((r = func_800309D0(i)) != 0) {
        if (*r == a0) {
            return r;
        }
        i++;
    }
    return 0;
}

void * func_800B5550_h5624(void *) asm("func_800B5550");
void * func_800B55D0_h5624(void *) asm("func_800B55D0");
void * func_800B54D0_h5624(void *) asm("func_800B54D0");
/* Find k's light, looking in list n first. */
void *func_800B5624(s32 kk, s32 n) {
    void *k = (void *)kk;
    void *p;

    switch (n) {
    case 0:
        if ((p = func_800B5550_h5624(k)) != 0) {
            return p;
        }
        if ((p = func_800B55D0_h5624(k)) != 0) {
            return p;
        }
        p = func_800B54D0_h5624(k);
        break;
    case 1:
    case 2:
        if ((p = func_800B55D0_h5624(k)) != 0) {
            return p;
        }
        if ((p = func_800B5550_h5624(k)) != 0) {
            return p;
        }
        p = func_800B54D0_h5624(k);
        break;
    }
    return p;
}

extern s32 D_800D86FC;
void func_800B56BC(void) {
    int new_var;
    s32 new_var2;
    func_8003DB78("TARGET REF");
    D_800D86FC = (new_var2 = func_8003D8F4(new_var = 0x6C0, 1, 4));
}

extern s32 D_800D9C78;
extern s32 D_800D9C7C;
void func_800B56FC(void) {
    D_800D9C78 = 0;
    D_800D9C7C = 0;
}

void func_800B5710(void) {
    D_800D9C78 = (D_800D9C78 + 1) & 3;
}

typedef struct { s32 w[12]; } S572C;
extern u8 *D_800D9BE0[];
void func_800B572C(void) {
    s32 i = 0;
    u8 *p;
    while ((p = func_800309D0(i))) {
        ((S572C *)D_800D86FC)[D_800D9C7C * 9 + i] = *(S572C *)p;
        D_800D9BE0[D_800D9C7C * 9 + i] = p;
        i++;
    }
    D_800D9C70 = 0;
    D_800D9B48[D_800D9C7C] = i;
    D_800D9C7C = (D_800D9C7C + 1) & 3;
}

extern s32 D_800D86FC;
void func_8003D504(s32);
void func_800B582C(void) {
    if (D_800D86FC) {
        func_8003D504(D_800D86FC);
        D_800D86FC = 0;
    }
}

typedef struct { s32 w0; void *w4; } Rq_h5864;
typedef struct { u8 p[0x18]; u16 h18; } Ac_h5864;
extern s16 *func_80030968_h5864() asm("func_80030968");
extern void func_8004582C_h5864(s32) asm("func_8004582C");
extern Ac_h5864 *func_8003099C_h5864(s32) asm("func_8003099C");
extern void func_80029DD8_h5864() asm("func_80029DD8");
extern void *D_800A32D4_h5864 asm("D_800A32D4");
extern s32 D_800D9BD8_h5864 asm("D_800D9BD8");
extern s32 func_80044924_h5864(s32) asm("func_80044924");
extern void func_80044A88_h5864(s32) asm("func_80044A88");
extern void func_8003DB78_h5864(char *) asm("func_8003DB78");
extern void *func_8003D8F4_h5864(s32, s32, s32) asm("func_8003D8F4");
extern Rq_h5864 D_800D9B58_h5864[] asm("D_800D9B58");
extern u8 D_8006B238_h5864 asm("D_8006B238");
extern void func_800B56BC_h5864() asm("func_800B56BC");
extern void func_800B56FC_h5864() asm("func_800B56FC");
extern void func_800B572C_h5864() asm("func_800B572C");
extern s32 D_800D9C74_h5864 asm("D_800D9C74");
extern void func_80046698_h5864(Rq_h5864 *, s32) asm("func_80046698");
void func_800B5864(void) {
    s32 i = 0;
    s16 *t = func_80030968_h5864();
    Ac_h5864 *ac;
    s32 n, a;
    void *p;

    if (t != 0) {
        switch (*t) {
        case 1:
            func_8004582C_h5864(0xF);
            ac = func_8003099C_h5864(0);
            if (ac == 0) {
                func_80029DD8_h5864("Kz_ActionRead()\012  GET_CASTER\202\305NULL\202\252\225\324\202\263\202\352\202\334\202\265\202\275\201B\012");
            }
            if (D_800A32D4_h5864 != 0) {
                func_80029DD8_h5864("Kz_ActionRead()\012  \202\334\202\276\201A\215U\214\202\227p\203\212\203\134\201[\203X\202\252\211\360\225\372\202\263\202\352\202\304\202\334\202\271\202\361\201B\012");
            }
            i = 1;
            n = (ac->h18 & 0x7FFF) + 2;
            D_800D9BD8_h5864 = n;
            a = func_80044924_h5864(n);
            func_80044A88_h5864(n);
            func_8003DB78_h5864("ATTACK RES");
            p = func_8003D8F4_h5864(a, 1, 4);
            D_800D9B58_h5864[0].w0 = n;
            D_800D9B58_h5864[0].w4 = p;
            D_800A32D4_h5864 = p;
            D_8006B238_h5864 = 1;
            func_800B56BC_h5864();
            func_800B56FC_h5864();
            func_800B572C_h5864();
            D_800D9C74_h5864 = 0;
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        default:
            func_80029DD8_h5864("Kz_ActionRead()\012  GET_ACTION\202\305\222\350\213`\202\263\202\352\202\304\202\310\202\242\203R\201[\203h\202\360\225\324\202\263\202\352\202\334\202\265\202\275\201B\012");
            break;
        }
        D_800D9B58_h5864[i].w0 = 0;
        D_800D9B58_h5864[i].w4 = 0;
        func_80046698_h5864(D_800D9B58_h5864, 0);
    }
}

void func_8009B0D8(void *, s32, s32);
void func_8009B1A0(void *);
extern s32 D_800A32E0;
void func_800B59D0(void) {
    s32 i = 0;
    void **r;
    while ((r = func_8003099C(i)) != 0) {
        func_8009B0D8(*r, 2, i++);
        D_800A32E0 = 1;
    }
    i = 0;
    while ((r = func_80030934(i)) != 0) {
        if (*r) {
            func_8009B1A0(*r);
        }
        i++;
    }
}

void **func_8003099C(s32);
void func_8009B0D8(void *, s32, s32);
extern s32 D_800A32F4;
extern s32 D_800A32DC;
extern s32 D_800A32E0;
void func_800B5A64(void) {
    s32 i = 0;
    void **r;
    while ((r = func_8003099C(i)) != 0) {
        func_8009B0D8(*r, 3, i++);
        D_800A32E0 = 2;
    }
    D_800A32F4 = 0;
    D_800A32DC = 0;
}

s32 func_800B5AD4(s32 x) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (x & 1) {
            return i;
        }
        x >>= 1;
    }
}

typedef struct { u8 p[0x14]; u32 w14; u8 p1[0x17]; u8 b2F; } Ac_h5AFC;
extern s16 D_800D9BD8_h5AFC asm("D_800D9BD8");
extern void func_80029CEC_h5AFC(void *, s32, s32) asm("func_80029CEC");
extern void func_80041AEC_h5AFC(void *) asm("func_80041AEC");
extern void func_80042004_h5AFC(void *) asm("func_80042004");
extern void func_80041FD4_h5AFC(void *) asm("func_80041FD4");
extern void func_80042214_h5AFC(void *) asm("func_80042214");
extern u8 D_8006B3F4_h5AFC asm("D_8006B3F4");
extern u8 D_803507C0_h5AFC asm("D_803507C0");
extern Ac_h5AFC *func_8003099C_h5AFC(s32) asm("func_8003099C");
extern void func_80029DD8_h5AFC() asm("func_80029DD8");
extern s32 func_800B5AD4_h5AFC(u8) asm("func_800B5AD4");
extern void *func_80041F0C_h5AFC(s32, s32) asm("func_80041F0C");
extern void *func_80041F6C_h5AFC(void *) asm("func_80041F6C");
extern void *func_80033974_h5AFC(void *, s32) asm("func_80033974");
extern void *D_800D86F8_h5AFC asm("D_800D86F8");
extern void func_8002FE30_h5AFC() asm("func_8002FE30");
void func_800B5AFC(void *p) {
    Ac_h5AFC *ac;
    void *e;

    func_80029CEC_h5AFC(p, 0xF, D_800D9BD8_h5AFC);
    func_80041AEC_h5AFC(p);
    if (D_8006B3F4_h5AFC == 0 || D_803507C0_h5AFC != 0) {
        func_80042004_h5AFC(p);
    } else {
        s32 t = D_8006B3F4_h5AFC;

        D_8006B3F4_h5AFC = 0;
        func_80042004_h5AFC(p);
        D_8006B3F4_h5AFC = t;
    }
    func_80041FD4_h5AFC(p);
    func_80042214_h5AFC(p);
    ac = func_8003099C_h5AFC(0);
    if (ac == 0) {
        func_80029DD8_h5AFC("Kz_resourceOpenExec()\012  GET_CASTER\202\305NULL\202\252\225\324\202\263\202\352\202\334\202\265\202\275\201B\012");
    }
    if ((ac->w14 >> 11) & 1) {
        e = func_80041F0C_h5AFC(0x25, ((func_800B5AD4_h5AFC(ac->b2F) + 0x30) << 24) | 0x5F736D);
        if (e != 0) {
            D_800D86F8_h5AFC = func_80033974_h5AFC(func_80041F6C_h5AFC(e), 1);
            func_80041AEC_h5AFC(D_800D86F8_h5AFC);
            if (D_8006B3F4_h5AFC == 0 || D_803507C0_h5AFC != 0) {
                func_80042004_h5AFC(D_800D86F8_h5AFC);
            } else {
                s32 t = D_8006B3F4_h5AFC;

                D_8006B3F4_h5AFC = 0;
                func_80042004_h5AFC(D_800D86F8_h5AFC);
                D_8006B3F4_h5AFC = t;
            }
            func_80041FD4_h5AFC(D_800D86F8_h5AFC);
            func_80042214_h5AFC(D_800D86F8_h5AFC);
        } else {
            func_8002FE30_h5AFC("Kz_resourceOpenExec(): err000\n");
        }
    }
}

typedef struct { u8 p[0xC]; s32 wC; } Mo_hq9;
typedef struct { Mo_hq9 *w0; u8 p[8]; s16 hC; u8 p1[0x20]; u8 b2E; } Ac_hq9;
typedef struct { u8 p[8]; u32 w8; } Sc_hq9;
typedef struct { s32 w0; u32 w4; } El_hq9;
extern void func_800B5C9C_h5C9C(void) asm("func_800B5C9C");
extern s16 *func_80030968_hq9(void) asm("func_80030968");
extern Ac_hq9 *func_8003099C_hq9(s32) asm("func_8003099C");
extern void func_80029DD8_hq9() asm("func_80029DD8");
extern Sc_hq9 *D_800A32D4_hq9 asm("D_800A32D4");
extern void func_800B5AFC_hq9(Sc_hq9 *) asm("func_800B5AFC");
extern El_hq9 *func_8004227C_hq9(s32, s32, s32) asm("func_8004227C");
extern s32 func_80041F6C_hq9(El_hq9 *) asm("func_80041F6C");
extern void func_800977C4_hq9(Mo_hq9 *, s32) asm("func_800977C4");
extern El_hq9 *func_800422E8_hq9(El_hq9 *, s32, s32, s32) asm("func_800422E8");
extern void func_80041EAC_hq9(El_hq9 *, s32) asm("func_80041EAC");
extern void func_800B4058_hq9(s32) asm("func_800B4058");
extern void func_800B417C_hq9(void) asm("func_800B417C");
extern s32 D_800D9C74_hq9 asm("D_800D9C74");
extern s32 D_8006B1F8_hq9 asm("D_8006B1F8");
extern void func_8009B098_hq9(Mo_hq9 *, s32) asm("func_8009B098");
extern Mo_hq9 **func_800309D0_hq9(s32) asm("func_800309D0");
extern void func_800B572C_hq9(void) asm("func_800B572C");
extern void func_800308F8_hq9(void *) asm("func_800308F8");
extern void func_800B6194_hq9(void) asm("func_800B6194");
extern void func_8009B0D8_hq9(Mo_hq9 *, s32, s32) asm("func_8009B0D8");
extern void func_8002B41C_hq9(void) asm("func_8002B41C");
extern s32 D_800A32CC_hq9 asm("D_800A32CC");
void func_800B5C9C_h5C9C(void) {
    s16 *t = func_80030968_hq9();
    Ac_hq9 *a;
    Sc_hq9 *s;
    Mo_hq9 *m;
    El_hq9 *p;
    s32 h, c, n, k;
    u32 t1, t2, t3;
    s32 w;
    Mo_hq9 **q;

    if (t == 0) return;
    switch (*t) {
    case 0:
        break;
    case 1:
        a = func_8003099C_hq9(0);
        if (a == 0) func_80029DD8_hq9("Kz_ActionStart()\n  GET_CASTER\202\305NULL\202\252\225\324\202\263\202\352\202\334\202\265\202\275\201B\n");
        m = a->w0;
        s = D_800A32D4_hq9;
        if (s == 0) func_80029DD8_hq9("Kz_ActionStart()\n  \215U\214\202\227p\203\212\203\134\201[\203X\202\252\223\307\202\335\215\236\202\334\202\352\202\304\202\334\202\271\202\361\201B\n");
        if ((s->w8 & 0x3F) == 0) {
            func_800B5AFC_hq9(s);
            p = func_8004227C_hq9(0x19, 0x307461, s->w8 & 0x3F);
            if (p == 0) func_80029DD8_hq9("Kz_ActionStart()\n  \215U\214\202\227p\203\202\201[\203V\203\207\203\223\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n");
            w = func_80041F6C_hq9(p);
            m->wC = w;
            func_800977C4_hq9(m, w);
            t1 = 0x7300;
            t2 = 0x6D00;
            t3 = 0x6C00;
            p = 0;
            c = a->b2E + 0x30;
            while ((p = func_800422E8_hq9(p, 0xA, 0, s->w8 & 0x3F)) != 0) {
                w = p->w4;
                if ((w & 0xFF) == c && ((w & 0xFF00) == t1 || (w & 0xFF00) == t2 || (w & 0xFF00) == t3)) {
{
k = p->w4 & ~0xFF;
func_80041EAC_hq9(p, k | 0x5F);
}
                }
            }
            do {
                n = 0;
                p = 0;
                while ((p = func_800422E8_hq9(p, 0x16, 0, s->w8 & 0x3F)) != 0) {
                    w = p->w4;
                if ((w & 0xFF) == c && ((w & 0xFF00) == t1 || (w & 0xFF00) == t2 || (w & 0xFF00) == t3)) {
                        {
k = p->w4 & ~0xFF;
func_80041EAC_hq9(p, k | 0x5F);
n++;
}
                    }
                }
                if (c == 0x30) break;
                c--;
            } while (n == 0);
            func_800B4058_hq9(1);
            func_800B417C_hq9();
        }
        if (D_800D9C74_hq9) {
            D_8006B1F8_hq9 = D_800D9C74_hq9;
            D_800D9C74_hq9 = 0;
        }
        p = func_8004227C_hq9(0x1A, 0x6B7461, s->w8 & 0x3F);
        if (p == 0) func_80029DD8_hq9("Kz_ActionStart()\n  \215U\214\202\227p\203V\201[\203P\203\223\203X\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n");
        h = func_80041F6C_hq9(p);
        func_8009B098_hq9(m, h);
        n = 0;
        while ((q = func_800309D0_hq9(n)) != 0) {
            if (*q) func_8009B098_hq9(*q, h);
            n++;
        }
        func_800B572C_hq9();
        if (D_800D9C74_hq9 == 0) D_800D9C74_hq9 = D_8006B1F8_hq9;
        func_800308F8_hq9(func_800B6194_hq9);
        w = a->hC;
        func_8009B0D8_hq9(a->w0, w, 0);
        func_8002B41C_hq9();
        D_800A32CC_hq9 ^= 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    default:
        func_80029DD8_hq9("Kz_ActionStart()\n  GET_ACTION\202\305\222\350\213`\202\263\202\352\202\304\202\310\202\242\203R\201[\203h\202\360\225\324\202\263\202\352\202\334\202\265\202\275\201B\n");
        break;
    }
}

void func_8009B1A0(void *);
void func_800B600C(void) {
    s32 i = 0;
    void **r;
    while ((r = func_8003099C(i)) != 0) {
        i++;
        func_8009B0D8(*r, 5, 0);
    }
    i = 0;
    while ((r = func_80030934(i)) != 0) {
        if (*r) {
            func_8009B1A0(*r);
        }
        i++;
    }
}

void func_80097800(u8 *);
extern u8 D_800DDAA8;
extern s32 D_800D86F8;
extern u8 D_8006B238;
extern s32 D_800D9C74;
extern s32 D_8006B1F8;
void func_800B6088(void) {
    s32 i = 0;
    u8 **o;
    while ((o = func_8003099C_(i++))) {
        u8 *s = *o;
        if (D_800A32D4) {
            if (!D_800DDAA8 && (*(s32 *)(D_800A32D4 + 8) & 0x3F)) {
                func_80041C0C((s32)D_800A32D4);
                func_80097800(s);
            }
            func_8003D504((s32)D_800A32D4);
            D_800A32D4 = 0;
        }
    }
    D_8006B238 = 0;
    if (D_800D86F8) {
        func_80041C0C(D_800D86F8);
        func_8003D504(D_800D86F8);
        D_800D86F8 = 0;
    }
    func_800B409C();
    func_800B582C();
    if (D_800D9C74) {
        D_8006B1F8 = D_800D9C74;
        D_800D9C74 = 0;
    }
}

extern s32 D_800D9C70;
void func_800B6188(void) {
    D_800D9C70 = 0;
}

u8 *func_800B6194(s32 a0) {
    s32 *t = D_800D9B48;
    s32 k = D_800D9C78;
    if (a0 < t[k]) {
        return (u8 *)D_800D86FC + (k * 9 + a0) * 0x30;
    }
    return 0;
}

#define gte_SetRotMatrix_h61EC(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h61EC(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s32 w0; u8 p0[0x7A]; u16 h7E; } Kz_h61EC;
typedef struct { s16 x, y, z, w; } Sv_h61EC;
typedef struct { s32 x, y, z, w; } V4_h61EC;
extern s32 D_800A123C_h61EC asm("D_800A123C");
extern s32 D_800A126C_h61EC asm("D_800A126C");
extern s32 D_800A1270_h61EC asm("D_800A1270");
extern s32 D_800A1240_h61EC asm("D_800A1240");
extern s32 D_800A1224_h61EC asm("D_800A1224");
extern s32 D_800A122C_h61EC asm("D_800A122C");
extern void func_8009789C_h61EC(Kz_h61EC *, s32, V4_h61EC *) asm("func_8009789C");
extern void func_80021C38_h61EC(Sv_h61EC *, s32) asm("func_80021C38");
extern s32 func_8009580C_h61EC(s32) asm("func_8009580C");
extern void func_80020E94_h61EC(Kz_h61EC *, s32, s32) asm("func_80020E94");
extern void func_80098BFC_h61EC(Kz_h61EC *, s32 *) asm("func_80098BFC");
extern void func_80097918_h61EC(Kz_h61EC *, void *, void *) asm("func_80097918");
extern void *D_800A1274_h61EC asm("D_800A1274");
extern void func_800B63B4_h61EC(Kz_h61EC *, s32) asm("func_800B63B4");
extern void func_800AB82C_h61EC(Kz_h61EC *, s32) asm("func_800AB82C");

void func_800B61EC(Kz_h61EC *k, s32 ot) {
    V4_h61EC v;
    Sv_h61EC s;
    s32 i, n;
    u8 f;

    if (!(k->h7E & 1)) {
    D_800A1270_h61EC = D_800A126C_h61EC = D_800A123C_h61EC;
    D_800A122C_h61EC = D_800A1224_h61EC = D_800A1240_h61EC;
        func_8009789C_h61EC(k, 9, &v);
        s.x = v.x;
        s.y = v.y;
        s.z = v.z;
        func_80021C38_h61EC(&s, 0);
        if (k->h7E & 0x160) {
            func_80020E94_h61EC(k, D_800A1270_h61EC, D_800A122C_h61EC);
        } else {
            n = func_8009580C_h61EC(k->w0);
            for (i = 0, f = 0; i < n; i++) {
                f |= ((u8 *)k)[i * 4 + 0x37];
            }
            if (f & 0x60) {
                func_80020E94_h61EC(k, D_800A1270_h61EC, D_800A122C_h61EC);
            } else {
                func_80098BFC_h61EC(k, &D_800A1270_h61EC);
            }
        }
        func_80097918_h61EC(k, (u8 *)k + 0x1E4, (u8 *)k + 0x1EC);
        gte_SetRotMatrix_h61EC(D_800A1274_h61EC);
        gte_SetTransMatrix_h61EC(D_800A1274_h61EC);
        func_800B63B4_h61EC(k, ot);
        if (k->h7E & 0x200) {
            func_800AB82C_h61EC(k, ot);
        }
    }
}

typedef struct { u8 r, g, b, f; } C4_h63B4;
typedef struct { s32 *w0, *w4; } In_h63B4;
typedef struct { In_h63B4 *w0; u8 p[0x28]; u8 b2C, b2D, b2E, b2F; u8 p1[4]; C4_h63B4 c34[0x10]; u16 h74; u8 p2[8]; u16 h7E; } Mo_h63B4;
extern void func_800B63B4_h63B4(Mo_h63B4 *, s32) asm("func_800B63B4");
extern s32 func_8009583C_h63B4(Mo_h63B4 *, s32, s32 **) asm("func_8009583C");
extern C4_h63B4 D_800A1244_h63B4 asm("D_800A1244");
extern u16 D_800A1228_h63B4 asm("D_800A1228");
extern u32 D_1F800014_h63B4 asm("D_1F800014");
extern u32 D_1F80000C_h63B4 asm("D_1F80000C");
extern void func_800205B0_h63B4(Mo_h63B4 *, s32, s32, s32) asm("func_800205B0");
extern void func_800B6940_h63B4(Mo_h63B4 *, s32, s32, s32) asm("func_800B6940");
extern void func_800B66C4_h63B4(Mo_h63B4 *, s32, s32, s32) asm("func_800B66C4");
extern void func_8002096C_h63B4(Mo_h63B4 *, s32, s32, s32) asm("func_8002096C");
extern void func_800B6EDC_h63B4(Mo_h63B4 *, s32, s32, s32) asm("func_800B6EDC");
extern void func_800B6BE4_h63B4(Mo_h63B4 *, s32, s32, s32) asm("func_800B6BE4");
void func_800B63B4_h63B4(Mo_h63B4 *a, s32 b) {
    C4_h63B4 c;
    s32 pad;
    s32 *q;
    s32 i, n, w, e, m;

    for (i = *a->w0->w4 - 1; i >= 0; i--) {
        func_8009583C_h63B4(a, i, &q);
        n = *q++;
        c = a->c34[i];
        D_800A1244_h63B4.r = a->b2C * c.r / 128;
        D_800A1244_h63B4.g = a->b2D * c.g / 128;
        D_800A1244_h63B4.b = a->b2E * c.b / 128;
        D_800A1244_h63B4.f = (c.f | a->h7E) & 2;
        if (a->h7E & 2) {
            D_800A1228_h63B4 = a->h74;
        } else {
            D_800A1228_h63B4 = (a->h74 & 0xFF9F) | ((c.f & 0xC) << 3);
        }
        if (!(c.f & 1)) {
            do {
                w = *q++;
                e = *q++;
                m = w >> 16;
                w &= 0xFFFF;
                D_800A1244_h63B4.f = (c.f | a->h7E) & 2;
                switch (w) {
                case 0x24:
                    if ((a->h7E & 0x160) || (c.f & 0x60)) {
                        D_800A1244_h63B4.f = c.f;
                        func_800205B0_h63B4(a, e, m, b);
                    } else if (D_1F800014_h63B4 + m * 32 < D_1F80000C_h63B4) {
                        if (c.f & 0x10) {
                            func_800B6940_h63B4(a, e, m, b);
                        } else {
                            func_800B66C4_h63B4(a, e, m, b);
                        }
                    }
                    break;
                case 0x2C:
                    if ((a->h7E & 0x160) || (c.f & 0x60)) {
                        D_800A1244_h63B4.f = c.f;
                        func_8002096C_h63B4(a, e, m, b);
                    } else if (D_1F800014_h63B4 + m * 40 < D_1F80000C_h63B4) {
                        if (c.f & 0x10) {
                            func_800B6EDC_h63B4(a, e, m, b);
                        } else {
                            func_800B6BE4_h63B4(a, e, m, b);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800B3E58", func_800B66C4);

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800B3E58", func_800B6940);

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800B3E58", func_800B6BE4);

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800B3E58", func_800B6EDC);

typedef struct { u8 p[0x16C]; s16 h16C; u8 p1[0x42]; s32 w1B0; u8 p2[0x284]; } Cb_h7210;
typedef struct { u8 p[0x839]; u8 b839; } Bt_h7210;
extern Cb_h7210 D_800DB078_h7210[] asm("D_800DB078");
extern Bt_h7210 *D_800DDB30_h7210 asm("D_800DDB30");
extern u16 D_800DDF40_h7210 asm("D_800DDF40");
extern u16 func_800BC594_h7210(u16, u8) asm("func_800BC594");
/* 1 when every fighter still in play is ready. */
s32 func_800B7210(void) {
    s32 r = 1;
    s32 i;

    for (i = 0; i < 9; i++) {
        if (func_800BC594_h7210(D_800DDF40_h7210, i)) {
            u8 a = 1;

            if (i < 3 && D_800DDB30_h7210->b839 == 0) {
                u32 t = D_800DB078_h7210[i].w1B0 & 0x100000;

                a = 0 < t;
            }
            if (a && D_800DB078_h7210[i].h16C == 0) {
                r = 0;
                break;
            }
        }
    }
    return r;
}

extern u8 D_800DB032;
void func_800BF660(s32);
void func_800B72D8(s32 a0, u8 a1) {
    S800DB078 *t;
    S800DB078 *e;
    if (a1) D_800DB032 = 4;
    t = D_800DB078;
    e = &t[a0];
    e->wB0 &= 0x9FFFFFFF;
    e->w1B0 &= 0x9FFFFFFF;
    D_800DDD38[a0].w20 &= 0x9FFFFFFF;
    func_8009B0D8(e->p190, 1, 0);
    func_800BF660(1);
    e->b1CF = 0;
}

typedef struct { u8 p[0x6B]; u8 b6B; u8 p6[0x26]; u16 h92; u8 p7[0x52]; u8 bE6; u8 p8[8]; u8 bEF; u8 p9[8]; u16 hF8; u8 bFA; u8 pa[5]; u8 b100, b101; u8 p0[0x10]; u8 b112, b113, b114, b115; s16 h116; u8 b118; u8 p1[5]; u8 b11E, b11F; u16 h120; u8 p2[0x1C]; s16 h13E; } Cc_h738C;
typedef struct { u8 p[0x19E]; s16 h19E; u8 p0[0x2F]; u8 b1CF; u8 p1[0x185]; u8 b355, b356; u8 p2[0xDD]; u8 b434; u8 p3[3]; } Bt_h738C;
typedef struct { u8 p[0xC]; u16 hC; u8 p0[6]; u32 f0 : 3, f3 : 1, f4 : 28; u8 p1[0x18]; } Dc_h738C;
typedef struct { u16 h0, h2; } Hh_h738C;
typedef struct { u8 p[0x84]; u16 h84[0x10]; u16 hA4, hA6, hA8; u8 p0[0x2A]; u16 hD4; u8 p1[6]; u16 hDC; u8 p2[2]; u16 hE0; } Re_h738C;
typedef struct { u8 p[4]; u8 b4; } Sk_h738C;
extern void func_800B738C_h738C(void) asm("func_800B738C");
extern Cc_h738C D_800DAF20_h738C asm("D_800DAF20");
extern Bt_h738C D_800DB078_h738C[] asm("D_800DB078");
extern Dc_h738C D_800DDD38_h738C[] asm("D_800DDD38");
extern Hh_h738C D_800DDEF8_h738C[] asm("D_800DDEF8");
extern Hh_h738C D_800DA61C_h738C asm("D_800DA61C");
extern u8 D_800DA5F0_h738C asm("D_800DA5F0");
extern u8 D_800D9048_h738C asm("D_800D9048");
extern u8 D_800DABE0_h738C asm("D_800DABE0");
extern u8 D_8006EB5C_h738C asm("D_8006EB5C");
extern Re_h738C *D_800DDB30_h738C asm("D_800DDB30");
extern Sk_h738C *D_800DDC28_h738C asm("D_800DDC28");
extern s32 func_80044DD4_h738C(void) asm("func_80044DD4");
extern void func_800C8144_h738C(void) asm("func_800C8144");
extern void func_800BB320_h738C(s32, s32, u8, s32) asm("func_800BB320");
extern u16 func_800BC54C_h738C(u8) asm("func_800BC54C");
extern void func_800C87C0_h738C(void) asm("func_800C87C0");
extern void func_800C8A5C_h738C(u16, u16) asm("func_800C8A5C");
extern void func_800C8190_h738C(void) asm("func_800C8190");
extern void func_800BEEEC_h738C(s32) asm("func_800BEEEC");
extern void func_800BF578_h738C(u8) asm("func_800BF578");
extern void func_800BA54C_h738C(u8, u8) asm("func_800BA54C");
extern void func_800B72D8_h738C(u8, u8) asm("func_800B72D8");
extern void func_800D1E88_h738C(void) asm("func_800D1E88");
extern void func_8002B34C_h738C(void) asm("func_8002B34C");
extern void func_800C81B0_h738C(void) asm("func_800C81B0");
#define C D_800DAF20_h738C
#define B D_800DB078_h738C[C.b101]
void func_800B738C_h738C(void) {
    s16 d;
    s32 k, i;

    Bt_h738C *b;
    s32 u;
    u8 t;

    if (C.b100 == 0 || func_80044DD4_h738C() != 0) {
        return;
    }
    b = D_800DB078_h738C;
    if (C.h116 < 0 || C.b115 == 0) {
        return;
    }
    if (C.b118 == 0) {
        C.b112 = 5;
        func_800C8144_h738C();
        k = D_800DDEF8_h738C[0].h0 & 0x7FFF;
        switch (k) {
        case 0:
            C.b11E = 0;
u = C.b11F = D_800DDEF8_h738C[0].h2;
D_800DA61C_h738C.h0 = 1;
D_800DA61C_h738C.h2 = u;
if (u == 2) {
                if (b[C.b101].b355 & 0x80) {
                    func_800BB320_h738C(0x90, 1, b[C.b101].b434, 0);
                    func_800C8A5C_h738C(func_800BC54C_h738C(C.b101), C.hF8);
                }
            } else {
                func_800C87C0_h738C();
                func_800BB320_h738C(0x80, 1, b[C.b101].b434, 0);
                func_800C8A5C_h738C(func_800BC54C_h738C(C.b101), func_800BC54C_h738C(C.bFA));
            }
            C.h120 = B.b356;
            d = (D_800DDEF8_h738C[0].h2 + 1) * 10;
            if (C.h13E != 0) {
                C.h13E = 0;
            }
            break;
        case 1:
            if (C.bFA >= 3) {
                b[C.b101].b434 = C.bFA;
            }
            if (C.b6B == C.bE6) {
                func_800C8190_h738C();
            }
            C.b11E = k;
            D_800DA61C_h738C.h0 = 2;
            D_800DDD38_h738C[C.b101].hC = 5;
            C.b11F = 0;
            C.h120 = C.h92 = D_800DDEF8_h738C[0].h2;
            if (C.h92 != 0xEE) {
                D_800DA61C_h738C.h2 = 0;
            }
            func_800BEEEC_h738C(1);
            func_800BEEEC_h738C(1);
            D_800D9048_h738C = k;
            func_800BF578_h738C(D_800DA5F0_h738C);
            func_800BEEEC_h738C(1);
            d = 0;
            D_800D9048_h738C = k;
            func_800BF578_h738C(D_800DA5F0_h738C);
            D_800DABE0_h738C = k;
            func_800BA54C_h738C(C.b101, C.bEF);
            break;
        }
        if (B.h19E - d >= 0) {
            C.b115 = 0;
            if (B.b1CF != 0) {
                func_800B72D8_h738C(C.b101, 0);
            }
            func_800D1E88_h738C();
            D_800DDD38_h738C[C.b101].f3 = D_8006EB5C_h738C;
            D_800DDB30_h738C->hE0 = 1;
            func_8002B34C_h738C();
            D_800DDB30_h738C->hD4 = C.b101;
            D_800DDB30_h738C->hA4 = D_800DDB30_h738C->h84[C.b101 * 3 + 0x13] = D_800DDEF8_h738C[0].h0 & 0x7FFF;
            D_800DDB30_h738C->hA6 = D_800DDB30_h738C->h84[C.b101 * 3 + 0x14] = D_800DDEF8_h738C[0].h2;
            D_800DDB30_h738C->hA8 = D_800DDB30_h738C->h84[C.b101 * 3 + 0x15] = C.hF8;
            if (D_800DDEF8_h738C[0].h0 & 0x7FFF) {
                D_800DDB30_h738C->hDC = D_800DDC28_h738C->b4 & 0x10;
            } else {
                D_800DDB30_h738C->hDC = 0;
            }
            func_800C81B0_h738C();
        }
    }
    if (C.h116 >= 0) {
        C.h116--;
        for (i = 0; i < 0xF; i++) {
            D_800DDEF8_h738C[i].h0 = D_800DDEF8_h738C[i + 1].h0;
            D_800DDEF8_h738C[i].h2 = D_800DDEF8_h738C[i + 1].h2;
        }
    }
}

typedef struct {
    u8 p0[0x6B]; u8 b6B; u8 p1[0x15]; u8 b81; u8 p2[2]; s32 w84; u8 p3[0xA]; u16 h92; u8 p4[0x52]; u8 bE6, bE7, bE8, bE9; u8 p5[5]; u8 bEF[0x11];
    u8 b100; u8 p6[0x11]; u8 b112; u8 p7[2]; u8 b115; u8 p8[2]; u8 b118; u8 p9; u8 b11A, b11B; u8 pA[2]; u8 b11E, b11F; u16 h120; u8 pB; u8 b123; u8 pC[0x16]; u8 b13A; u8 pD[3]; s16 h13E; u8 pE[0xC]; s16 h14C;
} Ga_h7898;
typedef struct { u16 h0, h2; u8 b4, b5, b6, b7; } El_h7898;
typedef struct { El_h7898 e[5]; } Row_h7898;
typedef struct { u8 p[0xA4]; u16 hA4, hA6; u8 p1[0x38]; u16 hE0; u8 p2[0x5D2]; Row_h7898 r[9]; s16 h81C[9]; u8 p3; u8 b82F, b830; } Pp_h7898;
typedef struct { u8 p[0xA6]; u16 hA6; } Mo_h7898;
typedef struct { u8 b0, b1; u8 p[0x2C]; u8 b2E; u8 p1[0x13D]; u16 h16C; u8 p2[0x22]; Mo_h7898 *w190; u8 p3[0xA]; s16 h19E; u8 p4[0x1F]; u8 b1BF; u8 p5[0xF]; u8 b1CF; u8 p6[0x186]; u8 b356; u8 p7[0xE1]; } Ss_h7898;
typedef struct { u8 p[0xC]; u16 hC, hE; u8 p1[4]; u32 f0 : 3, f3 : 1, f4 : 28; u8 p2[0x18]; } Tt_h7898;
typedef struct { s32 w0; u8 b4, b5, b6, b7; u8 p[0x24]; } Qq_h7898;
extern Ga_h7898 D_800DAF20_h7898 asm("D_800DAF20");
extern s32 D_800A32E0_h7898 asm("D_800A32E0");
extern u8 D_800D8C57_h7898 asm("D_800D8C57");
extern void func_800C85DC_h7898(void) asm("func_800C85DC");
extern s32 func_80044DD4_h7898(void) asm("func_80044DD4");
extern Pp_h7898 *D_800DDB30_h7898 asm("D_800DDB30");
extern Ss_h7898 D_800DB078_h7898[] asm("D_800DB078");
extern Tt_h7898 D_800DDD38_h7898[] asm("D_800DDD38");
extern void func_800C8190_h7898(void) asm("func_800C8190");
extern void func_800C8800_h7898(s32) asm("func_800C8800");
extern u16 func_800BC54C_h7898(u8) asm("func_800BC54C");
extern void func_800C8A5C_h7898(u16, u16) asm("func_800C8A5C");
extern void func_800C8144_h7898(void) asm("func_800C8144");
extern void func_800B72D8_h7898(s32, u8) asm("func_800B72D8");
extern s16 D_800DA61C_h7898[] asm("D_800DA61C");
extern void func_800BA54C_h7898(u8, u8) asm("func_800BA54C");
extern u8 D_8006EB5C_h7898 asm("D_8006EB5C");
extern s32 func_80019690_h7898(s32, s32) asm("func_80019690");
extern void func_800329B8_h7898(s32) asm("func_800329B8");
extern void func_800B5864_h7898(void) asm("func_800B5864");
extern void func_800B59D0_h7898(void) asm("func_800B59D0");
extern u8 D_800D8C56_h7898 asm("D_800D8C56");
extern u8 D_800D8C58_h7898 asm("D_800D8C58");
extern Qq_h7898 *D_800DDEF0_h7898 asm("D_800DDEF0");
extern u8 D_800D8C55_h7898 asm("D_800D8C55");
extern void func_800BEEEC_h7898(s32) asm("func_800BEEEC");
extern u8 D_800D9048_h7898 asm("D_800D9048");
extern void func_800BF578_h7898(s32) asm("func_800BF578");
extern u8 D_800DABE0_h7898 asm("D_800DABE0");
extern void func_800D06A8_h7898(s32) asm("func_800D06A8");
extern void func_800D1E88_h7898(void) asm("func_800D1E88");
extern void func_8002B34C_h7898() asm("func_8002B34C");
extern void memmove_h7898(void *, void *, s32) asm("memmove");
extern void func_800C8644_h7898(s32, s32) asm("func_800C8644");
extern s32 func_800B7210_h7898(void) asm("func_800B7210");
void func_800B7898(void) {
    u8 ok = 1;
    u8 end = 0;
    s32 i, j, v;

    if (D_800DAF20_h7898.b100 == 0 || D_800A32E0_h7898 != 0) {
        return;
    }
    if (D_800D8C57_h7898 != 0) {
        func_800C85DC_h7898();
        D_800D8C57_h7898 = 0;
        return;
    }
    if (func_80044DD4_h7898() != 0) {
        return;
    }
    for (i = 0; i < 9; i++) {
        v = D_800DDB30_h7898->h81C[i];
        if (v >= 0) {
            D_800DAF20_h7898.b11A = i;
            if (D_800DAF20_h7898.b115 == 0) {
                return;
            }
            if (D_800DAF20_h7898.b6B != 0 && D_800DAF20_h7898.b6B != D_800DAF20_h7898.bE6) {
                return;
            }
            func_800C8190_h7898();
            D_800DAF20_h7898.b112 = 5;
            func_800C8800_h7898(0);
            func_800C8A5C_h7898(func_800BC54C_h7898(i), D_800DDB30_h7898->r[i].e[0].h0);
            func_800C8144_h7898();
            switch (D_800DDB30_h7898->r[i].e[0].b5) {
            case 2:
            case 3:
                if (D_800DB078_h7898[i].b1CF != 0) {
                    func_800B72D8_h7898(i, 1);
                }
                D_800DDB30_h7898->b82F = 2;
                D_800DDD38_h7898[i].hC = D_800DDB30_h7898->r[i].e[0].b7;
                D_800DA61C_h7898[0] = 1;
                func_800C85DC_h7898();
                func_800BA54C_h7898(i, D_800DAF20_h7898.bEF[0]);
                func_800BA54C_h7898(D_800DAF20_h7898.bEF[0], i);
                func_800329B8_h7898((func_80019690_h7898(D_8006EB5C_h7898 * 2, D_8006EB5C_h7898 * 2 | 1) << 24) + 0x30727061);
                func_800B5864_h7898();
                if (D_800DDB30_h7898->r[i].e[0].b5 == 2) {
                    func_800B59D0_h7898();
                }
                D_800DAF20_h7898.b13A = 1;
                D_800D8C57_h7898 = 1;
                D_800DDB30_h7898->r[i].e[0].b5 = 1;
                ok = 0;
                if (D_800DAF20_h7898.h13E != 0) {
                    D_800DAF20_h7898.h13E = 0;
                }
                break;
            case 1:
                D_800DDB30_h7898->r[i].e[0].b5 = 0;
                break;
            }
            if (!ok) {
                return;
            }
            if (D_800D8C56_h7898 == 0) {
                D_800DAF20_h7898.bE9 = 0;
                D_800DAF20_h7898.w84 = 0;
                D_800D8C58_h7898 = 0;
                switch (D_800DDB30_h7898->r[i].e[0].b4) {
                case 0:
                    D_800DAF20_h7898.b11E = 0;
                    D_800DAF20_h7898.b11F = D_800DDB30_h7898->r[i].e[0].h2;
                    D_800DA61C_h7898[1] = D_800DAF20_h7898.b11F;
                    D_800DDD38_h7898[i].hE = 0;
                    D_800DAF20_h7898.h120 = D_800DB078_h7898[i].b356;
                    D_800DDB30_h7898->hA4 = 0;
                    D_800DDB30_h7898->hA6 = D_800DAF20_h7898.b11F;
                    D_800D8C56_h7898 = 2;
                    break;
                case 1:
                case 2:
                case 3:
                case 6: {
                    Qq_h7898 *q;

                    func_800BA54C_h7898(i, D_800DAF20_h7898.bEF[0]);
                    func_800BA54C_h7898(D_800DAF20_h7898.bEF[0], i);
                    D_800DAF20_h7898.b11E = 1;
                    D_800DA61C_h7898[0] = 2;
                    D_800DAF20_h7898.b11F = 0;
                    D_800DA61C_h7898[1] = 0;
                    D_800DDD38_h7898[i].hC = 5;
                    D_800DAF20_h7898.h120 = D_800DAF20_h7898.h92 = D_800DDB30_h7898->r[i].e[0].h2;
                    D_800DDB30_h7898->b82F = 1;
                    D_800D8C55_h7898 = 1;
                    q = &D_800DDEF0_h7898[D_800DAF20_h7898.h92];
                    if (D_800DAF20_h7898.h92 == 0x150) {
                        q->b5 = (q->b5 & 3) | (D_800DB078_h7898[i].b1 & 0xFC);
                    }
                    D_800DAF20_h7898.b81 = q->b5 >> 2;
                    D_800DAF20_h7898.w84 = q->w0;
                    if (q->b7 == 5) {
                        D_800DAF20_h7898.bE9 = 1;
                    } else {
                        D_800DAF20_h7898.bE9 = 0;
                    }
                    func_800BEEEC_h7898(0);
                    D_800D8C56_h7898 = 1;
                    if (D_800DDB30_h7898->r[i].e[0].b4 == 3) {
                        D_800D8C58_h7898 = 1;
                    }
                    D_800DDB30_h7898->hA4 = 1;
                    D_800DDB30_h7898->hA6 = D_800DAF20_h7898.h92;
                    break;
                }
                case 4:
                case 5:
                    break;
                }
                return;
            } else if (D_800D8C56_h7898 == 1) {
                if (!(D_800DAF20_h7898.w84 & 0x80)) {
                    D_800D9048_h7898 = 1;
                    func_800BEEEC_h7898(0);
                    func_800BF578_h7898(0);
                    D_800DABE0_h7898 = 1;
                }
                D_800D8C56_h7898 = 2;
                return;
            } else {
                u8 k = 1;

                if (D_800D8C58_h7898 == 0) {
                    if (D_800DDB30_h7898->b830 != 0 || (D_800DAF20_h7898.bEF[0] == i && D_800DDB30_h7898->r[i].e[0].b4 == 0)) {
                        k = 0;
                    }
                }
                if (k) {
                    D_800DAF20_h7898.b115 = 0;
                    for (j = 0; D_800DAF20_h7898.bEF[j] != 0xFF; j++) {
                        s32 n = D_800DAF20_h7898.b11B - 1;

                        if (D_800DAF20_h7898.bEF[j] == n || D_800DB078_h7898[n].h19E == 0) {
                            D_800DAF20_h7898.b11B = 0;
                            D_800DAF20_h7898.h14C = 0;
                            func_800D06A8_h7898(1);
                        }
                    }
                    if (D_800DB078_h7898[i].b1CF != 0) {
                        func_800B72D8_h7898(i, 1);
                    }
                    func_800D1E88_h7898();
                    D_800DDD38_h7898[i].f3 = D_8006EB5C_h7898;
                    D_800DDB30_h7898->hE0 = 1;
                    func_8002B34C_h7898();
                    if (D_800DAF20_h7898.bE8 != 2) {
                        if ((D_800DAF20_h7898.w84 & 0x80) || D_800DAF20_h7898.bE9 != 0) {
                            D_800DAF20_h7898.bE8 = 1;
                        }
                    } else {
                        D_800DAF20_h7898.bE8 = 0;
                    }
                }
                if (--D_800DDB30_h7898->h81C[i] < 0) {
                    D_800DDB30_h7898->h81C[i]--;
                }
                for (j = 0; j < 3; j++) {
                    memmove_h7898(&D_800DDB30_h7898->r[i].e[j], &D_800DDB30_h7898->r[i].e[j + 1], 8);
                }
                D_800D8C56_h7898 = 0;
                return;
            }
        } else if (v == -2) {
            s32 n;
            u8 f;

            if (D_800DAF20_h7898.b115 == 0) {
                return;
            }
            D_800DDB30_h7898->b830 = 0;
            n = D_800DDB30_h7898->b82F;
            switch (n) {
            case 2:
                func_800C8644_h7898(0, 1);
                D_800DAF20_h7898.b13A = 0;
                D_800DDB30_h7898->b82F = 1;
                break;
            case 1:
                D_800DDB30_h7898->b82F = 0;
                D_800DDB30_h7898->h81C[i] = -1;
                D_800DB078_h7898[i].h16C = D_800DB078_h7898[i].b2E + func_80019690_h7898(0, D_800DB078_h7898[i].b2E >> 2);
                end = 1;
                f = func_800B7210_h7898();
                if (f) {
                    D_800DAF20_h7898.b112 = 0;
                    D_800DAF20_h7898.b118 = 0;
                    D_800DAF20_h7898.b123 = 0;
                } else {
                    D_800DAF20_h7898.b118 = n;
                }
                break;
            case 0:
                end = 1;
                break;
            }
            *(u16 *)((u8 *)D_800DB078_h7898[i].w190 + 0xA6) = D_800DB078_h7898[i].b1BF << 6;
            D_800DABE0_h7898 = 0;
            D_800DDB30_h7898->b830 = 0;
            if (end) {
                D_800DDB30_h7898->h81C[i] = -1;
                D_800DB078_h7898[i].h16C = D_800DB078_h7898[i].b2E + func_80019690_h7898(0, D_800DB078_h7898[i].b2E >> 2);
            }
            return;
        }
    }
}

/* FAKE: alignment word after the jump table */
const s32 jtbl_800A3B40_pad = 0;

u16 func_800BC594(u16, u8);
u8 func_800C82AC(u8);
typedef struct { s16 h0; s16 h2; s32 w4; } SBDD0;
extern SBDD0 D_800DDBD0_s[] asm("D_800DDBD0");
extern u16 D_800DDF40;

void func_800B8070(void) {
    s32 m;
    s32 i;

    m = 0xFF;
    for (i = 3; i < 9; i++) {
        if (func_800BC594(D_800DDF40, i)) {
            if (D_800DB078[i].h16C != 0 && m >= D_800DB078[i].h16C && D_800DB078[i].h1C8 == 0) {
                m = (u8)D_800DB078[i].h16C;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (func_800BC594(D_800DDF40, i)) {
            D_800DB078[i].h16C -= (u8)m;
            if (D_800DB078[i].h16C < 0) {
                D_800DB078[i].h16C = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_800C82AC(i)) {
            D_800DB078[i].h19E += m * (D_800DB078[i].pad0x[0x1D] + D_800DDBD0_s[i].h2);
            if (D_800DB078[i].h19E >= 0x47) {
                D_800DB078[i].h19E = 0x46;
            }
        }
    }
}

extern u8 D_800DB035;
u8 func_800C82AC(u8);
void func_800B8070(void);
void func_800B81EC(void) {
    u8 r = 1;
    if (D_800DB035) {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (func_800C82AC(i) && !(D_800DB078[i].w1B0 & 0x20304000) && D_800DB078[i].h19E >= 10) {
                r = 0;
                break;
            }
        }
        if (r) func_800B8070();
    }
}

void func_800B738C(void);
void func_800B7898(void);
void func_800B81EC(void);
void func_800B829C(void) {
    func_800B738C();
    func_800B7898();
    func_800B81EC();
}

typedef struct { u8 p[0x30]; u16 h30[8]; u16 h40[0x46]; u16 hCC[0x50]; u8 p1[0x50]; s16 h1BC; u8 p2[0x16]; u16 h1D4[0x50]; u16 h274[0x50]; u8 p3[0x124]; } Pp_h82CC;
typedef struct { u16 h0; u8 p[3]; u8 b5, b6; u8 p1[0x25]; } Tk_h82CC;
extern Pp_h82CC D_800DB078_h82CC[] asm("D_800DB078");
extern u8 D_800DA984_h82CC asm("D_800DA984");
extern Tk_h82CC *D_800DDEF0_h82CC asm("D_800DDEF0");
extern u16 func_800BC594_h82CC(s32, u8) asm("func_800BC594");
extern u8 D_800DA612_h82CC[] asm("D_800DA612");
extern u16 D_800DA790_h82CC[][0x50] asm("D_800DA790");
extern void memmove_h82CC(void *, void *, s32) asm("memmove");
void func_800B82CC(void) {
    s32 i, j, n;
    u16 x;
    u8 k = D_800DA984_h82CC;
    Pp_h82CC *p;
    Tk_h82CC *t;

    D_800DB078_h82CC[k].h1BC = -1;
    t = D_800DDEF0_h82CC;
    t->b5 = 0;
    p = &D_800DB078_h82CC[k];
    for (i = 0; i < 0x50; i++) {
        p->hCC[i] = 0;
        D_800DB078_h82CC[k].h274[i] = 0xFFFF;
    }
    for (i = 0, n = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (func_800BC594_h82CC(p->h30[i], j) != 0) {
                if ((D_800DB078_h82CC[k].h1D4[i * 10 + j] = (u8)((p->h40[n] & 0x4000) >> 8)) != 0) {
                    p->hCC[i * 10 + j] = 0;
                    D_800DB078_h82CC[k].h274[i * 10 + j] = 0xFFFF;
                } else {
                    if ((p->hCC[i * 10 + j] = p->h40[n] & 0x7FFF) != 0) {
                        D_800DB078_h82CC[k].h1BC = i;
                    }
                    D_800DB078_h82CC[k].h274[i * 10 + j] = D_800DA612_h82CC[k] * 48 + n;
                    if (t[p->hCC[i * 10 + j]].b6 - 1 != i) {
                        if (i < t[p->hCC[i * 10 + j]].b6 - 1) {
                            x = (t[p->hCC[i * 10 + j]].b6 - 1 - i) << 8;
                        } else {
                            x = ((i - (t[p->hCC[i * 10 + j]].b6 - 1)) << 8) | 0x8000;
                        }
                        D_800DB078_h82CC[k].h1D4[i * 10 + j] |= x;
                    }
                    if (t[p->hCC[i * 10 + j]].b6 == 0) {
                        D_800DB078_h82CC[k].h1D4[i * 10 + j] = (u8)D_800DB078_h82CC[k].h1D4[i * 10 + j];
                    }
                }
                n++;
                D_800DB078_h82CC[k].h1D4[i * 10 + j] |= t[p->hCC[i * 10 + j]].h0 & 0x30;
            }
        }
    }
    memmove_h82CC(D_800DA790_h82CC[k], D_800DB078_h82CC[k].hCC, 0xA0);
}

typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7; u16 h8, hA; s32 wC, w10, w14, w18; } It_h8614;
typedef struct { u8 b0, b1, b2, b3; s16 h4, h6, h8, hA, hC; u8 bE, bF; s32 w10, w14, w18; s16 h1C[6]; } St_h8614;
typedef struct { u8 p[0xC]; s32 wC, w10; u8 p1[6]; u8 b1A, b1B; u8 p2[0x88]; u8 bA4, bA5, bA6, bA7; s32 wA8, wAC; } Ba_h8614;
typedef struct { Ba_h8614 a; u8 p[0x2A4]; It_h8614 it[5]; u8 p1[0x28]; St_h8614 st; u8 p2[8]; } Db_h8614;
typedef struct { u16 h0, h2, h4, h6; } Dq_h8614;
typedef struct { u8 p[0x2E]; u8 b2E, b2F; } Dc_h8614;
extern void func_800B8614_h8614(u8) asm("func_800B8614");
extern Db_h8614 D_800DB078_h8614[] asm("D_800DB078");
extern Dq_h8614 D_800DDBD0_h8614[] asm("D_800DDBD0");
extern Dc_h8614 D_800DDD38_h8614[] asm("D_800DDD38");
static __inline__ s32 DV_h8614(s32 a) {
    return a / 3;
}
void func_800B8614_h8614(u8 n) {
    s16 s4 = 0;
    s16 s5 = 0;
    s16 s6 = 0;
    s16 t4 = 0;
    s16 t5 = 0;
    s16 t6 = 0;
    s32 fa = 0;
    s32 fb = 0;
    Db_h8614 *p = &D_800DB078_h8614[n];
    Ba_h8614 *a = &p->a;
    St_h8614 *st = &D_800DB078_h8614[n].st;
    s32 i = 0;
    s32 m;
    s16 v;

    for (; i < 3; i++) {
        if (p->it[i + 2].h8 & 0x20) {
            s4 += p->it[i + 2].b4;
            s5 += p->it[i + 2].b5;
            s6 += p->it[i + 2].b6;
        }
        if (p->it[i + 2].h8 & 0x40) {
            t4 += p->it[i + 2].b4;
            t5 += p->it[i + 2].b5;
            t6 += p->it[i + 2].b6;
            fa |= p->it[i + 2].wC;
            fb |= p->it[i + 2].w10;
        }
        st->bE |= p->it[i + 2].h8 & 4;
        st->bF |= p->it[i + 2].h8 & 8;
        if (p->it[i + 2].h8 & 0x80) {
            if (p->it[i + 2].b4 >= 0x50) {
                D_800DDBD0_h8614[n].h0 -= p->it[i + 2].b4 & 0x7F;
            } else {
                D_800DDBD0_h8614[n].h0 += p->it[i + 2].b4;
            }
            D_800DDBD0_h8614[n].h2 += p->it[i + 2].b5;
        }
        D_800DDBD0_h8614[n].h4 |= p->it[i + 2].h8 & 0xD;
    }
    D_800DDD38_h8614[n].b2E = p->it[0].b0;
    st->h4 = p->it[0].b4 + s4;
    st->h6 = p->it[1].b4 + t4;
    v = p->it[0].b6 + s6;
    if (v >= 0x64) {
        v = 0x63;
    }
    m = v * 200 / 300;
    st->b0 = DV_h8614(a->b1A) + m;
    st->b1 = DV_h8614(a->bA4) + m;
    st->b2 = DV_h8614(a->bA5) + m;
    st->h8 = t6 + (a->b1B + p->it[1].b6);
    st->hA = p->it[0].b5 + s5 + 1;
    st->hC = p->it[1].b5 + t5 + 1;
    st->w10 = a->wC | p->it[1].wC | fa;
    st->w14 = a->w10 | p->it[1].w10 | fb;
    a->wA8 |= p->it[0].w14 | p->it[1].w14 | p->it[2].w14 | p->it[3].w14 | p->it[4].w14;
    a->wAC |= p->it[0].w18 | p->it[1].w18 | p->it[2].w18 | p->it[3].w18 | p->it[4].w18;
    st->w18 = p->it[1].w10 | fb;
    st->b3 = p->it[0].b1 & 0x1F;
    st->h1C[0] = st->h1C[1] = st->h1C[2] = st->h1C[3] = st->h1C[4] = st->h1C[5] = 0x64;
}

typedef struct { u8 p[0x1C]; } M7_h89BC;
typedef struct { u8 p[0x20]; u8 b20[10]; u8 p1[0x32A]; M7_h89BC e354[5]; u8 p2[0x58]; } Pq_h89BC;
extern void func_800B89BC_h89BC(u8) asm("func_800B89BC");
extern u8 *D_800D9C90_h89BC asm("D_800D9C90");
extern Pq_h89BC D_800DB078_h89BC[] asm("D_800DB078");
extern M7_h89BC *func_80033974_h89BC(s32, s32) asm("func_80033974");
extern void memmove_h89BC(void *, void *, s32) asm("memmove");
extern void func_8003D504_h89BC(void *) asm("func_8003D504");
extern void func_800B8614_h89BC(u8) asm("func_800B8614");
void func_800B89BC_h89BC(u8 a)
{
  u8 t[5];
  s32 i;
  Pq_h89BC *new_var;
  M7_h89BC *q;
  u8 *r;
  M7_h89BC *s = func_80033974_h89BC(*((s32 *) (D_800D9C90_h89BC + 0x14)), 1);
  i = 0;
  new_var = &D_800DB078_h89BC[a];
  t[0] = (*new_var).b20[0];
  t[1] = D_800DB078_h89BC[a].b20[2];
  t[2] = D_800DB078_h89BC[a].b20[4];
  t[3] = D_800DB078_h89BC[a].b20[6];
  t[4] = D_800DB078_h89BC[a].b20[8];
  q = s;
  r = t;
  for (; i < 5; i++)
  {
    memmove_h89BC(&D_800DB078_h89BC[a].e354[i], &q[r[i]], 0x1C);
  }

  func_8003D504_h89BC(s);
  func_800B8614_h89BC(a);
}

typedef struct { u8 p[0x84]; s32 w84, w88, w8C; } W9_h8AC4;
typedef struct { u8 p[0x24]; W9_h8AC4 *w24; } S16_h8AC4;
typedef struct { u8 b0, b1; u8 p[0x12]; u16 h14; u8 p1[0xA]; u16 h20; u8 p2[0xB]; u8 b2D; u8 p3[0x7A]; u32 wA8; u8 p4[0xC0]; S16_h8AC4 s16C; u8 p5[0x2A0]; u8 b434, b435; u8 p6[2]; } Pq_h8AC4;
typedef struct { W9_h8AC4 *w0; s16 h4, h6, h8; u8 p[0xA]; u32 w14; s16 h18; u8 b1A, b1B; u8 p1[0xC]; u16 h28; u8 p2[2]; u16 h2C; u8 p3[2]; } Qq_h8AC4;
extern void func_800B8AC4_h8AC4(u8) asm("func_800B8AC4");
extern Pq_h8AC4 D_800DB078_h8AC4[] asm("D_800DB078");
extern Qq_h8AC4 D_800DDD38_h8AC4[] asm("D_800DDD38");
extern u8 D_800DA6F0_h8AC4 asm("D_800DA6F0");
extern u8 D_800DA718_h8AC4[] asm("D_800DA718");
void func_800B8AC4_h8AC4(u8 a) {
    Pq_h8AC4 *d = &D_800DB078_h8AC4[a];
    S16_h8AC4 *s = &D_800DB078_h8AC4[a].s16C;

    D_800DDD38_h8AC4[a].w0 = s->w24;
    D_800DDD38_h8AC4[a].h4 = s->w24->w84 >> 12;
    D_800DDD38_h8AC4[a].h6 = s->w24->w88 >> 12;
    D_800DDD38_h8AC4[a].h8 = s->w24->w8C >> 12;
    D_800DDD38_h8AC4[a].h18 = d->b2D;
    D_800DDD38_h8AC4[a].b1B = d->b1;
    D_800DDD38_h8AC4[a].h28 = d->h14;
    D_800DDD38_h8AC4[a].h2C = d->h20;
    D_800DDD38_h8AC4[a].w14 = (D_800DDD38_h8AC4[a].w14 & ~0x70) | 2;
    D_800DA718_h8AC4[D_800DA6F0_h8AC4] = a;
    D_800DA6F0_h8AC4++;
    d->b434 = d->b435 = 3;
    d->wA8 |= 0x400400;
}

extern s16 D_800D9C82;
void func_800B8BD8(u8 *a0, u8 a1) {
    s16 v = *a0;
    switch (a1) {
    case 1:
        v += D_800D9C82 / 16;
        break;
    case 2:
        v += D_800D9C82 / 8;
        break;
    case 3:
        v += D_800D9C82 / 4;
        break;
    }
    if (v > 255) v = 255;
    *a0 = v;
}

extern s16 D_80071C76;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; u8 pad1[2]; u8 b1C; u8 b1D; u8 pad2[0x88]; u8 bA6; u8 bA7; u8 pad3[0x438 - 0xA8]; } T8C98;
extern T8C98 D_800DB078_t[] asm("D_800DB078");
void func_800B8C98(u8 a0) {
    T8C98 *p = &D_800DB078_t[a0];
    s32 v = p->bA6 & 0x7F;
    if (v < D_80071C76) {
        D_800D9C82 = D_80071C76 - v;
        if (D_800D9C82 < 0) D_800D9C82 = 0;
        func_800B8BD8(&D_800DB078_t[a0].b18, p->bA7 & 3);
        func_800B8BD8(&D_800DB078_t[a0].b19, (p->bA7 & 0xC) >> 2);
        func_800B8BD8(&D_800DB078_t[a0].b1C, (p->bA7 & 0x30) >> 4);
        func_800B8BD8(&D_800DB078_t[a0].b1D, p->bA7 >> 6);
    }
}

typedef struct { u8 p[0x24]; s32 w24, w28; u8 p1[0x26]; u8 b52, b53; s32 w54; } E1_h8D74;
typedef struct { u8 p[0x16]; u16 h16; u8 p1[0x15]; u8 b2D; u8 p2[0x82]; s32 wB0; u8 p3[4]; u16 hB8; u8 p4[0xB2]; union { E1_h8D74 e16C; struct { u8 q[0x14]; s32 w180; } n; } u; u8 p5[0x274]; } B2_h8D74;
typedef struct { u8 p[2]; u8 b2, b3, b4, b5; u8 p1[0x16]; s32 w1C[3]; u8 b28, b29, b2A; } Dm_h8D74;
typedef struct { u8 p[0x14]; u32 w14; u8 p1[0x18]; } Dd_h8D74;
typedef struct { u16 h0, h2; } Pr_h8D74;
extern B2_h8D74 D_800DB078_h8D74[] asm("D_800DB078");
extern Dm_h8D74 D_800DA980_h8D74 asm("D_800DA980");
extern Dd_h8D74 D_800DDD38_h8D74[] asm("D_800DDD38");
extern u8 D_800D9C80_h8D74 asm("D_800D9C80");
extern Pr_h8D74 D_800D9C84_h8D74 asm("D_800D9C84");
extern s32 D_800D9C88_h8D74 asm("D_800D9C88");
extern s32 D_800D9C90_h8D74 asm("D_800D9C90");
extern u8 D_800DA718_h8D74[] asm("D_800DA718");
extern s32 D_800DA6D8_h8D74[] asm("D_800DA6D8");
extern u8 D_800DA6F0_h8D74 asm("D_800DA6F0");
extern s32 func_8003D8F4_h8D74(s32, s32, s32) asm("func_8003D8F4");
extern void *memmove_h8D74(void *, void *, u32) asm("memmove");
extern s32 func_8009561C_h8D74(s32) asm("func_8009561C");
extern void func_80040928_h8D74(s32) asm("func_80040928");
extern void func_8003D504_h8D74(s32) asm("func_8003D504");
extern s32 func_80044924_h8D74(s32) asm("func_80044924");
extern void func_80045F14_h8D74(s32, s32, s32) asm("func_80045F14");
extern void func_8004582C_h8D74(s32) asm("func_8004582C");
void func_800B8D74(void) {
    s32 i, j, n;
    s32 q;
    E1_h8D74 *e;

    D_800D9C80_h8D74 = D_800DA980_h8D74.b3;
    if (D_800DA980_h8D74.b2 == 0) {
        for (i = 2; D_800D9C80_h8D74 != 0; i--) {
            e = &D_800DB078_h8D74[i].u.e16C;
            D_800DDD38_h8D74[i].w14 &= ~2;
            q = func_8003D8F4_h8D74(e->w54, 1, 3);
            D_800DA980_h8D74.w1C[i] = q;
            memmove_h8D74((void *)q, (void *)e->w28, e->w54);
            func_8009561C_h8D74(e->w24);
            if (e->b52 != 0) {
                func_80040928_h8D74(D_800DA6D8_h8D74[i]);
                e->b52 = 0;
            }
            func_8003D504_h8D74(D_800DB078_h8D74[i].u.n.w180);
            for (j = 0; D_800DA718_h8D74[j] != i; j++) {
            }
            for (; j < 9; j++) {
                D_800DA718_h8D74[j] = D_800DA718_h8D74[j + 1];
            }
            D_800DA6F0_h8D74--;
            D_800D9C80_h8D74--;
        }
    } else {
        n = D_800DA980_h8D74.b4;
        D_800DDD38_h8D74[n].w14 &= ~2;
        e = &D_800DB078_h8D74[n].u.e16C;
        D_800D9C84_h8D74.h0 = D_800DB078_h8D74[D_800DA980_h8D74.b4].hB8;
        if (D_800DB078_h8D74[D_800DA980_h8D74.b4].b2D < 0x40) {
            if (D_800DA980_h8D74.b2 == 1) {
                memmove_h8D74(&D_800DB078_h8D74[9], &D_800DB078_h8D74[D_800DA980_h8D74.b4], 0x438);
            }
            D_800DA980_h8D74.b29 = D_800DA980_h8D74.b4;
            D_800D9C84_h8D74.h0 = D_800DB078_h8D74[D_800DA980_h8D74.b4].hB8;
            D_800D9C84_h8D74.h2 = D_800DB078_h8D74[D_800DA980_h8D74.b4].h16;
            D_800D9C88_h8D74 = D_800DB078_h8D74[D_800DA980_h8D74.b4].wB0 & 0x80;
        } else {
            func_8009561C_h8D74(D_800DB078_h8D74[D_800DA980_h8D74.b4].u.e16C.w24);
        }
        if (D_800DA980_h8D74.b2A == 0) {
            D_800DA980_h8D74.b28 = 1;
        }
        if (e->b52 != 0) {
            func_80040928_h8D74(D_800DA6D8_h8D74[D_800DA980_h8D74.b4]);
            e->b52 = 0;
        }
        func_8004582C_h8D74(6);
        D_800D9C90_h8D74 = func_8003D8F4_h8D74(func_80044924_h8D74(0x77), 1, 3);
        func_80045F14_h8D74(0x77, D_800D9C90_h8D74, 0);
        for (i = 0; D_800DA718_h8D74[i] != D_800DA980_h8D74.b4; i++) {
        }
        for (; i < 9; i++) {
            D_800DA718_h8D74[i] = D_800DA718_h8D74[i + 1];
        }
        D_800DA6F0_h8D74--;
    }
    D_800DA980_h8D74.b5 = 0;
}

extern char D_80355D44_l[] asm("D_80355D44");
extern s32 D_800D9C90;
s32 func_80044DD4(void);
s32 func_80044924(s32);
void func_80045F14(s32, s32, s32);
s32 func_800B918C(void) {
    s32 r;
    if (func_80044DD4()) return 0;
    func_8003DB78(D_80355D44_l);
    D_800DB078[D_800DA980.b4].w180 = func_8003D8F4(0x12000, 0, 3);
    if (D_800DA980.b2) {
        r = func_8003D8F4(func_80044924(0x77), 1, 3);
        D_800D9C90 = r;
        func_80045F14(0x77, r, 0);
    }
    return 1;
}

typedef struct { u16 h0; u8 b2, b3, b4; s32 w8; s32 wC[3]; u8 p[0x10]; u8 b28; } Lo_h9248;
typedef struct { u16 h0; s16 h2; u8 p5[0x10]; s32 w14; u8 p6[0x2B4]; } Ex_h9248;
typedef struct { u8 p[0x16]; u16 h16; u8 p0[8]; u16 h20; u8 p1[0xB]; u8 b2D, b2E, b2F; u8 p2[0x80]; u32 wB0; u8 p3[4]; u16 hB8; u8 p4[0xB2]; Ex_h9248 e; } Bt_h9248;
typedef struct { u8 p[0xCC]; } Sv_h9248;
typedef struct { u8 p[0xB0]; } En_h9248;
typedef struct { s32 w0; s32 w4; } Fl_h9248;
typedef struct { u8 p[8]; s32 w8; } Hd_h9248;
typedef struct { u16 h0, h2; } Hh_h9248;
extern s32 func_800B9248_h9248(void) asm("func_800B9248");
extern Lo_h9248 D_800DA980_h9248 asm("D_800DA980");
extern s32 func_80044DD4_h9248(void) asm("func_80044DD4");
extern Hd_h9248 *D_800D9C90_h9248 asm("D_800D9C90");
extern Hd_h9248 *func_8003D704_h9248(Hd_h9248 *, s32) asm("func_8003D704");
extern Bt_h9248 D_800DB078_h9248[] asm("D_800DB078");
extern void func_800BC744_h9248(Hd_h9248 *) asm("func_800BC744");
extern void bzero_h9248(void *, s32) asm("bzero");
extern En_h9248 *func_80033974_h9248(s32, s32) asm("func_80033974");
extern void memmove_h9248(void *, void *, s32) asm("memmove");
extern void func_8003D504_h9248(void *) asm("func_8003D504");
extern Sv_h9248 D_8006EBC8_h9248[] asm("D_8006EBC8");
extern Hh_h9248 D_800D9C84_h9248 asm("D_800D9C84");
extern u32 D_800D9C88_h9248 asm("D_800D9C88");
extern void func_8004582C_h9248(s32) asm("func_8004582C");
extern s32 func_80044924_h9248(s32) asm("func_80044924");
extern s32 func_8003D8F4_h9248(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_800D9C94_h9248 asm("D_800D9C94");
extern s32 D_800D9C98_h9248 asm("D_800D9C98");
extern Fl_h9248 D_800DDCD0_h9248[] asm("D_800DDCD0");
extern void func_80046698_h9248(void *, s32) asm("func_80046698");
s32 func_800B9248_h9248(void) {
    u8 id = D_800DA980_h9248.b4;
    Bt_h9248 *p;
    Ex_h9248 *e;
    En_h9248 *q;
    u8 k;
    s32 n, c;

    if (func_80044DD4_h9248() != 0) {
        return 0;
    }
    if (D_800DA980_h9248.b2 != 0) {
        D_800D9C90_h9248 = func_8003D704_h9248(D_800D9C90_h9248, 1);
    }
    p = &D_800DB078_h9248[id];
    e = &D_800DB078_h9248[id].e;
    switch (D_800DA980_h9248.b2) {
    case 1:
        func_800BC744_h9248(D_800D9C90_h9248);
        bzero_h9248(p, 0x438);
        e->h2 = -1;
        if (D_800DA980_h9248.h0 >= 0x40) {
            q = func_80033974_h9248(D_800D9C90_h9248->w8, 1);
            memmove_h9248(p, &q[D_800DA980_h9248.h0 - 0x40], 0xB0);
            func_8003D504_h9248(q);
        } else if (D_800DA980_h9248.b2 != 0 && D_800DA980_h9248.b28 != 0) {
            D_800DA980_h9248.b28 = 0;
            if (D_800DA980_h9248.b2 == 1) {
                memmove_h9248(&D_800DB078_h9248[D_800DA980_h9248.b4], &D_800DB078_h9248[9], 0x438);
            }
        } else {
            memmove_h9248(p, &D_8006EBC8_h9248[D_800DA980_h9248.h0], 0xCC);
        }
        p->hB8 = D_800D9C84_h9248.h0;
        p->h16 = D_800D9C84_h9248.h2;
        p->wB0 |= D_800D9C88_h9248;
        break;
    case 2:
        func_800BC744_h9248(D_800D9C90_h9248);
        D_800DA980_h9248.b28 = 0;
        p->hB8 = D_800D9C84_h9248.h0;
        p->h16 = D_800D9C84_h9248.h2;
        p->wB0 |= D_800D9C88_h9248;
        break;
    }
    e->w14 = D_800DA980_h9248.wC[id];
    func_8004582C_h9248(0xE);
    k = p->b2D;
    if (D_800DA980_h9248.b2 == 2) {
        k = D_800DA980_h9248.h0;
    }
    n = k * 3;
    D_800DA980_h9248.w8 = func_80044924_h9248(n + 2);
    D_800D9C94_h9248 = func_8003D8F4_h9248(D_800DA980_h9248.w8, 1, 3);
    D_800DDCD0_h9248[0].w0 = n + 2;
    D_800DDCD0_h9248[0].w4 = D_800D9C94_h9248;
    D_800DA980_h9248.w8 = func_80044924_h9248(n + 3);
    D_800DDCD0_h9248[1].w0 = n + 3;
    D_800DDCD0_h9248[1].w4 = e->w14;
    c = 2;
    if (p->h20 != 0 && p->b2F != 0 && D_800DA980_h9248.b2 != 0) {
        D_800D9C98_h9248 = func_8003D8F4_h9248(func_80044924_h9248(n + 4), 1, 3);
        c = 3;
        D_800DDCD0_h9248[2].w0 = n + 4;
        D_800DDCD0_h9248[2].w4 = D_800D9C98_h9248;
    }
    D_800DDCD0_h9248[c].w0 = 0;
    D_800DDCD0_h9248[c].w4 = 0;
    func_80046698_h9248(D_800DDCD0_h9248, 0x80);
    return 1;
}

typedef struct { u8 p[0x14]; s32 w14; u8 p1[0x10]; s32 w28; u8 p2[0x28]; s32 w54; } Ex_h95A0;
typedef struct { u8 p[0x20]; u16 h20; u8 p2[0xD]; u8 b2F; u8 p3[0x13C]; Ex_h95A0 e; u8 p9[0x190]; u8 b354; u8 pA[0xE3]; } Bt_h95A0;
typedef struct { u16 h0; u8 b2, b3, b4; u8 p[3]; s32 w8; u8 p1[0x10]; s32 w1C[1]; } Lo_h95A0;
typedef struct { s32 w0, w4, w8; u8 p[0x10]; u8 b1C, b1D; } Fl_h95A0;
extern s32 func_800B95A0_h95A0(void) asm("func_800B95A0");
extern Lo_h95A0 D_800DA980_h95A0 asm("D_800DA980");
extern s32 func_80044DD4_h95A0(void) asm("func_80044DD4");
extern u8 D_800D9C8C_h95A0 asm("D_800D9C8C");
extern Fl_h95A0 *D_800D9C94_h95A0 asm("D_800D9C94");
extern void func_800BC744_h95A0(void *) asm("func_800BC744");
extern void func_8003332C_h95A0(void *, s32, s32, s32, s32, s32, s32) asm("func_8003332C");
extern void func_800B89BC_h95A0(u8) asm("func_800B89BC");
extern void func_800B8C98_h95A0(u8) asm("func_800B8C98");
extern s32 D_800D9C90_h95A0 asm("D_800D9C90");
extern void func_8003D504_h95A0(s32) asm("func_8003D504");
extern void DrawSync_h95A0(s32) asm("DrawSync");
extern Bt_h95A0 D_800DB078_h95A0[] asm("D_800DB078");
extern s32 *D_800D9C98_h95A0 asm("D_800D9C98");
extern void func_80033588_h95A0(s32, s32, s32, s32, s32) asm("func_80033588");
extern void memmove_h95A0(s32, s32, s32) asm("memmove");
s32 func_800B95A0_h95A0(void) {
    u8 id = D_800DA980_h95A0.b4;
    void *t;
    Fl_h95A0 *f;
    Bt_h95A0 *p, *q;
    Ex_h95A0 *e;
    s32 k, s, n;

    if (func_80044DD4_h95A0() != 0) {
        return 0;
    }
    D_800D9C8C_h95A0 = 0;
    if (D_800DA980_h95A0.h0 < 0x40) {
        func_800BC744_h95A0(D_800D9C94_h95A0);
        t = (void *)D_800D9C94_h95A0->w8;
        func_8003332C_h95A0(t, 1, 0x3C0, id * 32 + 0x100, 1, 0, id * 2 + 0xF0);
        t = (void *)D_800D9C94_h95A0->w4;
        func_8003332C_h95A0(t, 1, id * 64 + 0x280, 0, 1, 0, id * 2 + 0xF0);
        f = t;
    } else {
        func_8003332C_h95A0(D_800D9C94_h95A0, 1, id * 64 + 0x280, 0, 1, 0, id * 2 + 0xF0);
        f = D_800D9C94_h95A0;
    }
    if (f->b1C != 0) {
        D_800D9C8C_h95A0 = 1;
    } else if (f->b1D != 0) {
        D_800D9C8C_h95A0 = 1;
    }
    if (D_800DA980_h95A0.b2 != 0) {
        func_800B89BC_h95A0(id);
        if (D_800DA980_h95A0.h0 >= 0x40) {
            func_800B8C98_h95A0(id);
        }
        func_8003D504_h95A0(D_800D9C90_h95A0);
    }
    DrawSync_h95A0(0);
    func_8003D504_h95A0((s32)D_800D9C94_h95A0);
    q = D_800DB078_h95A0;
    p = &q[id];
    if (p->h20 != 0 && p->b2F != 0) {
        e = &D_800DB078_h95A0[id].e;
        f = (Fl_h95A0 *)e->w14;
        s = (s32)f + D_800DA980_h95A0.w8;
        if (D_800DA980_h95A0.b2 != 0) {
            func_800BC744_h95A0(D_800D9C98_h95A0);
            k = (p->b354 * 2 | 1) & 0xFF;
            t = (void *)D_800D9C98_h95A0[k];
            func_80033588_h95A0((s32)t, id * 16 + 0x180, 0x1FF, 0x180, id * 85 + 0x100);
            t = (void *)D_800D9C98_h95A0[k + 1];
            n = (D_800D9C98_h95A0[k + 2] - (s32)t + 3) & ~3;
            D_800DA980_h95A0.w8 += n;
            e->w54 = n;
            e->w28 = s;
            memmove_h95A0(s, D_800D9C98_h95A0[k + 1], n);
            return 1;
        }
        D_800DA980_h95A0.w8 += e->w54;
        e->w28 = s;
        memmove_h95A0(s, D_800DA980_h95A0.w1C[id], e->w54);
        func_8003D504_h95A0(D_800DA980_h95A0.w1C[id]);
    }
    return 1;
}

typedef struct { u8 p[0x7E]; u16 h7E; u8 p0[4]; s32 w84, w88, w8C; u8 p1[0x14]; u16 hA4, hA6, hA8; u8 p2[0x13A]; u8 b1E4[8], b1EC[8]; } Mo_h98A8;
typedef struct { u8 p[0x24]; u16 h24; } Kz_h98A8;
typedef struct { s32 m[8]; } Mt_h98A8;
typedef struct { u16 h0; u8 p[0xA]; s32 wC[2]; s32 w14, w18; u8 p1[8]; Mo_h98A8 *w24; s32 w28; u8 p2[3]; u8 b2F; u8 p3[4]; s32 w34, w38, w3C; u8 p4[0x12]; u8 b52, b53; u8 p5[0x278]; } Ex_h98A8;
typedef struct { u8 p[0x14]; u16 h14; u8 p1[0xA]; u16 h20; u8 p2[0xB]; u8 b2D, b2E, b2F; u8 p3[0x13C]; Ex_h98A8 e; } Bt_h98A8;
typedef struct { u16 h0; u8 b2, b3, b4; u8 p[3]; s32 w8; } Lo_h98A8;
typedef struct { u8 p[6]; u8 b6[11], b11[11]; } Pd_h98A8;
typedef struct { u8 p[0x14]; u32 f0 : 10, f10 : 1, f11 : 1, f12 : 1, f13 : 19; u8 p1[0x18]; } Dc_h98A8;
typedef struct { u8 p[0xC]; s32 wC[0x10B]; } Es_h98A8;
extern void func_800B98A8_h98A8(void) asm("func_800B98A8");
extern Lo_h98A8 D_800DA980_h98A8 asm("D_800DA980");
extern Pd_h98A8 D_800DA6F8_h98A8 asm("D_800DA6F8");
extern Bt_h98A8 D_800DB078_h98A8[] asm("D_800DB078");
extern u8 D_80070E39_h98A8 asm("D_80070E39");
extern Mo_h98A8 *D_800723B4_h98A8 asm("D_800723B4");
extern Mo_h98A8 *D_800723BC_h98A8 asm("D_800723BC");
extern Mo_h98A8 *D_800723C4_h98A8 asm("D_800723C4");
extern void func_80094C38_h98A8(s32) asm("func_80094C38");
extern Kz_h98A8 *func_8009552C_h98A8(s32, Mo_h98A8 *, s32) asm("func_8009552C");
extern void func_800961E4_h98A8(Mo_h98A8 *, s32, s32, s32, s32) asm("func_800961E4");
extern void func_80098864_h98A8(Mo_h98A8 *) asm("func_80098864");
extern void func_80096238_h98A8(Mo_h98A8 *, s32, s32) asm("func_80096238");
extern void func_80096120_h98A8(Mo_h98A8 *) asm("func_80096120");
extern void func_80099100_h98A8(Mo_h98A8 *, s32, s32) asm("func_80099100");
extern void func_80099118_h98A8(Mo_h98A8 *, Kz_h98A8 *, s32) asm("func_80099118");
extern void func_8008F378_h98A8(Kz_h98A8 *, s32, s32) asm("func_8008F378");
extern void func_8008F554_h98A8(Kz_h98A8 *) asm("func_8008F554");
extern s32 D_800DA6D8_h98A8[] asm("D_800DA6D8");
extern void func_800424AC_h98A8(s32, s32, s32, Kz_h98A8 *) asm("func_800424AC");
extern s32 D_800D8B40_h98A8[] asm("D_800D8B40");
extern s32 D_800D8B80_h98A8[] asm("D_800D8B80");
extern Dc_h98A8 D_800DDD38_h98A8[] asm("D_800DDD38");
extern u8 D_800D9C8C_h98A8 asm("D_800D9C8C");
extern void func_800B8AC4_h98A8(u8) asm("func_800B8AC4");
extern void func_8009635C_h98A8(Mo_h98A8 *, s32, s32) asm("func_8009635C");
extern void func_80096888_h98A8(Mo_h98A8 *) asm("func_80096888");
extern void func_8009B0D8_h98A8(Mo_h98A8 *, s32, s32) asm("func_8009B0D8");
extern void func_80094140_h98A8(Mo_h98A8 *) asm("func_80094140");
extern void func_80094318_h98A8(Mo_h98A8 *) asm("func_80094318");
extern void func_80097918_h98A8(Mo_h98A8 *, void *, void *) asm("func_80097918");
extern void func_8009630C_h98A8(Mo_h98A8 *) asm("func_8009630C");
extern void func_800324F0_h98A8(Mo_h98A8 *, s32, void *, Mt_h98A8 *) asm("func_800324F0");
extern Es_h98A8 D_800DB1E4_h98A8[] asm("D_800DB1E4");
extern s32 func_80019690_h98A8(s32, s32) asm("func_80019690");
extern void func_800D0508_h98A8(void) asm("func_800D0508");
extern s32 func_800D058C_h98A8(u8) asm("func_800D058C");
static __inline__ s32 num_h98A8(u32 n) {
    u8 a = n / 10;
    u8 c = n % 10;
    return a + (((c + 0x30) << 8) + 0x30);
}
static __inline__ s32 num2_h98A8(u8 n) {
    s32 a = (u8)(n / 10);
    s32 c = (u8)(n % 10);

    return (a + 0x30) + (c + 0x30) * 256;
}
void func_800B98A8_h98A8(void) {
    Mt_h98A8 m;
    u8 id = D_800DA980_h98A8.b4;
    Pd_h98A8 *pd = &D_800DA6F8_h98A8;
    Bt_h98A8 *p = &D_800DB078_h98A8[id];
    Ex_h98A8 *e = &D_800DB078_h98A8[id].e;
    Kz_h98A8 *k;
    Es_h98A8 *es;
    Mo_h98A8 *t;
    s32 v;
    u32 n, r;
    u8 q, c;

    if (D_800DA980_h98A8.b2 == 2) {
        D_80070E39_h98A8 = p->b2D = D_800DA980_h98A8.h0;
    }
    v = e->w14;
    t = (Mo_h98A8 *)(v + 0x13000);
    e->w18 = (s32)t;
    t = (Mo_h98A8 *)(v + D_800DA980_h98A8.w8);
    e->w24 = t;
    switch (id) {
    case 0:
        D_800723B4_h98A8 = e->w24;
        break;
    case 1:
        D_800723BC_h98A8 = e->w24;
        break;
    case 2:
        D_800723C4_h98A8 = e->w24;
        break;
    }
    func_80094C38_h98A8(e->w14);
    k = func_8009552C_h98A8(e->w14, e->w24, e->w18);
    func_800961E4_h98A8(e->w24, 1, 0, id * 64 + 0x280, 0);
    if (p->b2D < 0x40) {
        func_80098864_h98A8(e->w24);
    }
    func_80096238_h98A8(e->w24, 0, id * 2 + 0xF0);
    func_80096120_h98A8(e->w24);
    if (p->h20 != 0 && p->b2F != 0) {
        func_80099100_h98A8(e->w24, e->w28, 0);
        func_80099100_h98A8(e->w24, e->w28, 1);
        func_80099118_h98A8(e->w24, k, e->w18);
        if (D_800DA980_h98A8.b2 != 0) {
            func_8008F378_h98A8(k, id * 16 + 0x180, 0x1FF);
            k->h24 = id * 85 * 256;
            func_8008F554_h98A8(k);
            n = p->b2D;
            func_800424AC_h98A8(D_800DA6D8_h98A8[id], 0xE, num2_h98A8(n), k);            e->b52 = 1;
        }
    }
    e->w24->hA4 = 0;
    e->w24->hA6 = pd->b11[id] << 9;
    e->w24->hA8 = 0;
    e->w34 = e->w24->w84 = D_800D8B40_h98A8[pd->b6[id] & 0xF];
    e->w24->w88 = 0;
    e->w38 = 0;
    e->w3C = e->w24->w8C = D_800D8B80_h98A8[pd->b6[id] >> 4];
    e->w24->h7E |= 1;
    e->b2F = e->b53 = pd->b11[id] << 3;
    p->b2E = 8;
    e->h0 = 8;
    func_800B8AC4_h98A8(id);
    D_800DDD38_h98A8[id].f10 = D_800D9C8C_h98A8;
    func_8009635C_h98A8(e->w24, 1, 0);
    func_80096888_h98A8(e->w24);
    if (D_800DA980_h98A8.b2 == 0) {
        func_8009B0D8_h98A8(e->w24, 8, 0);
    } else {
        func_8009B0D8_h98A8(e->w24, 4, 0);
    }
    func_80094140_h98A8(e->w24);
    func_80094318_h98A8(e->w24);
    func_80097918_h98A8(e->w24, e->w24->b1E4, e->w24->b1EC);
    func_8009630C_h98A8(e->w24);
    es = &D_800DB1E4_h98A8[id];
    func_800324F0_h98A8(e->w24, 0xB, es->wC, &m);
    if (D_800DA980_h98A8.h0 >= 0x40) {
        if (!(p->h14 & 0xC000)) {
            s32 w = (u16)func_80019690_h98A8(1, 2) << 14;

            p->h14 |= w;
        }
        D_800DDD38_h98A8[id].f12 = 0;
    } else {
        D_800DDD38_h98A8[id].f12 = 1;
    }
    func_800D0508_h98A8();
    func_800D058C_h98A8(id);
}

typedef struct { u16 h0; u8 b2, b3, b4; u8 p[0x26]; u8 b2B; } Dm_h9DA0;
typedef struct { u8 p[0x20]; u16 h20; u8 p1[0xB]; u8 b2D, b2E, b2F; u8 p2[0x10]; u16 h40[0x30]; u8 p3[0xCC]; u8 s0[0x2D]; u8 b199; u8 p4[0x36]; u16 h1D0, h1D2; u8 p5[0x264]; } Pp_h9DA0;
typedef struct { u8 p[0x2D]; u8 b2D; } Ss_h9DA0;
extern Dm_h9DA0 D_800DA980_h9DA0 asm("D_800DA980");
extern Pp_h9DA0 D_800DB078_h9DA0[] asm("D_800DB078");
extern void func_800BC940_h9DA0(u8, u8, s32, s32) asm("func_800BC940");
extern s16 D_800DB044_h9DA0 asm("D_800DB044");
extern u16 D_800D8AF8_h9DA0[] asm("D_800D8AF8");
extern u16 D_800D8B0A_h9DA0 asm("D_800D8B0A");
extern void func_800B82CC_h9DA0(void) asm("func_800B82CC");
extern struct { u8 v; } D_800DABDF_b_s asm("D_800DABDF");
#define D_800DABDF_h9DA0 D_800DABDF_b_s.v
extern void func_8003D504_h9DA0(s32) asm("func_8003D504");
extern s32 D_800D9C98_h9DA0 asm("D_800D9C98");
extern u8 D_800DA9AA_h9DA0 asm("D_800DA9AA");
void func_800B9DA0(void) {
    u8 k = D_800DA980_h9DA0.b4;
    Pp_h9DA0 *p = &D_800DB078_h9DA0[k];
    Ss_h9DA0 *s = (Ss_h9DA0 *)D_800DB078_h9DA0[k].s0;
    u8 a;
    s32 c, i;

    if (D_800DA980_h9DA0.h0 >= 0x40) {
        c = 1;
        a = D_800DA980_h9DA0.h0 - 0x40;
    } else {
        if (p->b2D == 0x31) {
            a = 0x31;
        } else if (p->b2D >= 0x2B && p->b2D <= 0x30) {
            a = 0x2B;
        } else {
            a = D_800DA980_h9DA0.h0;
        }
        c = 0;
    }
    func_800BC940_h9DA0(k, a, c, 0);
    D_800DB078_h9DA0[k].h1D0 = D_800D8AF8_h9DA0[D_800DB044_h9DA0 * 3 + k];
    D_800DB078_h9DA0[k].h1D2 = D_800D8B0A_h9DA0;
    if (D_800DA980_h9DA0.b2 != 0) {
        if (D_800DA980_h9DA0.h0 >= 0x40) {
            for (i = 0; i < 0x30; i++) {
                p->h40[i] &= 0x3FFF;
            }
        }
        if (D_800DA980_h9DA0.b2 == 1) {
            func_800B82CC_h9DA0();
        }
        D_800DA980_h9DA0.b2B = D_800DA980_h9DA0.b4 + 1;
    }
    s->b2D = 1;
    D_800DABDF_h9DA0 = 1;
    if (D_800DB078_h9DA0[D_800DA980_h9DA0.b4].h20 != 0 && D_800DB078_h9DA0[D_800DA980_h9DA0.b4].b2F != 0 && D_800DA980_h9DA0.b2 != 0) {
        func_8003D504_h9DA0(D_800D9C98_h9DA0);
    }
    D_800DA9AA_h9DA0 = 0;
}

u8 func_800B918C_u(void) asm("func_800B918C");
u8 func_800B9248(void);
u8 func_800B95A0(void);
void func_800B98A8(void);
void func_800B9DA0(void);
void func_8002B434(void);
typedef struct { u16 h0; u8 b2, b3, b4, b5, b6, b7; u8 pad[0x10]; u8 b18[3]; u8 b1B; } SB9FB4;
extern SB9FB4 D_800DA980_s asm("D_800DA980");

void func_800B9FB4(void) {
    s32 k;
    if (D_800DA980_s.b5 != 0) {
        switch (D_800DA980_s.b6) {
        case 0:
            if (func_800B918C_u() == 0) break;
            D_800DA980_s.b6++;
            break;
        case 1:
            if (func_800B9248() == 0) break;
            D_800DA980_s.b6++;
            break;
        case 2:
            if (func_800B95A0() == 0) break;
            D_800DA980_s.b6++;
            break;
        case 3:
            func_800B98A8();
            D_800DA980_s.b6++;
            break;        case 4:
            func_800B9DA0();
            if (D_800DA980_s.b2 != 0 || --D_800DA980_s.b3 == 0) {
                D_800DA980_s.b5 = 0;
                D_800DA980_s.b7 = 1;
            } else {
                D_800DA980_s.b6 = 0;
                D_800DA980_s.b4 = D_800DA980_s.b1B;
                D_800DA980_s.h0 = D_800DA980_s.b18[D_800DA980_s.b1B];
                D_800DA980_s.b1B--;
            }
            func_8002B434();
            break;
        }
    }
}

extern u8 D_800DA987;
void func_800B8D74(void);
void func_8002B41C(void);
void func_800BA100(void) {
    if (D_800DA980.b2C) {
        D_800DA980.b2 = 2;
    } else {
        D_800DA980.b2 = 1;
    }
    D_800DA987 = 0;
    func_800B8D74();
    func_8002B41C();
}

void func_800BA14C(void) {
    D_800DA980.b5 = 1;
    D_800DA980.b6 = 1;
}

typedef struct { u8 pad0[2]; u8 b2, b3; u8 pad1[3]; u8 b7; u8 pad2[0x10]; u8 b18[3]; u8 b1B; } SBA164;
extern SBA164 D_800DA980_b asm("D_800DA980");
extern u8 D_800DA612[];
extern s32 D_800DBA68;
typedef struct { u8 pad[0x2D]; u8 b2D; u8 pad2[0x438 - 0x2E]; } TBA164;
extern TBA164 D_800DB078_ba[] asm("D_800DB078");
void func_800BA164(u8 a0) {
    s32 j = 2;
    if ((u8)(a0 - 1) < 3) {
        if (D_800DA612[2] != 0xFF) {
            SBA164 *d = &D_800DA980_b;
            d->b1B = 1;
            d->b2 = 0;
            d->b3 = a0;
            d->b7 = 0;
            for (; a0 != 0; a0--) {
                u8 v = D_800DB078_ba[j].b2D;
                if (v < 0x40) d->b18[j] = D_800DA612[j];
                else d->b18[j] = v;
                j--;
            }
            func_800B8D74();
            func_8002B41C();
        } else {
            func_8002B41C();
            func_8003D504(D_800DBA68);
        }
    }
}

extern u8 D_800DA614;
extern u8 D_80355D44[];
extern s32 D_800DBA68;
void func_8002B434(void);
void func_800BA24C(void) {
    if (D_800DA614 != 0xFF) {
        S800DA980 *s = &D_800DA980;
        s32 v = s->b1A;
        s->b5 = 1;
        s->b6 = 0;
        s->b4 = 2;
        D_800DA980.h0 = v;
    } else {
        func_8003DB78(D_80355D44);
        D_800DBA68 = func_8003D8F4(0x12000, 0, 3);
        func_8002B434();
    }
}

void bzero_b(void *, s32) asm("bzero");
void func_800308E0(void *);
void func_80030904(void *);
void func_800308F8(void *);
void func_800308EC(void *);
void func_80030910(void *);
void func_80030928(void *);
void func_800BC368(u8);
s32 func_800429B4(s32, s32);
extern s32 D_800D9CA8[];
S800DDD38 *func_800BA3B0(s32);
S800DDD38 *func_800BA418(s32);
S800DDD38 *func_800BA480(s32);
u8 *func_800BA4E8(void);
u8 *func_800BA4F4(void);
void func_800BA2C8(void) {
    s32 i;
    for (i = 0; i < 9; i++) bzero_b(&D_800DDD38[i], 0x30);
    func_800308E0(func_800BA3B0);
    func_80030904(func_800BA418);
    func_800308F8(func_800BA480);
    func_800308EC(func_800BA4E8);
    func_80030910(func_800BA4F4);
    func_80030928(func_800BA418);
    func_800BC368(0x14);
    for (i = 0; i < 4; i++) D_800D9CA8[i] = func_800429B4(D_800DA620, i + 1);
}

S800DDD38 *func_800A9E1C_p(void) asm("func_800A9E1C");
extern u8 D_800DA718[];
S800DDD38 *func_800BA3B0(s32 a0) {
    S800DDD38 *r;
    if (a0 < 0) {
        r = func_800A9E1C_p();
    } else if (D_800DA718[a0] == 0xFF) {
        r = 0;
    } else {
        r = &D_800DDD38[D_800DA718[a0]];
    }
    return r;
}

S800DDD38 *func_800A9E48_p(void) asm("func_800A9E48");
extern u8 D_800DDB60_a[] asm("D_800DDB60");
S800DDD38 *func_800BA418(s32 a0) {
    S800DDD38 *r;
    if (a0 < 0) {
        r = func_800A9E48_p();
    } else if (D_800DDB60_a[a0] == 0xFF) {
        r = 0;
    } else {
        r = &D_800DDD38[D_800DDB60_a[a0]];
    }
    return r;
}

S800DDD38 *func_800A9E24_p(void) asm("func_800A9E24");
S800DDD38 *func_800BA480(s32 a0) {
    S800DDD38 *r;
    if (a0 < 0) {
        r = func_800A9E24_p();
    } else if (((S800DAF20 *)((u8 *)&D_800DAF20 + a0))->bEF == 0xFF) {
        r = 0;
    } else {
        r = &D_800DDD38[((S800DAF20 *)((u8 *)&D_800DAF20 + a0))->bEF];
    }
    return r;
}

extern u8 D_800DA61C[];
u8 *func_800BA4E8(void) {
    return D_800DA61C;
}

extern u8 D_800DB00C;
extern s16 D_800DDF48;
extern s16 D_800DA6EE;
extern u8 D_800DA61C[];
u8 *func_800BA4F4(void) {
    if (D_800DB00C < 3) {
        if (D_800DDF48 < 2) {
            return 0;
        }
        return D_800DA61C;
    }
    if (D_800DA6EE > 0) {
        return D_800DA61C;
    }
    return 0;
}

typedef struct { s16 vx, vy, vz, pad; } SVBA54C;
typedef struct { u8 pad0[4]; SVBA54C v; u8 pad1[0x18]; u8 *p24; u8 pad2[7]; u8 b2F; u8 pad3[0x23]; u8 b53; u8 pad4[0x3E4]; } SBA54C;
extern SBA54C D_800DB1E4_q[] asm("D_800DB1E4");
s32 ApplyMatrixSV(u8 *, SVBA54C *, SVBA54C *);
s16 func_80027684(s32, s32);
s32 func_80097854(u8 *, s32, u8 **, u8 **);

void func_800BA54C(u8 a, u8 b) {
    u8 *v10;
    u8 *m;
    SBA54C *e;
    SBA54C *f;
    u8 *p;
    SVBA54C *v;
    SBA54C *g;
    s32 t;

    e = &D_800DB1E4_q[a];
    f = &D_800DB1E4_q[b];
    p = e->p24;
    if (*(u16 *)(p + 0x146) != 8) {
        if (a != b) {
            *(u16 *)(e->p24 + 0xA6) = func_80027684(*(s32 *)(p + 0x84) - *(s32 *)(f->p24 + 0x84), *(s32 *)(p + 0x8C) - *(s32 *)(f->p24 + 0x8C));
        } else {
            *(u16 *)(p + 0xA6) = e->b53 << 6;
        }
        t = *(u16 *)(e->p24 + 0xA6) & 0xFFF;
        e->b2F = t / 64;
        g = &D_800DB1E4_q[b];
        func_80097854(f->p24, 0, &v10, &m);
        v = &g->v;
        *v = *(SVBA54C *)v10;
        ApplyMatrixSV(m, v, v);
        v->vx += *(u16 *)(m + 0x14);
        v->vy += *(u16 *)(m + 0x18);
        v->vz += *(u16 *)(m + 0x1C);
    }
}

s16 func_80027684(s32, s32);
void func_800BA6EC(u8 a0, s32 *a1) {
    S800DB1E4 *s = &D_800DB1E4[a0];
    u8 *o = s->p24;
    *(s16 *)(s->p24 + 0xA6) = func_80027684(*(s32 *)(o + 0x84) - a1[0], *(s32 *)(o + 0x8C) - a1[2]);
    s->b2F = (*(s16 *)(s->p24 + 0xA6) & 0xFFF) / 64;
}

u16 func_800BC594(u16, u8);
void func_800BCC84(void);
extern u8 D_8006EB5C;
extern u16 D_800DDF40;
void func_800BA780(void) {
    s32 i;
    func_800BCC84();
    if (D_8006EB5C == 1) {
        for (i = 0; i < 9; i++) {
            if (func_800BC594(D_800DDF40, i)) {
                *(u16 *)(D_800DB078[i].p190 + 0x7E) |= 2;
            }
        }
        *(u16 *)(D_800DB078[D_800DAF20.bFA].p190 + 0x7E) &= 0xFFFD;
        if (D_800DB078[D_800DAF20.bFA].h1C8 == 0) {
            *(u16 *)(D_800DB078[D_800DAF20.bFA].p190 + 0x7E) &= 0xFFFC;
        }
    }
}

typedef struct { s16 x, y, z, w; } Sv_hA89C;
typedef struct { u8 p[0xB0]; u8 p0[8]; s16 hB8; u8 p1[0xF6]; u32 w1B0; u8 p2[0x18]; u16 h1CC; u8 p3[0x26A]; } Pp_hA89C;
typedef struct { u8 p[0xC]; Sv_hA89C vC; u8 p1[0x424]; } Vp_hA89C;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mt_hA89C;
extern Mt_hA89C *D_8007ED6C_hA89C asm("D_8007ED6C");
extern u16 D_800DDF40_hA89C asm("D_800DDF40");
extern u16 D_800DDEF0_hA89C[] asm("D_800DDEF0");
extern void ApplyMatrixSV_hA89C(Mt_hA89C *, Sv_hA89C *, Sv_hA89C *) asm("ApplyMatrixSV");
extern u16 func_800BC594_hA89C(s32, u8) asm("func_800BC594");
extern u8 func_800C82AC_hA89C(u8) asm("func_800C82AC");
extern Vp_hA89C D_800DB1E4_hA89C[] asm("D_800DB1E4");
/* The unit table starts 0x16C bytes before D_800DB1E4. */
#define UNITS_hA89C ((Pp_hA89C *)((u8 *)D_800DB1E4_hA89C - 0x16C))
s32 func_800BA89C(u8 a0, u8 b, u8 c) {
    u8 ok[48];
    Sv_hA89C o;
    Sv_hA89C v[9];
    s32 i;
    s32 k;
    s32 lo, hi;
    s16 best;
    u8 a = a0;
    Vp_hA89C *w;
    s32 one;

    w = &D_800DB1E4_hA89C[a];
    ApplyMatrixSV_hA89C(D_8007ED6C_hA89C, &w->vC, &o);
    o.x += D_8007ED6C_hA89C->t[0];
    i = 0;
    one = c & 1;
    k = 0;
    for (; i < 9; k += 8, i++) {
        u8 *f = &ok[i];
        *f = 0;
        if (one) {
            if (func_800BC594_hA89C(D_800DDF40_hA89C, i) != 0 && ((UNITS_hA89C[i].w1B0 & 0x80) || UNITS_hA89C[i].hB8 == 0)) {
                Sv_hA89C *q = (Sv_hA89C *)((u8 *)v + k);
                w = &D_800DB1E4_hA89C[i];
                ApplyMatrixSV_hA89C(D_8007ED6C_hA89C, &w->vC, q);
                q->x += D_8007ED6C_hA89C->t[0];
                *f = 1;
            }
        } else if (func_800C82AC_hA89C(i) != 0 && UNITS_hA89C[i].h1CC == 0 && func_800BC594_hA89C(D_800DDEF0_hA89C[0x28] /* FAKE: D_800DDF40 */, i) != 0) {
            Sv_hA89C *q = (Sv_hA89C *)((u8 *)v + k);
            w = &D_800DB1E4_hA89C[i];
            ApplyMatrixSV_hA89C(D_8007ED6C_hA89C, &w->vC, q);
            q->x += D_8007ED6C_hA89C->t[0];
            *f = 1;
        }
    }
    if ((c & 0xC0) == 0xC0) {
        lo = 0;
        hi = 9;
    } else if (c & 4) {
        lo = hi = 0;
    } else if (c & 0x40) {
        lo = 0;
        hi = 3;
    } else {
        lo = 3;
        hi = 9;
    }
    ok[a] = 0;
    for (i = lo; i < hi; i++) {
        if (ok[i] != 0) {
            ok[i] = 0;
            switch (b) {
            case 0:
                if (v[i].x > o.x) {
                    ok[i] = 1;
                }
                break;
            case 1:
                if (v[i].x < o.x) {
                    ok[i] = 1;
                }
                break;
            }
        }
    }
    best = -0x8000;
    if (b == 0) {
        best = 0x7FFF;
    }
    for (i = lo; i < hi; i++) {
        if (ok[i] != 0) {
            switch (b) {
            case 0:
                if (v[i].x <= best) {
                    a = i;
                    best = v[i].x;
                }
                break;
            case 1:
                if (v[i].x >= best) {
                    a = i;
                    best = v[i].x;
                }
                break;
            }
        }
    }
    return a;
}

S800DDD38 *func_800BAC18(u8 i) {
    if (i == 0xFF) {
        return 0;
    }
    return &D_800DDD38[i];
}

typedef struct { u8 p[4]; s16 h4, h6, h8; u8 p1[0x26]; } Dc_hAC48;
typedef struct { Dc_hAC48 *p; s32 d; } Pr_hAC48;
typedef struct { u8 p[0xB8]; s16 hB8; u8 p1[0xF6]; s32 w1B0; u8 p2[0x18]; u16 h1CC; u8 p3[0x26A]; } Db_hAC48;
extern u8 func_800BAC48_hAC48(u8, u8, u8) asm("func_800BAC48");
extern u8 D_8006EB5C_hAC48 asm("D_8006EB5C");
extern Dc_hAC48 D_800DDD38_hAC48[] asm("D_800DDD38");
extern u16 D_800DDF40_hAC48 asm("D_800DDF40");
extern Db_hAC48 D_800DB078_hAC48[] asm("D_800DB078");
extern u8 func_800BA89C_hAC48(u8, u8, u8) asm("func_800BA89C");
extern u16 func_800BC594_hAC48(u16, u8) asm("func_800BC594");
extern u8 func_800C82AC_hAC48(u8) asm("func_800C82AC");
extern Dc_hAC48 *func_800BAC18_hAC48(u8) asm("func_800BAC18");
extern s32 func_80027684_hAC48(s16, s16) asm("func_80027684");
u8 func_800BAC48_hAC48(u8 a, u8 b, u8 c) {
    s32 ids[12];
    Pr_hAC48 arr[32];
    Pr_hAC48 cur;
    Dc_hAC48 *self, *res, *prev, *pp;
    s32 jj, i, j, k, n, hi;

    res = 0;
    if (D_8006EB5C_hAC48 == 0) {
        return func_800BA89C_hAC48(a, b, c);
    }
    self = &D_800DDD38_hAC48[a];
    if ((c & 0xC0) == 0xC0) {
        jj = 0;
        hi = 9;
    } else if (c & 0x40) {
        jj = 0;
        hi = 3;
    } else {
        jj = 3;
        hi = 9;
    }
    if (!(c & 4)) {
        n = 0;
        for (i = jj; i < hi; i++) {
            if (c & 1) {
                if (func_800BC594_hAC48(D_800DDF40_hAC48, i) != 0) {
                    if ((D_800DB078_hAC48[i].w1B0 & 0x80) || D_800DB078_hAC48[i].hB8 == 0) {
                        ids[n] = i;
                        n++;
                    }
                }
            } else {
                if (func_800C82AC_hAC48(i) != 0 && D_800DB078_hAC48[i].h1CC == 0 && func_800BC594_hAC48(D_800DDF40_hAC48, i) != 0) {
                    ids[n] = i;
                    n++;
                }
            }
        }
        for (; n < 10; n++) {
            ids[n] = 0xFF;
        }
        i = 0;
        n = i;
        while ((pp = func_800BAC18_hAC48(ids[i])) != 0) {
            cur.p = pp;
            cur.d = -func_80027684_hAC48(pp->h8, pp->h4);
            for (j = 0; j != n; j++) {
                if (arr[j].d < cur.d) {
                    for (k = n; k >= j; k--) {
                        arr[k + 1] = arr[k];
                    }
                    arr[j] = cur;
                    n++;
                    goto next;
                }
            }
            arr[n] = cur;
            n++;
        next:
            i++;
        }
        switch (b) {
        case 0:
            for (j = 0; j != n; j++) {
                if (arr[j].p == self) {
                    break;
                }
                prev = arr[j].p;
            }
            if (prev == 0 && n != 0) {
                res = arr[n - 1].p;
            } else {
                res = prev;
            }
            break;
        case 1:
            for (j = 0; j != n; j++) {
                if (arr[j].p == self) {
                    break;
                }
            }
            j++;
            if (j >= n) {
                if (n != 0) {
                    res = arr[0].p;
                }
            } else {
                res = arr[j].p;
            }
            break;
        }
        for (i = 0; i < 9; i++) {
            if (res == &D_800DDD38_hAC48[i]) {
                break;
            }
        }
    } else {
        i = a;
    }
    return i;
}

typedef struct { u8 p[0x16]; s16 h16; u8 p1[8]; u16 h20; u8 p2[0xD]; u8 b2F; u8 p3[0x88]; s16 hB8; u8 p4[0xB2]; u8 e16C[0x14]; s32 w180; u8 p5[0x10]; s32 w194; u8 p6[0x18]; s32 w1B0; u8 p7[0xC]; s32 w1C0; u8 p8[8]; u16 h1CC; u8 p9[0x186]; u8 b354; u8 pA[0xE3]; } Bt_hB01C;
typedef struct { u8 p[0xF8]; u16 hF8; u8 bFA, bFB; u8 p1[5]; u8 b101; } Ga_hB01C;
extern void func_800BB01C_hB01C(u8, s32, u8) asm("func_800BB01C");
extern u16 D_800DDF40_hB01C asm("D_800DDF40");
extern u16 D_800DA616_hB01C asm("D_800DA616");
extern Bt_hB01C D_800DB078_hB01C[] asm("D_800DB078");
extern Ga_hB01C D_800DAF20_hB01C asm("D_800DAF20");
extern u8 func_800BAC48_hB01C(s32, s32, u8) asm("func_800BAC48");
extern u16 func_800BC594_hB01C(u16, u8) asm("func_800BC594");
extern u8 func_800C82AC_hB01C(u8) asm("func_800C82AC");
extern u16 func_800BC54C_hB01C(u8) asm("func_800BC54C");
extern void func_800BA54C_hB01C(u8, s32) asm("func_800BA54C");
extern void func_800BA780_hB01C(void) asm("func_800BA780");
void func_800BB01C_hB01C(u8 a, s32 b, u8 c) {
    u16 m;
    s32 k = a;
    u8 f = b;
    s32 g;
    s32 i;

    if ((b & 0xC0) == 0xC0) {
        m = D_800DDF40_hB01C & 0x1FF & D_800DA616_hB01C;
    } else if (b & 0x40) {
        m = D_800DDF40_hB01C & 7;
    } else {
        m = D_800DDF40_hB01C & 0x1F8 & D_800DA616_hB01C;
    }
    if (!(f & 0x10)) {
        switch (c) {
        case 0:
            while (1) {
                k = func_800BAC48_hB01C(k, 0, f);
                if (f & 1) {
                    m = 0;
                    if (func_800BC594_hB01C(D_800DDF40_hB01C, k) != 0 && ((D_800DB078_hB01C[k].w1B0 & 0x80) || D_800DB078_hB01C[k].hB8 == 0)) {
                        m = func_800BC54C_hB01C(k);
                        break;
                    }
                } else if (func_800C82AC_hB01C(k) != 0 && D_800DB078_hB01C[k].h1CC == 0) {
                    if (func_800BC594_hB01C(D_800DDF40_hB01C, k) != 0) {
                        m = func_800BC54C_hB01C(k);
                    }
                    break;
                }
            }
            break;
        case 1:
            while (1) {
                k = func_800BAC48_hB01C(k, 1, f);
                if (f & 1) {
                    m = 0;
                    if (func_800BC594_hB01C(D_800DDF40_hB01C, k) != 0 && ((D_800DB078_hB01C[k].w1B0 & 0x80) || D_800DB078_hB01C[k].hB8 == 0)) {
                        m = func_800BC54C_hB01C(k);
                        break;
                    }
                } else if (func_800C82AC_hB01C(k) != 0 && D_800DB078_hB01C[k].h1CC == 0) {
                    if (func_800BC594_hB01C(D_800DDF40_hB01C, k) != 0) {
                        m = func_800BC54C_hB01C(k);
                    }
                    break;
                }
            }
            break;
        }
    }
    func_800BA54C_hB01C(D_800DAF20_hB01C.b101, k);
    D_800DAF20_hB01C.bFA = k;
    D_800DAF20_hB01C.hF8 = m;
    D_800DAF20_hB01C.bFB = f & 0xF0;
    for (i = 0; i < 9; i++) {
        if (func_800BC594_hB01C(m, i) != 0) {
            D_800DAF20_hB01C.bFB++;
        }
    }
    if (!(f & 0x10)) {
        func_800BA780_hB01C();
    }
}

typedef struct { u8 p[0xB8]; s16 hB8; u8 p1[0xF6]; s32 w1B0; u8 p2[0x18]; u16 h1CC; u8 p3[0x26A]; } Bt_hB320;
typedef struct { u8 p[0xF8]; u16 hF8; u8 bFA, bFB; u8 p1[5]; u8 b101; u8 p2[0x40]; u8 b142; } Ga_hB320;
extern u8 func_800BB320_hB320(u8, s32, u8, u8) asm("func_800BB320");
extern u16 D_800DDF40_hB320 asm("D_800DDF40");
extern u16 D_800DA616_hB320 asm("D_800DA616");
extern u8 D_800DB021_hB320 asm("D_800DB021");
extern Bt_hB320 D_800DB078_hB320[] asm("D_800DB078");
extern Ga_hB320 D_800DAF20_hB320 asm("D_800DAF20");
extern u16 func_800BC594_hB320(u16, u8) asm("func_800BC594");
extern u8 func_800C82AC_hB320(u8) asm("func_800C82AC");
extern u16 func_800BC54C_hB320(u8) asm("func_800BC54C");
extern void func_800BA54C_hB320(u8, u8) asm("func_800BA54C");
extern void func_800BA780_hB320(void) asm("func_800BA780");
u8 func_800BB320_hB320(u8 f, s32 b, u8 c, u8 d) {
    s32 i, k, lo, hi;
    s32 cnt = 0;
    u16 m, m2;
    u8 ret = 0;

    D_800DAF20_hB320.b142 = 0;
    if ((f & 0xC0) == 0xC0) {
        lo = 0;
        k = 2;
        m = D_800DDF40_hB320 & 0x1FF & D_800DA616_hB320;
        hi = 9;
        if (f & 2) {
            k = -1;
        }
    } else if (f & 4) {
        lo = 0;
        hi = 0;
        m = func_800BC54C_hB320(D_800DAF20_hB320.b101);
        k = D_800DAF20_hB320.b101;
    } else if (f & 0x40) {
        lo = 0;
        hi = 3;
        m = 0;
        for (i = 0; i < 3; i++) {
            if (func_800BC594_hB320(D_800DDF40_hB320, i) != 0 && func_800C82AC_hB320(i) != 0) {
                m |= func_800BC54C_hB320(i);
            }
        }
        k = -1;
    } else {
        lo = 3;
        hi = 9;
        m = D_800DDF40_hB320 & 0x1F8 & D_800DA616_hB320;
        k = 2;
        if (c != 0xFF) {
            k = c - 1;
        }
    }
    if (f & 1) {
        m = 0;
        m2 = 0;
        for (i = 0; i < 3; i++) {
            if (func_800BC594_hB320(D_800DDF40_hB320, i) != 0 && ((D_800DB078_hB320[i].w1B0 & 0x80) || D_800DB078_hB320[i].hB8 == 0)) {
                m |= func_800BC54C_hB320(i);
            }
        }
        if (m == 0) {
            k = D_800DB021_hB320;
            ret = 1;
            m = func_800BC54C_hB320(k);
        } else {
            for (i = 0; i < 3; i++) {
                if (func_800BC594_hB320(m, i) != 0) {
                    k = i;
                    m2 |= func_800BC54C_hB320(i);
                    break;
                }
            }
        }
        if (!(f & 0x10)) {
            m = m2;
        }
    } else if (!(f & 4)) {
        while (1) {
            k++;
            if (k >= hi) {
                k = lo;
            }
            if (func_800C82AC_hB320(k) != 0 && D_800DB078_hB320[k].h1CC == 0) {
                if (func_800BC594_hB320(D_800DDF40_hB320, k) != 0 && !(f & 0x10)) {
                    m = func_800BC54C_hB320(k);
                }
                break;
            }
            cnt++;
            if (cnt >= 10) {
                D_800DAF20_hB320.b142 = 1;
                k = 0;
                m = 1;
                break;
            }
        }
    }
    func_800BA54C_hB320(D_800DAF20_hB320.b101, k);
    D_800DAF20_hB320.bFA = k;
    D_800DAF20_hB320.hF8 = m;
    D_800DAF20_hB320.bFB = f & 0xF0;
    for (i = 0; i < 9; i++) {
        if (func_800BC594_hB320(m, i) != 0) {
            D_800DAF20_hB320.bFB++;
        }
    }
    if (d != 0 && !(f & 0x10)) {
        func_800BA780_hB320();
    }
    return ret;
}

typedef struct { s16 x, y; u8 u, v; u16 clut; u8 w, h; u16 tp; } Fr_hB720;
typedef struct { s32 tag; s32 rgb; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tp; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_hB720;
typedef struct { u8 p[0x70]; s32 ot[1]; } Ot_hB720;
extern u8 *D_800D9CA8_hB720[] asm("D_800D9CA8");
extern u32 D_800DAEF0_hB720 asm("D_800DAEF0");
extern s32 *D_800D8C88_hB720[] asm("D_800D8C88");
extern Ft_hB720 *D_1F800014_hB720 asm("D_1F800014");
extern Ot_hB720 *D_80086FB4_hB720 asm("D_80086FB4");
extern void SetRotMatrix_hB720(void *) asm("SetRotMatrix");
extern void SetTransMatrix_hB720(void *) asm("SetTransMatrix");
extern s32 RotAverageNclip4_hB720(s32 *, s32 *, s32 *, s32 *, s16 *, s16 *, s16 *, s16 *, s32 *, s32 *, s32 *) asm("RotAverageNclip4");
extern void AddPrim_hB720(void *, void *) asm("AddPrim");
/* Draw the animated marker sprite at a 3D position. */
void func_800BB720(void *m) {
    s32 dp, z, flag;
    s32 k, j;
    s32 col, i;
    s16 ox, oy;
    s32 abr;
    Fr_hB720 *f;
    Ft_hB720 *p;
    s32 **vt;

    col = 0x80808080;
    ox = oy = 0;
    abr = 3;
    f = (Fr_hB720 *)(D_800D9CA8_hB720[(D_800DAEF0_hB720 >> 2) & 3] + 4);
    SetRotMatrix_hB720(m);
    SetTransMatrix_hB720(m);
    vt = D_800D8C88_hB720;
    for (i = 0; i <= 0; i++) {
        p = D_1F800014_hB720;
        D_1F800014_hB720 = p + 1;
        p->rgb = col;
        *(u32 *)&p->u0 = *(u32 *)&f->u;
        j = *(u16 *)&f->u;
        k = (*(u32 *)&f->w & 0xFFFF00FF) | (abr << 21);
        j += k;
        *(u32 *)&p->u1 = j;
        p->u2 = f->u;
        p->v2 = f->v + f->h;
        p->u3 = f->u + f->w;
        p->v3 = f->v + f->h;
        ((u8 *)p)[3] = 9;
        ((u8 *)p)[7] = 0x2C;
        p->x0 = p->x2 = ox + f->x;
        p->x1 = p->x3 = ox + f->x + f->w;
        p->y0 = p->y1 = oy + f->y;
        p->y2 = p->y3 = oy + f->y + f->h;
        if (RotAverageNclip4_hB720(vt[0], vt[1], vt[2], vt[3], &p->x0, &p->x1, &p->x3, &p->x2, &dp, &z, &flag) > 0) {
            z >>= 2;
            if (z > 0 && z < 0x1000) {
                AddPrim_hB720(&D_80086FB4_hB720->ot[z], p);
            }
        }
    }
}

typedef struct { u8 p[0xFA]; u8 bFA, bFB; } Bs_hB948;
typedef struct { u8 b0, b1; u8 p[0x12]; u16 h14; s16 h16; u8 p1[0xA0]; s16 hB8; u8 p2[0xF6]; u32 w1B0, w1B4; u8 p3[0x15C]; u16 h314[0x92]; } Ch_hB948;
typedef struct { u8 p[0x831]; u8 b831; } Ob_hB948;
extern void func_800BC368_hB948(s32) asm("func_800BC368");
extern void func_800BC4A0_hB948(s16, s16, s32) asm("func_800BC4A0");
extern void func_800BC4F8_hB948(s16, s16, s32, s32) asm("func_800BC4F8");
extern void func_800BC3A0_hB948(s32, s32, s32, s32, u32) asm("func_800BC3A0");
extern void func_800BC614_hB948(s32) asm("func_800BC614");
extern s32 func_80022238_hB948(s32, s32) asm("func_80022238");
extern Bs_hB948 D_800DAF20_hB948 asm("D_800DAF20");
extern Ch_hB948 D_800DB078_hB948[] asm("D_800DB078");
extern Ob_hB948 *D_800DDB30_hB948 asm("D_800DDB30");
extern u8 D_800D8C98_hB948[] asm("D_800D8C98");
extern u8 D_800D8CD8_hB948[] asm("D_800D8CD8");
extern u8 D_800D8CC8_hB948[] asm("D_800D8CC8");
extern u8 D_800D8AB0_hB948[] asm("D_800D8AB0");
extern u8 D_800DA608_hB948[] asm("D_800DA608");
extern u8 D_800D947A_hB948 asm("D_800D947A");
extern u8 D_8006EB5C_hB948 asm("D_8006EB5C");
extern u8 D_800D8CD0_hB948[] asm("D_800D8CD0");
/* Draw the name plate of the target under the cursor. */
void func_800BB948(void) {
    u16 name[16];
    u16 *p;
    u8 *w;
    s32 ox;
    u16 *s;
    s32 n;
    s32 j;
    s32 i, x, off, c, f, x2;
    u8 one;
    Bs_hB948 *q;

    one = 0;
    q = &D_800DAF20_hB948;
    do { /* FAKE: only steers register allocation */
    } while (0);
    if ((q->bFB & 0xF) == 1) {
        for (i = 0; i < 15; i++) {
            name[i] = D_800DB078_hB948[D_800DAF20_hB948.bFA].h314[i];
        }
        if (D_800DDB30_hB948->b831 == 0) {
            for (i = 0; i < 15; i++) {
                if (name[i] == 100) {
                    name[i] = 0;
                    name[i + 1] = 0;
                    break;
                }
            }
        }
        one = 1;
        s = name;
        n = 0;
    } else {
        if ((q->bFB & 0xC0) == 0xC0) {
            off = 0;
        } else if (q->bFB & 0x80) {
            off = 15;
        } else {
            off = 30;
        }
        for (i = 0; i < 15; i++) {
            name[i] = D_800D8C98_hB948[off + i];
        }
        s = name;
        n = 0;
    }
    do {
    } while (s[n++]);
    func_800BC368_hB948(4);
    do { /* FAKE: only steers register allocation */
        x = 0;
        i = 0;
        ox = 10;
        w = D_800D8CD8_hB948;
again:
        p = &name[i];
        func_800BC4A0_hB948(x + ox, 0xA9, *p);
        if (*p) {
            x += w[*p - 0x5A];
        } else {
            x += 4;
        }
        i++;
        if (i < 15) goto again;
    } while (0);
    if (one) {
        if (D_800DB078_hB948[D_800DAF20_hB948.bFA].w1B0 & 0x400) {
            func_800BC368_hB948(0x10);
            func_800BC4A0_hB948(0xA, 0xB3, 0xC);
            if (!(D_800DB078_hB948[D_800DAF20_hB948.bFA].w1B0 & 0x400000)) {
                func_800BC4A0_hB948(0x37, 0xBB, 0xB);
            }
            func_800BC368_hB948(0x7C);
            func_800BC4A0_hB948(0x1E, 0xC5, D_800DB078_hB948[D_800DAF20_hB948.bFA].h14 >> 14);
            func_800BC4A0_hB948(0x30, 0xC6, 3);
            func_800BC4A0_hB948(0x48, 0xC5, D_800D8CC8_hB948[D_800D8AB0_hB948[D_800DB078_hB948[D_800DAF20_hB948.bFA].b1 >> 2]]);
            if (D_800DB078_hB948[D_800DAF20_hB948.bFA].w1B4 & 0x3F) {
                func_800BC4A0_hB948(0x50, 0xC5, D_800D8CC8_hB948[D_800D8AB0_hB948[D_800DB078_hB948[D_800DAF20_hB948.bFA].w1B4 & 0x3F]]);
            }
        }
        if (D_800DB078_hB948[D_800DAF20_hB948.bFA].w1B0 & 0x400000) {
            c = 0x808080;
            if (D_800DB078_hB948[D_800DAF20_hB948.bFA].h16 / 4 >= D_800DB078_hB948[D_800DAF20_hB948.bFA].hB8) {
                c = 0x4080;
            }
            if (D_800DB078_hB948[D_800DAF20_hB948.bFA].h16 / 8 >= D_800DB078_hB948[D_800DAF20_hB948.bFA].hB8) {
                c = 0x3080;
            }
            func_800BC368_hB948(0x10);
            func_800BC4F8_hB948(0x37, 0xBB, 0xB, c);
            func_800BC614_hB948(D_800DB078_hB948[D_800DAF20_hB948.bFA].hB8);
            for (j = 0, f = 0; j < 6; j++) {
                if (D_800DA608_hB948[j + 3] != 0 || f != 0 || j == 5) {
                    func_800BC4F8_hB948(j * 8 + 5, 0xBB, D_800DA608_hB948[j + 3] + 1, c);
                }
                f++;
            }
            func_800BC614_hB948(D_800DB078_hB948[D_800DAF20_hB948.bFA].h16);
            for (j = 0, f = 0, x2 = 0x3F0000; j < 6; j++) {
                if (D_800DA608_hB948[j + 3] != 0xFF || f != 0) {
                    func_800BC4F8_hB948(x2 >> 16, 0xBB, D_800DA608_hB948[j + 3] + 1, c);
                    f++;
                    x2 += 0x80000;
                }
            }
        } else {
            func_800BC368_hB948(4);
            for (j = 0; j < 4; j++) {
                func_800BC4A0_hB948(j * 6 + 0x1F, 0xBB, 5);
                func_800BC4A0_hB948(j * 6 + 0x3F, 0xBB, 5);
            }
        }
    }
    func_800BC368_hB948(0x74);
    func_800BC3A0_hB948(6, 0xA5, 3, 3, 0x80808080);
    if (D_800D947A_hB948 == 0) {
        func_800BC368_hB948(0x84);
        func_800BC4A0_hB948(0xF6, 0xE, D_8006EB5C_hB948 + 5);
        func_800BC4A0_hB948(0xF6, 0xE, D_800D8CD0_hB948[func_80022238_hB948(2, 3)]);
    }
}

typedef struct { s32 x, y, z; } V3_hBF74;
typedef struct { s16 x, y, z, w; } Sv_hBF74;
typedef struct { s16 m[3][3]; V3_hBF74 t; } Mt_hBF74;
typedef struct { u8 p[0x84]; s32 w84, w88, w8C; } W9_hBF74;
typedef struct { u8 p[0x190]; W9_hBF74 *w190; u8 p1[0x2A4]; } Pq_hBF74;
typedef struct { u8 p[0xF8]; u16 hF8; } Df_hBF74;
typedef struct { u8 p[8]; V3_hBF74 v; } Eb_hBF74;
extern s16 func_800BBF74_hBF74(void) asm("func_800BBF74");
extern void func_800BB948_hBF74(void) asm("func_800BB948");
extern u8 D_8006EB5C_hBF74 asm("D_8006EB5C");
extern u8 D_800DB032_hBF74 asm("D_800DB032");
extern Df_hBF74 D_800DAF20_hBF74 asm("D_800DAF20");
extern Pq_hBF74 D_800DB078_hBF74[] asm("D_800DB078");
extern V3_hBF74 D_8006EB68_hBF74 asm("D_8006EB68");
extern Mt_hBF74 *D_800A1274_hBF74 asm("D_800A1274");
extern u16 func_800BC594_hBF74(u16, u8) asm("func_800BC594");
extern void PushMatrix_hBF74(void) asm("PushMatrix");
extern void PopMatrix_hBF74(void) asm("PopMatrix");
extern void RotMatrixZYX_gte_hBF74(Sv_hBF74 *, Mt_hBF74 *) asm("RotMatrixZYX_gte");
extern void func_80097854_hBF74(W9_hBF74 *, s32, Sv_hBF74 **, Mt_hBF74 **) asm("func_80097854");
extern void SetRotMatrix_hBF74(Mt_hBF74 *) asm("SetRotMatrix");
extern void SetTransMatrix_hBF74(Mt_hBF74 *) asm("SetTransMatrix");
extern void RotTrans_hBF74(Sv_hBF74 *, V3_hBF74 *, s32 *) asm("RotTrans");
extern void CompMatrix_hBF74(Mt_hBF74 *, Mt_hBF74 *, Mt_hBF74 *) asm("CompMatrix");
extern void func_800BB720_hBF74(Mt_hBF74 *) asm("func_800BB720");
extern void memset_hBF74(void *, s32, s32) asm("memset");
s16 func_800BBF74_hBF74(void) {
    Mt_hBF74 m, m2;
    Sv_hBF74 r;
    Sv_hBF74 *x;
    Mt_hBF74 *y;
    s32 f;
    s32 i, n;

    memset_hBF74(&r, 0, 8);
    func_800BB948_hBF74();
    n = -1;
    if (D_8006EB5C_hBF74 != 1 || D_800DB032_hBF74 == 2) {
        PushMatrix_hBF74();
        for (i = 0; i < 9; i++) {
            if (func_800BC594_hBF74(D_800DAF20_hBF74.hF8, i)) {
                RotMatrixZYX_gte_hBF74(&r, &m);
                func_80097854_hBF74(D_800DB078_hBF74[i].w190, 0xE, &x, &y);
                m.t.x = D_800DB078_hBF74[i].w190->w84 >> 12;
                m.t.y = D_800DB078_hBF74[i].w190->w88 >> 12;
                m.t.z = D_800DB078_hBF74[i].w190->w8C >> 12;
                SetRotMatrix_hBF74(y);
                SetTransMatrix_hBF74(y);
                n++;
                RotTrans_hBF74(x, &D_8006EB68_hBF74, &f);
                m.t.x = ((Eb_hBF74 *)((u8 *)&D_8006EB68_hBF74 - 8))->v.x;
                m.t.y = ((Eb_hBF74 *)((u8 *)&D_8006EB68_hBF74 - 8))->v.y;
                m.t.z = ((Eb_hBF74 *)((u8 *)&D_8006EB68_hBF74 - 8))->v.z;
                CompMatrix_hBF74(D_800A1274_hBF74, &m, &m2);
                RotMatrixZYX_gte_hBF74(&r, &m2);
                func_800BB720_hBF74(&m2);
            }
        }
        PopMatrix_hBF74();
        return n;
    }
}

typedef struct { u8 p[4]; u8 r, g, b, code; s16 x0, y0, x1, y1, x2, y2; u32 pad; } Lf_hC130;
extern void func_800BC130_hC130(s16, s16, s16, s16, u8) asm("func_800BC130");
extern Lf_hC130 *D_1F800014_hC130 asm("D_1F800014");
extern void SetLineF3_hC130(Lf_hC130 *) asm("SetLineF3");
extern u8 D_800D8A7C_hC130[] asm("D_800D8A7C");
extern u8 *D_80086FB4_hC130 asm("D_80086FB4");
extern void AddPrim_hC130(void *, void *) asm("AddPrim");
void func_800BC130_hC130(s16 x, s16 y, s16 w, s16 h, u8 c) {
    s32 i;
    Lf_hC130 *p;

    for (i = 0; i < 2; i++) {
        p = D_1F800014_hC130;
        D_1F800014_hC130 = p + 1;
        SetLineF3_hC130(p);
        p->r = D_800D8A7C_hC130[c * 3];
        p->g = D_800D8A7C_hC130[c * 3 + 1];
        p->b = D_800D8A7C_hC130[c * 3 + 2];
        if (i != 0) {
            p->x0 = x;
            p->y0 = y;
            p->x1 = x;
            p->y1 = y + h - 1;
            p->x2 = x + w - 1;
            p->y2 = y + h - 1;
        } else {
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + w - 1;
            p->y1 = y;
            p->x2 = x + w - 1;
            p->y2 = y + h - 1;
        }
        AddPrim_hC130(D_80086FB4_hC130 + 0x4070, p);
    }
}

void func_80011554(u8 *);
void func_80011474(u8 *, s32);
void AddPrim_c(void *, void *) asm("AddPrim");
void SetDrawTPage(u8 *, s32, s32, s32);
void func_800BC274(s32 x, s32 y, s32 w, s32 h) {
    u8 *p = D_1F800014;
    D_1F800014 = p + 0x18;
    func_80011554(p);
    *(s16 *)(p + 0x8) = x;
    *(s16 *)(p + 0xA) = y;
    *(s16 *)(p + 0xC) = x + w;
    *(s16 *)(p + 0xE) = y;
    *(s16 *)(p + 0x10) = x;
    *(s16 *)(p + 0x12) = y + h;
    *(s16 *)(p + 0x14) = x + w;
    *(s16 *)(p + 0x16) = y + h;
    p[4] = 0x50;
    p[5] = 0x50;
    p[6] = 0x50;
    func_80011474(p, 1);
    AddPrim_c(D_80086FB4 + 0x4070, p);
    {
        u8 *t = D_1F800014;
        D_1F800014 = t + 8;
        SetDrawTPage(t, 0, 0, 0x40);
        AddPrim_c(D_80086FB4 + 0x4070, t);
    }
}

extern s32 D_800DAB08[];
extern s32 D_800DA620;
void func_80041F6C(s32);
void func_800BC368(u8 i) {
    s32 v = D_800DAB08[i >> 2];
    D_800DA620 = v;
    func_80041F6C(v);
}

void func_800BC3A0(s16 a0, s16 a1, s32 a2, s32 a3, s32 a4) {
    func_80042928(a0, a1, D_800DA620, a2, D_80086FB4 + 0x4070, a3, a4);
}

void func_800BC3F8(s16 a0, s16 a1, s32 a2, s32 a3, s32 a4) {
    func_80042928(a0, a1, D_800DA620, a2, D_80086FB4 + 0x4074, a3, a4);
}

extern s32 D_800DA620;
void func_80042928(s16, s16, s32, s32, void *, s32, s32);
void func_800BC450(s16 a0, s16 a1, s32 a2, s32 a3, s32 a4) {
    s32 buf[8];
    func_80042928(a0, a1, D_800DA620, a2, buf, a3, a4);
}

void func_800BC4A0(s16 a0, s16 a1, s32 a2) {
    func_80042928(a0, a1, D_800DA620, a2, D_80086FB4 + 0x4070, 0, 0x80808080);
}

extern u8 *D_80086FB4;
void func_800BC4F8(s16 a0, s16 a1, s32 a2, s32 a3) {
    func_80042928(a0, a1, D_800DA620, a2, D_80086FB4 + 0x4070, 0, a3);
}

extern u16 D_800D8D3C[];
u16 func_800BC54C(u8 i) {
    return D_800D8D3C[i];
}

extern u16 D_800D8D3C[];
u16 func_800BC56C(u8 i) {
    return ~D_800D8D3C[i];
}

u16 func_800BC594(u16 m, u8 i) {
    return D_800D8D3C[i] & m;
}

extern u32 D_800D8D5C[];
u32 func_800BC5B4(u8 i) {
    return D_800D8D5C[i];
}

extern u32 D_800D8D5C[];
u32 func_800BC5D4(u8 i) {
    return ~D_800D8D5C[i];
}

u32 func_800BC5F4(u32 m, u8 i) {
    return m & D_800D8D5C[i];
}

extern u8 D_800DA608[];
void func_800BC614(u32 a0) {
    u32 d = 100000000;
    s32 i;
    for (i = 0; i < 9; i++) {
        D_800DA608[i] = a0 / d;
        a0 = a0 % d;
        d /= 10;
    }
    for (i = 1; i < 9; i++) {
        if (D_800DA608[i] != 0) {
            if (D_800DA608[i - 1] == 0) D_800DA608[i - 1] = 0xFF;
            return;
        }
        D_800DA608[i - 1] = 0xFF;
    }
}

void func_8004A18C(u16, s32, s32, s32);
extern u8 D_800D8698;
extern u16 D_8006EBBE;
void func_800BC6C4(s32 a0) {
    S800DAF20 *d = &D_800DAF20;
    u8 ok = 1;
    if (d->b130 == 0) {
        return;
    }
    if (d->b100 == 0) {
        return;
    }
    if (D_800D8698) {
        ok = D_8006EBBE != 0x1D8;
    }
    if (ok) {
        func_8004A18C(a0, 0x800000, 0x80, 0x7F);
    }
}

u32 func_800BC744(u32 *p) {
    u32 n = p[0];
    u32 i;
    for (i = 0; i < n; i++) {
        p[i + 1] = (u32)p + p[i + 1];
    }
    return n;
}

typedef struct { u16 h0, h2, h4, h6; } Pd_hC77C;
extern void func_800BC77C_hC77C(void) asm("func_800BC77C");
extern Pd_hC77C D_8007E9E8_hC77C asm("D_8007E9E8");
extern u8 D_800DA618_hC77C[] asm("D_800DA618");
extern u8 D_8006B3F4_hC77C asm("D_8006B3F4");
extern u8 D_800DA6F1_hC77C asm("D_800DA6F1");
void func_800BC77C_hC77C(void) {
    s32 i;
    u32 a = D_8007E9E8_hC77C.h6;
    u32 b = D_8007E9E8_hC77C.h2;

    for (i = 0; i < 3; i++) {
        D_800DA618_hC77C[i] = 0;
        if (a & 0x2000) {
            D_800DA618_hC77C[i] = 1;
        } else if (a & 0x4000) {
            D_800DA618_hC77C[i] = 2;
        } else if (a & 0x8000) {
            D_800DA618_hC77C[i] = 3;
        } else if (a & 0x1000) {
            D_800DA618_hC77C[i] = 4;
        } else if (b & 0x20) {
            D_800DA618_hC77C[i] = 5;
        } else if (a & 0x40) {
            D_800DA618_hC77C[i] = 6;
        } else if (a & 0x10) {
            D_800DA618_hC77C[i] = 8;
        } else if (a & 0x80) {
            D_800DA618_hC77C[i] = 7;
        } else if (a & 8) {
            D_800DA618_hC77C[i] = 10;
        } else if (a & 0x400) {
            if (D_8006B3F4_hC77C != 0) {
                D_800DA618_hC77C[i] = 13;
            } else {
                D_800DA618_hC77C[i] = 6;
            }
        } else if (a & 4) {
            D_800DA618_hC77C[i] = 9;
        } else if (a & 1) {
            D_800DA618_hC77C[i] = 11;
        } else if (a & 2) {
            D_800DA618_hC77C[i] = 12;
        } else if (a & 0x200) {
            if (D_8006B3F4_hC77C != 0) {
                D_800DA618_hC77C[i] = 14;
            } else {
                D_800DA618_hC77C[i] = 5;
            }
        } else if (a & 0x800) {
            D_800DA618_hC77C[i] = 15;
        } else if (a & 0x100) {
            D_800DA618_hC77C[i] = 16;
        }
    }
    if (D_800DA6F1_hC77C == 0) {
        D_800DA618_hC77C[0] = 0;
        D_800DA618_hC77C[1] = 0;
    }
}

typedef struct { s32 x; s32 off[1]; } S5783C;
extern S5783C D_8005783C;
extern u8 D_800DDB38[];
u8 *func_800BC8DC(s32 a0, s32 a1) {
    u8 *b;
    if (a0 == 4) {
        u32 k = a1 - 0xC7;
        if (k < 3) {
            return D_800DDB38 + k * 12;
        }
    }
    b = (u8 *)&D_8005783C + D_8005783C.off[a0];
    return b + ((u16 *)b)[a1];
}

typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x2E6]; u16 h314[0x10]; u16 h334[0x82]; } Pl_hC940;
extern Pl_hC940 D_800DB078_hC940[] asm("D_800DB078");
extern u16 D_8006EBBE_hC940 asm("D_8006EBBE");
extern u8 *func_800BC8DC_hC940(u8, u8) asm("func_800BC8DC");
extern u8 D_800719B0_hC940[][16] asm("D_800719B0");
extern u8 D_8006400C_hC940[] asm("D_8006400C");
extern u8 D_800D8DDC_hC940[] asm("D_800D8DDC");
void func_800BC940(u8 a, u8 m, u8 c, u8 d) {
    u8 *nw;
    u8 b[0x16];
    s32 i, n;
    u8 *s;
    u8 f;
    u8 k;
    u32 lv;

    for (i = 0; i < 0xB; i++) {
        D_800DB078_hC940[a].h334[i] = 0;
        D_800DB078_hC940[a].h314[i] = 0;
    }
    {
        u8 *w;

        for (i = 0x15, w = &b[0x15]; i >= 0; i--) *w-- = 0;
    }
    if (c) {
        if (D_8006EBBE_hC940 != 0x1DD) {
            s = func_800BC8DC_hC940(6, m);
        } else {
            lv = D_800DB078_hC940[a].b2D;
            if (lv >= 0x2C) lv = 0x2B;
            s = D_800719B0_hC940[lv];
        }
        i = 0;
        while (*s) {
            D_800DB078_hC940[a].h334[i] = b[i] = *s;
            s++;
            i++;
        }
        if (d) {
            b[i] = 0x20;
            D_800DB078_hC940[a].h334[i] = 0x20;
            D_800DB078_hC940[a].h334[i + 1] = b[i + 1] = d + 0x31;
        }
    } else {
        nw = D_800719B0_hC940[m];
        if (D_800DB078_hC940[a].b2D == 0x31 || D_800DB078_hC940[a].b2D == 0x33) nw = func_800BC8DC_hC940(1, 0x31);
        if (m == 1 && D_8006EBBE_hC940 == 0x186) nw = D_8006400C_hC940;
        for (i = 0; i < 0xC; i++, nw++) {
            D_800DB078_hC940[a].h334[i] = b[i] = *nw;
        }
    }
    i = 0;
    f = 1;
    n = 0;
    while (1) {
        if (*(volatile u8 *)&b[i] != 0) { /* FAKE: volatile keeps the second load */
            k = b[i];
        } else {
            f = 0;
        }
        if (!f) break;
        i++;
        D_800DB078_hC940[a].h314[n] = D_800D8DDC_hC940[k - 0x20];
        n++;
    }
}

void func_800BCC7C(void) {
}

u16 func_800BC594(u16, u8);
extern u16 D_800DDF40;
void func_800BCC84(void) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (func_800BC594(D_800DDF40, i)) {
            *(u16 *)(D_800DB078[i].p190 + 0x7E) &= 0xFFFD;
            if (D_800DB078[i].hB8 != 0 && !(D_800DB078[i].w1B0 & 0x80) && D_800DB078[i].h1C8 == 0) {
                *(u16 *)(D_800DB078[i].p190 + 0x7E) &= 0xFFFC;
            }
        }
    }
}

void func_800C85DC(void);
void func_800BCC84(void);
void func_800BCD44(void) {
    func_800C85DC();
    func_800BCC84();
}

typedef struct { s16 x, y, z; } V3_hCD6C;
typedef struct { u8 b0, b1; s16 h2; u8 p[4]; u8 b8, b9, bA, bB; } Sh_hCD6C;
typedef struct { u8 p[0x84]; s32 w84, w88, w8C; u8 p1[0x132]; s16 h1C2; } Mo_hCD6C;
typedef struct { u8 p[4]; u16 h4, h6, h8; u8 p1[0x1A]; Mo_hCD6C *w24; u8 p2[7]; u8 b2F; u8 p3[0x408]; } Ch_hCD6C;
typedef struct { u8 p[0xFA]; u8 bFA, bFB, p1[5], b101, p2[0xE]; s16 h110; u8 b112, p3[7], b11A; } Bs_hCD6C;
extern u8 func_80032A08_hCD6C(s32) asm("func_80032A08");
extern u8 func_8002A040_hCD6C(s32) asm("func_8002A040");
extern void func_8002E430_hCD6C(s32, s32, s32, s32, s32) asm("func_8002E430");
extern void func_8002E2EC_hCD6C(s32, s32, s32, s32, s32) asm("func_8002E2EC");
extern void func_800329B8_hCD6C(u32) asm("func_800329B8");
extern void func_80033074_hCD6C(s32) asm("func_80033074");
extern void func_800318BC_hCD6C(void) asm("func_800318BC");
extern void func_80032E60_hCD6C(V3_hCD6C *, V3_hCD6C *, s32, s32) asm("func_80032E60");
extern void func_80032D78_hCD6C(s32) asm("func_80032D78");
extern void func_80029F58_hCD6C(s32) asm("func_80029F58");
extern s32 func_80025114_hCD6C(s32) asm("func_80025114");
extern s32 func_80025044_hCD6C(s32) asm("func_80025044");
extern void func_8003BC80_hCD6C(s32) asm("func_8003BC80");
extern void func_800A9F54_hCD6C(void *, void *, s32) asm("func_800A9F54");
extern s32 D_800D8F88_hCD6C asm("D_800D8F88");
extern Sh_hCD6C *D_800D8F6C_hCD6C[4] asm("D_800D8F6C");
extern Sh_hCD6C *D_800D8F74_hCD6C asm("D_800D8F74");
extern Bs_hCD6C D_800DAF20_hCD6C asm("D_800DAF20");
extern u8 D_800DB032_hCD6C asm("D_800DB032");
extern u8 D_8006EB5C_hCD6C asm("D_8006EB5C");
extern s32 D_800D8F84_hCD6C asm("D_800D8F84");
extern V3_hCD6C D_8006B214_hCD6C asm("D_8006B214");
extern V3_hCD6C D_8006B21C_hCD6C asm("D_8006B21C");
extern s16 D_8006B230_hCD6C asm("D_8006B230");
extern s32 D_8006B234_hCD6C asm("D_8006B234");
extern s16 D_8006B22C_hCD6C asm("D_8006B22C");
extern u8 D_800D8F8C_hCD6C asm("D_800D8F8C");
extern Ch_hCD6C D_800DB1E4_hCD6C[] asm("D_800DB1E4");
extern u8 D_800DDD38_hCD6C[][48] asm("D_800DDD38");
#define CP_hCD6C(d, s) (d.x = s.x, d.y = s.y, d.z = s.z)

/* Start the next camera shot of the attack that is being played. */
void func_800BCD6C(void) {
    u8 unused1[8];
    V3_hCD6C eye, at, sv1, sv2;
    u8 unused2[40];
    Sh_hCD6C *p;
    Ch_hCD6C *c;
    u8 go;
    s32 d, a;

    if (func_80032A08_hCD6C(0)) return;
    if (func_8002A040_hCD6C(0)) return;
    if (D_800D8F88_hCD6C) {
        func_8002E430_hCD6C(0, 0, 0, -1, 10);
        func_8002E2EC_hCD6C(0, 0, 0, -1, 10);
        D_800D8F88_hCD6C = 0;
    }
    p = D_800D8F6C_hCD6C[D_800DAF20_hCD6C.b112];
    go = 1;
    if (D_800DAF20_hCD6C.b101 == 0xFF) return;
    if (D_800DAF20_hCD6C.b112 == 1 && D_800DAF20_hCD6C.b101 == D_800DAF20_hCD6C.bFA) {
        p = D_800D8F6C_hCD6C[3];
    }
    if ((D_800DB032_hCD6C == 1 || D_800DB032_hCD6C == 2) && (D_8006EB5C_hCD6C == 0 || D_800DB032_hCD6C == 2)) {
        if (D_800D8F84_hCD6C == 0) {
            CP_hCD6C(sv1, D_8006B214_hCD6C);
            CP_hCD6C(sv2, D_8006B21C_hCD6C);
            func_800329B8_hCD6C(0x306E657A);
            CP_hCD6C(eye, D_8006B214_hCD6C);
            CP_hCD6C(at, D_8006B21C_hCD6C);
            CP_hCD6C(D_8006B214_hCD6C, sv1);
            CP_hCD6C(D_8006B21C_hCD6C, sv2);
            d = D_8006B234_hCD6C;
            func_80033074_hCD6C(D_8006B230_hCD6C);
            D_8006B22C_hCD6C = 0;
            func_800318BC_hCD6C();
            func_80032E60_hCD6C(&eye, &at, d, 0x40);
            D_800D8F84_hCD6C = 1;
            D_800D8F8C_hCD6C = 0xFF;
        }
        p = D_800D8F74_hCD6C;
        go = 0;
    } else {
        func_80032D78_hCD6C(0);
        func_80029F58_hCD6C(0);
    }
    if (!go) return;
    D_800D8F84_hCD6C = 0;
    if (p->bB) return;
    if (D_800DAF20_hCD6C.b11A == 0xFF && (p->b0 & 2)) return;
    c = &D_800DB1E4_hCD6C[!(p->b0 & 2) ? D_800DAF20_hCD6C.b101 : D_800DAF20_hCD6C.b11A];
    a = (((c->b2F + p->b1) & 0x3F) << 6) + D_800DAF20_hCD6C.h110 * p->b8;
    if (!(p->b0 & 1)) {
        D_8006B214_hCD6C.x = (c->w24->w84 - func_80025114_hCD6C(a) * p->h2) >> 12;
        D_8006B214_hCD6C.y = c->w24->h1C2 + (c->w24->w88 >> 12) - 0x100;
        D_8006B214_hCD6C.z = (c->w24->w8C + func_80025044_hCD6C(a) * p->h2) >> 12;
        c = &D_800DB1E4_hCD6C[!(p->b0 & 2) ? D_800DAF20_hCD6C.b101 : D_800DAF20_hCD6C.b11A];
    } else {
        c = &D_800DB1E4_hCD6C[D_800DAF20_hCD6C.bFA];
    }
    if (!(p->b0 & 1)) {
        if (p->bA == 0) {
            D_8006B21C_hCD6C.x = c->w24->w84 >> 12;
            D_8006B21C_hCD6C.y = (c->w24->w88 >> 12) + c->w24->h1C2 * 2 / 3;
            D_8006B21C_hCD6C.z = c->w24->w8C >> 12;
        } else {
            D_8006B21C_hCD6C.x = c->h4;
            D_8006B21C_hCD6C.y = c->h6;
            D_8006B21C_hCD6C.z = c->h8;
        }
    }
    if (!(p->b0 & 1)) {
        func_80033074_hCD6C(0x200);
        D_8006B22C_hCD6C = 0;
        func_8003BC80_hCD6C(0);
        func_800318BC_hCD6C();
        D_800D8F8C_hCD6C = 0xFF;
    } else if (D_800D8F8C_hCD6C != D_800DAF20_hCD6C.bFA) {
        func_800A9F54_hCD6C(D_800DDD38_hCD6C[D_800DAF20_hCD6C.b101], D_800DDD38_hCD6C[D_800DAF20_hCD6C.bFA], 0x14);
        D_800D8F8C_hCD6C = D_800DAF20_hCD6C.bFA;
    }
}

u8 func_800C9B7C(u8);
void func_800C8144(void);
extern u8 D_800DAC48;
extern u8 D_800DDD30;
extern s32 D_800D8F8C;
extern void (*D_800D8EB4[])(s32);
typedef struct {
    u8 pad0[0x58]; u8 b58; u8 pad1[3]; s16 h5C; u8 pad2[8]; u8 b66; u8 b67; s16 h68;
    u8 pad3[0x16]; u8 b80; u8 pad4[0x69]; u8 bEA; u8 pad5[0x15]; u8 b100; u8 b101; u8 b102; u8 b103;
    u8 pad6[4]; u8 b108; u8 b109; u8 b10A; u8 b10B; u8 pad7[0xC]; u8 b118;
} SBD2BC;
extern SBD2BC D_800DAF20_w asm("D_800DAF20");

void func_800BD2BC(u8 a0) {
    SBD2BC *d;
    u8 s;
    u8 r;

    if (D_800DAC48 == 0) {
        d = &D_800DAF20_w;
        s = d->b10B;
        if (s == a0) {
            if (d->b100 == 0) {
                d->bEA = 0;
                return;
            }
            if (D_800DDD30 == 1) {
                D_800DDD30 = 2;
            }
            if (d->b118 != 0) {
                d->b66 = 0xFF;
                d->h68 = 0xFF;
                d->b109 = 0;
                d->b67 = 0;
                d->b80 = 0;
                d->h5C = 0x153;
                d->b58 = 0;
                func_800C8144();
                d->bEA = 0;
                ((u8 *)&D_800D8F8C)[1] = 1;
                return;
            }
            if (((u8 *)&D_800D8F8C)[1] != 0) {
                func_800BC6C4(0x16);
                ((u8 *)&D_800D8F8C)[1] = 0;
            }
            d->b101 = a0;
            r = func_800C9B7C(s);
            if (r == 0) {
                d->b10A = 0;
                D_800D8EB4[d->b103 * 4 + d->b108](d->b108);
                if (d->b10A == 0) return;
                d->b10B = d->b10A - 1;
            } else {
                d->b10B = r - 1;
            }
        }
    }
}

void func_80029D70_b(s32, s32, void *) asm("func_80029D70");
void func_800BD2BC(u8);
typedef struct { u8 pad[0x11]; u8 b11; u8 pad2[2]; } SD414;
extern SD414 D_800DA728_d[] asm("D_800DA728");
extern u8 D_800DABD8[];
extern u8 D_8006B3F4;
extern u8 D_800DA618;
extern u8 D_800DAA50;
void func_800BD414(void) {
    s32 i;
    if (D_8006B3F4 && D_800DA618 == 0xD) {
        S800DAF20 *d = &D_800DAF20;
        u8 k;
        if (d->b100) {
            d->b100 = 0;
            k = d->b101;
            D_800DA728_d[k].b11 = 0;
            D_800DABD8[d->b101] = 0;
            func_80029D70_b(1, k, d);
            D_800DAA50 = 0;
        } else {
            d->b100 = 1;
            k = d->b101;
            D_800DA728_d[k].b11 = 1;
            D_800DABD8[d->b101] = 1;
            func_80029D70_b(3, k, d);
            D_800DAA50 = 1;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_800BC594(D_800DDF40, i)) func_800BD2BC(i);
    }
}

extern u8 D_800DB028;
void func_800BC368(u8);
void func_800BC3A0(s16, s16, s32, s32, s32);
void func_800BD548(void) {
    s32 n = D_800DB028 + 1;
    func_800BC368(0);
    func_800BC3A0(0x12C, 0x16, n, 2, 0x60606060);
}

typedef struct { u8 b0, b1; u8 p[0x16C]; s16 h16E; u8 p0[0x64]; u16 h1D4[0x50]; u8 p1[0x1C4]; } Pq_hD598;
typedef struct { u8 p[0x58]; u8 b58, b59, b5A, b5B; u8 p1[6]; u16 h62; u8 b64; u8 p2[0x2F]; u8 b94[0x50]; s16 hE4; u8 p3[5]; u8 bEB; u8 p4[0x15]; u8 b101; } Dg_hD598;
typedef struct { u8 p[5]; u8 b5; u8 p1[0x26]; } It_hD598;
extern void func_800BD598_hD598(void) asm("func_800BD598");
extern Dg_hD598 D_800DAF20_hD598 asm("D_800DAF20");
extern u16 D_800DA790_hD598[][80] asm("D_800DA790");
extern It_hD598 *D_800DDEF0_hD598 asm("D_800DDEF0");
extern u8 D_800D8AB0_hD598[] asm("D_800D8AB0");
extern Pq_hD598 D_800DB078_hD598[] asm("D_800DB078");
void func_800BD598_hD598(void) {
    s32 c = 1;
    u8 f;
    It_hD598 *e;
    s32 i;
    Dg_hD598 *d = &D_800DAF20_hD598;

    if (d->b5B != 0) {
        switch (d->b58) {
        case 0:
            d->b59 = d->bEB;
            if (d->b59 == 0) {
                d->h62 = 0;
            } else {
                d->h62 = 0x3C;
            }
            d->b58 = 3;
        case 3:
            c = 0;
            break;
        case 4:
            break;
        }
    }
    if (c) {
        for (i = 0; i < 10; i++) {
            d->b94[i] = 0;
            if (D_800DA790_hD598[D_800DAF20_hD598.b101][d->hE4 * 10 + i] != 0) {
                s32 id = D_800DA790_hD598[D_800DAF20_hD598.b101][d->hE4 * 10 + i];
                e = &D_800DDEF0_hD598[id];
                if (id == 0x150) {
                    e->b5 = (e->b5 & 3) | (D_800DB078_hD598[i].b1 & 0xFC);
                }
                f = e->b5 & 0xFC;
                if ((e->b5 & 0xFC) == 0xFC) {
                    d->b94[i] = D_800D8AB0_hD598[0x21];
                } else {
                    d->b94[i] = D_800D8AB0_hD598[f >> 2];
                }
                if (D_800DB078_hD598[D_800DAF20_hD598.b101].h1D4[d->hE4 * 10 + i] & 0x81) {
                    d->b94[i] += 7;
                }
            }
        }
        d->b58 = 2;
        d->b5B = 1;
        d->b5A = 0;
        d->b59 = d->bEB;
    }
}

typedef struct { u8 b0, b1; u8 p[0x16C]; s16 h16E; u8 p0[0x64]; u16 h1D4[0x50]; u8 p1[0x1C4]; } Pq_hD780;
typedef struct { u8 p[0x58]; u8 b58, b59, b5A, b5B; u8 p1[6]; u16 h62; u8 b64; u8 p2[0x2F]; u8 b94[0x50]; s16 hE4; u8 p3[5]; u8 bEB; u8 p4[0x15]; u8 b101; } Dg_hD780;
typedef struct { u8 p[5]; u8 b5; u8 p1[0x26]; } It_hD780;
extern Dg_hD780 D_800DAF20_hD780 asm("D_800DAF20");
extern u16 D_800DA790_hD780[][80] asm("D_800DA790");
extern It_hD780 *D_800DDEF0_hD780 asm("D_800DDEF0");
extern u8 D_800D8A8C_hD780[] asm("D_800D8A8C");
extern Pq_hD780 D_800DB078_hD780[] asm("D_800DB078");
extern u32 D_800DAEF0_hD780 asm("D_800DAEF0");
extern void func_800BD598_hD780(void) asm("func_800BD598");
extern void func_800BC368_hD780(u8) asm("func_800BC368");
extern void func_800BC3A0_hD780(s16, s16, s32, s32, s32) asm("func_800BC3A0");
void func_800BD780(void) {
    s32 i, j, k, t;
    s32 id;
    u8 c;
    It_hD780 *e;
    Dg_hD780 *g = &D_800DAF20_hD780;
    s32 b = D_800DAEF0_hD780 & 0x1F;

    if (g->b5A != 0) {
        func_800BD598_hD780();
    }
    g->b64++;
    if (g->b64 > 8) {
        do { /* FAKE: only steers register allocation */
            g->b64 = 8;
        } while (0);
    }
    for (i = 0; i < g->b64; i++) {
        k = i > D_800DB078_hD780[D_800DAF20_hD780.b101].h16E;
        for (j = 0; j < 10; j++) {
            if (D_800DA790_hD780[D_800DAF20_hD780.b101][i * 10 + j] != 0) {
                id = D_800DA790_hD780[D_800DAF20_hD780.b101][i * 10 + j];
                e = &D_800DDEF0_hD780[id];
                if ((e->b5 & 0xFC) == 0xFC) {
                    t = 0x21;
                } else {
                    t = (e->b5 & 0xFC) >> 2;
                }
                c = D_800D8A8C_hD780[t];
                if (c != 0) {
                    if (i == g->hE4 && b >= 0x10) {
                        c = 0x50;
                    }
                    func_800BC368_hD780(c);
                    func_800BC3A0_hD780(i * 0xF + 0xA0, j * 7 + 0x48, 1, k, 0x80808080);
                }
            }
        }
    }
}

extern u8 *D_800723E0_p asm("D_800723E0");

void func_800BD980(s32 a0, s32 a1, u16 *a2) {
    u8 *buf;
    u8 *p;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    k = a0 * 11;
    buf = (u8 *)func_8003D8F4(0x100, 1, 3);
    p = buf;
    s = (u16 *)(D_800723E0_p + k * 2);
    for (i = 0; i < 16; i++, s++) {
        for (j = 15; j >= 8; j--) {
            *p++ = (*s >> j) & 1;
        }
        for (j = 7; j >= 0; j--) {
            *p++ = (*s >> j) & 1;
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 16; j++) {
            a2[i * 4 + j / 4] |= buf[i * 16 + j] << ((j % 4) * 4 + a1);
        }
    }
    func_8003D504(buf);
}

typedef struct { s16 x, y, w, h; } Rc_hDACC;
extern u8 func_800BDACC_hDACC(s32, s32, s32, s32, u8, s32, s32, s32, s32) asm("func_800BDACC");
extern u8 D_800D9CB8_hDACC[] asm("D_800D9CB8");
extern void bzero_hDACC(void *, s32) asm("bzero");
extern u8 *func_800BC8DC_hDACC(s32, s32) asm("func_800BC8DC");
extern u8 D_80072580_hDACC[] asm("D_80072580");
extern void func_800BD980_hDACC(s32, s32, s32) asm("func_800BD980");
extern void LoadImage_hDACC(Rc_hDACC *, s32) asm("LoadImage");
u8 func_800BDACC_hDACC(s32 str, s32 a, s32 b, s32 y, u8 flip, s32 c, s32 d, s32 e, s32 f) {
    Rc_hDACC r;
    s32 x, n, k, i, j, ch;
    u8 fl, go, total;
    u8 *s;

    total = 0;
    bzero_hDACC(D_800D9CB8_hDACC, 0x10);
    fl = flip ^ 1;
    if (flip == 0) {
        n = 6;
        s = func_800BC8DC_hDACC(2, str);
    } else {
        n = 3;
        s = func_800BC8DC_hDACC(4, str);
    }
    for (i = 0; i < n; i++) {
        j = 0;
        go = 1;
        if (str != 0) {
            while (go && j < 4) {
                if (*s >= 0x20) {
                    ch = *s++ - 0x20;
                    switch (i) {
                    case 0:
                        func_800BD980_hDACC(ch, j, a);
                        total += D_80072580_hDACC[ch];
                        break;
                    case 1:
                        func_800BD980_hDACC(ch, j, b);
                        total += D_80072580_hDACC[ch];
                        break;
                    case 2:
                        func_800BD980_hDACC(ch, j, c);
                        total += D_80072580_hDACC[ch];
                        break;
                    case 3:
                        func_800BD980_hDACC(ch, j, d);
                        total += D_80072580_hDACC[ch];
                        break;
                    case 4:
                        func_800BD980_hDACC(ch, j, e);
                        total += D_80072580_hDACC[ch];
                        break;
                    case 5:
                        func_800BD980_hDACC(ch, j, f);
                        total += D_80072580_hDACC[ch];
                        break;
                    }
                    j++;
                } else {
                    go = 0;
                }
            }
        }
        x = fl * 32 + 0x2C0;
        r.x = i * 4 + x;
        r.y = y * 12 + 0x100;
        r.w = 4;
        r.h = 12;
        switch (i) {
        case 0:
            LoadImage_hDACC(&r, a);
            break;
        case 1:
            LoadImage_hDACC(&r, b);
            break;
        case 2:
            LoadImage_hDACC(&r, c);
            break;
        case 3:
            LoadImage_hDACC(&r, d);
            break;
        case 4:
            LoadImage_hDACC(&r, e);
            break;
        case 5:
            LoadImage_hDACC(&r, f);
            break;
        }
    }
    return total;
}

void func_800BDACC(s32, s32, s32, s32, u8, s32, s32, s32, s32);
void func_800BDD54(s32 a0, s32 a1, s32 a2, s32 a3, u8 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    func_800BDACC(a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

extern s32 D_800D9D98;
extern s32 D_800D9DA8;
extern s32 D_800D9DB8;
void func_800BDACC(s32, s32, s32, s32, u8, s32, s32, s32, s32);
void func_800BDD98(s32 a0, s32 a1, s32 a2, s32 a3, u8 a4, s32 a5) {
    func_800BDACC(a0, a1, a2, a3, a4, a5, D_800D9D98, D_800D9DA8, D_800D9DB8);
}

typedef struct { u8 p[0x66]; u8 b66, b67; u8 p1[4]; u8 b6C[10]; u8 b76[10]; u8 p2[0x64]; s16 hE4; } Ga_hDDE8;
extern void func_800BDDE8_hDDE8(void) asm("func_800BDDE8");
extern Ga_hDDE8 D_800DAF20_hDDE8 asm("D_800DAF20");
extern s32 D_800D9CD8_hDDE8[] asm("D_800D9CD8");
extern s32 D_800D9D18_hDDE8[] asm("D_800D9D18");
extern s32 D_800D9D58_hDDE8[] asm("D_800D9D58");
extern s32 func_8003D8F4_hDDE8(s32, s32, s32) asm("func_8003D8F4");
extern void bzero_hDDE8(s32, s32) asm("bzero");
extern u8 D_800DB021_hDDE8 asm("D_800DB021");
extern u16 D_800DA790_hDDE8[][80] asm("D_800DA790");
extern u8 func_800BDD98_hDDE8(s32, s32, s32, s32, s32, s32) asm("func_800BDD98");
extern void func_8003D504_hDDE8(s32) asm("func_8003D504");
extern void DrawSync_hDDE8(s32) asm("DrawSync");
void func_800BDDE8_hDDE8(void) {
    Ga_hDDE8 *g = &D_800DAF20_hDDE8;
    s32 i, a, b, t;

    if (g->hE4 != g->b66) {
        switch (g->b67) {
        case 0:
            a = 0;
            b = 3;
            break;
        case 1:
            a = 3;
            b = 6;
            break;
        case 2:
            a = 6;
            b = 9;
            break;
        case 3:
            a = 9;
            b = 10;
            break;
        }
        for (i = a; i < b; i++) {
            D_800D9CD8_hDDE8[i] = func_8003D8F4_hDDE8(0x100, 1, 3);
            D_800D9D18_hDDE8[i] = func_8003D8F4_hDDE8(0x100, 0, 3);
            D_800D9D58_hDDE8[i] = func_8003D8F4_hDDE8(0x100, 0, 3);
            bzero_hDDE8(D_800D9CD8_hDDE8[i], 0x100);
            bzero_hDDE8(D_800D9D18_hDDE8[i], 0x100);
            bzero_hDDE8(D_800D9D58_hDDE8[i], 0x100);
            g->b76[i] = g->b6C[i] = func_800BDD98_hDDE8(D_800DA790_hDDE8[D_800DB021_hDDE8][g->hE4 * 10 + i], D_800D9CD8_hDDE8[i], D_800D9D18_hDDE8[i], i, 1, D_800D9D58_hDDE8[i]);
            t = 0x30 - g->b6C[i] / 2;
            g->b6C[i] = t;
            t += 0xC;
            g->b76[i] += t;
        }
        for (i = a; i < b; i++) {
            func_8003D504_hDDE8(D_800D9CD8_hDDE8[i]);
            func_8003D504_hDDE8(D_800D9D18_hDDE8[i]);
            func_8003D504_hDDE8(D_800D9D58_hDDE8[i]);
        }
        if (++g->b67 == 4) {
            g->b67 = 0;
            g->b66 = g->hE4;
            DrawSync_hDDE8(0);
        }
    }
}

typedef struct { u8 p[0x58]; u8 b58; u8 p1[0xD]; u8 b66, b67; s16 h68; u8 p2[0x16]; u8 b80; u8 p3[0x63]; s16 hE4; u8 p4[0x1B]; u8 b101; u8 p5[4]; s16 h106; } Dg_hE098;
struct Tq { u16 a[80]; };
typedef struct { u8 b0, b1, b2, len; u8 r, g, b, code; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_hE098;
typedef struct { u8 b0, b1, b2, len; u32 code; } Dt_hE098;
extern void func_800BE098_hE098(void) asm("func_800BE098");
extern Dg_hE098 D_800DAF20_hE098 asm("D_800DAF20");
extern s32 D_800D9CD8_hE098[] asm("D_800D9CD8");
extern s32 D_800D9D18_hE098[] asm("D_800D9D18");
extern s32 D_800D9D58_hE098[] asm("D_800D9D58");
extern s32 D_800D9D98_hE098[] asm("D_800D9D98");
extern s32 D_800D9DA8_hE098[] asm("D_800D9DA8");
extern s32 D_800D9DB8_hE098[] asm("D_800D9DB8");
extern s32 func_8003D8F4_hE098(s32, s32, s32) asm("func_8003D8F4");
extern void bzero_hE098(s32, s32) asm("bzero");
extern void DrawSync_hE098(s32) asm("DrawSync");
extern void func_8003D504_hE098(s32) asm("func_8003D504");
extern void func_800BDD54_hE098(s32, s32, s32, s32, u8, s32, s32, s32, s32) asm("func_800BDD54");
extern struct Tq D_800DA790_hE098[] asm("D_800DA790");
extern u8 *D_1F800014_hE098 asm("D_1F800014");
extern u8 *D_80086FB4_hE098 asm("D_80086FB4");
extern u8 D_80072580_hE098[] asm("D_80072580");
extern u8 *func_800BC8DC_hE098(s32, s32) asm("func_800BC8DC");
extern u16 GetClut_hE098(s32, s32) asm("GetClut");
extern u16 GetTPage_hE098(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_hE098(void *, void *) asm("AddPrim");
extern void func_800BC368_hE098(u8) asm("func_800BC368");
extern void func_800BC3A0_hE098(s16, s16, s32, s32, s32) asm("func_800BC3A0");
void func_800BE098_hE098(void) {
    s32 n, i, j, x;
    u8 *str;
    Sp_hE098 *p;
    Dt_hE098 *d;
    Dg_hE098 *q = &D_800DAF20_hE098;

    if (q->b58 == 0) {
        if (q->h68 != q->h106 && q->hE4 == q->b66) {
            n = q->b80;
            D_800D9CD8_hE098[n + 11] = func_8003D8F4_hE098(0x100, 1, 3);
            D_800D9D18_hE098[n + 11] = func_8003D8F4_hE098(0x100, 0, 3);
            D_800D9D58_hE098[n] = func_8003D8F4_hE098(0x100, 1, 3);
            D_800D9D98_hE098[n] = func_8003D8F4_hE098(0x100, 1, 3);
            D_800D9DA8_hE098[n] = func_8003D8F4_hE098(0x100, 1, 3);
            D_800D9DB8_hE098[n] = func_8003D8F4_hE098(0x100, 1, 3);
            bzero_hE098(D_800D9CD8_hE098[n + 11], 0x100);
            bzero_hE098(D_800D9D18_hE098[n + 11], 0x100);
            bzero_hE098(D_800D9D58_hE098[n], 0x100);
            bzero_hE098(D_800D9D98_hE098[n], 0x100);
            bzero_hE098(D_800D9DA8_hE098[n], 0x100);
            bzero_hE098(D_800D9DB8_hE098[n], 0x100);
            func_800BDD54_hE098(D_800DA790_hE098[q->b101].a[q->hE4 * 10 + q->h106] * 3 + n, D_800D9CD8_hE098[n + 11], D_800D9D18_hE098[n + 11], n, 0, D_800D9D58_hE098[n], D_800D9D98_hE098[n], D_800D9DA8_hE098[n], D_800D9DB8_hE098[n]);
            DrawSync_hE098(0);
            func_8003D504_hE098(D_800D9CD8_hE098[n + 11]);
            func_8003D504_hE098(D_800D9D18_hE098[n + 11]);
            func_8003D504_hE098(D_800D9D58_hE098[n]);
            func_8003D504_hE098(D_800D9D98_hE098[n]);
            func_8003D504_hE098(D_800D9DA8_hE098[n]);
            func_8003D504_hE098(D_800D9DB8_hE098[n]);
            q->h68 = 0xFF;
            q->b80++;
            if (q->b80 >= 3) {
                q->h68 = q->h106;
            }
        }
        for (n = 0; n < q->b80; n++) {
            str = func_800BC8DC_hE098(2, D_800DA790_hE098[D_800DAF20_hE098.b101].a[q->hE4 * 10 + D_800DAF20_hE098.h106] * 3 + n);
            x = 0;
            for (i = 0; i < 0x18; i++) {
                p = (Sp_hE098 *)D_1F800014_hE098;
                D_1F800014_hE098 = (u8 *)(p + 1);
                p->len = 4;
                p->code = 0x64;
                p->r = 0x80;
                p->g = 0x80;
                p->b = 0x80;
                p->x = x + 0x93;
                p->y = n * 13 + 0x10;
                p->w = 0xC;
                p->h = 0xC;
                p->u = i / 4 * 16 - 0x80;
                p->v = n * 12;
                p->clut = GetClut_hE098(i % 4 * 16 + 0x100, 0xFF);
                AddPrim_hE098(D_80086FB4_hE098 + 0x4070, p);
                x += D_80072580_hE098[*str - 0x20];
                str++;
                d = (Dt_hE098 *)D_1F800014_hE098;
                D_1F800014_hE098 = (u8 *)(d + 1);
                d->len = 1;
                d->code = 0xE1000000 | (GetTPage_hE098(0, 0, 0x2C0, 0x100) & 0x9FF);
                AddPrim_hE098(D_80086FB4_hE098 + 0x4070, d);
            }
        }
        func_800BC368_hE098(0x70);
        func_800BC3A0_hE098(0x136, 0xA, 1, 3, 0x80808080);
    }
}

extern s16 D_800D8F90[];
extern s16 D_800D8F98[];
void func_800BE51C(u32 a0, s32 a1) {
    if (a0) {
        u32 mask = 0x33377339;
        s32 i, k, row;
        func_800BC368(0x78);
        i = 0;
        row = 7;
        for (k = i; i < 32; i++) {
            if (func_800BC5F4(mask, i)) {
                if (func_800BC5F4(a0, i)) {
                    func_800BC4A0(D_800D8F90[(u8)a1 * 2 + k / 9], D_800D8F98[k], row);
                    k++;
                }
                row++;
            }
        }
    }
}

void func_800BE51C(u32, s32);
extern u8 D_800DB021;
void func_800BE630(void) {
    func_800BE51C(D_800DB078[D_800DB021].w1B0 & 0x22166139, 0);
}

void func_800BE51C(u32, s32);
extern u8 D_800DB01A;
void func_800BE688(void) {
    func_800BE51C(D_800DB078[D_800DB01A].w1B0 & 0x22166139, 1);
}

typedef struct { u8 p[0x16E]; s16 h16E; u8 p0[0x2E]; s16 h19E; u8 p1[0x10]; u32 w1B0, w1B4; u8 p2[0x1C]; u16 h1D4[0x132]; } Bt_hE6E0;
typedef struct { u8 p[0x101]; u8 b101; } Cc_hE6E0;
extern void func_800BE6E0_hE6E0(u8) asm("func_800BE6E0");
extern Cc_hE6E0 D_800DAF20_hE6E0 asm("D_800DAF20");
extern u8 D_800DB021_hE6E0 asm("D_800DB021");
extern Bt_hE6E0 D_800DB078_hE6E0[] asm("D_800DB078");
extern u32 D_800D9DC8_hE6E0[4] asm("D_800D9DC8");
extern s16 D_800D903C_hE6E0[] asm("D_800D903C");
extern u32 D_800D8FBC_hE6E0[] asm("D_800D8FBC");
extern u16 D_800DA790_hE6E0[][0x50] asm("D_800DA790");
extern u16 D_800D8B1C_hE6E0 asm("D_800D8B1C");
extern u16 D_800D8B1E_hE6E0 asm("D_800D8B1E");
extern void func_800BC368_hE6E0(u8) asm("func_800BC368");
extern void func_800BC3A0_hE6E0(s16, s16, s32, s32, s32) asm("func_800BC3A0");
void func_800BE6E0_hE6E0(u8 a) {
    s32 t[4];
    s32 i, k;
    u8 ok = 1;
    u32 m;
    s16 h;

    D_800D9DC8_hE6E0[0] = D_800D9DC8_hE6E0[1] = D_800D9DC8_hE6E0[2] = D_800D9DC8_hE6E0[3] = 0x808080;
    t[0] = t[1] = t[2] = t[3] = 0;
    switch (a) {
    case 0:
        if (D_800DB078_hE6E0[D_800DAF20_hE6E0.b101].h19E == 0) {
            D_800D9DC8_hE6E0[0] = 0x40404040;
        }
        if (D_800DB078_hE6E0[D_800DAF20_hE6E0.b101].h16E >= 0 && D_800DB078_hE6E0[D_800DAF20_hE6E0.b101].h19E != 0) {
            D_800D9DC8_hE6E0[1] = 0x80808080;
        } else {
            D_800D9DC8_hE6E0[1] = 0x40404040;
        }
        if (D_800DB078_hE6E0[D_800DB021_hE6E0].h16E >= 0) {
            for (i = 0; i < (D_800DB078_hE6E0[D_800DB021_hE6E0].h16E + 1) * 10; i++) {
                if (D_800DA790_hE6E0[D_800DB021_hE6E0][i] != 0 && !(D_800DB078_hE6E0[D_800DB021_hE6E0].h1D4[i] & 0x40)) {
                    ok = 0;
                    break;
                }
            }
        }
        if (ok) {
            D_800D9DC8_hE6E0[1] = 0x40404040;
        }
        t[0] = 1;
        t[1] = 2;
        t[2] = 3;
        t[3] = 4;
        break;
    case 1:
        m = -1;
        if (D_800DB078_hE6E0[D_800DB021_hE6E0].w1B4 & 0x20000) {
            m = 0xFFFFFF00;
        }
        h = D_800DB078_hE6E0[D_800DB021_hE6E0].h19E;
        if (D_800DB078_hE6E0[D_800DB021_hE6E0].w1B0 & 0x2000) {
            for (i = 0; i < 3; i++) {
                if (h < D_800D903C_hE6E0[i]) {
                    D_800D9DC8_hE6E0[i] = m & 0x40404040;
                } else if (h < D_800D903C_hE6E0[i] + 0xC) {
                    D_800D9DC8_hE6E0[i] = m & 0x8080;
                } else {
                    D_800D9DC8_hE6E0[i] = m & 0x80808080;
                }
            }
        } else {
            h = h / 10 * 4;
            D_800D9DC8_hE6E0[0] = D_800D8FBC_hE6E0[h] & m;
            D_800D9DC8_hE6E0[1] = D_800D8FBC_hE6E0[h + 1] & m;
            D_800D9DC8_hE6E0[2] = D_800D8FBC_hE6E0[h + 2] & m;
        }
        if (D_800DB078_hE6E0[D_800DB021_hE6E0].h16E >= 0 && D_800DB078_hE6E0[D_800DB021_hE6E0].h19E != 0) {
            D_800D9DC8_hE6E0[3] = 0x80808080;
        } else {
            D_800D9DC8_hE6E0[3] = 0x40404040;
        }
        if (D_800DB078_hE6E0[D_800DB021_hE6E0].h16E >= 0) {
            for (i = 0; i < (D_800DB078_hE6E0[D_800DB021_hE6E0].h16E + 1) * 10; i++) {
                if (D_800DA790_hE6E0[D_800DB021_hE6E0][i] != 0 && !(D_800DB078_hE6E0[D_800DB021_hE6E0].h1D4[i] & 0x40)) {
                    ok = 0;
                    break;
                }
            }
        }
        if (ok) {
            D_800D9DC8_hE6E0[3] = 0x40404040;
        }
        t[0] = 7;
        t[1] = 8;
        t[2] = 9;
        t[3] = 2;
        break;
    }
    func_800BC368_hE6E0(4);
    for (i = 0; i < 4; i++) {
        func_800BC3A0_hE6E0(D_800D8B1C_hE6E0 + 0xC, D_800D8B1E_hE6E0 + 0xFFD6 + i * 10, t[i], 0, D_800D9DC8_hE6E0[i]);
    }
}

typedef struct { u8 p0[0x6B]; u8 b6B, b6C; u8 p1[9]; u8 b76; u8 p2[0x1B]; u16 h92; u8 p3[0x52]; u8 bE6, bE7, bE8, bE9, bEA, bEB, bEC; u8 p4[0x19]; s16 h106; u8 b108; u8 p5[0x3B]; u8 b144; s16 h146[3]; } Di_hEBEC;
typedef struct { u8 p[7]; u8 b7, b8; } Dg_hEBEC;
extern void func_800BC368_hEBEC(s32) asm("func_800BC368");
extern void func_800BC614_hEBEC(s32) asm("func_800BC614");
extern void func_800BC3A0_hEBEC(s16, s16, s32, s32, s32) asm("func_800BC3A0");
extern Di_hEBEC D_800DAF20_hEBEC asm("D_800DAF20");
extern Dg_hEBEC D_800DA608_hEBEC asm("D_800DA608");
extern s32 D_800D9DC8_hEBEC[] asm("D_800D9DC8");
extern u16 D_800D8B1C_hEBEC asm("D_800D8B1C");
extern u16 D_800D8B1E_hEBEC asm("D_800D8B1E");
void func_800BEBEC(void) {
    s32 i, v;

    func_800BC368_hEBEC(4);
    for (i = 0; i < 3; i++) {
        v = D_800DAF20_hEBEC.h146[i];
        if (v >= 0x64) {
            v = 0x63;
        }
        func_800BC614_hEBEC(v);
        if (D_800DA608_hEBEC.b7 != 0) {
            func_800BC3A0_hEBEC(D_800D8B1C_hEBEC + 0x1F, D_800D8B1E_hEBEC - 0x2A + i * 10, D_800DA608_hEBEC.b7 + 0x65, 0, D_800D9DC8_hEBEC[i]);
        }
        func_800BC3A0_hEBEC(D_800D8B1C_hEBEC + 0x26, D_800D8B1E_hEBEC - 0x2A + i * 10, D_800DA608_hEBEC.b8 + 0x65, 0, D_800D9DC8_hEBEC[i]);
    }
    func_800BC3A0_hEBEC(D_800D8B1C_hEBEC + 0x34, D_800D8B1E_hEBEC - 0x2A, 0xA, 0, 0x808080);
}

void func_800BE6E0(s32);
void func_800BD548(void);
void func_800BE630(void);
s32 func_800BBF74(void);
void func_800BE688(void);
void func_800BD780(void);
void func_800BDDE8(void);
void func_800BE098(void);
void func_800BEBEC(void);
extern u8 D_8007EAF8;
extern u8 D_8007E9E8[];
typedef struct { u8 pad0[0x64]; u8 b64; u8 pad1[0x85]; u8 bEA; u8 pad2[0x15]; u8 b100; u8 pad3[2]; u8 b103; u8 pad4[4]; u8 b108; u8 pad5[0xF]; u8 b118; } SBED70;
extern SBED70 D_800DAF20_v asm("D_800DAF20");

void func_800BED70(void) {
    u8 ok = 1;

    D_800DAF20_v.bEA = 0;
    if (D_800DAF20_v.b100 != 0 && D_800DAF20_v.b118 == 0) {
        if (*(u16 *)D_8007E9E8 & 0x100) {
            ok = D_8007EAF8 == 0;
        }
        if (ok) {
            switch (D_800DAF20_v.b103) {
            case 1:
                func_800BE6E0(0);
                D_800DAF20_v.bEA = 1;
                func_800BD548();
                func_800BE630();
                D_800DAF20_v.b64 = 0;
                break;
            case 2:
                switch (D_800DAF20_v.b108) {
                case 0:
                    func_800BBF74();
                    func_800BE688();
                    break;
                case 1:
                    func_800BD780();
                    func_800BDDE8();
                    func_800BE098();
                    break;
                }
                break;
            case 3:
                switch (D_800DAF20_v.b108) {
                case 0:
                    func_800BE6E0(1);
                    func_800BEBEC();
                    D_800DAF20_v.bEA = 1;
                    break;
                case 1:
                    if (func_800BBF74() == 0) {
                        func_800BE688();
                    }
                    break;
                }
                break;
            }
        }
    }
}

typedef struct { u8 p0[0x6B]; u8 b6B, b6C; u8 p1[9]; u8 b76; u8 p2[0x1B]; u16 h92; u8 p3[0x52]; u8 bE6, bE7, bE8, bE9, bEA, bEB, bEC; u8 p4[0x19]; s16 h106; u8 b108; u8 p5[0x3B]; u8 b144; s16 h146[3]; } Di_hEEEC;
typedef struct { u8 p[5]; u8 b5, b6, b7; u8 p1[0x24]; } It_hEEEC;
extern Di_hEEEC D_800DAF20_hEEEC asm("D_800DAF20");
extern u8 *D_800DDEF0_hEEEC asm("D_800DDEF0");
extern s32 D_800D9044_hEEEC asm("D_800D9044");
extern void *D_800D9CD8_hEEEC asm("D_800D9CD8");
extern void *D_800D9D18_hEEEC asm("D_800D9D18");
extern void *D_800D9D58_hEEEC asm("D_800D9D58");
extern void *func_8003D8F4_hEEEC(s32, s32, s32) asm("func_8003D8F4");
extern void bzero_hEEEC(void *, s32) asm("bzero");
extern u8 func_800BDD98_hEEEC(u16, void *, void *, s32, s32, void *) asm("func_800BDD98");
extern s32 DrawSync_hEEEC(s32) asm("DrawSync");
extern void func_8003D504_hEEEC(void *) asm("func_8003D504");
void func_800BEEEC(u8 a) {
    Di_hEEEC *d;
    u16 n = D_800DAF20_hEEEC.h92;

    d = &D_800DAF20_hEEEC;
    D_800D9044_hEEEC = a;
    D_800D9CD8_hEEEC = func_8003D8F4_hEEEC(0x100, 1, 3);
    D_800D9D18_hEEEC = func_8003D8F4_hEEEC(0x100, 0, 3);
    D_800D9D58_hEEEC = func_8003D8F4_hEEEC(0x100, 0, 3);
    bzero_hEEEC(D_800D9CD8_hEEEC, 0x100);
    bzero_hEEEC(D_800D9D18_hEEEC, 0x100);
    bzero_hEEEC(D_800D9D58_hEEEC, 0x100);
    if (a == 0) {
        {
It_hEEEC *q = (It_hEEEC *)D_800DDEF0_hEEEC + d->h92;
if (q->b7 == 5) {
n = 0x1FF;
}
}
    }
{
u8 w;
d->b76 = d->b6C = func_800BDD98_hEEEC(n, D_800D9CD8_hEEEC, D_800D9D18_hEEEC, 0, 1, D_800D9D58_hEEEC);
w = d->b6C;
d->b6C = 0x30 - (w >> 1);
d->b76 = d->b76 + 0xC + d->b6C;
}
    DrawSync_hEEEC(0);
    func_8003D504_hEEEC(D_800D9CD8_hEEEC);
    func_8003D504_hEEEC(D_800D9D18_hEEEC);
    func_8003D504_hEEEC(D_800D9D58_hEEEC);
}

typedef struct { u8 p[0x5C]; u16 h5C, h5E; u8 p1[0xC]; u8 b6C[10], b76[10]; u8 p2[0x12]; u16 h92; u8 p3[0x6D]; u8 b101; } Dg_hF078;
typedef struct { u8 p[0x1D4]; u16 h1D4[80]; u8 p1[0x1C4]; } Db_hF078;
typedef struct { u8 p[7]; u8 b7; u8 p1[0x24]; } It_hF078;
typedef struct { u8 b0, b1, b2, len; u8 r, g, b, code; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_hF078;
typedef struct { u8 b0, b1, b2, len; u32 code; } Dt_hF078;
extern void func_800BF078_hF078(s32, u8) asm("func_800BF078");
extern Dg_hF078 D_800DAF20_hF078 asm("D_800DAF20");
extern Db_hF078 D_800DB078_hF078[] asm("D_800DB078");
extern It_hF078 *D_800DDEF0_hF078 asm("D_800DDEF0");
extern u16 D_800DA790_hF078[][80] asm("D_800DA790");
extern u8 D_800DB021_hF078 asm("D_800DB021");
extern u8 *D_1F800014_hF078 asm("D_1F800014");
extern u8 *D_80086FB4_hF078 asm("D_80086FB4");
extern u8 D_80072580_hF078[] asm("D_80072580");
extern s32 D_800D9044_hF078 asm("D_800D9044");
extern u16 D_800DDBA8_hF078 asm("D_800DDBA8");
extern u8 D_800DA610_hF078 asm("D_800DA610");
extern u8 D_800DDC96_hF078 asm("D_800DDC96");
extern void func_800BC368_hF078(u8) asm("func_800BC368");
extern void func_800BC4A0_hF078(s16, s16, s32) asm("func_800BC4A0");
extern void func_800BC614_hF078(s32) asm("func_800BC614");
extern u8 *func_800BC8DC_hF078(s32, u16) asm("func_800BC8DC");
extern u16 GetClut_hF078(s32, s32) asm("GetClut");
extern u16 GetTPage_hF078(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_hF078(void *, void *) asm("AddPrim");
extern void *memmove_hF078(void *, void *, s32) asm("memmove");
void func_800BF078_hF078(s32 n, u8 b) {
    u8 f[16];
    s32 x, u;
    u8 *str;
    Sp_hF078 *p, *o;
    s32 i;
    Dt_hF078 *d;
    It_hF078 *t;
    u16 id;
    Dg_hF078 *g;

    x = 0;
    id = D_800DAF20_hF078.h92;
    f[n] = 0;
    g = &D_800DAF20_hF078;
    if (D_800D9044_hF078 != 0 && (D_800DB078_hF078[g->b101].h1D4[D_800DDBA8_hF078] & 0x700) && (D_800DB078_hF078[g->b101].h1D4[D_800DDBA8_hF078] & 0xE)) {
        func_800BC368_hF078(0xA8);
        func_800BC4A0_hF078(g->h5C + g->b76[n] - 6, g->h5E + 4, (D_800DB078_hF078[g->b101].h1D4[D_800DDBA8_hF078] >> 15) + 1);
        func_800BC614_hF078((D_800DB078_hF078[g->b101].h1D4[D_800DDBA8_hF078] & 0x700) >> 8);
        func_800BC4A0_hF078(g->h5C + g->b76[n], g->h5E + 4, D_800DA610_hF078 + 2);
        f[n] = 1;
    }
    if (b == 0) {
        str = func_800BC8DC_hF078(4, D_800DA790_hF078[D_800DB021_hF078][D_800DDBA8_hF078]);
    } else {
        if (D_800DDC96_hF078 >= 3) {
            t = &D_800DDEF0_hF078[id];
            if (t->b7 == 5) {
                id = 0x1FF;
            }
        }
        str = func_800BC8DC_hF078(4, id);
    }
    for (i = 0; i < 12; i++) {
        p = (Sp_hF078 *)D_1F800014_hF078;
        D_1F800014_hF078 = (u8 *)(p + 1);
        p->len = 4;
        p->code = 0x64;
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
        p->x = g->h5C + x + (g->b6C[n] + 0xC) - f[n] * 6;
        p->y = g->h5E + 2;
        p->w = 0xC;
        p->h = 0xC;
        u = i % 4 * 16;
        p->u = i / 4 * 16;
        p->v = 0xE0;
        p->clut = GetClut_hF078(u + 0x100, 0xFF);
        AddPrim_hF078(D_80086FB4_hF078 + 0x4070, p);
        o = p;
        p = (Sp_hF078 *)D_1F800014_hF078;
        D_1F800014_hF078 = (u8 *)(p + 1);
        memmove_hF078(p, o, 0x14);
        p->x = g->h5C + x + (g->b6C[n] + 0xD) - f[n] * 6;
        p->y = g->h5E + 3;
        p->clut = GetClut_hF078(u + 0x140, 0xFF);
        AddPrim_hF078(D_80086FB4_hF078 + 0x4070, p);
        x += D_80072580_hF078[*str - 0x20];
        str++;
    }
    d = (Dt_hF078 *)D_1F800014_hF078;
    D_1F800014_hF078 = (u8 *)(d + 1);
    d->len = 1;
    d->code = 0xE1000000 | (GetTPage_hF078(0, 0, 0x200, 0) & 0x9FF);
    AddPrim_hF078(D_80086FB4_hF078 + 0x4070, d);
}

extern u8 D_800DABE0;
extern u8 D_800D8AB0[];
void func_800BF078(s32, s32);
void func_800BC368(u8);
void func_800BC4A0_l(s32, s32, s32) asm("func_800BC4A0");
void func_800BF4A8(void) {
    if (D_800DABE0) {
        u8 *d = (u8 *)&D_800DAF20;
        u8 k;
        *(s16 *)(d + 0x5C) = 8;
        *(s16 *)(d + 0x5E) = 0x16;
        if (d[0x81]) func_800BF078(0, 1);
        if (d[0xE9]) {
            func_800BC368(0xB4);
            func_800BC4A0_l(8, 0x16, 1);
        } else {
            k = d[0x81];
            if (k == 0x3F) k = 0x21;
            if (k) {
                func_800BC368(D_800D8AB0[k] * 4 + 0x14);
                func_800BC4A0_l(8, 0x16, 3);
            }
        }
    }
}

typedef struct { s16 x, y, w, h; } RECTF578;
extern u8 D_800D9048;
void MoveImage_(RECTF578 *, s32, s32) asm("MoveImage");
void DrawSync_(s32) asm("DrawSync");
void func_800BF578(u8 a0) {
    RECTF578 r;
    if (D_800D9048) {
        r.x = 0x2C0;
        r.y = a0 * 12 + 0x100;
        r.w = 0xC;
        r.h = 0xC;
        MoveImage_(&r, 0x200, 0xE0);
        D_800D9048 = 0;
    }
    DrawSync_(0);
}

s32 SetRotMatrix(s32);
s32 SetTransMatrix(s32);
void func_800BCD6C();
void func_800C3D98(void);
void func_800C3E60(void);
s32 func_800C7300();
extern s32 D_8007ED6C;
void func_800BF5EC(void) {
    func_800C3D98();
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    /* run the next two on the scratchpad stack (saved sp at 0x1F8003FC) */
    asm("lui $v1,0x1f80\nori $v1,$v1,0x3fc\naddu $t0,$v1,$zero\nsw $sp,0($t0)\naddiu $t0,$t0,-4\naddu $sp,$t0,$zero");
    func_800C7300();
    func_800BCD6C();
    asm("addiu $sp,$sp,4\nlw $sp,0($sp)");
    func_800C3E60();
}

typedef struct { s16 vx, vy, vz, pad; } SV_hF660;
typedef struct { s32 vx, vy, vz, pad; } V3_hF660;
typedef struct { s16 x, y, w, h; } RECT_hF660;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hF660;
#define SetSpad_hF660(a) { __asm__ volatile("addu $8,%0,$0" : : "r"(a) : "$8", "memory"); __asm__ volatile("sw $29,0($8)" : : : "$8", "memory"); __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory"); __asm__ volatile("addu $29,$8,$0" : : : "$8", "memory"); }
#define ResetSpad_hF660() { __asm__ volatile("addiu $29,$29,4" : : : "$8", "memory"); __asm__ volatile("lw $29,0($29); nop" : : : "$8", "memory"); }
void func_800C3E60_hF660(void) asm("func_800C3E60");
void func_800BF5EC_hF660(void) asm("func_800BF5EC");
void func_800C3D98_hF660(void) asm("func_800C3D98");
void SetRotMatrix_hF660(MTX_hF660 *) asm("SetRotMatrix");
void SetTransMatrix_hF660(MTX_hF660 *) asm("SetTransMatrix");
void func_800C7300_hF660(void) asm("func_800C7300");
extern s16 D_800DAC28_hF660 asm("D_800DAC28");
extern MTX_hF660 *D_8007ED6C_hF660 asm("D_8007ED6C");
void func_800BF660(s32 n) {
    D_800DAC28_hF660 = (s16)n * 10;
    func_800C3E60_hF660();
    while (D_800DAC28_hF660 != 0) {
        func_800BF5EC_hF660();
    }
    func_800C3D98_hF660();
    SetSpad_hF660(0x1F8003FC);
    SetRotMatrix_hF660(D_8007ED6C_hF660);
    SetTransMatrix_hF660(D_8007ED6C_hF660);
    func_800C7300_hF660();
    ResetSpad_hF660();
}

typedef struct { s16 x, y, w, h; } Rt_hF714;
typedef struct { u32 addr : 24; u32 len : 8; } Tg_hF714;
extern void func_800BF714_hF714(void) asm("func_800BF714");
extern s32 D_800DAEF0_hF714[4] asm("D_800DAEF0");
extern s32 BreakDraw_hF714(void) asm("BreakDraw");
extern s32 IsIdleGPU_hF714(s32) asm("IsIdleGPU");
extern s32 D_800DA6F4_hF714 asm("D_800DA6F4");
extern s32 D_800D92E4_hF714 asm("D_800D92E4");
extern s32 D_800DAAE8_hF714 asm("D_800DAAE8");
extern s32 D_800D92E8_hF714 asm("D_800D92E8");
extern s32 D_800DAF18_hF714 asm("D_800DAF18");
extern s32 D_800DDBC0_hF714 asm("D_800DDBC0");
extern u32 D_800DA6C8_hF714[] asm("D_800DA6C8");
extern void ClearOTag_hF714(u32 *, s32) asm("ClearOTag");
extern void func_80022128_hF714(u32 *, s32) asm("func_80022128");
extern s32 D_800DA9B0_hF714 asm("D_800DA9B0");
extern s32 D_800DABD0_hF714 asm("D_800DABD0");
extern Rt_hF714 D_800DDD28_hF714 asm("D_800DDD28");
extern Rt_hF714 D_800DABC8_hF714 asm("D_800DABC8");
extern void SetDrawArea_hF714(s32, Rt_hF714 *) asm("SetDrawArea");
extern void SetDrawOffset_hF714(s32, Rt_hF714 *) asm("SetDrawOffset");
extern u8 D_800DAA50_hF714 asm("D_800DAA50");
extern u16 D_8007E9E8_hF714 asm("D_8007E9E8");
extern u8 D_8007EAF8_hF714 asm("D_8007EAF8");
extern void func_800C1944_hF714(void) asm("func_800C1944");
extern u8 D_800DAE54_hF714 asm("D_800DAE54");
extern u16 GetTPage_hF714(s32, s32, s32, s32) asm("GetTPage");
extern void SetDrawMode_hF714(s32, s32, s32, s32, Rt_hF714 *) asm("SetDrawMode");
extern void ContinueDraw_hF714(u32 *, s32) asm("ContinueDraw");
void func_800BF714_hF714(void) {
    u8 f = 1;
    s32 d, t, u;
    Rt_hF714 r;

    D_800DAEF0_hF714[0]++;
    D_800DAEF0_hF714[1]++;
    D_800DAEF0_hF714[2]++;
    D_800DAEF0_hF714[3]++;
    d = BreakDraw_hF714();
    if (d == -1) return;
    while (IsIdleGPU_hF714(1) == 1);
    t = D_800DA6F4_hF714;
    if (D_800D92E4_hF714 == t) t += 0x4B0;
    D_800D92E4_hF714 = t;
    u = D_800DAAE8_hF714;
    D_800DAF18_hF714 = !D_800DAF18_hF714;
    if (D_800D92E8_hF714 == u) u += 0x2580;
    D_800D92E8_hF714 = u;
    D_800DDBC0_hF714 = !D_800DDBC0_hF714;
    ClearOTag_hF714(D_800DA6C8_hF714, 2);
    D_800DA9B0_hF714 = D_800D92E4_hF714;
    D_800DABD0_hF714 = D_800D92E8_hF714;
    func_80022128_hF714(D_800DA6C8_hF714, d);
    SetDrawArea_hF714(D_800DA9B0_hF714, &D_800DDD28_hF714);
        {
            Tg_hF714 *p = (Tg_hF714 *)D_800DA9B0_hF714;
            D_800DA9B0_hF714 += 0xC;
            p->addr = ((Tg_hF714 *)D_800DA6C8_hF714)->addr;
            ((Tg_hF714 *)D_800DA6C8_hF714)->addr = (u32)p;
        }
    SetDrawOffset_hF714(D_800DA9B0_hF714, &D_800DDD28_hF714);
        {
            Tg_hF714 *p = (Tg_hF714 *)D_800DA9B0_hF714;
            D_800DA9B0_hF714 += 0xC;
            p->addr = ((Tg_hF714 *)D_800DA6C8_hF714)->addr;
            ((Tg_hF714 *)D_800DA6C8_hF714)->addr = (u32)p;
        }
    if (D_800DAA50_hF714) {
        if ((D_8007E9E8_hF714 & 0x100) && D_8007EAF8_hF714) f = 0;
        if (f) func_800C1944_hF714();
    }
    SetDrawArea_hF714(D_800DA9B0_hF714, &D_800DABC8_hF714);
        {
            Tg_hF714 *p = (Tg_hF714 *)D_800DA9B0_hF714;
            D_800DA9B0_hF714 += 0xC;
            p->addr = ((Tg_hF714 *)D_800DA6C8_hF714)->addr;
            ((Tg_hF714 *)D_800DA6C8_hF714)->addr = (u32)p;
        }
    SetDrawOffset_hF714(D_800DA9B0_hF714, &D_800DABC8_hF714);
        {
            Tg_hF714 *p = (Tg_hF714 *)D_800DA9B0_hF714;
            D_800DA9B0_hF714 += 0xC;
            p->addr = ((Tg_hF714 *)D_800DA6C8_hF714)->addr;
            ((Tg_hF714 *)D_800DA6C8_hF714)->addr = (u32)p;
        }
    if (D_800DAE54_hF714) {
        r.x = 0;
        r.y = 0;
        r.w = 0x400;
        r.h = 0x200;
        SetDrawMode_hF714(D_800DA9B0_hF714, 0, 0, GetTPage_hF714(0, 0, 0, 0), &r);
        {
            Tg_hF714 *p = (Tg_hF714 *)D_800DA9B0_hF714;
            D_800DA9B0_hF714 += 0xC;
            p->addr = ((Tg_hF714 *)D_800DA6C8_hF714)->addr;
            ((Tg_hF714 *)D_800DA6C8_hF714)->addr = (u32)p;
        }
    }
    while (IsIdleGPU_hF714(1) == 1);
    ContinueDraw_hF714(D_800DA6C8_hF714, d);
}

typedef struct { s16 x, y, w, h; } Rc_hFA80;
typedef struct { Rc_hFA80 r[10]; u8 p[0x12]; s16 h62; u8 p1[0x30]; u8 b94[10]; } Bt_hFA80;
extern Bt_hFA80 D_800DAF20_hFA80 asm("D_800DAF20");
extern u8 D_800D92E0_hFA80 asm("D_800D92E0");
extern Rc_hFA80 D_800DABC8_hFA80 asm("D_800DABC8");
extern u16 D_800D9150_hFA80[] asm("D_800D9150");
extern u8 D_800D91F0_hFA80[] asm("D_800D91F0");
extern void MoveImage2_hFA80(Rc_hFA80 *, s32, s32) asm("MoveImage2");
void func_800BFA80(void) {
    s32 i;
    Bt_hFA80 *p;

    if (D_800D92E0_hFA80 != 0) {
        p = &D_800DAF20_hFA80;
        for (i = 0; i < 10; i++) {
            if (p->b94[i] != 0) {
                D_800DAF20_hFA80.r[i].x = D_800DABC8_hFA80.x + D_800D9150_hFA80[p->h62];
                D_800DAF20_hFA80.r[i].y = D_800DABC8_hFA80.y + i * 15 + 0x3C;
                D_800DAF20_hFA80.r[i].w = D_800D91F0_hFA80[p->h62];
                D_800DAF20_hFA80.r[i].h = 0x10;
                MoveImage2_hFA80(&D_800DAF20_hFA80.r[i], 0x1C0, i * 16 + 0x100);
            }
        }
        D_800D92E0_hFA80 = 0;
    }
}

typedef struct { u8 p[0x5C]; u16 h5C; u8 p1[8]; u8 b66; u8 p2[5]; u8 b6C[10], b76[10]; u8 p3[0x64]; s16 hE4; u8 p4[0x1B]; u8 b101; } Bs_hFBA0;
typedef struct { u8 p[0x1D4]; u16 h1D4[0x50], h274[0xE2]; } Ch_hFBA0;
typedef struct { u8 p[0x3374]; u8 b3374[0x200]; } Nm_hFBA0;
typedef struct { u8 p[0x48]; s32 w48; } Pd_hFBA0;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SP_hFBA0;
extern void func_800C14F8_hFBA0(s16, s16, s32, s32, s32, u32, s32) asm("func_800C14F8");
extern u8 *func_800BC8DC_hFBA0(s32, s32) asm("func_800BC8DC");
extern u16 GetClut_hFBA0(s32, s32) asm("GetClut");
extern u16 GetTPage_hFBA0(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_hFBA0(void *, void *) asm("AddPrim");
extern void *memmove_hFBA0(void *, void *, s32) asm("memmove");
extern Bs_hFBA0 D_800DAF20_hFBA0 asm("D_800DAF20");
extern u8 D_800DB021_hFBA0 asm("D_800DB021");
extern Ch_hFBA0 D_800DB078_hFBA0[] asm("D_800DB078");
extern u16 D_800DA790_hFBA0[][0x50] asm("D_800DA790");
extern Nm_hFBA0 D_8006EBC8_hFBA0 asm("D_8006EBC8");
extern Pd_hFBA0 D_800DAE08_hFBA0 asm("D_800DAE08");
extern u8 *D_800DABD0_hFBA0 asm("D_800DABD0");
extern u32 D_800DA6C8_hFBA0 asm("D_800DA6C8");
extern u8 D_80072580_hFBA0[] asm("D_80072580");
static __inline__ s32 clx_hFBA0(s32 j, s32 n) {
    s32 a = j % 4 * 16;
    s32 b = n * 64;

    b += 0x100;
    return a + b;
}

/* Draw the ten rows of the element list. */
void func_800BFBA0(void) {
    u8 used[16];
    s32 i, j, x, sel, b;
    u32 col, f, k, e;
    Bs_hFBA0 *g = &D_800DAF20_hFBA0;
    s16 c;
    u8 *s;
    SP_hFBA0 *p, *q;
    u32 *m;

    if (g->b66 != g->hE4) return;
    for (i = 0; i < 10; i++) {
        used[i] = 0;
        f = D_800DB078_hFBA0[D_800DAF20_hFBA0.b101].h1D4[g->hE4 * 10 + i];
        if (f & 0x10) {
            e = D_800DB078_hFBA0[D_800DAF20_hFBA0.b101].h274[g->hE4 * 10 + i];
            if (!(e & 1)) {
                c = D_8006EBC8_hFBA0.b3374[e >> 1] & 7;
            } else {
                c = (D_8006EBC8_hFBA0.b3374[e >> 1] & 0x70) >> 4;
            }
            func_800C14F8_hFBA0(g->h5C + 0x72, i * 15 + 0x3F, D_800DAE08_hFBA0.w48, 10, 0, 0x80808080, 0);
            func_800C14F8_hFBA0(g->h5C + 0x78, i * 15 + 0x3F, D_800DAE08_hFBA0.w48, c + 11, 0, 0x80808080, 0);
        }
        k = f & 0x700;
        if (k && D_800DA790_hFBA0[D_800DAF20_hFBA0.b101][g->hE4 * 10 + i] && !(f & 0x40) && (f & 0xE)) {
            col = 0x80808080;
            if (f & 0x81) {
                col = 0x40404040;
            }
            func_800C14F8_hFBA0(g->h5C + g->b76[i] - 6, i * 15 + 0x40, D_800DAE08_hFBA0.w48, (b = f & 0x8000, b = b != 0) + 1 /* FAKE */, 0, col, 0);
            func_800C14F8_hFBA0(g->h5C + g->b76[i], i * 15 + 0x40, D_800DAE08_hFBA0.w48, (k >> 8) + 2, 0, col, 0);
            used[i] = 1;
        }
    }
    for (i = 0; i < 10; i++) {
        x = 0;
        sel = ((D_800DB078_hFBA0[D_800DB021_hFBA0].h1D4[g->hE4 * 10 + i] & 0xC1) != 0) * 2;
        s = func_800BC8DC_hFBA0(4, D_800DA790_hFBA0[D_800DB021_hFBA0][g->hE4 * 10 + i]);
        for (j = 0; j < 12; j++) {
            p = (SP_hFBA0 *)D_800DABD0_hFBA0;
            D_800DABD0_hFBA0 += sizeof(SP_hFBA0);
            ((u8 *)p)[3] = 4;
            p->code = 0x64;
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = g->h5C + x + (g->b6C[i] + 12) - used[i] * 6;
            p->y0 = i * 15 + 0x3E;
            p->w = 12;
            p->h = 12;
            p->u0 = j / 4 * 16;
            p->v0 = i * 12;
            p->clut = GetClut_hFBA0(clx_hFBA0(j, sel), 0xFF);
            AddPrim_hFBA0(&D_800DA6C8_hFBA0, p);
            q = (SP_hFBA0 *)D_800DABD0_hFBA0;
            D_800DABD0_hFBA0 += sizeof(SP_hFBA0);
            memmove_hFBA0(q, p, sizeof(SP_hFBA0));
            q->x0 = g->h5C + x + (g->b6C[i] + 13) - used[i] * 6;
            q->y0 = i * 15 + 0x3F;
            q->clut = GetClut_hFBA0(clx_hFBA0(j, sel + 1), 0xFF);
            AddPrim_hFBA0(&D_800DA6C8_hFBA0, q);
            x += D_80072580_hFBA0[*s++ - 0x20];
        }
    }
    m = (u32 *)D_800DABD0_hFBA0;
    D_800DABD0_hFBA0 += 8;
    ((u8 *)m)[3] = 1;
    m[1] = (GetTPage_hFBA0(0, 0, 0x2C0, 0x100) & 0x9FF) | 0xE1000000;
    AddPrim_hFBA0(&D_800DA6C8_hFBA0, m);
}

typedef struct { u8 p[0x5C]; u16 h5C, h5E; u8 p1[0xC]; u8 b6C[10], b76[10]; u8 p2[0x64]; s16 hE4; u8 p3[0x1B]; u8 b101; } Dg_h011C;
typedef struct { u8 p[0x1D4]; u16 h1D4[80]; u8 p1[0x1C4]; } Db_h011C;
typedef struct { u8 p[0x48]; s32 w48; } Dh_h011C;
typedef struct { u8 b0, b1, b2, len; u8 r, g, b, code; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_h011C;
typedef struct { u8 b0, b1, b2, len; u32 code; } Dt_h011C;
extern void func_800C011C_h011C(s32) asm("func_800C011C");
extern Dg_h011C D_800DAF20_h011C asm("D_800DAF20");
extern Db_h011C D_800DB078_h011C[] asm("D_800DB078");
extern Dh_h011C D_800DAE08_h011C asm("D_800DAE08");
extern u16 D_800DA790_h011C[][80] asm("D_800DA790");
extern u8 D_800DB021_h011C asm("D_800DB021");
extern u8 *D_800DABD0_h011C asm("D_800DABD0");
extern s32 D_800DA6C8_h011C[] asm("D_800DA6C8");
extern u8 D_80072580_h011C[] asm("D_80072580");
extern void func_800C14F8_h011C(s16, s16, s32, s32, s32, s32, s32) asm("func_800C14F8");
extern u8 *func_800BC8DC_h011C(s32, u16) asm("func_800BC8DC");
extern u16 GetClut_h011C(s32, s32) asm("GetClut");
extern u16 GetTPage_h011C(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_h011C(void *, void *) asm("AddPrim");
extern void *memmove_h011C(void *, void *, s32) asm("memmove");
void func_800C011C_h011C(s32 n)
{
  u8 f[16];
  s32 x;
  s32 u;
  u8 *str;
  Sp_h011C *p;
  Sp_h011C *o;
  s32 i;
  Dt_h011C *d;
  Dg_h011C *g;
  x = 0;
  f[n] = 0;
  g = &D_800DAF20_h011C;
  if ((D_800DB078_h011C[g->b101].h1D4[(g->hE4 * 10) + n] & 0x700) && (D_800DB078_h011C[g->b101].h1D4[(g->hE4 * 10) + n] & 0xE))
  {
    i = 0x80808080;
    func_800C14F8_h011C((g->h5C + g->b76[n]) - 6, g->h5E + 4, D_800DAE08_h011C.w48, (D_800DB078_h011C[g->b101].h1D4[(g->hE4 * 10) + n] >> 15) + 1, 0, i, 0);
    func_800C14F8_h011C(g->h5C + g->b76[n], g->h5E + 4, D_800DAE08_h011C.w48, ((D_800DB078_h011C[g->b101].h1D4[(g->hE4 * 10) + n] & 0x700) >> 8) + 2, 0, i, 0);
    f[n] = 1;
  }
  str = func_800BC8DC_h011C(4, D_800DA790_h011C[D_800DB021_h011C][(g->hE4 * 10) + n]);
  for (i = 0; i < 12; i++)
  {
    p = (Sp_h011C *) D_800DABD0_h011C;
    D_800DABD0_h011C = (u8 *) (p + 1);
    p->len = 4;
    p->code = 0x64;
    p->r = 0x80;
    p->g = 0x80;
    p->b = 0x80;
    p->x = ((g->h5C + x) + (g->b6C[n] + 0xC)) - (f[n] * 6);
    p->y = g->h5E + 2;
    p->w = 0xC;
    p->h = 0xC;
    u = (i % 4) * 16;
    p->u = (i / 4) * 16;
    p->v = 0xE0;
    p->clut = GetClut_h011C(u + 0x100, 0xFF);
    AddPrim_h011C(D_800DA6C8_h011C, p);
    o = p;
    p = (Sp_h011C *) D_800DABD0_h011C;
    D_800DABD0_h011C = (u8 *) (p + 1);
    memmove_h011C(p, o, 0x14);
    p->x = ((g->h5C + x) + (g->b6C[n] + 0xD)) - (f[n] * 6);
    p->y = g->h5E + 3;
    p->clut = GetClut_h011C(u + 0x140, 0xFF);
    AddPrim_h011C(D_800DA6C8_h011C, p);
    x += D_80072580_h011C[(*str) - 0x20];
    str++;
  }

  d = (Dt_h011C *) D_800DABD0_h011C;
  D_800DABD0_h011C = (u8 *) (d + 1);
  d->len = 1;
  d->code = 0xE1000000 | (GetTPage_h011C(0, 0, 0x200, 0) & 0x9FF);
  AddPrim_h011C(D_800DA6C8_h011C, d);
}

typedef struct { s16 x, y, w, h; } Rc_h04D4;
typedef struct { Rc_h04D4 t[0xA]; u8 p[8]; u8 b58, b59; u8 p1[2]; s16 h5C; u8 p2[2]; s16 h60, h62; u8 p3[6]; u8 b6A; u8 p4[0x29]; u8 b94[10]; u8 p5[0x4D]; u8 bEB; u8 p6[0x1A]; s16 h106; } Df_h04D4;
extern void func_800C04D4_h04D4(void) asm("func_800C04D4");
extern void func_800BFA80_h04D4(s32) asm("func_800BFA80");
extern void func_800BFBA0_h04D4(void) asm("func_800BFBA0");
extern void func_800C14F8_h04D4(s16, s16, s32, s32, s32, s32, s32) asm("func_800C14F8");
extern void MoveImage2_h04D4(Rc_h04D4 *, s32, s32) asm("MoveImage2");
extern Df_h04D4 D_800DAF20_h04D4 asm("D_800DAF20");
extern s16 D_800D9050_h04D4[] asm("D_800D9050");
extern u8 D_800D90F0_h04D4[] asm("D_800D90F0");
extern s32 D_800DAE08_h04D4[] asm("D_800DAE08");
extern s16 D_800DB026_h04D4 asm("D_800DB026");
extern s32 D_800D9244_h04D4 asm("D_800D9244");
extern u8 D_800D9240_h04D4[] asm("D_800D9240");
void func_800C04D4_h04D4(void) {
    Rc_h04D4 r;
    s32 i, c, t;
    Df_h04D4 *p;

    func_800BFA80_h04D4(0);
    p = &D_800DAF20_h04D4;
    p->b6A = 0;
    switch (p->b58) {
    case 0:
    case 4:
        func_800BFBA0_h04D4();
        break;
    case 2:
        p->b59 = p->bEB;
        if (p->b59 != 0) {
            p->h62 = 0x14;
        } else {
            p->h62 = 0x28;
        }
        p->b58 = 1;
    case 1:
        p->h5C = D_800D9050_h04D4[p->h62];
        p->h62++;
        if (D_800D9050_h04D4[p->h62] == 0) {
            p->b58 = 0;
        }
        break;
    case 3:
        p->h5C = D_800D9050_h04D4[p->h62];
        p->h62++;
        if (D_800D9050_h04D4[p->h62] == 0) {
            p->b58 = 4;
        }
        break;
    }
    for (i = 0; i < 10; i++) {
        if (p->b94[i] != 0) {
            r.x = 0x1C0;
            r.y = i * 16 + 0x100;
            r.w = p->t[i].w;
            r.h = p->t[i].h;
            if (p->t[i].x < 0x140) {
                if (p->t[i].x + r.w >= 0x140) {
                    r.w = 0x140 - p->t[i].x;
                }
            } else {
                if (p->t[i].x + r.w >= 0x280) {
                    r.w = 0x280 - p->t[i].x;
                }
            }
            MoveImage2_h04D4(&r, p->t[i].x, p->t[i].y);
            if (p->b58 == 0 && D_800DB026_h04D4 == i) {
                if (++D_800D9244_h04D4 >= 4) {
                    D_800D9244_h04D4 = 0;
                    p->h60++;
                }
                if (p->h60 >= 4) {
                    p->h60 = 0;
                }
                c = D_800D9240_h04D4[p->h60];
            } else {
                c = D_800D90F0_h04D4[p->h62];
            }
            func_800C14F8_h04D4(p->h5C, i * 15 + 0x3C, D_800DAE08_h04D4[p->b94[i]], c, 0, 0x808080, 0);
        }
    }
}

const s32 jtbl_800A3BA4_pad = 0;

typedef struct { s16 x, y, w, h; } Rc_h07D0;
typedef struct { u8 p[0x5C]; s16 h5C, h5E, h60; u8 p1[8]; u8 b6A; u8 p2[0x29]; u8 b94[10]; u8 p3[0x68]; s16 h106; } Gb_h07D0;
typedef struct { u8 p[0x50]; u8 b50[0x10]; } Tb_h07D0;
extern Gb_h07D0 D_800DAF20_h07D0 asm("D_800DAF20");
extern void func_800BFA80_h07D0(s32) asm("func_800BFA80");
extern Tb_h07D0 D_800D90F0_h07D0 asm("D_800D90F0");
extern s32 D_800DAE08_h07D0[] asm("D_800DAE08");
extern void func_800C011C_h07D0(s32) asm("func_800C011C");
extern void func_800C14F8_h07D0(s32, s32, s32, s32, s32, s32, s32) asm("func_800C14F8");
extern u8 D_800D9248_h07D0 asm("D_800D9248");
extern void MoveImage2_h07D0(Rc_h07D0 *, s32, s32) asm("MoveImage2");
extern u8 D_800DA5F0_h07D0 asm("D_800DA5F0");
void func_800C07D0(void) {
    s32 i, n;
    Gb_h07D0 *g = &D_800DAF20_h07D0;
    u8 k;
    s32 pad[2];

    if (g->b6A != 3) {
        func_800BFA80_h07D0(1);
    }
    switch (g->b6A) {
    case 0:
        g->h60++;
        if (g->h60 >= 13) {
            g->h60 = 12;
            g->b6A = 1;
            g->h5E = g->h106 * 15 + 0x3C;
        }
        break;
    case 2:
        g->b6A = 3;
        break;
    case 1:
        g->h5E -= 0x16;
        if (g->h5E < 0x16) {
            g->h5E = 0x16;
            g->b6A = 2;
        }
        break;
    }
    for (i = 0; i < 10; i++) {
        if (g->b94[i] != 0) {
            if (g->b6A == 0) {
                g->h5E = i * 15 + 0x3C;
            }
            if (D_800DAF20_h07D0.h106 == i) {
                func_800C011C_h07D0(i);
                n = 3;
            } else {
                n = D_800D90F0_h07D0.b50[g->h60];
            }
            func_800C14F8_h07D0(g->h5C, g->h5E, D_800DAE08_h07D0[g->b94[i]], n, 0, 0x808080, 0);
        }
    }
    k = D_800DAF20_h07D0.h106;
    if (D_800D9248_h07D0 != 0) {
        Rc_h07D0 r;
        Rc_h07D0 *q = &r;
        r.x = 0x2C0;
        r.y = k * 12 + 0x100;
        q->w = 12;
        q->h = 12;
        MoveImage2_h07D0(q, 0x200, 0xE0);
        D_800D9248_h07D0 = 0;
    }
    k = D_800DAF20_h07D0.h106;
    D_800DA5F0_h07D0 = k;
}

typedef struct { u8 p0[0x6B]; u8 b6B, b6C; u8 p1[9]; u8 b76; u8 p2[0x1B]; u16 h92; u8 p3[0x52]; u8 bE6, bE7, bE8, bE9, bEA, bEB, bEC; u8 p4[0x19]; s16 h106; u8 b108; u8 p5[0x3B]; u8 b144; s16 h146[3]; } Di_h0A18;
typedef struct { u8 p[5]; u8 b5, b6, b7; u8 p1[0x24]; } It_h0A18;
extern u32 D_800DAEF0_h0A18 asm("D_800DAEF0");
extern Di_h0A18 D_800DAF20_h0A18 asm("D_800DAF20");
extern u8 *D_800DDEF0_h0A18 asm("D_800DDEF0");
extern u8 D_800DA970_h0A18[] asm("D_800DA970");
extern u8 D_800DA97B_h0A18 asm("D_800DA97B");
extern u8 D_800DAAF8_h0A18[] asm("D_800DAAF8");
void func_800C0A18(void) {
    s32 i;
    u8 c;

    if (!(D_800DAEF0_h0A18 & 1)) {
        if (D_800DAF20_h0A18.b6B != 0 && D_800DAF20_h0A18.bE6 - 1 >= D_800DAF20_h0A18.b6B) {
            if (D_800DAF20_h0A18.bE8 == 0) {
                if (D_800DAF20_h0A18.bE7 == 0) {
                    u8 *e = D_800DDEF0_h0A18 + D_800DAF20_h0A18.h92 * 0x2C;
                    s32 t = e[5] >> 2;

                    c = t;
                    if (t == 0x3F) {
                        c = 0x21;
                    }
                    for (i = 0; i < 0xB; i++) {
                        D_800DA970_h0A18[i] = D_800DA970_h0A18[i + 1];
                    }
                    D_800DA97B_h0A18 = c;
                } else {
                    for (i = 0; i < 0xB; i++) {
                        D_800DA970_h0A18[i] = D_800DA970_h0A18[i + 1];
                    }
                    D_800DA97B_h0A18 = D_800DAAF8_h0A18[0];
                    for (i = 0; i < 0xB; i++) {
                        D_800DAAF8_h0A18[i] = D_800DAAF8_h0A18[i + 1];
                    }
                }
            }
            D_800DAF20_h0A18.b6B++;
        }
    }
}

typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 r1, g1, b1, c1; s16 x1, y1; u8 r2, g2, b2, c2; s16 x2, y2; } G3_h0B7C;
extern u8 D_800D927C_h0B7C[] asm("D_800D927C");
extern G3_h0B7C *D_800DA9B0_h0B7C asm("D_800DA9B0");
extern u16 D_800D92A2_h0B7C asm("D_800D92A2");
extern u16 D_800D924C_h0B7C[] asm("D_800D924C");
extern u16 D_800D9258_h0B7C[] asm("D_800D9258");
extern u8 D_800DA6C8_h0B7C[] asm("D_800DA6C8");
extern void AddPrim_h0B7C(void *, void *) asm("AddPrim");
extern void func_800C0B7C_h0B7C(s16, s16, u8, u8, u8) asm("func_800C0B7C");
void func_800C0B7C_h0B7C(s16 x, s16 y, u8 a, u8 b, u8 f) {
    u16 k;
    u16 c[9];
    G3_h0B7C *p;
    s32 i, j;
    u8 o = 0;

    if (f != 0) {
        o = 0x12;
    }
    p = D_800DA9B0_h0B7C;
    D_800DA9B0_h0B7C = p + 1;
    p->len = 6;
    p->code = 0x30;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            c[i * 3 + j] = k = D_800D927C_h0B7C[b * 9 + i * 3 + j + o];
            if (k == 0x7F) {
                k += D_800D92A2_h0B7C;
                c[i * 3 + j] = k;
            }
        }
    }
    p->r0 = c[0];
    p->g0 = c[1];
    p->b0 = c[2];
    p->r1 = c[3];
    p->g1 = c[4];
    p->b1 = c[5];
    p->r2 = c[6];
    p->g2 = c[7];
    p->b2 = c[8];
    p->x0 = x + D_800D924C_h0B7C[b * 3];
    p->y0 = y + D_800D9258_h0B7C[a * 6 + b * 3];
    p->x1 = x + D_800D924C_h0B7C[b * 3 + 1];
    p->y1 = y + D_800D9258_h0B7C[a * 6 + b * 3 + 1];
    p->x2 = x + D_800D924C_h0B7C[b * 3 + 2];
    p->y2 = y + D_800D9258_h0B7C[a * 6 + b * 3 + 2];
    AddPrim_h0B7C(D_800DA6C8_h0B7C, p);
}

s32 func_800C0B7C(s32, s16, u8, s32, u8);
extern u8 D_800D92A0;
extern u16 D_800D92A2;
extern u8 D_800DB04F;

void func_800C0D94(void) {
    s16 y;
    
    s32 i;
    s32 off;
    s32 n;
    u8 *p;
    u8 t;

    n = D_800DB04F;
    i = 0;
    off = 0;
    if (D_800D92A0 != 0) {
        D_800D92A2 += 4;
        if ((s16)D_800D92A2 >= 0x80) {
            D_800D92A2 = 0x80;
            D_800D92A0 = 0;
        }
    } else {
        D_800D92A2 -= 4;
        if ((s16)D_800D92A2 < -0x1F) {
            D_800D92A0 = 1;
        }
    }
    if (n != 0) {
        do {
            p = &D_800DAF20.pad0[i];
            t = i < D_800DAF20.b134;
            if (p[0x128] < 3) {
                y = 0xC4 - off;
                                func_800C0B7C(0xC, y, p[0x128], 0, t);
                func_800C0B7C(0xC, y, p[0x128], 1, t);
                off += 0xC + p[0x128] * 8;
            }
            n--;
            i++;
        } while (n != 0);
    }
}

typedef struct { u8 p0[0x6B]; u8 b6B, b6C; u8 p1[9]; u8 b76; u8 p2[0x1B]; u16 h92; u8 p3[0x52]; u8 bE6, bE7, bE8, bE9, bEA, bEB, bEC; u8 p4[0x19]; s16 h106; u8 b108; u8 p5[0x3B]; u8 b144; s16 h146[3]; } Di_h0EE4;
extern u8 D_800DA618_h0EE4 asm("D_800DA618");
extern Di_h0EE4 D_800DAF20_h0EE4 asm("D_800DAF20");
extern void func_800BC6C4_h0EE4(s32) asm("func_800BC6C4");
extern u32 D_800DAEF0_h0EE4 asm("D_800DAEF0");
extern s32 func_80044DD4_h0EE4() asm("func_80044DD4");
extern u16 D_800D8B1C_h0EE4 asm("D_800D8B1C");
extern u16 D_800D8B1E_h0EE4 asm("D_800D8B1E");
extern s32 D_800DAE4C_h0EE4 asm("D_800DAE4C");
extern void func_800C14F8_h0EE4(s16, s16, s32, s32, s32, s32, s32) asm("func_800C14F8");
void func_800C0EE4(u8 a) {
    s32 t;

    switch (D_800DA618_h0EE4) {
        case 2:
            D_800DAF20_h0EE4.h106++;
            if (D_800DAF20_h0EE4.h106 >= 4) {
                D_800DAF20_h0EE4.h106 = 0;
            }
            func_800BC6C4_h0EE4(1);
            D_800DA618_h0EE4 = 0;
            if (a != 0) {
                D_800DAF20_h0EE4.b108 = D_800DAF20_h0EE4.h106;
            }
            break;
        case 4:
            D_800DAF20_h0EE4.h106--;
            if (D_800DAF20_h0EE4.h106 < 0) {
                D_800DAF20_h0EE4.h106 = 3;
            }
            func_800BC6C4_h0EE4(1);
            D_800DA618_h0EE4 = 0;
            if (a != 0) {
                D_800DAF20_h0EE4.b108 = D_800DAF20_h0EE4.h106;
            }
            break;
    }
    if (D_800DAF20_h0EE4.b144 != 0 && D_800DAF20_h0EE4.bEA != 0) {
        t = (D_800DAEF0_h0EE4 >> 4) & 1;
        if (func_80044DD4_h0EE4() == 0) {
            func_800C14F8_h0EE4(D_800D8B1C_h0EE4 + 2, D_800D8B1E_h0EE4 - 0x2A + D_800DAF20_h0EE4.h106 * 10, D_800DAE4C_h0EE4, t + 1, 0, 0x808080, 1);
        }
    }
}

typedef struct { u8 p[0x100]; u8 b100; u8 p1[0xB]; s16 h10C, h10E; u8 p2[8]; u8 b118; } Bt_h1058;
extern void func_800C0A18_h1058() asm("func_800C0A18");
extern Bt_h1058 D_800DAF20_h1058 asm("D_800DAF20");
extern u8 D_800DB023_h1058 asm("D_800DB023");
extern void func_800C0EE4_h1058(s32) asm("func_800C0EE4");
extern u8 D_800D9248_h1058 asm("D_800D9248");
extern u8 D_800DB028_h1058 asm("D_800DB028");
extern u8 D_800DAE54_h1058 asm("D_800DAE54");
extern void func_800C04D4_h1058() asm("func_800C04D4");
extern void func_800C0D94_h1058() asm("func_800C0D94");
extern void func_800C07D0_h1058() asm("func_800C07D0");
void func_800C1058(void) {
    func_800C0A18_h1058();
    if (D_800DAF20_h1058.b100 != 0 && D_800DAF20_h1058.b118 == 0) {
        if (D_800DAF20_h1058.h10E != 0) {
            D_800DAF20_h1058.h10C += 8;
            if (D_800DAF20_h1058.h10C >= 0x80) {
                D_800DAF20_h1058.h10C = 0x80;
                D_800DAF20_h1058.h10E = 0;
            }
        } else {
            D_800DAF20_h1058.h10C -= 8;
            if (D_800DAF20_h1058.h10C <= -0x80) {
                D_800DAF20_h1058.h10C = -0x80;
                D_800DAF20_h1058.h10E = 1;
            }
        }
        switch (D_800DB023_h1058) {
        case 1:
            func_800C0EE4_h1058(1);
            break;
        case 2:
            D_800D9248_h1058 = 1;
            if (D_800DB028_h1058 == 1 && D_800DAE54_h1058 != 0) {
                func_800C04D4_h1058();
            }
            break;
        case 3:
            switch (D_800DB028_h1058) {
            case 0:
                func_800C0D94_h1058();
                func_800C0EE4_h1058(0);
                break;
            case 1:
                if (D_800DAE54_h1058 != 0) {
                    func_800C07D0_h1058();
                }
                break;
            }
            break;
        case 4:
            if (D_800DB028_h1058 == 1 && D_800DAE54_h1058 != 0) {
                func_800C07D0_h1058();
            }
            break;
        case 5:
            if (D_800DB028_h1058 == 0) {
                func_800C0D94_h1058();
            }
            break;
        }
    }
}

typedef struct { u16 h0, h2, h4, h6, h8, hA, hC, hE; u8 b10, b11, b12, b13; } W_h1228;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; u32 pad; } L3_h1228;
typedef struct { u8 b0, b1, b2; } T3_h1228;
extern void func_800C1228_h1228(void) asm("func_800C1228");
extern W_h1228 D_800DA728_h1228[] asm("D_800DA728");
extern T3_h1228 D_800DABD8_h1228 asm("D_800DABD8");
extern L3_h1228 *D_800DA9B0_h1228 asm("D_800DA9B0");
extern s32 D_800DA6C8_h1228 asm("D_800DA6C8");
extern void AddPrim_h1228(void *, void *) asm("AddPrim");
void func_800C1228_h1228(void) {
    s32 n = 0;
    s32 i, j, k;
    u16 x;
    s32 y;

    for (i = 0; i < 5; i++) {
        W_h1228 *p = &D_800DA728_h1228[i];
        if (p->b11 != 0) {
            if (p->b10 != 0 && p->b13 == 1) {
                k = p->b12;
                while (--k != 0) {
                    u32 g, h;
                    g = p->h8 + p->hC;
                    h = p->hA + p->hE;
                    p->h8 = g;
                    g &= 0xFFFF;
                    p->hA = h;
                    h &= 0xFFFF;
                    x = g >> 8;
                    y = h >> 8;
                }
                if (x >= p->h4) {
                    x = p->h4;
                    n++;
                }
                if ((u16)y >= p->h6) {
                    y = p->h6;
                    n++;
                }
                if (n != 2) {
                    D_800DABD8_h1228.b2 = 0;
                    D_800DABD8_h1228.b1 = 0;
                    D_800DABD8_h1228.b0 = 0;
                } else {
                    p->b13 = 2;
                }
            } else {
                x = p->h4;
                y = p->h6;
                p->b13 = 2;
            }
            if (p->b13 != 2) {
                s16 x1 = p->h0 - 6;
                s32 ty = p->h2 + 5;
                s16 y0 = ty;
                s16 x0 = p->h0;
                s16 x2 = x1 + (x + 10);
                s32 hh = y + 11;
                s32 y1 = ty - hh;
                for (j = 0; j < 3; j++) {
                    L3_h1228 *q = D_800DA9B0_h1228;
                    D_800DA9B0_h1228 = q + 1;
                    q->len = 5;
                    q->code = 0x48;
                    q->pad = 0x55555555;
                    q->r0 = 0xFF;
                    q->g0 = 0xFF;
                    q->b0 = 0xFF;
                    if (x != 0) {
                        switch (j) {
                        case 0:
                            q->x0 = x0;
                            q->y0 = y0;
                            q->x1 = x1;
                            q->y1 = y0 - 6;
                            q->x2 = x1;
                            q->y2 = y1;
                            break;
                        case 1:
                            q->x0 = x1;
                            q->y0 = y1;
                            q->x1 = x2 - 6;
                            q->y1 = y1;
                            q->x2 = x2;
                            q->y2 = y1 + 6;
                            break;
                        case 2:
                            q->x0 = x2;
                            q->y0 = y1 + 6;
                            q->x1 = x2;
                            q->y1 = y0;
                            q->x2 = x0;
                            q->y2 = y0;
                            break;
                        }
                    }
                    AddPrim_h1228(&D_800DA6C8_h1228, q);
                }
            }
        } else {
            p->b13 = 0;
        }
    }
}

typedef struct { u16 x, y; u8 u, v; u16 clut; u8 w, h; u16 fl; } En_h14F8;
typedef struct { u8 b0, b1, b2, len; s32 col; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_h14F8;
typedef struct { u8 b0, b1, b2, len; s32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_h14F8;
typedef struct { u16 h0, h2; u8 p[8]; u16 o[1]; } Tb_h14F8;
extern void func_800C14F8_h14F8(s16, s16, Tb_h14F8 *, s32, s32, s32, u8) asm("func_800C14F8");
extern u8 *D_800DABD0_h14F8 asm("D_800DABD0");
extern u8 *D_800DA9B0_h14F8 asm("D_800DA9B0");
extern s32 D_800DA6C8_h14F8[] asm("D_800DA6C8");
extern void func_80029D9C_h14F8(void) asm("func_80029D9C");
extern void AddPrim_h14F8(void *, void *) asm("AddPrim");
extern void SetDrawTPage_h14F8(void *, s32, s32, s32) asm("SetDrawTPage");
#define CODE(p) ((u8 *)(p))[7]
void func_800C14F8_h14F8(s16 x, s16 y, Tb_h14F8 *t, s32 n, s32 semi, s32 col, u8 fl) {
    s32 i, cnt, abr;
    u32 w1, c1;
    u8 *q;
    En_h14F8 *e;
    s32 *ot;
    u32 o;

    abr = (semi - 1) & 3;
    ot = D_800DA6C8_h14F8;
    if (t->h2 >= n) {
        n--;
        if (n != -1) {
            o = t->o[n];
            i = 0;
            q = (u8 *)(o + (s32)t);
            cnt = *(u16 *)q;
            e = (En_h14F8 *)(q + 4);
            if (cnt != 0) {
                for (; i != cnt; i++, e++) {
                    if ((e->fl >> 11) & 1) {
                        Sp_h14F8 *s;
                        if (fl == 0) {
                            s = (Sp_h14F8 *)D_800DABD0_h14F8;
                            D_800DABD0_h14F8 += sizeof(Sp_h14F8);
                        } else {
                            s = (Sp_h14F8 *)D_800DA9B0_h14F8;
                            D_800DA9B0_h14F8 += sizeof(Sp_h14F8);
                        }
                        s->col = col;
                        s->len = 4;
                        CODE(s) = 0x64;
                        if (semi) {
                            CODE(s) = 0x66;
                        }
                        s->x = x + e->x;
                        s->y = y + e->y;
                        s->w = e->w;
                        s->h = e->h;
                        s->u = e->u;
                        s->v = e->v;
                        s->clut = e->clut;
                        AddPrim_h14F8(ot, s);
                        if ((e->fl >> 11) & 1) {
                            void *d;
                            if (fl == 0) {
                                d = D_800DABD0_h14F8;
                                D_800DABD0_h14F8 += 8;
                            } else {
                                d = D_800DA9B0_h14F8;
                                D_800DA9B0_h14F8 += 8;
                            }
                            SetDrawTPage_h14F8(d, 0, 0, (e->fl & 0xFF) | (abr << 5));
                            AddPrim_h14F8(ot, d);
                        }
                    } else {
                        Ft_h14F8 *p;
                        if (fl == 0) {
                            p = (Ft_h14F8 *)D_800DABD0_h14F8;
                            D_800DABD0_h14F8 += sizeof(Ft_h14F8);
                        } else {
                            p = (Ft_h14F8 *)D_800DA9B0_h14F8;
                            D_800DA9B0_h14F8 += sizeof(Ft_h14F8);
                        }
                        if (p == 0) {
                            func_80029D9C_h14F8();
                        }
                        p->col = col;
                        *(u32 *)&p->u0 = *(u32 *)&e->u;
                        w1 = *(u32 *)&e->w;
 c1 = *(u16 *)&e->u;
 w1 &= 0xFFFF00FF;
 w1 |= abr << 21;
 c1 += w1;
 *(u32 *)&p->u1 = c1;
                        p->u2 = e->u;
                        p->v2 = e->v + e->h;
                        p->u3 = e->u + e->w;
                        p->v3 = e->v + e->h;
                        p->len = 9;
                        CODE(p) = 0x2C;
                        if (semi) {
                            CODE(p) = 0x2E;
                        }
                        if ((e->fl >> 9) & 1) {
                            p->x1 = p->x3 = x + e->x;
                            p->x0 = p->x2 = x + e->x + e->w;
                            p->u1--;
                            p->u3--;
                            p->u0--;
                            p->u2--;
                        } else {
                            p->x0 = p->x2 = x + e->x;
                            p->x1 = p->x3 = x + e->x + e->w;
                        }
                        if ((e->fl >> 10) & 1) {
                            p->y2 = p->y3 = y + e->y;
                            p->y0 = p->y1 = y + e->y + e->h;
                            p->v2--;
                            p->v3--;
                            p->v0--;
                            p->v1--;
                        } else {
                            p->y0 = p->y1 = y + e->y;
                            p->y2 = p->y3 = y + e->y + e->h;
                        }
                        AddPrim_h14F8(ot, p);
                    }
                }
            }
        }
    }
}

void func_800C1058(void);
void func_800C1228(void);
void func_800C3B80(void);
void func_800C1944(void) {
    s32 pad[2];
    D_800DAF20.h110 += 2;
    func_800C1058();
    func_800C1228();
    func_800C3B80();
}

s32 func_800BF714();
extern u8 D_800D904C;
extern s32 D_800DA5E4;
void func_800C1988(void) {
    if (D_800D904C == 0) {
        D_800D904C = 1;
        /* call func_800BF714 on the stack at D_800DA5E4 */
        asm("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0"
            : : "r"(&D_800DA5E4) : "t0", "memory");
        func_800BF714();
        asm("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory");
        D_800D904C = 0;
    }
}

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0, x1, y1, x2, y2; u32 pad; } Lf_h19E8;
extern void func_800C19E8_h19E8(s16, s16, u16, s16, u8) asm("func_800C19E8");
extern Lf_h19E8 *D_800DA9B0_h19E8 asm("D_800DA9B0");
extern s32 D_800DA6C8_h19E8[] asm("D_800DA6C8");
extern void AddPrim_h19E8(void *, void *) asm("AddPrim");
extern u8 D_800D8A7C_h19E8[] asm("D_800D8A7C");
void func_800C19E8_h19E8(s16 x, s16 y, u16 w, s16 h, u8 c) {
    s32 i;
    Lf_h19E8 *p;

    for (i = 0; i < 2; i++) {
        p = D_800DA9B0_h19E8;
        D_800DA9B0_h19E8 = p + 1;
        p->len = 5;
        p->code = 0x48;
        p->pad = 0x55555555;
        p->r = D_800D8A7C_h19E8[c * 3];
        p->g = D_800D8A7C_h19E8[c * 3 + 1];
        p->b = D_800D8A7C_h19E8[c * 3 + 2];
        if (w != 0) {
            if (i != 0) {
                p->x0 = x;
                p->y0 = y;
                p->x1 = x;
                p->y1 = y + h - 1;
                p->x2 = x + w - 1;
                p->y2 = y + h - 1;
            } else {
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + w - 1;
                p->y1 = y;
                p->x2 = x + w - 1;
                p->y2 = y + h - 1;
            }
        }
        AddPrim_h19E8(D_800DA6C8_h19E8, p);
    }
}

typedef struct { s16 x, y, w, h; } RECT1B34;
extern u8 D_800D9248;
void MoveImage2_(RECT1B34 *, s32, s32) asm("MoveImage2");
void func_800C1B34(u8 a0) {
    RECT1B34 r;
    if (D_800D9248) {
        r.x = 0x2C0;
        r.y = a0 * 12 + 0x100;
        r.w = 0xC;
        r.h = 0xC;
        MoveImage2_(&r, 0x200, 0xE0);
        D_800D9248 = 0;
    }
}

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0, x1, y1, x2, y2; u32 pad; } Lf_h1BA0;
extern Lf_h1BA0 *D_800DA9B0_h1BA0 asm("D_800DA9B0");
extern s32 D_800DA6C8_h1BA0[] asm("D_800DA6C8");
extern void AddPrim_h1BA0(void *, void *) asm("AddPrim");
void func_800C1BA0(s16 x, s16 y, u16 w, s16 h) {
    s32 i;
    Lf_h1BA0 *p;

    for (i = 0; i < 3; i++) {
        p = D_800DA9B0_h1BA0;
        D_800DA9B0_h1BA0 = p + 1;
        p->len = 5;
        p->code = 0x48;
        p->pad = 0x55555555;
        p->r = 0xFF;
        p->g = 0xFF;
        p->b = 0xFF;
        if (w != 0) {
            switch (i) {
            case 0:
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + w - 6;
                p->y1 = y;
                p->x2 = x + w;
                p->y2 = y + 6;
                break;
            case 1:
                p->x0 = x + w;
                p->y0 = y + 6;
                p->x1 = x + w;
                p->y1 = y + h;
                p->x2 = x + 6;
                p->y2 = y + h;
                break;
            case 2:
                p->x0 = x + 6;
                p->y0 = y + h;
                p->x1 = x;
                p->y1 = y + h - 6;
                p->x2 = x;
                p->y2 = y;
                break;
            }
        }
        AddPrim_h1BA0(D_800DA6C8_h1BA0, p);
    }
}

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0, x1, y1, x2, y2; u32 pad; } Lf_h1D08;
extern Lf_h1D08 *D_800DA9B0_h1D08 asm("D_800DA9B0");
extern s32 D_800DA6C8_h1D08[] asm("D_800DA6C8");
extern void AddPrim_h1D08(void *, void *) asm("AddPrim");
/* Outline of a speech bubble tail, pointing up. */
void func_800C1D08(s16 x, s16 y, u16 w, s16 h) {
    s32 i;
    Lf_h1D08 *p;
    s16 w2 = w + 10;

    x -= 6;
    y += 5;
    h += 11;

    for (i = 0; i < 3; i++) {
        p = D_800DA9B0_h1D08;
        D_800DA9B0_h1D08 = p + 1;
        p->len = 5;
        p->code = 0x48;
        p->pad = 0x55555555;
        p->r = 0xFF;
        p->g = 0xFF;
        p->b = 0xFF;
        if (w != 0) {
            switch (i) {
            case 0:
                p->x0 = x + 6;
                p->y0 = y;
                p->x1 = x;
                p->y1 = y - 6;
                p->x2 = x;
                p->y2 = y - h;
                break;
            case 1:
                p->x0 = x;
                p->y0 = y - h;
                p->x1 = x + w2 - 6;
                p->y1 = y - h;
                p->x2 = x + w2;
                p->y2 = y - h + 6;
                break;
            case 2:
                p->x0 = x + w2;
                p->y0 = y - h + 6;
                p->x1 = x + w2;
                p->y1 = y;
                p->x2 = x + 6;
                p->y2 = y;
                break;
            }
        }
        AddPrim_h1D08(D_800DA6C8_h1D08, p);
    }
}

void func_800C3188_c(s32, s32) asm("func_800C3188");
typedef struct { u8 pad[0x2E]; s16 h2E; u8 pad2[4]; u8 b34; u8 pad3[0xF]; } S1E80;
extern S1E80 D_800DAA58[];
extern s32 D_800D92D8;
extern u8 D_800DDEEE;
extern u8 D_8007E9E8[];
void func_800C1E80(void) {
    s32 n = 1;
    s32 i, j;
    S800DAF20 *d;
    if (D_800DDEEE && (*(u16 *)D_8007E9E8 & 2)) n = 2;
    d = &D_800DAF20;
    if (*(s16 *)((u8 *)d + 0x140)) {
        if (*(s16 *)((u8 *)d + 0x13E) == 0 || --*(s16 *)((u8 *)d + 0x13E) == 0) {
            func_800C3188_c(3, 1);
            *(s16 *)((u8 *)d + 0x140) = 0;
        }
    }
    D_800D92D8 = !D_800D92D8;
    if (!D_800DDEEE || !(*(u16 *)D_8007E9E8 & 1) || D_800D92D8) {
        for (j = 0; j < n; j++) {
            for (i = 0; i < 2; i++) {
                if (D_800DAA58[i].b34 == 1) {
                    if (--D_800DAA58[i].h2E <= 0) D_800DAA58[i].b34 = 2;
                }
            }
        }
    }
}

void func_800C1FC4(s32 arg0, u8 *p, s32 arg2, s32 arg3) { s32 t; p[0x25] = 1; p[0x26] = arg0 ^ 1; p[0x2A] = 0x80; p[0x29] = 0x80; p[0x28] = 0x80; t = *(s32 *)(p + 4); p[0x3B] = 0; p[0x3A] = 0; p[0x39] = 0; p[0x38] = 0; *(s16 *)(p + 0x40) = 0; p[0x35] = 0; p[0x33] = 0; p[0x32] = 0; p[0x34] = 0; *(s16 *)(p + 0x30) = 0; p[0x27] = 0; *(s16 *)(p + 0x1E) = 0; *(s16 *)(p + 0x1C) = 0; *(s16 *)(p + 0x2C) = arg3 - arg2; p[0x2B] = arg0 + 3; p[0x24] = 1; p[0x37] = 1; *(s32 *)p = t; *(s32 *)(p + 0x14) = *(s32 *)(p + 4); }

typedef struct { u8 p[4]; u8 b4, b5, b6, b7; } Sl_h2044;
typedef struct { s32 w0; u8 *w4; u8 p[0x10]; s16 h18, h1A, h1C, h1E, h20, h22; u8 p1[0xA]; s16 h2E; } Im_h2044;
typedef struct { u16 h0, h2, h4, h6; } Ix_h2044;
extern u8 D_800DDF4C_h2044 asm("D_800DDF4C");
extern Sl_h2044 D_800DA648_h2044[] asm("D_800DA648");
extern Im_h2044 D_800DAA58_h2044 asm("D_800DAA58");
extern u8 *D_800DA6D0_h2044 asm("D_800DA6D0");
extern void func_800C1FC4_h2044(s32, Im_h2044 *, s32, s32) asm("func_800C1FC4");
/* Upload the picture the current slot asked for. */
void func_800C2044(void) {
    Im_h2044 *m = &D_800DAA58_h2044;
    Sl_h2044 *s = &D_800DA648_h2044[D_800DDF4C_h2044 & 0xF];
    Ix_h2044 *x;
    s32 lo, hi;

    if (s->b5 != 0 && s->b5 != 2 && s->b5 != 3 && m->h2E == 0) {
        x = &((Ix_h2044 *)D_800DA6D0_h2044)[s->b4];
        lo = x[0].h0;
        hi = x[1].h0;
        m->w4 = D_800DA6D0_h2044 + lo;
        func_800C1FC4_h2044(0, m, lo, hi);
        m->h18 = 0x3C0;
        m->h1A = 0x1EA;
        m->h20 = 0x20;
        m->h22 = 0x90;
        s->b5 = 2;
    }
}

void func_800C303C(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_800C2114(void) {
    if (D_800DA648[D_800DDF4C & 0xF].b6) {
        u8 *d;
        func_800C303C(3, 0x20, 0x90, 0x100, 10, 0, 0, 0, 0x10);
        d = (u8 *)&D_800DAF20;
        *(s16 *)(d + 0x13E) = 0x78;
        *(s16 *)(d + 0x140) = 1;
        D_800DA648[D_800DDF4C & 0xF].b5 = 3;
        D_800DA648[D_800DDF4C & 0xF].b6 = 0;
    }
}

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tp; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft_h21D8;
typedef struct { u8 p[0x28]; u8 r, g, b; u8 p1[0x19]; } Aa_h21D8;
extern void func_800C21D8_h21D8(s16, s16, u8, u8, u8) asm("func_800C21D8");
extern Ft_h21D8 *D_1F800014_h21D8 asm("D_1F800014");
extern void func_80011574_h21D8(Ft_h21D8 *) asm("func_80011574");
extern s16 D_800DA5FA_h21D8 asm("D_800DA5FA");
extern u16 GetTPage_h21D8(s32, s32, s32, s32) asm("GetTPage");
extern u16 GetClut_h21D8(s32, s32) asm("GetClut");
extern Aa_h21D8 D_800DAA58_h21D8[] asm("D_800DAA58");
extern u8 D_800D92DC_h21D8 asm("D_800D92DC");
extern u8 *D_80086FB4_h21D8 asm("D_80086FB4");
extern void AddPrim_h21D8(void *, void *) asm("AddPrim");
extern void memmove_h21D8(void *, void *, s32) asm("memmove");
void func_800C21D8_h21D8(s16 x, s16 y, u8 u, u8 v, u8 c) {
    Ft_h21D8 *p, *q;

    p = D_1F800014_h21D8;
    D_1F800014_h21D8 = p + 1;
    func_80011574_h21D8(p);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 12;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 12;
    p->x3 = x + 12;
    p->y3 = y + 12;
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + 12;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + 12;
    p->u3 = u + 12;
    p->v3 = v + 12;
    p->tp = GetTPage_h21D8(0, 0, D_800DA5FA_h21D8, 0x100);
    p->clut = GetClut_h21D8(c * 16 + 0x100, 0xFF);
    p->r = D_800DAA58_h21D8[D_800D92DC_h21D8].r;
    p->g = D_800DAA58_h21D8[D_800D92DC_h21D8].g;
    p->b = D_800DAA58_h21D8[D_800D92DC_h21D8].b;
    AddPrim_h21D8(D_80086FB4_h21D8 + 0x4070, p);
    q = D_1F800014_h21D8;
    D_1F800014_h21D8 = q + 1;
    memmove_h21D8(q, p, sizeof(Ft_h21D8));
    q->x0 = x + 1;
    q->y0 = y + 1;
    q->x1 = x + 13;
    q->y1 = y + 1;
    q->x2 = x + 1;
    q->y2 = y + 13;
    q->x3 = x + 13;
    q->y3 = y + 13;
    q->clut = GetClut_h21D8(c * 16 + 0x140, 0xFF);
    q->r = 0x80;
    q->g = 0x80;
    q->b = 0x80;
    AddPrim_h21D8(D_80086FB4_h21D8 + 0x4070, q);
}

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tp; s16 x2, y2; u8 u2, v2; u16 p2; s16 x3, y3; u8 u3, v3; u16 p3; } Ft_h23D4;
typedef struct { u8 p[0x28]; u8 r, g, b; u8 p1[0x19]; } Aa_h23D4;
extern void func_800C23D4_h23D4(s16, s16, u8, u8, u8) asm("func_800C23D4");
extern Ft_h23D4 *D_1F800014_h23D4 asm("D_1F800014");
extern void func_80011574_h23D4(Ft_h23D4 *) asm("func_80011574");
extern s16 D_800DA5FA_h23D4 asm("D_800DA5FA");
extern u16 GetTPage_h23D4(s32, s32, s32, s32) asm("GetTPage");
extern u16 GetClut_h23D4(s32, s32) asm("GetClut");
extern Aa_h23D4 D_800DAA58_h23D4[] asm("D_800DAA58");
extern u8 D_800D92DC_h23D4 asm("D_800D92DC");
extern u8 *D_80086FB4_h23D4 asm("D_80086FB4");
extern void AddPrim_h23D4(void *, void *) asm("AddPrim");
extern void memmove_h23D4(void *, void *, s32) asm("memmove");
void func_800C23D4_h23D4(s16 x, s16 y, u8 u, u8 v, u8 c) {
    Ft_h23D4 *p, *q;

    p = D_1F800014_h23D4;
    D_1F800014_h23D4 = p + 1;
    func_80011574_h23D4(p);
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + 8;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + 12;
    p->u3 = u + 8;
    p->v3 = v + 12;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 8;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 12;
    p->x3 = x + 8;
    p->y3 = y + 12;
    p->tp = GetTPage_h23D4(0, 0, D_800DA5FA_h23D4, 0x100);
    p->clut = GetClut_h23D4(c * 16 + 0x100, 0xFF);
    p->r = D_800DAA58_h23D4[D_800D92DC_h23D4].r;
    p->g = D_800DAA58_h23D4[D_800D92DC_h23D4].g;
    p->b = D_800DAA58_h23D4[D_800D92DC_h23D4].b;
    AddPrim_h23D4(D_80086FB4_h23D4 + 0x4070, p);
    q = D_1F800014_h23D4;
    D_1F800014_h23D4 = q + 1;
    memmove_h23D4(q, p, sizeof(Ft_h23D4));
    q->x0 = x + 1;
    q->y0 = y + 1;
    q->x1 = x + 9;
    q->y1 = y + 1;
    q->x2 = x + 1;
    q->y2 = y + 13;
    q->x3 = x + 9;
    q->y3 = y + 13;
    q->clut = GetClut_h23D4(c * 16 + 0x140, 0xFF);
    q->r = 0x80;
    q->g = 0x80;
    q->b = 0x80;
    AddPrim_h23D4(D_80086FB4_h23D4 + 0x4070, q);
}

typedef struct { u8 p[3]; u8 b3[2]; } Dw_h25D0;
typedef struct { u8 p[0x14]; u8 *w14; u8 p1[4]; u16 h1C, h1E; s16 h20, h22, h24; u8 b26, b27, b28, b29, b2A, b2B, p2[2]; u16 h2E, h30; u8 b32, b33, b34, b35, b36, b37, b38, b39, b3A, b3B, p3[8]; } Tw_h25D0;
typedef struct { u16 h0, h2; u8 p[4]; } Ev_h25D0;
typedef struct { u8 p[0x84]; u16 h84[0x40]; } Ob_h25D0;
extern void func_800BC368_h25D0(s32) asm("func_800BC368");
extern void func_800BC4A0_h25D0(s16, s16, s32) asm("func_800BC4A0");
extern void func_800C21D8_h25D0(s16, s16, u8, u8, u8) asm("func_800C21D8");
extern u8 *func_800BC8DC_h25D0(s32, s32) asm("func_800BC8DC");
extern Dw_h25D0 D_800DABD8_h25D0 asm("D_800DABD8");
extern Tw_h25D0 D_800DAA58_h25D0[2] asm("D_800DAA58");
extern u8 D_800DDF4C_h25D0 asm("D_800DDF4C");
extern Ev_h25D0 D_800DA648_h25D0[] asm("D_800DA648");
extern u8 D_800D92DC_h25D0 asm("D_800D92DC");
extern u16 D_800DA5FA_h25D0 asm("D_800DA5FA");
extern u8 D_80072580_h25D0[] asm("D_80072580");
extern u32 D_800DAEF0_h25D0 asm("D_800DAEF0");
extern u8 D_800719B0_h25D0[][16] asm("D_800719B0");
extern Ob_h25D0 *D_800DDB30_h25D0 asm("D_800DDB30");
extern u8 D_800D92BC_h25D0[][4] asm("D_800D92BC");
extern u8 D_800D92A4_h25D0[][3] asm("D_800D92A4");
/* Draw both message windows as far as they have been typed out, following the control codes in the text. */
void func_800C25D0(void) {
    s32 w, x, y, n, col, line;
    Tw_h25D0 *t;
    Ev_h25D0 *e;
    u8 *s, *back, *p;
    u8 u, v, sub, b3B, go, ins;

    for (w = 0; w < 2; w++) {
        if (D_800DABD8_h25D0.b3[w] != 2) continue;
        t = &D_800DAA58_h25D0[w];
        e = &D_800DA648_h25D0[D_800DDF4C_h25D0 & 0xF];
        if (t->b37 == 0) continue;
        s = t->w14;
        x = t->h20;
        y = t->h22;
        D_800D92DC_h25D0 = w;
        go = 1;
        u = t->b38;
        v = t->b39;
        sub = t->b3A;
        b3B = t->b3B;
        t->b28 = t->b29 = t->b2A = 0x80;
        D_800DA5FA_h25D0 = 0x1C0;
        ins = 0;
        if (t->b26) {
            v = 0xEA;
            D_800DA5FA_h25D0 = 0x3C0;
        }
        n = t->b35;
        col = n - n / 64 * 64;
        line = 0;
        for (; n < t->h1C; s++) {
            if (!go) break;
            if (*s >= 0x20) {
                func_800C21D8_h25D0(x, y, u, v, sub);
                x += D_80072580_h25D0[*s - 0x20];
                if (++sub >= 4) {
                    sub = 0;
                    u += 0x10;
                }
                n++;
                col++;
                if (col >= 0x40) {
                    col = 0;
                    u = 0;
                    v += 0xC;
                }
            } else if (ins) {
                switch (*s) {
                case 0:
                case 1:
                    s = back;
                    ins = 0;
                    break;
                }
            } else {
                switch (*s) {
                case 0:
            func_800BC368_h25D0(0xAC);
            func_800BC4A0_h25D0(x, y - 8, ((D_800DAEF0_h25D0 & 0x3F) >> 3) + 1);
                    go = 0;
                    t->b32 = 1;
                    break;
                case 1:
                    x = t->h20;
                    y += 0x10;
                    break;
                case 0x15:
                    ins = 1;
                    s++;
                    back = s;
                    if (e->h2 < 0x40) {
                        s = D_800719B0_h25D0[e->h2];
                    } else {
                        s = func_800BC8DC_h25D0(6, e->h2 - 0x40);
                    }
                    s--;
                    break;
                case 7:
                    ins = 1;
                    s += 2;
                    back = s;
                    if (e->h0 >= 0x200) {
                        s = func_800BC8DC_h25D0(4, e->h0 - 0x200);
                    } else {
                        s = func_800BC8DC_h25D0(0, e->h0);
                    }
                    s--;
                    break;
                case 9:
                    ins = 1;
                    s++;
                    p = s++;
                    back = s;
                    s = func_800BC8DC_h25D0(6, (p[1] << 8) | p[0]);
                    s--;
                    break;
                case 0x1A:
                    ins = 1;
                    s++;
                    back = s;
                    s = D_800D92BC_h25D0[D_800DDB30_h25D0->h84[*s + 0x1C]];
                    s--;
                    break;
                case 0xE:
                    s++;
                    t->b28 = D_800D92A4_h25D0[*s][0];
                    t->b29 = D_800D92A4_h25D0[*s][1];
                    t->b2A = D_800D92A4_h25D0[*s][2];
                    break;
                case 4:
                    if (line == t->h30) {
                        if (t->b34 == 0) {
                            go = 0;
                            t->h2E = s[1];
                            t->b34 = 1;
                        } else if (t->b34 == 2) {
                            s++;
                            line++;
                            t->b34 = 0;
                            t->h30++;
                        } else {
                            go = 0;
                        }
                    } else {
                        s++;
                        line++;
                    }
                    break;
                case 6:
                    if (t->b34 == 0) {
                        go = 0;
                        t->h2E = s[1];
                        t->b34 = 1;
                        t->b33 = 1;
                    } else if (t->b34 == 2) {
                        s++;
                        line++;
                        t->b34 = 0;
                        t->b32 = 1;
                        t->h30++;
                    } else {
                        go = 0;
                    }
                    break;
                case 2:
                    switch (t->b32) {
                    case 0:
            func_800BC368_h25D0(0xAC);
            func_800BC4A0_h25D0(x, y - 8, ((D_800DAEF0_h25D0 & 0x3F) >> 3) + 1);
                        t->b32 = 2;
                        break;
                    case 2:
            func_800BC368_h25D0(0xAC);
            func_800BC4A0_h25D0(x, y - 8, ((D_800DAEF0_h25D0 & 0x3F) >> 3) + 1);
                        break;
                    case 3:
                        s += 2;
                        t->b32 = 0;
                        t->w14 = s;
                        y = t->h22;
                        x = t->h20;
                        t->b38 = u;
                        t->b39 = v;
                        t->b3A = sub;
                        t->b3B = b3B;
                        t->b35 = n;
                        break;
                    }
                    go = 0;
                    break;
                }
            }
        }
    }
}

const s32 jtbl_800A3BD0_pad = 0;

typedef struct { s16 x, y, w, h; } Rc_h2BE0;
typedef struct { u8 *w0; s32 w4; u8 *w8; void *wC, *w10; s32 w14; u16 h18, h1A, h1C, h1E; s32 w20; u8 b24, b25, b26, b27; s32 w28; u16 h2C; u8 p[0x12]; u16 h40, h42; } Tx_h2BE0;
typedef struct { u16 h0, h2; u8 b4, b5, b6, b7; } Qe_h2BE0;
typedef struct { u8 p[0x84]; u16 h84[0x100]; } Db_h2BE0;
extern void func_800C2BE0_h2BE0(void) asm("func_800C2BE0");
extern Tx_h2BE0 D_800DAA58_h2BE0[] asm("D_800DAA58");
extern u8 D_800DDF4C_h2BE0 asm("D_800DDF4C");
extern Qe_h2BE0 D_800DA648_h2BE0[] asm("D_800DA648");
extern void bzero_h2BE0(void *, s32) asm("bzero");
extern void func_800BD980_h2BE0(s32, s32, void *) asm("func_800BD980");
extern u8 D_800719B0_h2BE0[][16] asm("D_800719B0");
extern u8 *func_800BC8DC_h2BE0(s32, s32) asm("func_800BC8DC");
extern Db_h2BE0 *D_800DDB30_h2BE0 asm("D_800DDB30");
extern u8 D_800D92BC_h2BE0[][4] asm("D_800D92BC");
extern void LoadImage_h2BE0(Rc_h2BE0 *, void *) asm("LoadImage");
void func_800C2BE0_h2BE0(void) {
    Rc_h2BE0 r;
    s32 i, n;
    u8 ok;
    s16 c;
    s32 k;
    u8 *s, *p;
    Tx_h2BE0 *t;
    Qe_h2BE0 *q;

    for (i = 0; i < 2; i++) {
        t = &D_800DAA58_h2BE0[i];
        q = &D_800DA648_h2BE0[D_800DDF4C_h2BE0 & 0xF];
        if (t->b24 != 0 && (i != 0 || q->b5 == 2)) {
            n = 0;
            ok = 1;
            s = t->w0;
            t->b25 ^= 1;
            bzero_h2BE0(t->b25 ? t->w10 : t->wC, 0x100);
            r.x = t->h18 + (t->h1C & 0x3C);
            r.y = t->h1A + (t->h1C >> 6) * 12;
            r.w = 4;
            r.h = 12;
            while (ok && n < 4) {
                if (*s >= 0x20) {
                    if (*s >= 0xF8) {
                        c = *s - 0xF7;
                        s++;
                        t->h1E++;
                        if (t->b27) {
                            t->h2C++;
                        } else {
                            t->h40++;
                        }
                        k = *s + (c << 8) - 0x20;
                    } else {
                        k = *s - 0x20;
                    }
                    func_800BD980_h2BE0(k, n, t->b25 ? t->w10 : t->wC);
                    n++;
                    t->h1C++;
                    if (t->b27) {
                        t->h2C++;
                    } else {
                        t->h40++;
                    }
                } else if (t->b27) {
                    switch (*s) {
                    case 0:
                    case 1:
                        s = t->w8;
                        t->b27 = 0;
                        t->h42++;
                        break;
                    }
                } else {
                    switch (*s) {
                    case 0:
                    case 6:
                        ok = 0;
                        t->b24 = 0;
                        t->h1C++;
                        t->h40++;
                        break;
                    case 0x15:
                        do { s++; } while (0); /* FAKE: extra register weight for s */
                        t->b27 = 1;
                        t->w8 = s;
                        if (q->h2 < 0x40) {
                            s = D_800719B0_h2BE0[q->h2];
                        } else {
                            s = func_800BC8DC_h2BE0(6, q->h2 - 0x40);
                        }
                        s--;
                        t->h40 += 2;
                        break;
                    case 0x1A:
                        s++;
                        t->b27 = 1;
                        t->w8 = s;
                        s = D_800D92BC_h2BE0[D_800DDB30_h2BE0->h84[*s + 0x1C]];
                        t->h40++;
                        s--;
                        break;
                    case 7:
                        do { s += 2; } while (0); /* FAKE: extra register weight for s */
                        t->b27 = 1;
                        t->w8 = s;
                        if (q->h0 >= 0x200) {
                            s = func_800BC8DC_h2BE0(4, q->h0 - 0x200);
                        } else {
                            s = func_800BC8DC_h2BE0(0, q->h0);
                        }
                        s--;
                        t->h40 += 2;
                        break;
                    case 9:
                        s++;
                        p = s;
                        s++;
                        t->b27 = 1;
                        t->w8 = s;
                        s = func_800BC8DC_h2BE0(6, (p[1] << 8) | p[0]);
                        s--;
                        t->h40 += 2;
                        break;
                    case 4:
                    case 0xE:
                        s++;
                        t->h1E++;
                        t->h40++;
                        break;
                    }
                }
                do { s++; } while (0); /* FAKE: extra register weight for s */
                if (++t->h1E >= t->h2C - 1) {
                    t->b24 = 0;
                    ok = 0;
                }
            }
            t->w0 = s;
            LoadImage_h2BE0(&r, t->b25 ? t->w10 : t->wC);
        }
    }
}

typedef struct { u16 h0, h2, h4, h6; u8 p[5]; u8 bD, bE, bF; u16 h10, h12; s16 h14, h16; s32 w18, w1C; u16 h20; u8 b22, b23; } B24_h303C;
extern void func_800C303C_h303C(u8, s16, s16, u16, u16, s32, s32, u8, u8) asm("func_800C303C");
extern B24_h303C D_800DAC50_h303C[] asm("D_800DAC50");
extern u16 D_800DA5F8_h303C asm("D_800DA5F8");
extern u8 D_800DABD8_h303C[] asm("D_800DABD8");
void func_800C303C_h303C(u8 i, s16 x, s16 y, u16 w, u16 h, s32 a6, s32 a7, u8 t, u8 u) {
    s32 nw;
    B24_h303C *p = &D_800DAC50_h303C[i];
    s32 v;

    p->h0 = x;
    p->h2 = y;
    p->h4 = w;
    if (w & 1) {
        p->h4 = w + 1;
    }
    p->h6 = h;
    p->h10 = x;
    p->h12 = y;
    if (t != 0) {
if (w < h) {
D_800DA5F8_h303C = p->h20 = h >> 1;
} else {
D_800DA5F8_h303C = p->h20 = w >> 1;
}
        if (w >= h) {
            p->h14 = (v = w << 12) / p->h20;
            p->h16 = h * p->h14 / w;
        } else {
            p->h16 = (h << 12) / p->h20;
            p->h14 = w * p->h14 / h;
        }
        p->w1C = (nw = 0x10000);
        p->w18 = 0x10000;
    }
    p->bD = 0;
    p->bE = 0;
    p->bF = t;
    p->b22 = u;
    D_800DABD8_h303C[i] = 1;
}

typedef struct { u8 p[0xD]; u8 bD, bE, bF; u8 p1[0x10]; u16 h20, h22; } Wn_h3188;
typedef struct { u8 p[5]; u8 b5, b6, b7; } Q_h3188;
extern Wn_h3188 D_800DAC50_h3188[] asm("D_800DAC50");
extern u16 D_800DA5F8_h3188 asm("D_800DA5F8");
extern u8 D_800DABD8_h3188[] asm("D_800DABD8");
extern Q_h3188 D_800DA648_h3188[] asm("D_800DA648");
extern u8 D_800DDF4C_h3188 asm("D_800DDF4C");
void func_800C3188(s32 a, u8 b) {
    if (b == 0) {
        D_800DAC50_h3188[(u8)a].h20 = D_800DA5F8_h3188;
        D_800DAC50_h3188[(u8)a].bD = 0;
        D_800DAC50_h3188[(u8)a].bF = 1;
        D_800DAC50_h3188[(u8)a].bE = 1;
        D_800DABD8_h3188[(u8)a] = 1;
    } else {
        D_800DABD8_h3188[(u8)a] = 0;
    }
    if ((u8)a == 3) {
        D_800DA648_h3188[D_800DDF4C_h3188 & 0xF].b5 = 0;
        D_800DA648_h3188[D_800DDF4C_h3188 & 0xF].b6 = 0;
        D_800DDF4C_h3188++;
    }
}

u16 GetTPage_(s32, s32, s32, s32) asm("GetTPage");
u16 GetClut_(s32, s32) asm("GetClut");
u8 *func_800C3250(void) {
    u8 *p = D_1F800014;
    D_1F800014 = p + 0x28;
    p[3] = 9;
    p[7] = 0x2C;
    p[4] = 0x80;
    p[5] = 0x80;
    p[6] = 0x80;
    *(u16 *)(p + 0x16) = GetTPage_(0, 0, 0x380, 0x100);
    *(u16 *)(p + 0xE) = GetClut_(0x1F0, 0xF0);
    *(u16 *)(p + 0x16) |= 0x40;
    p[7] |= 2;
    return p;
}

typedef struct { s16 x, y, w, h; } RECT_;
void SetTexWindow(void *, RECT_ *);
void AddPrim(void *, void *);
void func_800C32E0(s16 a0, s16 a1, s16 a2, s16 a3) {
    RECT_ r;
    u8 *prim;
    r.x = a0;
    r.y = a1;
    r.w = a2;
    r.h = a3;
    prim = D_1F800014;
    D_1F800014 = prim + 0xC;
    SetTexWindow(prim, &r);
    AddPrim(D_80086FB4 + 0x4070, prim);
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft_h333C;
typedef struct { s16 x, y, w, h; } Rc_h333C;
extern Ft_h333C *func_800C3250_h333C(void) asm("func_800C3250");
extern void func_800C32E0_h333C(s16, s16, s16, s16) asm("func_800C32E0");
extern void AddPrim_h333C(void *, void *) asm("AddPrim");
extern u8 *D_80086FB4_h333C asm("D_80086FB4");
/* Draw a window frame: the tiled middle, the four sides and the corners. */
void func_800C333C(u16 x, u16 y, u16 w, u16 h) {
    Ft_h333C *p;
    Rc_h333C r; /* never used; the original keeps room for it on the stack */

    func_800C32E0_h333C(0, 0, 0x100, 0x100);
    p = func_800C3250_h333C();
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + w / 2;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + h;
    p->x3 = x + w / 2;
    p->y3 = y + h;
    p->u0 = 0x30;
    p->v0 = 0;
    p->u1 = 0x30 + w / 2;
    p->v1 = 0;
    p->u2 = 0x30;
    p->v2 = h;
    p->u3 = 0x30 + w / 2;
    p->v3 = h;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0x30, 0, 0x10, 0x10);
    func_800C32E0_h333C(0, 0, 0x100, 0x100);
    p = func_800C3250_h333C();
    p->x0 = x + w / 2;
    p->y0 = y;
    p->x1 = x + w / 2 + w / 2;
    p->y1 = y;
    p->x2 = x + w / 2;
    p->y2 = y + h;
    p->x3 = x + w / 2 + w / 2;
    p->y3 = y + h;
    p->u0 = 0x30;
    p->v0 = 0;
    p->u1 = 0x30 + w / 2;
    p->v1 = 0;
    p->u2 = 0x30;
    p->v2 = h;
    p->u3 = 0x30 + w / 2;
    p->v3 = h;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0x30, 0, 0x10, 0x10);
    func_800C32E0_h333C(0, 0, 0x100, 0x100);
    p = func_800C3250_h333C();
    p->x0 = x;
    p->y0 = y - 8;
    p->x1 = x + w / 2;
    p->y1 = y - 8;
    p->x2 = x;
    p->y2 = y;
    p->x3 = x + w / 2;
    p->y3 = y;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = w / 2;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 8;
    p->u3 = w / 2;
    p->v3 = 8;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0, 0, 0x10, 8);
    func_800C32E0_h333C(0, 0, 0x100, 0x100);
    p = func_800C3250_h333C();
    p->x0 = x + w / 2;
    p->y0 = y - 8;
    p->x1 = x + w / 2 + w / 2;
    p->y1 = y - 8;
    p->x2 = x + w / 2;
    p->y2 = y;
    p->x3 = x + w / 2 + w / 2;
    p->y3 = y;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = w / 2;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 8;
    p->u3 = w / 2;
    p->v3 = 8;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0, 0, 0x10, 8);
    func_800C32E0_h333C(0, 0, 0x100, 0x100);
    p = func_800C3250_h333C();
    p->x0 = x;
    p->y0 = y + h;
    p->x1 = x + w / 2;
    p->y1 = y + h;
    p->x2 = x;
    p->y2 = y + h + 8;
    p->x3 = x + w / 2;
    p->y3 = y + h + 8;
    p->u0 = 0;
    p->v0 = 8;
    p->u1 = w / 2;
    p->v1 = 8;
    p->u2 = 0;
    p->v2 = 0x10;
    p->u3 = w / 2;
    p->v3 = 0x10;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0, 8, 0x10, 8);
    func_800C32E0_h333C(0, 0, 0x100, 0x100);
    p = func_800C3250_h333C();
    p->x0 = x + w / 2;
    p->y0 = y + h;
    p->x1 = x + w / 2 + w / 2;
    p->y1 = y + h;
    p->x2 = x + w / 2;
    p->y2 = y + h + 8;
    p->x3 = x + w / 2 + w / 2;
    p->y3 = y + h + 8;
    p->u0 = 0;
    p->v0 = 8;
    p->u1 = w / 2;
    p->v1 = 8;
    p->u2 = 0;
    p->v2 = 0x10;
    p->u3 = w / 2;
    p->v3 = 0x10;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0, 8, 0x10, 8);
    func_800C32E0_h333C(0, 0, 0x100, 0x100);
    p = func_800C3250_h333C();
    p->x0 = x - 8;
    p->y0 = y;
    p->x1 = x;
    p->y1 = y;
    p->x2 = x - 8;
    p->y2 = y + h;
    p->x3 = x;
    p->y3 = y + h;
    p->u0 = 0x10;
    p->v0 = 0;
    p->u1 = 0x18;
    p->v1 = 0;
    p->u2 = 0x10;
    p->v2 = h;
    p->u3 = 0x18;
    p->v3 = h;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0x10, 0, 8, 0x10);
    func_800C32E0_h333C(0, 0, 0x100, 0x100);
    p = func_800C3250_h333C();
    p->x0 = x + w;
    p->y0 = y;
    p->x1 = x + w + 8;
    p->y1 = y;
    p->x2 = x + w;
    p->y2 = y + h;
    p->x3 = x + w + 8;
    p->y3 = y + h;
    p->u0 = 0x18;
    p->v0 = 0;
    p->u1 = 0x20;
    p->v1 = 0;
    p->u2 = 0x18;
    p->v2 = h;
    p->u3 = 0x20;
    p->v3 = h;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0x18, 0, 8, 0x10);
    p = func_800C3250_h333C();
    p->x0 = x - 8;
    p->y0 = y - 8;
    p->x1 = x;
    p->y1 = y - 8;
    p->x2 = x - 8;
    p->y2 = y;
    p->x3 = x;
    p->y3 = y;
    p->u0 = 0x20;
    p->v0 = 0;
    p->u1 = 0x28;
    p->v1 = 0;
    p->u2 = 0x20;
    p->v2 = 8;
    p->u3 = 0x28;
    p->v3 = 8;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    p = func_800C3250_h333C();
    p->x0 = x + w;
    p->y0 = y - 8;
    p->x1 = x + w + 8;
    p->y1 = y - 8;
    p->x2 = x + w;
    p->y2 = y;
    p->x3 = x + w + 8;
    p->y3 = y;
    p->u0 = 0x28;
    p->v0 = 0;
    p->u1 = 0x30;
    p->v1 = 0;
    p->u2 = 0x28;
    p->v2 = 8;
    p->u3 = 0x30;
    p->v3 = 8;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    p = func_800C3250_h333C();
    p->x0 = x - 8;
    p->y0 = y + h;
    p->x1 = x;
    p->y1 = y + h;
    p->x2 = x - 8;
    p->y2 = y + h + 8;
    p->x3 = x;
    p->y3 = y + h + 8;
    p->u0 = 0x20;
    p->v0 = 8;
    p->u1 = 0x28;
    p->v1 = 8;
    p->u2 = 0x20;
    p->v2 = 0x10;
    p->u3 = 0x28;
    p->v3 = 0x10;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    p = func_800C3250_h333C();
    p->x0 = x + w;
    p->y0 = y + h;
    p->x1 = x + w + 8;
    p->y1 = y + h;
    p->x2 = x + w;
    p->y2 = y + h + 8;
    p->x3 = x + w + 8;
    p->y3 = y + h + 8;
    p->u0 = 0x28;
    p->v0 = 8;
    p->u1 = 0x30;
    p->v1 = 8;
    p->u2 = 0x28;
    p->v2 = 0x10;
    p->u3 = 0x30;
    p->v3 = 0x10;
    AddPrim_h333C(D_80086FB4_h333C + 0x4070, p);
    func_800C32E0_h333C(0, 0, 0x100, 0x100);
}

extern u8 D_800DABD8[];
void func_800C333C(u16, u16, u16, u16);
void func_800C3A48(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_800DAF20.b118 == 0 && D_800DAF20.b103 != 2 && D_800DABD8[i] == 2) {
            func_800C333C(D_800DAC50[i].a, D_800DAC50[i].b, D_800DAC50[i].c, D_800DAC50[i].d);
        }
    }
}

extern u8 D_800DABD8[];
void func_800C25D0(void);
void func_800C333C(u16, u16, u16, u16);
void func_800C3AFC(void) {
    s32 i;
    func_800C25D0();
    for (i = 3; i < 5; i++) {
        if (D_800DABD8[i] == 2) {
            func_800C333C(D_800DAC50[i].a, D_800DAC50[i].b, D_800DAC50[i].c, D_800DAC50[i].d);
        }
    }
}

typedef struct { s16 h0, h2, h4, h6, h8, hA; u8 bC, bD, bE, bF; s16 h10, h12, h14, h16; s32 w18, w1C; u16 h20; u8 b22; } Wn_h3B80;
extern void func_800C3B80_h3B80(void) asm("func_800C3B80");
extern Wn_h3B80 D_800DAC50_h3B80[] asm("D_800DAC50");
extern u8 D_800DABD8_h3B80[] asm("D_800DABD8");
extern void func_800C1BA0_h3B80(s32, s32, s32, s32) asm("func_800C1BA0");
void func_800C3B80_h3B80(void) {
    s32 i;
    s32 n;
    Wn_h3B80 *p;

    for (i = 0; i < 5; i++) {
        p = &D_800DAC50_h3B80[i];
        if (D_800DABD8_h3B80[i] == 1) {
            if (p->bF != 0) {
                n = p->b22;
                if (p->bD == 0) {
                    while (n != 0) {
                        if (p->bE == 0) {
                            p->w18 += p->h14;
                            p->w1C += p->h16;
                        } else {
                            p->w18 -= p->h14;
                            p->w1C -= p->h16;
                        }
                        p->h20--;
                        n--;
                        if (p->h20 == 0) {
                            break;
                        }
                    }
                    p->h8 = p->w18 / 4096;
                    p->hA = p->w1C / 4096;
                    if (p->h20 == 0) {
                        p->bD = 1;
                        if (p->bE == 0) {
                            p->h8 = p->h4;
                            p->hA = p->h6;
                            D_800DABD8_h3B80[i] = 2;
                        } else {
                            D_800DABD8_h3B80[i] = 0;
                        }
                    }
                }
                func_800C1BA0_h3B80(p->h10 + p->h4 / 2 - p->h8 / 2, p->h12 + p->h6 / 2 - p->hA / 2, p->h8 - 2, p->hA - 2);
            } else {
                D_800DABD8_h3B80[i] = 2;
                p->h8 = p->h4;
                p->hA = p->h6;
            }
        }
    }
}

extern u8 *D_80086FB4;
extern u8 D_8007EE88[];
extern s32 D_800DDC20;
extern u8 D_8006EB78[];
extern u8 *D_8007EE0C;
extern u8 *D_8007EDFC;
void ClearOTagR_l(u8 *, s32) asm("ClearOTagR");
void func_8003CC2C(s32);
void func_80032FAC(u8 *);
void func_800307F8(u8 *);
void func_8003E444(void);
void func_800BC77C(void);
void func_800C3D98(void) {
    u8 *v = D_80086FB4;
    u8 *b = D_8007EE88;
    if (v == b) b += 0x4090;
    D_80086FB4 = b;
    ClearOTagR_l(b + 0x70, 0x1000);
    ClearOTagR_l(D_80086FB4 + 0x4070, 8);
    func_8003CC2C(D_800DDC20 = (D_800DDC20 == 0));
    func_80032FAC(D_8006EB78);
    D_8007EDFC = D_8007EE0C = D_80086FB4 + 0x70;
    func_800307F8(D_80086FB4 + 0x78);
    D_8007EDFC = D_80086FB4 + 0x4070;
    func_800307F8(D_80086FB4 + 0x4078);
    func_8003E444();
    func_800BC77C();
}

s32 VSync_i(s32) asm("VSync");
typedef struct { s16 h[4]; } S3E60;
extern u8 D_800D92E0;
extern u8 D_800D92E1;
extern S3E60 D_800DABC8;
extern S3E60 D_800DDD28;
extern s16 D_8007EDF8;
extern s16 D_8007EDFA;
void PutDispEnv(u8 *);
void PutDrawEnv(u8 *);
void DrawOTag(u8 *);
void func_800C3E60(void) {
    s32 a = VSync_i(1);
    s32 b;
    DrawSync_(0);
    D_800D92E0 = 1;
    D_800D92E1 = 0;
    D_800DABC8 = *(S3E60 *)(D_80086FB4 + 0x5C);
    b = VSync_i(1);
    D_8007EDF8 = a;
    D_8007EDFA = b;
    ((void (*)(s32))func_800AA188)(0);
    PutDispEnv(D_80086FB4 + 0x5C);
    PutDrawEnv(D_80086FB4);
    D_800DDD28 = *(S3E60 *)D_80086FB4;
    DrawOTag(D_80086FB4 + 0x406C);
    DrawOTag(D_80086FB4 + 0x408C);
}

typedef struct { u8 p[0x11]; u8 b11; u8 p1[2]; } Ea_h3F5C;
typedef struct { s32 id, w4; } Te_h3F5C;
extern Ea_h3F5C D_800DA728_h3F5C[] asm("D_800DA728");
extern u8 D_800DABD8_h3F5C[] asm("D_800DABD8");
extern u8 D_800DB020_h3F5C asm("D_800DB020");
extern s32 D_8007ED6C_h3F5C asm("D_8007ED6C");
extern u8 D_800D92F4_h3F5C[] asm("D_800D92F4");
extern u8 D_800D92FC_h3F5C[] asm("D_800D92FC");
extern u8 D_800D9304_h3F5C[] asm("D_800D9304");
extern u8 D_800DAEDC_h3F5C asm("D_800DAEDC");
extern u8 D_8006EBC1_h3F5C asm("D_8006EBC1");
extern u16 D_8006EBBE_h3F5C asm("D_8006EBBE");
extern u8 D_8006EAC0_h3F5C asm("D_8006EAC0");
extern Te_h3F5C D_800DDCD0_h3F5C[] asm("D_800DDCD0");
extern u8 D_8006EB5D_h3F5C asm("D_8006EB5D");
extern s32 D_8006EB08_h3F5C asm("D_8006EB08");
extern s32 D_8006EB0C_h3F5C asm("D_8006EB0C");
extern void func_800C3D98_h3F5C(void) asm("func_800C3D98");
extern void SetRotMatrix_h3F5C(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h3F5C(s32) asm("SetTransMatrix");
extern void func_800C3E60_h3F5C(void) asm("func_800C3E60");
extern void VSync_h3F5C(s32) asm("VSync");
extern void func_8003F8C4_h3F5C(u8 *) asm("func_8003F8C4");
extern void func_800A9D9C_h3F5C(void) asm("func_800A9D9C");
extern void func_8002A228_h3F5C(s32) asm("func_8002A228");
extern void func_8001AB08_h3F5C(s32) asm("func_8001AB08");
extern s32 func_8001AB50_h3F5C(void) asm("func_8001AB50");
extern void func_8004582C_h3F5C(s32) asm("func_8004582C");
extern s32 func_80044924_h3F5C(s32) asm("func_80044924");
extern void func_8003D070_h3F5C(s32, s32) asm("func_8003D070");
extern s32 func_8003D8F4_h3F5C(s32, s32, s32) asm("func_8003D8F4");
extern void func_80046698_h3F5C(Te_h3F5C *, s32) asm("func_80046698");
void func_800C3F5C(void) {
    s32 n, m;

    D_800DA728_h3F5C[0].b11 = D_800DA728_h3F5C[1].b11 = D_800DA728_h3F5C[2].b11 = 0;
    D_800DABD8_h3F5C[0] = D_800DABD8_h3F5C[1] = D_800DABD8_h3F5C[2] = D_800DABD8_h3F5C[3] = D_800DABD8_h3F5C[4] = 0;
    D_800DB020_h3F5C = 0;
    n = 14;
    do {
        n--;
        func_800C3D98_h3F5C();
        SetRotMatrix_h3F5C(D_8007ED6C_h3F5C);
        SetTransMatrix_h3F5C(D_8007ED6C_h3F5C);
        func_800C3E60_h3F5C();
    } while (n != 0);
    VSync_h3F5C(0);
    func_8003F8C4_h3F5C(D_800D92F4_h3F5C);
    func_8003F8C4_h3F5C(D_800D92FC_h3F5C);
    func_8003F8C4_h3F5C(D_800D9304_h3F5C);
    n = 14;
    do {
        n--;
        func_800C3D98_h3F5C();
        SetRotMatrix_h3F5C(D_8007ED6C_h3F5C);
        SetTransMatrix_h3F5C(D_8007ED6C_h3F5C);
        func_800C3E60_h3F5C();
    } while (n != 0);
    func_800A9D9C_h3F5C();
    if (D_800DAEDC_h3F5C == 0) {
        func_8002A228_h3F5C(0x306F7462);
    }
    if (D_8006EBC1_h3F5C == 0 && D_8006EBBE_h3F5C != 0x1D7 && D_8006EBBE_h3F5C != 0x1D8 && D_8006EBBE_h3F5C != 0x1DD) {
        func_8001AB08_h3F5C(D_8006EAC0_h3F5C & 0x80);
        while (func_8001AB50_h3F5C() == 0) {
            func_800C3D98_h3F5C();
            SetRotMatrix_h3F5C(D_8007ED6C_h3F5C);
            SetTransMatrix_h3F5C(D_8007ED6C_h3F5C);
            func_800C3E60_h3F5C();
        }
    }
    func_8004582C_h3F5C(8);
    func_8003D070_h3F5C(func_80044924_h3F5C(7), 0x801EA000);
    D_800DDCD0_h3F5C[0].id = 7;
    D_800DDCD0_h3F5C[0].w4 = 0x801EA000;
    m = 1;
    if ((D_8006EB5D_h3F5C & 2) && D_8006EBC1_h3F5C == 2) {
        D_8006EB5D_h3F5C &= 0xFD;
    }
    if ((D_8006EB5D_h3F5C & 3) == 0) {
        D_8006EB08_h3F5C = func_8003D8F4_h3F5C(func_80044924_h3F5C(8), 0, 3);
        D_800DDCD0_h3F5C[m].id = 8;
        D_800DDCD0_h3F5C[m].w4 = D_8006EB08_h3F5C;
        D_8006EB0C_h3F5C = func_8003D8F4_h3F5C(func_80044924_h3F5C(9), 1, 3);
        D_800DDCD0_h3F5C[m + 1].id = 9;
        D_800DDCD0_h3F5C[m + 1].w4 = D_8006EB0C_h3F5C;
        m += 2;
    }
    D_800DDCD0_h3F5C[m].id = 0;
    D_800DDCD0_h3F5C[m].w4 = 0;
    func_80046698_h3F5C(D_800DDCD0_h3F5C, 0x80);
}

typedef struct { s16 h0; u16 h2; u8 b4, b5, b6, b7; } Qe_h421C;
typedef struct { u8 p[0x115]; u8 b115; u8 p1[0x24]; u8 b13A; } Bs_h421C;
typedef struct { u8 p[0x1B0]; s32 w1B0; u8 p1[0x14]; u16 h1C8, h1CA; u8 p2[0x26C]; } Un_h421C;
extern Bs_h421C D_800DAF20_h421C asm("D_800DAF20");
extern u8 D_800DDD31_h421C asm("D_800DDD31");
extern s32 D_800A32E0_h421C asm("D_800A32E0");
extern u16 D_800DDF40_h421C asm("D_800DDF40");
extern Un_h421C D_800DB078_h421C[] asm("D_800DB078");
extern u8 D_8006EBC1_h421C asm("D_8006EBC1");
extern u8 D_800D9428_h421C asm("D_800D9428");
extern u8 D_800D92F1_h421C asm("D_800D92F1");
extern u8 D_800DDD32_h421C asm("D_800DDD32");
extern Qe_h421C *D_800DABD4_h421C asm("D_800DABD4");
extern Qe_h421C D_800DA648_h421C[] asm("D_800DA648");
extern u8 D_800DA613_h421C asm("D_800DA613");
extern u8 D_8006EB5D_h421C asm("D_8006EB5D");
extern u8 D_8007239C_h421C asm("D_8007239C");
extern u8 D_800DA612_h421C asm("D_800DA612");
extern u8 D_800DB034_h421C asm("D_800DB034");
extern u8 D_800DAA4D_h421C asm("D_800DAA4D");
extern u8 D_800DDF4C_h421C asm("D_800DDF4C");
extern u16 func_800BC594_h421C(u16, u8) asm("func_800BC594");
s32 func_800C421C(void) {
    s32 r, i;
    u8 b, a;
    Qe_h421C *q;

    r = 1;
    if (D_800DAF20_h421C.b13A != 0) {
        return D_800DAF20_h421C.b13A;
    }
    if (D_800DDD31_h421C == 0) {
        return 1;
    }
    if (D_800DAF20_h421C.b115 != 0 && D_800A32E0_h421C == 0) {
        a = 1;
        b = 1;
        for (i = 0; i < 3; i++) {
            if (func_800BC594_h421C(D_800DDF40_h421C, i) != 0 && (D_800DB078_h421C[i].w1B0 & 0x20000080) == 0) {
                a = 0;
            }
        }
        for (i = 3; i < 9; i++) {
            if (func_800BC594_h421C(D_800DDF40_h421C, i) != 0) {
                if (D_800DB078_h421C[i].h1CA != 0) {
                    b = 0;
                } else if (D_800DB078_h421C[i].h1C8 == 0) {
                    b = 0;
                }
            }
        }
        if ((s8)D_8006EBC1_h421C >= 0) {
        if (a != 0) {
            if (D_800D9428_h421C != 0) {
                D_800D9428_h421C = 0;
                D_800D92F1_h421C = 0xF0;
                D_800DABD4_h421C = &D_800DA648_h421C[D_800DDD32_h421C & 0xF];
                if (D_800DA613_h421C != 0xFF) {
                    D_800DABD4_h421C->b4 = 7;
                } else {
                    D_800DABD4_h421C->b4 = 8;
                }
                if (D_8006EB5D_h421C & 1) {
                    D_800DABD4_h421C->h2 = D_8007239C_h421C + 0x40;
                } else {
                    D_800DABD4_h421C->h2 = D_800DA612_h421C;
                }
                D_800DABD4_h421C->b5 = 1;
                D_800DDD32_h421C++;
            } else if (D_800D92F1_h421C == 0) {
                r = 0;
                D_8006EBC1_h421C = 1;
            } else if (D_800D92F1_h421C == 0x3C) {
                if (D_800DDD32_h421C != D_800DDF4C_h421C) {
                D_800DA648_h421C[D_800DDF4C_h421C & 0xF].b6 = 1;
            }
            }
        } else if (b != 0) {
            D_8006EBC1_h421C = 0;
            r = 0;
        } else if (D_800DB034_h421C != 0) {
            if (D_800DAA4D_h421C == 0) {
                D_8006EBC1_h421C = 2;
                r = 0;
            } else if (D_800DAA4D_h421C == 0x28) {
                if (D_800DDD32_h421C != D_800DDF4C_h421C) {
                D_800DA648_h421C[D_800DDF4C_h421C & 0xF].b6 = 1;
            }
            }
        }
        } else {
            D_8006EBC1_h421C += 0x80;
            r = 0;
        }
    }
    return r;
}

typedef struct { u8 p[0x95]; u8 b95; } Gl_h4500;
extern void func_80029D70_h4500(s32) asm("func_80029D70");
extern s32 D_800D8F88_h4500 asm("D_800D8F88");
extern void func_8003F920_h4500(char *) asm("func_8003F920");
extern char D_800D92F4_h4500[] asm("D_800D92F4");
extern char D_800D92FC_h4500[] asm("D_800D92FC");
extern char D_800D9304_h4500[] asm("D_800D9304");
extern void func_8002B3D4_h4500(void *) asm("func_8002B3D4");
extern void func_800C8604_h4500() asm("func_800C8604");
extern s32 D_8007ED6C_h4500 asm("D_8007ED6C");
extern Gl_h4500 D_800DA9B8_h4500 asm("D_800DA9B8");
extern u8 D_800D92F1_h4500 asm("D_800D92F1");
extern u8 D_800DAA50_h4500 asm("D_800DAA50");
extern u8 D_800DB02B_h4500 asm("D_800DB02B");
extern u8 func_80032A08_h4500(s32) asm("func_80032A08");
extern u8 func_8002A040_h4500(s32) asm("func_8002A040");
extern u8 func_800CC0F0_h4500(void) asm("func_800CC0F0");
extern void func_800C3D98_h4500(void) asm("func_800C3D98");
extern void SetRotMatrix_h4500(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h4500(s32) asm("SetTransMatrix");
extern void func_800C7300_h4500(void) asm("func_800C7300");
extern u8 D_8006B3F4_h4500 asm("D_8006B3F4");
extern void func_803412F0_h4500(void) asm("func_803412F0");
extern void func_800D8484_h4500(void) asm("func_800D8484");
extern void func_800B829C_h4500(void) asm("func_800B829C");
extern void func_800BD414_h4500(void) asm("func_800BD414");
extern void func_800B9FB4_h4500(void) asm("func_800B9FB4");
extern void func_800C2044_h4500(void) asm("func_800C2044");
extern void func_800C2BE0_h4500(void) asm("func_800C2BE0");
extern void func_800C2114_h4500(void) asm("func_800C2114");
extern u8 D_800DB020_h4500 asm("D_800DB020");
extern void func_800BCD6C_h4500(void) asm("func_800BCD6C");
extern void func_800C3E60_h4500(void) asm("func_800C3E60");
extern u8 func_800C421C_h4500(void) asm("func_800C421C");
extern void func_800CE0E4_h4500(void) asm("func_800CE0E4");
extern void func_800BCC84_h4500(void) asm("func_800BCC84");
extern void func_800C3F5C_h4500(void) asm("func_800C3F5C");
extern s32 func_80044DD4_h4500(void) asm("func_80044DD4");
void func_800C4500(void) {
    u8 go = 1;

    func_80029D70_h4500(3);
    D_800D8F88_h4500 = 1;
    func_8003F920_h4500(D_800D92F4_h4500);
    func_8002B3D4_h4500(func_800C8604_h4500);
    func_8003F920_h4500(D_800D92FC_h4500);
    func_8003F920_h4500(D_800D9304_h4500);
    D_800DAA50_h4500 = 1;
    D_800DB02B_h4500 = 0;
    D_800D92F1_h4500 = 0;
    do {
        if (go && func_80032A08_h4500(0) == 0 && func_8002A040_h4500(0) == 0) {
            go = func_800CC0F0_h4500();
        }
        func_800C3D98_h4500();
        SetRotMatrix_h4500(D_8007ED6C_h4500);
        SetTransMatrix_h4500(D_8007ED6C_h4500);
        asm("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(0x1F8003FC) : "t0", "memory");
        func_800C7300_h4500();
        if (D_8006B3F4_h4500 != 0) {
            func_803412F0_h4500();
        }
        asm("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory");
        if (D_800DA9B8_h4500.b95 == 0 && D_800D92F1_h4500 == 0) {
            func_800D8484_h4500();
            func_800B829C_h4500();
            func_800BD414_h4500();
            func_800B9FB4_h4500();
        }
        func_800C2044_h4500();
        func_800C2BE0_h4500();
        func_800C2114_h4500();
        if (D_800DA9B8_h4500.b95 == 0) {
            if (D_800D92F1_h4500 == 0) {
                if (D_800DB020_h4500 != 0) {
                    func_800BCD6C_h4500();
                }
            } else {
                D_800D92F1_h4500--;
            }
        } else {
            D_800DA9B8_h4500.b95--;
        }
        func_800C3E60_h4500();
    } while (func_800C421C_h4500() != 0);
    func_800CE0E4_h4500();
    func_800BCC84_h4500();
    func_800C3F5C_h4500();
    while (func_80044DD4_h4500() != 0) {
        func_800C3D98_h4500();
        SetRotMatrix_h4500(D_8007ED6C_h4500);
        SetTransMatrix_h4500(D_8007ED6C_h4500);
        func_800C3E60_h4500();
    }
}

void func_800C476C(void) {
    S800DDD38 *t = D_800DDD38;
    s32 a = D_800DDC28.b6F;
    s32 b = D_800DDC28.b6E;
    t[a].w14 &= ~4;
    t[b].w14 &= ~4;
}

void func_800C47C8(void) {
    S800DDD38 *t = D_800DDD38;
    s32 a = D_800DDC28.b6F;
    s32 b = D_800DDC28.b6E;
    t[a].h10 = 2;
    t[b].h10 = 2;
}

void func_800C4810(void) {
    D_800DDD38[D_800DDC97].h10 = 2;
}

extern u8 D_800DDCA9;
void func_800C47C8(void);
void func_800C483C(void) {
    if (!D_800DDCA9) {
        func_800C47C8();
    }
}

void func_800C4868(void) {
    if (!D_800DDCA9) {
        func_800C4810();
    }
}

void func_800C4894(void) {
    S800DDD38 *t = D_800DDD38;
    S800DDD38 *e;
    t[D_800DDC28.b6F].h10 = 1;
    e = &t[D_800DDC28.b6E];
    if (e->h10 == 0xFF) {
        e->h10 = 1;
        func_800C476C();
    }
}

void func_800C4908(void) {
    S800DDD38 *t = D_800DDD38;
    s32 a = D_800DDC28.b6F;
    s32 b = D_800DDC28.b6E;
    t[a].h10 = 3;
    t[b].h10 = 3;
    func_800C476C();
}

void func_800C4968(void) {
    S800DDD38 *t = D_800DDD38;
    s32 a = D_800DDC28.b6F;
    s32 b = D_800DDC28.b6E;
    t[a].h10 = 0;
    t[b].h10 = 0;
}

typedef struct { u8 pad[4]; u16 h4; u8 pad2[2]; } SDBD0;
extern SDBD0 D_800DDBD0[];
void func_800C49AC(void) {
    SDBD0 *t = D_800DDBD0;
    S800DDC28 *c = &D_800DDC28;
    if (t[c->b6E].h4 & 4) c->h66 = c->h66 * 125 / 100;
    if (t[c->b6F].h4 & 8) c->h66 = c->h66 * 75 / 100;
}

typedef struct { u8 p0[0x1B0]; s32 w1B0; u8 p[0x22C]; u8 b3E0[0x4C]; s16 h42C; u8 p1[0xA]; } Bt_h4A68;
typedef struct { u8 p[0x11F]; u8 b11F; u8 p1[0x2C]; s16 h14C; } Ga_h4A68;
typedef struct { u8 p[0x1E]; s16 h1E; } Iz_h4A68;
typedef struct { u8 p[0xA8]; s32 wA8; } Mo_h4A68;
typedef struct { u8 p[0x10]; s16 h10; u8 p1[0x1E]; } En_h4A68;
typedef struct { u8 p[0x10]; Mo_h4A68 *w10; Iz_h4A68 *w14; u8 p1[0xC]; u16 h24; u8 p2[0x26]; s32 w4C, w50; u8 p3[0x10]; s16 h64; u8 p4[6]; u8 b6C, b6D, b6E, b6F; } Gx_h4A68;
extern Gx_h4A68 D_800DDC28_h4A68 asm("D_800DDC28");
extern Ga_h4A68 D_800DAF20_h4A68 asm("D_800DAF20");
extern s16 D_800D8BC8_h4A68[] asm("D_800D8BC8");
extern s16 D_800D8BD0_h4A68[] asm("D_800D8BD0");
extern Bt_h4A68 D_800DB078_h4A68[] asm("D_800DB078");
extern u8 D_800DB021_h4A68 asm("D_800DB021");
extern u8 D_800D8C1A_h4A68 asm("D_800D8C1A");
extern s32 func_800BC5D4_h4A68(s32) asm("func_800BC5D4");
extern u16 func_80019690_h4A68(s32, s32) asm("func_80019690");
extern En_h4A68 D_800DDD38_h4A68[] asm("D_800DDD38");
extern void func_800C476C_h4A68(void) asm("func_800C476C");
void func_800C4A68(void) {
    s32 i, n;
    Ga_h4A68 *g = &D_800DAF20_h4A68;
    s32 k;

    D_800DDC28_h4A68.h64 = D_800DDC28_h4A68.w14->p[k = g->b11F] * D_800DDC28_h4A68.w14->h1E / 100;
    n = 0;
    if (D_800DDC28_h4A68.b6E < 3) {
        n = D_800DAF20_h4A68.h14C;
    }
    D_800DDC28_h4A68.h64 -= D_800DDC28_h4A68.h24;
    if (D_800DDC28_h4A68.h64 < 0) {
        D_800DDC28_h4A68.h64 = 0;
    }
    for (i = 0; i < n; i++) {
        D_800DDC28_h4A68.h64 += (D_800D8BC8_h4A68[k] - D_800DDC28_h4A68.h64) * D_800D8BD0_h4A68[k] / 100;
        if (D_800DDC28_h4A68.h64 >= 100) {
            D_800DDC28_h4A68.h64 = 99;
        }
    }
    if (D_800DDC28_h4A68.w4C & 0x1000) {
        D_800DDC28_h4A68.h64 = 99;
    }
    if (D_800DB078_h4A68[D_800DB021_h4A68].w1B0 & 0x20000) {
        D_800DDC28_h4A68.h64 /= 2;
    }
    if (D_800DDC28_h4A68.w50 & 0x4000) {
        D_800DDC28_h4A68.h64 = 100;
        D_800DB078_h4A68[D_800DDC28_h4A68.b6F].b3E0[D_800D8C1A_h4A68] = 0;
        D_800DDC28_h4A68.w10->wA8 &= func_800BC5D4_h4A68(0xE);
    }
    if (func_80019690_h4A68(0, 1000) > D_800DDC28_h4A68.h64 * 10) {
        D_800DDC28_h4A68.b6C = 1;
    }
    if (D_800DDC28_h4A68.b6C != 0) {
        D_800DDD38_h4A68[D_800DDC28_h4A68.b6F].h10 = 2;
        if (D_800DDD38_h4A68[D_800DDC28_h4A68.b6E].h10 == 0xFF) {
            D_800DDD38_h4A68[D_800DDC28_h4A68.b6E].h10 = 2;
            func_800C476C_h4A68();
        }
    }
}

u16 func_80019690(s32, s32);
u8 func_800C4D08(void) {
    D_800DDC28.b81 = 0;
    if (func_80019690(1, 0x63) <= *(s16 *)((u8 *)D_800DDC28.p + 0xA)) {
        D_800DDC28.b81 = 1;
    }
    return D_800DDC28.b81;
}

void func_800C4D68(void) {
    S800DDC28 *d = &D_800DDC28;
    if (d->w58 & d->w4C) {
        d->b70 = 1;
    }
    if (d->w5C & d->w54) {
        d->b71 = 1;
    }
}

void func_800C4DB0(void) {
    u32 m = D_800DDC28.w54 & 0xE007FFFF;
    if (*(u32 *)(D_800DDC28.p + 0x1C) & m) {
        D_800DDC28.b71 = 1;
    }
}

typedef struct { u8 p[0x6A]; s16 h6A; u8 p1[0x1A]; u8 b86; u8 b87; u8 b88[7]; u8 b8F[7]; u8 b96[7]; } Gx_h4DE8;
extern Gx_h4DE8 D_800DDC28_h4DE8 asm("D_800DDC28");
extern s16 D_800DDF50_h4DE8[] asm("D_800DDF50");
extern u8 D_800D940C_h4DE8[] asm("D_800D940C");
extern u16 D_800D9414_h4DE8[] asm("D_800D9414");
extern u8 D_800DAA38_h4DE8 asm("D_800DAA38");
void func_800C4DE8(s32 a) {
    s32 i;
    s32 k;

    for (i = 0; i < 7; i++) {
        D_800DDF50_h4DE8[i] = D_800DDC28_h4DE8.b88[i];
    }
    for (i = 0; i < 6; i++) {
        if (D_800DDF50_h4DE8[i] != 0 && D_800DDF50_h4DE8[D_800D940C_h4DE8[i]] != 0) {
            k = D_800DDF50_h4DE8[i] > D_800DDF50_h4DE8[D_800D940C_h4DE8[i]] ? D_800DDF50_h4DE8[D_800D940C_h4DE8[i]] : D_800DDF50_h4DE8[i];
            D_800DDF50_h4DE8[i] -= k;
            D_800DDF50_h4DE8[D_800D940C_h4DE8[i]] -= k;
        }
    }
    for (i = 0; i < 7; i++) {
        if (D_800DDC28_h4DE8.b96[i] != 0) {
            if (D_800DDF50_h4DE8[D_800D940C_h4DE8[i]] != 0) {
                if (i != 6) {
                    k = D_800DDC28_h4DE8.b96[i] >= D_800DDF50_h4DE8[D_800D940C_h4DE8[i]] ? D_800DDF50_h4DE8[D_800D940C_h4DE8[i]] : D_800DDC28_h4DE8.b96[i];
                    D_800DDF50_h4DE8[D_800D940C_h4DE8[i]] -= k;
                }
            } else if (D_800DDF50_h4DE8[i] != 0) {
                D_800DDF50_h4DE8[i] += D_800DDC28_h4DE8.b96[i];
            }
            if (D_800DDC28_h4DE8.b8F[i] != 0) {
                D_800DDC28_h4DE8.b8F[i] += D_800DDC28_h4DE8.b96[i];
            }
        }
    }
    for (i = 0; i < 6; i++) {
        D_800DDF50_h4DE8[i] -= D_800DDC28_h4DE8.b8F[i];
    }
    if (D_800DDF50_h4DE8[D_800DDC28_h4DE8.b86] < 0) {
        D_800DDC28_h4DE8.h6A = 500;
    } else {
        D_800DDC28_h4DE8.h6A = D_800D9414_h4DE8[D_800DDF50_h4DE8[D_800DDC28_h4DE8.b86]];
    }
    if ((u8)a != 0) {
        switch (D_800DAA38_h4DE8 & 3) {
        case 1:
            D_800DDC28_h4DE8.h6A /= 2;
            break;
        case 2:
            D_800DDC28_h4DE8.h6A = D_800DDC28_h4DE8.h6A * 300 / 200;
            break;
        }
    }
}

typedef struct { u8 p[5]; u8 b5; } It_h50AC;
typedef struct { It_h50AC *w0; u8 p[0x48]; s32 w4C; s32 w50; s32 w54; u8 p1[0xE]; s16 h66; u8 p2[4]; u8 b6C, b6D, b6E, b6F; u8 p3[0xC]; s16 h7C, h7E; u8 p4[6]; u8 b86, b87; u8 p5[0x16]; u8 b9E; } Gx_h50AC;
typedef struct { u8 p[0x10]; s16 h10; u8 p1[0x18]; s16 h2A; u8 p2[4]; } Bt_h50AC;
extern void func_800C50AC_h50AC(u8) asm("func_800C50AC");
extern Gx_h50AC D_800DDC28_h50AC asm("D_800DDC28");
extern void func_800C47C8_h50AC(void) asm("func_800C47C8");
extern u8 D_800DB03E_h50AC asm("D_800DB03E");
extern u8 D_800D940C_h50AC[] asm("D_800D940C");
extern void func_800C49AC_h50AC(void) asm("func_800C49AC");
extern void func_800C4908_h50AC(void) asm("func_800C4908");
extern void func_800C4968_h50AC(void) asm("func_800C4968");
extern void func_800C4894_h50AC(void) asm("func_800C4894");
extern Bt_h50AC D_800DDD38_h50AC[] asm("D_800DDD38");
void func_800C50AC_h50AC(u8 a) {
    u8 m = 0;
    u8 c = 0;

    D_800DDC28_h50AC.h66 = D_800DDC28_h50AC.h7C * (D_800DDC28_h50AC.h7E + 100) / 100;
    if (D_800DDC28_h50AC.h66 < 0) {
        D_800DDC28_h50AC.h66 = 0;
    }
    if (a != 0) {
        if (D_800DDC28_h50AC.w54 & 0x10000) {
            m = 1;
        }
        if (D_800DDC28_h50AC.w54 & 0x4000) {
            c = 1;
        }
        if (D_800DDC28_h50AC.b9E != 0) {
            if (D_800DDC28_h50AC.b9E & D_800DDC28_h50AC.w0->b5) {
                c = 1;
            }
        }
    } else {
        if (D_800DDC28_h50AC.w54 & 0x8000) {
            m = 1;
        }
        if (D_800DDC28_h50AC.w54 & 0x2000) {
            c = 1;
        }
    }
    if (m != 0) {
        D_800DDC28_h50AC.h66 = -1;
        func_800C47C8_h50AC();
        if (D_800DB03E_h50AC != 1) {
            D_800DDC28_h50AC.b6C = 1;
        }
    } else {
        if (D_800DDC28_h50AC.b86 == D_800D940C_h50AC[D_800DDC28_h50AC.b87]) {
            D_800DDC28_h50AC.h66 = D_800DDC28_h50AC.h66 * 300 / 200;
        }
        func_800C49AC_h50AC();
        if (D_800DDC28_h50AC.h66 != 0) {
            if (c != 0) {
                func_800C4908_h50AC();
            } else {
                func_800C4968_h50AC();
            }
            if (D_800DDC28_h50AC.w4C & 0x40000) {
                D_800DDD38_h50AC[D_800DDC28_h50AC.b6E].h10 = 3;
                D_800DDD38_h50AC[D_800DDC28_h50AC.b6E].h2A = D_800DDC28_h50AC.h66;
            }
        } else {
            func_800C4894_h50AC();
        }
    }
    D_800DDD38_h50AC[D_800DDC28_h50AC.b6F].h2A = D_800DDC28_h50AC.h66;
}

extern u8 D_800DB03E;
void func_800C49AC(void);
void func_800C52F8(void) {
    S800DDC28 *d = &D_800DDC28;
    u8 f1 = 0;
    u8 f2 = 0;
    if (d->h66 < 0) d->h66 = 0;
    if (d->w54 & 0x8000) f1 = 1;
    if (d->w54 & 0x2000) f2 = 1;
    if (f1) {
        d->h66 = -1;
        func_800C47C8();
        if (D_800DB03E != 1) d->b6C = 1;
    } else {
        func_800C49AC();
        if (d->h66 != 0) {
            if (f2) func_800C4908();
            else func_800C4968();
            if (D_800DDC28.w4C & 0x40000) {
                D_800DDD38[D_800DDC28.b6E].h10 = 3;
                D_800DDD38[D_800DDC28.b6E].h2A = D_800DDC28.h66;
            }
        } else {
            func_800C4894();
        }
    }
}

typedef struct { u8 p[0xE]; u16 hE, h10; u8 p0[2]; u32 w14; u8 p1[2]; u8 b1A; u8 p2[0xF]; u16 h2A; u8 p3[3]; u8 b2F; } Q3_h542C;
typedef struct { u8 p0[0x6B]; u8 b6B, b6C; u8 p1[9]; u8 b76; u8 p2[0x1B]; u16 h92; u8 p3[0x52]; u8 bE6, bE7, bE8, bE9, bEA, bEB, bEC; u8 p4[0x13]; u8 b100; u8 p6[2]; u8 b103; u8 p7[2]; s16 h106; u8 b108; u8 p5[0x17]; u16 h120; u8 b122; u8 p8[0xE]; u8 b131[3]; u8 p9[8]; u8 b13C; u8 pA[7]; u8 b144; s16 h146[3]; } Di_h542C;
typedef struct { u8 p[3]; u8 b3; u8 p1[4]; s16 h8, hA, hC, hE; u8 p2[4]; u8 b14[4]; s32 w18; } Pa_h542C;
typedef struct { u8 p[0x377]; u8 b377; } Pe_h542C;
typedef struct { Pa_h542C *w0; s32 w4; Pe_h542C *w8; s32 wC, w10; Pa_h542C *w14; u8 p1[0xE]; s16 h26, h28, h2A; u8 p2[0x24]; u32 w50, w54; u8 p3[8]; s16 h60; u8 p4[4]; s16 h66, h68, h6A; u8 b6C, b6D, b6E, b6F, b70, b71, b72, b73; s16 h74, h76, h78, h7A, h7C, h7E; u8 p5[3]; u8 b83[3], b86, b87; u8 p6[0x18]; s16 hA0; } Dc_h542C;
extern void func_800C542C_h542C(void) asm("func_800C542C");
extern Dc_h542C D_800DDC28_h542C asm("D_800DDC28");
extern Q3_h542C D_800DDD38_h542C[] asm("D_800DDD38");
extern Di_h542C D_800DAF20_h542C asm("D_800DAF20");
extern s8 D_800D930C_h542C[] asm("D_800D930C");
extern u16 func_80019690_h542C(s32, s32) asm("func_80019690");
extern void func_800C476C_h542C() asm("func_800C476C");
extern void func_800C50AC_h542C(s32) asm("func_800C50AC");
void func_800C542C_h542C(void) {
    s32 lo = 0;
    s32 hi = 0xF;
    u8 c;

    if (D_800DDC28_h542C.b70 != 0) {
        D_800DDC28_h542C.h78 = D_800DDC28_h542C.h7A = D_800DDC28_h542C.h78 * 3 / 4;
    }
    D_800DDC28_h542C.h7C = D_800DDC28_h542C.h78 * D_800DDC28_h542C.h6A / 1000;
    if (D_800DDC28_h542C.w50 & 0x100) {
        lo = 5;
    }
    if ((D_800DDD38_h542C[D_800DDC28_h542C.b6E].w14 >> 15) & 1) {
        hi = 7;
    }
    if (func_80019690_h542C(lo, D_800DDC28_h542C.b73) >= hi) {
        D_800DDC28_h542C.b71 = 1;
    }
    if (D_800DDC28_h542C.b71 != 0) {
        s32 n = D_800DDC28_h542C.b6F;
        s32 m = D_800DDC28_h542C.b6E;

        D_800DDD38_h542C[n].w14 |= 4;
        D_800DDD38_h542C[m].w14 |= 4;
        c = D_800D930C_h542C[D_800DDC28_h542C.w14->b3 * 16 + 15];
        if ((s8)c < 0) {
            D_800DDC28_h542C.h7E = ~((u8)~c + 1) + 1;
        } else {
            D_800DDC28_h542C.h7E = (u8)c;
        }
    } else {
        func_800C476C_h542C();
        D_800DDC28_h542C.h7E = 0;
    }
    if (D_800DDC28_h542C.b6F < 3 && D_800DAF20_h542C.b131[D_800DDC28_h542C.b6F] != 0) {
        D_800DDC28_h542C.h7C /= 2;
    }
    func_800C50AC_h542C(0);
}

typedef struct { u8 p[0x373]; u8 b373; u8 p1[0xBA]; s16 h42E; u8 p2[8]; } Un_h5658;
typedef struct { u8 p[0x14]; s32 w14; u8 p1[0x18]; } Dt_h5658;
typedef struct { u8 p[5]; u8 b5; } Sk_h5658;
typedef struct { Sk_h5658 *w0; u8 p[0x50]; s32 w54; u8 p1[0x12]; s16 h6A; u8 b6C, b6D, b6E, b6F, b70, b71; u8 p2[6]; s16 h78, h7A, h7C, h7E; } Dc_h5658;
extern Un_h5658 D_800DB078_h5658[] asm("D_800DB078");
extern Dt_h5658 D_800DDD38_h5658[] asm("D_800DDD38");
extern Dc_h5658 D_800DDC28_h5658 asm("D_800DDC28");
extern u8 D_800D8AB0_h5658[] asm("D_800D8AB0");
extern u8 D_800D940C_h5658[] asm("D_800D940C");
extern s32 func_80019690_h5658(s32, s32) asm("func_80019690");
extern void func_800C476C_h5658(void) asm("func_800C476C");
void func_800C5658(void) {
    u8 v;
    s32 x, y, z, f, g;

    v = D_800DB078_h5658[D_800DDC28_h5658.b6F].b373;
    if (D_800DDC28_h5658.b70 != 0) {
        D_800DDC28_h5658.h78 = D_800DDC28_h5658.h7A = D_800DDC28_h5658.h78 * 3 / 4;
    }
    D_800DDC28_h5658.h7C = D_800DDC28_h5658.h78 * D_800DDC28_h5658.h6A / 1000;
    D_800DDC28_h5658.h7E = func_80019690_h5658(0, 5);
    if (D_800DDC28_h5658.b71 != 0) {
        D_800DDC28_h5658.h7E = 0x32;
        f = D_800DDC28_h5658.b6F;
        g = D_800DDC28_h5658.b6E;
        D_800DDD38_h5658[f].w14 |= 4;
        D_800DDD38_h5658[g].w14 |= 4;
    } else {
        func_800C476C_h5658();
    }
    if (D_800DB078_h5658[D_800DDC28_h5658.b6F].h42E < 100) {
        D_800DDC28_h5658.h7C = D_800DDC28_h5658.h7C * 120 / 100;
    } else if (D_800DB078_h5658[D_800DDC28_h5658.b6F].h42E > 100) {
        D_800DDC28_h5658.h7C = D_800DDC28_h5658.h7C * 80 / 100;
    }
    x = D_800D8AB0_h5658[D_800DDC28_h5658.w54 & 0x3F];
    if (x != 0) {
        x--;
        if (D_800D940C_h5658[x] == D_800D8AB0_h5658[D_800DDC28_h5658.w0->b5 >> 2] - 1) {
            D_800DDC28_h5658.h7C = D_800DDC28_h5658.h7C * 120 / 100;
        } else if (x == D_800D8AB0_h5658[D_800DDC28_h5658.w0->b5 >> 2] - 1) {
            D_800DDC28_h5658.h7C = D_800DDC28_h5658.h7C * 80 / 100;
        }
    }
    if (v & 2) {
        if (D_800D940C_h5658[v >> 2] == D_800D8AB0_h5658[D_800DDC28_h5658.w0->b5 >> 2] - 1) {
            D_800DDC28_h5658.h7C = D_800DDC28_h5658.h7C * 150 / 100;
        }
    }
}

void func_800C5658(void);
void func_800C50AC(s32);
void func_800C5964(void) {
    func_800C5658();
    func_800C50AC(1);
}

void func_800C49AC(void);
void func_800C598C(void) {
    S800DDC28 *d = &D_800DDC28;
    u16 t = d->h74;
    s16 a;
    s16 b;
    *(u16 *)((u8 *)d + 0x76) = t;
    a = ((s16)t * *(s16 *)((u8 *)d + 0x68)) / 1000;
    *(s16 *)((u8 *)d + 0x78) = a;
    b = (a * *(s16 *)((u8 *)d + 0x6A)) / 1000;
    d->h7C = b;
    d->h66 = b;
    if (b >= 1000) d->h66 = 999;
    D_800DDD38[d->b6F].h2A = d->h66;
    func_800C49AC();
    if (d->h66 != 0) {
        if (d->w54 & 0x02000000) {
            D_800DDD38[d->b6F].h10 = 0;
        } else {
            func_800C4908();
        }
    } else {
        func_800C4894();
    }
}

typedef struct { u8 p[0xE]; u16 hE, h10; u8 p0[2]; u32 w14; u8 p1[2]; u8 b1A; u8 p2[0xF]; u16 h2A; u8 p3[3]; u8 b2F; } Q3_h5ACC;
typedef struct { u8 p[3]; u8 b3; u8 p1[4]; s16 h8, hA, hC, hE; u8 p2[4]; u8 b14[4]; s32 w18; } Pa_h5ACC;
typedef struct { u8 p[0x377]; u8 b377; } Pe_h5ACC;
typedef struct { Pa_h5ACC *w0; s32 w4; Pe_h5ACC *w8; s32 wC, w10; Pa_h5ACC *w14; u8 p1[0xE]; s16 h26, h28, h2A; u8 p2[0x24]; u32 w50, w54; u8 p3[8]; s16 h60; u8 p4[4]; s16 h66, h68, h6A; u8 b6C, b6D, b6E, b6F, b70, b71, b72, b73; s16 h74, h76, h78, h7A, h7C, h7E; u8 p5[3]; u8 b83[3], b86, b87; u8 p6[0x18]; s16 hA0; } Dc_h5ACC;
extern void func_800C5ACC_h5ACC(void) asm("func_800C5ACC");
extern Dc_h5ACC D_800DDC28_h5ACC asm("D_800DDC28");
extern Q3_h5ACC D_800DDD38_h5ACC[] asm("D_800DDD38");
extern u8 D_800D940C_h5ACC[] asm("D_800D940C");
extern u8 D_800DB03E_h5ACC asm("D_800DB03E");
extern void func_800C5658_h5ACC() asm("func_800C5658");
extern void func_800C47C8_h5ACC() asm("func_800C47C8");
extern void func_800C49AC_h5ACC() asm("func_800C49AC");
extern void func_800C4894_h5ACC() asm("func_800C4894");
void func_800C5ACC_h5ACC(void) {
    func_800C5658_h5ACC();
    D_800DDC28_h5ACC.h66 = D_800DDC28_h5ACC.h7C * (D_800DDC28_h5ACC.h7E + 100) / 100;
    if (D_800DDC28_h5ACC.h66 < 0) {
        D_800DDC28_h5ACC.h66 = 0;
    }
    if (D_800DDC28_h5ACC.w54 & 0x10000) {
        func_800C47C8_h5ACC();
        D_800DDC28_h5ACC.h66 = -1;
        if (D_800DB03E_h5ACC != 1) {
            D_800DDC28_h5ACC.b6C = 1;
        }
    } else {
        if (D_800DDC28_h5ACC.b86 == D_800D940C_h5ACC[D_800DDC28_h5ACC.b87]) {
            D_800DDC28_h5ACC.h66 = D_800DDC28_h5ACC.h66 * 300 / 200;
        }
        func_800C49AC_h5ACC();
        if (D_800DDC28_h5ACC.h66 != 0) {
            D_800DDD38_h5ACC[D_800DDC28_h5ACC.b6E].h10 = 3;
            D_800DDD38_h5ACC[D_800DDC28_h5ACC.b6F].h10 = 0;
        } else {
            func_800C4894_h5ACC();
        }
    }
    if (D_800DDC28_h5ACC.w0->hE != 0) {
        D_800DDD38_h5ACC[D_800DDC28_h5ACC.b6E].h2A = D_800DDC28_h5ACC.h66 / D_800DDC28_h5ACC.w0->hE;
    } else {
        D_800DDD38_h5ACC[D_800DDC28_h5ACC.b6E].h2A = D_800DDC28_h5ACC.h66;
    }
    D_800DDD38_h5ACC[D_800DDC28_h5ACC.b6F].h2A = D_800DDC28_h5ACC.h66;
}

void func_800C49AC(void);
void func_800C5CC4(void) {
    S800DDC28 *c = &D_800DDC28;
    c->h66 = c->h74;
    func_800C49AC();
    D_800DDD38[c->b6F].h2A = c->h66;
    if (c->h66) {
        if (c->w54 & 0x2000000) {
            func_800C4968();
        } else {
            func_800C4908();
        }
    } else {
        func_800C4894();
    }
}

typedef struct { u8 pad0[4]; u8 *p4; u8 *p8; u8 pad1[0x1A]; s16 h26; u8 pad2[2]; s16 h2A; u8 pad3[0x34]; s16 h60; u8 pad4[6]; s16 h68; u8 pad5[0xA]; s16 h74; s16 h76; s16 h78; u8 pad6[0x26]; s16 hA0; } SC5D64;
extern SC5D64 D_800DDC28_q asm("D_800DDC28");
void func_800C5D64(void) {
    s32 i;
    s32 a;
    s32 b;
    s32 t;

    i = 0;
    a = 0;
    if (D_800DDC28_q.h60 >= 0) {
        do {
            i++;
        a += D_800DDC28_q.hA0 * 100 - D_800DDC28_q.hA0 * (u16)func_80019690(0, D_800DDC28_q.p4[0x35B]);
        } while (i <= D_800DDC28_q.h60);
        i = 0;
    }
    b = i;
    if (D_800DDC28_q.h26 >= 0) {
        do {
            i++;
        b += D_800DDC28_q.h2A * 100 - D_800DDC28_q.h2A * (u16)func_80019690(0, D_800DDC28_q.p8[0x377]);
        } while (i <= D_800DDC28_q.h26);
    }
    D_800DDC28_q.h74 = (a - b) * D_800DDC28_q.h68 / 20000;
    t = (D_800DDC28_q.hA0 - D_800DDC28_q.h2A) / 2;
    if (D_800DDC28_q.h74 < t) {
        D_800DDC28_q.h74 = t;
    }
    if (D_800DDC28_q.h74 < 0) {
        D_800DDC28_q.h74 = func_80019690(0, 3);
    }
    D_800DDC28_q.h76 = D_800DDC28_q.h74;
    D_800DDC28_q.h78 = D_800DDC28_q.h74;
}

typedef struct { u8 p0[0x1B0]; s32 w1B0; u8 p[0x22C]; u8 b3E0[0x4C]; s16 h42C; u8 p1[0xA]; } Bt_h5F0C;
typedef struct { u8 p[8]; s16 h8; u8 p1[2]; u16 hC; } Ix_h5F0C;
typedef struct { u8 p[0x377]; u8 b377; } Iy_h5F0C;
typedef struct { Ix_h5F0C *w0; s32 w4; Iy_h5F0C *w8; u8 p[0x1C]; s16 h28; u8 p1[2]; s16 h2C; u8 p2[0x34]; s16 h62; u8 p3[4]; s16 h68; u8 p4[4]; u8 b6E; u8 p5[5]; s16 h74, h76, h78; u8 p6[0x28]; s16 hA2; } Gx_h5F0C;
extern Gx_h5F0C D_800DDC28_h5F0C asm("D_800DDC28");
extern u16 func_80019690_h5F0C(s32, s32) asm("func_80019690");
extern Bt_h5F0C D_800DB078_h5F0C[] asm("D_800DB078");
void func_800C5F0C(void) {
    s32 i, s, t, r;

    for (i = 0, s = 0; i <= D_800DDC28_h5F0C.h62 + D_800DDC28_h5F0C.hA2; i++) {
        s32 r = func_80019690_h5F0C(0, D_800DDC28_h5F0C.w0->hC);
        s += D_800DDC28_h5F0C.w0->h8 * 100 - D_800DDC28_h5F0C.w0->h8 * r;
    }
    for (i = 0, t = 0; i <= D_800DDC28_h5F0C.h28; i++) {
        s32 r = func_80019690_h5F0C(0, D_800DDC28_h5F0C.w8->b377);
        t += D_800DDC28_h5F0C.h2C * 100 - D_800DDC28_h5F0C.h2C * r;
    }
    D_800DDC28_h5F0C.h74 = (s - t) * D_800DDC28_h5F0C.h68 / 400000;
    r = (D_800DDC28_h5F0C.w0->h8 - D_800DDC28_h5F0C.h2C) / 4;
    if (D_800DDC28_h5F0C.h74 < r) {
        D_800DDC28_h5F0C.h74 = r;
    }
    if (D_800DDC28_h5F0C.h74 < 0) {
        D_800DDC28_h5F0C.h74 = func_80019690_h5F0C(0, 3);
    }
    D_800DDC28_h5F0C.h76 = D_800DDC28_h5F0C.h74;
    D_800DDC28_h5F0C.h78 = D_800DDC28_h5F0C.h74;
    if (D_800DB078_h5F0C[D_800DDC28_h5F0C.b6E].h42C > 100) {
        D_800DDC28_h5F0C.h78 = D_800DDC28_h5F0C.h74 * 120 / 100;
    }
    if (D_800DB078_h5F0C[D_800DDC28_h5F0C.b6E].h42C < 100) {
        D_800DDC28_h5F0C.h78 = D_800DDC28_h5F0C.h78 * 80 / 100;
    }
}

typedef struct { u8 pad[0x62]; s16 h62; u8 pad2[0x10]; s16 h74; } SC61A4;
extern SC61A4 D_800DDC28_c asm("D_800DDC28");
void func_800C61A4_d(s16 a0) asm("func_800C61A4");
void func_800C61A4_d(s16 a0) {
    s32 i, sum;
    sum = i = 0;
    for (; i <= D_800DDC28_c.h62; i++) {
        sum += a0 * 100 - func_80019690(0, (u16)a0);
    }
    D_800DDC28_c.h74 = sum / 400;
    if (D_800DDC28_c.h74 < 0) D_800DDC28_c.h74 = 1;
}

void func_800C61A4(s32);
void func_800C6284(void) {
    func_800C61A4(*(s16 *)(D_800DDC28.p + 0xA));
}

void func_800C62B0(void) {
    func_800C61A4(*(s16 *)(D_800DDC28.p + 0xC));
}

typedef struct { u8 p[3]; u8 b3; u8 p1[4]; s16 h8, hA, hC, hE; u8 p2[4]; u8 b14[4]; s32 w18; } Pa_h62DC;
typedef struct { u8 p[0x377]; u8 b377; } Pe_h62DC;
typedef struct { Pa_h62DC *w0; s32 w4; Pe_h62DC *w8; s32 wC, w10; Pa_h62DC *w14; u8 p1[0xE]; s16 h26, h28, h2A; u8 p2[0x24]; u32 w50, w54; u8 p3[8]; s16 h60; u8 p4[4]; s16 h66, h68, h6A; u8 b6C, b6D, b6E, b6F, b70, b71, b72, b73; s16 h74, h76, h78, h7A, h7C, h7E; u8 p5[3]; u8 b83[3], b86, b87; u8 p6[0x18]; s16 hA0; } Dc_h62DC;
extern void func_800C62DC_h62DC(s16) asm("func_800C62DC");
extern Dc_h62DC D_800DDC28_h62DC asm("D_800DDC28");
extern u16 func_80019690_h62DC(s32, s32) asm("func_80019690");
void func_800C62DC_h62DC(s16 a) {
    s32 i, s, t, v;

    i = 0;
    s = 0;
    for (; i <= D_800DDC28_h62DC.h60; i++) {
        s += a * 100 - a * func_80019690_h62DC(0, (u16)D_800DDC28_h62DC.w0->hC);
    }
    i = 0;
    t = 0;
    for (; i <= D_800DDC28_h62DC.h26; i++) {
        t += D_800DDC28_h62DC.h2A * 100 - D_800DDC28_h62DC.h2A * func_80019690_h62DC(0, D_800DDC28_h62DC.w8->b377);
    }
    D_800DDC28_h62DC.h74 = (s - t) * D_800DDC28_h62DC.h68 / 400000;
    v = (D_800DDC28_h62DC.hA0 - D_800DDC28_h62DC.h2A) / 4;
    if (D_800DDC28_h62DC.h74 < v) {
        D_800DDC28_h62DC.h74 = v;
    }
    if (D_800DDC28_h62DC.h74 < 0) {
        D_800DDC28_h62DC.h74 = 1;
    }
    D_800DDC28_h62DC.h78 = D_800DDC28_h62DC.h76 = D_800DDC28_h62DC.h74;
}

void func_800C62DC(s32);
void func_800C6494(void) {
    func_800C62DC(*(s16 *)(D_800DDC28.p + 0x8));
}

void func_800C64C0(void) {
    D_800DDC28.h74 = *(u16 *)(D_800DDC28.p + 0xA);
}

extern u16 D_8007104E;
void func_800C62DC(s32);
void func_800C64DC(s16 a0) {
    func_800C62DC((s16)(*(u16 *)(D_800DDC28.p + 8) + D_8007104E * a0));
}

void func_800C6528(s16 a0) {
    S800DB078 *t = D_800DB078;
    S800DDC28 *c = &D_800DDC28;
    if ((s16)(t[c->b6F].h19E += a0 * 10) >= 0x47) {
        t[c->b6F].h19E = 0x46;
    }
}

u16 func_80019690(s32, s32);
void func_800C65B8(s16 a0) {
    s32 i;
    for (i = 0; i < 80; i++) {
        if (func_80019690(0, 99) < a0) {
            u16 v = D_800DB078[D_800DDC28.b6F].h1D4[i];
            if (v & 1) D_800DB078[D_800DDC28.b6F].h1D4[i] = v & 0xFFFE;
        }
    }
}

extern s32 D_800D8C4C[];
extern u8 D_800D8C0C[];
extern u8 D_800D8BD8[];
extern u8 D_800D9428;

void func_800C6670(u8 a0, u8 a1) {
    u32 m;
    s32 j;
    s32 o;
    u8 *d;
    u8 *e;
    u8 *t;
    u8 k;

    m = func_800BC5B4(a0);
    d = (u8 *)&D_800DDC28;
    j = a1;
    o = j * 4;
    e = d + o;
    if (!(m & *(s32 *)(e + 0x50)) && !(*(s32 *)(e + 0x30) & func_800BC5B4(a0))) {
        t = *(u8 **)(d + 0x10) + (j + 2) * 4;
        *(s32 *)(t + 0xA8) |= m;
        if (m & D_800D8C4C[j]) {
            k = D_800D8C0C[a0 + (j << 5)];
            (*(u8 **)(d + 0x20))[k] = D_800D8BD8[k] * d[0x80];
            if (j == 0 && (m & 0x20000000)) {
                D_800DB078[d[0x6F]].b1CF = 1;
                D_800D9428 = 1;
                D_800DB078[d[0x6F]].h16C += 3;
            }
        }
    }
}

typedef struct { u8 b[1]; } Pz_h67F8;
typedef struct { u8 p[0xA8]; u32 wA8[1]; } Fl_h67F8;
typedef struct { u8 p[0x3E0]; u8 b3E0[0x58]; } Pl_h67F8;
extern void func_800C67F8_h67F8(u8, u8, u8) asm("func_800C67F8");
extern u32 func_800BC5B4_h67F8(u8) asm("func_800BC5B4");
extern Fl_h67F8 *D_800DDC34_h67F8 asm("D_800DDC34");
extern Fl_h67F8 *D_800DDC38_h67F8 asm("D_800DDC38");
extern u32 D_800D8C4C_h67F8[] asm("D_800D8C4C");
extern u8 D_800D8C0C_h67F8[] asm("D_800D8C0C");
extern Pl_h67F8 D_800DB078_h67F8[] asm("D_800DB078");
extern u8 D_800DDC96_h67F8 asm("D_800DDC96");
extern Pz_h67F8 *D_800DDC48_h67F8 asm("D_800DDC48");
void func_800C67F8_h67F8(u8 a, u8 b, u8 c) {
    u32 m = func_800BC5B4_h67F8(a);

    if (c != 0) {
        D_800DDC34_h67F8->wA8[b + 2] &= ~m;
    } else {
        D_800DDC38_h67F8->wA8[b + 2] &= ~m;
    }
    if (m & D_800D8C4C_h67F8[b]) {
        if (c != 0) {
            D_800DB078_h67F8[D_800DDC96_h67F8].b3E0[D_800D8C0C_h67F8[a + b * 32]] = 0;
        } else {
            D_800DDC48_h67F8->b[D_800D8C0C_h67F8[a + b * 32]] = 0;
        }
    }
}

typedef struct { u8 p[5]; u8 b5; u8 p1[4]; s16 hA; } Ix_h692C;
typedef struct { u8 p[0x24]; u16 h24, h26, h28; u8 p1[0x82]; s32 wAC; u8 p2[4]; s32 wB4; } Mo_h692C;
typedef struct { Ix_h692C *w0; u8 p[0xC]; Mo_h692C *w10; u8 p1[0x1C]; s32 w30[2]; s32 w38[2]; u8 p2[0x14]; s32 w54; } Gx_h692C;
extern u8 func_800C692C_h692C(s32, s32) asm("func_800C692C");
extern Gx_h692C D_800DDC28_h692C asm("D_800DDC28");
extern s32 func_800BC5F4_h692C(s32, s32) asm("func_800BC5F4");
extern s32 func_800BC5B4_h692C(s32) asm("func_800BC5B4");
extern void func_800C6670_h692C(s32, s32) asm("func_800C6670");
extern s32 func_80019690_h692C(s32, s32) asm("func_80019690");
u8 func_800C692C_h692C(s32 a, s32 b) {
    s32 v[2];
    u8 r = 0;
    u8 f = 0;
    s32 m, i, j, h, p;

    if (D_800DDC28_h692C.w54 & 0x10000) {
        return 0;
    }
    m = b & 0xE0000000;
    v[0] = a;
    v[1] = b;
    if (m != 0) {
        Mo_h692C *o = D_800DDC28_h692C.w10;
        u8 g = (u32)(o->h24 - 0xF9) < 3;
        if ((u32)(o->h26 - 0xF9) < 3) {
            g = 1;
        }
        if ((u32)(o->h28 - 0xF9) < 3) {
            g = 1;
        }
        if (g) {
            if (o->wAC & m) {
                o->wAC &= 0x1FFFFFC0;
            }
            D_800DDC28_h692C.w54 &= 0x1FFFFFC0;
            f = 1;
            v[1] |= D_800DDC28_h692C.w0->b5 >> 2;
        } else {
            v[1] = b & 0x1FFFFFC0;
        }
    }
    if (v[1] & 0x3F) {
        D_800DDC28_h692C.w10->wB4 &= ~0x3F;
    }
    h = D_800DDC28_h692C.w0->hA;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 0x20; i++) {
            if (func_800BC5F4_h692C(v[j], (u8)i) != 0) {
                if (!(D_800DDC28_h692C.w30[j] & func_800BC5B4_h692C((u8)i))) {
                    u8 ok;
                    if (func_800BC5F4_h692C(D_800DDC28_h692C.w38[j], (u8)i) != 0) {
                        p = h << 1;
                    } else {
                        p = h;
                    }
                    ok = 1;
                    if (f) {
                        if (j == 1 && (i < 6 || i > 0x1C)) {
                            func_800C6670_h692C((u8)i, 1);
                            ok = 0;
                        }
                    }
                    if (ok) {
                        if (p >= (u16)func_80019690_h692C(1, 0x63)) {
                            func_800C6670_h692C((u8)i, (u8)j);
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}

void func_800C6B9C(void) {
}

s32 func_800C692C();
u8 func_800C6BA4(void) {
    return func_800C692C(*(s32 *)(D_800DDC28.p + 0x18), *(u32 *)(D_800DDC28.p + 0x1C) & 0xE007FFFF);
}

void func_800C6670(u8, u8);
void func_800C6BDC(u32 a0, u8 a1) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (func_800BC5F4(a0, i)) {
            func_800C6670(i, a1);
        }
    }
}

void func_800C67F8_b(u8, u8, u8) asm("func_800C67F8");
void func_800C6C4C(s32 a0, u32 a1, s32 a2) {
    u32 m[2];
    s32 i, j;
    m[0] = a0;
    m[1] = a1;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 0x20; i++) {
            if (func_800BC5F4(m[j], i)) {
                func_800C67F8_b(i, j, a2);
            }
        }
    }
}

void func_800C6C4C(s32, u32, s32);
void func_800C6CE4(void) {
    func_800C6C4C(*(s32 *)(D_800DDC28.p + 0x18), *(u32 *)(D_800DDC28.p + 0x1C) & 0xE007FFFF, 0);
}

s32 func_800C692C();
u8 func_800C6D20(void) {
    return func_800C692C();
}

void func_800C67F8(s32, s32, s32);
void func_800C6D40(s32 a0) {
    if (!(a0 & 0x4000)) {
        func_800C67F8(0xE, 0, 0);
    }
    if (!(a0 & 0x100000)) {
        func_800C67F8(0x14, 0, 0);
    }
}

void func_800C6D94(void) {
}

void func_800C6D9C(void) {
}

typedef struct { u8 p[0x60]; u16 h60, h62; u8 p1[0x1E]; u8 b82, b83; u8 p2[9]; u8 b8D[7]; } Gd_h6DA4;
typedef struct { u8 p[5]; u8 b5; u8 p1[0x26]; } It_h6DA4;
typedef struct { u8 p[0x30AC]; s16 h30AC, h30AE; } Gs_h6DA4;
extern u8 D_800D8AD4_h6DA4[] asm("D_800D8AD4");
extern u8 D_800DA970_h6DA4[] asm("D_800DA970");
extern Gd_h6DA4 D_800DA9B8_h6DA4 asm("D_800DA9B8");
extern It_h6DA4 *D_800DDEF0_h6DA4 asm("D_800DDEF0");
extern u8 D_800D9464_h6DA4[] asm("D_800D9464");
extern u8 D_800D8AB0_h6DA4[] asm("D_800D8AB0");
extern Gs_h6DA4 D_8006EBC8_h6DA4 asm("D_8006EBC8");
extern u8 D_800DA608_h6DA4[] asm("D_800DA608");
extern u8 D_800DDBCE_h6DA4 asm("D_800DDBCE");
extern u8 D_800D946C_h6DA4[] asm("D_800D946C");
extern void func_800BC368_h6DA4(u8) asm("func_800BC368");
extern void func_800BC3A0_h6DA4(s16, s16, s32, s32, s32) asm("func_800BC3A0");
extern void func_800BC614_h6DA4(s32) asm("func_800BC614");
extern void func_800BC4A0_h6DA4(s16, s16, s32) asm("func_800BC4A0");
static __inline__ u8 GE_h6DA4(s32 n) {
    It_h6DA4 *t = &D_800DDEF0_h6DA4[n];
    return D_800D9464_h6DA4[D_800D8AB0_h6DA4[t->b5 >> 2]];
}
static __inline__ u8 GF_h6DA4(s32 n) {
    return D_800D8AB0_h6DA4[D_800DDEF0_h6DA4[n].b5 >> 2];
}
static __inline__ It_h6DA4 *GH_h6DA4(s32 n) {
    return &D_800DDEF0_h6DA4[n];
}
void func_800C6DA4(void) {
    s32 i;
    u8 same = 1;
    u8 first = 1;
    u8 val, v;

    func_800BC368_h6DA4(0x80);
    func_800BC3A0_h6DA4(8, 0x18, 1, 2, 0x80808080);
    for (i = 0; i < 12; i++) {
        func_800BC368_h6DA4(D_800D8AD4_h6DA4[D_800DA970_h6DA4[i]]);
        if (D_800DA970_h6DA4[i] == 4) {
            func_800BC3A0_h6DA4(8, 0x18, i + 1, 3, 0x40404040);
        } else {
            func_800BC3A0_h6DA4(8, 0x18, i + 1, 2, 0x80808080);
        }
    }
    func_800BC368_h6DA4(0x80);
    if (D_800DA9B8_h6DA4.b82 == 1 || D_800DA9B8_h6DA4.b82 == 3 || D_800DA9B8_h6DA4.b82 == 4) {
        func_800BC3A0_h6DA4(8, 0x18, 2, 2, 0x80808080);
        i = 0xB;
        if (D_800DA9B8_h6DA4.h62 != 0) {
            i = 0xA;
        }
        func_800BC3A0_h6DA4(8, 0x18, i, 2, 0x80808080);
        i = 9;
        if (D_800DA9B8_h6DA4.h60 != 0) {
            It_h6DA4 *t = &D_800DDEF0_h6DA4[D_800DA9B8_h6DA4.h60];
            i = D_800D9464_h6DA4[D_800D8AB0_h6DA4[t->b5 >> 2]];
        }
        func_800BC3A0_h6DA4(8, 0x18, i, 2, 0x80808080);
    }
    for (i = 0; i < 3; i++) {
        v = D_800DA970_h6DA4[i * 4];
        if (v == 0x21) {
            continue;
        }
        if (!first) {
            if (val != v) {
                same = 0;
                break;
            }
        } else {
            val = v;
            first = 0;
        }
    }
    if (same) {
        func_800BC368_h6DA4(0x10);
        func_800BC3A0_h6DA4(0x3B, 0x1B, 0x26, 2, 0x80808080);
        func_800BC614_h6DA4(D_8006EBC8_h6DA4.h30AE);
        if (D_800DA608_h6DA4[7] != 0xFF) {
            func_800BC3A0_h6DA4(0x45, 0x1C, D_800DA608_h6DA4[7] + 0xF, 2, 0x80808080);
        }
        func_800BC3A0_h6DA4(0x49, 0x1C, D_800DA608_h6DA4[8] + 0xF, 2, 0x80808080);
        func_800BC3A0_h6DA4(0x4E, 0x1B, 0x27, 2, 0x80808080);
        func_800BC614_h6DA4(D_8006EBC8_h6DA4.h30AC);
        i = 0;
        if (D_800DA608_h6DA4[7] != 0xFF) {
            func_800BC3A0_h6DA4(0x54, 0x1C, D_800DA608_h6DA4[7] + 0xF, 2, 0x80808080);
            i = 1;
        }
        func_800BC3A0_h6DA4(i * 4 + 0x54, 0x1C, D_800DA608_h6DA4[8] + 0xF, 2, 0x80808080);
        D_800DDBCE_h6DA4 = 0;
        for (i = 0; i < 3; i++) {
            if (D_800DA970_h6DA4[i * 4] != 0x21) {
                D_800DDBCE_h6DA4 = D_800DA970_h6DA4[i * 4];
                break;
            }
        }
    } else {
        D_800DDBCE_h6DA4 = 0;
    }
    if (D_800DA9B8_h6DA4.b83 != 0) {
        func_800BC368_h6DA4(0xB8);
        for (i = 0; i < 7; i++) {
            if (D_800DA9B8_h6DA4.b8D[i] != 0) {
                func_800BC4A0_h6DA4(i * 0x10 + 0x68, 0x10, D_800D946C_h6DA4[D_800DA9B8_h6DA4.b8D[i]]);
            }
        }
    }
}

extern u8 D_800DA611;
extern u8 D_800DDEEE;
extern u8 D_8007E9E8[];
void func_800C71CC(void) {
    if (D_800DA611 && D_8006B440) {
        func_800BC368(0xB0);
        if (D_800DDEEE) {
            u16 f = *(u16 *)D_8007E9E8;
            if (f & 2) {
                func_800BC3A0(0xE8, 0x90, 1, 3, 0x80808080);
            } else if (f & 1) {
                func_800BC3A0(0xE8, 0x90, 2, 3, 0x80808080);
            }
        }
    }
}

typedef struct { s16 h0; u8 b2; } Tt_h7274;
typedef struct { s16 x, y, w, h; } Rc_h7274;
extern Tt_h7274 D_800D9474_h7274 asm("D_800D9474");
extern u8 D_Q_h7274 asm("D_800D9474+2");
extern s16 D_1F800010_h7274 asm("D_1F800010");
extern u8 D_8006EAC8_h7274[][32] asm("D_8006EAC8");
extern void LoadImage_h7274(Rc_h7274 *, u8 *) asm("LoadImage");
void func_800C7274(void) {
    Rc_h7274 r;

    D_800D9474_h7274.h0 -= D_1F800010_h7274;
    if (D_800D9474_h7274.h0 < 0) {
{
u8 *k = &D_Q_h7274;
do {
D_800D9474_h7274.h0 = 0x1E;
*k = 1 - *k;
r.x = 0x110;
r.y = 0xF3;
r.w = 0x10;
r.h = 1;
LoadImage_h7274(&r, D_8006EAC8_h7274[*k]);
} while (0);
}
    }
}

typedef struct { u16 x, y; } Pos_h7300;
typedef struct { u16 h0; s16 h2; u8 p4[0x29]; u8 b2D, b2E, b2F, b30, b31; s16 h32; u8 p34[0x10]; u32 w44, w48; u8 b4C, b4D, b4E, b4F; s16 h50; u8 p52[0x12]; Pos_h7300 pos; u8 p68[0x3D0]; } Ch_h7300;
typedef struct { u8 p0[0x16]; s16 h16; u8 p18[0xA0]; s16 hB8; u8 pBA[0x25A]; u16 h314[6]; u8 p320[0x118]; } Db_h7300;
typedef struct { u8 p0[0x14]; u32 w14; u8 p18[0x18]; } Dd_h7300;
typedef struct { u8 p0[0x100]; u8 b100, b101, b102, b103; u8 p104[4]; u8 b108; u8 p109[0x1A]; u8 b123; u8 p124[0x11]; u8 b135[3]; u8 p138[0xC]; u8 b144; } Bs_h7300;
extern void func_800C7274_h7300(void) asm("func_800C7274");
extern void func_800C71CC_h7300(void) asm("func_800C71CC");
extern void func_800D54A4_h7300(u8) asm("func_800D54A4");
extern void func_800BC368_h7300(u8) asm("func_800BC368");
extern void func_800BC614_h7300(s32) asm("func_800BC614");
extern void func_800CC358_h7300(void) asm("func_800CC358");
extern void func_800C3AFC_h7300(void) asm("func_800C3AFC");
extern void func_800BED70_h7300(void) asm("func_800BED70");
extern void func_800BF4A8_h7300(void) asm("func_800BF4A8");
extern void func_800C6DA4_h7300(void) asm("func_800C6DA4");
extern void func_800C3A48_h7300(void) asm("func_800C3A48");
extern u8 func_80032A08_h7300(s32) asm("func_80032A08");
extern u8 func_8002A040_h7300(s32) asm("func_8002A040");
extern u32 func_800BC5F4_h7300(u32, u8) asm("func_800BC5F4");
extern void func_800BC4F8_h7300(s16, s16, s32, s32) asm("func_800BC4F8");
extern void func_800BC4A0_h7300(s16, s16, s32) asm("func_800BC4A0");
extern void func_800BC130_h7300(u16, u16, u16, u16, s32) asm("func_800BC130");
extern void func_800BC3A0_h7300(s16, s16, u8, s32, s32) asm("func_800BC3A0");
extern void func_800BC3F8_h7300(s32, s32, s32, s32, s32) asm("func_800BC3F8");
extern u8 D_800DABDE_h7300 asm("D_800DABDE");
extern u8 D_800DABDF_h7300 asm("D_800DABDF");
extern u8 D_8007EAF8_h7300 asm("D_8007EAF8");
extern u8 D_800DB064_h7300 asm("D_800DB064");
extern u8 D_800D942C_h7300[] asm("D_800D942C");
extern u8 D_800DA608_h7300[] asm("D_800DA608");
extern u8 D_800D9434_h7300[] asm("D_800D9434");
extern u8 D_800D8CD8_h7300[] asm("D_800D8CD8");
extern Bs_h7300 D_800DAF20_h7300 asm("D_800DAF20");
extern s32 D_800DDF70_h7300[] asm("D_800DDF70");
extern s32 D_800DDF90_h7300[] asm("D_800DDF90");
extern s32 D_800D944C_h7300[] asm("D_800D944C");
extern Db_h7300 D_800DB078_h7300[] asm("D_800DB078");
extern Ch_h7300 D_800DB1E4_h7300[] asm("D_800DB1E4");
extern Dd_h7300 D_800DDD38_h7300[] asm("D_800DDD38");
extern u16 D_8007E9E8_h7300 asm("D_8007E9E8");
extern s16 D_800DDF60_h7300[] asm("D_800DDF60");
extern s16 D_800DDF68_h7300[] asm("D_800DDF68");
extern u16 D_800D8B10_h7300 asm("D_800D8B10");
extern u16 D_800D8B12_h7300 asm("D_800D8B12");
extern u16 D_800D8B0C_h7300 asm("D_800D8B0C");
extern u16 D_800D8B0E_h7300 asm("D_800D8B0E");
extern u16 D_800D8B18_h7300 asm("D_800D8B18");
extern u16 D_800D8B1A_h7300 asm("D_800D8B1A");
extern u16 D_800D8B20_h7300 asm("D_800D8B20");
extern u16 D_800D8B22_h7300 asm("D_800D8B22");
extern u16 D_800D8B14_h7300 asm("D_800D8B14");
extern u16 D_800D8B16_h7300 asm("D_800D8B16");
extern u16 D_800DA790_h7300[][80] asm("D_800DA790");
extern u32 D_800DAEF0_h7300 asm("D_800DAEF0");
extern s32 D_8006B3FC_h7300 asm("D_8006B3FC");
extern s32 D_1F800014_h7300 asm("D_1F800014");
/* Battle status panel: for each of the three characters the HP numbers and colours, element level, stamina bar, grid and status icons; then the enemy side. Returns early while the panel is off. */
s32 func_800C7300(void) {
    s32 unused[4]; /* FAKE: never used, keeps the stack slot */
    s32 i;
    u8 neg;
    s32 t;
    u8 on = 1;
    s32 k, j, xo, xp, base;
    u8 col;
    s16 v, w;
    Pos_h7300 *pos;
    Ch_h7300 *c;
    s32 d, n;

    func_800C7274_h7300();
    t = D_1F800014_h7300;
    func_800C71CC_h7300();
    if ((func_80032A08_h7300(0) || func_8002A040_h7300(0)) && D_800DABDE_h7300) return;
    if (D_800DAF20_h7300.b100 == 0) return;
    if (D_800DAF20_h7300.b144 != 0) {
        for (i = 0; i < 3; i++) {
            Ch_h7300 *q = D_800DB1E4_h7300;
            s32 *a;

            {
                Pos_h7300 *first = &q->pos; /* FAKE: own block, gcc then moves `q` out of the loop */

                pos = (Pos_h7300 *)(i * 0x438 + (s32)first); /* &c->pos */
            }
            a = &D_800DDF70_h7300[i];
            c = &D_800DB1E4_h7300[i];
            if (c->b2D == 0) continue;
            if (D_800DABDF_h7300) {
                func_800D54A4_h7300(0x40);
                D_800DDF60_h7300[i] = D_800DB078_h7300[i].hB8;
                D_800DDF68_h7300[i] = D_800DB078_h7300[i].h16;
                *a = 0x80808080;
                D_800DDD38_h7300[i].w14 &= 0x7FFFFFFF;
                if (D_800DDF68_h7300[i] / 4 >= D_800DDF60_h7300[i]) {
                    D_800DDF70_h7300[i] = 0x4080;
                    D_800DDD38_h7300[i].w14 |= 0x80000000;
                }
                if (D_800DDF68_h7300[i] / 8 >= D_800DDF60_h7300[i]) {
                    D_800DDF70_h7300[i] = 0x3080;
                    D_800DDD38_h7300[i].w14 |= 0x80000000;
                }
                c->b30 = 0;
                if (c->w48 & 0x3F) {
                    for (j = 0; j < 6; j++) {
                        if (func_800BC5F4_h7300(c->w48, j)) {
                            c->b4D = D_800D942C_h7300[j];
                            break;
                        }
                    }
                    c->b30 = 1;
                }
            }
            if ((D_8007E9E8_h7300 & 0x100) && D_8007EAF8_h7300) on = 0;
            if (on == 0) continue;
            func_800BC368_h7300(0x10);
            func_800BC614_h7300(D_800DDF60_h7300[i]);
            for (j = 0, k = 0; j < 3; j++) {
                if (D_800DA608_h7300[j + 6] != 0 || k != 0 || j == 2) {
                    k++;
                    func_800BC4F8_h7300(pos->x + D_800D8B10_h7300 + j * 8, pos->y + D_800D8B12_h7300, D_800DA608_h7300[j + 6] + 1, D_800DDF70_h7300[i]);
                }
            }
            func_800BC614_h7300(D_800DDF68_h7300[i]);
            xp = 0;
            for (j = 0, k = 0; j < 3; j++) {
                if (D_800DA608_h7300[j + 6] != 0xFF || k != 0) {
                    k++;
                    n = xp * 8 + 0x20; /* FAKE: own variable, so that gcc counts it up by 8 */
                    func_800BC4F8_h7300(pos->x + D_800D8B10_h7300 + n, pos->y + D_800D8B12_h7300, D_800DA608_h7300[j + 6] + 1, D_800DDF70_h7300[i]);
                    xp++;
                }
            }
            neg = 0;
            func_800BC4F8_h7300(pos->x + D_800D8B10_h7300 + 0x18, pos->y + D_800D8B12_h7300, 0xB, D_800DDF70_h7300[i]);
            col = 0xE;
            base = 0;
            v = c->h32;
            w = v;
            if (v < 0) {
                v = ~v + 1;
                w = v;
                neg = 1;
                col = 0x1A;
                base = 0xC;
            }
            func_800BC614_h7300(w);
            k = 0;
            if (D_800DA608_h7300[6] != 0xFF) {
                s32 d = base + 0xF;
                func_800BC4F8_h7300(pos->x + D_800D8B10_h7300 + 0x26, pos->y + D_800D8B12_h7300 + 0xB, D_800DA608_h7300[6] + d, 0x80808080);
                k = 1;
            }
            if (D_800DA608_h7300[7] == 0xFF) D_800DA608_h7300[7] = 0;
            d = base + 0xF;
            func_800BC4F8_h7300(pos->x + D_800D8B10_h7300 + (s16)(k * 5 + 0x26), pos->y + D_800D8B12_h7300 + 0xB, D_800DA608_h7300[7] + d, 0x80808080);
            func_800BC4F8_h7300(pos->x + D_800D8B10_h7300 + (s16)((k + 1) * 5 + 0x26), pos->y + D_800D8B12_h7300 + 0xB, base + 0x19, 0x80808080);
            func_800BC4F8_h7300(pos->x + D_800D8B10_h7300 + (s16)((k + 2) * 5 + 0x26), pos->y + D_800D8B12_h7300 + 0xB, D_800DA608_h7300[8] + d, 0x80808080);
            func_800BC4A0_h7300(pos->x + D_800D8B10_h7300 + 0x1E, pos->y + D_800D8B12_h7300 + 0xB, col);
            if (neg && w > 70) {
                v = 70;
                w = v;
            }
            w = w * 100 / 140;
            func_800BC130_h7300(pos->x + D_800D8B0C_h7300, pos->y + D_800D8B0E_h7300, 0x34, 4, 0);
            func_800BC130_h7300(pos->x + D_800D8B0C_h7300 + 1, pos->y + D_800D8B0E_h7300 + 1, w, 2, D_800D9434_h7300[(s16)(v / 10) + neg * 8]);
            func_800BC130_h7300(pos->x + D_800D8B0C_h7300 + 1, pos->y + D_800D8B0E_h7300 + 1, 0x32, 2, 0);
            if (c->h2 > c->h50) c->h2 = c->h50;
            xo = c->h2 + 1;
            v = c->h2;
            func_800BC614_h7300(xo);
            func_800BC4F8_h7300(pos->x + D_800D8B20_h7300, pos->y + D_800D8B22_h7300, D_800DA608_h7300[8] + 1, 0x408040);
            func_800BC4F8_h7300(pos->x + D_800D8B20_h7300 - 5, pos->y + D_800D8B22_h7300 + 6, 0xD, 0x408040);
            func_800BC368_h7300(4);
            xo = 0;
            for (j = 0; j < 6; j++) {
                func_800BC4A0_h7300(pos->x + D_800D8B18_h7300 + xo, pos->y + D_800D8B1A_h7300, D_800DB078_h7300[i].h314[j]);
                if (D_800DB078_h7300[i].h314[j] >= 100) xo += D_800D8CD8_h7300[D_800DB078_h7300[i].h314[j] - 0x5A];
                else xo += 4;
            }
            func_800BC368_h7300(8);
            for (j = 0; j < 8; j++) {
                if (v < 0) col = 2;
                else if (j == v) col = 1;
                else if (j < v) col = 3;
                else col = 2;
                for (k = 0; k < 10; k++) {
                    if (D_800DA790_h7300[i][j * 10 + k] != 0) {
                        func_800BC3A0_h7300(pos->x + D_800D8B14_h7300 + j * 4, pos->y + D_800D8B16_h7300 + k * 2, col, 1, 0x80808080);
                    }
                }
            }
            col = 1;
            if (D_800DAF20_h7300.b108 == 1 && D_800DAF20_h7300.b103 >= 2 && D_800DAF20_h7300.b103 < 4 && D_800DAF20_h7300.b123 == 0) {
                if (D_800DAF20_h7300.b100 && (D_800DAEF0_h7300 & 0x1F) >= 0x10) col = D_800DAF20_h7300.b135[i];
            } else if (D_800DAF20_h7300.b100 && i == D_800DAF20_h7300.b101 && D_800DAF20_h7300.b123 == 0 && (D_800DAEF0_h7300 & 0x1F) >= 0x10) {
                col = 2;
            }
            func_800BC368_h7300(0x74);
            func_800BC3F8_h7300(pos->x, pos->y + 1, col, 3, 0x80808080);
            if (c->b30) func_800BC4A0_h7300(pos->x, pos->y + 1, c->b4D);
            if (D_800DABDF_h7300) D_800DDF90_h7300[i] = c->w44 & 0xBBBFFB39;
            if (D_800DDF90_h7300[i]) {
                func_800BC368_h7300(0x78);
                for (j = 0, k = 0; j < 6; j++) {
                    if (D_800DDF90_h7300[i] & D_800D944C_h7300[j]) {
                        func_800BC4A0_h7300(pos->x + k * 8 + 6, pos->y - 6, j + 1);
                        k++;
                    }
                }
            }
        }
        D_800DABDF_h7300 = 0;
    }
    on = 1;
    if (D_8007E9E8_h7300 & 0x100) on = D_8007EAF8_h7300 == 0;
    if (on) {
        func_800CC358_h7300();
        func_800C3AFC_h7300();
    }
    if (D_800DB064_h7300) {
        on = 1;
        if (D_8007E9E8_h7300 & 0x100) on = D_8007EAF8_h7300 == 0;
        if (on) {
            func_800BED70_h7300();
            func_800BF4A8_h7300();
            func_800C6DA4_h7300();
            func_800C3A48_h7300();
        }
    }
    t = D_1F800014_h7300 - t;
    if (!(D_8007E9E8_h7300 & 0x100)) D_8006B3FC_h7300 = t;
}

void func_800CC358(void);
void func_800C3AFC(void);
void func_800C3A48(void);
void func_800C80B8(void) {
    func_800CC358();
    func_800C3AFC();
    func_800C3A48();
}

/* Empty except for an unused buffer; the dead test keeps the delay slot filled. */
void func_800C80E8(void) {
    u8 unused[0x50];
    s32 a = 1;
    long long c = a;

    if (c) {
    }
}

extern s32 D_800DAAE8;
void func_800C80F4(void) {
    s32 new_var;
    if (D_800DAE54 == 0) {
        D_800DAAE8 = (new_var = func_8003D8F4(0x4B00, 0, 3));
        D_800DAE54 = 1;
    }
}

extern u8 D_800DAE54;
extern s32 D_800DAAE8;
void func_800BF660(s32);
void VSync(s32);
void func_800C8144(void) {
    if (D_800DAE54) {
        func_800BF660(1);
        VSync(0);
        D_800DAE54 = 0;
        func_8003D504(D_800DAAE8);
    }
}

void func_800C8190(void) {
    D_800DAF20.bE8 = 0;
    D_800DAF20.bE7 = 0;
    D_800DAF20.b6B = 0;
    D_800DAF20.bE6 = 5;
}

extern s32 D_80071C78;
typedef struct { u8 pad0[0x101]; u8 b101; u8 pad1[4]; s16 h106; u8 pad2[0x3E]; s16 h146[3]; } SC81B0;
extern SC81B0 D_800DAF20_c8 asm("D_800DAF20");
void func_800C81B0(void) {
    if ((D_80071C78 & 3) && (D_80071C78 & 2)) {
        s32 i;
        for (i = 2; i >= 0; i--) {
            if (D_800DAF20_c8.h146[i] >= 80) {
                s32 k;
                if (D_800DB078[D_800DAF20_c8.b101].w1B0 & 0x2000) k = (i * 500) / 40;
                else k = i * 10;
                if (D_800DB078[D_800DAF20_c8.b101].h19E >= k + 10) {
                    D_800DAF20_c8.h106 = i;
                    return;
                }
            }
        }
    }
}

typedef struct { u8 pad[0xB8]; s16 xB8; u8 pad1[0x1B0 - 0xBA]; s32 x1B0; u8 pad2[0x438 - 0x1B4]; } E82AC_h82AC;
extern u16 D_800DDF40_h82AC asm("D_800DDF40");
extern u16 func_800BC594_h82AC() asm("func_800BC594");
extern E82AC_h82AC D_800DB078_h82AC[] asm("D_800DB078");
u8 func_800C82AC(u8 a0) {
    u8 r = 0;
    if (func_800BC594_h82AC(D_800DDF40_h82AC, a0) != 0) {
        if (!(D_800DB078_h82AC[a0].x1B0 & 0x80)) {
            r = D_800DB078_h82AC[a0].xB8 != 0;
        }
    }
    return r;
}

typedef struct { u8 p[0xEC]; u8 bEC; u8 p1[0x28]; u8 b115; u8 p2[0x1E]; u8 b134; u8 p3[6]; u8 b13B; } Gb_h8338;
typedef struct { u8 p[0x7E]; u16 h7E; } Mo_h8338;
typedef struct { u8 p[0x190]; Mo_h8338 *w190; u8 p1[0x1C]; s32 w1B0; u8 p2[0x284]; } Pp_h8338;
typedef struct { u8 p[0x1A]; u8 b1A; u8 p1[0x15]; } Bt_h8338;
typedef struct { u8 p[6]; u8 b6, b7; } E8_h8338;
typedef struct { u8 p[0x60]; u16 h60, h62; u8 p1[0x1E]; u8 b82, b83; u8 b84[9]; u8 b8D[7]; u8 b94; } Gd_h8338;
typedef struct { u8 p[0x2B]; u8 b2B; } Dm_h8338;
typedef struct { u8 p[0xD6]; u16 hD6; } Tl_h8338;
extern Gb_h8338 D_800DAF20_h8338 asm("D_800DAF20");
extern Pp_h8338 D_800DB078_h8338[] asm("D_800DB078");
extern u16 D_800DDF48_h8338 asm("D_800DDF48");
extern Bt_h8338 D_800DDD38_h8338[] asm("D_800DDD38");
extern u8 D_800DDF4C_h8338 asm("D_800DDF4C");
extern u8 D_800DDD32_h8338 asm("D_800DDD32");
extern E8_h8338 D_800DA648_h8338[] asm("D_800DA648");
extern u8 D_800D8C55_h8338 asm("D_800D8C55");
extern u8 D_800DAF8B_h8338 asm("D_800DAF8B");
extern u8 D_800DABDF_h8338 asm("D_800DABDF");
extern Gd_h8338 D_800DA9B8_h8338 asm("D_800DA9B8");
extern Dm_h8338 D_800DA980_h8338 asm("D_800DA980");
extern Tl_h8338 *D_800DDB30_h8338 asm("D_800DDB30");
extern u8 D_800D8A74_h8338[] asm("D_800D8A74");
extern void func_8004A18C_h8338(s32, s32, s32, s32) asm("func_8004A18C");
extern u8 D_800DB009_h8338 asm("D_800DB009");
void func_800C8338(void) {
    s32 i;

    D_800DAF20_h8338.b115 = 1;
    D_800DAF20_h8338.b13B = 1;
    if (D_800DAF20_h8338.bEC < 3) {
        if (!(D_800DB078_h8338[D_800DAF20_h8338.bEC].w1B0 & 0x100000)) {
            D_800DAF20_h8338.b134++;
        }
        D_800DDF48_h8338--;
    }
    for (i = 8; i >= 0; i--) {
        D_800DDD38_h8338[i].b1A = 0;
    }
    if (D_800DDD32_h8338 != D_800DDF4C_h8338) {
        D_800DA648_h8338[D_800DDF4C_h8338 & 0xF].b6 = 1;
    }
    if (D_800D8C55_h8338 != 0) {
        D_800DAF8B_h8338 = 1;
        D_800D8C55_h8338 = 0;
    }
    D_800DABDF_h8338 = 1;
    switch (D_800DA9B8_h8338.b82) {
    case 2:
        D_800DA9B8_h8338.b82 = 1;
        break;
    case 3:
        D_800DA9B8_h8338.h60 = 0;
        D_800DA9B8_h8338.b82 = 0;
        break;
    case 4:
        D_800DA9B8_h8338.h62 = 0;
        D_800DA9B8_h8338.b82 = 0;
        break;
    }
    if (D_800DA980_h8338.b2B != 0) {
        D_800DB078_h8338[D_800DA980_h8338.b2B - 1].w190->h7E &= 0xFFFE;
        D_800DA980_h8338.b2B = 0;
    }
    if (D_800DA9B8_h8338.b83 != 0 && D_800DA9B8_h8338.b94 != 0) {
        func_8004A18C_h8338(D_800D8A74_h8338[D_800DDB30_h8338->hD6], 0x400000, 0x80, 0x7F);
        D_800DA9B8_h8338.b94 = 0;
        for (i = 0; i < 7; i++) {
            D_800DA9B8_h8338.b8D[i] = D_800DA9B8_h8338.b84[i];
        }
    }
    D_800DB009_h8338 = 0;
}

void func_800BCD44(void);
void func_800329B8(s32);
extern u8 D_800DDB60;
void func_800C8580(void) {
    S800DAF20 *d = &D_800DAF20;
    d->b112 = 5;
    d->bEC = d->b101;
    func_800BCD44();
    if (d->b109 == 0) {
        D_800DDB60 = d->b101;
        func_800329B8(0x306D6C65);
    }
}

void func_80032D78(s32);
void func_80029F58(s32);
void func_800C85DC(void) {
    func_80032D78(0);
    func_80029F58(0);
}

void func_800AA94C(void);
void func_800B6188(void);
void func_800C8338(void);
void func_800C8604(void) {
    func_800AA94C();
    func_800B6188();
    func_800C8338();
    *(u16 *)(D_800DDB30 + 0xE0) = 0;
}

void func_800458F4(void);
extern u8 D_800DB039;
extern u8 D_8006EB5C;
void func_800329B8(s32);
void func_800C8644(s32 a0, s32 a1) {
    func_800C85DC();
    D_800DB032 = 5;
    if ((u8)a0) func_800329B8((func_80019690(D_8006EB5C * 2, D_8006EB5C * 2 | 1) << 24) + 0x30727061);
    func_800B5A64();
    D_800DDAA8 = 0;
    if (func_80044DD4()) D_800DDAA8 = 1;
    func_800458F4();
    while (func_80044DD4()) func_800BF660(1);
    while (D_800A32E0) func_800BF660(1);
    while (func_800B5474()) func_800BF660(1);
    func_800B6088();
    D_800DB039 = 0;
}

void func_800B5864(void);
void func_800B59D0(void);
void func_800BA54C(u8, u8);
extern u8 D_8006EB5C;
void func_800C8748(void) {
    S800DAF20 *d = &D_800DAF20;
    d->b112 = 5;
    func_800329B8((func_80019690(D_8006EB5C * 2, (D_8006EB5C * 2) | 1) << 24) + 0x30727061);
    func_800B5864();
    func_800B59D0();
    d->b119 = 1;
    func_800BA54C(d->bFA, d->b101);
}

void func_800C87C0(void) {
    D_800DAF20.bEE = 0xFF;
    D_800DAF20.bED = 0xFF;
    D_800DAF20.bEC = 0xFF;
    D_800DAF20.bF7 = 0xFF;
    D_800DAF20.bF6 = 0xFF;
    D_800DAF20.bF5 = 0xFF;
    D_800DAF20.bF4 = 0xFF;
    D_800DAF20.bF3 = 0xFF;
    D_800DAF20.bF2 = 0xFF;
    D_800DAF20.bF1 = 0xFF;
    D_800DAF20.bF0 = 0xFF;
    D_800DAF20.bEF = 0xFF;
}

typedef struct { u8 p[0x1A]; u8 b1A, b1B; u8 p1[0x88]; u8 bA4, bA5; u8 p2[0x384]; s16 h42A; u8 p3[0xC]; } Pp_h8800;
typedef struct { u8 p[0xFA]; u8 bFA; u8 p1[6]; u8 b101; u8 p2[0x13]; u8 b115; s16 h116; u8 p3[3]; u8 b11B; u8 p4[0x1F]; u8 b13B; u8 p5[0xA]; s16 h146, h148, h14A, h14C; u8 p6[4]; u8 b152[3]; u8 b155; } Gb_h8800;
extern void func_800C87C0_h8800(void) asm("func_800C87C0");
extern Gb_h8800 D_800DAF20_h8800 asm("D_800DAF20");
extern s32 D_800DDFA0_h8800 asm("D_800DDFA0");
extern Pp_h8800 D_800DB078_h8800[] asm("D_800DB078");
extern u8 D_800DDC94_h8800 asm("D_800DDC94");
extern void func_800C81B0_h8800(void) asm("func_800C81B0");
void func_800C8800(u8 a) {
    u8 f = 0;

    func_800C87C0_h8800();
    D_800DAF20_h8800.b115 = 1;
    D_800DAF20_h8800.b13B = 0;
    D_800DDFA0_h8800 = 0;
    if (a != 0) {
        D_800DAF20_h8800.h116 = -1;
        if (D_800DAF20_h8800.b11B == 0) {
            if (D_800DAF20_h8800.b101 != D_800DAF20_h8800.b155) {
                f = 1;
            } else if (D_800DAF20_h8800.b152[D_800DAF20_h8800.b101] != D_800DAF20_h8800.bFA) {
                f = 1;
            }
        }
        if (f) {
            D_800DAF20_h8800.h146 = D_800DB078_h8800[D_800DAF20_h8800.b101].b1A - D_800DB078_h8800[D_800DAF20_h8800.bFA].b1B * D_800DB078_h8800[D_800DAF20_h8800.bFA].h42A / 100;
            D_800DAF20_h8800.h148 = D_800DB078_h8800[D_800DAF20_h8800.b101].bA4 - D_800DB078_h8800[D_800DAF20_h8800.bFA].b1B * D_800DB078_h8800[D_800DAF20_h8800.bFA].h42A / 100;
            D_800DAF20_h8800.h14A = D_800DB078_h8800[D_800DAF20_h8800.b101].bA5 - D_800DB078_h8800[D_800DAF20_h8800.bFA].b1B * D_800DB078_h8800[D_800DAF20_h8800.bFA].h42A / 100;
            D_800DAF20_h8800.h14C = 0;
            D_800DAF20_h8800.b152[D_800DAF20_h8800.b101] = D_800DAF20_h8800.bFA;
            D_800DDFA0_h8800 = 1;
            D_800DAF20_h8800.b155 = D_800DAF20_h8800.b101;
        } else {
            D_800DDC94_h8800 = 1;
        }
        func_800C81B0_h8800();
    }
}

extern u8 D_800DDAA9;
extern u8 D_800DDB60_a[] asm("D_800DDB60");
u16 func_800BC594(u16, u8);
extern u16 D_800DDF40;

typedef struct { u8 pad[0xEC]; u8 bEC; u8 pad2[2]; u8 bEF; } SEC8A5C;

void func_800C8A5C(u16 a0, u16 a1) {
    s32 i;
    s32 n;
    s32 m;
    u8 *p;
    u8 ff = 0xFF;

    i = 6;
    p = D_800DDB60_a + i;
    for (; i >= 0; i--) {
        *p-- = ff;
    }
    D_800DDAA9 = 0;
    i = 0;
    n = i;
    m = i;
    for (; i < 9; i++) {
        if (func_800BC594(a0, i)) {
            ((SEC8A5C *)((u8 *)&D_800DAF20 + n))->bEC = i;
            D_800DDB60_a[D_800DDAA9] = i;
            n++;
            D_800DDAA9++;
        }
        if (func_800BC594(a1, i) && func_800BC594(D_800DDF40, i)) {
            ((SEC8A5C *)((u8 *)&D_800DAF20 + m))->bEF = i;
            m++;
        }
    }
    if (D_800DAF20.bEF == 0xFF) {
        D_800DAF20.bEF = D_800DDB60_a[0];
    }
}

extern u16 D_800DA790_t[][80] asm("D_800DA790");
typedef struct { u8 pad0[0xE4]; s16 hE4; u8 pad1[0x1B]; u8 b101; u8 pad2[4]; s16 h106; } SC8BB8;
extern SC8BB8 D_800DAF20_q asm("D_800DAF20");

u8 func_800C8BB8(u8 a0) {
    u8 r = 1;
    s32 i;
    s32 n;
    s32 k;

    if (a0) {
        i = D_800DAF20_q.h106 + 1;
        for (n = 0; n < 10; n++) {
            if (i >= 10) i = 0;
            if (D_800DA790_t[D_800DAF20_q.b101][k = D_800DAF20_q.hE4 * 10 + i] != 0 && !(D_800DB078[D_800DAF20_q.b101].h1D4[k] & 0x40)) {
                D_800DAF20_q.h106 = i;
                r = 0;
                break;
            }
            i++;
            if (i >= 11) i = 0;
        }
    } else {
        for (i = D_800DAF20_q.h106; i < 10; i++) {
            if (D_800DA790_t[D_800DAF20_q.b101][k = D_800DAF20_q.hE4 * 10 + i] != 0 && !(D_800DB078[D_800DAF20_q.b101].h1D4[k] & 0x40)) {
                D_800DAF20_q.h106 = i;
                r = 0;
                break;
            }
        }
    }
    return r;
}

extern u16 D_800DA790_u[][80] asm("D_800DA790");
typedef struct { u8 pad0[0xE4]; s16 hE4; u8 pad1[0x1B]; u8 b101; u8 pad2[4]; s16 h106; } SC8D64;
extern SC8D64 D_800DAF20_r asm("D_800DAF20");

u8 func_800C8D64(u8 a0) {
    u8 r = 1;
    s32 i;
    s32 n;
    s32 k;

    if (a0) {
        i = D_800DAF20_r.h106 - 1;
        for (n = 0; n < 10; n++) {
            if (i < 0) i = 9;
            if (D_800DA790_u[D_800DAF20_r.b101][k = D_800DAF20_r.hE4 * 10 + i] != 0 && !(D_800DB078[D_800DAF20_r.b101].h1D4[k] & 0x40)) {
                D_800DAF20_r.h106 = i;
                r = 0;
                break;
            }
            i--;
            if (i < 0) i = 9;
        }
    } else {
        for (i = D_800DAF20_r.h106 - 1; i >= 0; i--) {
            if (D_800DA790_u[D_800DAF20_r.b101][k = D_800DAF20_r.hE4 * 10 + i] != 0 && !(D_800DB078[D_800DAF20_r.b101].h1D4[k] & 0x40)) {
                D_800DAF20_r.h106 = i;
                r = 0;
                break;
            }
        }
    }
    return r;
}

u8 func_800C8BB8(u8);
u8 func_800C8D64(u8);
void func_800C8F04(u8 a0, u8 a1, u8 a2) {
    if (a1) {
        if (a0) {
            if (func_800C8BB8(a2)) {
                func_800C8D64(a2);
            }
        } else {
            if (func_800C8D64(a2)) {
                func_800C8BB8(a2);
            }
        }
    } else {
        if (a0) {
            func_800C8BB8(a2);
        } else {
            func_800C8D64(a2);
        }
    }
}

typedef struct { u8 p[0x16]; s16 h16; u8 p1[0x16]; u8 b2E; u8 p2[0x79]; s32 wA8; u8 p3[0xC]; s16 hB8; u8 p4[0xB2]; s16 h16C; s16 h16E; u8 p5[0x29]; u8 b199; u8 p6[0x3A]; u16 h1D4[0x50]; u8 p7[0x1C4]; } Bt_h8F98;
typedef struct { u8 p[0x101]; u8 b101; } Ga_h8F98;
extern Ga_h8F98 D_800DAF20_h8F98 asm("D_800DAF20");
extern Bt_h8F98 D_800DB078_h8F98[] asm("D_800DB078");
extern u16 D_800DA790_h8F98[][0x50] asm("D_800DA790");
s32 func_800C8F98(s32 a0, s32 b0) {
    s16 a = a0;
    u8 b = b0;
    s16 o = a0;
    u8 r = 1;
    s32 i;

    if (b != 0) {
        while (a >= 0 && r != 0) {
            for (i = 0; i < 10; i++) {
                if (D_800DA790_h8F98[D_800DAF20_h8F98.b101][a * 10 + i] != 0 && !(D_800DB078_h8F98[D_800DAF20_h8F98.b101].h1D4[a * 10 + i] & 0x40)) {
                    r = 0;
                    break;
                }
            }
            if (r != 0) {
                a--;
            }
        }
    } else {
        while (a <= D_800DB078_h8F98[D_800DAF20_h8F98.b101].h16E && r != 0) {
            for (i = 0; i < 10; i++) {
                if (D_800DA790_h8F98[D_800DAF20_h8F98.b101][a * 10 + i] != 0 && !(D_800DB078_h8F98[D_800DAF20_h8F98.b101].h1D4[a * 10 + i] & 0x40)) {
                    r = 0;
                    break;
                }
            }
            if (r != 0) {
                if (a + 1 > D_800DB078_h8F98[D_800DAF20_h8F98.b101].h16E) {
                    a = o - 1;
                    break;
                }
                a++;
            }
        }
    }
    return a;
}

typedef struct { u8 p[2]; s16 h2; u8 p1[0x2E]; s16 h32; u8 p2[0x10]; u32 w44; } Ss_h91FC;
typedef struct { u8 p[0xCC]; u16 hCC[80]; Ss_h91FC s; u8 p1[0x20]; u16 h1D4[80]; u8 p2[0x1C4]; } Pp_h91FC;
extern Pp_h91FC D_800DB078_h91FC[] asm("D_800DB078");
extern u8 D_800DDFA4_h91FC[] asm("D_800DDFA4");
s32 func_800C91FC(u8 a, u16 b, u8 c) {
    s16 r = 0;
    Pp_h91FC *p = &D_800DB078_h91FC[a];
    Ss_h91FC *s = &D_800DB078_h91FC[a].s;
    s32 i;

    for (i = 0; i < 80; i++) {
        if (p->hCC[i] == b) {
            if (!(D_800DB078_h91FC[a].h1D4[i] & 0xC1)) {
                D_800DDFA4_h91FC[c] = i;
                r = 1;
            }
            break;
        }
    }
    if (s->h2 < i / 10) {
        r = 0;
    }
    if (s->h32 < 10) {
        r = 0;
    }
    if (s->w44 & 0x203000C0) {
        r = 0;
    }
    return r;
}

typedef struct { u8 p[0xCC]; u16 hCC[80]; u8 q[0x44]; u32 w1B0; u8 q2[0x20]; u16 h1D4[80]; u16 h274[80]; u8 q3[0x124]; } Un_h92F0;
typedef struct { s32 w0; u8 b4, b5; u8 q[0x1A]; u16 h20, h22, h24, h26, h28; u8 q2[2]; } It_h92F0;
typedef struct { u8 p[0x101]; u8 b101; } Zq_h92F0;
typedef struct { u8 p[0x30AE]; s16 h30AE; u8 q[0x2C4]; u8 b3374[0x100]; } Sv_h92F0;
extern void *memmove_h92F0(void *, void *, u32) asm("memmove");
extern u8 func_800C91FC_h92F0(u8, u16, u8) asm("func_800C91FC");
extern Un_h92F0 D_800DB078_h92F0[] asm("D_800DB078");
extern u16 D_800DA790_h92F0[][80] asm("D_800DA790");
extern Zq_h92F0 D_800DAF20_h92F0 asm("D_800DAF20");
extern Sv_h92F0 D_8006EBC8_h92F0 asm("D_8006EBC8");
extern It_h92F0 *D_800DDEF0_h92F0 asm("D_800DDEF0");
extern u8 D_800DDBCE_h92F0 asm("D_800DDBCE");
extern u8 D_800DDFA4_h92F0[] asm("D_800DDFA4");
extern u8 D_800D8AB0_h92F0[] asm("D_800D8AB0");
static inline u8 get_count(u16 n) {
    u16 r;
    if (!(n & 1)) {
        r = D_8006EBC8_h92F0.b3374[n >> 1] & 7;
    } else {
        r = (D_8006EBC8_h92F0.b3374[n >> 1] & 0x70) >> 4;
    }
    return r;
}

/* Rebuild the open character's element grid: which slots are usable, and the combined techs. */
void func_800C92F0(void) {
    u8 o[2];
    s32 i;
    u8 s;
    u32 w;
    It_h92F0 *it;
    Un_h92F0 *u;

    for (i = 0; i < 3; i++) {
        memmove_h92F0(D_800DA790_h92F0[i], D_800DB078_h92F0[i].hCC, 0xA0);
    }
    switch (D_800DAF20_h92F0.b101) {
    case 0:
        o[0] = 1;
        o[1] = 2;
        break;
    case 1:
        o[0] = 0;
        o[1] = 2;
        break;
    case 2:
        o[0] = 0;
        o[1] = 1;
        break;
    }
    u = &D_800DB078_h92F0[D_800DAF20_h92F0.b101];
    for (i = 0; i < 80; i++) {
        if (u->hCC[i]) {
            it = &D_800DDEF0_h92F0[u->hCC[i]];
            D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] &= 0xFF7F;
            if (D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] & 0x10) {
                if (get_count(D_800DB078_h92F0[D_800DAF20_h92F0.b101].h274[i]) == 0) {
                    D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] |= 1;
                } else {
                    D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] &= 0xFFFE;
                }
            }
            if (it->w0 & 0x40) {
                D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] |= 0x80;
                if (D_800DDBCE_h92F0 == it->b5 >> 2 && D_8006EBC8_h92F0.h30AE) {
                    D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] &= 0xFF7F;
                }
            }
            D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] &= 0xFFF1;
            D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] |= 2 << D_800DAF20_h92F0.b101;
            if (it->h22) {
                s = func_800C91FC_h92F0(o[0], it->h22, 0);
                s <<= 1;
                s |= func_800C91FC_h92F0(o[0], it->h24, 0);
                s <<= 1;
                s |= func_800C91FC_h92F0(o[1], it->h22, 1);
                s <<= 1;
                s |= func_800C91FC_h92F0(o[1], it->h24, 1);
                if ((s & 0xC) && (s & 3)) {
                    D_800DA790_h92F0[o[0]][D_800DDFA4_h92F0[0]] = it->h28;
                    D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] |= 2 << o[0];
                    D_800DA790_h92F0[o[1]][D_800DDFA4_h92F0[1]] = it->h28;
                    D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] |= 2 << o[1];
                    D_800DA790_h92F0[D_800DAF20_h92F0.b101][i] = it->h28;
                    it = &D_800DDEF0_h92F0[D_800DA790_h92F0[D_800DAF20_h92F0.b101][i]];
                }
            } else if (it->h20) {
                s = func_800C91FC_h92F0(o[0], it->h20, 0);
                s <<= 1;
                s |= func_800C91FC_h92F0(o[1], it->h20, 1);
                if (s) {
                    if (s & 2) {
                        D_800DA790_h92F0[o[0]][D_800DDFA4_h92F0[0]] = it->h26;
                        D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] |= 2 << o[0];
                    } else {
                        D_800DA790_h92F0[o[1]][D_800DDFA4_h92F0[1]] = it->h26;
                        D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] |= 2 << o[1];
                    }
                    D_800DA790_h92F0[D_800DAF20_h92F0.b101][i] = it->h26;
                    it = &D_800DDEF0_h92F0[D_800DA790_h92F0[D_800DAF20_h92F0.b101][i]];
                }
            }
            w = D_800DB078_h92F0[D_800DAF20_h92F0.b101].w1B0 >> 8;
            if (w & 0x888888) {
                w >>= (D_800D8AB0_h92F0[it->b5 >> 2] - 1) * 4;
                if (w & 8) {
                    D_800DB078_h92F0[D_800DAF20_h92F0.b101].h1D4[i] |= 0x80;
                }
            }
        }
    }
}

void func_800C92F0(void);
s32 func_800C8F98(s32, s32);
void func_800C8F04_l(s32, s32, s32) asm("func_800C8F04");
void func_800C8580(void);
void func_800C99D8(void) {
    u8 *d;
    func_800C92F0();
    d = (u8 *)&D_800DAF20;
    d[0x5A] = 1;
    d[0xEB] = 1;
    *(s16 *)(d + 0xE4) = func_800C8F98(D_800DB078[d[0x101]].h16E, 1);
    d[0x66] = 0xFF;
    *(s16 *)(d + 0x68) = 0xFF;
    *(s16 *)(d + 0x5C) = 0x153;
    d[0x67] = 0;
    d[0x80] = 0;
    d[0x58] = 0;
    *(s16 *)(d + 0x106) = 5;
    func_800C8F04_l(1, 1, 0);
    d[0x137] = 1;
    d[0x136] = 1;
    d[0x135] = 1;
    func_800C8580();
}

s32 func_800CBE90(s32, u8);
typedef struct { u8 pad0[0x5B]; u8 b5B; u8 pad1[0xA5]; u8 b101, b102, b103; u8 pad2[4]; u8 b108, b109; u8 pad3[9]; u8 b113; u8 pad4[7]; u8 b11B; u8 pad5[0x13]; u8 b12F; u8 pad6[4]; u8 b134; } S9A94;
extern S9A94 D_800DAF20_c asm("D_800DAF20");
typedef struct { u8 pad[0x11]; u8 b11; u8 b12; u8 b13; } S9A94b;
extern S9A94b D_800DA728_c[] asm("D_800DA728");
u8 func_800C9A94_d(u8 a0, u8 a1) asm("func_800C9A94");
u8 func_800C9A94_d(u8 a0, u8 a1) {
    s32 k = func_800CBE90(a0, a1);
    func_8009B0D8(D_800DB078[k].p190, 1, 0);
    D_800DAF20_c.b103 = 0;
    D_800DAF20_c.b108 = 0;
    D_800DA728_c[D_800DAF20_c.b101].b13 = 0;
    D_800DA728_c[D_800DAF20_c.b101].b11 = 0;
    D_800DABD8[D_800DAF20_c.b101] = 0;
    D_800DAF20_c.b5B = 0;
    D_800DAF20_c.b102 = 0;
    D_800DAF20_c.b109 = 0;
    D_800DAF20_c.b113 = 0;
    D_800DAF20_c.b134 = 0;
    D_800DAF20_c.b12F = 0;
    func_800C85DC();
    D_800DAF20_c.b11B = 0;
    return k;
}

void func_80032D78(s32);
void func_800BA780(void);
extern u8 D_800D947A;
extern u8 D_800DB022;
extern u8 D_8006EB5C;
typedef struct { u8 pad0[0x103]; u8 b103; u8 pad1[4]; u8 b108; } SC9B7C;
extern SC9B7C D_800DAF20_u asm("D_800DAF20");

u8 func_800C9B7C(u8 a0) {
    u8 r = 0;
    u8 t = 0;
    u8 k;

    if (D_800D947A != 0) {
        return 0;
    }
    if (D_800DA618 == 8) {
        switch (D_800DAF20_u.b103) {
        case 2:
            if (D_800DAF20_u.b108 == 0) t = 1;
            break;
        case 3:
            if (D_800DAF20_u.b108 == 1) t = 1;
            break;
        }
        if (t) {
            func_80032D78(0);
            D_8006EB5C = D_8006EB5C == 0;
            func_800BA780();
        }
    }
    if (D_800DB022 != 0) {
        switch (D_800DA618) {
        case 1:
        case 7:
        case 10:
            k = func_800C9A94(a0, 0);
            if (k != a0) {
                r = k + 1;
                func_800BC6C4(0x16);
            }
            break;
        case 3:
        case 9:
            k = func_800C9A94(a0, 1);
            if (k != a0) {
                r = k + 1;
                func_800BC6C4(0x16);
            }
            break;
        }
    }
    return r;
}

u8 func_800CC060(u8, u16, u16, u16, u16, u8);
void func_800C303C(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u16 D_800D8B1C;
extern u16 D_800D8B1E;
extern u8 D_800DABDF;
extern s32 D_80071C78;
typedef struct { u8 pad0[0x101]; u8 b101; u8 b102; u8 b103; s16 h104; s16 h106; u8 b108; } SC9CE0;
extern SC9CE0 D_800DAF20_y asm("D_800DAF20");

void func_800C9CE0(void) {
    u32 k;

    if (func_800CC060(D_800DAF20_y.b101, (u16)(D_800D8B1C + 4), (u16)(D_800D8B1E - 4), 0x34, 0x24, 1)) {
        func_800C303C(D_800DAF20_y.b101, (u16)(D_800D8B1C + 4), (u16)(D_800D8B1E - 0x28), 0x34, 0x24, (u16)(D_800D8B1C + 3), (u16)(D_800D8B1E - 5), 0, 0x10);
        D_800DAF20_y.h104 = 0;
        D_800DAF20_y.h106 = 0;
        D_800DAF20_y.b103 += 1;
    }
    D_800DABDF = 1;
    if (D_80071C78 & 1) {
        k = D_800DB078[D_800DAF20_y.b101].pad3[1];
        D_800DAF20_y.h106 = k;
        D_800DAF20_y.b108 = k;
        if (k >= 4) {
            D_800DB078[D_800DAF20_y.b101].pad3[1] = 0;
            D_800DAF20_y.h106 = 0;
            D_800DAF20_y.b108 = 0;
        }
    }
}

extern u8 D_8006EB5C;
extern u8 D_800DDFA7;
void func_800BB320(s32, s32, u8, s32);
void func_800C9E40(void) {
    D_800DDFA7 = D_8006EB5C;
    D_8006EB5C = 0;
    func_800BB320(0x80, 1, D_800DB078[D_800DB021].b434, 1);
    D_8006EB5C = D_800DDFA7;
}

typedef struct { u8 p[0x101]; u8 b101, b102, b103; u8 p1[2]; s16 h106; u8 b108, b109, b10A; u8 p2[7]; u8 b112; u8 p3[8]; u8 b11B, b11C, b11D; u8 p4[0x11]; u8 b12F, b130, b131[3], b134; u8 p5[3]; u16 h138; u8 p6[8]; u8 b142; } Da_h9EBC;
typedef struct { u8 p[0x16E]; s16 h16E; u8 p1[0x20]; s32 w190; u8 p2[0xA]; s16 h19E; u8 p3[0x10]; s32 w1B0; u8 p4[0x252]; u8 b406; u8 p5[0x2D]; u8 b434, b435, b436, b437; } Db_h9EBC;
typedef struct { u8 p[0x14]; s32 w14; u8 p1[0x18]; } Dc_h9EBC;
extern void func_800C9EBC_h9EBC(void) asm("func_800C9EBC");
extern u16 D_800DDF48_h9EBC asm("D_800DDF48");
extern u8 D_800DDFD1_h9EBC asm("D_800DDFD1");
extern Da_h9EBC D_800DAF20_h9EBC asm("D_800DAF20");
extern Db_h9EBC D_800DB078_h9EBC[] asm("D_800DB078");
extern Dc_h9EBC D_800DDD38_h9EBC[] asm("D_800DDD38");
extern u8 D_800DA618_h9EBC asm("D_800DA618");
extern u8 D_800DABD8_h9EBC[] asm("D_800DABD8");
extern s32 D_80071C78_h9EBC asm("D_80071C78");
extern u8 func_800C9A94_h9EBC(u8, s32) asm("func_800C9A94");
extern void func_8009B0D8_h9EBC(s32, s32, s32) asm("func_8009B0D8");
extern void func_800C9E40_h9EBC(void) asm("func_800C9E40");
extern void func_800C80F4_h9EBC(void) asm("func_800C80F4");
extern s16 func_800C8F98_h9EBC(s16, s32) asm("func_800C8F98");
extern void func_800BB320_h9EBC(s32, s32, s32, s32) asm("func_800BB320");
extern void func_800BC6C4_h9EBC(s32) asm("func_800BC6C4");
extern void func_800C8144_h9EBC(void) asm("func_800C8144");
extern void func_800C85DC_h9EBC(void) asm("func_800C85DC");
extern void func_800C99D8_h9EBC(void) asm("func_800C99D8");
void func_800C9EBC_h9EBC(void) {
    s32 m;

    D_800DDF48_h9EBC = 0;
    if (D_800DDFD1_h9EBC != 0) {
        D_800DDFD1_h9EBC = 0;
        D_800DAF20_h9EBC.b10A = func_800C9A94_h9EBC(D_800DAF20_h9EBC.b101, 0) + 1;
        return;
    }
    if (D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].w1B0 & 0x20304080) {
        D_800DAF20_h9EBC.b10A = func_800C9A94_h9EBC(D_800DAF20_h9EBC.b101, 0) + 1;
        return;
    }
    if (D_800DAF20_h9EBC.b11B - 1 == D_800DAF20_h9EBC.b101) {
        if (D_800DAF20_h9EBC.b11D != 0) {
            D_800DA618_h9EBC = 5;
        } else {
            D_800DAF20_h9EBC.b134 = 0;
            D_800DAF20_h9EBC.b12F = 0;
        }
    }
    if (D_800DAF20_h9EBC.b131[D_800DAF20_h9EBC.b101] != 0) {
        D_800DDD38_h9EBC[D_800DAF20_h9EBC.b101].w14 &= ~0x200;
        func_8009B0D8_h9EBC(D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].w190, 1, 0);
    }
    D_800DAF20_h9EBC.b131[D_800DAF20_h9EBC.b101] = 0;
    D_800DAF20_h9EBC.b102 = 1;
    D_800DAF20_h9EBC.h138 = D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].h19E + D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].b406 * 10;
    D_800DAF20_h9EBC.b112 = 0;
    if (D_800DABD8_h9EBC[D_800DAF20_h9EBC.b101] == 0) {
        D_800DABD8_h9EBC[D_800DAF20_h9EBC.b101] = 2;
    }
    m = D_800DA618_h9EBC;
    if (m == 4) {
    } else if (m < 5) {
    } else if (m == 5) {
        func_800C9E40_h9EBC();
        if (D_800DAF20_h9EBC.h106 == 1) {
            func_800C80F4_h9EBC();
            if (D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].h16E < 0 || func_800C8F98_h9EBC(D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].h16E, 1) == -1) {
                func_800BC6C4_h9EBC(0x18);
                func_800C8144_h9EBC();
                return;
            }
        }
        if (D_800DAF20_h9EBC.h106 == 0 || D_800DAF20_h9EBC.h106 == 1) {
            func_800BB320_h9EBC(0x80, 1, D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].b434, 1);
            if (D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].h19E < 10) {
                func_800BC6C4_h9EBC(0x18);
                func_800C8144_h9EBC();
                return;
            }
        }
        func_800C85DC_h9EBC();
        D_800DAF20_h9EBC.b102 = 0;
        D_800DAF20_h9EBC.b108 = D_800DAF20_h9EBC.h106;
        if (D_80071C78_h9EBC & 1) {
            D_800DB078_h9EBC[D_800DAF20_h9EBC.b101].b437 = D_800DAF20_h9EBC.h106;
        }
        D_800DAF20_h9EBC.h106 = 0;
        if (D_800DAF20_h9EBC.b108 == 1) {
            func_800C99D8_h9EBC();
        }
        if (D_800DAF20_h9EBC.b142 == 0) {
            D_800DAF20_h9EBC.b103++;
            if (D_800DAF20_h9EBC.b11B - 1 != D_800DAF20_h9EBC.b101) {
                func_800BC6C4_h9EBC(8);
            }
        }
    }
}

typedef struct { u8 p[0x16E]; u16 h16E; u8 p1[0x2E]; s16 h19E; u8 p2[0x1C]; u16 h1BC; u8 p3[0x276]; u8 b434; u8 p4[3]; } Un_hA270;
typedef struct { u8 p[0xFA]; u8 bFA; u8 p1[6]; u8 b101; u8 p2; u8 b103; u8 p3[2]; s16 h106; u8 b108; u8 p4; u8 b10A; u8 p5[7]; u8 b112; u8 p6[8]; u8 b11B, b11C, b11D; } Df_hA270;
typedef struct { u8 p[0x11]; u8 b11; u8 p1[2]; } A2_hA270;
typedef struct { s16 h0, h2; } A6_hA270;
typedef struct { u8 p[0xC]; s16 hC; u8 p1[0x22]; } D3_hA270;
extern void func_800CA270_hA270(void) asm("func_800CA270");
extern u8 D_8006B456_hA270 asm("D_8006B456");
extern Df_hA270 D_800DAF20_hA270 asm("D_800DAF20");
extern Un_hA270 D_800DB078_hA270[] asm("D_800DB078");
extern u8 D_800DA618_hA270 asm("D_800DA618");
extern A2_hA270 D_800DA728_hA270[] asm("D_800DA728");
extern u8 D_800DABD8_hA270[] asm("D_800DABD8");
extern u8 D_800D8F8C_hA270 asm("D_800D8F8C");
extern u8 func_800C9A94_hA270(u8, u8) asm("func_800C9A94");
extern void func_800BC6C4_hA270(s32) asm("func_800BC6C4");
extern void func_800BCC84_hA270(void) asm("func_800BCC84");
extern s16 D_800DDEF8_hA270 asm("D_800DDEF8");
extern void func_800C8800_hA270(u8) asm("func_800C8800");
extern u16 func_800BC54C_hA270(u8) asm("func_800BC54C");
extern void func_800C8A5C_hA270(u16, u16) asm("func_800C8A5C");
extern A6_hA270 D_800DA61C_hA270 asm("D_800DA61C");
extern D3_hA270 D_800DDD38_hA270[] asm("D_800DDD38");
extern u8 D_800DDFA0_hA270 asm("D_800DDFA0");
extern void func_800D06A8_hA270(u8) asm("func_800D06A8");
extern void func_800C8748_hA270(void) asm("func_800C8748");
extern void func_800BB01C_hA270(u8, s32, u8, s32) asm("func_800BB01C");
void func_800CA270_hA270(void) {
    u8 n = 0;

    if (D_8006B456_hA270 != 0) {
        D_800DB078_hA270[D_800DAF20_hA270.b101].h16E = D_800DB078_hA270[D_800DAF20_hA270.b101].h1BC;
    }
    if (D_800DB078_hA270[D_800DAF20_hA270.b101].h19E >= 10) {
        if (D_800DAF20_hA270.b11B - 1 == D_800DAF20_hA270.b101 && D_800DAF20_hA270.b11D != 0) {
            D_800DA618_hA270 = 5;
            D_800DAF20_hA270.bFA = D_800DAF20_hA270.b11C;
        }
        D_800DA728_hA270[D_800DAF20_hA270.b101].b11 = 0;
        D_800DABD8_hA270[D_800DAF20_hA270.b101] = 0;
        D_800DAF20_hA270.b112 = 1;
        switch (D_800DA618_hA270) {
        case 9:
            n++;
        case 10:
            n++;
        case 6:
            D_800D8F8C_hA270 = 0xFF;
            D_800DAF20_hA270.b112 = 0;
            D_800DAF20_hA270.b103--;
            D_800DAF20_hA270.h106 = D_800DAF20_hA270.b108;
            if (n != 0) {
                D_800DAF20_hA270.b10A = func_800C9A94_hA270(D_800DAF20_hA270.b101, n - 1) + 1;
            } else {
                D_800DA728_hA270[D_800DAF20_hA270.b101].b11 = 1;
                D_800DABD8_hA270[D_800DAF20_hA270.b101] = 1;
            }
            func_800BC6C4_hA270(6);
            D_800DAF20_hA270.b11B = 0;
            func_800BCC84_hA270();
            break;
        case 5:
            if (D_800DAF20_hA270.b11B - 1 != D_800DAF20_hA270.b101) {
                func_800BC6C4_hA270(0x28);
                D_800DAF20_hA270.b11B = 0;
            } else if (D_800DAF20_hA270.b11C != D_800DAF20_hA270.bFA) {
                D_800DAF20_hA270.b11B = 0;
            }
            D_800DDEF8_hA270 = 0;
            func_800C8800_hA270(1);
            D_800DAF20_hA270.b103++;
            D_800DA728_hA270[D_800DAF20_hA270.b101].b11 = 1;
            D_800DABD8_hA270[D_800DAF20_hA270.b101] = 1;
            func_800C8A5C_hA270(func_800BC54C_hA270(D_800DAF20_hA270.b101), func_800BC54C_hA270(D_800DAF20_hA270.bFA));
            D_800DA61C_hA270.h0 = 1;
            D_800DDD38_hA270[D_800DAF20_hA270.b101].hC = 0x80;
            D_800DA61C_hA270.h2 = 0;
            if (D_800DAF20_hA270.b11B - 1 != D_800DAF20_hA270.b101) {
                func_800D06A8_hA270(D_800DDFA0_hA270);
            }
            func_800C8748_hA270();
            D_800DB078_hA270[D_800DAF20_hA270.b101].b434 = D_800DAF20_hA270.bFA;
            D_800D8F8C_hA270 = 0xFF;
            func_800BCC84_hA270();
            break;
        case 1:
            func_800BB01C_hA270(D_800DAF20_hA270.bFA, 0x80, 0, 1);
            func_800BC6C4_hA270(1);
            break;
        case 3:
            func_800BB01C_hA270(D_800DAF20_hA270.bFA, 0x80, 1, 1);
            func_800BC6C4_hA270(1);
            break;
        case 2:
        case 4:
        case 7:
        case 8:
            break;
        }
    }
}

void func_800CA60C(void) {
    s32 i, n;
    for (n = i = 0; i < D_800DAF20.b12F; i++) {
        n += D_800DAF20.b128[i] + 1;
    }
    if (n >= 8) {
        D_800DAF20.b12F = 0;
        D_800DAF20.b134 = 0;
    }
}

typedef struct { u8 p[0x2D]; u8 b2D; u8 q1[0x82]; u32 wB0; u8 q2[4]; s16 hB8; u8 q3[0xB4]; s16 h16E; u8 q4[0x2E]; s16 h19E; u8 q5[0x10]; u32 w1B0; u8 q6[0x20]; u16 h1D4[0x130]; u8 b434; u8 q7[3]; } Un_hA670;
typedef struct { u8 p[0x68]; s16 h68; u8 q0[0x8E]; u16 hF8; u8 bFA; u8 q1[6]; u8 b101, b102, b103; u8 q2[2]; s16 h106; u8 b108, b109, b10A; u8 q3[7]; u8 b112, b113, q4, b115; s16 h116; u8 q5[5]; u8 b11D; u8 q6[0xA]; u8 b128[7]; u8 b12F; u8 q7[8]; s16 h138; } Zq_hA670;
typedef struct { u8 p[0xE]; s16 hE; u8 q[0x20]; } Wk_hA670;
typedef struct { s16 h0; u16 h2; } Lg_hA670;
extern void func_800C8644_hA670(s32, s32) asm("func_800C8644");
extern u8 func_800C9A94_hA670(u8, u8) asm("func_800C9A94");
extern s32 func_80044DD4_hA670(void) asm("func_80044DD4");
extern s16 func_800C8F98_hA670(s16, s32) asm("func_800C8F98");
extern void func_800C80F4_hA670(void) asm("func_800C80F4");
extern void func_800BC6C4_hA670(u16) asm("func_800BC6C4");
extern void func_800C99D8_hA670(void) asm("func_800C99D8");
extern void func_800C87C0_hA670(void) asm("func_800C87C0");
extern void func_800BB320_hA670(s32, s32, u8, s32) asm("func_800BB320");
extern u16 func_800BC54C_hA670(u8) asm("func_800BC54C");
extern void func_800C8A5C_hA670(u16, u16) asm("func_800C8A5C");
extern void func_800CA60C_hA670(void) asm("func_800CA60C");
extern u8 D_800DA618_hA670 asm("D_800DA618");
extern u8 D_800D92EC_hA670 asm("D_800D92EC");
extern Zq_hA670 D_800DAF20_hA670 asm("D_800DAF20");
extern Un_hA670 D_800DB078_hA670[] asm("D_800DB078");
extern s32 D_800A32E0_hA670 asm("D_800A32E0");
extern u8 D_800DDFA8_hA670 asm("D_800DDFA8");
extern u16 D_800DDFAA_hA670 asm("D_800DDFAA");
extern u8 D_8006EB5C_hA670 asm("D_8006EB5C");
extern u8 D_800D92F0_hA670 asm("D_800D92F0");
extern Wk_hA670 D_800DDD38_hA670[] asm("D_800DDD38");
extern Lg_hA670 D_800DDEF8_hA670[] asm("D_800DDEF8");
extern u16 D_800DDF48_hA670 asm("D_800DDF48");
/* Handle a button press while the element attack level is being chosen. */
void func_800CA670(void) {
    u8 n, ok, old;
    s16 cost;

    n = 0;
    ok = 1;
    D_800D92EC_hA670 = 1;
    switch (D_800DA618_hA670) {
    case 3:
    case 9:
        n++;
    case 1:
    case 10:
        n++;
    case 6:
        if (D_800DAF20_hA670.h116 < 0 && D_800DAF20_hA670.b115) {
            D_800DAF20_hA670.b103 -= 2;
            D_800DAF20_hA670.h106 = D_800DAF20_hA670.b108;
            func_800C8644_hA670(1, 0);
            D_800DAF20_hA670.b112 = 0;
            D_800DAF20_hA670.b11D = 0;
            if (n) {
                D_800DAF20_hA670.b10A = func_800C9A94_hA670(D_800DAF20_hA670.b101, n - 1) + 1;
                func_800BC6C4_hA670(0x16);
            } else {
                func_800BC6C4_hA670(6);
            }
        }
        break;
    case 5:
        if (D_800A32E0_hA670 == 0 && func_80044DD4_hA670() == 0) {
            if (D_800DAF20_hA670.h106 == 3) {
                if (D_800DB078_hA670[D_800DAF20_hA670.b101].h16E >= 0 && D_800DB078_hA670[D_800DAF20_hA670.b101].h19E) {
                    if (func_800C8F98_hA670(D_800DB078_hA670[D_800DAF20_hA670.b101].h16E, 1) == -1) {
                        func_800BC6C4_hA670(0x18);
                    } else if (D_800DAF20_hA670.b115 && D_800DAF20_hA670.h116 < 0) {
                        func_800C80F4_hA670();
                        func_800BC6C4_hA670(8);
                        D_800DAF20_hA670.b102 = 0;
                        D_800DAF20_hA670.h106 = 0;
                        D_800DAF20_hA670.b109 = 1;
                        func_800C99D8_hA670();
                        D_800DAF20_hA670.b108 = 1;
                        D_800DAF20_hA670.b103--;
                        D_800DDFA8_hA670 = D_800DAF20_hA670.bFA;
                        D_800DDFAA_hA670 = D_800DAF20_hA670.hF8;
                    }
                } else {
                    func_800BC6C4_hA670(0x18);
                }
            } else if (D_800DAF20_hA670.h116 < 3 && D_800DAF20_hA670.h116 != -2) {
                cost = (D_800DAF20_hA670.h106 + 1) * 10;
                if (D_800DB078_hA670[D_800DAF20_hA670.b101].w1B0 & 0x2000) {
                    cost = cost * 500 / 400;
                }
                if (D_800DAF20_hA670.h138 >= cost) {
                    old = D_8006EB5C_hA670;
                    D_8006EB5C_hA670 = 0;
                    func_800C87C0_hA670();
                    func_800BB320_hA670(0x80, 1, D_800DB078_hA670[D_800DAF20_hA670.b101].b434, 1);
                    func_800C8A5C_hA670(func_800BC54C_hA670(D_800DAF20_hA670.b101), func_800BC54C_hA670(D_800DAF20_hA670.bFA));
                    if (D_800DB078_hA670[D_800DAF20_hA670.bFA].hB8 == 0 || (D_800DB078_hA670[D_800DAF20_hA670.bFA].wB0 & 0x80)) {
                        D_800DAF20_hA670.b103 = 1;
                        ok = 0;
                    }
                    D_8006EB5C_hA670 = old;
                    if (ok) {
                        D_800D92F0_hA670 |= 1;
                        func_800BC6C4_hA670(0x27 - D_800DAF20_hA670.h106);
                        D_800DAF20_hA670.b113 = 1;
                        D_800DDD38_hA670[D_800DAF20_hA670.b101].hE = 0;
                        D_800DAF20_hA670.h116++;
                        D_800DDEF8_hA670[D_800DAF20_hA670.h116].h0 = 0;
                        D_800DDF48_hA670++;
                        D_800DDEF8_hA670[D_800DAF20_hA670.h116].h2 = D_800DAF20_hA670.h106;
                        func_800CA60C_hA670();
                        D_800DAF20_hA670.b128[D_800DAF20_hA670.b12F] = D_800DAF20_hA670.h106;
                        D_800DAF20_hA670.b12F++;
                        D_800DAF20_hA670.h138 -= cost;
                    }
                } else {
                    func_800BC6C4_hA670(0x18);
                }
            }
        }
        break;
    }
    if (D_800DB078_hA670[D_800DAF20_hA670.b101].h19E < 10) {
        D_800DAF20_hA670.b103 += 2;
    }
}

extern u8 D_800DABD8[];
void func_800C8644(s32, s32);
void func_800CAB14(void) {
    if (D_800A32E0 == 0) {
        u8 *t = D_800DABD8;
        S800DAF20 *d = &D_800DAF20;
        t[d->b101] = 0;
        if (d->h116 < 0 && d->b115) {
            func_800C8644(0, 1);
            d->b112 = 0;
            d->b103++;
        }
    }
}

extern s32 D_800A32E0;
s32 func_800C9A94(s32, s32);
void func_800BC6C4(s32);
void func_800CAB90(void) {
    if (!D_800A32E0) {
        D_800DAF20.b10A = func_800C9A94(D_800DAF20.b101, 0) + 1;
        func_800BC6C4(0x16);
    }
}

extern u8 D_800DB021;
extern u16 D_800DA790[][80];
u8 func_800CABDC(u8 a0) {
    s32 i;
    u8 r = 0;
    if (D_800DB078[D_800DB021].h16E >= a0) {
        for (i = 0; i < 10; i++) {
            if (D_800DA790[D_800DB021][a0 * 10 + i] != 0 && !(D_800DB078[D_800DB021].h1D4[a0 * 10 + i] & 0x40)) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

typedef struct { u8 q0[0x58]; u8 b58; u8 q1[0x1]; u8 b5A; u8 b5B; u8 q3[0x6]; s16 h62; u8 q4[0x4]; s16 h68; u8 q5[0x16]; u8 b80; u8 q6[0x11]; u16 u92; u8 q7[0x50]; s16 hE4; u8 q8[0x5]; u8 bEB; u8 q9[0xC]; u16 uF8; u8 bFA; u8 q11[0x6]; u8 b101; u8 q12[0x1]; u8 b103; u8 q13[0x2]; s16 h106; u8 b108; u8 b109; u8 q16[0x8]; u8 b112; u8 q17[0x22]; u8 b135[3]; } Zq_hAC98;
typedef struct { u8 p[0x1D4]; u16 h1D4[0x130]; u8 b434; u8 q[3]; } Un_hAC98;
typedef struct { s32 w0; u8 b4; u8 q[0x27]; } It_hAC98;
typedef struct { u8 p[0x11]; u8 b11; u8 q[2]; } Ea_hAC98;
extern void func_800C85DC_hAC98(void) asm("func_800C85DC");
extern void func_800C99D8_hAC98(void) asm("func_800C99D8");
extern void func_800BA54C_hAC98(u8, u8) asm("func_800BA54C");
extern void func_800329B8_hAC98(s32) asm("func_800329B8");
extern void func_800BC6C4_hAC98(s32) asm("func_800BC6C4");
extern void func_800C8144_hAC98(void) asm("func_800C8144");
extern u8 func_800BB320_hAC98(u8, s32, u8, u8) asm("func_800BB320");
extern u8 func_800CABDC_hAC98(u8) asm("func_800CABDC");
extern void func_800C8F04_hAC98(u8, u8, u8) asm("func_800C8F04");
extern u16 func_800BC594_hAC98(u16, u8) asm("func_800BC594");
extern Zq_hAC98 D_800DAF20_hAC98 asm("D_800DAF20");
extern Ea_hAC98 D_800DA728_hAC98[] asm("D_800DA728");
extern u8 D_800DABD8_hAC98[] asm("D_800DABD8");
extern u8 D_800DDFA8_hAC98 asm("D_800DDFA8");
extern u16 D_800DDFAA_hAC98 asm("D_800DDFAA");
extern Un_hAC98 D_800DB078_hAC98[] asm("D_800DB078");
extern u16 D_800DDBA8_hAC98 asm("D_800DDBA8");
extern It_hAC98 *D_800DDEF0_hAC98 asm("D_800DDEF0");
extern u16 D_800DA790_hAC98[][80] asm("D_800DA790");
extern s32 D_8007ED68_hAC98 asm("D_8007ED68");
extern u8 D_800DA618_hAC98 asm("D_800DA618");
/* Handle a button press while the element grid is open. */
void func_800CAC98(void) {
    u8 tbl[8];
    s32 i;
    u8 n;
    s32 cnt;
    s16 old;
    Zq_hAC98 *p = &D_800DAF20_hAC98;

    n = 0;
    D_800DA728_hAC98[p->b101].b11 = 0;
    D_800DABD8_hAC98[p->b101] = 0;
    switch (D_800DA618_hAC98) {
    case 6:
        if (p->b58 == 0) {
            func_800C85DC_hAC98();
            p->b80 = 0;
            func_800C99D8_hAC98();
            if (D_800DAF20_hAC98.b109) {
                D_800DAF20_hAC98.b109 = 0;
                D_800DAF20_hAC98.b108 = 0;
                D_800DAF20_hAC98.h106 = 0;
                D_800DAF20_hAC98.bFA = D_800DDFA8_hAC98;
                D_800DAF20_hAC98.uF8 = D_800DDFAA_hAC98;
                D_800DAF20_hAC98.b103++;
                func_800BA54C_hAC98(D_800DAF20_hAC98.b101, D_800DDFA8_hAC98);
                func_800329B8_hAC98(D_8007ED68_hAC98);
            } else {
                p->b5B = 0;
                D_800DAF20_hAC98.b103--;
                D_800DAF20_hAC98.h106 = D_800DAF20_hAC98.b108;
                D_800DAF20_hAC98.b112 = 0;
                func_800C85DC_hAC98();
            }
            p->b5B = 0;
            D_800DA728_hAC98[D_800DAF20_hAC98.b101].b11 = 1;
            D_800DABD8_hAC98[D_800DAF20_hAC98.b101] = 1;
            func_800BC6C4_hAC98(6);
            func_800C8144_hAC98();
        }
        break;
    case 5:
        if (p->b58 == 0) {
            D_800DDBA8_hAC98 = D_800DAF20_hAC98.h106 + D_800DAF20_hAC98.hE4 * 10;
            if (!(D_800DB078_hAC98[D_800DAF20_hAC98.b101].h1D4[D_800DDBA8_hAC98] & 0x81)) {
                p->u92 = D_800DA790_hAC98[D_800DAF20_hAC98.b101][D_800DDBA8_hAC98];
                if (func_800BB320_hAC98(({ It_hAC98 *t = D_800DDEF0_hAC98; t + p->u92; })->b4, ({ It_hAC98 *t = D_800DDEF0_hAC98; t + p->u92; })->w0, D_800DB078_hAC98[D_800DAF20_hAC98.b101].b434, 1) == 0) {
                    p->b80 = 0;
                    D_800DAF20_hAC98.b103++;
                    func_800C85DC_hAC98();
                    func_800BC6C4_hAC98(0x17);
                } else {
                    func_800BC6C4_hAC98(0x18);
                }
            } else {
                func_800BC6C4_hAC98(0x18);
            }
        }
        break;
    case 1:
        if (p->b58 == 0) {
            for (i = 0; i < 8; i++) {
                tbl[i] = func_800CABDC_hAC98(i);
            }
            if (p->hE4 + 1 >= 8) {
                for (i = 0; i < 8; i++) {
                    if (tbl[i]) {
                        p->hE4 = i;
                        n = 1;
                        break;
                    }
                }
            } else if (tbl[p->hE4 + 1] == 0) {
                for (i = p->hE4 + 1; i < 8; i++) {
                    if (tbl[i]) {
                        p->hE4 = i;
                        n = 1;
                        break;
                    }
                }
                if (n == 0) {
                    for (i = 0; i < 8; i++) {
                    if (tbl[i]) {
                        p->hE4 = i;
                        n = 1;
                        break;
                    }
                }
                }
            } else {
                p->hE4++;
                n = 1;
            }
            if (n) {
                p->h68 = 0xFF;
                p->h62 = 0;
                p->bEB = 1;
                p->b5A = 1;
                func_800C8F04_hAC98(1, 1, 0);
                p->b80 = 0;
                func_800BC6C4_hAC98(0xC);
            } else {
                func_800BC6C4_hAC98(0x18);
            }
        }
        break;
    case 3:
        if (p->b58 == 0) {
            for (i = 0; i < 8; i++) {
                tbl[i] = func_800CABDC_hAC98(i);
            }
            if (p->hE4 - 1 < 0) {
                for (i = 7; i >= 0; i--) {
                    if (tbl[i]) {
                        p->hE4 = i;
                        n = 1;
                        break;
                    }
                }
            } else if (tbl[p->hE4 - 1] == 0) {
                for (i = p->hE4 - 1; i >= 0; i--) {
                    if (tbl[i]) {
                        p->hE4 = i;
                        n = 1;
                        break;
                    }
                }
                if (n == 0) {
                    for (i = 7; i >= 0; i--) {
                    if (tbl[i]) {
                        p->hE4 = i;
                        n = 1;
                        break;
                    }
                }
                }
            } else {
                p->hE4--;
                n = 1;
            }
            if (n) {
                p->h68 = 0xFF;
                p->h62 = 0;
                p->bEB = 0;
                p->b5A = 1;
                func_800C8F04_hAC98(1, 1, 0);
                p->b80 = 0;
                func_800BC6C4_hAC98(0xC);
            } else {
                func_800BC6C4_hAC98(0x18);
            }
        }
        break;
    case 2:
        if (p->b58 == 0) {
            old = D_800DAF20_hAC98.h106;
            func_800C8F04_hAC98(1, 0, 1);
            if (old != D_800DAF20_hAC98.h106) {
                p->b80 = 0;
                func_800BC6C4_hAC98(0xF);
            }
        }
        break;
    case 4:
        if (p->b58 == 0) {
            old = D_800DAF20_hAC98.h106;
            func_800C8F04_hAC98(0, 0, 1);
            if (old != D_800DAF20_hAC98.h106) {
                p->b80 = 0;
                func_800BC6C4_hAC98(0xF);
            }
        }
        break;
    }
    cnt = i = 0;
    D_800DAF20_hAC98.b135[0] = D_800DAF20_hAC98.b135[1] = D_800DAF20_hAC98.b135[2] = 1;
    while (i < 3) {
        i++;
        if (func_800BC594_hAC98(D_800DB078_hAC98[D_800DAF20_hAC98.b101].h1D4[D_800DAF20_hAC98.hE4 * 10 + D_800DAF20_hAC98.h106], i)) {
            cnt++;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_800BC594_hAC98(D_800DB078_hAC98[D_800DAF20_hAC98.b101].h1D4[D_800DAF20_hAC98.hE4 * 10 + D_800DAF20_hAC98.h106], i + 1)) {
            switch (cnt) {
            case 1:
                D_800DAF20_hAC98.b135[i] = 2;
                break;
            case 2:
                D_800DAF20_hAC98.b135[i] = 0xA;
                break;
            case 3:
                D_800DAF20_hAC98.b135[i] = 0xB;
                break;
            }
        }
    }
}

typedef struct { u8 p[0x16E]; u16 h16E; u8 p1[0x64]; u16 h1D4[0x50]; u16 h274[0x50]; u8 p4[0x124]; } Pl_hB3F0;
typedef struct { u32 w0; u8 b4; u8 p[0xF]; u8 b14; u8 p1[0x17]; } Es_hB3F0;
typedef struct { u16 h[0x50]; } Ra_hB3F0;
typedef struct { u8 p[0x68]; s16 h68; u8 p1[0x7A]; s16 hE4; u8 p2[0x14]; u8 bFA; u8 p3[6]; u8 b101, b102, b103; u8 p4[2]; s16 h106; u8 b108, b109; u8 p5[8]; u8 b112; } Gb_hB3F0;
typedef struct { u8 p[0x3374]; u8 b3374[0x800]; } Sv_hB3F0;
extern void func_800CB3F0_hB3F0(void) asm("func_800CB3F0");
extern Pl_hB3F0 D_800DB078_hB3F0[] asm("D_800DB078");
extern Gb_hB3F0 D_800DAF20_hB3F0 asm("D_800DAF20");
extern Ra_hB3F0 D_800DA790_hB3F0[] asm("D_800DA790");
extern u16 D_800DDFAC_hB3F0 asm("D_800DDFAC");
extern void func_800CC9F4_hB3F0(void) asm("func_800CC9F4");
extern Es_hB3F0 *D_800DDEF0_hB3F0 asm("D_800DDEF0");
extern u8 D_800DA618_hB3F0 asm("D_800DA618");
extern u8 D_800D8F8C_hB3F0 asm("D_800D8F8C");
extern void func_800C8580_hB3F0(void) asm("func_800C8580");
extern u16 D_800DDBA8_hB3F0 asm("D_800DDBA8");
extern Sv_hB3F0 D_8006EBC8_hB3F0 asm("D_8006EBC8");
extern u8 D_8006B456_hB3F0 asm("D_8006B456");
extern void func_800BC6C4_hB3F0(s32) asm("func_800BC6C4");
extern void func_800C8644_hB3F0(s32, s32) asm("func_800C8644");
extern void func_800BCC84_hB3F0(void) asm("func_800BCC84");
extern void func_800BB01C_hB3F0(u8, u8, s32, s32) asm("func_800BB01C");
void func_800CB3F0_hB3F0(void) {
    Es_hB3F0 *e;
    u8 v, f;
    u32 c;
    u8 n;
    s32 w;
    u16 t;

    D_800DDFAC_hB3F0 = D_800DA790_hB3F0[D_800DAF20_hB3F0.b101].h[D_800DAF20_hB3F0.hE4 * 0xA + D_800DAF20_hB3F0.h106];
    if (D_800DDFAC_hB3F0 == 0xEE) {
        func_800CC9F4_hB3F0();
        return;
    }
    e = &D_800DDEF0_hB3F0[D_800DDFAC_hB3F0];
    v = e->b4;
    w = e->w0;
    D_800DAF20_hB3F0.b112 = (v & 0x10) ? 2 : 1;
    switch (D_800DA618_hB3F0) {
    case 6:
        D_800D8F8C_hB3F0 = 0xFF;
        D_800DAF20_hB3F0.b103--;
        func_800C8580_hB3F0();
        D_800DAF20_hB3F0.h68 = 0xFF;
        D_800DAF20_hB3F0.b112 = 5;
        func_800BC6C4_hB3F0(6);
        break;
    case 5:
        D_800D8F8C_hB3F0 = 0xFF;
        if (D_800DB078_hB3F0[D_800DAF20_hB3F0.b101].h1D4[D_800DDBA8_hB3F0] & 0x10) {
            t = D_800DB078_hB3F0[D_800DAF20_hB3F0.b101].h274[D_800DDBA8_hB3F0];
            {
                u32 g = t;

                if (!(g & 1)) {
                    f = 1;
                    n = D_8006EBC8_hB3F0.b3374[g >> 1] & 7;
                    c = (u8)n;
                } else {
                    f = 0;
                    n = D_8006EBC8_hB3F0.b3374[g >> 1] & 0x70;
                    c = n >> 4;
                }
            }
            if (n) n = 1; /* FAKE: leaves no code, keeps n alive */
            if (c == 1) {
                D_800DB078_hB3F0[D_800DAF20_hB3F0.b101].h1D4[D_800DDBA8_hB3F0] |= 1;
            }
            if (f) {
                D_8006EBC8_hB3F0.b3374[t >> 1] = (D_8006EBC8_hB3F0.b3374[t >> 1] & 0x70) | ((D_8006EBC8_hB3F0.b3374[t >> 1] & 7) - 1);
            } else {
                D_8006EBC8_hB3F0.b3374[t >> 1] = (D_8006EBC8_hB3F0.b3374[t >> 1] & 7) | ((D_8006EBC8_hB3F0.b3374[t >> 1] & 0x70) - 0x10);
            }
        } else {
            D_800DB078_hB3F0[D_800DAF20_hB3F0.b101].h1D4[D_800DDBA8_hB3F0] |= 1;
        }
        if (D_8006B456_hB3F0) D_800DB078_hB3F0[D_800DAF20_hB3F0.b101].h1D4[D_800DDBA8_hB3F0] &= 0xFFFE;
        func_800BC6C4_hB3F0(0x28);
        if (D_800DAF20_hB3F0.b109) func_800C8644_hB3F0(1, 0);
        D_800DAF20_hB3F0.b112 = 5;
        D_800DAF20_hB3F0.b103++;
        func_800BCC84_hB3F0();
        break;
    case 1:
        if (!(v & 0x10)) {
            func_800BB01C_hB3F0(D_800DAF20_hB3F0.bFA, v, 0, w);
            func_800BC6C4_hB3F0(1);
        }
        break;
    case 3:
        if (!(v & 0x10)) {
            func_800BB01C_hB3F0(D_800DAF20_hB3F0.bFA, v, 1, w);
            func_800BC6C4_hB3F0(1);
        }
        break;
    }
}

typedef struct { u8 p[0xF8]; u16 hF8; u8 bFA; u8 p1[6]; u8 b101, b102, b103; u8 p2[0xE]; u8 b112; u8 p3[3]; s16 h116; u8 p4[3]; u8 b11B; } Gb_hB780;
typedef struct { u8 p[0x30AE]; u16 h30AE; } Gs_hB780;
typedef struct { s32 w0; u8 b4; u8 p[0x27]; } It_hB780;
typedef struct { u16 h0, h2; } Cm_hB780;
typedef struct { u8 b0, b1, b2, b3; u16 h4; } Ds_hB780;
extern s32 D_800A32E0_hB780 asm("D_800A32E0");
extern void func_800C8800_hB780(s32) asm("func_800C8800");
extern Gb_hB780 D_800DAF20_hB780 asm("D_800DAF20");
extern u16 D_800DDFAC_hB780 asm("D_800DDFAC");
extern u16 func_800BC54C_hB780(u8) asm("func_800BC54C");
extern u16 D_800DA790_hB780[][80] asm("D_800DA790");
extern u16 D_800DDBA8_hB780 asm("D_800DDBA8");
extern It_hB780 *D_800DDEF0_hB780 asm("D_800DDEF0");
extern Gs_hB780 D_8006EBC8_hB780 asm("D_8006EBC8");
extern void func_800C8A5C_hB780(u16, u16) asm("func_800C8A5C");
extern Cm_hB780 D_800DDEF8_hB780[] asm("D_800DDEF8");
extern Ds_hB780 D_800DAE58_hB780 asm("D_800DAE58");
extern u8 D_800DAA50_hB780 asm("D_800DAA50");
void func_800CB780(void) {
    u8 c = 1;
    u16 t;

    if (D_800A32E0_hB780 == 0) {
        func_800C8800_hB780(1);
        D_800DAF20_hB780.b112 = 5;
        if (D_800DDFAC_hB780 == 0xEE) {
            c = 0;
            t = func_800BC54C_hB780(D_800DAF20_hB780.bFA);
        }
        if (c != 0) {
            It_hB780 *q = &D_800DDEF0_hB780[D_800DA790_hB780[D_800DAF20_hB780.b101][D_800DDBA8_hB780]];
            u8 f = q->b4;
            if (q->w0 & 0x40) {
                D_8006EBC8_hB780.h30AE--;
            }
            if (f & 0x10) {
                t = D_800DAF20_hB780.hF8;
            } else {
                t = func_800BC54C_hB780(D_800DAF20_hB780.bFA);
            }
        }
        func_800C8A5C_hB780(func_800BC54C_hB780(D_800DAF20_hB780.b101), t);
        D_800DAF20_hB780.h116++;
        D_800DDEF8_hB780[D_800DAF20_hB780.h116].h0 = 1;
        if (D_800DAE58_hB780.b0 != 0 && D_800DAE58_hB780.b3 == 2 && D_800DAE58_hB780.h4 != 0) {
            D_800DDEF8_hB780[D_800DAF20_hB780.h116].h2 = D_800DAE58_hB780.h4;
        } else {
            D_800DDEF8_hB780[D_800DAF20_hB780.h116].h2 = D_800DA790_hB780[D_800DAF20_hB780.b101][D_800DDBA8_hB780];
        }
        D_800DAF20_hB780.b11B = 0;
        D_800DAA50_hB780 = 0;
        D_800DAF20_hB780.b103++;
    }
}

extern u8 D_800DAA50;
extern u8 D_800DABE0;
void func_800C8190(void);
void func_800CB9A4(void) {
    S800DAF20 *d = &D_800DAF20;
    if (d->h116 < 0 && d->b115) {
        D_800DAA50 = 1;
        D_800DABE0 = 0;
        if (!d->b6B) {
            d->b6B = 1;
        }
        if (d->b6B == d->bE6) {
            func_800C8190();
            d->b103++;
        }
    }
}

extern u8 D_800D9480;
void func_800C99D8(void);
u8 func_800C82AC(u8);
s32 func_800C9A94(s32, s32);
void func_800BC6C4(s32);
void func_800CBA30(void) {
    s32 i;
    S800DAF20 *t;
    func_800C99D8();
    for (i = 0; i < 9; i++) {
        if (func_800C82AC(i)) {
            *(s16 *)(D_800DB078[i].p190 + 0xA6) = D_800DB078[i].b1BF << 6;
        }
    }
    t = &D_800DAF20;
    t->b112 = 5;
    if (D_800D9480) {
        t->b10A = func_800C9A94(t->b101, 0) + 1;
        func_800BC6C4(0x16);
        D_800D9480 = 0;
    } else {
        D_800D9480 = 1;
    }
}

typedef struct { u8 p[0x101]; u8 b101, b102, b103; u8 p1[0x2D]; u8 b131[9]; u8 p2[0x12]; u16 h14C; } Gb_hBAE0;
typedef struct { u8 p[0x14]; s32 w14; u8 p1[8]; s32 w20, w24; u8 p2[8]; } Bt_hBAE0;
typedef struct { u8 p[0xA8]; s32 wA8, wAC, wB0, wB4; u8 p1[0xD8]; s32 w190; u8 p2[0xA]; s16 h19E; u8 p3[0x10]; s32 w1B0; u8 p4[0x284]; } Pp_hBAE0;
extern Gb_hBAE0 D_800DAF20_hBAE0 asm("D_800DAF20");
extern Bt_hBAE0 D_800DDD38_hBAE0[] asm("D_800DDD38");
extern Pp_hBAE0 D_800DB078_hBAE0[] asm("D_800DB078");
extern void func_800D06A8_hBAE0(s32) asm("func_800D06A8");
extern u16 D_800DDEF8_hBAE0 asm("D_800DDEF8");
extern u8 func_800D0BD8_hBAE0(void) asm("func_800D0BD8");
extern void func_8009B0D8_hBAE0(s32, s32, s32) asm("func_8009B0D8");
extern u8 func_800C82AC_hBAE0(u8) asm("func_800C82AC");
extern void func_800B8070_hBAE0(void) asm("func_800B8070");
extern u8 D_800DABDF_hBAE0 asm("D_800DABDF");
extern u8 D_800DB01A_hBAE0 asm("D_800DB01A");
void func_800CBAE0(void) {
    s32 i;
    u8 n = 0;

    D_800DAF20_hBAE0.h14C = 0;
    func_800D06A8_hBAE0(1);
    D_800DDEF8_hBAE0 = 2;
    if (func_800D0BD8_hBAE0() != 0) {
        D_800DDD38_hBAE0[D_800DAF20_hBAE0.b101].w14 |= 0x200;
    } else {
        D_800DDD38_hBAE0[D_800DAF20_hBAE0.b101].w20 = D_800DB078_hBAE0[D_800DAF20_hBAE0.b101].wA8 | D_800DB078_hBAE0[D_800DAF20_hBAE0.b101].wB0;
        D_800DDD38_hBAE0[D_800DAF20_hBAE0.b101].w24 = D_800DB078_hBAE0[D_800DAF20_hBAE0.b101].wAC | D_800DB078_hBAE0[D_800DAF20_hBAE0.b101].wB4;
    }
    func_8009B0D8_hBAE0(D_800DB078_hBAE0[D_800DAF20_hBAE0.b101].w190, 1, 0);
    D_800DAF20_hBAE0.b103 += 4;
    D_800DAF20_hBAE0.b131[D_800DAF20_hBAE0.b101] = 1;
    for (i = 0; i < 3; i++) {
        if (func_800C82AC_hBAE0(i) == 0) {
            n++;
        } else if (D_800DB078_hBAE0[i].w1B0 & 0x20304000) {
            n++;
        } else if (D_800DAF20_hBAE0.b131[i] != 0) {
            n++;
        } else if (D_800DB078_hBAE0[i].h19E < 10) {
            n++;
        }
    }
    if (n == 3) {
        func_800B8070_hBAE0();
    }
    D_800DABDF_hBAE0 = 1;
    D_800DB01A_hBAE0 = 0xFF;
}

s32 func_800C9A94(s32, s32);
void func_800BC6C4(s32);
void func_800CBCF4(void) {
    D_800DAF20.b10A = func_800C9A94(D_800DAF20.b101, 0) + 1;
    func_800BC6C4(0x16);
}

void func_8003F940(s32, s32, s32, s32);
extern u8 D_800DDD31;
extern u8 D_800DB034;
extern u8 D_800DDD32;
extern SA648 *D_800DABD4;
typedef struct { u8 pad[0x95]; u8 b95; u8 b96; } SBD34;
extern SBD34 D_800DA9B8_bd asm("D_800DA9B8");
void func_800CBD34(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (func_800C82AC(i)) func_8009B0D8(D_800DB078[i].p190, 7, 0);
    }
    func_8003F940(0x637365, 0x800000, 0x80, 0x7F);
    D_800DDD31 = 1;
    D_800DB034 = 1;
    if (D_800DA9B8_bd.b96) {
        D_800DABD4 = &D_800DA648[D_800DDD32 & 0xF];
        D_800DABD4->b4 = 5;
        D_800DABD4->b5 = 1;
        D_800DA9B8_bd.b95 = 0x50;
        D_800DA9B8_bd.b96 = 0;
        D_800DDD32++;
    }
}

extern u8 D_800DA612[];
s32 func_800CBE20(u8 a0) {
    s32 r = 0;
    if (D_800DA612[a0] != 0xFF) {
        S800DB078 *t = D_800DB078;
        S800DB078 *e = &t[a0];
        if (!(e->w1B0 & 0x20304080)) {
            r = e->h19E >= 10;
        }
    }
    return r;
}

extern u8 func_800CBE20_hBE90(u8) asm("func_800CBE20");
extern void func_800B8070_hBE90() asm("func_800B8070");
/* Next (a = 0) or previous (a = 1) selectable party slot. */
s32 func_800CBE90(s32 k, u8 a) {
    s32 i = k;
    u8 n = 0;

    switch (a) {
    case 0:
        for (; n < 3; n++) {
            i++;
            if (i >= 3) {
                i = 0;
            }
            if (func_800CBE20_hBE90(i)) {
                break;
            }
        }
        break;
    case 1:
        for (; n < 3; n++) {
            i--;
            if (i < 0) {
                i = 2;
            }
            if (func_800CBE20_hBE90(i)) {
                break;
            }
        }
        break;
    }
    if (n == 3) {
        func_800B8070_hBE90();
        i = k;
    }
    return i;
}

typedef struct { u16 h0, h2, h4, h6, h8, hA, hC, hE; u8 b10, b11, b12, b13; } Ln_hBF84;
extern Ln_hBF84 D_800DA728_hBF84[] asm("D_800DA728");
/* Start line a from b,c over d,e; 1 once it has arrived. */
u8 func_800CBF84(u8 a, u16 b, u16 c, u16 d, u16 e, u8 f, s32 g) {
    Ln_hBF84 *p = &D_800DA728_hBF84[a];
    s32 r = 0;

    switch (p->b13) {
    case 0:
do {
do {
p->h4 = d;
p->h6 = e;
p->h0 = b;
p->h2 = c;
p->b12 = g;
        if (p->h4 > p->h6) {
            p->hC = 0x100;
            p->hE = (p->h6 << 8) / p->h4;
        } else {
            p->hC = (p->h4 << 8) / p->h6;
            p->hE = 0x100;
        }
        p->h8 = 0;
        p->hA = 0;
        p->b10 = f;
        p->b13 = 1;
        p->b11 = 1;

} while (0);
} while (0);
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

u8 func_800CBF84(u8, u16, u16, u16, u16, u8, s32);
u8 func_800CC060(u8 a0, u16 a1, u16 a2, u16 a3, u16 a4, u8 a5) {
    return func_800CBF84(a0, a1, a2, a3, a4, a5, 4);
}

u8 func_800CC0A8(u8 a0, u16 a1, u16 a2, u16 a3, u16 a4, u8 a5) {
    return func_800CBF84(a0, a1, a2, a3, a4, a5, 0x10);
}

void func_800D0508(void);
s32 func_800D058C(s32);
extern s8 D_800DABDE;
extern s8 D_800DB020;
extern s8 D_800DB050_m2c asm("D_800DB050");
s32 func_800CC0F0(void) {
    s32 i;
    s32 one;

    func_800A9D10();
    i = 0;
    one = 1;
    D_800DB020 = one;
    *(s16 *)(D_800DDB30 + 0xE0) = 0;
    func_800D0508();
    do {
        func_800D058C(i);
        i += 1;
    } while (i < 3);
    D_800DABDE = 0;
    D_800DB050_m2c = 1;
    func_800BC6C4(0x16);
    return 0;
}

extern s32 D_800DADF8;
void func_800CC164(s16 a0, s16 a1, s32 a2) {
    func_80042928(a0, a1, D_800DADF8, a2, D_80086FB4 + 0x4070, 3, 0x80808080);
}

u8 func_800CC1C0(u8 *s) {
    s32 n = 0;
    while (1) {
        u8 c = *s;
        if (c < 0x20) {
            break;
        }
        if (c >= 0xF8) {
            s++;
        }
        s++;
        n++;
    }
    return n;
}

void func_800114D4(u8 *);
void AddPrim(void *, void *);
extern s16 D_800D9486;
extern u8 D_800D9488;
extern s16 D_800DDFC0;

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2; } PF3CC1F8;

void func_800CC1F8(void) {
    u8 a;
    u8 b;
    PF3CC1F8 *q;

    if (D_800DDFC0 != 0 && D_800D9488 >= 12) {
        if (D_800DDFC0 - 1 == D_800D9486) {
            a = 0;
            b = 1;
        } else if (D_800D9486 != 0) {
            b = 1;
            a = b;
        } else {
            a = 1;
            b = 0;
        }
        if (a) {
            q = (PF3CC1F8 *)D_1F800014;
            D_1F800014 = (u8 *)(q + 1);
            func_800114D4((u8 *)q);
            q->x0 = 0x109;
            q->y0 = 0x38;
            q->x1 = 0x114;
            q->y1 = 0x38;
            q->x2 = 0x10F;
            q->y2 = 0x3E;
            q->r0 = 0xFF;
            q->g0 = 0;
            q->b0 = 0;
            AddPrim(D_80086FB4 + 0x4070, q);
        }
        if (b) {
            q = (PF3CC1F8 *)D_1F800014;
            D_1F800014 = (u8 *)(q + 1);
            func_800114D4((u8 *)q);
            q->x0 = 0x10F;
            q->y0 = 0x90;
            q->x1 = 0x114;
            q->y1 = 0x96;
            q->x2 = 0x109;
            q->y2 = 0x96;
            q->r0 = 0xFF;
            q->g0 = 0;
            q->b0 = 0;
            AddPrim(D_80086FB4 + 0x4070, q);
        }
    }
}

typedef struct { u8 p[0x28]; u8 b28, b29, b2A; } Tc_hC358;
extern void func_800CC358_hC358(void) asm("func_800CC358");
extern u32 D_800DAEF0_hC358 asm("D_800DAEF0");
extern u8 D_800D947A_hC358 asm("D_800D947A");
extern u8 D_800DABDC_hC358 asm("D_800DABDC");
extern void func_800BC368_hC358(s32) asm("func_800BC368");
extern s16 D_800D9482_hC358 asm("D_800D9482");
extern s16 D_800D9484_hC358 asm("D_800D9484");
extern s16 D_800D9486_hC358 asm("D_800D9486");
extern void func_800BC4A0_hC358(s16, s16, s32) asm("func_800BC4A0");
extern u8 *D_800DDFB0_hC358 asm("D_800DDFB0");
extern u8 *D_800DDFB4_hC358 asm("D_800DDFB4");
extern u8 D_800D92DC_hC358 asm("D_800D92DC");
extern Tc_hC358 D_800DAA9C_hC358 asm("D_800DAA9C");
extern u16 D_800DA5FA_hC358 asm("D_800DA5FA");
extern u8 D_800DDFAE_hC358 asm("D_800DDFAE");
extern u8 D_800719B0_hC358[] asm("D_800719B0");
extern u8 *func_800BC8DC_hC358(s32, s32) asm("func_800BC8DC");
extern void func_800C23D4_hC358(s32, s32, s32, s32, s32) asm("func_800C23D4");
extern u8 D_80072580_hC358[] asm("D_80072580");
extern void func_800CC1F8_hC358(void) asm("func_800CC1F8");
void func_800CC358_hC358(void) {
    s32 k = (D_800DAEF0_hC358 >> 4) & 1;
    s32 i, n, sum, v, sub, cnt, x;
    u8 *p, *l, *s;
    Tc_hC358 *t;
    s32 h;
    s32 oy;

    if (D_800D947A_hC358 != 0 && D_800DABDC_hC358 == 2) {
        func_800BC368_hC358(0xC);
        func_800BC4A0_hC358(D_800D9482_hC358 % 2 * 104 + 0x34, D_800D9484_hC358 * 16 + 0x3A, k + 1);
        sum = 0;
        oy = 0;
        p = D_800DDFB0_hC358;
        l = D_800DDFB4_hC358;
        D_800D92DC_hC358 = 1;
        t = &D_800DAA9C_hC358;
        for (i = 0; i < D_800D9486_hC358 * 2; i++, p += 3, l++) {
            sum += *l;
        }
        v = sum / 64 * 12;
        sub = sum % 4;
        cnt = sum % 64;
        sum = sum % 64 / 4 * 16;
        D_800DA5FA_hC358 = 0x1C0;
        t->b28 = t->b29 = t->b2A = 0x80;
        for (i = 0; i < 12; i++, p += 3, l++) {
            x = 0;
            if (D_800D9486_hC358 == 0 && i == 0) {
                t->b2A = 0;
                t->b28 = 0;
                t->b29 = 0x80;
                s = D_800719B0_hC358 + D_800DDFAE_hC358 * 16;
            } else {
                t->b28 = t->b29 = t->b2A = 0x80;
                s = func_800BC8DC_hC358(6, (p[2] << 8) | p[1]);
            }
            for (n = *l; n != 0; n--) {
                s32 bx = i % 2 * 102 + 0x40;

            s32 y = i / 2 * 16 + 0x38;

                func_800C23D4_hC358(x + bx, oy + y, sum, v, sub);
                x += D_80072580_hC358[*s++ - 0x20];
                sub++;
                if (sub >= 4) {
                    sub = 0;
                    sum += 16;
                }
                cnt++;
                if (cnt >= 0x40) {
                    cnt = 0;
                    v += 12;
                    sum = 0;
                }
            }
        }
        func_800CC1F8_hC358();
    }
}

typedef struct { u8 p[0x101]; u8 b101; } Ga_hC6B8;
typedef struct { s16 h0, h2; s32 w4; } Mn_hC6B8;
typedef struct { u8 c[16]; } Nm_hC6B8;
typedef struct { u8 p[0x84]; u16 h84[64]; } Ls_hC6B8;
typedef struct { s32 w0, w4; u8 p[0x10]; s16 h18, h1A; u8 p1[4]; s16 h20, h22; u8 p2[0x13]; u8 b37; u8 p3[0xA]; s16 h42; } Wn_hC6B8;
extern u8 *D_800DDFB0_hC6B8 asm("D_800DDFB0");
extern u8 *D_800DDFB4_hC6B8 asm("D_800DDFB4");
extern u8 *D_800DDFB8_hC6B8 asm("D_800DDFB8");
extern volatile u8 D_800DDF4C_hC6B8 asm("D_800DDF4C");
extern Mn_hC6B8 D_800DA648_hC6B8[] asm("D_800DA648");
extern u8 D_800DA612_hC6B8[] asm("D_800DA612");
extern Ga_hC6B8 D_800DAF20_hC6B8 asm("D_800DAF20");
extern u8 D_800DDFAE_hC6B8 asm("D_800DDFAE");
extern Nm_hC6B8 D_800719B0_hC6B8[] asm("D_800719B0");
extern u8 func_800CC1C0_hC6B8(void *) asm("func_800CC1C0");
extern s16 D_800DDFC0_hC6B8 asm("D_800DDFC0");
extern u8 D_8006B456_hC6B8 asm("D_8006B456");
extern u8 D_800D9488_hC6B8 asm("D_800D9488");
extern s16 D_800D8700_hC6B8[] asm("D_800D8700");
extern void *func_800BC8DC_hC6B8(s32, s32) asm("func_800BC8DC");
extern Ls_hC6B8 *D_800DDB30_hC6B8 asm("D_800DDB30");
extern u16 func_800BC594_hC6B8(u16, u8) asm("func_800BC594");
extern Wn_hC6B8 D_800DAA9C_hC6B8 asm("D_800DAA9C");
extern void func_800C1FC4_hC6B8(s32, Wn_hC6B8 *, s32, s32) asm("func_800C1FC4");
void func_800CC6B8(void) {
    s32 n = 3;
    u8 *s2 = D_800DDFB0_hC6B8;
    u8 *s4 = D_800DDFB4_hC6B8;
    u8 *s3;
    s32 i, k;
    Mn_hC6B8 *m;

    m = &D_800DA648_hC6B8[D_800DDF4C_hC6B8 & 0xF];
    s3 = D_800DDFB8_hC6B8;
    D_800DDFAE_hC6B8 = m->h2 = D_800DA612_hC6B8[D_800DAF20_hC6B8.b101];
    s2[0] = 0x15;
    s2[1] = 0;
    s2[2] = 1;
    s2 += 3;
    *s4++ = func_800CC1C0_hC6B8(&D_800719B0_hC6B8[D_800DDFAE_hC6B8]);
    D_800DDFC0_hC6B8 = 1;
    *s3 = D_800DA612_hC6B8[D_800DAF20_hC6B8.b101];
    s3++;
    if (D_8006B456_hC6B8 != 0) {
        i = 0;
        D_800D9488_hC6B8 = 0;
        for (; i < 0x100; i++) {
            if (D_800D8700_hC6B8[i * 2 + 1] != 0) {
                s2[0] = 9;
                s2[1] = i;
                s2[2] = 0;
                s2 += 3;
                n += 3;
                *s4++ = func_800CC1C0_hC6B8(func_800BC8DC_hC6B8(6, i));
                *s3++ = i;
                D_800D9488_hC6B8++;
            }
        }
    } else {
        i = 0;
        D_800D9488_hC6B8 = 0;
        for (; i < 0x100; i++) {
            if (func_800BC594_hC6B8(D_800DDB30_hC6B8->h84[i / 16 + 0x30], i % 16) != 0) {
                do { /* FAKE: only steers register allocation */
                    do { /* FAKE: only steers register allocation */
                        s2[0] = 9;
                        s2[1] = i;
                    } while (0);
                } while (0);
                s2[2] = 0;
                s2 += 3;
                n += 3;
                *s4++ = func_800CC1C0_hC6B8(func_800BC8DC_hC6B8(6, i));
                *s3++ = i;
                D_800D9488_hC6B8++;
            }
        }
    }
    do { /* FAKE: only steers register allocation */
        D_800DDFC0_hC6B8 += (k = D_800D9488_hC6B8 - 11) - k / 2;
    } while (0);
    if (D_800DDFC0_hC6B8 < 0) {
        D_800DDFC0_hC6B8 = 0;
    }
    s2[0] = 0;
    D_800DAA9C_hC6B8.w4 = (s32)D_800DDFB0_hC6B8;
    func_800C1FC4_hC6B8(1, &D_800DAA9C_hC6B8, 0, n);
    D_800DAA9C_hC6B8.h18 = 0x1C0;
    D_800DAA9C_hC6B8.h1A = 0x100;
    D_800DAA9C_hC6B8.h20 = 0x20;
    D_800DAA9C_hC6B8.b37 = 0;
    D_800DAA9C_hC6B8.h22 = 0x90;
    D_800DAA9C_hC6B8.h42 = 0;
}

extern s32 D_800DDFB0;
extern s32 D_800DDFB4;
extern s32 D_800DDFB8;
void func_8003D504(s32);
void func_800CC9AC(void) {
    func_8003D504(D_800DDFB0);
    func_8003D504(D_800DDFB4);
    func_8003D504(D_800DDFB8);
}

typedef struct { s16 x, y, w, h; } Rc_hC9F4;
typedef struct { u8 p[0x2D]; u8 b2D; u8 q1[0x1A6]; u16 h1D4[0x132]; } Un_hC9F4;
typedef struct { u8 p[0x68]; s16 h68; u8 q0[0x8E]; u16 hF8; u8 bFA; u8 q1[6]; u8 b101, b102, b103; u8 q2[5]; u8 b109; u8 q3[8]; u8 b112; } Zq_hC9F4;
typedef struct { u16 h0, h2; u8 b4; u8 p[0x27]; u8 b2C; } Ta_hC9F4;
typedef struct { u16 h0, h2; } Lg_hC9F4;
extern void ClearImage_hC9F4(Rc_hC9F4 *, s32, s32, s32) asm("ClearImage");
extern s32 func_8003D8F4_hC9F4(s32, s32, s32) asm("func_8003D8F4");
extern void bzero_hC9F4(s32, s32) asm("bzero");
extern void func_800CC6B8_hC9F4(void) asm("func_800CC6B8");
extern u16 func_800BC54C_hC9F4(u8) asm("func_800BC54C");
extern void func_800C303C_hC9F4(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_800C303C");
extern s32 func_80044DD4_hC9F4(void) asm("func_80044DD4");
extern void func_800BC6C4_hC9F4(s32) asm("func_800BC6C4");
extern void func_800C3188_hC9F4(s32, s32) asm("func_800C3188");
extern void func_800C9E40_hC9F4(void) asm("func_800C9E40");
extern void func_800C8580_hC9F4(void) asm("func_800C8580");
extern void func_800CC9AC_hC9F4(void) asm("func_800CC9AC");
extern void func_800C8644_hC9F4(s32, s32) asm("func_800C8644");
extern u8 D_800D947A_hC9F4 asm("D_800D947A");
extern u8 D_800DA618_hC9F4 asm("D_800DA618");
extern u8 D_800DABDC_hC9F4 asm("D_800DABDC");
extern s32 D_800DDFB0_hC9F4 asm("D_800DDFB0");
extern s32 D_800DDFB4_hC9F4 asm("D_800DDFB4");
extern u8 *D_800DDFB8_hC9F4 asm("D_800DDFB8");
extern s16 D_800D9486_hC9F4 asm("D_800D9486");
extern s16 D_800D9484_hC9F4 asm("D_800D9484");
extern s16 D_800D9482_hC9F4 asm("D_800D9482");
extern Zq_hC9F4 D_800DAF20_hC9F4 asm("D_800DAF20");
extern Un_hC9F4 D_800DB078_hC9F4[] asm("D_800DB078");
extern u8 D_800DB021_hC9F4 asm("D_800DB021");
extern u8 D_800D8F8C_hC9F4 asm("D_800D8F8C");
extern s16 D_800DAADE_hC9F4 asm("D_800DAADE");
extern s16 D_800DDFC0_hC9F4 asm("D_800DDFC0");
extern u16 D_800DDBA8_hC9F4 asm("D_800DDBA8");
extern u8 D_8006B456_hC9F4 asm("D_8006B456");
extern u8 D_8006B3F4_hC9F4 asm("D_8006B3F4");
extern Ta_hC9F4 D_800DA980_hC9F4 asm("D_800DA980");
extern Lg_hC9F4 D_800DA61C_hC9F4 asm("D_800DA61C");
extern Lg_hC9F4 D_800D8700_hC9F4[] asm("D_800D8700");
/* Run the item grid of the battle menu for one frame. */
void func_800CC9F4(void) {
    Rc_hC9F4 r;
    s32 i, ok, c;
    Lg_hC9F4 *l;

    switch (D_800D947A_hC9F4) {
    case 0:
        r.x = 0x1C0;
        r.y = 0x100;
        r.w = 0x40;
        r.h = 0x100;
        ClearImage_hC9F4(&r, 0, 0, 0);
        D_800DDFB0_hC9F4 = func_8003D8F4_hC9F4(0x304, 1, 3);
        D_800DDFB4_hC9F4 = func_8003D8F4_hC9F4(0x101, 1, 3);
        D_800DDFB8_hC9F4 = (u8 *)func_8003D8F4_hC9F4(0x101, 1, 3);
        bzero_hC9F4(D_800DDFB4_hC9F4, 0x101);
        for (i = 0; i < 0x100; i++) {
            D_800DDFB8_hC9F4[i] = 0xFF;
        }
        func_800CC6B8_hC9F4();
        D_800DAF20_hC9F4.hF8 = func_800BC54C_hC9F4(D_800DAF20_hC9F4.b101);
        D_800D9486_hC9F4 = 0;
        D_800D9484_hC9F4 = 0;
        D_800D9482_hC9F4 = 0;
        D_800DAF20_hC9F4.bFA = D_800DAF20_hC9F4.b101;
        D_800D947A_hC9F4++;
        func_800C303C_hC9F4(4, 0x38, 0x34, 0xD0, 0x60, 0, 0, 3, 8);
        break;
    case 1:
        if (func_80044DD4_hC9F4()) {
            break;
        }
        switch (D_800DA618_hC9F4) {
        case 5:
            if (D_800DDFB8_hC9F4[(D_800D9484_hC9F4 * 2 + D_800D9482_hC9F4) + D_800D9486_hC9F4 * 2] == 0xFF || (D_800DB078_hC9F4[D_800DB021_hC9F4].b2D < 0x40 && D_800D9486_hC9F4 == 0 && D_800D9482_hC9F4 == 0 && D_800D9484_hC9F4 == 0)) {
                func_800BC6C4_hC9F4(0x18);
                break;
            }
            ok = 1;
            __asm__("" : "=r"(ok) : "0"(ok)); /* FAKE: keeps gcc from folding the test of ok */
            if (ok) {
                func_800C3188_hC9F4(4, 0);
                D_800D947A_hC9F4 = 2;
            }
            break;
        case 6:
            func_800C9E40_hC9F4();
            func_800C3188_hC9F4(4, 0);
            D_800D8F8C_hC9F4 = 0xFF;
            D_800DAF20_hC9F4.b103--;
            func_800C8580_hC9F4();
            D_800DAF20_hC9F4.h68 = 0xFF;
            func_800BC6C4_hC9F4(6);
            D_800D947A_hC9F4 = 0;
            func_800CC9AC_hC9F4();
            break;
        case 1:
            if (++D_800D9482_hC9F4 >= 2) {
                D_800D9482_hC9F4 = 0;
                if (++D_800D9484_hC9F4 >= 6) {
                    D_800D9484_hC9F4 = 5;
                    if ((D_800DAADE_hC9F4 - 11) / 2 >= D_800D9486_hC9F4 + 1) {
                        D_800D9486_hC9F4++;
                        if (D_800DDFC0_hC9F4 < D_800D9486_hC9F4) {
                            D_800D9486_hC9F4 = D_800DDFC0_hC9F4;
                        }
                    }
                }
            }
            break;
        case 3:
            if (--D_800D9482_hC9F4 < 0) {
                D_800D9482_hC9F4 = 1;
                if (--D_800D9484_hC9F4 < 0) {
                    D_800D9484_hC9F4 = 0;
                    if (--D_800D9486_hC9F4 < 0) {
                        D_800D9486_hC9F4 = 0;
                    }
                }
            }
            break;
        case 2:
            if (++D_800D9484_hC9F4 >= 6) {
                D_800D9484_hC9F4 = 5;
                if ((D_800DAADE_hC9F4 - 11) / 2 >= D_800D9486_hC9F4 + 1) {
                    D_800D9486_hC9F4++;
                    if (D_800DDFC0_hC9F4 < D_800D9486_hC9F4) {
                        D_800D9486_hC9F4 = D_800DDFC0_hC9F4;
                    }
                }
            }
            break;
        case 4:
            if (--D_800D9484_hC9F4 < 0) {
                D_800D9484_hC9F4 = 0;
                if (--D_800D9486_hC9F4 < 0) {
                    D_800D9486_hC9F4 = 0;
                }
            }
            break;
        }
        break;
    case 2:
        if (D_800DABDC_hC9F4) {
            break;
        }
        D_800D8F8C_hC9F4 = 0xFF;
        D_800DB078_hC9F4[D_800DAF20_hC9F4.b101].h1D4[D_800DDBA8_hC9F4] |= 1;
        if (D_8006B456_hC9F4 || D_8006B3F4_hC9F4) {
            D_800DB078_hC9F4[D_800DAF20_hC9F4.b101].h1D4[D_800DDBA8_hC9F4] &= ~1;
        }
        l = &D_800DA61C_hC9F4;
        D_800DA980_hC9F4.b2C = 0;
        D_800DA980_hC9F4.b4 = D_800DAF20_hC9F4.b101;
        c = D_800DDFB8_hC9F4[(D_800D9484_hC9F4 * 2 + D_800D9482_hC9F4) + D_800D9486_hC9F4 * 2];
        l->h2 = c;
        D_800DA980_hC9F4.h0 = c;
        if ((s16)(D_800D9482_hC9F4 | (D_800D9486_hC9F4 | D_800D9484_hC9F4))) {
            l->h2 = D_800D8700_hC9F4[c].h0;
            D_800DA980_hC9F4.h0 = c + 0x40;
        }
        if (D_800DB078_hC9F4[D_800DAF20_hC9F4.b101].b2D < 0x40) {
            l->h2 |= 0x8000;
        }
        if (D_800DAF20_hC9F4.b109) {
            func_800C8644_hC9F4(1, 0);
            D_800DAF20_hC9F4.b112 = 5;
        }
        D_800DAF20_hC9F4.b103++;
        func_800BC6C4_hC9F4(8);
        D_800D947A_hC9F4 = 0;
        func_800CC9AC_hC9F4();
        break;
    }
}

typedef struct { u8 p[0x20]; u8 k[4]; u16 h24[3]; u8 b2A, b2B, b2C, b2D; u8 p1[0x78]; u8 bA6; u8 p2[0x391]; } Cb_hD058;
typedef struct { u8 p[0x84]; u16 h84[0x28]; u8 bD4; u8 p1[0x2B]; } Bt_hD058;
extern Cb_hD058 D_800DB078_hD058[] asm("D_800DB078");
extern Bt_hD058 *D_800DDB30_hD058 asm("D_800DDB30");
extern u16 func_800BC54C_hD058(u8) asm("func_800BC54C");
/* If the acting fighter can steal, mark a's group as a target. */
void func_800CD058(u8 a, u8 *x) {
    s32 i = 0;
    u8 n = D_800DDB30_hD058->bD4;
    u8 r = D_800DB078_hD058[n].b2D == 0x1A;

    for (; i < 3; i++) {
        if (D_800DB078_hD058[n].h24[i] == 0xFC) {
            r = 1;
            break;
        }
    }
    if (r != 0 && !(D_800DB078_hD058[a].bA6 & 0x80)) {
        u32 b = D_800DB078_hD058[a].b2B;
        D_800DDB30_hD058->h84[(b >> 4) + 0x30] |= func_800BC54C_hD058(b & 0xF);
    }
}

void func_800CD160(void) {
}

s16 func_800CD168(s16 a0, u8 a1) {
    S800DB078 *t = D_800DB078;
    S800DB078 *e = &t[a1];
    s16 v = e->h16E + a0;
    if (v >= e->h1BC) {
        v = e->h1BC;
    }
    if (v < -1) {
        v = -1;
    }
    return v;
}

u8 func_800C6BA4(void);
void func_800C4968(void);
void func_800C6BDC_l(s32, s32) asm("func_800C6BDC");
void func_800C4DB0(void);
void func_800C4DE8(s32);
void func_800C5F0C(void);
void func_800C5964(void);
void func_800C6D9C(void);
void func_800CD1E0(void) {
    u8 r = 1;
    u8 v = func_800C6BA4();
    u8 *p = D_800DDC28.p;
    if (*(s16 *)(p + 0xE) & 0x8000) r = (v == 0);
    if ((*(u16 *)(p + 0xE) & 0x4000) && (D_800DDC28.w54 & 0x2000000)) {
        func_800C4968();
        r = 0;
        func_800C6BDC_l(0x80, 0);
    }
    if (r) {
        func_800C4DB0();
        func_800C4DE8(1);
        func_800C5F0C();
        func_800C5964();
        func_800C6D9C();
    }
}

void func_800C6CE4(void);
void func_800C4868(void);
void func_800CD29C(void) {
    S800DDD38 *t = D_800DDD38;
    S800DDC28 *c = &D_800DDC28;
    t[c->b6F].h10 = 0;
    if (!(*(u16 *)((u8 *)D_800DDC28.p + 0xE) & 1)) {
        c->b81 = func_800C6BA4();
    } else {
        func_800C6CE4();
    }
    func_800C4868();
}

u8 func_800C6D20_b(u32, s32) asm("func_800C6D20");
void func_800CD31C(void) {
    S800DDC28 *c;
    u8 v = func_800C6BA4();
    c = &D_800DDC28;
    c->b81 = v;
    if (!v) {
        c->b81 = func_800C6D20_b(func_80019690(0, 1) ? 0x40000 : 0x20000, 0);
    }
    D_800DDD38[D_800DDC97].h10 = 0;
    func_800C483C();
}

void func_800C6284(void);
void func_800C598C(void);
void func_800C6CE4(void);
void func_800C6528(s16);
void func_800C65B8(s16);
void func_800CD3A4(void) {
    if (*(s16 *)((u8 *)D_800DDC28.p + 0xE) == 0) {
        func_800C6284();
        func_800C598C();
        func_800C6CE4();
        func_800C6528(*(s16 *)((u8 *)D_800DDC28.p + 8));
    }
    func_800C65B8(*(s16 *)((u8 *)D_800DDC28.p + 0xC));
}

typedef struct { u8 p[0x146]; s16 h146; } Mo_hD418;
typedef struct { u8 p[0x16]; s16 h16; u8 p1[0x15]; u8 b2D, b2E; u8 p2[0x81]; s32 wB0; u8 p3[4]; s16 hB8; u8 p4[0xB2]; s16 h16C; u8 p5[0x22]; Mo_hD418 *w190; u8 p6[0xA]; s16 h19E; u8 p7[0x34]; u16 h1D4[0x132]; } Bt_hD418;
typedef struct { u8 p[0xE]; s16 hE; } H0_hD418;
typedef struct { H0_hD418 *w0; u8 p[0xC]; Bt_hD418 *w10; u8 p1[0x5A]; u8 b6E, b6F; } Ga_hD418;
typedef struct { u8 p[0x10]; s16 h10; s32 w14; u8 p1[0x18]; } Wk_hD418;
typedef struct { u8 p[0x83]; u8 b83; u8 p1[0x105]; u8 b189; } Nd_hD418;
typedef struct { Nd_hD418 *w0[0x1A1]; u8 b684[0x1AC]; u8 b830; } Ls_hD418;
typedef struct { u8 p[0x80]; u32 w80; } Ct_hD418;
extern Ga_hD418 D_800DDC28_hD418 asm("D_800DDC28");
extern Wk_hD418 D_800DDD38_hD418[] asm("D_800DDD38");
extern Bt_hD418 D_800DB078_hD418[] asm("D_800DB078");
extern u16 D_800DDBA8_hD418 asm("D_800DDBA8");
extern u8 D_800DB021_hD418 asm("D_800DB021");
extern u16 D_800D955C_hD418[] asm("D_800D955C");
extern s32 func_80019690_hD418(s32, s32) asm("func_80019690");
extern Ls_hD418 *D_800DDB30_hD418 asm("D_800DDB30");
extern Ct_hD418 *D_800DDB5C_hD418 asm("D_800DDB5C");
static __inline__ s32 tb_hD418(u16 t) { if (t & 0x8000) return 1; return 0; }
void func_800CD418(void) {
    s16 v;
    u16 t;
    s32 h;
    u32 i;

    D_800DDD38_hD418[D_800DDC28_hD418.b6F].h10 = 0;
    if (D_800DDC28_hD418.w0->hE == 0) {
        v = 15;
        if (D_800DDC28_hD418.b6E < 3) {
            t = D_800DB078_hD418[D_800DB021_hD418].h1D4[D_800DDBA8_hD418];
        h = tb_hD418(t);
        v = D_800D955C_hD418[((t & 0x700) >> 8) + h * 8];
        }
    } else {
        v = 100;
    }
    D_800DDC28_hD418.w10->hB8 = D_800DDC28_hD418.w10->h16 * v / 100;
    D_800DB078_hD418[D_800DDC28_hD418.b6F].h16C = D_800DDC28_hD418.w10->b2E + func_80019690_hD418(0, D_800DDC28_hD418.w10->b2E >> 2);
    D_800DB078_hD418[D_800DDC28_hD418.b6F].h19E = 0x46;
    D_800DB078_hD418[D_800DDC28_hD418.b6F].w190->h146 = 1;
    if (D_800DB078_hD418[D_800DDC28_hD418.b6F].b2D < 0x40) {
        D_800DDD38_hD418[D_800DDC28_hD418.b6F].w14 |= 0x1000;
    }
    D_800DDD38_hD418[D_800DDC28_hD418.b6F].w14 &= ~1;
    D_800DDD38_hD418[D_800DDC28_hD418.b6F].w14 |= 2;
    D_800DB078_hD418[D_800DDC28_hD418.b6F].wB0 &= ~0x80;
    if (D_800DDC28_hD418.b6E < 3) {
        D_800DDB30_hD418->b830 = 0;
    }
    for (i = 0; i < D_800DDB5C_hD418->w80; i++) {
        Nd_hD418 *q = D_800DDB30_hD418->w0[i];
        if (q->b83 == D_800DDC28_hD418.b6F) {
            if (q->b83 < 3) {
                q->b189 = 0;
            }
            D_800DDB30_hD418->b684[i] = i;
            break;
        }
    }
}

typedef struct { s16 pad[7]; s16 xE; u8 pad2[0x20]; } T75C_hD75C;
typedef struct { T75C_hD75C *x0; u8 pad[0x6A]; u8 x6E; u8 pad2[0x12]; u8 x81; } S75C_hD75C;
typedef struct { u8 pad[0x60]; u16 x60[0x11]; u8 x82; } U75C_hD75C;
extern S75C_hD75C D_800DDC28_hD75C asm("D_800DDC28");
extern T75C_hD75C D_800DDD38_hD75C[] asm("D_800DDD38");
extern u8 D_800DB00C_hD75C asm("D_800DB00C");
extern U75C_hD75C D_800DA9B8_hD75C asm("D_800DA9B8");
void func_800CD75C(void) {
    u16 i = 0;
    if (D_800DDC28_hD75C.x6E >= 3) {
        i = 1;
        D_800DDD38_hD75C[D_800DB00C_hD75C].xE = 0x18D;
    }
    if (D_800DA9B8_hD75C.x60[i] != D_800DDC28_hD75C.x0->xE) {
        D_800DA9B8_hD75C.x60[i] = D_800DDC28_hD75C.x0->xE;
        D_800DA9B8_hD75C.x82 = 2;
    } else {
        D_800DDC28_hD75C.x81 = 0;
    }
}

typedef struct { u8 p[0x10]; u16 h10; u8 p1[0x1E]; } Rk_hD7E4;
typedef struct { u8 p[0xE]; u16 hE; } Pq_hD7E4;
typedef struct { Pq_hD7E4 *w0; u8 p[0x7D]; u8 b81; } Gq_hD7E4;
typedef struct { u8 p[0xE6]; u8 bE6, bE7; } Zq_hD7E4;
typedef struct { u8 p[0x7C]; s16 h7C[2]; u8 b80; } Tq_hD7E4;
extern Rk_hD7E4 D_800DDD38_hD7E4[] asm("D_800DDD38");
extern Gq_hD7E4 D_800DDC28_hD7E4 asm("D_800DDC28");
extern u8 D_800DAAF8_hD7E4[] asm("D_800DAAF8");
extern Zq_hD7E4 D_800DAF20_hD7E4 asm("D_800DAF20");
extern Tq_hD7E4 D_800DA9B8_hD7E4 asm("D_800DA9B8");
void func_800CD7E4(void) {
    s32 i;
    s16 v;

    for (i = 8; i >= 0; i--) {
        D_800DDD38_hD7E4[i].h10 = 0;
    }
    v = D_800DDC28_hD7E4.w0->hE & 0xFC;
    if (v != 0) {
        u8 *p;

        v >>= 2;
        i = 0xB;
        p = &D_800DAAF8_hD7E4[i];
        D_800DAF20_hD7E4.bE7 = 1;
        D_800DAF20_hD7E4.bE6 = 0xD;
        for (; i >= 0; i--) {
            *p-- = v;
        }
    } else if (!(D_800DA9B8_hD7E4.b80 & 3)) {
        D_800DA9B8_hD7E4.b80 = D_800DDC28_hD7E4.w0->hE;
        D_800DA9B8_hD7E4.h7C[(D_800DDC28_hD7E4.w0->hE & 2) >> 1] = 0x14;
    } else {
        D_800DDC28_hD7E4.b81 = 0;
    }
}

void func_800C598C(void);
void func_800CD8B4(void) {
    u8 f = 1;
    u32 m;
    s32 i;
    u16 *q;
    S800DDC28 *c = &D_800DDC28;
    S800DDD38 *t = D_800DDD38;
    m = (*(u32 *)(D_800DDC28.p + 0x1C) & 0xFC0) >> 6;
    t[c->b6F].h10 = 0;
    if (*(s16 *)(D_800DDC28.p + 0xE) != 0) f = ((u8 *)&t[c->b6F])[0x15] >> 7;
    if (f) {
        if ((c->b81 = func_800C6BA4())) {
            q = (u16 *)(*(u8 **)((u8 *)c + 0x18) + 0x1C);
            for (i = 0; i < 6; i++, q++) {
                if (func_800BC5F4(m, i)) *q = *(u16 *)(D_800DDC28.p + 8);
            }
        } else {
            func_800C47C8();
        }
    }
    if (*(s16 *)(D_800DDC28.p + 0xC) != 0) {
        func_800C62B0();
        func_800C598C();
    }
}

typedef struct { u8 pad[8]; s16 x8; } A9FC_hD9FC;
typedef struct { u8 pad[0x16]; s16 x16; u8 pad2[0xA0]; s16 xB8; } B9FC_hD9FC;
typedef struct { A9FC_hD9FC *x0; u8 pad[0xC]; B9FC_hD9FC *x10; } S9FC_hD9FC;
extern S9FC_hD9FC D_800DDC28_hD9FC asm("D_800DDC28");
extern s32 func_800C4D08_hD9FC() asm("func_800C4D08");
extern void func_800C483C_hD9FC() asm("func_800C483C");
void func_800CD9FC(void) {
    if (func_800C4D08_hD9FC() != 0) {
        D_800DDC28_hD9FC.x10->x16 = D_800DDC28_hD9FC.x10->x16 * D_800DDC28_hD9FC.x0->x8 / 100;
        if (D_800DDC28_hD9FC.x10->x16 <= D_800DDC28_hD9FC.x10->xB8) {
            D_800DDC28_hD9FC.x10->xB8 = D_800DDC28_hD9FC.x10->x16;
        }
    }
    func_800C483C_hD9FC();
}

s32 func_800C4D08_i(void) asm("func_800C4D08");
s16 func_800CD168(s16, u8);
void func_800CDA94(void) {
    if (func_800C4D08_i()) {
        S800DB1E4 *s = &D_800DB1E4[D_800DDC28.b6F];
        s->h2 = func_800CD168(*(s16 *)((u8 *)D_800DDC28.p + 8), D_800DB021);
    }
    func_800C483C();
}

s32 func_800C4D08_i(void) asm("func_800C4D08");
u8 func_800C6D20_b(u32, s32) asm("func_800C6D20");
void func_800CDB04(void) {
    if (func_800C4D08_i()) {
        S800DDC28 *c = &D_800DDC28;
        u8 k;
        do {
            k = func_80019690(0, 0x1F);
        } while (!func_800BC5F4(0x8E8EA939, k));
        c->b81 = func_800C6D20_b(func_800BC5B4(k), 0);
    }
    func_800C483C();
}

s32 func_800C4D08_i(void) asm("func_800C4D08");
void func_800C483C(void);
void func_800CDB80(void) {
    if (func_800C4D08_i()) {
        S800DB1E4 *s = &D_800DB1E4[D_800DDC97];
        if (s->h32 >= 0) {
            s->h32 = 0;
        }
    }
    func_800C483C();
}

extern s16 D_800DB004;
extern u8 D_800DDCA9;
void func_800C47C8(void);
void func_800CDBEC(void) {
    s32 i, j;
    if (D_800DB004 >= 2) {
        for (i = 0; i < D_800DB004; i++) {
            for (j = 0; j < 10; j++) {
                D_800DB078[D_800DDC28.b6F].h1D4[i * 10 + j] &= 0xFFFE;
            }
        }
    } else {
        D_800DDCA9 = 0;
        func_800C47C8();
    }
}

extern u8 *D_800DDC34;
void func_800C6D20_a(u32, s32) asm("func_800C6D20");
s32 func_800C4D08_i(void) asm("func_800C4D08");
void func_800C483C(void);
void func_800CDCA0(void) {
    if (func_800C4D08_i()) {
        u32 s = *(u32 *)(D_800DDC34 + 0xB0) & 0xAA9EED39;
        func_800C6D20_a(s, 0);
        func_800C6C4C(s, 0, 1);
    }
    func_800C483C();
}

void func_800CD1E0(void);
void func_800CD3A4(void);
void func_800CDD00(void) {
    s32 c = D_800DDC97 >= 3;
    if (c) {
        func_800CD1E0();
    } else {
        func_800CD3A4();
    }
    D_800DDD38[D_800DDC96].h10 = 3;
}

s32 func_800C6BA4_i(void) asm("func_800C6BA4");
void func_800CDD6C(void) {
    if (!func_800C6BA4_i()) {
        func_800C4DB0();
        func_800C4DE8(1);
        func_800C5F0C();
        func_800C5964();
    } else {
        func_800C4968();
    }
}

extern u8 D_800DDC94;
void func_800C4A68(void);
void func_800C4D68(void);
void func_800C5D64(void);
void func_800C542C(void);
void func_800C6B9C(void);
void func_800C6D40(s32);
void func_800CDDC4(void) {
    func_800C4A68();
    if (!D_800DDC94) {
        func_800C4D68();
        func_800C4DE8(0);
        func_800C5D64();
        func_800C542C();
        func_800C6B9C();
        func_800C6D40(0);
    }
}

typedef struct { u8 p[0xE]; u16 hE, h10; u8 p0[2]; u32 w14; u8 p1[2]; u8 b1A; u8 p2[0xF]; u16 h2A; u8 p3[3]; u8 b2F; } Q3_hDE28;
typedef struct { u8 p[0x7E]; u16 h7E; } W7_hDE28;
typedef struct { u8 p[0xB0]; u32 wB0, wB4; s16 hB8, hBA; u8 p0[0x10]; u16 hCC[0x50]; u8 p1[0x24]; W7_hDE28 *w190; u8 p2[0x34]; u16 h1C8, h1CA, h1CC, h1CE, h1D0, h1D2; u16 h1D4[0x50]; u8 p3[0xE2]; u8 b356; u8 p4[0xE1]; } Pl_hDE28;
typedef struct { u8 p0[0x6B]; u8 b6B, b6C; u8 p1[9]; u8 b76; u8 p2[0x1B]; u16 h92; u8 p3[0x52]; u8 bE6, bE7, bE8, bE9, bEA, bEB, bEC; u8 p4[0x13]; u8 b100; u8 p6[2]; u8 b103; u8 p7[2]; s16 h106; u8 b108; u8 p5[0x17]; u16 h120; u8 b122; u8 p8[0xE]; u8 b131[3]; u8 p9[8]; u8 b13C; u8 pA[7]; u8 b144; s16 h146[3]; } Di_hDE28;
typedef struct { u8 p[3]; u8 b3; u8 p1[4]; s16 h8, hA, hC, hE; u8 p2[4]; u8 b14[4]; s32 w18; } Pa_hDE28;
typedef struct { u8 p[0x377]; u8 b377; } Pe_hDE28;
typedef struct { Pa_hDE28 *w0; s32 w4; Pe_hDE28 *w8; s32 wC, w10; Pa_hDE28 *w14; u8 p1[0xE]; s16 h26, h28, h2A; u8 p2[0x24]; u32 w50, w54; u8 p3[8]; s16 h60; u8 p4[4]; s16 h66, h68, h6A; u8 b6C, b6D, b6E, b6F, b70, b71, b72, b73; s16 h74, h76, h78, h7A, h7C, h7E; u8 p5[3]; u8 b83[3], b86, b87; u8 p6[0x18]; s16 hA0; } Dc_hDE28;
extern u16 D_800DDFCA_hDE28 asm("D_800DDFCA");
extern u8 D_800DDFC8_hDE28 asm("D_800DDFC8");
extern u8 D_800DDFC9_hDE28 asm("D_800DDFC8 + 1");
extern Dc_hDE28 D_800DDC28_hDE28 asm("D_800DDC28");
extern Di_hDE28 D_800DAF20_hDE28 asm("D_800DAF20");
extern Pl_hDE28 D_800DB078_hDE28[] asm("D_800DB078");
extern Q3_hDE28 D_800DDD38_hDE28[] asm("D_800DDD38");
extern u16 D_800DB040_hDE28 asm("D_800DB040");
extern void func_800CFA98_hDE28(s32) asm("func_800CFA98");
extern void func_800C4D68_hDE28() asm("func_800C4D68");
extern void func_800C4DE8_hDE28(s32) asm("func_800C4DE8");
extern void func_800C5D64_hDE28() asm("func_800C5D64");
extern void func_800C542C_hDE28() asm("func_800C542C");
extern void func_800C6B9C_hDE28() asm("func_800C6B9C");
extern void func_800C6D40_hDE28(s32) asm("func_800C6D40");
extern void func_800C52F8_hDE28() asm("func_800C52F8");
void func_800CDE28(void) {
    s32 i;
    u8 n;
    u8 f;

    D_800DDFCA_hDE28 = 0;
    D_800DDFC8_hDE28 = D_800DDC28_hDE28.b6E;
    D_800DDFC9_hDE28 = D_800DAF20_hDE28.h120;
    f = 1;
    if (D_800DDC28_hDE28.b83[0] == 0xFF) {
        f = 0;
        n = D_800DDC28_hDE28.b6E;
    }
    for (i = 0; i < D_800DDC28_hDE28.w0->hE; i++) {
        if (f) {
            n = D_800DDC28_hDE28.b83[i];
        }
        D_800DDC28_hDE28.b6E = n;
        D_800DAF20_hDE28.h120 = D_800DB078_hDE28[n].b356;
        func_800CFA98_hDE28(0);
        D_800DDC28_hDE28.h68 = D_800DDC28_hDE28.w0->h8;
        D_800DDC28_hDE28.b73 = 0;
        func_800C4D68_hDE28();
        func_800C4DE8_hDE28(0);
        func_800C5D64_hDE28();
        if (D_800DDC28_hDE28.h74 < D_800DDC28_hDE28.w0->hC) {
            D_800DDC28_hDE28.h74 = D_800DDC28_hDE28.w0->hC;
        }
        func_800C542C_hDE28();
        func_800C6B9C_hDE28();
        D_800DDFCA_hDE28 += D_800DDC28_hDE28.h66;
        func_800C6D40_hDE28(D_800DDC28_hDE28.w0->w18);
    }
    D_800DDD38_hDE28[D_800DDC28_hDE28.b6F].h2A = D_800DDC28_hDE28.h66 = D_800DDFCA_hDE28;
    func_800C52F8_hDE28();
    D_800DDC28_hDE28.b6E = D_800DDFC8_hDE28;
    D_800DB040_hDE28 = D_800DDFC9_hDE28;
}

void func_800CE01C(u16 *a0, u8 *a1, u8 a2, s16 a3) {
    s32 i;
    u8 f = 1;
    for (i = 0; i < a3; i++) {
        if (a0[i] == a2) {
            f = 0;
            if (++a1[i] >= 100) a1[i] = 99;
            break;
        }
    }
    if (f) {
        for (i = 0; i < a3; i++) {
            if (a0[i] == 0) {
                a0[i] = a2;
                a1[i] = 1;
                return;
            }
        }
    }
}

typedef struct { u8 pad0[0x84]; u8 b84[7]; u8 pad1[0xB]; u8 b96; u8 b97; } SA9B8;
extern SA9B8 D_800DA9B8;
extern u8 D_80071760[];
extern u16 D_800DAC18[];
extern u8 D_8006EBC1;
void func_800CE0E4(void) {
    s32 i;
    if (D_800DA9B8.b96 && !D_8006EBC1 && D_800DA9B8.b97) {
        i = 0;
        do {
            if (D_800DAC18[i] & 0x8000) func_800CE01C((u16 *)D_80071760, D_80071760 + 0x180, *(u8 *)&D_800DAC18[i], 0xC0);
            else func_800CE01C((u16 *)(D_80071760 - 0x480), D_80071760 - 0x480 + 0x300, *(u8 *)&D_800DAC18[i], 0x180);
            i++;
        } while (i < D_800DA9B8.b97);
    }
}

typedef struct { u8 p[0x14]; u16 h14; u8 p1[0x8A]; u16 hA0; u8 p2[3]; u8 bA5; u8 p3[0xF7]; u8 b19D; u8 p4[0x29A]; } Bt_hE1C0;
typedef struct { u8 p[0xE]; s16 hE; } Hx_hE1C0;
typedef struct { Hx_hE1C0 *w0; u8 p[0x6A]; u8 b6E, b6F; } Dc_hE1C0;
typedef struct { u8 p[0xED]; u8 bED; u8 p1[0x13]; u8 b101; u8 p2[0x43]; u8 b145; u8 p3[6]; s16 h14C; } Ga_hE1C0;
typedef struct { u16 h0, h2; u8 b4, b5, b6, b7; } Q8_hE1C0;
typedef struct { u8 p[0x10]; u16 h10; u8 p1[0x1E]; } Dd_hE1C0;
typedef struct { u8 p[0x96]; u8 b96, b97; } Gd_hE1C0;
extern Bt_hE1C0 D_800DB078_hE1C0[] asm("D_800DB078");
extern Dc_hE1C0 D_800DDC28_hE1C0 asm("D_800DDC28");
extern Ga_hE1C0 D_800DAF20_hE1C0 asm("D_800DAF20");
extern Q8_hE1C0 D_800DA648_hE1C0[] asm("D_800DA648");
extern Q8_hE1C0 *D_800DABD4_hE1C0 asm("D_800DABD4");
extern Dd_hE1C0 D_800DDD38_hE1C0[] asm("D_800DDD38");
extern Gd_hE1C0 D_800DA9B8_hE1C0 asm("D_800DA9B8");
extern u8 D_800DDD32_hE1C0 asm("D_800DDD32");
extern u8 D_800DDC97_hE1C0 asm("D_800DDC97");
extern u8 D_800DB065_hE1C0 asm("D_800DB065");
extern u16 D_800DAC18_hE1C0[] asm("D_800DAC18");
extern u8 D_800DA612_hE1C0[] asm("D_800DA612");
extern u8 D_800DB021_hE1C0 asm("D_800DB021");
extern u8 D_800DAA4E_hE1C0 asm("D_800DAA4E");
extern s32 D_8006EBB8_hE1C0 asm("D_8006EBB8");
extern u16 *func_80033974_hE1C0(s32, s32) asm("func_80033974");
extern u16 func_80019690_hE1C0(s32, s32) asm("func_80019690");
extern void func_8003D504_hE1C0(u16 *) asm("func_8003D504");
void func_800CE1C0(void) {
    u8 r1 = 0;
    u8 r2 = 0;
    s16 th = 0xA;
    u16 v;
    u16 *m, *p;
    u16 k;
    s32 k2;

    D_800DABD4_hE1C0 = &D_800DA648_hE1C0[D_800DDD32_hE1C0 & 0xF];
    if (D_800DB078_hE1C0[D_800DDC28_hE1C0.b6F].b19D != 0) {
        D_800DABD4_hE1C0->b4 = 3;
        r2 = 1;
    } else {
        if (D_800DAF20_hE1C0.h14C == 0) {
            D_800DAF20_hE1C0.b145 = D_800DB078_hE1C0[D_800DAF20_hE1C0.b101].bA5;
        }
        if (D_800DB078_hE1C0[D_800DDC28_hE1C0.b6E].h14 & 0x4000) {
            k = D_800DB078_hE1C0[D_800DDC28_hE1C0.b6F].h14 & 0x8000;
        } else {
            k = D_800DB078_hE1C0[D_800DDC28_hE1C0.b6F].h14 & 0x4000;
        }
        if (k) {
            r1 = 1;
        }
        if (r1) {
            D_800DAF20_hE1C0.b145 *= 2;
            if (D_800DDC28_hE1C0.w0->hE != 0) {
                D_800DAF20_hE1C0.b145 += D_800DB078_hE1C0[D_800DAF20_hE1C0.bED].bA5;
                th *= 2;
            }
        }
        m = func_80033974_hE1C0(D_8006EBB8_hE1C0, 1);
        p = (u16 *)((u16)(D_800DB078_hE1C0[D_800DDC97_hE1C0].hA0 * 4) * 2 + (s32)m);
        if ((p[2] | p[3]) == 0) {
            r2 = 1;
            D_800DABD4_hE1C0->b4 = 3;
        } else if (func_80019690_hE1C0(0, 0x64) < D_800DB065_hE1C0) {
            if ((u8)func_80019690_hE1C0(0, 0x63) < th) {
                v = p[3];
            } else {
                v = p[2];
            }
            D_800DB078_hE1C0[D_800DDC97_hE1C0].b19D = 1;
        } else {
            r2 = 1;
            D_800DABD4_hE1C0->b4 = 2;
        }
        func_8003D504_hE1C0(m);
    }
    if (r2) {
        D_800DDD38_hE1C0[1].h10 = 2;
        D_800DDD38_hE1C0[0].h10 = 2;
        D_800DDD38_hE1C0[2].h10 = 2;
        D_800DDD38_hE1C0[D_800DDC97_hE1C0].h10 = 2;
    } else {
        D_800DDD38_hE1C0[1].h10 = 0;
        D_800DDD38_hE1C0[0].h10 = 0;
        D_800DDD38_hE1C0[2].h10 = 0;
        D_800DDD38_hE1C0[D_800DDC97_hE1C0].h10 = 0;
        D_800DAC18_hE1C0[D_800DA9B8_hE1C0.b97] = v;
        D_800DABD4_hE1C0->h0 = k2 = v & 0x7FFF;
        D_800DA9B8_hE1C0.b97++;
        if (v & 0x8000) {
            D_800DABD4_hE1C0->h0 = k2 + 0x200;
            D_800DABD4_hE1C0->b4 = 1;
        } else {
            D_800DABD4_hE1C0->b4 = 0;
        }
        D_800DABD4_hE1C0->h2 = D_800DA612_hE1C0[D_800DB021_hE1C0];
        D_800DA9B8_hE1C0.b96 = 1;
    }
    D_800DABD4_hE1C0->b5 = 1;
    D_800DDD32_hE1C0++;
}

void func_800CE5EC(void) {
}

extern u8 D_800DDCA9;
void func_800C4DB0(void);
void func_800C4DE8(s32);
void func_800C6494(void);
void func_800C5964(void);
u8 func_800C6BA4(void);
void func_800C6D40(s32);
void func_800CE5F4(void) {
    func_800C4DB0();
    func_800C4DE8(1);
    func_800C6494();
    func_800C5964();
    D_800DDCA9 = func_800C6BA4();
    func_800C6D40(0);
}

typedef struct { u8 p0[0xB8]; s16 hB8; u8 p1[0x10E]; u16 h1C8; u8 p2[0x26E]; } B_hE644;
extern B_hE644 D_800DB078_hE644[] asm("D_800DB078");
typedef struct { u8 p[8]; s16 h8; u8 q[4]; s16 hE; } P_hE644;
typedef struct { P_hE644 *p; u8 q[0x6A]; u8 b6E, b6F; u8 r[0xC]; s16 h7C, h7E; u8 s; u8 b81; } S_hE644;
extern S_hE644 D_800DDC28_hE644 asm("D_800DDC28");
void func_800C50AC_hE644(s32) asm("func_800C50AC");
u8 func_800C6BA4_hE644(void) asm("func_800C6BA4");
void func_800CE644(void) {
    P_hE644 *p = D_800DDC28_hE644.p;
    s32 i;

    D_800DDC28_hE644.h7E = 0;
    if (p->hE == 0) {
        i = D_800DB078_hE644[D_800DDC28_hE644.b6F].hB8 * p->h8 / 100;
    } else {
        i = D_800DB078_hE644[D_800DDC28_hE644.b6E].hB8 * p->h8 / 100;
    }
    D_800DDC28_hE644.h7C = i;
    func_800C50AC_hE644(1);
    D_800DDC28_hE644.b81 = func_800C6BA4_hE644();
}

void func_800CE6FC(void) {
}

void func_800C4DE8(s32);
void func_800C5F0C(void);
void func_800C5ACC(void);
void func_800CE704(void) {
    func_800C4DB0();
    func_800C4DE8(1);
    func_800C5F0C();
    func_800C5ACC();
}

extern u8 D_800D8AB0[];
extern s32 D_800D957C[];
void func_800CE73C(void) {
    if (func_80019690(0, 0x63) < *(s16 *)((u8 *)D_800DDC28.p + 0xA)) {
        func_800C6BDC(D_800D957C[D_800D8AB0[(*(u8 **)((u8 *)&D_800DDC28 + 0x10))[1] >> 2] - 1], 0);
    } else {
        D_800DDC28.b81 = 0;
    }
}

extern u8 D_800DAAF8[];
void func_800C4DB0(void);
void func_800C4DE8(s32);
void func_800C5F0C(void);
void func_800C5964(void);
void func_800CE7C8(void) {
    s32 i;
    func_800C4DB0();
    func_800C4DE8(1);
    func_800C5F0C();
    func_800C5964();
    D_800DAF20.bE7 = 1;
    D_800DAF20.bE6 = 13;
    D_800DAF20.bE8 = 2;
    for (i = 0; i < 4; i++) {
        D_800DAAF8[i + 8] = ((u8 *)D_800DDC28.p)[0xE];
        D_800DAAF8[i + 4] = ((u8 *)D_800DDC28.p)[0xC];
        D_800DAAF8[i] = ((u8 *)D_800DDC28.p)[0xA];
    }
}

void func_800CE878(void) {
}

typedef struct { u8 p[0xE]; u16 hE, h10; u8 p0[2]; u32 w14; u8 p1[2]; u8 b1A; u8 p2[0xF]; u16 h2A; u8 p3[3]; u8 b2F; } Q3_hE880;
typedef struct { u8 p[3]; u8 b3; u8 p1[4]; s16 h8, hA, hC, hE; u8 p2[4]; u8 b14[4]; s32 w18; } Pa_hE880;
typedef struct { u8 p[0x377]; u8 b377; } Pe_hE880;
typedef struct { Pa_hE880 *w0; s32 w4; Pe_hE880 *w8; s32 wC, w10; Pa_hE880 *w14; u8 p1[0xE]; s16 h26, h28, h2A; u8 p2[0x24]; u32 w50, w54; u8 p3[8]; s16 h60; u8 p4[4]; s16 h66, h68, h6A; u8 b6C, b6D, b6E, b6F, b70, b71, b72, b73; s16 h74, h76, h78, h7A, h7C, h7E; u8 p5[3]; u8 b83[3], b86, b87; u8 p6[0x18]; s16 hA0; } Dc_hE880;
typedef struct { u16 h0[0x20]; u8 b40[0x20], b60[0x20]; u8 b80, b81, b82, b83; u8 p[0x105]; u8 b189, b18A, b18B; u8 p1[0x16]; u8 b1A2, b1A3, b1A4, b1A5, b1A6, b1A7; s32 w1A8; } Un_hE880;
typedef struct { Un_hE880 *p[0x20]; u8 *w80; u16 h84[0x300]; u8 b684[0x20]; s16 h6A4[0x20]; } Db_hE880;
typedef struct { s16 h0, h2; } H2_hE880;
extern void func_800CE880_hE880(void) asm("func_800CE880");
extern u8 D_800D9594_hE880 asm("D_800D9594");
extern u16 func_80019690_hE880(s32, s32) asm("func_80019690");
extern u8 D_800DDFCC_hE880 asm("D_800DDFCC");
extern Db_hE880 *D_800DDB30_hE880 asm("D_800DDB30");
extern H2_hE880 D_800D8700_hE880[] asm("D_800D8700");
extern volatile H2_hE880 D_800DA61C_hE880 asm("D_800DA61C");
extern Dc_hE880 D_800DDC28_hE880 asm("D_800DDC28");
extern Q3_hE880 D_800DDD38_hE880[] asm("D_800DDD38");
extern void func_800C4DB0_hE880() asm("func_800C4DB0");
extern void func_800C4DE8_hE880(s32) asm("func_800C4DE8");
extern void func_800C5F0C_hE880() asm("func_800C5F0C");
extern void func_800C5964_hE880() asm("func_800C5964");
extern u8 D_800DDCA9_hE880 asm("D_800DDCA9");
extern void func_800C47C8_hE880() asm("func_800C47C8");
/* Pick a random unlocked battle entry, then set it up. */
void func_800CE880_hE880(void) {
    u8 f = 0;
    s16 v;
    s32 n;

    switch (D_800D9594_hE880) {
    case 0:
        if (func_80019690_hE880(0, 0x10) != 0) {
            while (1) {
                D_800DDFCC_hE880 = func_80019690_hE880(0, 0xFF);
                n = D_800DDFCC_hE880;
                if ((D_800DDB30_hE880->h84[(D_800DDFCC_hE880 >> 4) + 0x30] >> (D_800DDFCC_hE880 & 0xF)) & 1) {
                    D_800DA61C_hE880.h2 = D_800D8700_hE880[n].h0;
                    break;
                }
            }
            D_800D9594_hE880 = 2;
            f = 1;
        } else {
            D_800D9594_hE880 = 1;
        }
        break;
    case 2:
        f = 1;
        break;
    }
    if (f) {
        v = (0x2710 - D_800D8700_hE880[D_800DDFCC_hE880].h0) / 200;
        if (v < 10) {
            v = 10;
        }
        D_800DDC28_hE880.h68 = v * 100;
        func_800C4DB0_hE880();
        func_800C4DE8_hE880(1);
        func_800C5F0C_hE880();
        func_800C5964_hE880();
        {
            s32 a = D_800DDC28_hE880.b6F, b = D_800DDC28_hE880.b6E;
            D_800DDD38_hE880[a].h10 = 0;
            D_800DDD38_hE880[b].h10 = 0;
        }
    } else {
        D_800DDCA9_hE880 = 0;
        func_800C47C8_hE880();
    }
}

void func_800CEA5C(void) {
    S800DDC28 *c;
    func_800CD1E0();
    c = &D_800DDC28;
    if (!(c->w54 & 0x10000)) {
        S800DDD38 *t = D_800DDD38;
        S800DB078 *u = D_800DB078;
        s32 a = c->b6E;
        s32 b = c->b6F;
        t[b].h2A = t[a].h2A = u[b].hB8 / 2;
    }
}

void func_800CEB04(void) {
    D_800DDD38[D_800DDC96].h12 = *(u16 *)(D_800DDB30 + 0xDE);
}

typedef struct { u8 b0, b1; u8 p[0x436]; } Pl_hEB38;
typedef struct { u8 p[0x1B]; u8 b1B; u8 p1[0x14]; } Q3_hEB38;
extern u8 func_800D54A4_hEB38(s32) asm("func_800D54A4");
extern u16 func_80019690_hEB38(s32, s32) asm("func_80019690");
extern s32 func_800BC54C_hEB38(u8) asm("func_800BC54C");
extern u8 D_800DB00C_hEB38 asm("D_800DB00C");
extern Pl_hEB38 D_800DB078_hEB38[] asm("D_800DB078");
extern Q3_hEB38 D_800DDD38_hEB38[] asm("D_800DDD38");
void func_800CEB38(void) {
    u8 a[6];
    u8 r = 0xFF;
    s32 i;
    u8 n;
    s32 t;

    for (i = 0; i < 6; i++) {
        a[i] = func_800D54A4_hEB38(1 << i);
    }
    for (i = 0; i < 6; i++) {
        if (a[i] == 3) {
            r = i;
        }
    }
    if (r == 0xFF) {
        for (i = 0; i < 6; i++) {
            if (a[i] == 2) {
                r = i;
            }
        }
        while (r == 0xFF) {
            i = func_80019690_hEB38(0, 5);
            if (a[i] != 0) {
                r = i;
            }
        }
    }
    t = func_800BC54C_hEB38(r);
    n = D_800DB00C_hEB38;
    D_800DB078_hEB38[n].b1 = (D_800DB078_hEB38[n].b1 & 3) | (t << 2);
    D_800DDD38_hEB38[n].b1B = D_800DB078_hEB38[n].b1;
}

void func_800C64C0(void);
void func_800C5CC4(void);
void func_800CECB4(void) {
    func_800C64C0();
    func_800C5CC4();
}

void func_800C4968(void);
void func_800CECDC(void) {
    func_800C4968();
    D_800DAF20.bEC = 0;
    D_800DAF20.bED = 4;
}

typedef struct { u8 pad[5]; u8 b5; u8 pad2[0x26]; } S2C;
extern u16 D_800D95AC[];
extern S2C *D_800DDEF0;
void func_800CED10(u8 a0) {
    s32 i;
    for (i = 0; i < 0x12; i++) {
        D_800DDEF0[D_800D95AC[i]].b5 = (D_800DDEF0[D_800D95AC[i]].b5 & 3) | (a0 & 0xFC);
    }
}

typedef struct { u8 pad[0x84]; u16 x84[8]; } PED70_hED70;
typedef struct { u8 x0; u8 lo : 2; u8 hi : 6; u8 pad[0x436]; } EED70_hED70;
extern PED70_hED70 *D_800DDB30_hED70 asm("D_800DDB30");
extern EED70_hED70 D_800DB078_hED70[] asm("D_800DB078");
extern u8 D_800DDC96_hED70 asm("D_800DDC96");
extern s32 func_800BC54C_hED70() asm("func_800BC54C");
void func_800CED70(void) {
    s32 m = 0;
    s32 i;
    s32 k;
    PED70_hED70 *p;
    i = m;
    p = D_800DDB30_hED70;
    for (; i < 6; i++) {
        if (p->x84[i + 2] >= m) {
            m = p->x84[i + 2];
            k = i;
        }
    }
    D_800DB078_hED70[D_800DDC96_hED70].hi = func_800BC54C_hED70((u8)k);
}

typedef struct { u8 p[0x7E]; u16 h7E; } W7_hEE10;
typedef struct { u8 p[0xB0]; u32 wB0, wB4; s16 hB8, hBA; u8 p0[0x10]; u16 hCC[0x50]; u8 p1[0x24]; W7_hEE10 *w190; u8 p2[0x34]; u16 h1C8, h1CA, h1CC, h1CE, h1D0, h1D2; u16 h1D4[0x50]; u8 p3[0xE2]; u8 b356; u8 p4[0xE1]; } Pl_hEE10;
typedef struct { u8 p[3]; u8 b3; u8 p1[4]; s16 h8, hA, hC, hE; u8 p2[4]; u8 b14[4]; s32 w18; } Pa_hEE10;
typedef struct { u8 p[0x377]; u8 b377; } Pe_hEE10;
typedef struct { Pa_hEE10 *w0; s32 w4; Pe_hEE10 *w8; s32 wC, w10; Pa_hEE10 *w14; u8 p1[0xE]; s16 h26, h28, h2A; u8 p2[0x24]; u32 w50, w54; u8 p3[8]; s16 h60; u8 p4[4]; s16 h66, h68, h6A; u8 b6C, b6D, b6E, b6F, b70, b71, b72, b73; s16 h74, h76, h78, h7A, h7C, h7E; u8 p5[3]; u8 b83[3], b86, b87; u8 p6[0x18]; s16 hA0; } Dc_hEE10;
extern void func_800CEE10_hEE10(s16) asm("func_800CEE10");
extern u16 D_800DA790_hEE10[][0x50] asm("D_800DA790");
extern Dc_hEE10 D_800DDC28_hEE10 asm("D_800DDC28");
extern u16 D_800D95AC_hEE10[] asm("D_800D95AC");
extern Pl_hEE10 D_800DB078_hEE10[] asm("D_800DB078");
void func_800CEE10_hEE10(s16 a) {
    D_800DA790_hEE10[D_800DDC28_hEE10.b6E][a * 10 + 7] = (D_800DA790_hEE10[D_800DDC28_hEE10.b6E][a * 10 + 7] & 0xFE00) | D_800D95AC_hEE10[(D_800DDC28_hEE10.w0->h8 - 0x2B) * 3 - (1 - a / 2)];
    D_800DB078_hEE10[D_800DDC28_hEE10.b6E].hCC[a * 10 + 7] = (D_800DB078_hEE10[D_800DDC28_hEE10.b6E].hCC[a * 10 + 7] & 0xFE00) | D_800D95AC_hEE10[(D_800DDC28_hEE10.w0->h8 - 0x2B) * 3 - (1 - a / 2)];
    D_800DB078_hEE10[D_800DDC28_hEE10.b6E].h1D4[a * 10 + 7] &= 0xFFFE;
}

typedef struct { u8 p[8]; s16 h8; } Sk_hEF34;
typedef struct { Sk_hEF34 *w0; u8 p[0x6A]; u8 b6E, b6F; } Dc_hEF34;
typedef struct { u8 b0, b1, b2, b3; u8 p[0x3C]; s16 h40[0x96]; u16 h16C; u8 p1[0x22]; s32 w190; u8 p2[0x2A4]; } Un_hEF34;
typedef struct { u8 b0, b1, b2, b3; u8 p[0x3C]; s16 h40[0x46]; } Ch_hEF34;
typedef struct { Ch_hEF34 c[1]; } Sa_hEF34;
typedef struct { u8 p[0x84]; u16 h84[8]; u8 p1[0x7A5]; u8 b839; } Dd_hEF34;
typedef struct { u16 h0; u8 p[2]; u8 b4; u8 p1[0x27]; u8 b2C; } Da_hEF34;
typedef struct { u16 h0, h2; } Dh_hEF34;
typedef struct { u8 p[0x36]; u16 h36; u8 p1[0x26]; u16 h5E; u8 p2[0x26]; u16 h86; u8 p3[0x18]; } De_hEF34;
typedef struct { u8 p[0x1B]; u8 b1B; u8 p1[0x13]; u8 b2F; u8 p2[0x13]; u8 b43; u8 p3[0xC]; } Df_hEF34;
extern void func_800CED70_hEF34(void) asm("func_800CED70");
extern Dd_hEF34 *D_800DDB30_hEF34 asm("D_800DDB30");
extern Un_hEF34 D_800DB078_hEF34[] asm("D_800DB078");
extern Dc_hEF34 D_800DDC28_hEF34 asm("D_800DDC28");
extern Da_hEF34 D_800DA980_hEF34 asm("D_800DA980");
extern Dh_hEF34 D_800DA61C_hEF34 asm("D_800DA61C");
extern u8 D_800D95D0_hEF34[] asm("D_800D95D0");
extern Sa_hEF34 D_8006EBC8_hEF34 asm("D_8006EBC8");
extern u8 D_800DA612_hEF34[] asm("D_800DA612");
extern u8 D_8006EBB0_hEF34[] asm("D_8006EBB0");
extern De_hEF34 D_800DA790_hEF34[] asm("D_800DA790");
extern void func_800CEE10_hEF34(s32) asm("func_800CEE10");
extern Df_hEF34 D_800DAD08_hEF34[] asm("D_800DAD08");
extern u16 D_800D95AC_hEF34[] asm("D_800D95AC");
extern u8 D_800DB021_hEF34 asm("D_800DB021");
extern u8 D_800DDFD1_hEF34 asm("D_800DDFD1");
extern void func_800CED10_hEF34(u8) asm("func_800CED10");
extern void func_800B21C8_hEF34(s32) asm("func_800B21C8");
void func_800CEF34(void) {
    s32 i;
    u8 a, b;
    s16 *q;

    func_800CED70_hEF34();
    for (i = 0; i < 6; i++) {
        D_800DDB30_hEF34->h84[i + 2] = 0;
    }
    D_800DB078_hEF34[D_800DDC28_hEF34.b6E].h16C = 0x15;
    b = D_800DDC28_hEF34.w0->h8;
    D_800DA980_hEF34.b4 = D_800DDC28_hEF34.b6E;
    D_800DA980_hEF34.b2C = b;
    D_800DA980_hEF34.h0 = D_800DA61C_hEF34.h2 = D_800DDC28_hEF34.w0->h8;
    D_800DA61C_hEF34.h2 |= 0x8000;
    D_800DDB30_hEF34->b839 = 0;
    D_8006EBC8_hEF34.c[D_800DA612_hEF34[D_800DDC28_hEF34.b6E]].b3 = D_800DB078_hEF34[D_800DDC28_hEF34.b6E].b3 = D_800D95D0_hEF34[D_800DDC28_hEF34.w0->h8 - 0x2B];
    D_8006EBB0_hEF34[D_800DDC28_hEF34.b6E] = D_800DDC28_hEF34.w0->h8;
    if (D_800DA790_hEF34[D_800DDC28_hEF34.b6E].h36 != 0) {
        func_800CEE10_hEF34(2);
    }
        q = &D_8006EBC8_hEF34.c[D_800DA612_hEF34[D_800DDC28_hEF34.b6E]].h40[D_800DAD08_hEF34[D_800DDC28_hEF34.b6E].b1B];
    *q = (*q & 0xC000) | D_800D95AC_hEF34[(D_800DDC28_hEF34.w0->h8 - 0x2B) * 3];
    q = &D_800DB078_hEF34[D_800DDC28_hEF34.b6E].h40[D_800DAD08_hEF34[D_800DDC28_hEF34.b6E].b1B];
    *q = (*q & 0xC000) | D_800D95AC_hEF34[(D_800DDC28_hEF34.w0->h8 - 0x2B) * 3];
    if (D_800DA790_hEF34[D_800DDC28_hEF34.b6E].h5E != 0) {
        func_800CEE10_hEF34(4);
    }
        q = &D_8006EBC8_hEF34.c[D_800DA612_hEF34[D_800DDC28_hEF34.b6E]].h40[D_800DAD08_hEF34[D_800DDC28_hEF34.b6E].b2F];
    *q = (*q & 0xC000) | D_800D95AC_hEF34[(D_800DDC28_hEF34.w0->h8 - 0x2B) * 3 + 1];
    q = &D_800DB078_hEF34[D_800DDC28_hEF34.b6E].h40[D_800DAD08_hEF34[D_800DDC28_hEF34.b6E].b2F];
    *q = (*q & 0xC000) | D_800D95AC_hEF34[(D_800DDC28_hEF34.w0->h8 - 0x2B) * 3 + 1];
    if (D_800DDC28_hEF34.w0->h8 >= 0x2E) {
        if (D_800DA790_hEF34[D_800DDC28_hEF34.b6E].h86 != 0) {
            func_800CEE10_hEF34(6);
        }
            q = &D_8006EBC8_hEF34.c[D_800DA612_hEF34[D_800DDC28_hEF34.b6E]].h40[D_800DAD08_hEF34[D_800DDC28_hEF34.b6E].b43];
    *q = (*q & 0xC000) | D_800D95AC_hEF34[(D_800DDC28_hEF34.w0->h8 - 0x2B) * 3 + 2];
    q = &D_800DB078_hEF34[D_800DDC28_hEF34.b6E].h40[D_800DAD08_hEF34[D_800DDC28_hEF34.b6E].b43];
    *q = (*q & 0xC000) | D_800D95AC_hEF34[(D_800DDC28_hEF34.w0->h8 - 0x2B) * 3 + 2];
    }
    if (D_800DB021_hEF34 == D_800DDC28_hEF34.b6E) {
        D_800DDFD1_hEF34 = 1;
    }
    func_800CED10_hEF34(D_800DB078_hEF34[D_800DDC28_hEF34.b6E].b1);
    func_800B21C8_hEF34(D_800DB078_hEF34[D_800DDC28_hEF34.b6E].w190);
}

typedef struct { u8 pad[0x176]; s16 h176; } S76698;
extern S76698 D_80076698;
typedef struct { u8 pad[0x16]; u8 b16; u8 pad2[0x19]; } SDD38b;
extern SDD38b D_800DDD38_b[] asm("D_800DDD38");
u16 func_80019690(s32, s32);
void func_800C64DC_l(s32) asm("func_800C64DC");
void func_800C6D40(s32);
void func_800C4DB0(void);
void func_800C4DE8(s32);
void func_800C5964(void);
void func_800CF4C0(void) {
    s32 r = 1;
    S76698 *g = &D_80076698;
    if (func_80019690(0, 15) < g->h176) {
        r = 2;
        g->h176 = 0;
    }
    D_800DDD38_b[D_800DDC28.b6E].b16 = D_800DDD38_b[D_800DDC28.b6F].b16 = r - 1;
    func_800C4DB0();
    func_800C4DE8(1);
    func_800C64DC_l(r);
    func_800C5964();
    func_800C6D40(0);
}

extern u8 D_800D95D6;
s32 func_800BC54C_i(u8) asm("func_800BC54C");
void func_800CF57C(void) {
    u8 ok = 1;
    s32 m;
    s32 i;
    u8 *p;
    do {
        m = func_800BC54C_i(func_80019690(0, 5));
        for (i = 0; i < 3; i++) {
            if (!((D_800DB078[i].b1 >> 2) & (s16)m)) {
                ok = 0;
                break;
            }
        }
    } while (ok);
    i = 11;
    p = D_800DAAF8 + i;
    D_800DAF20.bE7 = 1;
    D_800DAF20.bE6 = 0xD;
    for (; i >= 0; i--) *p-- = m;
    D_800D95D6 = 1;
    D_800DDD38[D_800DDC96].h2A = m * 4;
}

typedef struct { u8 p[0x6E]; u8 b6E, b6F; } Gx_hF67C;
typedef struct { u8 p[0xB8]; u16 hB8; u8 p1[0x37E]; } Pp_hF67C;
typedef struct { u8 p[0x2A]; u16 h2A; u8 p1[4]; } Bt_hF67C;
extern Gx_hF67C D_800DDC28_hF67C asm("D_800DDC28");
extern Pp_hF67C D_800DB078_hF67C[] asm("D_800DB078");
extern Bt_hF67C D_800DDD38_hF67C[] asm("D_800DDD38");
extern s16 func_80019690_hF67C(s32, s32) asm("func_80019690");
void func_800CF67C(void) {
    s16 a[3];
    s32 i;
    s16 v;

    a[2] = (s16)D_800DB078_hF67C[D_800DDC28_hF67C.b6F].hB8 / 100;
    a[1] = (s16)((s16)D_800DB078_hF67C[D_800DDC28_hF67C.b6F].hB8 % 100) / 10;
    a[0] = (s16)D_800DB078_hF67C[D_800DDC28_hF67C.b6F].hB8 % 10;
    for (i = 0; i < 3; i++) {
        s16 x = func_80019690_hF67C(0, 2);
        s16 t = a[x];
        s16 y = func_80019690_hF67C(0, 2);
        a[x] = a[y];
        a[y] = t;
    }
    v = a[0] + (a[2] * 100 + a[1] * 10);
    D_800DDD38_hF67C[D_800DDC28_hF67C.b6E].h2A = v;
    D_800DB078_hF67C[D_800DDC28_hF67C.b6E].hB8 = v * 2;
}

extern u16 D_8006EBBE;
void func_800CF8C0(void) {
    s32 i;
    D_800DB078[D_800DDC28.b6F].h19E = 70;
    if (D_8006EBBE == 0x1D8 && D_800DDC28.b6F < 3) {
        for (i = 0; i < 80; i++) {
            if (D_800DB078[D_800DDC28.b6F].hCC[i]) {
                D_800DB078[D_800DDC28.b6F].h1D4[i] &= 0xFFFE;
            }
        }
    }
}

void func_800D06A8(s32);
void func_800C47C8(void);
void func_800CF97C(void) {
    D_800DDC28.b6C = 1;
    D_800DAF20.b11B = 0;
    D_800DAF20.h14C = 0;
    func_800D06A8(1);
    D_800DDC28.b81 = 0;
    func_800C47C8();
}

void func_800CDE28(void);
void func_800CF9C8(void) {
    if ((D_800DDD38[D_800DDC28.b6E].w14 >> 15) & 1) {
        func_800CDE28();
    } else {
        D_800DDC28.b81 = 0;
        func_800C47C8();
    }
}

void bzero_(void *, s32) asm("bzero");
void func_800CFA34(void) {
    s32 i;
    u16 v = 0xFFFF;
    for (i = 8; i >= 0; i--) {
        D_800DDD38[i].h2A = v;
    }
    bzero_(&D_800DDC28, 0xA4);
    D_800DDC28.b85 = 0xFF;
    D_800DDC28.b84 = 0xFF;
    D_800DDC28.b83 = 0xFF;
}

typedef struct { u8 b0; u8 b[3]; } Tq_hFA98;
typedef struct { u8 b0, b1, b2, b3; u8 p[0xC]; s32 w10; u8 p2[8]; } It_hFA98;
typedef struct { u8 p0[4]; u16 h4, h6, h8, hA, hC, hE; s32 w10, w14, w18; u16 h1C, h1E, h20, h22, h24, h26; u8 p2[8]; } Sb_hFA98;
typedef struct { u8 b0, b1; u8 p1[2]; s32 w4, w8; u8 p2[0xC]; u8 b18, b19, b1A, b1B, b1C, b1D, b1E, b1F; u8 p3[0x88]; s32 wA8, wAC, wB0; u32 wB4; u8 p4[0x11C]; u16 h1D4[0xC0]; It_hFA98 it[5]; u8 x3E0[0x28]; Sb_hFA98 s408; } Cb_hFA98;
typedef struct { u8 p[5]; u8 b5; } Aa_hFA98;
typedef struct { Aa_hFA98 *w0; Cb_hFA98 *w4, *w8, *wC, *w10; Sb_hFA98 *w14, *w18; void *w1C, *w20; s16 h24, h26, h28, h2A, h2C; u8 b2E, b2F; s32 w30, w34, w38, w3C; u8 p1[8]; s32 w48; u32 w4C; s32 w50, w54, w58, w5C; s16 h60, h62; u8 p2[4]; u16 h68, h6A; u8 p3[2]; u8 b6E, b6F, b70, b71, b72, b73; u8 p4[0xC]; u8 b80; u8 p5[5]; u8 b86, b87, b88[7], b8F[7], b96[7], b9D, b9E, b9F; s16 hA0, hA2; } Dc_hFA98;
typedef struct { u8 p[0x10]; s16 h10, h12; u32 w14_0 : 15; u32 w14_f : 1; u32 w14_r : 16; u8 p2[0x18]; } Tt_hFA98;
typedef struct { u8 b0; u8 p[7]; } Bd_hFA98;
typedef struct { u8 p[0x101]; u8 b101; u8 p2[0x1C]; u8 b11E, b11F; } Ga_hFA98;
extern Dc_hFA98 D_800DDC28_hFA98 asm("D_800DDC28");
extern Cb_hFA98 D_800DB078_hFA98[] asm("D_800DB078");
extern Tt_hFA98 D_800DDD38_hFA98[] asm("D_800DDD38");
extern Bd_hFA98 D_800DDBD0_hFA98[] asm("D_800DDBD0");
extern u8 D_800D8AB0_hFA98[] asm("D_800D8AB0");
extern u8 D_800DB03E_hFA98 asm("D_800DB03E");
extern Tq_hFA98 D_800DA970_hFA98[] asm("D_800DA970");
extern Ga_hFA98 D_800DAF20_hFA98 asm("D_800DAF20");
extern u16 D_800DDBA8_hFA98 asm("D_800DDBA8");
extern u8 D_800DDC96_hFA98 asm("D_800DDC96");
void func_800CFA98(u8 a) {
    s32 i, c, n, d;
    s16 v;
    s16 k;
    Cb_hFA98 *r, *p;
    Sb_hFA98 *q;

    if (a) {
        u8 *z;
        Cb_hFA98 *r, *p;
        Sb_hFA98 *q;

        for (i = 6, z = (u8 *)&D_800DDC28_hFA98 + i; i >= 0; i--, z--) {
            z[0x8F] = 0;
        }
        r = D_800DDC28_hFA98.w8 = &D_800DB078_hFA98[D_800DDC28_hFA98.b6F];
        p = D_800DDC28_hFA98.w10 = &D_800DB078_hFA98[D_800DDC28_hFA98.b6F];
        q = D_800DDC28_hFA98.w18 = &D_800DB078_hFA98[D_800DDC28_hFA98.b6F].s408;
        D_800DDC28_hFA98.w20 = D_800DB078_hFA98[D_800DDC28_hFA98.b6F].x3E0;
        D_800DDC28_hFA98.w50 = p->wA8 | p->wB0;
        D_800DDC28_hFA98.w54 = p->wAC | p->wB4;
        D_800DDC28_hFA98.h26 = p->b19 + 1;
        v = q->h6 * q->h20;
        D_800DDC28_hFA98.h2A = v / 100;
        if ((s16)(v % 100)) {
            D_800DDC28_hFA98.h2A++;
        }
        D_800DDC28_hFA98.h28 = p->b1D + 1;
        v = q->hC * q->h26;
        D_800DDC28_hFA98.h2C = v / 100;
        if ((s16)(v % 100)) {
            D_800DDC28_hFA98.h2C++;
        }
        if (D_800DDC28_hFA98.w50 & 0x4008) {
            D_800DDC28_hFA98.h2A = D_800DDC28_hFA98.h2A * 300 / 400;
            if (D_800DDC28_hFA98.w50 & 8) {
                D_800DDC28_hFA98.h2C = D_800DDC28_hFA98.h2C * 300 / 400;
            }
        }
        v = q->h8 * q->h22;
        D_800DDC28_hFA98.h24 = v / 100;
        if ((s16)(v % 100)) {
            D_800DDC28_hFA98.h24++;
        }
        if (D_800DDD38_hFA98[D_800DDC28_hFA98.b6E].w14_f) {
            D_800DDC28_hFA98.h24 = D_800DDC28_hFA98.h24 * 125 / 100;
        }
        if (D_800DDC28_hFA98.w50 & 0x2000000) {
            D_800DDC28_hFA98.h24 /= 2;
        }
        if (D_800DDC28_hFA98.w50 & 0x4000) {
            D_800DDC28_hFA98.h24 = 0;
        }
        D_800DDC28_hFA98.b2F = p->b1;
        D_800DDC28_hFA98.w30 = q->w10;
        D_800DDC28_hFA98.w34 = q->w14;
        D_800DDC28_hFA98.w38 = p->w4;
        D_800DDC28_hFA98.w3C = p->w8;
        c = p->b1 >> 2;
        D_800DDC28_hFA98.b87 = D_800D8AB0_hFA98[c] - 1;
        D_800DDC28_hFA98.b8F[D_800DDC28_hFA98.b87] = 1;
        D_800DDC28_hFA98.b9E = 0;
        if (p->b1 & 2) {
            D_800DDC28_hFA98.b9E = p->b1 & 0xFC;
        }
        if (r->it[1].b3 & 2) {
            D_800DDC28_hFA98.b9E |= r->it[1].b3;
        }
        D_800DDC28_hFA98.w58 = q->w18;
        D_800DDC28_hFA98.b80 = p->b1E + D_800DDBD0_hFA98[D_800DDC28_hFA98.b6F].b0;
        D_800DDC28_hFA98.b70 = D_800DDC28_hFA98.b71 = 0;
        D_800DDC28_hFA98.h6A = 1000;
        return;
    }
    for (i = 0; i < 7; i++) {
        D_800DDC28_hFA98.b88[i] = 0;
        D_800DDC28_hFA98.b96[i] = 0;
    }
    r = D_800DDC28_hFA98.w4 = &D_800DB078_hFA98[D_800DDC28_hFA98.b6E];
    p = D_800DDC28_hFA98.wC = &D_800DB078_hFA98[D_800DDC28_hFA98.b6E];
    q = D_800DDC28_hFA98.w14 = &D_800DB078_hFA98[D_800DDC28_hFA98.b6E].s408;
    D_800DDC28_hFA98.w1C = D_800DB078_hFA98[D_800DDC28_hFA98.b6E].x3E0;
    D_800DDC28_hFA98.w48 = p->wA8 | p->wB0;
    D_800DDC28_hFA98.w4C = p->wAC | p->wB4;
    D_800DDC28_hFA98.h60 = p->b18 + 1;
    k = (D_800DDC28_hFA98.w4C >> 29) * 10 + 100;
    v = q->h4 * q->h1C;
    D_800DDC28_hFA98.hA0 = v / 100;
    if ((s16)(v % 100)) {
        D_800DDC28_hFA98.hA0++;
    }
    v = D_800DDC28_hFA98.hA0 * k;
    D_800DDC28_hFA98.hA0 = v / 100;
    if ((s16)(v % 100)) {
        D_800DDC28_hFA98.hA0++;
    }
    if (D_800DDD38_hFA98[D_800DDC28_hFA98.b6E].w14_f) {
        D_800DDC28_hFA98.hA0 *= 2;
    }
    D_800DDC28_hFA98.h62 = p->b1C + 1;
    v = q->hA * q->h24;
    D_800DDC28_hFA98.hA2 = v / 100;
    if ((s16)(v % 100)) {
        D_800DDC28_hFA98.hA2++;
    }
    if (D_800DDC28_hFA98.w48 & 0x10) {
        D_800DDC28_hFA98.hA0 = D_800DDC28_hFA98.hA0 * 300 / 400;
        D_800DDC28_hFA98.hA2 = D_800DDC28_hFA98.hA2 * 300 / 400;
    }
    D_800DDC28_hFA98.b2F = p->b1;
    c = p->b1 >> 2;
    D_800DDC28_hFA98.b88[D_800D8AB0_hFA98[c] - 1] = 1;
    if (D_800DB03E_hFA98 == 1) {
        c = D_800DDC28_hFA98.w0->b5 >> 2;
        if (c == 0x3F) {
            c = 0x21;
        }
    } else {
        c = D_800DDC28_hFA98.w4C & 0x3F;
        if (c == 0) {
            c = p->b1 >> 2;
        }
    }
    D_800DDC28_hFA98.b86 = D_800D8AB0_hFA98[c] - 1;
    for (i = 0; i < 3; i++) {
        D_800DDC28_hFA98.b88[D_800D8AB0_hFA98[c] - 1]++;
        D_800DDC28_hFA98.b96[D_800D8AB0_hFA98[D_800DA970_hFA98[i].b0] - 1]++;
    }
    D_800DDC28_hFA98.w5C = r->it[0].w10;
    for (i = 0; i < 3; i++) {
        if (r->it[i + 2].b1 & 0x10) {
            D_800DDC28_hFA98.w5C |= D_800DDC28_hFA98.w4->it[i + 2].w10;
        }
    }
    D_800DDC28_hFA98.b9D = p->b1E + D_800DDBD0_hFA98[D_800DDC28_hFA98.b6E].b0;
    D_800DDC28_hFA98.b73 = 0xE;
    if (D_800DAF20_hFA98.b11E == 1) {
        D_800DDC28_hFA98.h68 = 1000;
        if (D_800DDC28_hFA98.b6E < 3) {
            n = D_800DB078_hFA98[D_800DAF20_hFA98.b101].h1D4[D_800DDBA8_hFA98];
            c = (n & 0x700);
            if (c) {
                d = n & 0x8000 ? 0x7D : -0x7D;
                c = (u32)c >> 8;
                for (i = 0; i < c; i++) {
                    D_800DDC28_hFA98.h68 += d;
                }
            }
        }
    } else if (D_800DDC28_hFA98.b6E < 3) {
        switch (D_800DAF20_hFA98.b11F) {
        case 0:
            D_800DDC28_hFA98.h68 = 10;
            break;
        case 1:
            D_800DDC28_hFA98.h68 = 0x19;
            break;
        case 2:
            D_800DDC28_hFA98.h68 = 0x28;
            D_800DDC28_hFA98.b73 = 0xF;
            break;
        }
    } else {
        switch (D_800DAF20_hFA98.b11F) {
        case 0:
            D_800DDC28_hFA98.h68 = 10;
            break;
        case 1:
            D_800DDC28_hFA98.h68 = 0xC;
            break;
        case 2:
            D_800DDC28_hFA98.h68 = 0xF;
            D_800DDC28_hFA98.b73 = 0xF;
            break;
        }
    }
    D_800DDD38_hFA98[D_800DDC96_hFA98].h10 = 0xFF;
}

u16 func_800BC594(u16, u8);
extern u16 D_800DDF40;
void func_800D0508(void) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (func_800BC594(D_800DDF40, i)) {
            D_800DB078[i].w1B0 = D_800DB078[i].wA8 | D_800DB078[i].wB0;
            D_800DB078[i].w1B4 = D_800DB078[i].wAC | D_800DB078[i].wB4;
        }
    }
}

typedef struct { u8 p[0x84]; s32 x, y, z; } Kq_h058C;
typedef struct { u8 p[0x24]; Kq_h058C *w24; } Sb_h058C;
typedef struct { u8 b0, b1; u8 p[0x12]; u16 h14; u8 p1[0xA]; u16 h20; u8 p2[0xB]; u8 b2D; u8 p3[0x13E]; Sb_h058C s; u8 p4[0x1C]; s32 w1B0; u8 p5[4]; u8 b1B8; u8 p6[0x1B]; u16 h1D4[80]; u8 p7[0xE0]; u8 b354; u8 p8[0xDF]; u8 b434, b435, b436, b437; } S8_h058C;
typedef struct { u8 p[5]; u8 b5; u8 p1[0x26]; } It_h058C;
extern S8_h058C D_800DB078_h058C[] asm("D_800DB078");
extern u16 D_800DA790_h058C[][80] asm("D_800DA790");
extern It_h058C *D_800DDEF0_h058C asm("D_800DDEF0");
extern s32 D_800D95D8_h058C[] asm("D_800D95D8");
extern u8 D_800D8AB0_h058C[] asm("D_800D8AB0");
s32 func_800D058C(s32 c)
{
  u8 a = c;
  s32 i;
  s32 j;
  u8 new_var;
  for (i = 0; i < 8; i++)
  {
    for (j = 0; j < 10; j++)
    {
      if (D_800DA790_h058C[a][(i * 10) + j] != 0)
      {
        s32 v = D_800DA790_h058C[a][(i * 10) + j];
        It_h058C *e = &D_800DDEF0_h058C[v];
        new_var = e->b5 >> 2;
        if ((e->b5 >> 2) != 0x3F)
        {
          s32 t = new_var;
          if (D_800DB078_h058C[a].w1B0 & D_800D95D8_h058C[D_800D8AB0_h058C[t]])
          {
            D_800DB078_h058C[a].h1D4[(i * 10) + j] |= 0x80;
          }
          else
          {
            D_800DB078_h058C[a].h1D4[(i * 10) + j] &= 0xFF7F;
          }
        }
      }
    }

  }

}

typedef struct { u8 p[0x1B]; u8 b1B; u8 p1[0x194]; s32 w1B0, w1B4; u8 p2[0x250]; u8 b408[3]; u8 p3[0x1B]; s16 h426, h428, h42A; u8 p4[0xC]; } Un_h06A8;
typedef struct { u8 p[0xFA]; u8 bFA; u8 p1[6]; u8 b101; u8 p2[0x43]; u8 b145; s16 h146[2]; u8 b14A, b14B; s16 h14C; } Bs_h06A8;
extern void func_800D06A8_h06A8(u8) asm("func_800D06A8");
extern u16 D_800DDEF8_h06A8 asm("D_800DDEF8");
extern u8 D_800DDC94_h06A8 asm("D_800DDC94");
extern Bs_h06A8 D_800DAF20_h06A8 asm("D_800DAF20");
extern s16 D_800D8BC0_h06A8[] asm("D_800D8BC0");
extern s16 D_800DA61E_h06A8 asm("D_800DA61E");
extern Un_h06A8 D_800DB078_h06A8[] asm("D_800DB078");
extern s16 D_800D8BC8_h06A8[] asm("D_800D8BC8");
extern s16 D_800D8BD0_h06A8[] asm("D_800D8BD0");
void func_800D06A8_h06A8(u8 a) {
    s16 e[3];
    s32 i, j;
    u8 k = D_800DDC94_h06A8;

    if (D_800DDEF8_h06A8 & 0x7FFF) {
        return;
    }
    if (a != 0) {
        D_800DAF20_h06A8.h14C = 0;
    } else {
        if (k != 0) {
            return;
        }
        D_800DAF20_h06A8.h14C += D_800D8BC0_h06A8[D_800DA61E_h06A8];
    }
    for (i = 0; i < 3; i++) {
        e[i] = D_800DB078_h06A8[D_800DAF20_h06A8.b101].b408[i] * D_800DB078_h06A8[D_800DAF20_h06A8.b101].h426 / 100;
        if (e[i] >= 100) {
            e[i] = 99;
        }
        e[i] -= D_800DB078_h06A8[D_800DAF20_h06A8.bFA].b1B * D_800DB078_h06A8[D_800DAF20_h06A8.bFA].h42A / 100;
        if (e[i] < 0) {
            e[i] = 0;
        }
        for (j = 0; j < D_800DAF20_h06A8.h14C; j++) {
            e[i] += (D_800D8BC8_h06A8[i] - e[i]) * D_800D8BD0_h06A8[i] / 100;
            if (e[i] >= 100) {
                e[i] = 99;
            }
        }
        D_800DAF20_h06A8.h146[i] = e[i];
        if (D_800DB078_h06A8[D_800DAF20_h06A8.b101].w1B4 & 0x1000) {
            D_800DAF20_h06A8.h146[i] = 99;
        }
        if (D_800DB078_h06A8[D_800DAF20_h06A8.b101].w1B0 & 0x20000) {
            D_800DAF20_h06A8.h146[i] /= 2;
        }
    }
    D_800DAF20_h06A8.b145 = D_800DAF20_h06A8.b14A;
}

extern u16 D_800DA790_2[][80] asm("D_800DA790");
s16 func_800D09A0(u16 a0, u8 a1) {
    s32 i;
    s32 r;
    for (i = 0; i < 0x50; i++) {
        if (a0 == D_800DA790_2[a1][i]) {
            r = i / 10 + 1;
            break;
        }
    }
    return -r;
}

typedef struct { u8 pad[0x131]; u8 b131[3]; } T0A14;
extern T0A14 D_800DAF20_ta asm("D_800DAF20");
void func_800D0A14(u8 a0) {
    S800DB078 *base = D_800DB078;
    S800DB078 *e = &base[a0];
    if ((u16)e->h1CA == 0) D_800DDD38[a0].w14 |= 1;
    e->wB0 |= 0x80;
    if (a0 < 3) {
        D_800DDD38[a0].w14 &= ~0x200;
        e->wB0 &= 0x400480;
        e->wB4 &= 0x1FE00000;
        D_800DAF20_ta.b131[a0] = 0;
        if (D_800DDC97 == a0) D_800DDB30[0x830] = 1;
        D_800DDB30[a0 + 0x685] = 0xFF;
    }
}

typedef struct { s16 h; u8 p[0x436]; } B_h0B1C;
extern B_h0B1C D_800DB1E4_h0B1C[] asm("D_800DB1E4");
u16 func_800BC594_h0B1C(u16, u8) asm("func_800BC594");
extern u16 D_800DDF40_h0B1C asm("D_800DDF40");
/* Take n off each targeted party member's value, down to zero. */
void func_800D0B1C(s16 n) {
    s32 i;

    for (i = 3; i < 9; i++) {
        if (D_800DB1E4_h0B1C[i].h <= 0) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (func_800BC594_h0B1C(D_800DDF40_h0B1C, i) != 0) {
            D_800DB1E4_h0B1C[i].h -= n;
            if (D_800DB1E4_h0B1C[i].h < 0) {
                D_800DB1E4_h0B1C[i].h = 0;
            }
        }
    }
}

typedef struct { u8 p[0x6C]; u8 b6C; u8 p1[0x16]; u8 b83[3]; } Dc_h0BD8;
typedef struct { u8 p[0x92]; u16 h92; u8 p1[0x50]; u16 hE4; u8 p2[0x1B]; u8 b101; u8 p3[0x2F]; u8 b131[3]; } Da_h0BD8;
typedef struct { u8 p[0x146]; s16 h146; } Ob_h0BD8;
typedef struct { s16 h0, h2; u8 p[0x20]; Ob_h0BD8 *p24; u8 p1[0xA]; s16 h32; u8 p2[0x10]; s32 w44, w48; u8 p3[0x12]; u16 h5E; } Sb_h0BD8;
typedef struct { u8 p[0x1C]; s16 h1C[6]; } Sc_h0BD8;
typedef struct { u8 p[0x16]; s16 h16; u8 p1[7]; u8 b1F; u8 p2[0x88]; u32 wA8[4]; s16 hB8; u8 p3[0xB2]; Sb_h0BD8 s; u8 p4[0x214]; u8 b3E0[0x28]; Sc_h0BD8 q; u8 p5[8]; } Ch_h0BD8;
typedef struct { u8 p[0x14]; s32 w14; u8 p1[0x18]; } Dd_h0BD8;
typedef struct { u16 h0, h2, h4, h6; } Bd_h0BD8;
typedef struct { u8 p[0x7C]; s16 h7C[2]; u8 b80; } Gd_h0BD8;
extern Dc_h0BD8 D_800DDC28_h0BD8 asm("D_800DDC28");
extern Da_h0BD8 D_800DAF20_h0BD8 asm("D_800DAF20");
extern Ch_h0BD8 D_800DB078_h0BD8[] asm("D_800DB078");
extern Dd_h0BD8 D_800DDD38_h0BD8[] asm("D_800DDD38");
extern u16 D_800DDEF8_h0BD8[] asm("D_800DDEF8");
extern u8 D_8006B456_h0BD8 asm("D_8006B456");
extern u8 D_8006B3F4_h0BD8 asm("D_8006B3F4");
extern void func_800961A4_h0BD8(Ob_h0BD8 *, s32) asm("func_800961A4");
extern void func_800989A4_h0BD8(Ob_h0BD8 *, s32) asm("func_800989A4");
extern void func_8009B0D8_h0BD8(Ob_h0BD8 *, s32, s32) asm("func_8009B0D8");
extern s16 func_800D09A0_h0BD8(u16, u8) asm("func_800D09A0");
extern s16 func_800CD168_h0BD8(s16, u8) asm("func_800CD168");
extern u8 func_800C82AC_h0BD8(u8) asm("func_800C82AC");
extern Bd_h0BD8 D_800DDBD0_h0BD8[] asm("D_800DDBD0");
extern u16 D_800DDF40_h0BD8 asm("D_800DDF40");
extern u16 func_800BC594_h0BD8(u16, u8) asm("func_800BC594");
extern void func_800D0B1C_h0BD8(s16) asm("func_800D0B1C");
extern u32 func_800BC5B4_h0BD8(u8) asm("func_800BC5B4");
extern u32 func_800BC5D4_h0BD8(u8) asm("func_800BC5D4");
extern u32 D_800D8C4C_h0BD8[] asm("D_800D8C4C");
extern u8 D_800D8C0C_h0BD8[] asm("D_800D8C0C");
extern void func_800D0508_h0BD8(void) asm("func_800D0508");
extern Gd_h0BD8 D_800DA9B8_h0BD8 asm("D_800DA9B8");
extern u16 func_800BC54C_h0BD8(u8) asm("func_800BC54C");
u8 func_800D0BD8(void) {
    s32 w[2];
    s16 step;
    u8 ret;
    s32 i, j, k;
    s16 d, n;
    u8 b, flag;
    s16 f;
    s32 m;
    s16 c, v;
    Sb_h0BD8 *p;

    flag = 0;
    ret = 1;
    n = 0;
    b = D_800DDC28_h0BD8.b6C;
    p = &D_800DB078_h0BD8[D_800DAF20_h0BD8.b101].s;
    m = p->w48 & 0x20000;
    f = m == 0;
    switch (D_800DDEF8_h0BD8[0] & 0x7FFF) {
    case 0:
        n = d = step = D_800DDEF8_h0BD8[1] + 1;
        c = step * 10;
        if (m) {
            u8 x = D_800DB078_h0BD8[D_800DAF20_h0BD8.b101].b3E0[0x26];
            if (x < step) {
                c = (step - x) * 10;
                f = 1;
            }
        }
        if (p->w44 & 0x2000) {
            c = c * 500 / 400;
        }
        p->h32 -= c * f;
        if (p->h32 < 0) {
            p->h32 = 0;
        }
        break;
    case 1:
        step = 1;
        d = 7;
        n = ~D_800DAF20_h0BD8.hE4;
        if (D_800DDC28_h0BD8.b83[0] != 0xFF) {
            flag = 1;
            for (i = 0; i < 3; i++) {
                if (D_800DDC28_h0BD8.b83[i] != 0xFF) {
                    {
 s32 t = D_800DB078_h0BD8[D_800DDC28_h0BD8.b83[i]].s.w48;
 t &= 0x20000;
 j = t == 0;
}
                    D_800DB078_h0BD8[D_800DDC28_h0BD8.b83[i]].s.h32 -= j * 70;
                    if (D_8006B456_h0BD8 || D_8006B3F4_h0BD8) {
                        D_800DB078_h0BD8[D_800DDC28_h0BD8.b83[i]].s.h32 = 0x46;
                    }
                }
            }
        } else {
            p->h32 -= f * 70;
        }
        break;
    case 2:
        d = 1;
        step = 1;
        p->h32 += 10;
        if (p->h32 >= 0x46) {
            p->h32 = 0x46;
        }
        b = 1;
        break;
    default:
        step = 1;
        b = 1;
        break;
    }
    for (i = 0; i < 9; i++) {
        if ((D_800DB078_h0BD8[i].wA8[0] | D_800DB078_h0BD8[i].wA8[2]) & 1) {
            if (i < 3) {
                D_800DB078_h0BD8[i].hB8 -= d;
                if (D_800DB078_h0BD8[i].hB8 <= 0) {
                    D_800DB078_h0BD8[i].hB8 = 0;
                    D_800DB078_h0BD8[i].wA8[2] = (D_800DB078_h0BD8[i].wA8[2] | 0x80) & 0xFFFE;
                    D_800DB078_h0BD8[i].s.p24->h146 = 8;
                    D_800DDD38_h0BD8[i].w14 &= ~0x1000;
                    func_800961A4_h0BD8(D_800DB078_h0BD8[i].s.p24, 0x400);
                    func_800989A4_h0BD8(D_800DB078_h0BD8[i].s.p24, 2);
                    if (i != D_800DAF20_h0BD8.b101) {
                        func_8009B0D8_h0BD8(D_800DB078_h0BD8[i].s.p24, 1, 0);
                    }
                    D_800DB078_h0BD8[i].s.h32 = 0;
                    if (D_800DB078_h0BD8[i].s.h5E == 0) {
                        D_800DDD38_h0BD8[i].w14 |= 1;
                    }
                    D_800DB078_h0BD8[i].wA8[2] |= 0x80;
                    ret = 0;
                    D_800DAF20_h0BD8.b131[i] = 0;
                }
            } else {
                D_800DB078_h0BD8[i].hB8 -= d;
                if (D_800DB078_h0BD8[i].hB8 == 0) {
                    D_800DB078_h0BD8[i].hB8 = 1;
                }
            }
        }
        v = D_800DB078_h0BD8[i].hB8;
        if (v != 0 && ((D_800DB078_h0BD8[i].wA8[1] | D_800DB078_h0BD8[i].wA8[3]) & 0x80000)) {
            D_800DB078_h0BD8[i].hB8 = v + d;
            if (D_800DB078_h0BD8[i].hB8 > D_800DB078_h0BD8[i].h16) {
                D_800DB078_h0BD8[i].hB8 = D_800DB078_h0BD8[i].h16;
            }
        }
    }
    if (b == 0) {
        if (flag) {
            for (i = 0; i < 3; i++) {
                if (D_800DDC28_h0BD8.b83[i] != 0xFF) {
                    D_800DB078_h0BD8[D_800DDC28_h0BD8.b83[i]].s.h2 = func_800CD168_h0BD8(func_800D09A0_h0BD8(D_800DAF20_h0BD8.h92, D_800DDC28_h0BD8.b83[i]), D_800DDC28_h0BD8.b83[i]);
                }
            }
        } else {
            p->h2 = func_800CD168_h0BD8(n, D_800DAF20_h0BD8.b101);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i != D_800DAF20_h0BD8.b101 && i != D_800DDC28_h0BD8.b83[0] && i != D_800DDC28_h0BD8.b83[1] && i != D_800DDC28_h0BD8.b83[2] && func_800C82AC_h0BD8(i)) {
            p = &D_800DB078_h0BD8[i].s;
            {
            s16 e;
            e = D_800DB078_h0BD8[i].b1F + D_800DDBD0_h0BD8[i].h2;
            if (D_800DB078_h0BD8[i].s.w44 & 0x20) {
                e = e * 300 / 400;
            }
            p->h32 += e * step;
            }
            if (p->h32 > 0x46) {
                p->h32 = 0x46;
            }
        }
    }
    for (i = 3; i < 9; i++) {
        if (func_800BC594_h0BD8(D_800DDF40_h0BD8, i)) {
            p = &D_800DB078_h0BD8[i].s;
            p->h0 -= step;
            if (p->h0 < 0) {
                p->h0 = 0;
            }
        }
    }
    func_800D0B1C_h0BD8(step);
    w[0] = 0x20;
    w[1] = 0x12;
    for (i = 0; i < 9; i++) {
        if (func_800BC594_h0BD8(D_800DDF40_h0BD8, i)) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < w[j]; k++) {
                    u32 m = func_800BC5B4_h0BD8(k);
                    if ((m & D_800D8C4C_h0BD8[j]) && (m & D_800DB078_h0BD8[i].wA8[j + 2])) {
                        s16 v = D_800DB078_h0BD8[i].b3E0[D_800D8C0C_h0BD8[j * 32 + k]];
 v -= step;
                        if (v > 0) {
                            D_800DB078_h0BD8[i].b3E0[D_800D8C0C_h0BD8[j * 32 + k]] = v;
                        } else {
                            D_800DB078_h0BD8[i].b3E0[D_800D8C0C_h0BD8[j * 32 + k]] = 0;
                            D_800DB078_h0BD8[i].wA8[j + 2] &= func_800BC5D4_h0BD8(k);
                            if (j != 0) {
                                s16 *q = D_800DB078_h0BD8[i].q.h1C;
                                if (k >= 6 && k < 12) {
                                    q[k - 6] = 0x64;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    func_800D0508_h0BD8();
    for (i = 0; i < 2; i++) {
        if (func_800BC594_h0BD8(D_800DA9B8_h0BD8.b80, i)) {
            if (--D_800DA9B8_h0BD8.h7C[i] <= 0) {
                D_800DA9B8_h0BD8.b80 &= func_800BC54C_h0BD8(i);
            }
        }
    }
    return ret;
}

typedef struct { u8 p[0x16]; s16 h16; u8 p1[0xA0]; s16 hB8; u8 p2[0xE4]; u16 h19E; u8 p3[0x10]; s32 w1B0; u8 p4[0x284]; } Pp_h14EC;
typedef struct { u8 p[0x10]; s16 h10; u8 p1[0x18]; u16 h2A; u8 p2[4]; } Bt_h14EC;
typedef struct { s32 *w0; u8 p[0x6A]; u8 b6E; } Gx_h14EC;
extern Gx_h14EC D_800DDC28_h14EC asm("D_800DDC28");
extern u8 D_800DB03E_h14EC asm("D_800DB03E");
extern u16 D_8006EBBE_h14EC asm("D_8006EBBE");
extern u16 D_800DDFCE_h14EC asm("D_800DDFCE");
extern u8 D_800D95D6_h14EC asm("D_800D95D6");
extern Pp_h14EC D_800DB078_h14EC[] asm("D_800DB078");
extern Bt_h14EC D_800DDD38_h14EC[] asm("D_800DDD38");
extern u16 D_800DDF40_h14EC asm("D_800DDF40");
extern u16 func_800BC594_h14EC(u16, u8) asm("func_800BC594");
extern void func_800D0A14_h14EC(u8) asm("func_800D0A14");
extern u8 D_800DDC96_h14EC asm("D_800DDC96");
void func_800D14EC(void) {
    u8 k = 0;
    s32 i;

    if (D_800DDC28_h14EC.b6E >= 3 && D_800DB03E_h14EC == 1 && D_8006EBBE_h14EC != 0x1D9) {
        if (*D_800DDC28_h14EC.w0 & 0x40) {
            k = 2;
        } else if (D_800DDFCE_h14EC >= 0x96 && D_800DDFCE_h14EC < 0x12E) {
            k = 1;
        }
    }
    if (D_800D95D6_h14EC != 0) {
        D_800D95D6_h14EC = 0;
        return;
    }
    for (i = 0; i < 9; i++) {
        if (func_800BC594_h14EC(D_800DDF40_h14EC, i) != 0) {
            if (D_800DB078_h14EC[i].w1B0 & 0x80) {
                D_800DB078_h14EC[i].hB8 = 0;
                func_800D0A14_h14EC(i);
            } else if (D_800DDD38_h14EC[i].h2A != 0xFFFF) {
                if (k == 1) {
                    D_800DDD38_h14EC[i].h2A /= 2;
                } else if (k == 2) {
                    D_800DDD38_h14EC[i].h2A /= 4;
                }
                if (D_800DDD38_h14EC[i].h10 != 3) {
                    if (D_800DB078_h14EC[i].w1B0 & 0x40000) {
                        D_800DB078_h14EC[i].h19E -= 10;
                    }
                    D_800DB078_h14EC[i].hB8 -= D_800DDD38_h14EC[i].h2A;
                    if (D_800DB078_h14EC[i].hB8 <= 0) {
                        if (D_800DDC96_h14EC != i) {
                            D_800DB078_h14EC[i].hB8 = 0;
                            func_800D0A14_h14EC(i);
                        } else {
                            D_800DB078_h14EC[i].hB8 = 1;
                        }
                    }
                } else {
                    D_800DB078_h14EC[i].hB8 += D_800DDD38_h14EC[i].h2A;
                    if (D_800DB078_h14EC[i].hB8 >= D_800DB078_h14EC[i].h16) {
                        D_800DB078_h14EC[i].hB8 = D_800DB078_h14EC[i].h16;
                    }
                }
            }
        }
    }
}

typedef struct { u16 h0[0x20]; u8 b40[0x20]; u16 h60, h62; u8 b64[6], b6A[6]; u16 h70[9]; u8 b82; } Un_h1728;
typedef struct { u8 p[0x81]; u8 b81; u8 p0[0x10]; u16 h92; u8 p1[0x58]; u8 bEC; u8 p2[2]; u8 bEF; u8 p3[0x11]; u8 b101; } Di_h1728;
typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x12]; u16 h40[0x46]; u16 hCC[0x50]; u8 p2[0x2CC]; } Pl_h1728;
typedef struct { u16 h[0x50]; } Ra_h1728;
typedef struct { u16 h[0x66]; } Rc_h1728;
typedef struct { u8 p[0x86]; u16 h86; } Wb_h1728;
extern u8 func_800D1728_h1728(void) asm("func_800D1728");
extern Di_h1728 D_800DAF20_h1728 asm("D_800DAF20");
extern Un_h1728 D_800DA9B8_h1728 asm("D_800DA9B8");
extern u8 D_80071760_h1728[] asm("D_80071760");
extern struct { u8 v; } D_800DAA3A_h1728 asm("D_800DAA3A");
extern void func_800CE01C_h1728(u8 *, u8 *, u8, s16) asm("func_800CE01C");
extern s32 *D_800DDC28_h1728 asm("D_800DDC28");
extern u8 D_800D8AB0_h1728[] asm("D_800D8AB0");
extern u16 func_800BC56C_h1728(u8) asm("func_800BC56C");
extern u16 func_800BC54C_h1728(u8) asm("func_800BC54C");
extern Wb_h1728 *D_800DDB30_h1728 asm("D_800DDB30");
extern u16 D_800DDBA8_h1728 asm("D_800DDBA8");
extern Ra_h1728 D_800DA790_h1728[] asm("D_800DA790");
extern Pl_h1728 D_800DB078_h1728[] asm("D_800DB078");
extern Rc_h1728 D_8006EC08_h1728[] asm("D_8006EC08");
extern u8 D_800DA612_h1728[] asm("D_800DA612");
extern u8 D_800DAD08_h1728[] asm("D_800DAD08");
u8 func_800D1728_h1728(void) {
    u8 r = 0;
    u8 f = 1;
    u16 h = D_800DAF20_h1728.h92;
    u16 v;
    Rc_h1728 *c;
    u16 *q;
    s32 i;
    u8 k;

    if (D_800DAF20_h1728.bEC >= 3) {
        v = D_800DA9B8_h1728.h60;
        if (v == h) {
            for (i = 0; i < 0x20; i++) {
                if (D_800DA9B8_h1728.h0[i] == v) {
                    D_800DA9B8_h1728.b40[i]++;
                    if (D_800DA9B8_h1728.b40[i] >= 100) {
                        D_800DA9B8_h1728.b40[i] = 99;
                    }
                    r = 1;
                    f = 0;
                    break;
                }
            }
            if (f) {
                for (i = 0; i < 0x20; i++) {
                    if (D_800DA9B8_h1728.h0[i] == 0) {
                        D_800DA9B8_h1728.h0[i] = h;
                        D_800DA9B8_h1728.b40[i] = 1;
                        r = 1;
                        break;
                    }
                }
            }
            D_800DAA3A_h1728.v = 3;
            func_800CE01C_h1728(D_80071760_h1728, D_80071760_h1728 + 0x180, h, 0xC0);
            if (*D_800DDC28_h1728 & 0x40) D_800DDB30_h1728->h86 &= func_800BC56C_h1728(D_800D8AB0_h1728[D_800DAF20_h1728.b81] - 1);
        }
    } else {
        k = D_800DAF20_h1728.bEF - 3;
        if (D_800DA9B8_h1728.h62 == h) {
            i = k;
            D_800DA9B8_h1728.h70[i] = h;
            D_800DA9B8_h1728.b64[i] = D_800DAF20_h1728.b101;
            D_800DA9B8_h1728.b6A[i] = D_800DDBA8_h1728;
            D_800DA790_h1728[D_800DAF20_h1728.b101].h[D_800DDBA8_h1728] = 0;
            D_800DB078_h1728[D_800DAF20_h1728.b101].hCC[D_800DDBA8_h1728] = 0;
            D_800DA9B8_h1728.b82 = 4;
            c = &D_8006EC08_h1728[D_800DA612_h1728[D_800DAF20_h1728.b101]];
            q = &c->h[D_800DAD08_h1728[D_800DAF20_h1728.b101 * 0x50 + D_800DDBA8_h1728]];
            *q &= 0xC000;
            q = D_800DB078_h1728[D_800DAF20_h1728.b101].h40;
            q = &q[D_800DAD08_h1728[D_800DAF20_h1728.b101 * 0x50 + D_800DDBA8_h1728]];
            *q &= 0xC000;
            r = 1;
            if (D_800DB078_h1728[D_800DAF20_h1728.b101].b2D < 0x40 && (*D_800DDC28_h1728 & 0x40)) D_800DDB30_h1728->h86 |= func_800BC54C_h1728(D_800D8AB0_h1728[D_800DAF20_h1728.b81] - 1);
        }
    }
    return r;
}

typedef struct { u8 p0[0x6B]; u8 b6B, b6C; u8 p1[9]; u8 b76; u8 p2[0x1B]; u16 h92; u8 p3[0x52]; u8 bE6, bE7, bE8, bE9, bEA, bEB, bEC; u8 p4[0x19]; s16 h106; u8 b108; u8 p5[0x3B]; u8 b144; s16 h146[3]; } Di_h1AB0;
typedef struct { u8 p[0x14]; u8 b14[3]; } Pa_h1AB0;
typedef struct { Pa_h1AB0 *w0; u8 p[0x7F]; u8 b83[3]; } Pb_h1AB0;
typedef struct { u8 p[0xE]; u16 hE; u8 p1[0xA]; u8 b1A; u8 p2[0x14]; u8 b2F; } Q3_h1AB0;
typedef struct { u8 p[0x1D4]; u16 h1D4[0x132]; } Pl_h1AB0;
extern Pb_h1AB0 D_800DDC28_h1AB0 asm("D_800DDC28");
extern u8 D_800DA612_h1AB0[] asm("D_800DA612");
extern u8 D_800DDB60_h1AB0[] asm("D_800DDB60");
extern Di_h1AB0 D_800DAF20_h1AB0 asm("D_800DAF20");
extern u16 D_800DA790_h1AB0[][0x50] asm("D_800DA790");
extern Q3_h1AB0 D_800DDD38_h1AB0[] asm("D_800DDD38");
extern Pl_h1AB0 D_800DB078_h1AB0[] asm("D_800DB078");
void func_800D1AB0(u16 a) {
    s32 i, j, k;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            c = D_800DDC28_h1AB0.w0->b14[i];
            if (c != 0xFF && D_800DA612_h1AB0[j] == c) {
                D_800DDB60_h1AB0[i] = D_800DDC28_h1AB0.b83[i] = j;
                D_800DDD38_h1AB0[j].b1A = i;
                D_800DDD38_h1AB0[j].hE = D_800DDD38_h1AB0[D_800DAF20_h1AB0.bEC].hE;
                D_800DDD38_h1AB0[j].b2F = D_800DDD38_h1AB0[D_800DAF20_h1AB0.bEC].b2F;
                for (k = 0; k < 0x50; k++) {
                    if (D_800DA790_h1AB0[j][k] == a) {
                        D_800DB078_h1AB0[j].h1D4[k] |= 1;
                        break;
                    }
                }
            }
        }
    }
}

typedef struct { u8 p[0x17]; u8 b17; } Pq_h1C18;
typedef struct { Pq_h1C18 *w0; u8 p[0x7F]; u8 b83[8]; } Gq_h1C18;
typedef struct { u8 p[0x832]; u8 b832[8]; } Bt_h1C18;
typedef struct { u8 p[0xE]; u16 hE; u8 p1[0xA]; u8 b1A; u8 p2[0x14]; u8 b2F; } Rk_h1C18;
typedef struct { u8 p[0xEC]; u8 bEC; } Zq_h1C18;
extern Gq_h1C18 D_800DDC28_h1C18 asm("D_800DDC28");
extern Bt_h1C18 *D_800DDB30_h1C18 asm("D_800DDB30");
extern u8 D_800DDB60_h1C18[] asm("D_800DDB60");
extern Rk_h1C18 D_800DDD38_h1C18[] asm("D_800DDD38");
extern Zq_h1C18 D_800DAF20_h1C18 asm("D_800DAF20");
void func_800D1C18(void) {
    s32 i;

    for (i = 0; i < D_800DDC28_h1C18.w0->b17; i++) {
        u8 v = D_800DDB30_h1C18->b832[i];

        if (v != 0xFF) {
            u8 *q = &D_800DDB60_h1C18[i];

            D_800DDC28_h1C18.b83[i] = v;
            *q = v;
            D_800DDD38_h1C18[*q].b1A = i;
            D_800DDD38_h1C18[*q].hE = D_800DDD38_h1C18[D_800DAF20_h1C18.bEC].hE;
            D_800DDD38_h1C18[*q].b2F = D_800DDD38_h1C18[D_800DAF20_h1C18.bEC].b2F;
        }
    }
}

extern u8 D_800D8AB0[];
extern u8 D_800DA612[];
void func_800D1D20(u8 a0) {
    u16 k = D_800D8AB0[a0] - 1;
    u8 f = 0;
    if (a0) {
        s32 i;
        for (i = 0; i < 3; i++) {
            if (D_800DA612[i] == 0x2B) {
                f = 1;
                break;
            }
        }
        if (f && k < 6) {
            u8 *p = D_800DDB30 + (k + 2) * 2;
            if (++*(u16 *)(p + 0x84) > 0xFFFE) *(u16 *)(p + 0x84) = 0xFFFF;
        }
    }
}

extern u8 D_800DAE55;
extern u8 D_800DB03E;
extern u8 D_800DDC97;
extern u8 D_800D8AB0[];
void func_800D1DD0(void) {
    u8 r = 1;
    if (D_800DDC28.b6E < 3 && D_800DDC28.b6F >= 3 && D_800DAE55 != 0) {
        if (D_800DB03E == 1) {
            r = D_800D8AB0[((u8 *)D_800DDC28.p)[5] >> 2] != D_800DAE55;
        }
    } else {
        r = 0;
    }
    if (r) D_800DDD38[D_800DDC97].h2A = 0;
}

typedef void (*FnT)(void);
typedef struct { FnT f; } Fn_h1E88;
typedef struct { s32 w0; u8 b4, b5, b6, b7; u8 p[8]; u16 h10; u8 b12, b13, b14, b15, b16, b17; u8 p2[0x14]; } Aa_h1E88;
typedef struct { u8 p0[0x16]; s16 h16; u8 p3[0x90]; u32 wA8, wAC, wB0, wB4; s16 hB8; u8 p4[0xF6]; s32 w1B0, w1B4; u8 p5[0x280]; } Cb_h1E88;
typedef struct { Aa_h1E88 *w0; u8 p[0x69]; u8 b6D, b6E, b6F; u8 p2[0x11]; u8 b81, b82; } Dc_h1E88;
typedef struct { u8 p[0xE]; u16 hE, h10, h12; s32 w14; u8 p2[8]; s32 w20, w24; u8 p3[7]; u8 b2F; } Tt_h1E88;
typedef struct { u8 p[0x81]; u8 b81; u8 p1[0x6A]; u8 bEC, bED, bEE, bEF[11], bFA; u8 p2[0x1B]; s16 h116; u8 p3[6]; u8 b11E, b11F; u16 h120; u8 b122; u8 p4[0x1B]; s16 h13E; } Ga_h1E88;
typedef struct { u8 p[0xD6]; u16 hD6; u8 p2[0xA]; u16 hE2; u8 p3[0x754]; u8 b838; } Pp_h1E88;
typedef struct { u8 p[0x62]; u16 h62; u8 p1[0x1E]; u8 b82, b83, b84[8], b8C; u8 p2[7]; u8 b94; } Gb_h1E88;
typedef struct { s32 w0; u8 b4, b5, b6, b7; } Ev_h1E88;
extern Ga_h1E88 D_800DAF20_h1E88 asm("D_800DAF20");
extern u8 D_800D9428_h1E88 asm("D_800D9428");
extern void func_800CFA34_h1E88(void) asm("func_800CFA34");
extern Pp_h1E88 *D_800DDB30_h1E88 asm("D_800DDB30");
extern Tt_h1E88 D_800DDD38_h1E88[] asm("D_800DDD38");
extern Cb_h1E88 D_800DB078_h1E88[] asm("D_800DB078");
extern u16 D_800DDFCE_h1E88 asm("D_800DDFCE");
extern Dc_h1E88 D_800DDC28_h1E88 asm("D_800DDC28");
extern Aa_h1E88 *D_800DDEF0_h1E88 asm("D_800DDEF0");
extern u8 D_800D8AB0_h1E88[] asm("D_800D8AB0");
extern u8 func_800D1728_h1E88(void) asm("func_800D1728");
extern Gb_h1E88 D_800DA9B8_h1E88 asm("D_800DA9B8");
extern void func_800D1D20_h1E88(u8) asm("func_800D1D20");
extern void func_800D1AB0_h1E88(u16) asm("func_800D1AB0");
extern void func_800D1C18_h1E88(void) asm("func_800D1C18");
extern u8 D_800DA612_h1E88[] asm("D_800DA612");
extern u8 D_800DDFD0_h1E88 asm("D_800DDFD0");
extern void func_800CFA98_h1E88(u8) asm("func_800CFA98");
extern Fn_h1E88 D_800D948C_h1E88[] asm("D_800D948C");
extern void func_800D1DD0_h1E88(void) asm("func_800D1DD0");
extern void func_800D0508_h1E88(void) asm("func_800D0508");
extern void func_800D058C_h1E88(u8) asm("func_800D058C");
extern void func_800CD160_h1E88(void) asm("func_800CD160");
extern void func_800D14EC_h1E88(void) asm("func_800D14EC");
extern u8 D_800DDC97_h1E88 asm("D_800DDC97");
extern u8 D_800DDD32_h1E88 asm("D_800DDD32");
extern Ev_h1E88 *D_800DABD4_h1E88 asm("D_800DABD4");
extern Ev_h1E88 D_800DA648_h1E88[] asm("D_800DA648");
extern void func_800D06A8_h1E88(s32) asm("func_800D06A8");
extern void func_800D0BD8_h1E88(void) asm("func_800D0BD8");
extern void func_800D0B1C_h1E88(s32) asm("func_800D0B1C");
extern u8 D_800DA6EC_h1E88 asm("D_800DA6EC");
extern u8 D_800D9594_h1E88 asm("D_800D9594");
void func_800D1E88(void) {
    s32 e = 0;
    u8 d = 0;
    u8 r = 0;
    s32 i;

    D_800D9428_h1E88 = 0;
    if (D_800DAF20_h1E88.h13E) {
        D_800DAF20_h1E88.h13E = 0;
    }
    func_800CFA34_h1E88();
    D_800DDB30_h1E88->hE2 = 0;
    switch (D_800DAF20_h1E88.b11E) {
    case 0:
        i = D_800DAF20_h1E88.bEC;
        D_800DDD38_h1E88[i].w14 &= ~0x800;
        if ((D_800DB078_h1E88[i].wAC | D_800DB078_h1E88[i].wB4) & 0x3F) {
            D_800DDD38_h1E88[i].b2F = (D_800DB078_h1E88[i].wAC | D_800DB078_h1E88[i].wB4) & 0x3F;
            if ((D_800DB078_h1E88[i].wAC | D_800DB078_h1E88[i].wB4) & 0xE0000000) {
                D_800DDD38_h1E88[i].w14 |= 0x800;
            }
        }
        break;
    case 1: {
        u16 id;
        u8 c;
        s32 j;

        D_800DDFCE_h1E88 = D_800DAF20_h1E88.h120;
        D_800DDC28_h1E88.w0 = &D_800DDEF0_h1E88[D_800DAF20_h1E88.h120];
        id = D_800DAF20_h1E88.h120;
        if (id < 0x12E) {
            u32 m = (D_800DB078_h1E88[D_800DAF20_h1E88.bEC].wA8 | D_800DB078_h1E88[D_800DAF20_h1E88.bEC].wB0) >> 8;

            if ((m & 0x888888) && (D_800DDC28_h1E88.w0->w0 & 0x100)) {
                c = D_800D8AB0_h1E88[D_800DDC28_h1E88.w0->b5 >> 2];

                m >>= (c - 1) * 4;
                if (m & 8) {
                    e = c;
                }
            }
        }
        D_800DAF20_h1E88.h120 = D_800DDC28_h1E88.w0->b7;
        D_800DDD38_h1E88[D_800DAF20_h1E88.bEC].b2F = D_800DAF20_h1E88.b81 = D_800DDC28_h1E88.w0->b5 >> 2;
        D_800DDD38_h1E88[D_800DAF20_h1E88.bEC].hE = D_800DDC28_h1E88.w0->h10;
        if (D_800DAF20_h1E88.b81) {
            if (D_800DAF20_h1E88.b81 == 0x3F) {
                D_800DDB30_h1E88->hD6 = 6;
            } else {
                D_800DDB30_h1E88->hD6 = D_800D8AB0_h1E88[D_800DAF20_h1E88.b81] - 1;
            }
            if (D_800DDC28_h1E88.w0->w0 & 0x40) {
                D_800DDB30_h1E88->hE2 = D_800DAF20_h1E88.b81;
            }
            D_800DDC28_h1E88.b82 = func_800D1728_h1E88();
            if (D_800DDB30_h1E88->b838) {
                D_800DDC28_h1E88.b82 = 1;
                D_800DDB30_h1E88->b838 = 0;
                D_800DA9B8_h1E88.h62 = 0;
                D_800DA9B8_h1E88.b82 = 0;
            }
            if (D_800DDC28_h1E88.b82 == 0) {
                D_800DDD38_h1E88[D_800DAF20_h1E88.bEC].hE = D_800DDC28_h1E88.w0->h10;
            } else {
                j = D_800DDC28_h1E88.w0->b5 >> 2;
                if (D_800DDC28_h1E88.w0->w0 & 0x40) {
                    D_800DDD38_h1E88[D_800DAF20_h1E88.bEC].hE = D_800D8AB0_h1E88[j] + 0xCA;
                } else {
                    __asm__("" : "=r"(j) : "0"(j)); /* FAKE */
                    D_800DDD38_h1E88[D_800DAF20_h1E88.bEC].hE = D_800D8AB0_h1E88[(u8)j] + 0xC4;
                }
            }
        }
        func_800D1D20_h1E88(D_800DAF20_h1E88.b81);
        if (D_800DAF20_h1E88.bEC < 3) {
            if (D_800DDC28_h1E88.w0->b14 != 0xFF) {
                func_800D1AB0_h1E88(id);
            }
            if (D_800DA612_h1E88[D_800DAF20_h1E88.bEC] >= 0x2B && D_800DA612_h1E88[D_800DAF20_h1E88.bEC] < 0x31) {
                func_800D1D20_h1E88(D_800DAF20_h1E88.b81);
            }
        } else if (D_800DDC28_h1E88.w0->b17 != 0xFF) {
            func_800D1C18_h1E88();
        }
        if (D_800DDC28_h1E88.w0->b13) {
            d = D_800DDC28_h1E88.w0->b13;
        }
        if (!(D_800DDC28_h1E88.w0->w0 & 0x80)) {
            if (D_800DDFD0_h1E88) {
                u8 *z;

                for (i = 7, z = (u8 *)&D_800DA9B8_h1E88 + i; i >= 0; i--, z--) {
                    z[0x84] = 0;
                }
                D_800DDFD0_h1E88 = 0;
            }
            D_800DA9B8_h1E88.b94 = 1;
            D_800DA9B8_h1E88.b84[D_800DA9B8_h1E88.b8C] = D_800DDB30_h1E88->hD6 + 1;
            if (D_800DA9B8_h1E88.b8C == 7) {
                for (i = 0; i < 7; i++) {
                    D_800DA9B8_h1E88.b84[i] = D_800DA9B8_h1E88.b84[i + 1];
                }
            } else {
                D_800DA9B8_h1E88.b8C++;
            }
            if (D_800DDB30_h1E88->hD6 == 6) {
                D_800DA9B8_h1E88.b8C = 0;
                D_800DDFD0_h1E88 = 1;
            } else {
                D_800DDFD0_h1E88 = 0;
            }
        }
        break;
    }
    }
    if (e) {
        D_800DAF20_h1E88.h120 = 0x32;
        D_800DDD38_h1E88[D_800DAF20_h1E88.bEC].hE = e + 0xBE;
    }
    D_800DDC28_h1E88.b6E = D_800DAF20_h1E88.bEC;
    func_800CFA98_h1E88(0);
    for (D_800DDC28_h1E88.b6D = 0; D_800DAF20_h1E88.bEF[D_800DDC28_h1E88.b6D] != 0xFF; D_800DDC28_h1E88.b6D++) {
        D_800DDC28_h1E88.b6F = D_800DAF20_h1E88.bEF[D_800DDC28_h1E88.b6D];
        func_800CFA98_h1E88(1);
        if (D_800DDC28_h1E88.b82 == 0) {
            D_800DDC28_h1E88.b81 = 1;
            D_800D948C_h1E88[D_800DAF20_h1E88.h120].f();
            func_800D1DD0_h1E88();
            r |= D_800DDC28_h1E88.b81;
            func_800D0508_h1E88();
        }
        func_800D058C_h1E88(D_800DAF20_h1E88.bEF[D_800DDC28_h1E88.b6D]);
        func_800CD160_h1E88();
    }
    func_800D14EC_h1E88();
    func_800D0508_h1E88();
    if (D_800D9428_h1E88) {
        if (D_800DB078_h1E88[D_800DDC97_h1E88].hB8) {
            D_800DABD4_h1E88 = &D_800DA648_h1E88[D_800DDD32_h1E88 & 0xF];
            D_800DABD4_h1E88->b4 = 6;
            D_800DABD4_h1E88->b5 = 1;
            D_800DDD32_h1E88++;
        }
    } else if (d && r) {
        D_800DABD4_h1E88 = &D_800DA648_h1E88[D_800DDD32_h1E88 & 0xF];
        D_800DABD4_h1E88->b4 = d;
        D_800DABD4_h1E88->b5 = 1;
        D_800DDD32_h1E88++;
    }
    if (D_800DAF20_h1E88.bEC < 3) {
        if (!(D_800DB078_h1E88[D_800DAF20_h1E88.bEC].w1B0 & 0x100000)) {
            func_800D06A8_h1E88(0);
        }
        func_800D0BD8_h1E88();
        if (D_800DB078_h1E88[D_800DAF20_h1E88.bFA].hB8 == 0 || (D_800DB078_h1E88[D_800DAF20_h1E88.bFA].wB0 & 0x80)) {
            D_800DAF20_h1E88.h116 = -2;
        }
    } else {
        func_800D0B1C_h1E88(3);
    }
    if (D_800DAF20_h1E88.b122 == 0 && D_800DAF20_h1E88.bEF[0] >= 3 && D_800DAF20_h1E88.bEC < 3) {
        D_800DAF20_h1E88.b122 = 1;
    }
    for (i = 0; i < 9; i++) {
        D_800DDD38_h1E88[i].w14 &= 0x7FFFFFFF;
        D_800DDD38_h1E88[i].w20 = D_800DB078_h1E88[i].w1B0;
        D_800DDD38_h1E88[i].w24 = D_800DB078_h1E88[i].w1B4;
        if (!(D_800DB078_h1E88[i].h16 / 4 < D_800DB078_h1E88[i].hB8)) {
            D_800DDD38_h1E88[i].w14 |= 0x80000000;
        }
    }
    if (D_800DA6EC_h1E88 == 0) {
        D_800DA6EC_h1E88 = 1;
    }
    D_800D9594_h1E88 = 0;
}

extern u8 D_8007E9E8[];
extern u8 D_800DDEEE;
extern s32 D_800D95F4;
extern s16 D_800DAC28;
typedef struct { u8 pad[0x186]; u16 h186; u8 b188; } E27FC;
typedef struct { E27FC *e[54]; u16 hD8; u16 hDA; } L27FC;
typedef struct { u8 pad[0x80]; u32 n; } N27FC;
extern N27FC *D_800DDB5C_n asm("D_800DDB5C");

void func_800D27FC(void) {
    s32 n;
    s32 t;
    s32 i;
    u32 j;
    E27FC *e;

    n = 1;
    if (D_800DDEEE != 0) {
        if (*(u16 *)D_8007E9E8 & 2) {
            n = 2;
        }
    }
    t = D_800D95F4 == 0;
    D_800D95F4 = t;
    if (D_800DDEEE == 0 || !(*(u16 *)D_8007E9E8 & 1) || t != 0) {
        for (i = 0; i < n; i++) {
            if (D_800DAC28 != 0) {
                D_800DAC28--;
            }
            for (j = 0; j < D_800DDB5C_n->n; j++) {
                    e = ((L27FC *)D_800DDB30)->e[j];
                    if (e->b188 != 0) {
                        if ((s16)--e->h186 < 0) {
                            ((L27FC *)D_800DDB30)->e[j]->h186 = 0;
                        }
                    }
            }
            if (((L27FC *)D_800DDB30)->hD8 == 0xFFFF) {
                ((L27FC *)D_800DDB30)->hDA++;
            }
            ((L27FC *)D_800DDB30)->hD8++;
        }
    }
}

u16 func_800D294C(u8 *p) {
    s32 i;
    s32 j;
    u32 m;
    i = 0;
    m = 0xFF;
    for (; i < 0x20; i++) {
        if ((p + i)[0x40] < m) {
            j = i;
        }
    }
    p[0x80] = j;
    p[0x81] = (p + j)[0x60];
    return *(u16 *)(p + (j << 1));
}

typedef struct { u16 h0[0x20]; u8 b40[0x20], b60[0x20]; u8 b80, b81, b82, b83; u8 p[0x105]; u8 b189, b18A, b18B; u8 p1[0x16]; u8 b1A2, b1A3, b1A4, b1A5, b1A6, b1A7; s32 w1A8; } Un_h29A8;
typedef struct { Un_h29A8 *p[0x20]; u8 *w80; u16 h84[0x300]; u8 b684[0x20]; s16 h6A4[0x20]; } Db_h29A8;
extern void func_800D29A8_h29A8(u8 *, u8, u8, u8) asm("func_800D29A8");
extern Db_h29A8 *D_800DDB30_h29A8 asm("D_800DDB30");
void func_800D29A8_h29A8(u8 *s, u8 n, u8 m, u8 k) {
    s32 i;
    s16 v;

    for (i = 0; i < n; i++) {
        switch (k) {
        case 0:
            if ((m << i) & 0x80) {
                D_800DDB30_h29A8->h6A4[i] = s[i * 2 + 1] + (s[i * 2 + 2] << 8);
            } else {
                D_800DDB30_h29A8->h6A4[i] = *(u16 *)((u8 *)D_800DDB30_h29A8 + (((s[i * 2 + 2] << 8) | s[i * 2 + 1]) & 0xFFFE) + 0x84);
            }
            break;
        case 1:
            v = s[i * 2 + 1] + (s[i * 2 + 2] << 8);
            if (v & 0x8000) {
                D_800DDB30_h29A8->h6A4[i] = v & 0x7FFF;
            } else {
                D_800DDB30_h29A8->h6A4[i] = D_800DDB30_h29A8->h84[v / 2];
            }
            break;
        case 2:
            D_800DDB30_h29A8->h6A4[0] = s[1];
            v = s[i * 2 + 2] + (s[i * 2 + 3] << 8);
            if (v & 0x8000) {
                D_800DDB30_h29A8->h6A4[i + 1] = v & 0x7FFF;
            } else {
                D_800DDB30_h29A8->h6A4[i + 1] = D_800DDB30_h29A8->h84[v / 2];
            }
            break;
        case 3:
            D_800DDB30_h29A8->h6A4[0] = s[1];
            if ((m << i) & 0x80) {
                D_800DDB30_h29A8->h6A4[i + 1] = s[i * 2 + 2] + (s[i * 2 + 3] << 8);
            } else {
                D_800DDB30_h29A8->h6A4[i + 1] = *(u16 *)((u8 *)D_800DDB30_h29A8 + (((s[i * 2 + 3] << 8) | s[i * 2 + 2]) & 0xFFFE) + 0x84);
            }
            break;
        }
    }
}

u16 func_800BC594(u16, u8);
u8 func_800D2B78_d(s16, s16, s32) asm("func_800D2B78");
u8 func_800D2B78_d(s16 a, s16 b, s32 op) {
    u8 r = 0;
    switch (op & 0xF) {
    case 0: if (a == b) r = 1; break;
    case 1: if (a != b) r = 1; break;
    case 2: if (a > b) r = 1; break;
    case 3: if (a < b) r = 1; break;
    case 4: if (a >= b) r = 1; break;
    case 5: if (a <= b) r = 1; break;
    case 6: if ((s16)(a & b)) r = 1; break;
    case 7: if (a != b) r = 1; break;
    case 8: if ((s16)(a | b)) r = 1; break;
    case 9: if (func_800BC594(a, b)) r = 1; break;
    case 10: if (!func_800BC594(a, b)) r = 1; break;
    }
    return r;
}
/* zero word that pads the jump table above to 8 bytes in the original rodata */
const s32 D_800D2B78_pad = 0;

u16 func_800D2CEC(u8 *p) {
    s32 i;
    for (i = 1; i < 0x20; i++) {
        if ((p + i)[0x40] == 0xFF) {
            break;
        }
    }
    return i;
}

extern u8 D_800D9624[];
u8 func_800D2D20(s32 a0, u8 *a1) {
    return D_800D9624[*a1];
}

typedef struct { u16 a[0x20]; u8 b[0x20]; u8 c[0x20]; u8 x80, x81, x82, x83; u16 x84[0x20][4]; u8 x184; } P2D3C_h2D3C;
typedef struct { P2D3C_h2D3C *a[2]; } R2D3C_h2D3C;
typedef struct { u8 pad[6]; u16 h; u8 pad2[0x38]; } Q2D3C_h2D3C;
typedef struct { u8 pad[0x80]; Q2D3C_h2D3C e[2]; } T2D3C_h2D3C;
extern R2D3C_h2D3C *D_800DDB30_h2D3C asm("D_800DDB30");
extern T2D3C_h2D3C *D_800DDB5C_h2D3C asm("D_800DDB5C");
s32 func_800D2D3C(s32 a0) {
    P2D3C_h2D3C *p = D_800DDB30_h2D3C->a[a0];
    p->c[p->x80] = 0xFF;
    p->b[p->x80] = 0xFF;
    p->a[p->x80] = 0xFFFF;
    p->c[0] = 1;
    p->b[0] = 7;
    p->x80 = 0;
    p->a[0] = D_800DDB5C_h2D3C->e[a0].h;
    p->x82 = 0xFF;
    return 0;
}

s32 func_800D2DC0(s32 arg0, u8 *arg1) {
    arg0 = *(s32 *)(D_800DDB30 + (arg0 << 2));      /* arg0 reused as the record pointer */
    arg0 += ((u8 *)arg0)[0x80] << 1;
    *(u16 *)arg0 = arg1[1] + (arg1[2] << 8);
    return 0;
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D2B78(s32, s32, s32);
u8 func_800D2E04(s32 a0, u8 *a1) {
    u8 *e;
    s32 k;
    a0 <<= 2;
    e = *(u8 **)(D_800DDB30 + a0);
    func_800D29A8(a1, 2, a1[5], 0);
    if (func_800D2B78(*(s16 *)(D_800DDB30 + 0x6A4), *(s16 *)(D_800DDB30 + 0x6A6), a1[5])) {
        return D_800D9624[a1[0]];
    }
    k = e[0x80] << 1;
    *(u16 *)(e + k) = a1[6] + (a1[7] << 8);
    return 0;
}

typedef struct { u16 a[0x20]; u8 b[0x20]; u8 c[0x20]; u8 x80, x81, x82, x83; u16 x84[0x20][4]; u8 x184; } P2EB8_h2EB8;
typedef struct { P2EB8_h2EB8 *a[2]; } R2EB8_h2EB8;
extern R2EB8_h2EB8 *D_800DDB30_h2EB8 asm("D_800DDB30");
extern u8 D_800D9624_h2EB8[] asm("D_800D9624");
s32 func_800D2EB8(s32 a0, u8 *a1) {
    P2EB8_h2EB8 *p = D_800DDB30_h2EB8->a[a0];
    p->x84[p->x80][p->x184] = p->a[p->x80] + D_800D9624_h2EB8[a1[0]];
    p->a[p->x80] = a1[1] + (a1[2] << 8);
    p->x184++;
    return 0;
}

void func_800D2F44(void) {
}

void func_800D2F4C(void) {
}

void func_800D2F54(void) {
}

s32 func_800D2F5C(s32 arg0)
{
  int new_var3;
  u8 temp_v1;
  u16 new_var;
  unsigned long new_var2;
  u8 *temp_a0;
  new_var3 = arg0 * 4;
  temp_a0 = *(u8 **)(D_800DDB30 + new_var3);
  temp_v1 = *((u8 *) (temp_a0 + 0x80));
  new_var2 = temp_v1 * 2;
  *(u16 *)(temp_a0 + new_var2) = (new_var = *((u16 *) (((u8 *) (temp_a0 - (-((((*((u8 *) (temp_a0 + 0x184))) - 1) * 2) + (temp_v1 * 8))))) + 0x84)));
  *((u8 *) (temp_a0 + 0x184)) = (u8) ((*((u8 *) (temp_a0 + 0x184))) - 1);
  return 0;
}

void func_800D29A8(u8 *, s32, s32, s32);
u16 func_800BC594(u16, u8);
extern u16 D_800DDF40;
extern s32 D_800DDFD8;
s32 func_800D2FB8(s32 a0, u8 *a1) {
    s32 k;
    func_800D29A8(a1, 1, 0, 1);
    k = D_800DDB30[0x6A4] + 0x20;
    if (func_800BC594(D_800DDF40, k)) {
        (*(u8 **)(D_800DDB30 + (a0 << 2)))[0x83] = k;
        return 3;
    }
    (*(u8 **)(D_800DDB30 + (a0 << 2)))[0x83] = 9;
    (D_800DDB30 + D_800DDFD8)[0x684] = 0xFF;
    return 0x7FFF;
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D3078(s32 a0, u8 *a1) {
    u8 *b;
    func_800D29A8(a1, 2, a1[5], 0);
    b = D_800DDB30;
    *(u16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = *(u16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

u8 func_800D30E8(s32 a0, u8 *a1) {
    u8 *b = D_800DDB30;
    *(s16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = 1;
    return D_800D9624[a1[0]];
}

u8 func_800D312C(s32 a0, u8 *a1) {
    u8 *b = D_800DDB30;
    *(s16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = 0;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D316C(s32 a0, u8 *a1) {
    u8 *b;
    u16 *p;
    func_800D29A8(a1, 2, a1[5], 0);
    b = D_800DDB30;
    p = (u16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84);
    *p += *(u16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D31E8(s32 a0, u8 *a1) {
    u8 *b;
    u16 *p;
    func_800D29A8(a1, 2, a1[5], 0);
    b = D_800DDB30;
    p = (u16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84);
    *p -= *(u16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D3264(s32 a0, u8 *a1) {
    u16 v;
    func_800D29A8(a1, 2, a1[5], 0);
    v = func_800BC54C(D_800DDB30[0x6A6]);
    *(u16 *)(D_800DDB30 + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) |= v;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u16 func_800BC56C(u8);
u8 func_800D32F8(s32 a0, u8 *a1) {
    u16 v;
    func_800D29A8(a1, 2, a1[5], 0);
    v = func_800BC56C(D_800DDB30[0x6A6]);
    *(u16 *)(D_800DDB30 + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) &= v;
    return D_800D9624[a1[0]];
}

u8 func_800D338C(s32 a0, u8 *a1) {
    u8 *b = D_800DDB30;
    *(u16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) += 1;
    return D_800D9624[a1[0]];
}

u8 func_800D33D8(s32 a0, u8 *a1) {
    u8 *b = D_800DDB30;
    *(u16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) -= 1;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D3424(s32 a0, u8 *a1) {
    u8 *b;
    u16 *p;
    func_800D29A8(a1, 2, a1[5], 0);
    b = D_800DDB30;
    p = (u16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84);
    *p &= *(u16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D34A0(s32 a0, u8 *a1) {
    u8 *b;
    u16 *p;
    func_800D29A8(a1, 2, a1[5], 0);
    b = D_800DDB30;
    p = (u16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84);
    *p |= *(u16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D351C(s32 a0, u8 *a1) {
    u8 *b;
    u16 *p;
    func_800D29A8(a1, 2, a1[5], 0);
    b = D_800DDB30;
    p = (u16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84);
    *p ^= *(u16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D3598(s32 a0, u8 *a1) {
    s32 k = ((a1[2] << 8) | a1[1]) >> 1;
    u8 *b;
    u16 *p;
    func_800D29A8(a1, 2, 0, 1);
    b = D_800DDB30;
    p = (u16 *)(b + k * 2 + 0x84);
    *p <<= *(s16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D3620(s32 a0, u8 *a1) {
    s32 k = ((a1[2] << 8) | a1[1]) >> 1;
    u8 *b;
    u16 *p;
    func_800D29A8(a1, 2, 0, 1);
    b = D_800DDB30;
    p = (u16 *)(b + k * 2 + 0x84);
    *p >>= *(s16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

u16 func_80019690(s32, s32);
u8 func_800D36A8(s32 a0, u8 *a1) {
    s16 v = func_80019690(0, 0x7FFF);
    u8 *b = D_800DDB30;
    *(s16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = v;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
s32 rand_(void) asm("rand");
u8 func_800D370C(s32 a0, u8 *a1) {
    u16 r;
    u8 *b;
    func_800D29A8(a1, 2, 0, 1);
    r = rand_();
    b = D_800DDB30;
    *(s16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = r % (*(s16 *)(b + 0x6A6) + 1);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D3798(s32 a0, u8 *a1) {
    u8 *b;
    s32 x, y;
    func_800D29A8(a1, 2, a1[5], 0);
    b = D_800DDB30;
    x = *(s16 *)(b + 0x6A4);
    y = *(s16 *)(b + 0x6A6);
    *(s16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = x * y;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D381C(s32 a0, u8 *a1) {
    u8 *b;
    func_800D29A8(a1, 2, a1[5], 0);
    b = D_800DDB30;
    *(s16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = *(s16 *)(b + 0x6A4) / *(s16 *)(b + 0x6A6);
    return D_800D9624[a1[0]];
}

void func_800D38A0(void) {
}

void func_800D38A8(void) {
}

void func_800D38B0(void) {
}

void func_800D38B8(void) {
}

void func_800D38C0(void) {
}

void func_800D38C8(void) {
}

void func_800D38D0(void) {
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D38D8(s32 a0, u8 *a1) {
    u8 r = 0;
    u8 *e;
    a0 <<= 2;
    e = *(u8 **)(D_800DDB30 + a0);
    if (e[0x188] == 0) {
        u8 **pp;
        func_800D29A8(a1, 1, 0, 1);
        pp = (u8 **)(D_800DDB30 + a0);
        *(s16 *)(*pp + 0x186) = *(s16 *)(D_800DDB30 + 0x6A4) * 2;
        (*pp)[0x188] = 1;
    } else if (*(s16 *)(e + 0x186) == 0) {
        e[0x188] = 0;
        r = D_800D9624[a1[0]];
    }
    return r;
}

void func_800D399C(void) {
}

void func_800D39A4(void) {
}

void func_800D39AC(void) {
}

void func_800D39B4(void) {
}

extern s32 D_800DDFDC;
extern u8 D_800D9624[];
u8 func_800D39BC(s32 a0, u8 *a1) {
    D_800DDFDC = 0x20;
    return D_800D9624[*a1];
}

extern s32 D_800DDFDC;
extern s32 D_800A32E0;
extern u16 D_800DDF40;
u16 func_800BC594(u16, u8);
void func_800C8644(s32, s32);
void func_800D39E4(void) {
    S800DAF20 *d;
    D_800DDFDC = 0x20;
    d = &D_800DAF20;
    d->b118 = 2;
    d->b123 = 1;
    d->h116 = -2;
    if (d->b119 && !D_800A32E0) {
        func_800C8644(0, 1);
        d->b103 = 1;
        *(s16 *)((u8 *)d + 0x106) = 0;
        d->h116 = -2;
        d->b12F = d->b134;
        if (func_800BC594(D_800DDF40, d->bFA)) {
            ((u8 *)d)[0x11D] = 1;
            d->b11B = d->b101 + 1;
            ((u8 *)d)[0x11C] = d->bFA;
        }
    }
}

void func_800D39E4(void);
extern u8 D_800D95F8;
u8 func_800D3AA8(s32 a0, u8 *a1) {
    S800DAF20 *d = &D_800DAF20;
    if (d->b115 == 0 || d->b103 >= 5) {
        d->h116 = -2;
        return 0;
    }
    func_800D39E4();
    D_800D95F8 = 1;
    return D_800D9624[a1[0]];
}

void func_800CD058(u8, u8 *);
extern s16 D_800DB036;
u8 func_800D3B28(s32 a0, u8 *a1) {
    S800DAF20 *d = &D_800DAF20;
    u8 *b;
    u8 *e;
    d->pad9c[7] = 1;
    if (d->b115 == 0 || d->b103 >= 5) {
        d->h116 = -2;
        return 0;
    }
    b = D_800DDB30;
    e = *(u8 **)(b + (a0 << 2));
    if (e[0x83] >= 3) {
        func_800CD058(e[0x83], b);
        if (d->b118 != 2) d->b118 = 1;
        if (d->b119 != 0 && D_800A32E0 == 0) {
            func_800C8644(0, 1);
            d->b103 = 1;
            *(s16 *)((u8 *)d + 0x106) = 0;
            d->b11B = 0;
            d->h116 = -2;
            d->b12F = d->b134;
        }
        D_800DB036 = -2;
    } else {
        b[0x830] = 1;
    }
    return D_800D9624[a1[0]];
}

void func_800BCC84(void);
void func_800D39E4(void);
u8 func_800D3C50(s32 a0, u8 *a1) {
    S800DAF20 *d = &D_800DAF20;
    if (d->b115 == 0 || d->b103 >= 5) {
        d->h116 = -2;
        return 0;
    }
    func_800BCC84();
    d->b143 = 1;
    d->b101 = 0xFF;
    func_800D39E4();
    return D_800D9624[a1[0]];
}

u8 func_800D3CE0(s32 a0, u8 *a1) {
    D_800DAF20.b143 = 0;
    D_800DAF20.b118 = 0;
    D_800DAF20.b11A = 0xFF;
    D_800DAF20.b123 = 0;
    return D_800D9624[a1[0]];
}

typedef struct { u8 p[0x83]; u8 b83; u8 p1[0x101]; u8 b185; } Un_h3D18;
typedef struct { u16 h0, h2; u8 b4, b5, b6, b7; } Ev_h3D18;
typedef struct { Un_h3D18 *p[0x20]; u8 p0[4]; u16 h84[0x310]; s16 h6A4; s16 h6A6; u16 h6A8; u8 p1[0xA]; Ev_h3D18 e[9][5]; u16 h81C[0xB]; u8 b832[6]; u8 b838; } Db_h3D18;
typedef struct { u8 p[0x2E]; u8 b2E; u8 p1[0x13D]; u16 h16C; u8 p2[0x2CA]; } Ch_h3D18;
extern u8 func_800D3D18_h3D18(s32, u8 *) asm("func_800D3D18");
extern s32 D_800DDFDC_h3D18 asm("D_800DDFDC");
extern Db_h3D18 *D_800DDB30_h3D18 asm("D_800DDB30");
extern u16 D_800DDF40_h3D18 asm("D_800DDF40");
extern void func_800D29A8_h3D18(u8 *, s32, s32, s32) asm("func_800D29A8");
extern u16 func_800BC54C_h3D18(s32) asm("func_800BC54C");
extern u16 D_800DA6EE_h3D18 asm("D_800DA6EE");
extern Ch_h3D18 D_800DB078_h3D18[] asm("D_800DB078");
extern s32 func_80019690_h3D18(s32, s32) asm("func_80019690");
extern u8 D_800DB021_h3D18 asm("D_800DB021");
extern u16 D_800DDEF8_h3D18 asm("D_800DDEF8");
extern u8 D_800D9624_h3D18[] asm("D_800D9624");
u8 func_800D3D18_h3D18(s32 a, u8 *b) {
    u8 n;
    s16 k;
    u16 m;
    s32 i;

    D_800DDFDC_h3D18 = 0x20;
    n = D_800DDB30_h3D18->p[a]->b83;
    k = D_800DDB30_h3D18->h81C[n] + 1;
    func_800D29A8_h3D18(b, 3, b[7], 0);
    m = D_800DDB30_h3D18->h6A8 & D_800DDF40_h3D18;
    switch (D_800DDB30_h3D18->h6A4) {
    case 0:
    case 5:
        if (D_800DDB30_h3D18->h6A4 == 0) {
            D_800DDB30_h3D18->e[n][0].b5 = 2;
        } else {
            D_800DDB30_h3D18->e[n][0].b5 = 3;
        }
        D_800DDB30_h3D18->e[n][k].b4 = 0;
        if (D_800DDB30_h3D18->h6A6 < 0 || D_800DDB30_h3D18->h6A6 >= 3) {
            D_800DDB30_h3D18->h6A6 = 0;
        }
        D_800DDB30_h3D18->e[n][k].h2 = D_800DDB30_h3D18->h6A6;
        if (m == 0) {
            m = func_800BC54C_h3D18(0);
        }
        D_800DDB30_h3D18->e[n][k].h0 = m;
        D_800DDB30_h3D18->e[n][k].b6 = 1;
        if (D_800DDB30_h3D18->h6A6 < 3) {
            D_800DDB30_h3D18->e[n][k].b7 = 0x80;
        } else {
            D_800DDB30_h3D18->e[n][k].b7 = D_800DDB30_h3D18->h6A6;
        }
        D_800DA6EE_h3D18 = ++D_800DDB30_h3D18->h81C[n];
        break;
    case 1:
    case 2:
    case 3:
    case 6:
        D_800DDB30_h3D18->e[n][0].b5 = 0;
        D_800DDB30_h3D18->e[n][k].b4 = D_800DDB30_h3D18->h6A4;
        D_800DDB30_h3D18->e[n][k].h2 = D_800DDB30_h3D18->h6A6;
        if (m == 0) {
            m = func_800BC54C_h3D18(n);
        }
        D_800DDB30_h3D18->e[n][k].h0 = m;
        D_800DDB30_h3D18->e[n][k].b6 = 1;
        D_800DDB30_h3D18->h81C[n]++;
        if (D_800DDB30_h3D18->h6A4 == 2) {
            for (i = 0; i < 6; i++) {
                D_800DDB30_h3D18->b832[i] = D_800DDB30_h3D18->h84[i + 8];
            }
        }
        if (D_800DDB30_h3D18->h6A4 == 6) {
            D_800DDB30_h3D18->b838 = 1;
        }
        break;
    case 4:
        D_800DB078_h3D18[n].h16C = func_80019690_h3D18(0, D_800DB078_h3D18[n].b2E >> 2) + D_800DB078_h3D18[n].b2E;
        D_800DDB30_h3D18->p[a]->b185 = 0;
        break;
    }
    if (n < 3) {
        D_800DB021_h3D18 = n;
        D_800DDEF8_h3D18 = D_800DDB30_h3D18->h6A4;
    }
    return D_800D9624_h3D18[b[0]];
}

const s32 jtbl_800A3D84_pad = 0;

u16 func_800D40C4(u8 arg0, s32 arg1)
{
  u8 **new_var2;
  S800DB078 *var_v1_2;
  s32 temp_a0;
  short var_v1;
  S800DB078 *new_var;
  s32 temp_a0_2;
  u8 *temp_a0_3;
  temp_a0 = 0xFF;
  temp_a0 = arg0 & temp_a0;
  temp_a0_2 = temp_a0 * 0x438;
  var_v1_2 = &D_800DB078[temp_a0];
  if (arg1 & 0x2000) {
    var_v1_2 = temp_a0_2 + (&D_800DB078->pad2e[0x194]);
  }
  if (arg1 & 0x1000) {
    temp_a0_3 = &(new_var = D_800DB078)->h16C;
    var_v1_2 = temp_a0_2 + temp_a0_3;
  }
  temp_a0_3 = &var_v1_2->pad0[arg1 & 0x1FF];
  var_v1 = *((u8 *) temp_a0_3);
  temp_a0_2 = 1;
  if (arg1 & 0x4000) {
    var_v1 |= (*((u8 *) ((*(new_var2 = &temp_a0_3)) + temp_a0_2))) << 8;
  }
  return (u16) var_v1;
}

u8 func_800D4138(u8 a0) {
    u8 *b = D_800DDB30;
    if (*(s16 *)(b + 0x6A6) == 0xE9) {
        return (*(u8 **)(b + (a0 << 2)))[0x83];
    }
    return b[0x6A6] + 0x20;
}

void func_800D29A8(u8 *, s32, s32, s32);
u16 func_800D40C4(u8, s32);
u8 func_800D4188(s32 a0, u8 *a1) {
    u16 v;
    func_800D29A8(a1, 3, a1[7], 0);
    v = func_800D40C4(func_800D4138(a0), *(u16 *)(D_800DDB30 + 0x6A8));
    *(u16 *)(D_800DDB30 + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = v;
    return D_800D9624[a1[0]];
}

void func_800D421C(u8 arg0, s32 arg1, s32 arg2)
{
  S800DB078 *var_v1;
  s32 temp_a0;
  u8 new_var;
  s32 temp_a0_2;
  u8 *temp_v1;
  new_var = (u8) arg2;
  temp_a0 = arg0 & 0xFF;
  temp_a0_2 = temp_a0 * 0x438;
  var_v1 = &D_800DB078[temp_a0];
  if (arg1 & 0x2000) {
    var_v1 = temp_a0_2 + (&D_800DB078->pad2e[0x194]);
  }
  if (arg1 & 0x1000) {
    if (arg1) {
      var_v1 = temp_a0_2 + (temp_v1 = &D_800DB078->h16C);
    } else {
      var_v1 = temp_a0_2 + (temp_v1 = &D_800DB078->h16C);
    }
  }
  *((u8 *) (&var_v1->pad0[arg1 & 0x1FF])) = new_var;
  if (arg1 & 0x4000) {
    if (temp_a0_2) {
      *((s8 *) ((&var_v1->pad0[arg1 & 0x1FF]) + 1)) = (s8) (((u32) arg2) >> 8);
    } else {
      *((s8 *) ((&var_v1->pad0[arg1 & 0x1FF]) + 1)) = (s8) (((u32) arg2) >> 8);
    }
  }
}

void func_800D29A8(u8 *, s32, s32, s32);
void func_800D421C(u8, s32, s32);
u8 func_800D4288(s32 a0, u8 *a1) {
    u8 k;
    func_800D29A8(a1, 3, a1[7], 0);
    k = func_800D4138(a0);
    func_800D421C(k, *(u16 *)(D_800DDB30 + 0x6A8), *(u16 *)(D_800DDB30 + 0x6A4));
    return D_800D9624[a1[0]];
}

typedef struct { u8 p[0x7E]; u16 h7E; } W7_h4300;
typedef struct { u8 p[0xB0]; u32 wB0, wB4; s16 hB8, hBA; u8 p0[0x10]; u16 hCC[0x50]; u8 p1[0x24]; W7_h4300 *w190; u8 p2[0x34]; u16 h1C8, h1CA, h1CC, h1CE, h1D0, h1D2; u16 h1D4[0x50]; u8 p3[0xE2]; u8 b356; u8 p4[0xE1]; } Pl_h4300;
extern u8 func_800D4300_h4300(u8, u8, u8) asm("func_800D4300");
extern u16 func_80019690_h4300(s32, s32) asm("func_80019690");
extern u8 func_800C82AC_h4300(u8) asm("func_800C82AC");
extern Pl_h4300 D_800DB078_h4300[] asm("D_800DB078");
u8 func_800D4300_h4300(u8 a, u8 b, u8 c) {
    u8 m[9];
    u8 i, n, t, ex;
    u16 lo, hi;

    for (i = 0; i < 9; i++) {
        m[i] = 0;
    }
    if (b) {
        ex = b - 1;
        lo = 3;
        if (!c) {
            lo = 0;
        }
        hi = 8;
        m[ex] = 1;
    } else {
        ex = 0xFF;
        if (a) {
            lo = 3;
            hi = 8;
            for (i = 0; i < 3; i++) {
                m[i] = 1;
            }
        } else {
            lo = 0;
            hi = 2;
            for (i = 3; i < 9; i++) {
                m[i] = 1;
            }
        }
    }
    do {
        n = func_80019690_h4300(lo, hi);
        if (func_800C82AC_h4300(n) && D_800DB078_h4300[n].h1CC == 0 && n != ex) {
            goto end;
        }
        t = m[n] = 1;
        for (i = 0; i < 9; i++) {
            t &= m[i];
        }
    } while (!t);
    n = 0;
end:
    return n;
}

extern u8 func_800C82AC_h44D4() asm("func_800C82AC");
extern s32 func_800BC54C_h44D4() asm("func_800BC54C");
u16 func_800D44D4(u8 a0) {
    s32 r = 0;
    s32 i, n, s;
    if (a0) {
        s = 3;
        n = 9;
    } else {
        s = 0;
        n = 3;
    }
    for (i = s; i < n; i++) {
        if (func_800C82AC((u8)i)) {
            r |= func_800BC54C_h44D4((u8)i);
        }
    }
    return r;
}

extern u16 D_800DDBC4;
u16 func_800D4570(u8 a0) {
    u16 r = 0;
    s32 i, s, n;
    if (a0 == 0) {
        s = 0;
        n = 3;
    } else {
        s = 3;
        n = 9;
    }
    for (i = s; i < n; i++) {
        if (func_800BC594(D_800DDBC4, i) && (D_800DB078[i].w1B0 & 0x80)) {
            r = func_800BC54C(i);
            break;
        }
    }
    return r;
}

extern u8 D_800DA612[];
u8 func_800C82AC(u8);
u16 func_800D4658(s32 a0) {
    u16 r = 1;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (func_800C82AC(i) && D_800DB078[i].h1CC == 0 && D_800DA612[i] == a0) {
            r = func_800BC54C(i);
        }
    }
    return r;
}

typedef struct { u8 p[0x83]; u8 b83; u8 p1[0x123]; u8 b1A7; } Fg_h4710;
typedef struct { Fg_h4710 *p[11]; } Bt_h4710;
extern Bt_h4710 *D_800DDB30_h4710 asm("D_800DDB30");
extern u16 D_800DDBC4_h4710 asm("D_800DDBC4");
extern u16 func_80019690_h4710(s32, s32) asm("func_80019690");
extern u16 func_800BC594_h4710(u16, u8) asm("func_800BC594");
extern u8 func_800C82AC_h4710(u8) asm("func_800C82AC");
extern u16 func_800BC54C_h4710(u8) asm("func_800BC54C");
/* Mask of a random live fighter on the wanted side. */
u16 func_800D4710(u8 k) {
    u16 r = 0;
    u8 go = 1;
    u8 a = D_800DDB30_h4710->p[k + 1]->b1A7;

    while (go) {
        s32 n = func_80019690_h4710(0, 9);
        u8 m = n;

        if (func_800BC594_h4710(D_800DDBC4_h4710, m) && func_800C82AC_h4710(m)) {
            Fg_h4710 *p = D_800DDB30_h4710->p[n + 1];

            if (a != p->b1A7) {
                n = p->b83;
                r = func_800BC54C_h4710(n);
                break;
            }
        }
    }
    return r;
}

typedef struct { u8 p[0x83]; u8 b83; u8 p1[0x123]; u8 b1A7; } Fg_h4804;
typedef struct { Fg_h4804 *p[11]; } Bt_h4804;
extern Bt_h4804 *D_800DDB30_h4804 asm("D_800DDB30");
extern u16 D_800DDBC4_h4804 asm("D_800DDBC4");
extern u16 func_80019690_h4804(s32, s32) asm("func_80019690");
extern u16 func_800BC594_h4804(u16, u8) asm("func_800BC594");
extern u8 func_800C82AC_h4804(u8) asm("func_800C82AC");
extern u16 func_800BC54C_h4804(u8) asm("func_800BC54C");
u16 func_800D4804(u8 a) {
    u16 r = 0;
    u8 go = 1;

    while (go) {
        s32 n = func_80019690_h4804(0, 9);
        s32 m = n & 0xFF;

        if (func_800BC594_h4804(D_800DDBC4_h4804, m) && func_800C82AC_h4804(m)) {
            Fg_h4804 *p = D_800DDB30_h4804->p[n + 1];

            if (a == p->b1A7) {
                n = p->b83;
                r = func_800BC54C_h4804(n);
                break;
            }
        }
    }
    return r;
}

typedef struct { u8 p[0x1B0]; s32 w1B0; u8 p1[0x284]; } Pl_h48DC;
extern u8 func_800D4300_h48DC(u8, u8, u8) asm("func_800D4300");
extern u16 func_800BC54C_h48DC(u8) asm("func_800BC54C");
extern u16 func_800D44D4_h48DC(u8) asm("func_800D44D4");
extern u16 func_800D4570_h48DC(u8) asm("func_800D4570");
extern u16 func_800D4658_h48DC(u8) asm("func_800D4658");
extern u16 func_800D4710_h48DC(u8) asm("func_800D4710");
extern u16 func_800D4804_h48DC(u8) asm("func_800D4804");
extern Pl_h48DC D_800DB078_h48DC[] asm("D_800DB078");
u16 func_800D48DC(u8 a, u8 b) {
    u16 r;
    u8 t;

    if (a >= 0x50) {
        t = a - 0x80;
        a = 0x1A;
    }
    switch (a) {
    case 0:
    case 16:
        r = func_800BC54C_h48DC(func_800D4300_h48DC(a >> 4, 0, 0));
        break;
    case 1:
        r = func_800D44D4_h48DC(0);
        break;
    case 23:
        r = func_800D4570_h48DC(1);
        break;
    case 24:
    case 25:
        r = func_800BC54C_h48DC(func_800D4300_h48DC(0, b + 1, a - 0x18));
        break;
    case 26:
        r = func_800D4658_h48DC(t);
        break;
    case 27:
        r = func_800D4570_h48DC(0);
        break;
    case 28:
        r = func_800D4710_h48DC(b);
        break;
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
        r = func_800D4804_h48DC(a - 0x1D);
        break;
    case 36:
        r = func_800D44D4_h48DC(1);
        break;
    case 37:
        if (!(D_800DB078_h48DC[b].w1B0 & 0x100000)) {
            r = func_800BC54C_h48DC(func_800D4300_h48DC(0, 0, 0));
        } else {
            r = func_800BC54C_h48DC(func_800D4300_h48DC(0, b + 1, 0));
        }
        break;
    }
    return r;
}

void func_800D29A8(u8 *, s32, s32, s32);
u16 func_800D48DC(u8, u8);
u8 func_800D4A38(s32 a0, u8 *a1) {
    u16 v;
    func_800D29A8(a1, 2, a1[5], 0);
    a0 <<= 2;
    v = func_800D48DC(D_800DDB30[0x6A6], (*(u8 **)(D_800DDB30 + a0))[0x83]);
    *(u16 *)(D_800DDB30 + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = v;
    return D_800D9624[a1[0]];
}

typedef struct { u8 p[0x83]; u8 b83; } U_h4AD8;
typedef struct { u8 p[2]; u8 b; u8 q[5]; } E_h4AD8;
typedef struct { U_h4AD8 *u[1]; u8 p0[0x6B4]; E_h4AD8 e[8][5]; u8 p1[0x24]; s16 h81C[9]; u8 p2; u8 b82F, b830; } W_h4AD8;
typedef struct { u8 p[0x112]; u8 b112; u8 q[2]; u8 b115; u8 r[0x25]; u8 b13B; } X_h4AD8;
extern X_h4AD8 D_800DAF20_h4AD8 asm("D_800DAF20");
extern u8 D_800D9624_h4AD8[] asm("D_800D9624");
extern W_h4AD8 *D_800DDB30_h4AD8 asm("D_800DDB30");
extern s16 D_800DA6EE_h4AD8 asm("D_800DA6EE");
u8 func_800D4AD8(s32 i, u8 *op) {
    s32 v;
    s32 j;

    D_800DDB30_h4AD8->b830 = 0;
    v = D_800DDB30_h4AD8->u[i]->b83;
    D_800DDB30_h4AD8->h81C[v] = -1;
    for (j = 0; j < 5; j++) {
        D_800DDB30_h4AD8->e[v][j].b = 0;
    }
    D_800DA6EE_h4AD8 = 0;
    D_800DDB30_h4AD8->b82F = 0;
    D_800DAF20_h4AD8.b115 = 1;
    D_800DAF20_h4AD8.b13B = 0;
    D_800DAF20_h4AD8.b112 = 4;
    return D_800D9624_h4AD8[op[0]];
}

typedef struct { u8 p[0x83]; u8 b83; u8 p1[0x101]; u8 b185; } Mo_h4B8C;
typedef struct { u8 p[0x112]; u8 b112; u8 p1[5]; u8 b118; u8 p2; u8 b11A; u8 p3[8]; u8 b123; } Gl_h4B8C;
typedef struct { u8 p[0x2E]; u8 b2E; u8 p1[0x13D]; s16 h16C; u8 p2[0x2CA]; } Pp_h4B8C;
extern Mo_h4B8C ** D_800DDB30_h4B8C asm("D_800DDB30");
extern Gl_h4B8C D_800DAF20_h4B8C asm("D_800DAF20");
extern Pp_h4B8C D_800DB078_h4B8C[] asm("D_800DB078");
extern u16 func_80019690_h4B8C(s32, s32) asm("func_80019690");
extern s32 func_800B7210_h4B8C(void) asm("func_800B7210");
extern u8 D_800D95F8_h4B8C asm("D_800D95F8");
extern u8 D_800D9624_h4B8C[] asm("D_800D9624");
s32 func_800D4B8C(s32 a, u8 *b) {
    s32 ret;
    s32 k;
    Pp_h4B8C *p;
    Pp_h4B8C *tb;
    Mo_h4B8C **q;
    Mo_h4B8C **o;

    q = D_800DDB30_h4B8C;
    q += a;
    k = (*q)->b83;
    if (D_800DAF20_h4B8C.b118 == 2) {
        return 0;
    }
    tb = D_800DB078_h4B8C;
    p = tb + k;
    p->h16C = p->b2E + func_80019690_h4B8C(0, p->b2E >> 2);
    if (func_800B7210_h4B8C() != 0) {
        if (D_800D95F8_h4B8C != 0) {
            D_800DAF20_h4B8C.b112 = 0;
        }
        D_800D95F8_h4B8C = 0;
        D_800DAF20_h4B8C.b123 = 0;
        D_800DAF20_h4B8C.b118 = 0;
    }
    o = D_800DDB30_h4B8C;
    o += a;
    (*o)->b185 = 0;
    D_800DAF20_h4B8C.b11A = 0xFF;
    ret = D_800D9624_h4B8C[*b];
    return ret;
}

void func_800D4C9C(void) {
}

s32 func_800D4CA4(void) {
    s32 r = 1;
    s32 i;
    for (i = 3; i < 9; i++) {
        if (func_800BC594(D_800DDF40, i)) {
            if (D_800DB078[i].h16C == 0) {
                r = 0;
                break;
            }
        }
    }
    return r;
}

typedef struct { u16 h0[0x20]; u8 b40[0x20]; u8 b60[0x22]; u8 b82, b83; u8 p1[0x101]; u8 b185; u8 p2[3]; u8 b189, b18A; } Tk_h4D34;
typedef struct { Tk_h4D34 *t[32]; u8 p[0x62]; u16 hE2; u8 p1[0x5A0]; u8 b684[0x1AC]; u8 b830; } Tl_h4D34;
typedef struct { u8 p[0x103]; u8 b103; u8 p1[0x14]; u8 b118, b119, b11A, b11B, b11C, b11D; u8 p2[0x1E]; u8 b13C; } Gb_h4D34;
typedef struct { u8 p[0x1CA]; u16 h1CA; u8 p1[0x26C]; } Pp_h4D34;
extern s32 D_800A32E0_h4D34 asm("D_800A32E0");
extern Gb_h4D34 D_800DAF20_h4D34 asm("D_800DAF20");
extern Tl_h4D34 *D_800DDB30_h4D34 asm("D_800DDB30");
extern s32 D_800DDFD8_h4D34 asm("D_800DDFD8");
extern s32 func_800BC56C_h4D34(s32) asm("func_800BC56C");
extern s32 func_800BC54C_h4D34(s32) asm("func_800BC54C");
extern u16 D_800DDF40_h4D34 asm("D_800DDF40");
extern u16 D_8006EBB4_h4D34 asm("D_8006EBB4");
extern u16 D_800723F8_h4D34[] asm("D_800723F8");
extern u8 D_800D8AB0_h4D34[] asm("D_800D8AB0");
extern s32 func_800D4CA4_h4D34(void) asm("func_800D4CA4");
extern void func_800C85DC_h4D34(void) asm("func_800C85DC");
extern u8 D_800DB032_h4D34 asm("D_800DB032");
extern Pp_h4D34 D_800DB078_h4D34[] asm("D_800DB078");
extern u8 D_800D9624_h4D34[] asm("D_800D9624");
u8 func_800D4D34(s32 a, u8 *b) {
    u16 m = 0;
    s32 i;
    Tl_h4D34 *w;
    Tk_h4D34 *q;

    if (D_800A32E0_h4D34 != 0) {
        return 0;
    }
    D_800DAF20_h4D34.b13C = 0;
    w = D_800DDB30_h4D34;
    q = w->t[a];
    if (q->b83 >= 3) {
        q->b189 = 0;
        D_800DDB30_h4D34->b684[D_800DDFD8_h4D34] = 0xFF;
        D_800DDF40_h4D34 &= func_800BC56C_h4D34(D_800DDB30_h4D34->t[a]->b83);
        D_8006EBB4_h4D34 |= func_800BC54C_h4D34(D_800DDB30_h4D34->t[a]->b83);
        if (D_800DDB30_h4D34->hE2 != 0) {
            for (i = 0; i < 6; i++) {
                m |= D_800723F8_h4D34[i];
            }
            if (!(u16)(m & func_800BC54C_h4D34(D_800DDB30_h4D34->t[a]->b83))) {
                D_800723F8_h4D34[D_800D8AB0_h4D34[D_800DDB30_h4D34->hE2] - 1] |= func_800BC54C_h4D34(D_800DDB30_h4D34->t[a]->b83);
            }
        }
        if ((u8)func_800D4CA4_h4D34() != 0) {
            if (D_800DAF20_h4D34.b118 != 2) {
                D_800DAF20_h4D34.b118 = 0;
            }
            D_800DAF20_h4D34.b11B = 0;
            D_800DAF20_h4D34.b11D = 0;
            D_800DAF20_h4D34.b103 = 0;
        }
        func_800C85DC_h4D34();
        D_800DB032_h4D34 = 0;
        D_800DB078_h4D34[D_800DDB30_h4D34->t[a]->b83].h1CA = 0;
    } else {
        if (w->b830 != 0) {
            return 0;
        }
        q->b18A = 0;
        D_800DAF20_h4D34.b11A = 0xFF;
    }
    return D_800D9624_h4D34[*b];
}

u8 func_800D4FB8(unsigned int arg0, u8 *arg1)
{
  unsigned int new_var2;
  int new_var;
  if (D_800DAF20.b118 != 2) {
    new_var = arg0 * 4;
    new_var2 = *(u32 *)(D_800DDB30 + new_var);
    *((s8 *) (((u8 *) new_var2) + 0x18A)) = 0;
    D_800DAF20.b11A = 0xFF;
    return D_800D9624[*arg1];
  }
  new_var = (&D_800DAF20) || D_800DAF20.b118;
  if (new_var) {
    return 0U;
  } else {
    new_var2 = (new_var = 0U);
    return new_var2;
  }
}

extern u16 D_800DA616;

u8 func_800D5014(s32 arg0, u8 *arg1) {
    u16 var_s0;
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 **temp_a0;
    u8 **temp_a1;

    temp_a1 = D_800DDB30 + (arg0 * 4);
    temp_v1 = D_800DB078[*(u8 *)((u8 *)(*temp_a1) + 0x83)].p190;
    *(u16 *)(temp_v1 + 0x7E) = (u16) (*(u16 *)(temp_v1 + 0x7E) & 0xFFFE);
    var_s0 = 0;
    if (*(u8 *)(arg1 + 1) != 0) {
        var_s0 = 1;
    } else {
        D_800DA616 |= func_800BC54C(*(u8 *)((u8 *)(*temp_a1) + 0x83));
    }
    temp_a0 = D_800DDB30 + (arg0 * 4);
    D_800DB078[*(u8 *)((u8 *)(*temp_a0) + 0x83)].h1CC = var_s0;
    D_800DB078[*(u8 *)((u8 *)(*temp_a0) + 0x83)].h1C8 = var_s0;
    temp_v1_2 = D_800DB078[*(u8 *)((u8 *)(*temp_a0) + 0x83)].p190;
    *(u16 *)(temp_v1_2 + 0x7E) = (u16) (*(u16 *)(temp_v1_2 + 0x7E) | var_s0);
    return D_800D9624[*(u8 *)arg1];
}

typedef struct { u8 p[0x7E]; u16 h7E; } W7_h5194;
typedef struct { u8 p[0xB0]; u32 wB0, wB4; s16 hB8, hBA; u8 p0[0x10]; u16 hCC[0x50]; u8 p1[0x24]; W7_h5194 *w190; u8 p2[0x34]; u16 h1C8, h1CA, h1CC, h1CE, h1D0, h1D2; u16 h1D4[0x50]; u8 p3[0xE2]; u8 b356; u8 p4[0xE1]; } Pl_h5194;
typedef struct { u16 h0[0x20]; u8 b40[0x20], b60[0x20]; u8 b80, b81, b82, b83; u8 p[0x105]; u8 b189, b18A, b18B; u8 p1[0x16]; u8 b1A2, b1A3, b1A4, b1A5, b1A6, b1A7; s32 w1A8; } Un_h5194;
typedef struct { Un_h5194 *p[0x20]; u8 *w80; u16 h84[0x300]; u8 b684[0x20]; s16 h6A4[0x20]; } Db_h5194;
extern s32 func_800D5194_h5194(s32, u8 *) asm("func_800D5194");
extern Db_h5194 *D_800DDB30_h5194 asm("D_800DDB30");
extern u8 D_800D9624_h5194[] asm("D_800D9624");
extern Pl_h5194 D_800DB078_h5194[] asm("D_800DB078");
extern u16 D_800DA616_h5194 asm("D_800DA616");
extern u16 func_800BC54C_h5194(u8) asm("func_800BC54C");
s32 func_800D5194_h5194(s32 a, u8 *s) {
    s32 f = 0;

    if (D_800DDB30_h5194->p[s[2]]->b83 != 0xFF) {
        D_800DB078_h5194[D_800DDB30_h5194->p[s[2]]->b83].w190->h7E &= 0xFFFE;
        if (s[1] != 0) {
            f = 1;
        } else {
            D_800DA616_h5194 |= func_800BC54C_h5194(D_800DDB30_h5194->p[a]->b83);
        }
        D_800DB078_h5194[D_800DDB30_h5194->p[s[2]]->b83].h1CC = f;
        D_800DB078_h5194[D_800DDB30_h5194->p[s[2]]->b83].h1C8 = f;
        D_800DB078_h5194[D_800DDB30_h5194->p[s[2]]->b83].w190->h7E |= f;
    }
    return D_800D9624_h5194[s[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
void func_8009635C(u8 *, s32, s32);
u8 func_800D5348(s32 a0, u8 *a1) {
    func_800D29A8(a1, 1, 0, 1);
    a0 <<= 2;
    func_8009635C(D_800DB078[(*(u8 **)(D_800DDB30 + a0))[0x83]].p190, *(s16 *)(D_800DDB30 + 0x6A4), 0);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D53E4(s32 a0, u8 *a1) {
    u8 *b;
    u8 *e;
    s32 k;
    func_800D29A8(a1, 1, 0, 2);
    b = D_800DDB30;
    k = *(s16 *)(b + 0x6A4) << 2;
    e = *(u8 **)(b + k);
    if (e[0x83] != 0xFF) {
        func_8009635C(D_800DB078[e[0x83]].p190, *(s16 *)(b + 0x6A6), 0);
    }
    return D_800D9624[a1[0]];
}

void func_800D548C(void) {
}

void func_800D5494(void) {
}

void func_800D549C(void) {
}

typedef struct { u8 b0; u8 pad[3]; } T54A4;
extern T54A4 D_800DA970_t5[] asm("D_800DA970");
typedef struct { u8 pad[0x81]; u8 b81; } T54A4b;
extern T54A4b D_800DA9B8_t5 asm("D_800DA9B8");
u16 func_800D54A4(u8 a0) {
    u8 n = 0;
    s32 i, j;
    u8 cnt[3];
    if (a0 < 0x40) {
        for (i = 0; i < 3; i++) {
            if (D_800DA970_t5[i].b0 == a0) n++;
        }
        return n;
    }
    cnt[0] = cnt[1] = cnt[2] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (D_800DA970_t5[i].b0 == D_800DA970_t5[j].b0) cnt[i]++;
        }
    }
    for (i = 0; i < 3; i++) {
        if (cnt[i] >= n) {
            n = cnt[i];
            D_800DA9B8_t5.b81 = cnt[i];
        }
    }
    return n;
}

void func_800D29A8(u8 *, s32, s32, s32);
u16 func_800D54A4(u8);
u8 func_800D55A8(s32 a0, u8 *a1) {
    u16 v;
    func_800D29A8(a1, 2, 0, 1);
    v = func_800D54A4(func_800BC54C(D_800DDB30[0x6A6]));
    *(u16 *)(D_800DDB30 + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = v;
    return D_800D9624[a1[0]];
}

void func_800D5638(void) {
}

void func_800D5640(void) {
}

void func_800D5648(void) {
}

void func_800D5650(void) {
}

void func_800D5658(void) {
}

void func_800D5660(void) {
}

typedef struct { u16 h0[0x20]; u8 b40[0x20], b60[0x20]; u8 b80, b81, b82, b83; u8 p[0x105]; u8 b189, b18A, b18B; u8 p1[0x16]; u8 b1A2, b1A3, b1A4, b1A5, b1A6, b1A7; s32 w1A8; } Un_h5668;
typedef struct { Un_h5668 *p[0x20]; u8 *w80; u16 h84[0x300]; u8 b684[0x20]; s16 h6A4[0x20]; } Db_h5668;
extern s32 func_800D5668_h5668(s32, u8 *, u8) asm("func_800D5668");
extern Db_h5668 *D_800DDB30_h5668 asm("D_800DDB30");
extern u8 D_800D9624_h5668[] asm("D_800D9624");
extern void func_800D29A8_h5668(u8 *, s32, s32, s32) asm("func_800D29A8");
s32 func_800D5668_h5668(s32 a, u8 *s, u8 c) {
    s32 r = 0;

    switch (D_800DDB30_h5668->p[a]->b18B) {
    case 0:
        D_800DDB30_h5668->p[a]->b1A4 = c + 1;
        D_800DDB30_h5668->p[a]->b18B = 1;
        D_800DDB30_h5668->p[a]->b1A2 = 0;
        D_800DDB30_h5668->p[a]->b1A5 = 10;
        if (c == 0) {
            func_800D29A8_h5668(s, 1, s[3], 0);
            D_800DDB30_h5668->p[a]->w1A8 = (s16)(D_800DDB30_h5668->h6A4[0] / 10) << 12;
            D_800DDB30_h5668->p[a]->b1A6 = 1;
        } else {
            D_800DDB30_h5668->p[a]->b1A6 = 0;
        }
        break;
    case 1:
    case 2:
        if (D_800DDB30_h5668->p[a]->b1A2 != 0) {
            D_800DDB30_h5668->p[a]->b18B = 0;
            r = D_800D9624_h5668[s[0]];
        }
        break;
    }
    return r;
}

s32 func_800D5668(s32, s32, s32);
u16 func_800D57EC(s32 a0, s32 a1) {
    return func_800D5668(a0, a1, 0);
}

u16 func_800D580C(s32 a0, s32 a1) {
    return func_800D5668(a0, a1, 1);
}

void func_800D582C(void) {
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D5834(s32 a0, u8 *a1) {
    u8 *b;
    func_800D29A8(a1, 1, 0, 1);
    b = D_800DDB30;
    a0 <<= 2;
    *(u16 *)(D_800DB078[(*(u8 **)(b + a0))[0x83]].p190 + 0x146) = *(u16 *)(b + 0x6A4);
    return D_800D9624[a1[0]];
}

typedef struct { u8 pad[0x20]; u16 x20, x22; u8 pad1[0x12]; u8 x36; u8 pad2[5]; u16 x3C, x3E; } S58D0_h58D0;
typedef struct { u8 pad[0x6A4]; u16 x6A4, x6A6; } T58D0_h58D0;
extern S58D0_h58D0 D_800DAA9C_h58D0 asm("D_800DAA9C");
extern T58D0_h58D0 *D_800DDB30_h58D0 asm("D_800DDB30");
extern u8 D_800D9624_h58D0[] asm("D_800D9624");
extern void func_800D29A8_h58D0() asm("func_800D29A8");
u8 func_800D58D0(s32 a0, u8 *a1) {
    T58D0_h58D0 *p;
    func_800D29A8_h58D0(a1, 2, 0, 1);
    p = D_800DDB30_h58D0;
    D_800DAA9C_h58D0.x3C = D_800DAA9C_h58D0.x20 = p->x6A4;
    D_800DAA9C_h58D0.x3E = p->x6A6;
    D_800DAA9C_h58D0.x22 = p->x6A6 + 1;
    D_800DAA9C_h58D0.x36 = 1;
    return D_800D9624_h58D0[*a1];
}

typedef struct { u16 h0, h2; u16 h4, h6; } Id_h5954;
typedef struct { s16 x, y, w, h; } Rc_h5954;
typedef struct { u8 b0, b1, b2; } Cm_h5954;
typedef struct { s32 w0; u8 *w4; u8 p[0x10]; u16 h18, h1A; u8 p1[4]; u16 h20, h22; u8 p2[0x12]; u8 b36; u8 p3[5]; u16 h3C, h3E; } Wn_h5954;
extern Wn_h5954 D_800DAA9C_h5954 asm("D_800DAA9C");
extern u8 D_800DABDC_h5954 asm("D_800DABDC");
extern Id_h5954 *D_800DAAE0_h5954 asm("D_800DAAE0");
extern void func_800C1FC4_h5954(s32, Wn_h5954 *, u16, u16) asm("func_800C1FC4");
extern u8 D_80072580_h5954[] asm("D_80072580");
extern void func_800C303C_h5954(s32, u16, u16, u16, s32, s32, s32, s32, s32) asm("func_800C303C");
extern void ClearImage_h5954(Rc_h5954 *, s32, s32, s32) asm("ClearImage");
extern u8 D_800D9624_h5954[] asm("D_800D9624");
u8 func_800D5954(s32 z, Cm_h5954 *c) {
    Rc_h5954 r;
    s32 id = c->b1 + (c->b2 << 8);
    Wn_h5954 *w = &D_800DAA9C_h5954;
    u16 n;
    s32 o;
    s16 m, k;
    u8 *s;
    u8 go, in;

    if (D_800DABDC_h5954 != 0) {
        return 0;
    }
    {
    Id_h5954 *q = D_800DAAE0_h5954;
    Id_h5954 *t = (Id_h5954 *)((u32)q + (s16)id * 8);
    s32 e;
    n = t->h4;
    o = t->h0;
    if ((s16)n > 4) {
        n = 4;
    }
    e = t[1].h0;
    w->w4 = (u8 *)((u32)q + o);
    func_800C1FC4_h5954(1, w, o, e);
    }
    m = 0;
    go = 1;
    s = w->w4;
    w->h18 = 0x1C0;
    w->h1A = 0x100;
    while (go) {
        k = 0;
        in = 1;
        while (in) {
            switch (*s) {
            case 0:
            case 6:
                go = 0;
            case 1:
            case 2:
                in = 0;
                break;
            default:
                k += D_80072580_h5954[*s - 0x20];
                break;
            }
            s++;
        }
        if (m <= k) {
            m = k;
        }
    }
    if (w->b36 == 0) {
        w->h20 = w->h3C = (0x108 - m) / 2 + 0x20;
        w->h3E = 0x2C;
        w->h22 = 0x2E;
    } else {
        w->b36 = 0;
    }
    func_800C303C_h5954(4, w->h3C, w->h3E, m, (n << 4) & 0xFFF0, 0, 0, 3, 8);
    r.x = 0x1C0;
    r.y = 0x100;
    r.w = 0x40;
    r.h = 0x100;
    ClearImage_h5954(&r, 0, 0, 0);
    return D_800D9624_h5954[c->b0];
}

typedef struct { u8 p[0x24]; u8 b24; u8 p1[0xD]; u8 b32, b33; } Ea_h5B74;
extern Ea_h5B74 D_800DAA9C_h5B74 asm("D_800DAA9C");
extern u8 D_800DA6F1_h5B74 asm("D_800DA6F1");
extern u8 D_800DABDC_h5B74 asm("D_800DABDC");
extern u8 D_800DA61A_h5B74 asm("D_800DA61A");
extern u8 D_800D9624_h5B74[] asm("D_800D9624");
extern void func_800C3188_h5B74(s32, u8) asm("func_800C3188");
s32 func_800D5B74(s32 a, u8 *b) {
    Ea_h5B74 *e = &D_800DAA9C_h5B74;
    s32 t;

    if (e->b32 == 0) {
        return 0;
    }
    D_800DA6F1_h5B74 = 0;
    if (D_800DABDC_h5B74 != 2) {
        return 0;
    }
    t = e->b32;
    switch (t) {
    case 1:
        if (e->b33 == 0) {
            if (D_800DA61A_h5B74 != 5 && D_800DA61A_h5B74 != 6) {
                return 0;
            }
            e->b24 = 0;
            D_800DA6F1_h5B74 = t;
            func_800C3188_h5B74(4, 0);
            return D_800D9624_h5B74[*b];
        }
        e->b33 = 0;
        e->b24 = 0;
        D_800DA6F1_h5B74 = t;
        func_800C3188_h5B74(4, 0);
        return D_800D9624_h5B74[*b];
    case 2:
        if (D_800DA61A_h5B74 == 5 || D_800DA61A_h5B74 == 6) {
            D_800DA6F1_h5B74 = 1;
            e->b32 = 3;
        }
        return 0;
    case 3:
        D_800DA6F1_h5B74 = 1;
        return 0;
    }
}

void func_800D5C98(void) {
}

void func_8002A228(s32);
u8 func_800D5CA0(s32 a0, u8 *a1) {
    func_8002A228(a1[1] + (a1[2] << 8) + (a1[3] << 16) + (a1[4] << 24));
    return D_800D9624[a1[0]];
}

void func_80029F58(s32);
u8 func_800D5D00(s32 a0, u8 *a1) {
    func_80029F58(0);
    return D_800D9624[a1[0]];
}

void func_800329B8(s32);
u8 func_800D5D3C(s32 a0, u8 *a1) {
    func_800329B8(a1[1] + (a1[2] << 8) + (a1[3] << 16) + (a1[4] << 24));
    return D_800D9624[a1[0]];
}

void func_80032D78(s32);
u8 func_800D5D9C(s32 a0, u8 *a1) {
    func_80032D78(0);
    return D_800D9624[a1[0]];
}

u8 func_8002A040(s32);
u8 func_800D5DD8(s32 a0, u8 *a1) {
    if (func_8002A040(a1[1] + (a1[2] << 8) + (a1[3] << 16) + (a1[4] << 24))) {
        return 0;
    }
    return D_800D9624[a1[0]];
}

u8 func_80032A08(s32);
u8 func_800D5E44(s32 a0, u8 *a1) {
    if (func_80032A08(a1[1] + (a1[2] << 8) + (a1[3] << 16) + (a1[4] << 24))) {
        return 0;
    }
    return D_800D9624[a1[0]];
}

void func_800D5EB0(void) {
}

extern u8 D_800DB064;
u8 func_800D5EB8(s32 a0, u8 *a1) {
    D_800DB064 = a1[1];
    return D_800D9624[a1[0]];
}

extern u8 D_800DAC48;
u8 func_800D5EE0(s32 a0, u8 *a1) {
    D_800DAC48 = a1[1];
    return D_800D9624[a1[0]];
}

typedef struct { u8 p[0x7E]; u16 h7E; } W7_h5F08;
typedef struct { u8 p[0xB0]; u32 wB0, wB4; s16 hB8, hBA; u8 p0[0x10]; u16 hCC[0x50]; u8 p1[0x24]; W7_h5F08 *w190; u8 p2[0x34]; u16 h1C8, h1CA, h1CC, h1CE, h1D0, h1D2; u16 h1D4[0x50]; u8 p3[0xE2]; u8 b356; u8 p4[0xE1]; } Pl_h5F08;
extern u16 func_800D5F08_h5F08(u8, u8, u8) asm("func_800D5F08");
extern u16 func_80019690_h5F08(s32, s32) asm("func_80019690");
extern u8 func_800C82AC_h5F08(u8) asm("func_800C82AC");
extern u16 func_800BC594_h5F08(u16, u8) asm("func_800BC594");
extern u16 D_800DDF40_h5F08 asm("D_800DDF40");
extern Pl_h5F08 D_800DB078_h5F08[] asm("D_800DB078");
extern u16 func_800BC54C_h5F08(u8) asm("func_800BC54C");
u16 func_800D5F08_h5F08(u8 a, u8 b, u8 c) {
    u8 m[9];
    s32 i;
    s32 lo, hi;
    u16 r;
    u8 n, t;
    u8 *p;

    i = 8;
    p = m + 8;
    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
    if (b) {
        lo = 0;
        hi = 2;
    } else {
        lo = 0;
        hi = 8;
    }
    r = 0;
    if (!(a & 0x10)) {
        do {
            n = func_80019690_h5F08((u16)lo, (u16)hi);
            if (func_800C82AC_h5F08(n) && c != n && func_800BC594_h5F08(D_800DDF40_h5F08, n) && D_800DB078_h5F08[n].h1CC == 0) {
                r = func_800BC54C_h5F08(n);
                goto end;
            }
            m[n] = 1;
            for (i = 0, t = 1; i < 9; i++) {
                t &= m[i];
            }
        } while (!t);
        r = 0xFFFF;
    } else {
        if (b) {
            lo = 0;
            hi = 3;
        } else {
            lo = 3;
            hi = 9;
        }
        for (i = lo; i < hi; i++) {
            if (func_800C82AC_h5F08(i)) {
                r |= func_800BC54C_h5F08(i);
            }
        }
    }
end:
    return r;
}

typedef struct { u8 p[0x16E]; u16 h16E; u8 p1[0x64]; u16 h1D4[0x50]; u16 h274[0x50]; u8 p4[0x124]; } Pl_h60C0;
typedef struct { u32 w0; u8 b4; u8 p[0xF]; u8 b14; u8 p1[0x17]; } Es_h60C0;
typedef struct { u16 h[0x50]; } Ra_h60C0;
extern u8 func_800D60C0_h60C0(s32, u8 *, u8, u8, s32) asm("func_800D60C0");
extern Pl_h60C0 D_800DB078_h60C0[] asm("D_800DB078");
extern u16 func_800BC54C_h60C0(u8) asm("func_800BC54C");
extern s32 func_80019690_h60C0(s32, s32) asm("func_80019690");
extern u16 func_800BC594_h60C0(u16, u8) asm("func_800BC594");
extern Ra_h60C0 D_800DA790_h60C0[] asm("D_800DA790");
extern Es_h60C0 *D_800DDEF0_h60C0 asm("D_800DDEF0");
extern u16 func_800D5F08_h60C0(u8, u8, u8) asm("func_800D5F08");
extern u16 func_800BC56C_h60C0(u8) asm("func_800BC56C");
extern s16 D_800DB004_h60C0[] asm("D_800DB004");
extern u8 *D_800DDB30_h60C0 asm("D_800DDB30");
extern u8 D_800D9624_h60C0[] asm("D_800D9624");
u8 func_800D60C0_h60C0(s32 a, u8 *e, u8 c, u8 d, s32 f) {
    u16 m[8];
    u8 t = c;
    Pl_h60C0 *p;
    s32 i, k, r;
    s16 n, h;
    Es_h60C0 *q;
    u8 *bs;
    u16 id = 0, res = 0xFFFF;

    if (f & 0xFF) t = f;
    p = &D_800DB078_h60C0[c];
    if (d) n = 7;
    else n = p->h16E + 1;
    for (i = 7; i >= 0; i--) m[i] = 0;
    for (i = 0; i < n * 0xA; i++) {
        if (!(p->h1D4[i] & 0x81) && !(p->h1D4[i] & 0x10)) m[i / 10] |= func_800BC54C_h60C0(i % 10);
    }
    if (n != 0) {
        while (1) {
            k = func_80019690_h60C0(0, (u16)(n * 0xA - 1)) & 0xFFFF;
            i = k;
            r = i / 10;
            if (func_800BC594_h60C0(m[r], i % 10)) {
                h = D_800DA790_h60C0[c].h[k];
                id = D_800DA790_h60C0[c].h[k];
                q = (Es_h60C0 *)((u8 *)D_800DDEF0_h60C0 + h * 0x2C);
                if (h < 0x7E && q->b14 == 0xFF && !(q->w0 & 0x44) && !(q->b4 & 0x41)) {
                    res = func_800D5F08_h60C0(q->b4, d, t);
                    if (res != 0xFFFF) {
                        p->h1D4[k] |= 1;
                        D_800DB004_h60C0[0] = r;
                        goto done;
                    }
                }
                m[i / 10] &= func_800BC56C_h60C0(i % 10);
            }
            if (!(m[0] | m[1] | m[2] | m[3] | m[4] | m[5] | m[6] | m[7])) {
                id = 0;
                break;
            }
        }
    }
done:
    bs = D_800DDB30_h60C0;
    *(u16 *)(bs + (((e[2] << 8) | e[1]) & 0xFFFE) + 0x84) = id;
    *(u16 *)(bs + (((e[4] << 8) | e[3]) & 0xFFFE) + 0x84) = res;
    return D_800D9624_h60C0[e[0]];
}

s32 func_800D60C0(s32, u8 *, u8, s32, s32);
void func_800D6478(s32 arg0, u8 *arg1) {
    s32 o;

    o = arg0 * 4;
    func_800D60C0(arg0, arg1, *(u8 *)(*(s32 *)(D_800DDB30 + o) + 0x83), 0, 0);
}

void func_800D29A8(u8 *, s32, s32, s32);
s32 func_800D60C0(s32, u8 *, u8, s32, s32);
s32 func_800D64B8(s32 a0, u8 *a1) {
    func_800D29A8(a1, 1, 0, 1);
    return func_800D60C0(a0, a1, func_800D4138(a0), 1, 3);
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D651C(s32 a0, u8 *a1) {
    u8 k;
    func_800D29A8(a1, 2, 0, 1);
    k = func_800D4138(a0);
    *(u16 *)(D_800DDB30 + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = D_800DB078[k].h1C8;
    return D_800D9624[a1[0]];
}

typedef struct { u8 p0[0xB8]; s16 hB8; u8 p1[0x10E]; u16 h1C8; u8 p2[0x26E]; } B_h65C4;
extern B_h65C4 D_800DB078_h65C4[] asm("D_800DB078");
extern u8 D_800D9624_h65C4[] asm("D_800D9624");
u8 func_800C82AC_h65C4(u8) asm("func_800C82AC");
typedef struct { u8 p[0x84]; s16 v[1]; } V_h65C4;
extern V_h65C4 *D_800DDB30_h65C4 asm("D_800DDB30");
/* Script op: store how many enemies are up and have no status set. */
u8 func_800D65C4(s32 unused, u8 *op) {
    s32 i = 3;
    s32 cnt = 0;

    for (; i < 9; i++) {
        if (func_800C82AC_h65C4(i) != 0 && D_800DB078_h65C4[i].h1C8 == 0) {
            cnt++;
        }
    }
    D_800DDB30_h65C4->v[((op[2] << 8) | op[1]) >> 1] = cnt;
    return D_800D9624_h65C4[op[0]];
}

typedef struct { u8 p0[0xB8]; s16 hB8; u8 p1[0x10E]; u16 h1C8; u8 p2[0x26E]; } B_h6680;
extern B_h6680 D_800DB078_h6680[] asm("D_800DB078");
extern u8 D_800D9624_h6680[] asm("D_800D9624");
u8 func_800C82AC_h6680(u8) asm("func_800C82AC");
typedef struct { u8 p[0x84]; s16 v[1]; } V_h6680;
extern V_h6680 *D_800DDB30_h6680 asm("D_800DDB30");
/* Script op: store how many party members are up and have no status set. */
u8 func_800D6680(s32 unused, u8 *op) {
    s32 i = 0;
    s32 cnt = i;

    for (; i < 3; i++) {
        if (func_800C82AC_h6680(i) != 0 && D_800DB078_h6680[i].h1C8 == 0) {
            cnt++;
        }
    }
    D_800DDB30_h6680->v[(((op[2] << 8) | op[1]) & 0xFFFF) / 2] = cnt;
    return D_800D9624_h6680[op[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
void func_8009B0D8(void *, s32, s32);
u8 func_800D6738(s32 a0, u8 *a1) {
    u8 *b;
    u16 h;
    u8 r = 1;
    func_800D29A8(a1, 1, 0, 1);
    b = D_800DDB30;
    h = *(u16 *)(b + 0x6A4);
    if (h & 0x80) {
        *(u16 *)(b + 0x6A4) = h & 0xFF7F;
        r = *(s32 *)(D_800DB078[(*(u8 **)(b + (a0 << 2)))[0x83]].p190 + 0x108) == 0;
    }
    if (r) {
        func_8009B0D8(D_800DB078[(*(u8 **)(D_800DDB30 + (a0 << 2)))[0x83]].p190, *(s16 *)(D_800DDB30 + 0x6A4), 0);
    }
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D6854(s32 a0, u8 *a1) {
    u8 *b;
    u8 *e;
    s32 k;
    func_800D29A8(a1, 2, 0, 2);
    b = D_800DDB30;
    k = *(s16 *)(b + 0x6A4) << 2;
    e = *(u8 **)(b + k);
    if (e[0x83] != 0xFF) {
        func_8009B0D8(D_800DB078[e[0x83]].p190, *(s16 *)(b + 0x6A6), 0);
    }
    return D_800D9624[a1[0]];
}

extern u16 D_800DA616;
u8 func_800D68FC(s32 a0, u8 *a1) {
    u8 i;
    s16 f = 0;
    func_800D29A8(a1, 2, 0, 2);
    i = func_800D4138(a0);
    if (a1[1]) {
        D_800DA616 &= func_800BC56C(i);
        f = 1;
    } else {
        D_800DA616 |= func_800BC54C(i);
    }
    D_800DB078[i].h1CC = f;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D69D4(s32 a0, u8 *a1) {
    s32 z;
    func_800D29A8(a1, 2, 0, 2);
    z = a1[1] == 0;
    D_800DB078[func_800D4138(a0)].h1CA = z;
    return D_800D9624[a1[0]];
}

void func_800D6A68(void) {
}

void func_800D6A70(void) {
}

void func_800D6A78(void) {
}

extern u8 D_800DDB60_a[] asm("D_800DDB60");
u8 func_800D6A80(s32 a0, u8 *a1) {
    s32 v = 0xFF;
    s32 i = 6;
    u8 *p = D_800DDB60_a + i;
    do {
        *p-- = v;
    } while (--i >= 0);
    D_800DDB60_a[0] = (*(u8 **)(D_800DDB30 + (a0 << 2)))[0x83];
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D6AE4(s32 a0, u8 *a1) {
    s32 i;
    func_800D29A8(a1, 1, 0, 1);
    for (i = 0; i < 3; i++) {
        D_800DB078[i].b434 = D_800DB078[i].b435 = D_800DDB30[0x6A4];
    }
    return D_800D9624[a1[0]];
}

extern u8 D_8006EBBC;
u8 func_800D6B60(s32 a0, u8 *a1) {
    D_8006EBBC = 1;
    return D_800D9624[a1[0]];
}

u8 func_800D6B88(s32 a0, u8 *a1) {
    D_800DDB30[0x831] = a1[1];
    return D_800D9624[a1[0]];
}

extern u8 D_800DDD31;
u8 func_800D6BB8(s32 a0, u8 *a1) {
    D_800DDD31 = a1[1];
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
extern u8 D_8006EBC1;
u8 func_800D6BE0(s32 a0, u8 *a1) {
    func_800D29A8(a1, 1, 0, 1);
    D_8006EBC1 = ((s8 *)D_800DDB30)[0x6A4] - 0x80;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D6C40(s32 a0, u8 *a1) {
    u8 k;
    u8 *b;
    func_800D29A8(a1, 1, 0, 1);
    b = D_800DDB30;
    if (*(s16 *)(b + 0x6A4) == 0xE9) {
        k = (*(u8 **)(b + (a0 << 2)))[0x83];
    } else {
        k = b[0x6A4] + 0x20;
    }
    D_800DDD38[k].w14 |= 0x80000000;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D6D00(s32 a0, u8 *a1) {
    S800DB1E4 *s;
    s32 v;
    func_800D29A8(a1, 2, 0, 1);
    s = &D_800DB1E4[func_800D4138(a0)];
    s->b2F = s->b53 = D_800DDB30[0x6A4];
    v = *(s16 *)(D_800DDB30 + 0x6A4);
    *(s16 *)(s->p24 + 0xA6) = v * 64;
    return D_800D9624[a1[0]];
}

u8 func_800D6DAC(s32 a0, u8 *a1) {
    u8 *b;
    u8 k;
    u8 *q;
    u8 *c;
    u8 fill;
    s32 i;
    u8 *p;

    func_800D29A8(a1, 1, 0, 1);

    b = D_800DDB30;
    if (*(s16 *)(b + 0x6A4) == 0xE9) {
        q = (u8 *)((u8 **)b + a0);
        k = ((u8 **)q)[0][0x83];
    } else {
        k = b[0x6A4] + 0x21;
    }

    fill = 0xFF;
    i = 6;
    p = D_800DDB60_a + i;
    for (; i >= 0; i--) {
        *p-- = fill;
    }

    c = (u8 *)((u8 **)D_800DDB30 + k);
    D_800DDB60 = ((u8 **)c)[0][0x83];

    return D_800D9624[a1[0]];
}

u8 func_800D6E88(s32 a0, u8 *a1) {
    u8 *b;
    s16 r;
    s32 m = ((*(u16 *)(D_800DDB30 + 0xDA) << 16) + *(u16 *)(D_800DDB30 + 0xD8)) / 60;
    func_800D29A8(a1, 3, 0, 1);
    b = D_800DDB30;
    r = m >= *(s16 *)(b + 0x6A8) * 3600 + *(s16 *)(b + 0x6A6);
    *(s16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = r;
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
extern u16 D_8006EBB4;
u8 func_800D6F68(s32 a0, u8 *a1) {
    func_800D29A8(a1, 1, 0, 1);
    D_8006EBB4 |= *(u16 *)(D_800DDB30 + 0x6A4);
    return D_800D9624[a1[0]];
}

typedef struct { u8 p[0x84]; s16 h84[0x310]; s16 h6A4[6]; } Bt_h6FCC;
extern Bt_h6FCC *D_800DDB30_h6FCC asm("D_800DDB30");
extern u8 D_800D9624_h6FCC[] asm("D_800D9624");
extern void func_800D29A8_h6FCC(u8 *, s32, s32, s32) asm("func_800D29A8");
u8 func_800D6FCC(s32 a, u8 *b) {
    s32 i, n;

    func_800D29A8_h6FCC(b, 6, 0, 1);
    for (i = 0, n = 0; i < 6; i++) {
        if (D_800DDB30_h6FCC->h6A4[i] != 0xFF) {
            D_800DDB30_h6FCC->h84[n + 8] = D_800DDB30_h6FCC->h6A4[i];
            n++;
        }
    }
    for (; n < 6; n++) {
        D_800DDB30_h6FCC->h84[n + 8] = 0xFF;
    }
    return D_800D9624_h6FCC[*b];
}

void func_800D29A8(u8 *, s32, s32, s32);
u8 func_800D7090(s32 a0, u8 *a1) {
    u8 **pp;
    func_800D29A8(a1, 1, 0, 1);
    pp = (u8 **)D_800DDB30 + a0;
    (*pp)[0x1A7] = D_800DDB30[0x6A4];
    return D_800D9624[a1[0]];
}

extern u8 D_800D8AB0[];
typedef struct { u8 pad[4]; s16 h4, h6, h8; u8 pad2[0x26]; } SD7104;
extern SD7104 D_800DDD38_g[] asm("D_800DDD38");
void func_800D7104(s32 a0, u8 *a1, s32 a2) {
    u8 *b = D_800DDB30;
    u8 k;
    S800DB1E4 *s;
    if (*(s16 *)(b + 0x6A4) == 0xE9) k = (*(u8 **)(b + (a0 << 2)))[0x83];
    else k = b[0x6A4] + 0x20;
    s = &D_800DB1E4[k];
    if (a2 & 0xFF) {
        S800DB1E4 *t = &D_800DB1E4[(u8)(D_800D8AB0[*(s16 *)(D_800DDB30 + 0x6A6)] - 1)];
        *(s32 *)(s->p24 + 0x84) = *(s32 *)(t->p24 + 0x84) - 0x200000;
        *(s32 *)(s->p24 + 0x88) = *(s32 *)(t->p24 + 0x88);
        *(s32 *)(s->p24 + 0x8C) = *(s32 *)(t->p24 + 0x8C);
    }
    D_800DDD38_g[k].h4 = *(s32 *)(s->p24 + 0x84) >> 12;
    D_800DDD38_g[k].h6 = *(s32 *)(s->p24 + 0x88) >> 12;
    D_800DDD38_g[k].h8 = *(s32 *)(s->p24 + 0x8C) >> 12;
}

void func_800D29A8(u8 *, s32, s32, s32);
void func_800D7104(s32, u8 *, s32);
u8 func_800D724C(s32 a0, u8 *a1) {
    func_800D29A8(a1, 2, 0, 1);
    func_800D7104(a0, a1, 1);
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
void func_800D7104(s32, u8 *, s32);
extern u8 D_800DB035;
u8 func_800D72B0(s32 a0, u8 *a1) {
    if (D_800DB035) {
        func_800D29A8(a1, 1, 0, 1);
        func_800D7104(a0, a1, 0);
    }
    return D_800D9624[a1[0]];
}

void func_800D29A8(u8 *, s32, s32, s32);
extern u8 D_800DAE55;
u8 func_800D7320(s32 a0, u8 *a1) {
    func_800D29A8(a1, 1, 0, 1);
    D_800DAE55 = D_800DDB30[0x6A4];
    return D_800D9624[a1[0]];
}

void func_800D39E4(void);
extern u8 D_800DDD30;
u8 func_800D737C(s32 a0, u8 *a1) {
    S800DAF20 *d;
    if (D_800DDD30 == 1) {
        return 0;
    }
    d = &D_800DAF20;
    if (d->b115 == 0 || d->b103 >= 5) {
        d->h116 = -2;
        return 0;
    }
    func_800D39E4();
    D_800DDD30 = 1;
    return D_800D9624[a1[0]];
}

typedef struct { u8 p[0x88]; u16 h88, h8A, h8C, h8E, h90, h92; u8 p1[0x7A5]; u8 b839; } Tl_h741C;
typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x40A]; } Pp_h741C;
extern void func_800D29A8_h741C(u8 *, s32, s32, s32) asm("func_800D29A8");
extern u8 D_800DA984_h741C asm("D_800DA984");
extern struct { Tl_h741C * v; } D_800DDB30_b_s asm("D_800DDB30");
#define D_800DDB30_h741C D_800DDB30_b_s.v
extern Pp_h741C D_800DB078_h741C[] asm("D_800DB078");
extern s32 func_800D4138_h741C(u8) asm("func_800D4138");
extern s16 D_800D9608_h741C asm("D_800D9608");
extern s16 D_800D960A_h741C asm("D_800D960A");
extern s16 D_800D960C_h741C asm("D_800D960C");
extern s16 D_800D960E_h741C asm("D_800D960E");
extern s16 D_800D9610_h741C asm("D_800D9610");
extern s16 D_800D9612_h741C asm("D_800D9612");
extern u8 D_800D9624_h741C[] asm("D_800D9624");
u8 func_800D741C(s32 a, u8 *s) {
    s32 n;

    func_800D29A8_h741C(s, 2, 0, 1);
    n = 0;
    if (D_800DA984_h741C != 0xFF) {
        return D_800D9624_h741C[*s];
    }
    {
        s16 y = D_800DDB30_h741C->h92 + (D_800DDB30_h741C->h88 + D_800DDB30_h741C->h8A);
        s16 x = D_800DDB30_h741C->h90 + (D_800DDB30_h741C->h8C + D_800DDB30_h741C->h8E);
        switch (D_800DB078_h741C[(u8)func_800D4138_h741C((u8)a)].b2D) {
        case 0x2B:
            if (x >= y) {
                if (x >= D_800D9608_h741C) {
                    n = D_800DDB30_h741C->b839 = 128;
                }
            } else if (y >= D_800D960A_h741C) {
                n = D_800DDB30_h741C->b839 = 129;
            }
            break;
        case 0x2C:
            if (x >= y) {
                if (x >= D_800D960C_h741C) {
                    n = D_800DDB30_h741C->b839 = 130;
                }
            } else if (y >= D_800D960E_h741C) {
                n = D_800DDB30_h741C->b839 = 131;
            }
            break;
        case 0x2D:
            if (x >= y) {
                if (x >= D_800D9610_h741C) {
                    n = D_800DDB30_h741C->b839 = 132;
                }
            } else if (y >= D_800D9612_h741C) {
                n = D_800DDB30_h741C->b839 = 133;
            }
            break;
        }
        *(s16 *)((u8 *)D_800DDB30_h741C + (((s[2] << 8) | s[1]) & 0xFFFE) + 0x84) = n;
    }
    return D_800D9624_h741C[*s];
}

typedef struct { u8 pad0[0x84]; u8 b84[7]; } SA9B8x;
extern SA9B8x D_800DA9B8_x asm("D_800DA9B8");
extern u8 D_800D9614[];
extern u8 D_800DB050;
u8 func_800D7678(s32 a0, u8 *a1) {
    s16 r = 1;
    s32 i;
    u8 *b;
    func_800D29A8(a1, 2, 0, 1);
    for (i = 0; i < 7; i++) {
        if (D_800DA9B8_x.b84[i] != D_800D9614[i]) {
            r = 0;
            break;
        }
    }
    b = D_800DDB30;
    *(s16 *)(b + (((a1[2] << 8) | a1[1]) & 0xFFFE) + 0x84) = r;
    if (r) D_800DB050 = 0;
    return D_800D9624[a1[0]];
}

typedef struct { u16 h0[0x20]; u8 b40[0x20], b60[0x20]; u8 b80, b81, b82, b83; u8 p[0x105]; u8 b189, b18A, b18B; u8 p1[0x16]; u8 b1A2, b1A3, b1A4, b1A5, b1A6, b1A7; s32 w1A8; } Un_h7748;
typedef struct { Un_h7748 *p[0x20]; u8 *w80; u16 h84[0x300]; u8 b684[0x20]; s16 h6A4[0x20]; } Db_h7748;
typedef struct { u8 p[0x84]; u8 b84[8]; } B9_h7748;
extern s32 func_800D7748_h7748(s32, u8 *) asm("func_800D7748");
extern B9_h7748 D_800DA9B8_h7748 asm("D_800DA9B8");
extern u8 D_800D9614_h7748[] asm("D_800D9614");
extern u8 D_800D961C_h7748[] asm("D_800D961C");
extern u8 D_800D9624_h7748[] asm("D_800D9624");
extern Db_h7748 *D_800DDB30_h7748 asm("D_800DDB30");
extern void func_800D29A8_h7748(u8 *, u8, u8, u8) asm("func_800D29A8");
s32 func_800D7748_h7748(s32 a, u8 *s)
{
  int new_var;
  s32 i;
  s32 k;
  s32 n;
  s16 r;
  u8 f = 1;
  func_800D29A8_h7748(s, 2, 0, 1);
  for (i = 6; i >= 0; i--)
  {
    if (D_800DA9B8_h7748.b84[i] == 5)
    {
      i++;
      f = 0;
      break;
    }
  }

  new_var = 8;
  if (i == 7)
  {
    r = 3;
  }
  else
    if (f)
  {
    r = 4;
  }
  else
  {
    f = 1;
    k = 1;
    for (n = 0; i < 7; n++, i++, k++)
    {
      if (D_800DA9B8_h7748.b84[i] != D_800D9614_h7748[k])
      {
        r = 4;
        if (D_800DA9B8_h7748.b84[i] == 0)
        {
          r = D_800D9614_h7748[k] - 1;
        }
        f = 0;
        break;
      }
    }

    if (f)
    {
      if (n != 6)
      {
        r = D_800D9614_h7748[k] - 1;
      }
      else
      {
        r = 6;
      }
    }
  }
  if (D_800DDB30_h7748->h6A4[1] == 0)
  {
    r = D_800D961C_h7748[r] - 1;
  }
  *((u16 *) ((((u8 *) D_800DDB30_h7748) + (((s[2] << new_var) | s[1]) & 0xFFFE)) + 0x84)) = r;
  return D_800D9624_h7748[s[0]];
}

void func_800D78F0(void) {
}

void func_800D78F8(void) {
}

void func_800D7900(void) {
}

void func_800D7908(void) {
}

void func_800D7910(void) {
}

void func_800D7918(void) {
}

void func_800D7920(void) {
}

void func_800D7928(void) {
}

void func_800D7930(void) {
}

void func_800D7938(void) {
}

void func_800D7940(void) {
}

void func_800D7948(void) {
}

void func_800D7950(void) {
}

void func_800D7958(void) {
}

void func_800D7960(void) {
}

void func_800D7968(void) {
}

void func_800D7970(void) {
}

void func_800D7978(void) {
}

void func_800D7980(void) {
}

void func_800D7988(void) {
}

void func_800D7990(void) {
}

void func_800D7998(void) {
}

void func_800D79A0(void) {
}

void func_800D79A8(void) {
}

void func_800D79B0(void) {
}

void func_800D79B8(void) {
}

void func_800D79C0(void) {
}

void func_800D79C8(void) {
}

void func_800D79D0(void) {
}

void func_800D79D8(void) {
}

void func_800D79E0(void) {
}

void func_800D79E8(void) {
}

void func_800D79F0(void) {
}

void func_800D79F8(void) {
}

void func_800D7A00(void) {
}

void func_800D7A08(void) {
}

void func_800D7A10(void) {
}

void func_800D7A18(void) {
}

void func_800D7A20(void) {
}

void func_800D7A28(void) {
}

void func_800D7A30(void) {
}

void func_800D7A38(void) {
}

void func_800D7A40(void) {
}

void func_800D7A48(void) {
}

void func_800D7A50(void) {
}

void func_800D7A58(void) {
}

void func_800D7A60(void) {
}

void func_800D7A68(void) {
}

void func_800D7A70(void) {
}

void func_800D7A78(void) {
}

void func_800D7A80(void) {
}

void func_800D7A88(void) {
}

void func_800D7A90(void) {
}

void func_800D7A98(void) {
}

void func_800D7AA0(void) {
}

void func_800D7AA8(void) {
}

void func_800D7AB0(void) {
}

void func_800D7AB8(void) {
}

void func_800D7AC0(void) {
}

void func_800D7AC8(void) {
}

void func_800D7AD0(void) {
}

void func_800D7AD8(void) {
}

void func_800D7AE0(void) {
}

void func_800D7AE8(void) {
}

void func_800D7AF0(void) {
}

void func_800D7AF8(void) {
}

void func_800D7B00(void) {
}

void func_800D7B08(void) {
}

void func_800D7B10(void) {
}

void func_800D7B18(void) {
}

void func_800D7B20(void) {
}

void func_800D7B28(void) {
}

void func_800D7B30(void) {
}

void func_800D7B38(void) {
}

void func_800D7B40(void) {
}

void func_800D7B48(void) {
}

void func_800D7B50(void) {
}

typedef struct { u8 b0, b1, b2, b3; } Pc_h7B58;
typedef struct { u8 p[0x84]; u16 h84[0x30]; } Bt_h7B58;
extern Pc_h7B58 D_800DA970_h7B58[] asm("D_800DA970");
extern Bt_h7B58 *D_800DDB30_h7B58 asm("D_800DDB30");
extern u16 func_800BC594_h7B58(u16, u8) asm("func_800BC594");
void func_800D7B58(void) {
    s32 i, j;

    for (i = 0; i < 3; i++) {
        if (D_800DA970_h7B58[i].b0 != 0x21) {
            for (j = 0; j < 8; j++) {
                if (func_800BC594_h7B58(D_800DA970_h7B58[i].b0, j)) {
                    D_800DDB30_h7B58->h84[i + 0x1C] = j;
                }
            }
        } else {
            D_800DDB30_h7B58->h84[i + 0x1C] = 6;
        }
    }
}

void func_800D7C38(void) {
}

extern u8 *D_800DDB30_b0 asm("D_800DDB30");
typedef struct 
{
  s16 h0;
  s16 h2;
  u8 pad1[0x20];
  u8 *p24;
  u8 pad1b[0x7];
  u8 b2F;
  u8 pad1c[0x2];
  s16 h32;
  u8 pad2[0x1F];
  u8 b53;
  u8 pad2b[0x3E4];
} S800DB1E4_l;
extern S800DB1E4_l D_800DB1E4_b0[] asm("D_800DB1E4");
typedef struct 
{
  u8 pad[4];
  s16 h4;
  s16 h6;
  s16 h8;
  u8 pad2[0x26];
} SD7C40;
extern SD7C40 D_800DDD38_h_b0[] asm("D_800DDD38");
void func_800D7C40(s32 a0)
{
  u8 **pp = (u8 **) (D_800DDB30_b0 + ((a0 & 0xFF) * 4));
  u8 *e = *pp;
  u8 *base;
  S800DB1E4_l *s = &D_800DB1E4_b0[e[0x83]];
  s32 d = (0xB - e[0x1A5]) * (*((s32 *) (e + 0x1A8)));
  s32 o;
  if (e[0x1A6])
  {
    *((s32 *) (s->p24 + 0x88)) += d;
  }
  else
  {
    *((s32 *) (s->p24 + 0x88)) -= d;
  }
  D_800DDD38_h_b0[(*pp)[0x83]].h6 = (*((s32 *) (s->p24 + 0x88))) >> 12;
  do  /* the do-while(0) block is needed: without it gcc schedules the global load late */
  {
    base = D_800DDB30_b0;
    o = (a0 & 0xFF) * 4;
    if ((--(*((u8 **) (base + o)))[0x1A5]) == 0)
    {
      (*((u8 **) (D_800DDB30_b0 + o)))[0x18B] = 2;
      (*((u8 **) (D_800DDB30_b0 + o)))[0x1A2] = 1;
    }
  }
  while (0);
}

extern u8 *D_800DDB5C;
void func_800D7C38_l(u8) asm("func_800D7C38");
void func_800D7C40_l(u8) asm("func_800D7C40");
void func_800D7D7C(void) {
    u32 i;
    for (i = 0; i < *(u32 *)(D_800DDB5C + 0x80); i++) {
        u8 *e = *(u8 **)(D_800DDB30 + (i << 2));
        if (e[0x18B] == 1) {
            switch (e[0x1A4]) {
            case 0:
                func_800D7C38_l(i);
                break;
            case 1:
            case 2:
                func_800D7C40_l(i);
                break;
            }
        }
    }
}

typedef struct { u16 h0[0x20]; u8 b40[0x20]; u8 b60[0x22]; u8 b82, b83; u8 p1[0x101]; u8 b185; u8 p2[3]; u8 b189, b18A; } Tk_h7E38;
typedef struct { Tk_h7E38 *t[32]; u8 p[0x7AE]; u8 b82E; u8 p1[0xA]; u8 b839; } Tl_h7E38;
typedef struct { u8 p[0x84]; u16 h84[32][32]; } T2_h7E38;
typedef struct { u8 p[0x11A]; u8 b11A; u8 p2[0x28]; u8 b143; } Gb_h7E38;
typedef struct { u8 p[0x2E]; u8 b2E; u8 p1[0x13D]; s16 h16C; u8 p2[0x42]; s32 w1B0; u8 p3[0x284]; } Pp_h7E38;
extern Gb_h7E38 D_800DAF20_h7E38 asm("D_800DAF20");
extern Tl_h7E38 *D_800DDB30_h7E38 asm("D_800DDB30");
extern T2_h7E38 *D_800DDB5C_h7E38 asm("D_800DDB5C");
extern Pp_h7E38 D_800DB078_h7E38[] asm("D_800DB078");
extern s32 func_800C82AC_h7E38(s32) asm("func_800C82AC");
extern s32 func_800D2CEC_h7E38(Tk_h7E38 *) asm("func_800D2CEC");
void func_800D7E38(void) {
    s32 c, i, j;
    u8 f, r;

    if (D_800DAF20_h7E38.b143 == 0) {
        f = 1;
        j = 0;
        c = D_800DDB30_h7E38->b82E;
        do {
            if (D_800DAF20_h7E38.b11A != 0xFF) {
                goto end;
            }
            if ((u8)func_800C82AC_h7E38((u8)c) != 0) {
                r = 1;
                for (i = 0; i < 0x20; i++) {
                    if (D_800DDB30_h7E38->t[i]->b83 == c) {
                        break;
                    }
                }
                if (D_800DB078_h7E38[c].h16C == 0) {
                    if (c < 3) {
                        if (!(D_800DB078_h7E38[c].w1B0 & 0x20100000) && D_800DDB30_h7E38->b839 == 0) {
                            r = 0;
                            D_800DB078_h7E38[c].h16C = D_800DB078_h7E38[c].b2E;
                        }
                    }
                    if (r) {
                        D_800DB078_h7E38[c].h16C = -1;
                        if (D_800DDB30_h7E38->t[i]->b185 == 0) {
                            u8 k;
                            Tk_h7E38 *m;
                            f = 0;
                            k = func_800D2CEC_h7E38(D_800DDB30_h7E38->t[i]);
                            m = D_800DDB30_h7E38->t[i];
                            m->b82 = 2;
                            D_800DDB30_h7E38->t[i]->b40[k] = 2;
                            D_800DDB30_h7E38->t[i]->h0[k] = D_800DDB5C_h7E38->h84[i][m->b82];
                            D_800DDB30_h7E38->t[i]->b60[k] = m->b82;
                            D_800DDB30_h7E38->t[i]->b185 = 1;
                            D_800DAF20_h7E38.b11A = D_800DDB30_h7E38->t[i]->b83;
                        }
                    }
                }
            }
            c++;
            if (c >= 9) {
                c = 0;
            }
            D_800DDB30_h7E38->b82E = c;
            j++;
            if (j >= 9) {
                f = 0;
            }
        } while (f);
    }
end:;
}

typedef struct { u8 p[0x7E]; u16 h7E; } W7_h80B8;
typedef struct { u8 p[0xB0]; u32 wB0, wB4; s16 hB8, hBA; u8 p0[0x10]; u16 hCC[0x50]; u8 p1[0x24]; W7_h80B8 *w190; u8 p2[0x34]; u16 h1C8, h1CA, h1CC, h1CE, h1D0, h1D2; u16 h1D4[0x50]; u8 p3[0xE2]; u8 b356; u8 p4[0xE1]; } Pl_h80B8;
typedef struct { u16 h0[0x20]; u8 b40[0x20], b60[0x20]; u8 b80, b81, b82, b83; u8 p[0x105]; u8 b189, b18A, b18B; u8 p1[0x16]; u8 b1A2, b1A3, b1A4, b1A5, b1A6, b1A7; s32 w1A8; } Un_h80B8;
typedef struct { Un_h80B8 *p[0x20]; u8 *w80; u16 h84[0x300]; u8 b684[0x20]; s16 h6A4[0x20]; } Db_h80B8;
extern void func_800D80B8_h80B8(void) asm("func_800D80B8");
extern Db_h80B8 *D_800DDB30_h80B8 asm("D_800DDB30");
extern Pl_h80B8 D_800DB078_h80B8[] asm("D_800DB078");
extern u16 D_800DDF40_h80B8 asm("D_800DDF40");
extern Db_h80B8 *D_800DDB5C_h80B8 asm("D_800DDB5C");
extern u16 func_800BC594_h80B8(u16, u8) asm("func_800BC594");
extern u16 func_800D2CEC_h80B8(Un_h80B8 *) asm("func_800D2CEC");
void func_800D80B8_h80B8(void)
{
  s32 i;
  s32 j;
  u8 r;
  Un_h80B8 *u;
  for (i = 3; i < 9; i++)
  {
    if (func_800BC594_h80B8(D_800DDF40_h80B8, i))
    {
      for (j = 0; j < 0x20; j++)
      {
        if (D_800DDB30_h80B8->p[j]->b83 == i)
        {
          break;
        }
      }

      if ((D_800DB078_h80B8[i].hB8 == 0) || (D_800DB078_h80B8[i].wB0 & 0x80))
      {
        if (D_800DDB30_h80B8->p[j]->b189 == 0)
        {
          r = func_800D2CEC_h80B8(D_800DDB30_h80B8->p[j]);
          u = D_800DDB30_h80B8->p[j];
          u->b82 = 3;
          D_800DDB30_h80B8->p[j]->b40[r] = 0;
          D_800DDB30_h80B8->p[j]->h0[r] = *((u16 *) ((((u8 *) D_800DDB5C_h80B8) - (-((u->b82 * 2) + (j * 64)))) + 0x84));
          D_800DDB30_h80B8->p[j]->b60[r] = u->b82;
          D_800DDB30_h80B8->p[j]->b189 = 1;
        }
      }
    }
  }

}

typedef struct { u8 p[0xEF]; u8 bEF[9]; u8 p1[0x1D]; u8 b115; u8 p2[4]; u8 b11A; u8 p3[7]; u8 b122; } Gb_h823C;
typedef struct { u16 h0[0x20]; u8 b40[0x20]; u8 b60[0x20]; u8 p0[2]; u8 b82, b83; u8 p[0x105]; u8 b189, b18A; } Tk_h823C;
typedef struct { u8 p[0x84]; u16 h84[1]; } Tb_h823C;
typedef struct { Tk_h823C *t[32]; } Tp_h823C;
typedef struct { u8 p[0x84]; u16 h84[32][32]; } Hs_h823C;
extern Gb_h823C D_800DAF20_h823C asm("D_800DAF20");
extern u8 D_800DDFE8_h823C[] asm("D_800DDFE8");
extern u8 D_800DB042_h823C asm("D_800DB042");
extern Tp_h823C *D_800DDB30_h823C asm("D_800DDB30");
extern u8 func_800C82AC_h823C(u8) asm("func_800C82AC");
extern u8 func_800D2CEC_h823C(Tk_h823C *) asm("func_800D2CEC");
extern Hs_h823C *D_800DDB5C_h823C asm("D_800DDB5C");
extern u8 D_800DB03A_h823C asm("D_800DB03A");
void func_800D823C(void) {
    s32 i, j;
    Tk_h823C *t;
    u8 k;

    if (D_800DAF20_h823C.b11A == 0xFF && D_800DAF20_h823C.b115 != 0) {
        if (D_800DAF20_h823C.b122 == 1) {
            for (j = 0; j < 9; j++) {
                D_800DDFE8_h823C[j] = D_800DAF20_h823C.bEF[j];
            }
            D_800DB042_h823C = 2;
        }
        if (D_800DAF20_h823C.b122 == 2) {
            if (D_800DDFE8_h823C[0] == 0xFF) {
                D_800DAF20_h823C.b122 = 0;
                return;
            }
            for (i = 0; i < 0x20; i++) {
                if (D_800DDB30_h823C->t[i]->b83 == D_800DDFE8_h823C[0]) {
                    break;
                }
            }
            if (D_800DDB30_h823C->t[i]->b18A == 0 && D_800DDB30_h823C->t[i]->b189 == 0) {
                if (func_800C82AC_h823C(D_800DDFE8_h823C[0]) != 0) {
                    k = func_800D2CEC_h823C(D_800DDB30_h823C->t[i]);
                    t = D_800DDB30_h823C->t[i];
                    t->b82 = 4;
                    D_800DDB30_h823C->t[i]->b40[k] = 1;
                    D_800DDB30_h823C->t[i]->h0[k] = D_800DDB5C_h823C->h84[i][t->b82];
                    D_800DDB30_h823C->t[i]->b60[k] = t->b82;
                    D_800DDB30_h823C->t[i]->b18A = 1;
                    D_800DB03A_h823C = D_800DDB30_h823C->t[i]->b83;
                }
                for (j = 0; j < 8; j++) {
                    D_800DDFE8_h823C[j] = D_800DDFE8_h823C[j + 1];
                }
            }
        }
    }
}

typedef struct { u16 h0[0x40]; u8 b80; } Mo_h8484;
typedef struct { Mo_h8484 *w0[32]; u8 *w80; u8 p[0x600]; u8 b684[1]; } Tl_h8484;
typedef struct { u8 p[0x80]; u32 w80; } Ct_h8484;
typedef struct { u8 p[0x100]; u8 b100; u8 p0[2]; u8 b103; u8 p1[0x1E]; u8 b122; u8 p2[0x19]; u8 b13C; } Gl_h8484;
typedef u16 (*Fn_h8484)(s32);
extern s32 D_800D9AA0_h8484 asm("D_800D9AA0");
extern Gl_h8484 D_800DAF20_h8484 asm("D_800DAF20");
extern void func_800D80B8_h8484(void) asm("func_800D80B8");
extern void func_800D823C_h8484(void) asm("func_800D823C");
extern u8 D_800DDD30_h8484 asm("D_800DDD30");
extern void func_800D7E38_h8484(void) asm("func_800D7E38");
extern void func_800D7B58_h8484(void) asm("func_800D7B58");
extern Ct_h8484 *D_800DDB5C_h8484 asm("D_800DDB5C");
extern u32 D_800DDFD8_h8484 asm("D_800DDFD8");
extern u32 D_800DDFDC_h8484 asm("D_800DDFDC");
extern Tl_h8484 *D_800DDB30_h8484 asm("D_800DDB30");
extern Fn_h8484 D_800D970C_h8484[] asm("D_800D970C");
extern u16 func_800D294C_h8484(Mo_h8484 *) asm("func_800D294C");
extern void func_800D7D7C_h8484(void) asm("func_800D7D7C");
static __inline__ s32 chk_h8484(s32 x) {
    s32 r = 1;
    if (x == 0) {
        r = 1;
    }
    if (x < 0) {
        r = 1;
    }
    return r;
}
void func_800D8484(void) {
    s32 k;

    if (D_800D9AA0_h8484 != 0 && D_800DAF20_h8484.b103 != 4 && D_800DAF20_h8484.b100 != 0) {
        func_800D80B8_h8484();
        func_800D823C_h8484();
        if (D_800DAF20_h8484.b122 == 0 && D_800DAF20_h8484.b13C == 0 && D_800DDD30_h8484 == 0) {
            func_800D7E38_h8484();
        }
    }
    func_800D7B58_h8484();
    if (chk_h8484(k)) { /* FAKE: always true; keeps the loop where the original has it */
        for (D_800DDFD8_h8484 = 0; D_800DDFD8_h8484 < D_800DDB5C_h8484->w80; D_800DDFD8_h8484++) {
            D_800DDFDC_h8484 = 0x40;
            k = D_800DDB30_h8484->b684[D_800DDFD8_h8484];
            if (k != 0xFF) {
                Mo_h8484 *m = D_800DDB30_h8484->w0[k];
                do {
u16 t = func_800D294C_h8484(m);
Tl_h8484 *q = D_800DDB30_h8484;
s32 v;
if (q->w80[t] == 0) {
D_800DDFDC_h8484 = 1;
}
v = (s32)q->w80;
v += t;
v = ((s32 (*)(s32))D_800D970C_h8484[*(u8 *)v])(k);
                    if ((u16)v == 0x7FFF) {
                        D_800DDFDC_h8484 = 0;
                        break;
                    }
                    m->h0[m->b80] += v;
                } while (--D_800DDFDC_h8484 != 0);
            }
        }
    }
    func_800D7D7C_h8484();
    D_800D9AA0_h8484 = 1;
}
