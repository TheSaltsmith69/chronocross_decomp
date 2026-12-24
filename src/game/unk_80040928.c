#include "common.h"

typedef struct Unk8006B490 {
    struct Unk8006B490 *next;
    s32 unk4;
    u32 unk8;
    s32 unkC;
} Unk8006B490;
extern Unk8006B490 *D_8006B490;

typedef struct Nd_h0928 { struct Nd_h0928 *next; s32 id4; u32 w8; s32 oC[5]; u8 *w20; } Nd_h0928;
typedef struct { s32 *w0; u8 p[0x16]; u8 b1A; } Ob_h0928;
typedef struct { u8 p[0x14]; u32 *w14; } Hs_h0928;
typedef struct { u32 k : 9, n : 6, f : 1, r : 16; } Hd_h0928;
typedef struct { u32 k : 9, n : 6, f : 1, r : 16; u16 h4, h6, h8, hA; } Cm_h0928;
extern void *func_80041F6C_h0928(Nd_h0928 *) asm("func_80041F6C");
extern Ob_h0928 *func_8003099C_h0928(s32) asm("func_8003099C");
extern Ob_h0928 *func_800309D0_h0928(s32) asm("func_800309D0");
extern void func_8004A26C_h0928(void *, s32) asm("func_8004A26C");
extern void func_80097800_h0928(s32 *) asm("func_80097800");
extern void func_8009B0D0_h0928(s32 *) asm("func_8009B0D0");
extern void func_80032C5C_h0928(Nd_h0928 *) asm("func_80032C5C");
extern void func_80029F58_h0928(Nd_h0928 *) asm("func_80029F58");
extern void func_8002EE4C_h0928(Nd_h0928 *) asm("func_8002EE4C");
extern void func_8003B8C8_h0928(Nd_h0928 *) asm("func_8003B8C8");
extern void func_8003BEC4_h0928(void *, s32) asm("func_8003BEC4");
extern void func_80336EEC_h0928(Cm_h0928 *) asm("func_80336EEC");
extern void func_8003C42C_h0928(Nd_h0928 *) asm("func_8003C42C");
extern Nd_h0928 *func_8004208C_h0928(Nd_h0928 *, u32, s32) asm("func_8004208C");
extern void func_80029DD8_h0928(char *) asm("func_80029DD8");
extern Nd_h0928 *D_8006B490_h0928 asm("D_8006B490");
extern s32 D_800A32F8_h0928 asm("D_800A32F8");
extern u8 D_8006B479_h0928 asm("D_8006B479");
static __inline__ void get_tag(u16 *d, u16 *s) {
    *d = *s;
}

/* Take a resource out of the list and stop everything that still uses it. */
void func_80040928(Nd_h0928 *n) {
    Nd_h0928 *c, *prev, *m;
    Ob_h0928 *o;
    Hd_h0928 a, b;
    s32 i;

    prev = 0;
    for (c = D_8006B490_h0928; c != 0; prev = c, c = c->next) {
        if (c == n) {
            switch (n->w8 & 0x3F) {
            case 22:
                func_8004A26C_h0928(func_80041F6C_h0928(n), 0);
                break;
            case 25:
                for (i = 0; (o = func_8003099C_h0928(i)) != 0; i++) {
                    func_80097800_h0928(o->w0);
                }
                for (i = 0; (o = func_800309D0_h0928(i)) != 0; i++) {
                    func_80097800_h0928(o->w0);
                }
                break;
            case 26:
                if (D_800A32F8_h0928 == 0) {
                    for (i = 0; (o = func_8003099C_h0928(i)) != 0; i++) {
                        func_8009B0D0_h0928(o->w0);
                    }
                    for (i = 0; (o = func_800309D0_h0928(i)) != 0; i++) {
                        func_8009B0D0_h0928(o->w0);
                    }
                }
                break;
            case 12:
                func_80032C5C_h0928(n);
                break;
            case 16:
                func_80029F58_h0928(n);
                break;
            case 24:
                func_8002EE4C_h0928(n);
                break;
            case 10:
                func_8003B8C8_h0928(n);
                func_8003BEC4_h0928(func_80041F6C_h0928(n), 1);
                if ((u32)((Hs_h0928 *)func_80041F6C_h0928(n))->w14 > 0x80200000) {
                    Cm_h0928 *q = (Cm_h0928 *)n->w20;

                    while (q) {
                        func_80336EEC_h0928(q);
                        if (q->f) {
                            q = *(Cm_h0928 **)((u8 *)q + ((q->n + 3) & ~3));
                        } else {
                            q = (Cm_h0928 *)((u8 *)q + q->n);
                        }
                    }
                } else if (D_8006B479_h0928 == 0) {
                    Cm_h0928 *q = (Cm_h0928 *)((Hs_h0928 *)func_80041F6C_h0928(n))->w14;

                    while (q) {
                        get_tag((u16 *)&a, (u16 *)q);
                        if (a.k == 0) {
                            break;
                        }
                        switch (a.k) { /* FAKE: one body per case, gcc merges them */
                        case 55:
                            q->h8 = 0;
                            q->hA = 0;
                            break;
                        case 5:
                            q->h4 = 0;
                            q->h6 = 0;
                            break;
                        case 48:
                            q->h4 = 0;
                            q->h6 = 0;
                            break;
                        case 51:
                            q->h4 = 0;
                            q->h6 = 0;
                            break;
                        case 60:
                            q->h4 = 0;
                            q->h6 = 0;
                            break;
                        case 61:
                            q->h4 = 0;
                            q->h6 = 0;
                            break;
                        case 62:
                            q->h4 = 0;
                            q->h6 = 0;
                            break;
                        case 69:
                            q->h4 = 0;
                            q->h6 = 0;
                            break;
                        case 72:
                            q->h4 = 0;
                            q->h6 = 0;
                            break;
                        }
                        if (a.f) {
                            q = *(Cm_h0928 **)((u8 *)q + ((q->n + 3) & ~3));
                        } else {
                            q = (Cm_h0928 *)((u8 *)q + a.n);
                        }
                    }
                }
                if (D_8006B479_h0928 == 0) {
                    func_8003C42C_h0928(n);
                    m = 0;
                    while ((m = func_8004208C_h0928(m, 10, 0)) != 0) {
                        Cm_h0928 *q;

                        if (((m->w8 >> 8) & 0x3F) == ((n->w8 >> 8) & 0x3F)) {
                            continue;
                        }
                        q = (Cm_h0928 *)((Hs_h0928 *)func_80041F6C_h0928(m))->w14;
                        while (q) {
                            get_tag((u16 *)&b, (u16 *)q);
                            if (b.k == 0) {
                                break;
                            }
                            switch (b.k) { /* FAKE: one body per case, gcc merges them */
                            case 51:
                                if ((Nd_h0928 *)(q->h4 | (q->h6 << 16)) == n) {
                                    q->h4 = 0;
                                    q->h6 = 0;
                                }
                                break;
                            case 60:
                                if ((Nd_h0928 *)(q->h4 | (q->h6 << 16)) == n) {
                                    q->h4 = 0;
                                    q->h6 = 0;
                                }
                                break;
                            case 69:
                                if ((Nd_h0928 *)(q->h4 | (q->h6 << 16)) == n) {
                                    q->h4 = 0;
                                    q->h6 = 0;
                                }
                                break;
                            }
                            if (b.f) {
                                q = *(Cm_h0928 **)((u8 *)q + ((q->n + 3) & ~3));
                            } else {
                                q = (Cm_h0928 *)((u8 *)q + b.n);
                            }
                        }
                    }
                }
                n->w20 = 0;
                break;
            }
            if (prev) {
                prev->next = c->next;
            } else {
                D_8006B490_h0928 = c->next;
            }
            break;
        }
    }
    if (c == 0) {
        func_80029DD8_h0928("unlinkResouce\n");
    } else {
        n->w8 &= 0x7FFFFFFF;
        n->w8 &= ~0x3F00;
    }
}

