#include "common.h"

extern s32 D_8007EE20[];
extern s32 D_1F80000C;
extern s32 D_1F800014;
extern s32 D_8007EE1C;
extern u8 D_800635E4[];
extern s32 D_8007EE40[];
extern u8 D_805F5F78[];
extern u8 D_806097F8[];
extern s32 D_8007EE38;
extern s32 D_8006B3FC;

void func_8003CB78(s32 size, s32 arg1) {
    s32 p;
    D_8007EE1C = size;
    func_8003DB78(D_800635E4);
    p = func_8003D8F4(size * 2, arg1, 1);
    D_8007EE20[0] = p;
    D_8007EE20[1] = p + size;
    D_8007EE40[0] = (s32)D_805F5F78;
    D_8007EE40[1] = (s32)D_806097F8;
    D_1F800014 = p;
    D_8007EE38 = p;
    D_8006B3FC = 0;
    D_1F80000C = p + D_8007EE1C;
}

extern s32 D_8007EE30[];
extern s32 D_8007EE28[];
extern s32 D_8007EE18;
void func_8003CC2C(s32 i) {
    s32 v;
    D_8007EE30[1] = D_8007EE38;
    D_8007EE30[0] = D_1F800014;
    v = D_8007EE20[i];
    D_8007EE28[0] = i;
    D_8007EE18 = D_8007EE40[i];
    D_1F800014 = v;
    D_8007EE38 = v;
    D_1F80000C = v + D_8007EE1C - D_8006B3FC - 0x400;
}

extern s32 D_8007EE20[];
extern s32 D_1F80000C;
extern s32 D_1F800014;
void func_8003D504(s32);
void func_8003CCB0(void) {
    func_8003D504(D_8007EE20[0]);
    D_8007EE20[0] = 0;
    D_8007EE20[1] = 0;
    D_1F80000C = 0;
    D_1F800014 = 0;
}