typedef struct Nd_h0DD0 { struct Nd_h0DD0 *next; s32 id4; u32 w8; s32 oC[5]; u8 *w20; } Nd_h0DD0;
typedef struct { s32 *w0; u8 p[0x16]; u8 b1A; } Ob_h0DD0;
typedef struct { u8 p[0x14]; u8 *w14; } Hs_h0DD0;
typedef struct { s32 a[2]; u32 k : 6, cnt : 8, own : 17, top : 1; } Pk_h0DD0;
typedef void (*Fp)(Unk8006B490 *);
extern Ob_h0DD0 *func_8003099C_h0DD0(s32) asm("func_8003099C");
extern Ob_h0DD0 *func_800309D0_h0DD0(s32) asm("func_800309D0");
extern void func_8004206C_h0DD0(Unk8006B490 *) asm("func_8004206C");
extern Nd_h0DD0 *func_80029B50_h0DD0(s32) asm("func_80029B50");
extern void memcpy_h0DD0(void *, void *, s32) asm("memcpy");
extern void func_80042004_h0DD0(Nd_h0DD0 *) asm("func_80042004");
extern void func_8009B098_h0DD0(s32 *, s32 *) asm("func_8009B098");
extern void func_800977C4_h0DD0(s32 *, s32 *) asm("func_800977C4");
extern s32 *func_80041F6C_h0DD0(Unk8006B490 *) asm("func_80041F6C");
extern void func_8031E298_h0DD0(s32 *) asm("func_8031E298");
extern void func_8002F05C_h0DD0(s32 *) asm("func_8002F05C");
extern void func_803207E8_h0DD0(s32 *) asm("func_803207E8");
extern void func_8002AA00_h0DD0(s32 *) asm("func_8002AA00");
extern void func_8003C304_h0DD0(s32, s32, s32) asm("func_8003C304");
extern void func_80340544_h0DD0(s32 *) asm("func_80340544");
extern void func_80033324_h0DD0(s32 *) asm("func_80033324");
extern void func_8033362C_h0DD0(s32 *) asm("func_8033362C");
extern void func_8003BBC8_h0DD0(s32 *) asm("func_8003BBC8");
extern void func_80042A10_h0DD0(s32 *) asm("func_80042A10");
extern void func_80033530_h0DD0(s32 *) asm("func_80033530");
extern void func_8004AC00_h0DD0(s32 *, s32) asm("func_8004AC00");
extern void func_8003332C_h0DD0(s32 *, s32, s32, s32, s32, s32, s32) asm("func_8003332C");
extern void func_8008EBEC_h0DD0(s32 *) asm("func_8008EBEC");
extern void func_80094C38_h0DD0(s32 *) asm("func_80094C38");
extern u8 D_8006B3F4_h0DD0 asm("D_8006B3F4");
extern Nd_h0DD0 *D_8006B490_h0DD0 asm("D_8006B490");
extern s32 D_800A32F8_h0DD0 asm("D_800A32F8");
extern s32 D_8006B498_h0DD0[] asm("D_8006B498");
extern Fp D_8006B494_h0DD0 asm("D_8006B494");
/* Which resource kind frees a copy of this kind? */
static __inline__ s32 kept_kind(u8 k) {
    switch (k) {
    case 3:
        return 0x23;
    case 1:
        return 0x22;
    case 18:
        return 0x21;
    case 25:
        return 0x1B;
    case 26:
        return 0x1C;
    case 2:
        return 0x1D;
    case 11:
        return 0x1E;
    case 22:
        return 0x1F;
    case 5:
        return 0x20;
    default:
        return 0;
    }
}

/* Put a node at the head of the resource list. */
static __inline__ void link_node(Nd_h0DD0 *p, Nd_h0DD0 *own) {
    p->next = D_8006B490_h0DD0;
    D_8006B490_h0DD0 = p;
    if (((p->w8 >> 8) & 0x3F) == 0) {
        if (own) {
            p->w8 = (p->w8 & ~0x3F00) | ((own->w8 & 0x3F) << 8);
        } else {
            p->w8 = p->w8 & ~0x3F00;
        }
    }
}

static __inline__ void link_as(Nd_h0DD0 *p, u32 w) {
    Nd_h0DD0 *h = D_8006B490_h0DD0;

    D_8006B490_h0DD0 = p;
    p->next = h;
    p->w8 = (p->w8 & ~0x3F00) | (w & 0x3F00);
}

/* Start using a loaded resource: hand its data to the part that owns this kind. */
void func_80040DD0(Unk8006B490 *n) {
    if ((s32)n->unk8 < 0) {
        return;
    }
    func_8004206C_h0DD0(n);
    if (D_8006B3F4_h0DD0) {
        switch (n->unk8 & 0x3F) {
        case 1:
        case 2:
        case 3:
        case 5:
        case 11:
        case 18:
        case 22:
        case 25:
        case 26:
            if (!((n->unk8 >> 7) & 1)) {
                Nd_h0DD0 *c;

                c = func_80029B50_h0DD0(((n->unk8 >> 14) & 0x1FFFF) * 4 + 12);
                memcpy_h0DD0(c, n, ((n->unk8 >> 14) & 0x1FFFF) * 4 + 12);
                c->w8 = kept_kind(n->unk8 & 0x3F) | (c->w8 & ~0x3F);
                link_as(c, n->unk8);
            }
            break;
        }
    }
    switch (n->unk8 & 0x3F) {
    case 0:
    case 6:
    case 9:
    case 18:
        break;
    case 1: {
        s32 i, cnt;
        s32 *t;
        Nd_h0DD0 *c, *p;

        c = (Nd_h0DD0 *)func_80041F6C_h0DD0(n);
        t = c->oC;
        i = 0;
        c->w8 = (c->w8 & ~0x3F) | ((n->unk8 >> 8) & 0x3F);
        cnt = ((Pk_h0DD0 *)c)->cnt;
        for (; i != cnt; i++) {
            p = (Nd_h0DD0 *)(*t++ + (s32)c);
            p->w8 |= 0x40;
            link_node(p, c);
        }
        func_80042004_h0DD0(c);
        break;
    }
    case 26: {
        s32 i;
        s32 *d;
        Ob_h0DD0 *o;

        if (D_800A32F8_h0DD0 == 0) {
            d = func_80041F6C_h0DD0(n);
            for (i = 0; (o = func_8003099C_h0DD0(i)) != 0; i++) {
                func_8009B098_h0DD0(o->w0, d);
            }
            for (i = 0; (o = func_800309D0_h0DD0(i)) != 0; i++) {
                func_8009B098_h0DD0(o->w0, d);
            }
        }
        break;
    }
    case 25: {
        s32 i, k;
        s32 *d, *t, *e;
        Ob_h0DD0 *o;

        d = func_80041F6C_h0DD0(n);
        if ((n->unk4 & 0xFFFFFF) != 0x636574) {
            for (i = 0; (o = func_8003099C_h0DD0(i)) != 0; i++) {
                func_800977C4_h0DD0(o->w0, d);
            }
            for (i = 0; (o = func_800309D0_h0DD0(i)) != 0; i++) {
                func_800977C4_h0DD0(o->w0, d);
            }
        } else {
            for (k = 0; k < 6; k++) {
                if (n->unk4 == D_8006B498_h0DD0[k]) {
                    for (i = 0; (o = func_8003099C_h0DD0(i)) != 0; i++) {
                        if (o->b1A == k) {
                            t = o->w0;
                            e = func_80041F6C_h0DD0(n);
                            t[3] = (s32)e;
                            func_800977C4_h0DD0(t, e);
                        }
                    }
                }
            }
        }
        break;
    }
    case 24:
        if (D_8006B3F4_h0DD0) {
            func_8031E298_h0DD0(func_80041F6C_h0DD0(n));
        } else {
            func_8002F05C_h0DD0(func_80041F6C_h0DD0(n));
        }
        break;
    case 16:
        if (D_8006B3F4_h0DD0) {
            func_803207E8_h0DD0(func_80041F6C_h0DD0(n));
        } else {
            func_8002AA00_h0DD0(func_80041F6C_h0DD0(n));
        }
        break;
    case 36: {
        u8 *d;

        d = (u8 *)func_80041F6C_h0DD0(n);
        func_8003C304_h0DD0(d[0], d[1], d[2]);
        break;
    }
    case 12:
        if (D_8006B3F4_h0DD0) {
            func_80340544_h0DD0(func_80041F6C_h0DD0(n));
        } else {
            func_80033324_h0DD0(func_80041F6C_h0DD0(n));
        }
        break;
    case 10:
        if (D_8006B3F4_h0DD0) {
            func_8033362C_h0DD0(func_80041F6C_h0DD0(n));
        } else {
            func_8003BBC8_h0DD0(func_80041F6C_h0DD0(n));
        }
        break;
    case 3:
    case 21:
        func_80042A10_h0DD0(func_80041F6C_h0DD0(n));
        break;
    case 4:
        func_80033530_h0DD0(func_80041F6C_h0DD0(n));
        break;
    case 5:
        func_8004AC00_h0DD0(func_80041F6C_h0DD0(n), 1);
        break;
    case 8:
        func_8003332C_h0DD0(func_80041F6C_h0DD0(n), 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        func_8008EBEC_h0DD0(func_80041F6C_h0DD0(n));
        break;
    case 11:
        func_80094C38_h0DD0(func_80041F6C_h0DD0(n));
        break;
    default:
        if (D_8006B494_h0DD0) {
            D_8006B494_h0DD0(n);
        }
        break;
    }
}

typedef struct { s16 x, y, z, p; } Sv_h13F8;
typedef struct { u8 p0[4]; u32 w4; u32 w8; s32 wC[1]; } Nh_h13F8;
typedef struct { u8 p[4]; Sv_h13F8 *w4; u8 p1[0xC]; u16 h14; u8 p2[0x12]; Sv_h13F8 v28; Sv_h13F8 v30[5]; } Hd_h13F8;
typedef struct { s32 x, y, z, w; } V4_h13F8;
extern void func_800413F8_h13F8(Nh_h13F8 *) asm("func_800413F8");
extern Nh_h13F8 *func_80041F6C_h13F8(Nh_h13F8 *) asm("func_80041F6C");
extern Hd_h13F8 *func_800954BC_h13F8(Nh_h13F8 *, s32) asm("func_800954BC");
extern void func_80096270_h13F8(Hd_h13F8 *, V4_h13F8 *) asm("func_80096270");
extern void func_800961E4_h13F8(Hd_h13F8 *, s32, s32, s16, s16) asm("func_800961E4");
extern void func_80096238_h13F8(Hd_h13F8 *, s16, s16) asm("func_80096238");
extern void func_800961A4_h13F8(Hd_h13F8 *, s32) asm("func_800961A4");
extern void func_8009635C_h13F8(Hd_h13F8 *, s32, s32) asm("func_8009635C");
extern void func_80096888_h13F8(Hd_h13F8 *) asm("func_80096888");
extern void func_80094140_h13F8(Hd_h13F8 *) asm("func_80094140");
extern void func_80094318_h13F8(Hd_h13F8 *) asm("func_80094318");
extern Nh_h13F8 *func_800420FC_h13F8(s32, s32, Hd_h13F8 *) asm("func_800420FC");
extern void func_800A9EE0_h13F8(Hd_h13F8 *, s32) asm("func_800A9EE0");
extern Hd_h13F8 *func_8008ED38_h13F8(Nh_h13F8 *, s32, s32) asm("func_8008ED38");
extern void func_8002B070_h13F8(Sv_h13F8 *, s32, Sv_h13F8 *, Sv_h13F8 *, Sv_h13F8 *) asm("func_8002B070");
extern Hd_h13F8 *D_8006B480_h13F8 asm("D_8006B480");
extern u8 D_8006B3E0_h13F8 asm("D_8006B3E0");
void func_800413F8_h13F8(Nh_h13F8 *a0) {
    s32 i, n;
    Nh_h13F8 *b;
    Hd_h13F8 *o;
    s32 *tb;
    switch ((s32)(a0->w8 & 0x3F)) {
    case 0xB: {
        V4_h13F8 v;
        Nh_h13F8 *r;
        s32 px, py, cx, cy;
        u32 id, c, d;
        s32 t;
        v.x = 0;
        v.y = 0;
        v.z = 0;
        id = a0->w4;
        if (id == 0x30746361) {
            cy = 0x100;
            py = 0xEE;
            px = 0x1C0;
            cx = 0x100;
        } else {
            c = id & 0xFF;
            d = c - 0x30;
            if (d < 10) {
                py = d << 4;
            }
            if (c - 0x61 < 6) {
                py = (c - 0x57) << 4;
            }
            c = (id >> 8) & 0xFF;
            if (c - 0x30 < 10) {
                t = py - 0x30;
                py = t + c;
            }
            if (c - 0x61 < 6) {
                t = py - 0x57;
                py = t + c;
            }
            c = id >> 24;
            d = c - 0x30;
            if (d < 10) {
                px = d << 6;
            }
            if (c - 0x61 < 6) {
                px = (c - 0x57) << 6;
            }
            d = (id >> 16) & 0xFF;
            c = d - 0x30;
            if (c < 10) {
                cx = (c & 1) << 8;
            }
            if (d - 0x61 < 6) {
                cx = ((d - 0x57) & 1) << 8;
            }
            if (c < 10) {
                cy = (c & 8) << 5;
            }
            if (d - 0x61 < 6) {
                cy = ((d - 0x57) & 8) << 5;
            }
        }
        o = func_800954BC_h13F8(func_80041F6C_h13F8(a0), D_8006B3E0_h13F8);
        func_80096270_h13F8(o, &v);
        func_800961E4_h13F8(o, 1, 0, px, cx);
        func_80096238_h13F8(o, cy, py);
        func_800961A4_h13F8(o, 0x200);
        func_8009635C_h13F8(o, 0, 0);
        func_80096888_h13F8(o);
        func_80094140_h13F8(o);
        func_80094318_h13F8(o);
        func_8009635C_h13F8(o, 0, 1);
        func_80096888_h13F8(o);
        func_80094140_h13F8(o);
        func_80094318_h13F8(o);
        r = func_800420FC_h13F8(0x14, a0->w4, o);
        r->w8 = (r->w8 & ~0x3F00) | (a0->w8 & 0x3F00);
        if (a0->w4 == 0x30746361) {
            D_8006B480_h13F8 = o;
            func_800A9EE0_h13F8(o, 0);
        }
        break;
    }
    case 1: {
        Nh_h13F8 *r;
        b = func_80041F6C_h13F8(a0);
        tb = b->wC;
        i = 0;
        b->w8 = (b->w8 & ~0x3F) | ((a0->w8 >> 8) & 0x3F);
        n = b->w8 >> 6;
        n &= 0xFF;
        if (n != 0) {
        while (1) {
            r = (Nh_h13F8 *)(*tb++ + (s32)b);
            switch ((s32)(r->w8 & 0x3F)) {
            case 2:
            case 0xB:
            case 0x12:
                func_800413F8_h13F8(r);
                break;
            }
            i++;
            if (i == n) {
                break;
            }
        }
        }
        break;
    }
    case 2: {
        Sv_h13F8 mx, mn;
        V4_h13F8 w;
        Nh_h13F8 *r;
        Hd_h13F8 *q;
        s32 w4;

        q = func_8008ED38_h13F8(func_80041F6C_h13F8(a0), 0, D_8006B3E0_h13F8);
        r = func_800420FC_h13F8(0xE, a0->w4, q);
        do {} while (0); /* FAKE: only steers scheduling */
        o = q;
        r->w8 = (r->w8 & ~0x3F00) | (a0->w8 & 0x3F00);
        w.x = 0;
        w.y = 0;
        w.z = 0;
        w4 = o->w4;
        func_8002B070_h13F8(w4, o->h14, &o->v28, &mx, &mn);
        o->v30[0].x = mx.x;
        o->v30[0].y = 0;
        o->v30[0].z = 0;
        o->v30[1].x = mn.x;
        o->v30[1].y = 0;
        o->v30[1].z = 0;
        o->v30[2].x = 0;
        o->v30[2].y = 0;
        o->v30[2].z = mx.z;
        o->v30[3].x = 0;
        o->v30[3].y = 0;
        o->v30[3].z = mn.z;
        o->v30[4].x = 0;
        o->v30[4].y = mn.y;
        o->v30[4].z = 0;
        break;
    }
    }
    a0->w8 |= 0x80000000;
}

typedef struct { s32 w0, w4; union { struct { u32 k : 6; u32 n : 8; u32 sz : 17; u32 f31 : 1; } a; struct { u32 k : 6; u32 b : 2; u32 pk : 6; u32 r : 18; } b; } u; s32 o[1]; } Nh_h1820;
typedef struct { s32 w0, w4, w8; } Hd_h1820;
extern void func_80041820_h1820(Nh_h1820 *) asm("func_80041820");
extern void *func_8003D8F4_h1820(s32, s32, s32) asm("func_8003D8F4");
extern void memcpy_h1820(void *, void *, s32) asm("memcpy");
extern void func_80040928_h1820(Nh_h1820 *) asm("func_80040928");
extern u8 D_8006B3F4_h1820 asm("D_8006B3F4");
extern Hd_h1820 *func_80041F6C_h1820(Nh_h1820 *) asm("func_80041F6C");
extern void *func_80029B50_h1820(s32) asm("func_80029B50");
extern Nh_h1820 *D_8006B490_h1820 asm("D_8006B490");
extern void func_8003D370_h1820(Nh_h1820 *, s32) asm("func_8003D370");
extern void func_8008EBEC_h1820(Hd_h1820 *) asm("func_8008EBEC");
extern Hd_h1820 *func_8008ED38_h1820(Hd_h1820 *, s32, s32) asm("func_8008ED38");
extern s32 func_800A80B8_h1820(Hd_h1820 *, s32) asm("func_800A80B8");
extern Nh_h1820 *func_800420FC_h1820(s32, s32, s32) asm("func_800420FC");
extern void func_8008EEC8_h1820(Hd_h1820 *) asm("func_8008EEC8");
extern void func_8003D504_h1820(void *) asm("func_8003D504");
static __inline__ s32 hsz_h1820(Hd_h1820 *o) { if (o->w4 & 8) { return ((Hd_h1820 *)((s32)o + o->w8))->w8 + o->w8 + 8; } return o->w8 + 8; }
void func_80041820_h1820(Nh_h1820 *a) {
    Nh_h1820 *l = 0;
    Nh_h1820 *r = 0;
    Nh_h1820 *p, *q, *t;
    Hd_h1820 *o;
    u8 k2;
    s32 i, n, sz, len;
    Nh_h1820 *e;
    Hd_h1820 *o2;
    s32 *op;

    n = a->u.a.n;
    op = &a->o[n - 1];
    for (i = n; i != 0; i--) {
        p = (Nh_h1820 *)(*op-- + (s32)a);
        if (p->u.a.k == 0x12) {
            r = func_8003D8F4_h1820(p->u.a.sz * 4 + 0xC, 1, 1);
            memcpy_h1820(r, p, p->u.a.sz * 4 + 0xC);
        }
        if (p->u.a.k == 4 || p->u.a.k == 0x12 || p->u.a.k == 5) {
            func_80040928_h1820(p);
            l = p;
            if (D_8006B3F4_h1820 != 0 && (k2 = l->u.a.k) == 4) {
                o = func_80041F6C_h1820(l);
                len = hsz_h1820(o) + 0xC;
                q = func_80029B50_h1820(len);
                memcpy_h1820(q, p, len);
                t = D_8006B490_h1820;
                D_8006B490_h1820 = q;
                q->w0 = (s32)t;
                if (q->u.b.pk == 0) {
                    if (a != 0) {
                        q->u.b.pk = a->u.b.k;
                    } else {
                        q->u.b.pk = 0;
                    }
                }
            }
        } else {
            n = i;
            break;
        }
    }
    a->u.a.n = n;
    if (l != 0) {
        func_8003D370_h1820(a, (s32)l - (s32)a);
    }
    if (r != 0) {
        func_8008EBEC_h1820(func_80041F6C_h1820(r));
        o2 = func_8008ED38_h1820(func_80041F6C_h1820(r), 0, 1);
        e = func_800420FC_h1820(0x13, r->w4, func_800A80B8_h1820(o2, 0));
        e->u.b.pk = a->u.b.k;
        func_8008EEC8_h1820(o2);
        func_8003D504_h1820(r);
    }
}

typedef struct Set_h1AEC { struct Set_h1AEC *next; s32 x4; u32 id : 6; u32 n : 8; u32 r : 18; s32 off[1]; } Set_h1AEC;
typedef struct Ent_h1AEC { struct Ent_h1AEC *next; s32 x4; u32 id : 8; u32 grp : 6; u32 r : 17; u32 on : 1; } Ent_h1AEC;
extern Set_h1AEC *D_8006B4B0_h1AEC asm("D_8006B4B0");
extern Ent_h1AEC *D_8006B490_h1AEC asm("D_8006B490");
/* Link a set into the list, give it the first free id, and link its entries. */
void func_80041AEC(Set_h1AEC *s) {
    Set_h1AEC *p;
    Ent_h1AEC *e;
    s32 i, n;
    s32 *off;
    s32 id = 1;

    s->next = D_8006B4B0_h1AEC;
    D_8006B4B0_h1AEC = s;
    if (s->id == 0) {
    again:
        for (p = D_8006B4B0_h1AEC; p != 0; p = p->next) {
            if (id == p->id) {
                id++;
                goto again;
            }
        }
        s->id = id;
    }
    off = s->off;
    n = s->n;
    for (i = 0; i != n; i++) {
        e = (Ent_h1AEC *)(*off++ + (s32)s);
        e->on = 0;
        e->next = D_8006B490_h1AEC;
        D_8006B490_h1AEC = e;
        if (e->grp == 0) {
            if (s != 0) {
                e->grp = s->id;
            } else {
                e->grp = 0;
            }
        }
    }
}

typedef struct Rs_h1C0C { struct Rs_h1C0C *next; s32 id; u32 type : 6, n : 8, r : 18; s32 ofs[1]; } Rs_h1C0C;
typedef struct Tk_h1C0C { struct Tk_h1C0C *next; s32 id; u32 type : 6, b6 : 1, b7 : 1, grp : 6, r : 18; } Tk_h1C0C;
extern Rs_h1C0C *D_8006B4B0_h1C0C asm("D_8006B4B0");
extern Tk_h1C0C *D_8006B490_h1C0C asm("D_8006B490");
extern s32 D_8006B480_h1C0C asm("D_8006B480");
extern void func_80029DD8_h1C0C() asm("func_80029DD8");
extern void func_80040928_h1C0C(Tk_h1C0C *) asm("func_80040928");
extern s32 func_80041F6C_h1C0C(Tk_h1C0C *) asm("func_80041F6C");
extern void func_8008EEC8_h1C0C(s32) asm("func_8008EEC8");
extern void func_800A8048_h1C0C(s32) asm("func_800A8048");
extern void func_80095578_h1C0C(s32) asm("func_80095578");
extern void func_800421E8_h1C0C(Tk_h1C0C *) asm("func_800421E8");
extern void func_80336EEC_h1C0C(Tk_h1C0C *) asm("func_80336EEC");
extern void func_8003D504_h1C0C(Tk_h1C0C *) asm("func_8003D504");
/* Close a resource file and drop everything that was loaded from it. */
void func_80041C0C(Rs_h1C0C *p) {
    Rs_h1C0C *c, *prev;
    Tk_h1C0C *t;
    s32 *q;
    s32 i, n;

    prev = 0;
    c = D_8006B4B0_h1C0C;
    while (c != 0) {
        if (c == p) {
            if (prev != 0) {
                prev->next = p->next;
            } else {
                D_8006B4B0_h1C0C = p->next;
            }
            break;
        }
        prev = c;
        c = prev->next;
    }
    if (c == 0) {
        func_80029DD8_h1C0C("closeresource\n");
        return;
    }
    n = p->n;
    q = p->ofs;
    for (i = 0; i != n; i++) {
        func_80040928_h1C0C((Tk_h1C0C *)(*q++ + (s32)p));
    }
    again:
    for (t = D_8006B490_h1C0C; t != 0; t = t->next) {
        if (t->grp == p->type) {
            if (t->b7) {
                switch (t->type) {
                case 0xE:
                    func_8008EEC8_h1C0C(func_80041F6C_h1C0C(t));
                    break;
                case 0x13:
                    func_800A8048_h1C0C(func_80041F6C_h1C0C(t));
                    break;
                case 0x14:
                    func_80095578_h1C0C(func_80041F6C_h1C0C(t));
                    if (t->id == 0x30746361) {
                        D_8006B480_h1C0C = 0;
                    }
                    break;
                }
                func_800421E8_h1C0C(t);
            } else {
                func_80040928_h1C0C(t);
                if (!t->b6) {
                    if ((u32)t > 0x80200000) {
                        func_80336EEC_h1C0C(t);
                    } else {
                        func_8003D504_h1C0C(t);
                    }
                }
            }
            goto again;
        }
    }
    p->type = 0;
}

s32 func_80041E2C(u8 arg0) {
    switch (arg0) {
    case 3:
        return 0x23;
    case 1:
        return 0x22;
    case 18:
        return 0x21;
    case 25:
        return 0x1B;
    case 26:
        return 0x1C;
    case 2:
        return 0x1D;
    case 11:
        return 0x1E;
    case 22:
        return 0x1F;
    case 5:
        return 0x20;
    }
    return 0;
}

void func_80041EAC(s32 *arg0, s32 arg1) {
    arg0[1] = arg1;
}

void func_80041EB4(Unk8006B490 *arg0, Unk8006B490 *arg1) {
    Unk8006B490 *head = D_8006B490;
    u32 flags = arg0->unk8;
    D_8006B490 = arg0;
    arg0->next = head;
    if (((flags >> 8) & 0x3F) == 0) {
        if (arg1 != NULL) {
            arg0->unk8 = (flags & ~0x3F00) | ((arg1->unk8 & 0x3F) << 8);
        } else {
            arg0->unk8 = flags & ~0x3F00;
        }
    }
}

Unk8006B490 *func_80041F0C(u32 arg0, s32 arg1) {
    Unk8006B490 *n;
    for (n = D_8006B490; n != NULL; n = n->next) {
        if ((n->unk8 & 0x3F) == arg0 && (arg1 == 0 || n->unk4 == arg1)) {
            return n;
        }
    }
    return NULL;
}

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9[3];
    s32 unkC;
} Unk80041F6C;
void *func_80041F6C(Unk80041F6C *arg0) {
    if (!(arg0->unk8 >> 7)) {
        return &arg0->unkC;
    }
    return (void *)arg0->unkC;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    u32 lo : 6;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 mid : 6;
    u32 f14 : 17;
    u32 top : 1;
} Bf41F94;
void func_80041F94(Bf41F94 *arg0) {
    arg0->unk4 = 0x30;
    arg0->f14 = 3;
    arg0->lo = 7;
    arg0->b6 = 0;
    arg0->b7 = 0;
}