typedef struct { s32 a, b; } P8CCF8;
extern P8CCF8 *D_1F800014_p asm("D_1F800014");
void f_AddPrim_a(void *, void *) asm("AddPrim");
void func_8003CCF8(void *arg0, P8CCF8 *arg1) {
    P8CCF8 *p = D_1F800014_p;
    *p = *arg1;
    D_1F800014_p = p + 1;
    f_AddPrim_a(arg0, p);
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_8003CB78", D_800635E4);

INCLUDE_RODATA("asm/nonmatchings/game/unk_8003CB78", D_800635F4);

typedef struct Hd_hCD38 { struct Hd_hCD38 *next; u32 prev : 21, used : 3, rest : 8; } Hd_hCD38;
typedef struct { s16 x, y, w, h; } Rc_hCD38;
extern Hd_hCD38 *D_8007EE54_hCD38 asm("D_8007EE54");
extern Hd_hCD38 *D_8007EE48_hCD38 asm("D_8007EE48");
extern u8 D_8007EE5C_hCD38 asm("D_8007EE5C");
extern u32 D_8007EE50_hCD38 asm("D_8007EE50");
extern u8 D_8006B3F4_hCD38 asm("D_8006B3F4");
extern s8 D_8006B3EC_hCD38 asm("D_8006B3EC");
extern s32 D_8006B430_hCD38 asm("D_8006B430");
extern s32 D_8006B434_hCD38 asm("D_8006B434");
extern u8 D_805EDE78_hCD38[] asm("D_805EDE78");
extern void func_8033B4B4_hCD38() asm("func_8033B4B4");
extern void func_80029DD8_hCD38() asm("func_80029DD8");
extern void func_803395E8_hCD38() asm("func_803395E8");
extern s32 func_8003D9E0_hCD38() asm("func_8003D9E0");
extern void func_8033C9A8_hCD38(Hd_hCD38 *) asm("func_8033C9A8");
extern void func_8033CB60_hCD38(Hd_hCD38 *) asm("func_8033CB60");
extern void func_8033CAA0_hCD38() asm("func_8033CAA0");
extern void func_8003F528_hCD38() asm("func_8003F528");
extern void ClearImage_hCD38(Rc_hCD38 *, s32, s32, s32) asm("ClearImage");
extern void DrawSync_hCD38(s32) asm("DrawSync");
extern void VSync_hCD38(s32) asm("VSync");
#define DEBUG_ON_hCD38 (D_8006B3F4_hCD38 != 0 && D_8006B3EC_hCD38 != 0)
#define LINK_hCD38(p) (((u32)(p) & 0x7FFFFF) >> 2)
typedef struct { Hd_hCD38 *next; u32 w; } Hw_hCD38;
/* Allocate a heap block, from the bottom (dir 0) or the top. */
s32 func_8003CD38(s32 size, s32 dir) {
    Hd_hCD38 *h, *n, *g, *x;
    s32 p;
    u32 w;
    u32 w3;

    if (DEBUG_ON_hCD38) {
        func_8033B4B4_hCD38();
    }
    if (size & 3) {
        size &= ~3;
        size += 4;
    }
    if (dir == 0) {
        h = D_8007EE54_hCD38;
        do {
            if (h->used == 0) {
                n = h->next;
                p = (s32)(h + 1);
                if ((s32)n - p >= size) {
                    w3 = (((Hw_hCD38 *)h)->w & 0xFF1FFFFF) | ((D_8007EE5C_hCD38 & 7) << 21);
                    do {} while (0); /* FAKE: only steers scheduling */
                    p = size + 8;
                    ((Hw_hCD38 *)h)->w = w3;
                    do {} while (0); /* FAKE: only steers scheduling */
                    x = n;
                    g = (Hd_hCD38 *)((u8 *)h + p);
                    if (x != g && (u32)((u8 *)x - (u8 *)g) >= 8) {
                        g->used = 0;
                        w = (u32)h->next;
                        g->next = (Hd_hCD38 *)w;
                        g->prev = LINK_hCD38(h);
                        x = h->next;
                        n->prev = LINK_hCD38(g);
                        h->next = g;
                    }
                    if (DEBUG_ON_hCD38) {
                        func_8033C9A8_hCD38(h);
                        func_8033CAA0_hCD38();
                    }
                    goto done;
                }
            }
            h = h->next;
            if (h == D_8007EE48_hCD38) {
                func_8003D9E0_hCD38();
                func_80029DD8_hCD38("\203\201\203\202\203\212\202\252\202\313\202\245\201I\ntotal %6x\n\215\305\221\345    %6x\n\227v\213\201    %6x\n", D_8006B430_hCD38, D_8006B434_hCD38, size);
                __asm__ volatile("addu $8,%0,$0\n\tsw $29,0($8)\n\taddiu $8,$8,-4\n\taddu $29,$8,$0" : : "r"(D_805EDE78_hCD38) : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "memory");
                func_803395E8_hCD38();
                __asm__ volatile("addiu $29,$29,4\n\tlw $29,0($29)" : : : "memory");
                return 0;
            }
        } while (1);
    } else {
        h = D_8007EE48_hCD38;
lp2:
        if (h->prev == 0) {
            func_8003D9E0_hCD38();
            func_80029DD8_hCD38("\203\201\203\202\203\212\202\252\202\313\202\245\201I\ntotal %6x\n\215\305\221\345    %6x\n\227v\213\201    %6x\n", D_8006B430_hCD38, D_8006B434_hCD38, size);
            __asm__ volatile("addu $8,%0,$0\n\tsw $29,0($8)\n\taddiu $8,$8,-4\n\taddu $29,$8,$0" : : "r"(D_805EDE78_hCD38) : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "memory");
            func_803395E8_hCD38();
            __asm__ volatile("addiu $29,$29,4\n\tlw $29,0($29)" : : : "memory");
            return 0;
        }
        h = (Hd_hCD38 *)(((h->prev & 0x7FFFFF) << 2) | 0x80000000);
        if (h->used == 0) {
            n = h->next;
            p = (s32)(h + 1);
            if ((s32)n - p >= size) {
                g = (Hd_hCD38 *)((u8 *)n - (size + 8));
                if (g != h && (u32)((u8 *)g - (u8 *)h) >= 8) {
                    g->next = n;
                    g->prev = LINK_hCD38(h);
                    n->prev = LINK_hCD38(g);
                    h->next = g;
                    x = g;
                    h = x;
                }
                /* h->used = D_8007EE5C. FAKE: g, w and x are reused for it, which decides their registers */
                g = (Hd_hCD38 *)0xFF1FFFFF;
                x = (Hd_hCD38 *)(u32)D_8007EE5C_hCD38;
                w = ((Hw_hCD38 *)h)->w;
                w &= (u32)g;
                x = (Hd_hCD38 *)((u32)x & 7);
                x = (Hd_hCD38 *)((u32)x << 21);
                w |= (u32)x;
                ((Hw_hCD38 *)h)->w = w;
                if (DEBUG_ON_hCD38) {
                    func_8033C9A8_hCD38(h);
                    func_8033CAA0_hCD38();
                }
                goto done;
            }
        }
        goto lp2;
    }
    if (DEBUG_ON_hCD38) {
        func_8033C9A8_hCD38(h);
        func_8033CAA0_hCD38();
    }
done:
    return (s32)(h + 1);
}

typedef struct Hd_hD070 { struct Hd_hD070 *next; u32 prev : 21, used : 3, rest : 8; } Hd_hD070;
typedef struct { s16 x, y, w, h; } Rc_hD070;
extern Hd_hD070 *D_8007EE54_hD070 asm("D_8007EE54");
extern Hd_hD070 *D_8007EE48_hD070 asm("D_8007EE48");
extern u8 D_8007EE5C_hD070 asm("D_8007EE5C");
extern u32 D_8007EE50_hD070 asm("D_8007EE50");
extern u8 D_8006B3F4_hD070 asm("D_8006B3F4");
extern s8 D_8006B3EC_hD070 asm("D_8006B3EC");
extern s32 D_8006B430_hD070 asm("D_8006B430");
extern s32 D_8006B434_hD070 asm("D_8006B434");
extern u8 D_805EDE78_hD070[] asm("D_805EDE78");
extern void func_8033B4B4_hD070() asm("func_8033B4B4");
extern void func_80029DD8_hD070() asm("func_80029DD8");
extern void func_803395E8_hD070() asm("func_803395E8");
extern s32 func_8003D9E0_hD070() asm("func_8003D9E0");
extern void func_8033C9A8_hD070(Hd_hD070 *) asm("func_8033C9A8");
extern void func_8033CB60_hD070(Hd_hD070 *) asm("func_8033CB60");
extern void func_8033CAA0_hD070() asm("func_8033CAA0");
extern void func_8003F528_hD070() asm("func_8003F528");
extern void ClearImage_hD070(Rc_hD070 *, s32, s32, s32) asm("ClearImage");
extern void DrawSync_hD070(s32) asm("DrawSync");
extern void VSync_hD070(s32) asm("VSync");
#define DEBUG_ON_hD070 (D_8006B3F4_hD070 != 0 && D_8006B3EC_hD070 != 0)
#define LINK_hD070(p) (((u32)(p) & 0x7FFFFF) >> 2)
/* Allocate a heap block at a fixed address. */
void *func_8003D070(s32 size, s32 addr) {
    u32 nw;
Hd_hD070 *h, *n, *g, *x, *r1;
Hd_hD070 *b = (Hd_hD070 *)(addr - 8);
u32 ra, t, k7;

__asm__ volatile("sw $31,0(%0)" : : "r"(&ra) : "memory");
{ u32 k = 7; D_8007EE5C_hD070 = k; }
D_8007EE50_hD070 = ra;
if (DEBUG_ON_hD070) {
func_8033B4B4_hD070();
}
if (size & 3) {
size &= ~3;
size += 4;
}
h = D_8007EE48_hD070;
while (1) {
if (h->prev == 0) {
if (D_8006B3F4_hD070 == 0) {
Rc_hD070 r;
r.x = 0;
r.y = 0;
r.w = 0x280;
r.h = 0xE0;
ClearImage_hD070(&r, 0, 0xFF, 0xFF);
DrawSync_hD070(0);
VSync_hD070(50);
}
func_8003D9E0_hD070();
func_80029DD8_hD070("\220\342\221\316\203\201\203\202\203\212\202\252\202\313\202\245\201I\ntotal %6x\n\215\305\221\345    %6x\n\227v\213\201    %6x\n", (b = (Hd_hD070 *)D_8006B430_hD070), (b = (Hd_hD070 *)D_8006B434_hD070), size);
__asm__ volatile("addu $8,%0,$0\n\tsw $29,0($8)\n\taddiu $8,$8,-4\n\taddu $29,$8,$0" : : "r"(D_805EDE78_hD070) : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "memory");
func_803395E8_hD070();
__asm__ volatile("addiu $29,$29,4\n\tlw $29,0($29)" : : : "memory");
return 0;
}
h = (Hd_hD070 *)(((h->prev & 0x7FFFFF) << 2) | 0x80000000);
if (h->used == 0) {
n = h->next;
if ((s32)n - addr >= size && !((s32)b < (s32)h)) {
x = n;
g = (Hd_hD070 *)(addr + size);
if (g != x) {
g->used = 0;
g->next = x;
nw = (u32)b & 0x7FFFFF;
g->prev = nw >> 2;
t = (u32)g & 0x7FFFFF;
x->prev = t >> 2;
x = g;
h->next = x;
if (DEBUG_ON_hD070) {
func_8033C9A8_hD070(g);
}
}
if (b != h) {
b->next = x;
t = (u32)h & 0x7FFFFF;
b->prev = t >> 2;
t = (u32)b & 0x7FFFFF;
x->prev = t >> 2;
h->next = b;
h = b;
}
b = (Hd_hD070 *)(D_8007EE5C_hD070 & 7); /* FAKE: b reused so it gets its register first */
h->used = (u32)b;
if (DEBUG_ON_hD070) {
func_8033C9A8_hD070(h);
func_8033CAA0_hD070();
}
b = h + 1;
return b;
}
}
}
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_8003CB78", D_80063674);

INCLUDE_RODATA("asm/nonmatchings/game/unk_8003CB78", D_8006368C);

typedef struct Hdr8003D370 {
    struct Hdr8003D370 *next;
    u32 prev : 21;
    u32 used : 3;
    u32 rest : 8;
} Hdr8003D370;
extern u8 D_8006B3F4;
extern s8 D_8006B3EC;
extern Hdr8003D370 *D_8007EE54_ asm("D_8007EE54");
extern char D_80063674[];
extern char D_8006368C[];

void func_8003D370(u8 *p, s32 size) {
    Hdr8003D370 *h;
    Hdr8003D370 *nx;
    Hdr8003D370 *n;
    if (D_8006B3F4 != 0 && D_8006B3EC != 0) {
        Hdr8003D370 *r;
        u8 found = 0;
        func_8033B4B4();
        for (r = D_8007EE54_; r != NULL; r = r->next) {
            if (r == (Hdr8003D370 *)(p - 8)) {
                found = 1;
                break;
            }
        }
        if (!found) {
            func_80029DD8(D_80063674, p);
            return;
        }
    }
    nx = ((Hdr8003D370 *)(p - 8))->next;
    h = (Hdr8003D370 *)(p - 8);
    if ((u8 *)nx - p < size) {
        func_80029DD8(D_8006368C);
        return;
    }
    n = (Hdr8003D370 *)((u8 *)h + (size + 8));
    if (nx == n || (u32)((u8 *)nx - (u8 *)n) < 8) {
        return;
    }
    n->used = h->used;
    n->next = ((Hdr8003D370 *)(p - 8))->next;
    n->prev = ((u32)h & 0x7FFFFF) >> 2;
    nx->prev = ((u32)n & 0x7FFFFF) >> 2;
    ((Hdr8003D370 *)(p - 8))->next = n;
    if (D_8006B3F4 != 0 && D_8006B3EC != 0) {
        func_8033CAA0();
    }
    func_8003D504((s32)(n + 1));
}

typedef struct Hd_hD504 { struct Hd_hD504 *next; u32 prev : 21, used : 3, rest : 8; } Hd_hD504;
extern Hd_hD504 *D_8007EE54_hD504 asm("D_8007EE54");
extern u8 D_8006B3F4_hD504 asm("D_8006B3F4");
extern s8 D_8006B3EC_hD504 asm("D_8006B3EC");
extern void func_8033B4B4_hD504() asm("func_8033B4B4");
extern void func_80029DD8_hD504() asm("func_80029DD8");
extern void func_8003F528_hD504() asm("func_8003F528");
extern void func_8033CB60_hD504(Hd_hD504 *) asm("func_8033CB60");
extern void func_8033CAA0_hD504() asm("func_8033CAA0");
static __inline__ u8 has_hD504(s32 p) {
    Hd_hD504 *r;
    u8 found = 0;
    for (r = D_8007EE54_hD504; r != 0; r = r->next) {
        if (r == (Hd_hD504 *)(p - 8)) {
            found = 1;
            break;
        }
    }
    return found;
}
/* Free a heap block and merge it with free neighbours. */
void func_8003D504(s32 p) {
    Hd_hD504 *h, *g, *n;

    if (D_8006B3F4_hD504 != 0 && D_8006B3EC_hD504 != 0) {
        Hd_hD504 *r;
        u8 found = 0;
        func_8033B4B4_hD504();
        for (r = D_8007EE54_hD504; r != 0; r = r->next) {
            if (r == (Hd_hD504 *)(p - 8)) {
                found = 1;
                break;
            }
        }
        if (!found) {
            func_80029DD8_hD504("free error\n%x\n", p);
            return;
        }
    } else if (!has_hD504(p)) {
        func_8003F528_hD504();
        return;
    }
    h = (Hd_hD504 *)(p - 8);
    h->used = 0;
    if (h->prev != 0) {
        g = (Hd_hD504 *)(((h->prev & 0x7FFFFF) << 2) | 0x80000000);
        if (g->used == 0) {
            g->next = h->next;
            n = h->next;
            h = g;
            n->prev = ((u32)h & 0x7FFFFF) >> 2;
        }
    }
    n = h->next;
    if (n->used == 0) {
        h->next = n->next;
        n = n->next;
        n->prev = ((u32)h & 0x7FFFFF) >> 2;
    }
    if (D_8006B3F4_hD504 != 0 && D_8006B3EC_hD504 != 0) {
        func_8033CB60_hD504(h);
        func_8033CAA0_hD504();
    }
}

typedef struct Hd { struct Hd *next; u32 prev : 21, used : 3, rest : 8; } Hd;
extern Hd *D_8007EE48_hD704 asm("D_8007EE48");
extern u8 D_8006B3F4_hD704 asm("D_8006B3F4");
extern s8 D_8006B3EC_hD704 asm("D_8006B3EC");
extern void func_8033CB60_hD704(Hd *) asm("func_8033CB60");
extern void func_8033C9A8_hD704(Hd *) asm("func_8033C9A8");
extern void func_8033CAA0_hD704() asm("func_8033CAA0");
extern void func_8003D504_hD704(void *) asm("func_8003D504");
extern void *memmove_hD704(void *, void *, u32) asm("memmove");
/* Slide a block up into the free space after it. */
void *func_8003D704(u8 *p) {
    Hd *h = (Hd *)(p - 8);
    Hd *f = h->next;
    Hd *n, *x, *g;
    u8 *e;
    s32 d, len;
    u32 a, b;

    if (f == D_8007EE48_hD704) {
        return p;
    }
    if (f->used != 0) {
        return p;
    }
    g = f + 1;
    d = (u8 *)f->next - (u8 *)g;
    if ((u32)d < 0x10) {
        return p;
    }
    h->next = f->next;
    x = f->next;
    x->prev = ((u32)h & 0x7FFFFF) >> 2;
    len = (u8 *)f - p;
    if (D_8006B3F4_hD704 != 0 && D_8006B3EC_hD704 != 0) {
        func_8033CB60_hD704(f);
    }
    e = p + d;
    memmove_hD704(e + 8, p, len);
    x = h;
    h = (Hd *)e;
    h->next = x->next;
    x->next = h;
    h->prev = ((u32)x & 0x7FFFFF) >> 2;
    x = h->next;
    x->prev = ((u32)h & 0x7FFFFF) >> 2;
    h->used = x->used;
    if (D_8006B3F4_hD704 != 0 && D_8006B3EC_hD704 != 0) {
        func_8033C9A8_hD704(h);
        func_8033CAA0_hD704();
    }
    func_8003D504_hD704(p);
    return h + 1;
}

extern u8 D_8007EE5C;
void func_8003D8A8(s32 arg0) {
    D_8007EE5C = arg0;
}

extern s32 D_8007EE50;
s32 func_8003CD38(s32, s32);

s32 func_8003D8B4(s32 size, s32 a1, s32 a2) {
    s32 ra;
    __asm__ volatile("sw $ra, 0(%0)" : : "r"(&ra));
    a2 = 7;
    D_8007EE5C = a2;
    D_8007EE50 = ra;
    return func_8003CD38(size, 1);
}

s32 func_8003D8F4(s32 size, s32 arg1, s32 arg2) {
    s32 ra;
    __asm__ volatile("sw $ra, 0(%0)" : : "r"(&ra));
    D_8007EE5C = arg2;
    D_8007EE50 = ra;
    return func_8003CD38(size, arg1);
}

typedef struct MemBlk8003D92C {
    struct MemBlk8003D92C *next;
    u32 prev : 21;
    u32 used : 3;
    u32 rest : 8;
} MemBlk8003D92C;
extern MemBlk8003D92C *D_8007EE54_b asm("D_8007EE54");
extern MemBlk8003D92C *D_8007EE48_b asm("D_8007EE48");
extern u8 D_8007EE5C;
extern u8 D_8006B3F7;

void func_8003D92C(MemBlk8003D92C *heap, s32 size) {
    MemBlk8003D92C *end;
    D_8007EE54_b = heap;
    end = (MemBlk8003D92C *)((u8 *)heap + size) - 1;
    heap->prev = 0;
    heap->next = end;
    heap->used = 0;
    D_8007EE48_b = end;
    end->prev = ((u32)heap & 0x7FFFFF) >> 2;
    D_8007EE5C = 1;
    end->next = NULL;
    end->used = 1;
    if (D_8006B3F7 == 0) {
        func_80336E48();
        func_8033CAA0();
    }
}

typedef struct Blk3D9E0 { struct Blk3D9E0 *next; u32 flags; } Blk3D9E0;
extern Blk3D9E0 *D_8007EE54_z9 asm("D_8007EE54");
extern s32 D_8006B430_z9 asm("D_8006B430");
extern s32 D_8006B434_z9 asm("D_8006B434");
extern void *D_8006B438_z9 asm("D_8006B438");
s32 func_8003D9E0(void) {
    Blk3D9E0 *b = D_8007EE54_z9;
    D_8006B430_z9 = 0;
    D_8006B434_z9 = 0;
    for (; b != NULL; b = b->next) {
        s32 sz = ((u8 *)b->next - (u8 *)b) & 0x7FFFFF;
        if (b->next == NULL) {
            sz = 0;
        }
        if (((b->flags >> 21) & 7) == 0) {
            if (D_8006B434_z9 < sz) {
                D_8006B438_z9 = (u8 *)b + 0x40;
                D_8006B434_z9 = sz;
            }
            D_8006B430_z9 += sz;
        }
    }
    return D_8006B434_z9 - 8;
}

extern u32 *D_8007EE54_y2 asm("D_8007EE54");
extern s32 D_8006B430_y2 asm("D_8006B430");
extern s32 D_8006B434_y2 asm("D_8006B434");
extern void *D_8006B438_y2 asm("D_8006B438");
s32 func_8003DA88(void) {
    u32 *p = D_8007EE54_y2;
    D_8006B430_y2 = 0;
    D_8006B434_y2 = 0;
    while (p != NULL) {
        s32 sz;
        sz = (*p - (u32)p) & 0x7FFFFF;
        if (*p == 0) {
            sz = 0;
        }
        if (((p[1] >> 21) & 7) == 0) {
            if (D_8006B434_y2 < sz) {
                D_8006B438_y2 = p + 0x10;
                D_8006B434_y2 = sz;
            }
            D_8006B430_y2 += sz;
        }
        p = (u32 *)*p;
    }
    return D_8006B430_y2;
}

extern u8 D_8006B3F4_b asm("D_8006B3F4");
extern s8 D_8006B3EC_c asm("D_8006B3EC");
u8 f_33B4B4_a(void) asm("func_8033B4B4");
u8 func_8003DB34(void) {
    if (D_8006B3F4_b != 0 && D_8006B3EC_c != 0) {
        return f_33B4B4_a();
    }
}

extern s32 D_8007EE4C;
void func_8003DB78(s32 arg0) {
    D_8007EE4C = arg0;
}

extern char D_800635F4[];
void VSync(s32);
void func_803395E8(void);
void func_8003DB84(MemBlk8003D92C *n) {
    MemBlk8003D92C *b = D_8007EE54_b;
    MemBlk8003D92C *next;
    u32 t;
    if (D_8006B3F4 != 0 && (u32)b->next < (u32)(n + 1)) {
        func_80029DD8(D_800635F4);
        VSync(60);
        func_803395E8();
        VSync(60);
        func_803395E8();
        return;
    }
    t = ((u32)n & 0x7FFFFF) >> 2;
    next = b->next;
    b = n;
    next->prev = t;
    D_8007EE54_b = b;
    b->prev = 0;
    b->next = next;
    b->used = 0;
    if (D_8006B3F4 != 0) {
        func_8033CAA0();
    }
}

s32 func_8003DC64(s32 *arg0) {
    return arg0[-2] - (s32)arg0;
}

void func_8003DC70(void) {
    Blk3D9E0 *b = D_8007EE54_z9;
    D_8006B430_z9 = 0;
    D_8006B434_z9 = 0;
    for (; b != NULL; b = b->next) {
        s32 sz = ((u8 *)b->next - (u8 *)b) & 0x7FFFFF;
        if (b->next == NULL) {
            sz = 0;
        }
        if (((b->flags >> 21) & 7) == 0) {
            if (D_8006B434_z9 < sz) {
                D_8006B438_z9 = (u8 *)b + 0x40;
                D_8006B434_z9 = sz;
            }
            D_8006B430_z9 += sz;
        }
    }
}

void f_3D504_t(void) asm("func_8003D504");
void func_8003DD14(void) {
    f_3D504_t();
}

extern u8 *D_8006AE10;
s32 func_8003DD34(void) {
    s32 mask = 0x80;
    return (*(u16 *)(D_8006AE10 + 0x1AA) & mask) != 0;
}