void DrawSync(s32);
void func_80041820(s32);
void func_80041FD4(s32 arg0) {
    DrawSync(0);
    func_80041820(arg0);
}

void func_80040DD0(Unk8006B490 *);
void func_80042004(Unk8006B490 *arg0) {
    Unk8006B490 *n;
    for (n = D_8006B490; n != NULL; n = n->next) {
        if (((n->unk8 >> 8) & 0x3F) == (arg0->unk8 & 0x3F)) {
            func_80040DD0(n);
        }
    }
}

void func_8004206C(s32 *arg0) {
    arg0[2] |= 0x80000000;
}

extern s32 D_8006B494_t asm("D_8006B494");
void func_80042080(s32 arg0) {
    D_8006B494_t = arg0;
}

Unk8006B490 *func_8004208C(Unk8006B490 *arg0, u32 arg1, s32 arg2) {
    if (arg0 != NULL) {
        arg0 = arg0->next;
    } else {
        arg0 = D_8006B490;
    }
    for (; arg0 != NULL; arg0 = arg0->next) {
        if ((arg0->unk8 & 0x3F) == arg1 && (arg2 == 0 || arg0->unk4 == arg2)) {
            return arg0;
        }
    }
    return NULL;
}

typedef struct Obj800420FC {
    struct Obj800420FC *next;
    s32 unk4;
    u32 id : 6;
    u32 f6 : 1;
    u32 f7 : 1;
    u32 parent : 6;
    u32 cnt : 17;
    u32 top : 1;
    s32 unkC;
} Obj800420FC;
extern u8 D_8006B3E0;
s32 func_8003D8F4(s32, s32, s32);
void func_8003F884(void *, s32);

Obj800420FC *func_800420FC(s32 id, s32 a1, s32 a2) {
    Obj800420FC *o = (Obj800420FC *)func_8003D8F4(0x10, D_8006B3E0, 1);
    u32 flags;
    func_8003F884(o, 0x10);
    o->unk4 = 0x30;
    o->cnt = 3;
    o->id = 7;
    o->f6 = 0;
    o->f7 = 0;
    o->unk4 = a1;
    o->unkC = a2;
    o->id = id;
    o->f7 = 1;
    o->next = (Obj800420FC *)D_8006B490;
    D_8006B490 = (Unk8006B490 *)o;
    flags = ((u32 *)o)[2];
    if (o->parent == 0) {
        ((u32 *)o)[2] = flags & ~0x3F00;
    }
    return o;
}

void f_40928_t(s32) asm("func_80040928");
void f_3D504_u(s32) asm("func_8003D504");
void func_800421E8(s32 arg0) {
    f_40928_t(arg0);
    f_3D504_u(arg0);
}

void func_800413F8(Unk8006B490 *);
void func_80042214(Unk8006B490 *arg0) {
    Unk8006B490 *n;
    for (n = D_8006B490; n != NULL; n = n->next) {
        if (((n->unk8 >> 8) & 0x3F) == (arg0->unk8 & 0x3F)) {
            func_800413F8(n);
        }
    }
}

Unk8006B490 *func_8004227C(u32 arg0, s32 arg1, u32 arg2) {
    Unk8006B490 *n;
    for (n = D_8006B490; n != NULL; n = n->next) {
        u32 f = n->unk8;
        if ((f & 0x3F) == arg0 && (arg1 == 0 || (n->unk4 == arg1 && ((f >> 8) & 0x3F) == arg2))) {
            return n;
        }
    }
    return NULL;
}

Unk8006B490 *func_800422E8(Unk8006B490 *arg0, u32 arg1, s32 arg2, u32 arg3) {
    Unk8006B490 *n;
    if (arg0 != NULL) {
        n = arg0->next;
    } else {
        n = D_8006B490;
    }
    for (; n != NULL; n = n->next) {
        u32 f = n->unk8;
        if (((f >> 8) & 0x3F) == arg3 && (f & 0x3F) == arg1 && (arg2 == 0 || n->unk4 == arg2)) {
            return n;
        }
    }
    return NULL;
}

typedef struct {
    void *next;
    s32 tag;
    u32 flags;
} Node80042364;
extern Node80042364 D_80086FD0[5];
extern Unk8006B490 *D_8006B4B0;
void func_8003F884(void *, s32);

void func_80042364(void) {
    s32 i;
    Node80042364 *p = D_80086FD0;
    D_8006B490 = NULL;
    D_8006B4B0 = NULL;
    for (i = 0; i != 5; i++, p++) {
        func_8003F884(p, 12);
        p->flags = (p->flags & ~0x3F) | 0xF;
        switch (i) {
        case 0:
            p->tag = 0x656E696C;
            break;
        case 1:
            p->tag = 0x74616C66;
            break;
        case 2:
            p->tag = 0x306E7573;
            break;
        case 3:
            p->tag = 0x7467696C;
            p->flags = (p->flags & ~0x3F) | 0x11;
            break;
        case 4:
            p->tag = 0x6F726373;
            break;
        }
        func_80041EB4((Unk8006B490 *)p, NULL);
    }
}

typedef struct Bf247C {
    struct Bf247C *next;
    s32 unk4;
    u32 lo : 8;
    u32 b8 : 6;
    u32 hi : 18;
} Bf247C;
extern Bf247C *D_8006B490_b asm("D_8006B490");
void func_8004247C(Bf247C *arg0, s32 arg1) {
    Bf247C *head = D_8006B490_b;
    D_8006B490_b = arg0;
    arg0->next = head;
    arg0->b8 = arg1;
}

typedef struct S424AC { struct S424AC *next; s32 unk4; u32 b0 : 6; u32 b6 : 1; u32 b7 : 1; u32 b8 : 6; u32 b14 : 17; u32 b31 : 1; s32 unkC; } S424AC;
extern S424AC *D_8006B490_z6 asm("D_8006B490");
void f_3F884_z6(void *, s32) asm("func_8003F884");
void func_800424AC(S424AC *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f_3F884_z6(arg0, 0x10);
    arg0->unkC = arg3;
    arg0->b14 = 3;
    arg0->b0 = 7;
    arg0->b6 = 0;
    arg0->b7 = 0;
    arg0->unk4 = 0x30;
    arg0->b0 = arg1;
    arg0->b7 = 1;
    arg0->unk4 = arg2;
    arg0->next = D_8006B490_z6;
    D_8006B490_z6 = arg0;
    if (arg0->b8 == 0) {
        arg0->b8 = 0;
    }
}

typedef struct { u16 x, y; u8 u, v; u16 clut; u8 w, h; u16 fl; } En_h257C;
typedef struct { u8 b0, b1, b2, len; s32 col; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_h257C;
typedef struct { u8 b0, b1, b2, len; s32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_h257C;
typedef struct { u16 h0, h2; u8 p[8]; u16 o[1]; } Tb_h257C;
extern void func_8004257C_h257C(s16, s16, Tb_h257C *, s32, void *, s32, s32) asm("func_8004257C");
extern u8 *D_1F800014_h257C asm("D_1F800014");
extern void AddPrim_h257C(void *, void *) asm("AddPrim");
extern void SetDrawTPage_h257C(void *, s32, s32, s32) asm("SetDrawTPage");
#define CODE(p) ((u8 *)(p))[7]
void func_8004257C_h257C(s16 x, s16 y, Tb_h257C *t, s32 n, void *ot, s32 semi, s32 col) {
    s32 i, cnt, abr;
    u32 o, w1, c1;
    u8 *q;
    En_h257C *e;

    abr = (semi - 1) & 3;
    if (t->h2 >= n) {
        n--;
        if (n != -1) {
            i = 0;
            q = (u8 *)(t->o[n] + (s32)t);
            cnt = *(u16 *)q;
            e = (En_h257C *)(q + 4);
            if (1) {
                for (; i != cnt; i++, e++) {
                    if ((e->fl >> 11) & 1) {
                        Sp_h257C *s = (Sp_h257C *)D_1F800014_h257C;
                        D_1F800014_h257C += sizeof(Sp_h257C);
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
                        AddPrim_h257C(ot, s);
                        if ((e->fl >> 11) & 1) {
                            void *d = D_1F800014_h257C;
                            D_1F800014_h257C += 8;
                            SetDrawTPage_h257C(d, 0, 0, (e->fl & 0xFF) | (abr << 5));
                            AddPrim_h257C(ot, d);
                        }
                    } else {
                        Ft_h257C *p = (Ft_h257C *)D_1F800014_h257C;
                        D_1F800014_h257C += sizeof(Ft_h257C);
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
                        AddPrim_h257C(ot, p);
                    }
                }
            }
        }
    }
}

void f_4257C_a(s32, s32, void *, s32, s32, s32, s32) asm("func_8004257C");
void func_80042928(s16 arg0, s16 arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    f_4257C_a(arg0, arg1, func_80041F6C(arg2), arg3, arg4, arg5, arg6);
}

typedef struct { u16 h0; u16 cnt; u16 pad[4]; u16 offs[1]; } S429B4;
s32 func_800429B4(void *arg0, s32 arg1) {
    S429B4 *p = func_80041F6C(arg0);
    if (arg1 <= p->cnt) {
        arg1--;
        if (arg1 != -1) {
            return p->offs[arg1] + (s32)p;
        }
    }
}

typedef struct { u8 u, v; u8 p[4]; u16 h6; u8 p1[4]; } Sp_h2A10;
typedef struct { u16 n; u8 p[6]; Sp_h2A10 e[1]; } Fr_h2A10;
typedef struct { u16 h0, n; u8 b4, b5, b6, b7; u8 p[4]; u16 ofs[1]; } Ss_h2A10;
/* Move every sprite's UV to where its texture page was loaded, once. */
void func_80042A10(Ss_h2A10 *s)
{
  s32 i;
  s32 j;
  s32 x;
  Fr_h2A10 *f;
  Sp_h2A10 *e;
  if (s->n & 0x8000)
  {
    s->n &= 0x7FFF;
    for (i = 0; i != s->n; i++)
    {
      f = (Fr_h2A10 *) (s->ofs[i] + ((s32) s));
      for (j = 0; j != f->n; j++)
      {
        e = f->e;
        if ((e[j].h6 >> 7) & 3)
        {
          x = (s->b4 & 0x3F) * 2;
        }
        else
        {
          x = (s->b4 & 0x3F) * 4;
        }
        e[j].v += s->b6;
        e[j].u += x;
      }

    }

  }
}

INCLUDE_ASM("asm/nonmatchings/game/unk_80040928", func_80042AE0);

INCLUDE_ASM("asm/nonmatchings/game/unk_80040928", func_80042AE8);

void func_80042B10(void *sp) {
    __asm__ volatile("addu $sp, %0, $zero\n\taddu $fp, $sp, $zero" : : "r"(sp));
}

/* 4 KB of nops ending in a return: likely a reserved patch area. */
void func_80042B20(void) {
    __asm__ volatile ("nop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop");
}

void func_80043B28(void) {
}

INCLUDE_ASM("asm/nonmatchings/game/unk_80040928", func_80043B30);

INCLUDE_ASM("asm/nonmatchings/game/unk_80040928", func_80043F0C);

