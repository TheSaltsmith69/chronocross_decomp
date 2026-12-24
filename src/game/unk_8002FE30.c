#include "common.h"

typedef char *va_hFE30;
#define VA_ARG_hFE30(ap, T) (ap += 4, *(T *)(ap - 4))
extern u32 D_8007EC1C_hFE30 asm("D_8007EC1C");
extern char D_8007EB18_hFE30[] asm("D_8007EB18");
extern char D_8006AED4_hFE30[] asm("D_8006AED4");
extern s32 atoi_hFE30(char *) asm("atoi");
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern u32 strlen(const char *);
extern void func_80029AA4_hFE30(s32, char *, s32, s32, s32) asm("func_80029AA4");
extern void func_800301CC_hFE30(char *) asm("func_800301CC");
/* Debug printf: %d %x %s %b (TRUE!/FALSE) %B (ON!/OFF) %c (text colour), with a width and a leading 0. */
void func_8002FE30(char *fmt, ...) {
    char buf[0x80];
    char out[0x80];
    va_hFE30 ap;
    char *p;
    char *dst;
    char *q;
    char *s;
    char *t;
    u8 zero;
    u8 width;
    u8 c;
    u8 ch;
    s32 n;
    s32 i;
    s32 v;

    zero = 0;
    D_8007EC1C_hFE30 = 0x80808080;
    ap = (char *)&fmt + 4;
    p = fmt;
    dst = D_8007EB18_hFE30;
    while ((c = *p) != 0) {
        if (c == '%') {
            t = buf;
            p++;
            if (*p == '0') {
                zero = 1;
                p++;
            }
            for (c = *p; (u32)(c - '0') < 10; c = *p, t++) {
                p++;
                *t = c;
            }
            p++;
            p--;
            ch = *p;
            *t = 0;
            width = atoi_hFE30(buf);
            strcpy(out, "");
            p++;
            switch (ch) {
            case 'C':
                do { /* FAKE: only steers register allocation */
                    v = VA_ARG_hFE30(ap, s32);
                } while (0);
                D_8007EC1C_hFE30 = v;
                break;
            case 'c':
                v = VA_ARG_hFE30(ap, s32);
                D_8007EC1C_hFE30 = v;
                break;
            case 'B':
                v = VA_ARG_hFE30(ap, s32);
                if (v) {
                    strcpy(out, "ON!");
                } else {
                    strcpy(out, "OFF");
                }
                break;
            case 'b':
                v = VA_ARG_hFE30(ap, s32);
                if (v) {
                    strcpy(out, "TRUE!");
                } else {
                    strcpy(out, "FALSE");
                }
                break;
            case 'S':
            case 's':
                strcpy(out, VA_ARG_hFE30(ap, char *));
                break;
            case 'X':
            case 'x':
                v = VA_ARG_hFE30(ap, s32);
                n = 0;
                q = out;
                for (i = 0; i != 8; i++) {
                    if ((u32)v >> 28) goto digits;
                    v <<= 4;
                }
                n++;
                q[0] = '0';
                q[1] = 0;
                goto pad;
digits:
                for (; i != 8; i++) {
                    n++;
                    *q++ = D_8006AED4_hFE30[(u32)v >> 28];
                    v <<= 4;
                }
                *q = 0;
pad:
                buf[0] = 0;
                q = buf;
                for (; n < width; n++) {
                    if (zero) *q++ = '0'; else *q++ = ' ';
                }
                *q = 0;
                strcat(buf, out);
                strcpy(out, buf);
                break;
            case 'D':
            case 'd':
                v = VA_ARG_hFE30(ap, s32);
                func_80029AA4_hFE30(v, buf, 8, 0, '0');
                s = buf + 1;
                v = buf[0];
                q = out;
                while (v < width) {
                    *q++ = ' ';
                    v++;
                }
                for (v = 0; v != buf[0]; v++) *q++ = *s++;
                *q = 0;
                break;
            default:
                strcpy(buf, out);
                break;
            }
            *dst = 0;
            strcat(dst, out);
            dst += strlen(out);
        } else {
            *dst = c;
            p++;
            dst++;
        }
    }
    *dst = 0;
    func_800301CC_hFE30(D_8007EB18_hFE30);
}

typedef struct { u32 tag; u8 r, g, b, code; s16 x, y; union { struct { u8 u, v; u16 clut; } t; struct { s16 w, h; } s; } k; } Sp_h01CC;
typedef struct { s16 x, y, w, h; } Rc_h01CC;
extern void func_800301CC_h01CC(u8 *) asm("func_800301CC");
extern s32 func_8031BA1C_h01CC() asm("func_8031BA1C");
extern s32 strlen_h01CC(char *) asm("strlen");
extern char *volatile D_8006B1EC_h01CC asm("D_8006B1EC");
extern u8 D_8006B1E9_h01CC asm("D_8006B1E9");
extern u8 D_8006B1E8_h01CC asm("D_8006B1E8");
extern Rc_h01CC D_8007EB08_h01CC asm("D_8007EB08");
extern Rc_h01CC D_8007EC20_h01CC asm("D_8007EC20");
extern u8 D_8006B3F4_h01CC asm("D_8006B3F4");
extern Sp_h01CC *D_1F80000C_h01CC asm("D_1F80000C");
extern Sp_h01CC *D_1F800014_h01CC asm("D_1F800014");
extern Sp_h01CC *D_8007EE18_h01CC asm("D_8007EE18");
extern void func_800115D4_h01CC(Sp_h01CC *) asm("func_800115D4");
extern void func_80011474_h01CC(Sp_h01CC *, s32) asm("func_80011474");
extern u8 D_8007EC1C_h01CC[] asm("D_8007EC1C");
extern u8 D_8007EB0E_h01CC asm("D_8007EB0E");
extern u16 D_8007EB12_h01CC asm("D_8007EB12");
extern s32 D_8007EC18_h01CC asm("D_8007EC18");
extern u8 D_8006B1F0_h01CC asm("D_8006B1F0");
extern void func_800114A4_h01CC(Sp_h01CC *, s32) asm("func_800114A4");
extern void func_80011694_h01CC(Sp_h01CC *) asm("func_80011694");
extern u16 D_8007EB10_h01CC asm("D_8007EB10");
extern void SetDrawTPage_h01CC(Sp_h01CC *, s32, s32, s32) asm("SetDrawTPage");
extern void AddPrim_h01CC(s32, Sp_h01CC *) asm("AddPrim");
void func_800301CC_h01CC(u8 *str) {
    s32 step, n;
    u32 e;
    u32 ch;
    u32 bt;
    u32 w;
    u32 k;
    u32 c;
    Sp_h01CC *p, *q;
    u8 *s;

    if (D_8006B1EC_h01CC != 0) {
        func_8031BA1C_h01CC(D_8006B1EC_h01CC, str, strlen_h01CC(str));
    }
    step = 8;
    if (D_8006B1E9_h01CC != 0) {
        step = 6;
    }
    s = str;
    while ((ch = *s) != 0) {
        c = ch;
        s++;
        switch (c & 0xFF) {
        case 9:
            n = step * 4;
            D_8007EB08_h01CC.x--;
            e = step * 4;
            D_8007EB08_h01CC.x = (D_8007EB08_h01CC.x + e) & ~e;
            break;
        case 10:
            D_8007EB08_h01CC.x = D_8007EC20_h01CC.x;
            D_8007EB08_h01CC.y += step;
            break;
        default:
            if ((c & 0xFF) == 0x20) {
                D_8007EB08_h01CC.x += step;
            } else if ((c & 0xFF) >= 0x20) {
                if (D_8007EC20_h01CC.x + D_8007EC20_h01CC.w < D_8007EB08_h01CC.x) {
                    D_8007EB08_h01CC.x = D_8007EC20_h01CC.x;
                    D_8007EB08_h01CC.y += step;
                }
                if (D_8006B3F4_h01CC == 0) {
                    p = D_1F800014_h01CC;
                    D_1F800014_h01CC = p + 1;
                    if (D_1F80000C_h01CC < D_1F800014_h01CC) {
                        D_1F800014_h01CC = p;
                        return;
                    }
                } else {
                    p = D_8007EE18_h01CC;
                    D_8007EE18_h01CC = p + 1;
                }
                func_800115D4_h01CC(p);
                func_80011474_h01CC(p, 0);
                p->r = D_8007EC1C_h01CC[0];
                p->g = D_8007EC1C_h01CC[1];
                p->b = D_8007EC1C_h01CC[2];
                bt = c & 0x7F;
                c = (s8)bt;
                if (c >= 0x60) {
                    c = bt - 0x20;
                }
                e = c;
                k = e - 0x20;
                {
                    s32 a, u, v, cl;
                    a = k >> 5;
                    a &= 1;
                    u = (k & 0x1F) * 8;
                    v = ((k >> 3) & 8) + D_8007EB0E_h01CC;
                    cl = D_8007EB12_h01CC + a + D_8006B1E9_h01CC * 2;
                    p->k.t.u = u;
                    p->k.t.clut = cl;
                    p->k.t.v = v;
                }
                p->x = D_8007EB08_h01CC.x;
                p->y = D_8007EB08_h01CC.y;
                if (p->y > 0xE0) {
                    if (D_8006B3F4_h01CC != 0) {
                        D_8007EE18_h01CC--;
                    } else {
                        D_1F800014_h01CC--;
                    }
                    break;
                }
                if (p->y < 0) {
                    if (D_8006B3F4_h01CC != 0) {
                        D_8007EE18_h01CC--;
                    } else {
                        D_1F800014_h01CC--;
                    }
                    break;
                }
                if (D_8006B1E8_h01CC == 0) {
                    AddPrim_h01CC(D_8007EC18_h01CC, p);
                }
                D_8007EB08_h01CC.x += step;
                if (D_8006B1F0_h01CC == 0) {
                    if (D_8006B3F4_h01CC != 0) {
                        q = D_8007EE18_h01CC;
                        D_8007EE18_h01CC = q + 1;
                    } else {
                        q = D_1F800014_h01CC;
                        D_1F800014_h01CC = q + 1;
                    }
                    *q = *p;
                    func_800114A4_h01CC(q, 0);
                    q->r = 0;
                    q->g = 0;
                    q->b = 0;
                    q->x++;
                    q->y++;
                    AddPrim_h01CC(D_8007EC18_h01CC, q);
                }
                if (D_8006B1F0_h01CC != 0) {
                    if (D_8006B3F4_h01CC != 0) {
                        q = D_8007EE18_h01CC;
                        D_8007EE18_h01CC = q + 1;
                    } else {
                        q = D_1F800014_h01CC;
                        D_1F800014_h01CC = q + 1;
                    }
                    func_80011694_h01CC(q);
                    func_80011474_h01CC(q, 1);
                    q->r = 0x60;
                    q->g = 0x60;
                    q->b = 0x60;
                    q->k.s.w = step;
                    q->k.s.h = step;
                    q->x = p->x;
                    q->y = p->y;
                    AddPrim_h01CC(D_8007EC18_h01CC, q);
                }
                if (D_8006B3F4_h01CC != 0) {
                    q = D_8007EE18_h01CC;
                    D_8007EE18_h01CC = (Sp_h01CC *)((u8 *)q + 8);
                } else {
                    q = D_1F800014_h01CC;
                    D_1F800014_h01CC = (Sp_h01CC *)((u8 *)q + 8);
                }
                SetDrawTPage_h01CC(q, 0, 0, D_8007EB10_h01CC);
                AddPrim_h01CC(D_8007EC18_h01CC, q);
            }
            break;
        }
    }
}

extern s32 D_8006B1EC;
extern s16 D_8007EC20[];
extern s16 D_8007EB08[];
void func_80030680(void) {
    D_8006B1EC = 0;
    D_8007EB08[0] = D_8007EC20[0];
    D_8007EB08[1] = D_8007EC20[1];
}

extern s16 D_8007EB0C[];
extern u16 D_8007EB10;
extern u16 D_8007EB12;
extern s16 D_80062E40[];

void func_800306AC(s32 x, s32 y) {
    D_8007EB0C[0] = x;
    D_8007EB0C[1] = y;
    D_8007EB12 = GetClut(x, y + 8);
    D_8007EB10 = GetTPage(0, 2, x, y);
    D_80062E40[0x98 / 2] = x;
    D_80062E40[0x9A / 2] = y;
    D_80062E40[0xC / 2] = x;
    D_80062E40[0xE / 2] = y + 8;
    func_80033530(D_80062E40);
}

extern s32 D_8007EC1C;
void func_800307CC(u8 arg0);
void func_8003073C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_8007EC1C = 0x80808080;
    D_8007EC20[0] = arg0;
    D_8007EC20[1] = arg1;
    D_8007EC20[2] = arg2;
    D_8007EC20[3] = arg3;
    func_800307CC(0);
}

typedef struct { u16 a, b; } P80030784;
extern P80030784 D_8007EB08_r asm("D_8007EB08");
P80030784 func_80030784(void) {
    return D_8007EB08_r;
}

typedef struct { u16 a, b; } P800307AC;
extern P800307AC D_8007EB08_t asm("D_8007EB08");
void func_800307AC(P800307AC arg0) {
    D_8007EB08_t.a = arg0.a;
    D_8007EB08_t.b = arg0.b;
}

extern u8 D_8006B1E9;
extern u8 D_8006B1EA;
void func_800307CC(u8 arg0) {
    D_8006B1E9 = arg0;
    if (arg0) {
        D_8006B1EA = 6;
    } else {
        D_8006B1EA = 8;
    }
}

extern s32 D_8007EC18;
void func_800307F8(s32 arg0) {
    D_8007EC18 = arg0;
}

extern u8 D_8006B1E9_t asm("D_8006B1E9");
u8 func_80030804(void) {
    return D_8006B1E9_t;
}

typedef struct {
    u32 id : 9;
    u32 len : 6;
    u32 ext : 1;
    u32 pad : 16;
    u32 unk4;
} Unk80030814;

void *func_80030814(u8 *p, s32 id) {
    Unk80030814 h;
    u16 *hp;
    if (p != NULL) {
        hp = (u16 *)&h;
        do {
            *hp = *(u16 *)p;
            if (h.id == id) {
                return p;
            }
            if (h.id == 0) {
                break;
            }
            if (h.ext) {
                p = *(u8 **)(p + ((((Unk80030814 *)p)->len + 3) & ~3));
            } else {
                p += h.len;
            }
        } while (p != NULL);
    }
    return NULL;
}

extern s32 D_8006B208;
extern s32 D_8006B204;
extern s32 D_8006B1FC;
extern s32 D_8006B1F8;
extern s32 D_8006B1F4;
extern s32 D_8006B20C;
extern s32 D_8006B200;
void func_800308A4(void) {
    D_8006B208 = 0;
    D_8006B204 = 0;
    D_8006B1FC = 0;
    D_8006B1F8 = 0;
    D_8006B1F4 = 0;
    D_8006B20C = 0;
    D_8006B200 = 0;
}

extern s32 D_8006B1F4;
void func_800308E0(s32 arg0) {
    D_8006B1F4 = arg0;
}

extern s32 D_8006B200_t asm("D_8006B200");
void func_800308EC(s32 arg0) {
    D_8006B200_t = arg0;
}

extern s32 D_8006B1F8;
void func_800308F8(s32 arg0) {
    D_8006B1F8 = arg0;
}

extern s32 D_8006B1FC;
void func_80030904(s32 arg0) {
    D_8006B1FC = arg0;
}

extern s32 D_8006B20C_t asm("D_8006B20C");
void func_80030910(s32 arg0) {
    D_8006B20C_t = arg0;
}

extern s32 D_8006B204_t asm("D_8006B204");
void func_8003091C(s32 arg0) {
    D_8006B204_t = arg0;
}

extern s32 D_8006B208_t asm("D_8006B208");
void func_80030928(s32 arg0) {
    D_8006B208_t = arg0;
}

s32 func_80030934(s32 arg0) {
    if (D_8006B1F4 != 0) {
        return ((s32 (*)(s32))D_8006B1F4)(arg0);
    }
    return 0;
}

extern s32 (*D_8006B200_f)(void) asm("D_8006B200");
s32 func_80030968(void) {
    if (D_8006B200_f != NULL) {
        return D_8006B200_f();
    }
    return 0;
}

extern s32 (*D_8006B1FC_f)(void) asm("D_8006B1FC");
s32 func_8003099C(void) {
    if (D_8006B1FC_f != NULL) {
        return D_8006B1FC_f();
    }
    return 0;
}

extern s32 (*D_8006B1F8_f)(void) asm("D_8006B1F8");
s32 func_800309D0(void) {
    s32 r;
    if (D_8006B1F8_f == NULL) {
        r = 0;
    } else {
        r = D_8006B1F8_f();
    }
    return r;
}

extern s32 (*D_8006B20C_f)(void) asm("D_8006B20C");
s32 func_80030A04(void) {
    s32 r;
    if (D_8006B20C_f == NULL) {
        r = 0;
    } else {
        r = D_8006B20C_f();
    }
    return r;
}

extern s32 (*D_8006B208_f)(void) asm("D_8006B208");
s32 func_80030A38(void) {
    s32 r;
    if (D_8006B208_f == NULL) {
        r = 0;
    } else {
        r = D_8006B208_f();
    }
    return r;
}

extern s32 (*D_8006B204_f)(void) asm("D_8006B204");
s32 func_80030A6C(void) {
    s32 r;
    if (D_8006B204_f == NULL) {
        r = 0;
    } else {
        r = D_8006B204_f();
    }
    return r;
}

extern s32 D_8006B23C;
extern s16 D_8006B230;
extern s32 D_8007ED90;
extern s32 D_8006B234;
extern u8 D_8006B214[];
extern u8 D_8007ED58[];
extern u8 D_8006B21C[];
extern u8 D_8007ED98[];

void func_80030AA0(void) {
    s32 t;
    s32 a, b;
    if (D_8006B23C != 0) {
        t = D_8006B23C;
        D_8006B234 = D_8006B230 + (D_8007ED90 - D_8006B230) * t / 256;
        a = func_80032EB4(D_8006B214, D_8007ED58, t);
        b = func_80032EB4(D_8006B21C, D_8007ED98, D_8006B23C);
        a *= D_8006B23C;
        b *= D_8006B23C;
        if (a < 256 && b < 256) {
            func_800318BC();
            D_8006B23C = 0;
        } else {
            func_800318BC();
            D_8006B23C = t;
        }
    }
}


INCLUDE_RODATA("asm/nonmatchings/game/unk_8002FE30", D_80062E40);

typedef struct { s16 m[3][3]; s32 t[3]; } M_B98;
typedef struct { s16 vx, vy, vz, pad; } SV_B98;
typedef struct { s16 x, y, z; } S3_B98;
typedef struct { s32 vx, vy, vz, pad; } V_B98;
typedef struct L_B98 { struct L_B98 *next; } L_B98;
typedef struct {
    u32 u0;
    u8 pad4[2];
    s16 u6;
    s16 u8;
    s16 uA;
    u8 uC, uD, uE, uF;
    L_B98 *u10;
    u8 u14[4];
} C_B98;
typedef struct {
    u8 pad0[4];
    C_B98 *u4;
    s32 u8;
    s32 uC;
    s32 u10;
    s16 u14;
    u8 pad16[2];
    s32 u18;
    M_B98 m;
} O_B98;
typedef struct { u8 pad[0x1F4]; s16 u1F4; } R_B98;
extern S3_B98 D_8006B214_s asm("D_8006B214");
extern u16 D_8006B22C;
extern u8 D_8006B238;
extern s8 D_8006B3EF;
extern u8 D_8006B3F4;
extern M_B98 D_8007ED70_m asm("D_8007ED70");
void func_800314D4_x(void *, void *, void *, void *, s32, s32, u8) asm("func_800314D4");
static inline s32 cnt_B98(L_B98 *l) {
    s32 n;
    if ((s32)l > 0) {
        return (s32)l;
    }
    n = 0;
    while (l != NULL) {
        l = l->next;
        n++;
    }
    return n;
}
void func_80030B98(O_B98 *o) {
    C_B98 *c;
    L_B98 *l;
    s32 n;
    s32 m;
    s32 ang;
    u16 a16;
    s32 at;
    R_B98 *r;
    SV_B98 sv;
    V_B98 sc;
    V_B98 sq;
    SV_B98 sv2;
    char buf[8];
    c = o->u4;
    if (o->u8 == 0) {
        l = c->u10;
        if ((s32)l < 0) {
            func_800314D4_x(c->u10, &o->u8, &o->uC, &o->u10, c->u8, cnt_B98(l), 1);
        } else {
            func_800314D4_x(c->u14, &o->u8, &o->uC, &o->u10, c->u8, cnt_B98(l), 0);
        }
    }
    if (c->u0 & 1) {
        r = (R_B98 *)func_800321B8(&o->m, c->uC, c->uD, c->uE, c->uF, 0);
        if (((c->u0 >> 5) & 1) && r != NULL) {
            sc.vx = r->u1F4;
            sc.vy = r->u1F4;
            sc.vz = r->u1F4;
            ScaleMatrix(&o->m, &sc);
        }
    }
    ang = func_8002B1CC(o->u14, c->u6);
    func_8002E948(o->u8, (u16)ang, &sv);
    ApplyMatrixSV(&o->m, &sv, &sv);
    sv.vx += o->m.t[0];
    sv.vy += o->m.t[1];
    sv.vz += o->m.t[2];
    func_80032EB4(&D_8006B214_s, &sv, c->uA);
    if ((c->u0 >> 6) & 1) {
        sc.vx = D_8006B214_s.x;
        sc.vy = 0;
        sc.vz = D_8006B214_s.z;
        Square0(&sc, &sq);
        if (SquareRoot0(sq.vx + sq.vz) > 0x1800) {
            at = func_80027684(D_8006B214_s.z, D_8006B214_s.x);
            D_8006B214_s.x = (func_80025114(at) * 0x1800) / 4096;
            D_8006B214_s.z = (func_80025044(at) * 0x1800) / 4096;
        }
    }
    func_8002E948(o->uC, (u16)ang, &sv);
    ApplyMatrixSV(&o->m, &sv, &sv);
    sv.vx += o->m.t[0];
    sv.vy += o->m.t[1];
    sv.vz += o->m.t[2];
    func_80032EB4(D_8006B21C, &sv, c->uA);
    func_8002E948(o->u10, (u16)ang, &sv);
    D_8006B234 = sv.vx;
    D_8006B22C = sv.vy;
    if (!((c->u0 >> 4) & 1) && c->uC != 0 && D_8006B214_s.y > 0) {
        D_8006B214_s.y = 0;
    }
    func_800318BC();
    if (!((c->u0 >> 4) & 1) && c->uC != 0) {
        sv2.vx = D_8006B214_s.x;
        sv2.vy = D_8006B214_s.y;
        sv2.vz = D_8006B214_s.z;
        sv2.vy = 0;
        ApplyMatrixSV(&D_8007ED70_m, &sv2, &sv2);
        sv2.vx += D_8007ED70_m.t[0];
        sv2.vy += D_8007ED70_m.t[1];
        sv2.vz += D_8007ED70_m.t[2];
        if (sv2.vy < 0x100) {
            D_8007ED70_m.t[1] += 0x100 - sv2.vy;
        }
    }
    if (D_8006B3EF != 0 && D_8006B3F4 != 0) {
        func_8003F884(buf, 8);
        *(s32 *)buf = o->u18;
        func_8002FE30("                       %s\n", buf);
    }
    if (D_8006B238 == 0) {
        if (o->u8 != 0) {
            func_8003D504(o->u8);
            o->u8 = 0;
        }
        if (o->uC != 0) {
            func_8003D504(o->uC);
            o->uC = 0;
        }
        if (o->u10 != 0) {
            func_8003D504(o->u10);
            o->u10 = 0;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_8002FE30", D_800632FC);

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h1074;
typedef struct { s32 x, y, z, w; } V4_h1074;
typedef struct { s16 x, y, z, w; } Sv_h1074;
typedef struct { u8 p[0x1F4]; s16 h1F4; } R1_h1074;
typedef struct Ls_h1074 { struct Ls_h1074 *next; u16 h4, h6, h8; s16 hA; u16 hC, hE, h10, h12; } Ls_h1074;
typedef struct { u32 f0 : 1, f1 : 3, f4 : 1, f5 : 1, f6 : 26; u8 p[8]; u8 bC, bD, bE, bF; Ls_h1074 *w10; Ls_h1074 l14; } Cm_h1074;
typedef struct Ob_h1074 { struct Ob_h1074 *next; Cm_h1074 *w4; s32 w8, wC, w10; u16 h14; s32 w18; Mt_h1074 m1C; } Ob_h1074;
extern void *func_80031074_h1074(Cm_h1074 *, s32) asm("func_80031074");
extern u8 D_8006B479_h1074 asm("D_8006B479");
extern u8 D_8006B238_h1074 asm("D_8006B238");
extern Ob_h1074 *D_8006B210_h1074 asm("D_8006B210");
extern u8 D_8006B3F4_h1074 asm("D_8006B3F4");
extern s32 func_803401EC_h1074(s32) asm("func_803401EC");
extern void func_80029DD8_h1074(char *) asm("func_80029DD8");
extern void func_8002FE30_h1074(char *, s32, s32, s32) asm("func_8002FE30");
extern R1_h1074 *func_800321B8_h1074(Mt_h1074 *, s32, s32, s32, s32, s32) asm("func_800321B8");
extern void ScaleMatrix_h1074(Mt_h1074 *, V4_h1074 *) asm("ScaleMatrix");
extern void ApplyMatrixSV_h1074(Mt_h1074 *, Sv_h1074 *, Sv_h1074 *) asm("ApplyMatrixSV");
extern Sv_h1074 D_8006B214_h1074 asm("D_8006B214");
extern Sv_h1074 D_8006B21C_h1074 asm("D_8006B21C");
extern s32 D_8006B234_h1074 asm("D_8006B234");
extern u16 D_8006B22C_h1074 asm("D_8006B22C");
extern void func_800318BC_h1074(void) asm("func_800318BC");
extern s32 D_8007ED68_h1074 asm("D_8007ED68");
extern void func_80033080_h1074() asm("func_80033080");
extern Ob_h1074 *func_8003C630_h1074(s32, void *) asm("func_8003C630");
extern void func_8003D504_h1074(s32) asm("func_8003D504");
static __inline__ s32 cnt_h1074(Ls_h1074 *l) {
s32 n;
Ls_h1074 *q;
if ((s32)l > 0) {
return (s32)l;
}
q = (Ls_h1074 *)l;
n = 0;
while (q != 0) {
q = q->next;
n++;
}
return n;
}
static __inline__ void fr_h1074(Ob_h1074 *q) {
    for (; q != 0; q = q->next) {
                if (q->w8 != 0) {
                    func_8003D504_h1074(q->w8);
                    q->w8 = 0;
                }
                if (q->wC != 0) {
                    func_8003D504_h1074(q->wC);
                    q->wC = 0;
                }
                if (q->w10 != 0) {
                    func_8003D504_h1074(q->w10);
                    q->w10 = 0;
                }
    }
}
static __inline__ Ob_h1074 *tail_h1074(void) {
    Ob_h1074 *q = D_8006B210_h1074;
    Ob_h1074 *la = 0;
    while (q != 0) {
        la = q;
        q = q->next;
    }
    return la;
}
void *func_80031074_h1074(Cm_h1074 *c, s32 a1) {
    Mt_h1074 m;
    V4_h1074 sc;
    Sv_h1074 v;
    Ob_h1074 *o, *q, *la;
    Ls_h1074 *l;
    R1_h1074 *r;
    s32 t;

    if (D_8006B479_h1074 == 0) {
        D_8006B238_h1074 = 1;
    }
    if (D_8006B210_h1074 != 0) {
        switch (c->f1) {
        case 0:
        case 1:
            break;
        case 2:
            return 0;
        }
    }
    if (D_8006B3F4_h1074 != 0 && !(func_803401EC_h1074(c->bC) && func_803401EC_h1074(c->bE))) {
        func_80029DD8_h1074("\221\212\221\316\222l\202\360\216w\222\350\202\265\202\304\202\242\202\351\ntarget\ncaster\n\202\252\202\313\202\245");
        return 0;
    }
    r = func_800321B8_h1074(&m, c->bC, c->bD, c->bE, c->bF, 0);
    if (c->f5 && r != 0) {
        sc.x = r->h1F4;
        sc.y = r->h1F4;
        sc.z = r->h1F4;
        ScaleMatrix_h1074(&m, &sc);
    }
    if (c->f1 != 1) {
        l = c->w10;
        if ((s32)l >= 0) {
            l = &c->l14;
        }
        v.x = l->h4;
        v.y = l->h6;
        v.z = l->h8;
        ApplyMatrixSV_h1074(&m, &v, &v);
        v.x += m.t[0];
        v.y += m.t[1];
        v.z += m.t[2];
        D_8006B214_h1074.x = v.x;
        D_8006B214_h1074.y = v.y;
        D_8006B214_h1074.z = v.z;
        v.x = l->hC;
        v.y = l->hE;
        v.z = l->h10;
        ApplyMatrixSV_h1074(&m, &v, &v);
        v.x += m.t[0];
        v.y += m.t[1];
        v.z += m.t[2];
        D_8006B21C_h1074.x = v.x;
        D_8006B21C_h1074.y = v.y;
        D_8006B21C_h1074.z = v.z;
        D_8006B234_h1074 = l->hA;
        D_8006B22C_h1074 = l->h12;
        func_800318BC_h1074();
        if (0) {
            func_8002FE30_h1074("              set camera by %x\n", 0, 0, 0);
            func_8002FE30_h1074("              Projection:   %x\n", 0, 0, 0);
            func_8002FE30_h1074("         eye:          %4x,%4x,%4x\n", 0, 0, 0);
            func_8002FE30_h1074("         at:           %4x,%4x,%4x\n", 0, 0, 0);
        }
    }
    D_8007ED68_h1074 = a1;
    if (cnt_h1074(c->w10) < 2) {
        return 0;
    }
    o = func_8003C630_h1074(0x3C, func_80033080_h1074);
    o->w4 = c;
    o->h14 = 0;
    o->w18 = a1;
    o->m1C = m;
    o->wC = 0;
    o->w8 = 0;
    o->w10 = 0;
    if (c->f1 == 1) {
        la = tail_h1074();
        if (la != 0) {
            la->next = o;
        } else {
            fr_h1074(D_8006B210_h1074);
            D_8006B210_h1074 = o;
        }
        o->next = 0;
    } else {
        q = D_8006B210_h1074;
        o->next = q;
        fr_h1074(q);
        D_8006B210_h1074 = o;
    }
    return o;
}

typedef struct E314D4 {
    struct E314D4 *next;
    s16 u4, u6, u8, uA, uC, uE, u10, u12;
} E314D4;
typedef struct { s16 x, y, z, w; } V314D4;
typedef struct {
    s32 n;
    u8 pad4[0x10];
    V314D4 v[1];
} L314D4;
s32 func_8003D8F4(s32, s32, s32);
void func_8002F078();
void func_8002E768();
void func_8003D504(s32);
void func_80029D9C(void);
void func_8002EF9C();
void func_800314D4(E314D4 *list, L314D4 **outA, L314D4 **outB, L314D4 **outC, s32 mode, s32 count, u8 linked) {
    s32 cnt = count;
    V314D4 *buf;
    V314D4 *p;
    L314D4 *a;
    L314D4 *b;
    L314D4 *c;
    E314D4 *e;
    V314D4 *src;
    V314D4 *d1;
    V314D4 *d2;
    s32 n;
    s32 i;
    if (cnt < 5) {
        n = 5;
    } else {
        n = cnt;
    }
    buf = (V314D4 *)func_8003D8F4(n << 4, 0, 1);
    n <<= 7;
    n += 0x1C;
    a = (L314D4 *)func_8003D8F4(n, 1, 1);
    b = (L314D4 *)func_8003D8F4(n, 1, 1);
    c = (L314D4 *)func_8003D8F4(n, 1, 1);
    a->n = 0;
    b->n = 0;
    c->n = 0;
    if (linked) {
        for (p = buf, i = 0, e = list; i != cnt; i++, p++) {
            p->x = e->uC;
            p->y = e->uE;
            p->z = e->u10;
            e = e->next;
        }
    } else {
        for (p = buf, i = 0, e = list; i != cnt; i++, p++) {
            p->x = e->uC;
            p->y = e->uE;
            p->z = e->u10;
            e++;
        }
    }
    func_8002F078(cnt, buf, func_8002EF9C, b);
    b->n++;
    func_8002E768(b);
    if (linked) {
        for (p = buf, i = 0, e = list; i != cnt; i++, p++) {
            p->x = e->u4;
            p->y = e->u6;
            p->z = e->u8;
            e = e->next;
        }
    } else {
        for (p = buf, i = 0, e = list; i != cnt; i++, p++) {
            p->x = e->u4;
            p->y = e->u6;
            p->z = e->u8;
            e++;
        }
    }
    func_8002F078(cnt, buf, func_8002EF9C, a);
    a->n++;
    func_8002E768(a);
    if (linked) {
        for (p = buf, i = 0, e = list; i != cnt; i++, p++) {
            p->x = e->uA;
            p->y = e->u12;
            p->z = 0;
            e = e->next;
        }
    } else {
        for (p = buf, i = 0, e = list; i != cnt; i++, p++) {
            p->x = e->uA;
            p->y = e->u12;
            p->z = 0;
            e++;
        }
    }
    func_8002F078(cnt, buf, func_8002EF9C, c);
    c->n++;
    func_8002E768(c);
    n = a->n - 1;
    if (a->n == b->n && c->n != a->n) {
        func_80029D9C();
    }
    switch (mode) {
    case 1:
        d1 = a->v;
        src = b->v;
        d2 = c->v;
        break;
    case 2:
        d2 = a->v;
        d1 = b->v;
        src = c->v;
        break;
    default:
        src = a->v;
        d1 = b->v;
        d2 = c->v;
        break;
    }
    if (n > 0) {
        i = 0;
        do {
            d1->w = src->w;
            d2->w = src->w;
            src++;
            d1++;
            d2++;
        } while (++i != n);
    }
    func_8003D504((s32)buf);
    *outA = a;
    *outB = b;
    *outC = c;
}

typedef struct { s32 x, y, z, w; } V4_h18BC;
typedef struct { s16 x, y, z, w; } S4_h18BC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h18BC;
typedef struct { s16 x, y, z; } S3_h18BC;
extern S4_h18BC D_8006B21C_h18BC asm("D_8006B21C");
extern S4_h18BC D_8006B214_h18BC asm("D_8006B214");
extern S4_h18BC D_8006B224_h18BC asm("D_8006B224");
extern u16 D_8006B22C_h18BC asm("D_8006B22C");
extern s32 func_80027684_h18BC(s32, s32) asm("func_80027684");
extern void RotMatrix_h18BC(S4_h18BC *, Mt_h18BC *) asm("RotMatrix");
extern void ApplyMatrixSV_h18BC(Mt_h18BC *, S4_h18BC *, S4_h18BC *) asm("ApplyMatrixSV");
extern void VectorNormal_h18BC(V4_h18BC *, V4_h18BC *) asm("VectorNormal");
extern void OuterProduct12_h18BC(V4_h18BC *, V4_h18BC *, V4_h18BC *) asm("OuterProduct12");
extern Mt_h18BC D_8007ED70_h18BC asm("D_8007ED70");
extern void ApplyMatrix_h18BC(Mt_h18BC *, S4_h18BC *, V4_h18BC *) asm("ApplyMatrix");
extern u8 D_8006B22E_h18BC asm("D_8006B22E");
extern s32 D_8006B23C_h18BC asm("D_8006B23C");
static __inline__ void look_h18BC(S4_h18BC *fr, S4_h18BC *at, S4_h18BC *up, Mt_h18BC *m) {
    V4_h18BC a, z, x, y;
    s32 e;

    a.x = at->x - fr->x;
    a.y = at->y - fr->y;
    a.z = at->z - fr->z;
    e = up->x;
    y.x = e;
    y.y = up->y;
    y.z = up->z;
    VectorNormal_h18BC(&a, &z);
    OuterProduct12_h18BC(&y, &z, &a);
    VectorNormal_h18BC(&a, &x);
    OuterProduct12_h18BC(&z, &x, &a);
    VectorNormal_h18BC(&a, &y);
    if (m) e = 1; /* FAKE: leaves no code, decides registers */
    m->m[0][0] = x.x;
    m->m[0][1] = x.y;
    m->m[0][2] = x.z;
    m->m[1][0] = y.x;
    m->m[1][1] = y.y;
    m->m[1][2] = y.z;
    m->m[2][0] = z.x;
    m->m[2][1] = z.y;
    m->m[2][2] = z.z;
    ApplyMatrix_h18BC(m, fr, &a);
    D_8006B22E_h18BC = 1;
    D_8006B23C_h18BC = 0;
    m->t[0] = -a.x;
    m->t[1] = -a.y;
    m->t[2] = -a.z;
}
void func_800318BC(void) {
    s32 nw;
    S4_h18BC u;
    S4_h18BC r;
    V4_h18BC d;
    Mt_h18BC m;

    d.x = D_8006B21C_h18BC.x - D_8006B214_h18BC.x;
    d.y = D_8006B21C_h18BC.y - D_8006B214_h18BC.y;
    d.z = D_8006B21C_h18BC.z - D_8006B214_h18BC.z;
    nw = -d.x;
    r.y = func_80027684_h18BC(nw, -d.z);
    r.x = 0;
    r.z = D_8006B22C_h18BC * 4;
    RotMatrix_h18BC(&r, &m);
    u.x = 0;
    u.y = 0x1000;
    u.z = 0;
    ApplyMatrixSV_h18BC(&m, &u, &D_8006B224_h18BC);
    if (u.y) nw = 1; /* FAKE: leaves no code, decides registers */
    look_h18BC(&D_8006B214_h18BC, &D_8006B21C_h18BC, &D_8006B224_h18BC, &D_8007ED70_h18BC);
}

typedef struct { s16 x, y, z, w; } Sv_h1AC0;
typedef struct { s32 x, y, z, w; } Vc_h1AC0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h1AC0;
typedef struct { u8 p[0x84]; s32 w84; u8 p1[0x1C]; s16 hA4; u16 hA6; } Ob_h1AC0;
typedef struct { s32 w0, w4; u32 w8; } Nd_h1AC0;
typedef struct { s16 h0, h2, h4, h6, h8, hA; s32 wC, w10, w14, w18; Nd_h1AC0 *w1C; } Ev_h1AC0;
typedef struct { Ob_h1AC0 *o; s16 h4, h6, h8; u8 p[0xA]; u8 b14; } Hd_h1AC0;
extern void func_80026404_h1AC0(Mt_h1AC0 *, Vc_h1AC0 *) asm("func_80026404");
extern void RotMatrix_h1AC0(Sv_h1AC0 *, Mt_h1AC0 *) asm("RotMatrix");
extern Hd_h1AC0 *func_8003099C_h1AC0(s32) asm("func_8003099C");
extern Hd_h1AC0 *func_800309D0_h1AC0(s32) asm("func_800309D0");
extern Hd_h1AC0 *func_80030934_h1AC0(s32) asm("func_80030934");
extern void func_800324F0_h1AC0(Ob_h1AC0 *, s32, Sv_h1AC0 *, Mt_h1AC0 *) asm("func_800324F0");
extern Ob_h1AC0 *func_80041F6C_h1AC0(Nd_h1AC0 *) asm("func_80041F6C");
extern s32 func_80027684_h1AC0(s32, s32) asm("func_80027684");
extern void func_8002B070_h1AC0(Sv_h1AC0 *, s32, Sv_h1AC0 *, Sv_h1AC0 *, Sv_h1AC0 *) asm("func_8002B070");
extern Mt_h1AC0 D_8007ED28_h1AC0 asm("D_8007ED28");
extern Sv_h1AC0 D_8007EC28_h1AC0[] asm("D_8007EC28");
#define ROT(r_, m_, x_, y_, z_) { Sv_h1AC0 *p_ = r_; Mt_h1AC0 *q_ = m_; (r_)->x = x_; (r_)->y = y_; (r_)->z = z_; RotMatrix_h1AC0(p_, q_); }
extern Ob_h1AC0 *func_80031AC0_h1AC0(Mt_h1AC0 *m, s32 what, s32 n) asm("func_80031AC0");
Ob_h1AC0 *func_80031AC0_h1AC0(Mt_h1AC0 *m, s32 what, s32 n) {
    Vc_h1AC0 v;
    Sv_h1AC0 r, c;
    Ob_h1AC0 *ret = 0;
    Ob_h1AC0 *o;
    Hd_h1AC0 *q;
    s32 i, sum;

    c.x = 0;
    c.y = 0;
    c.z = 0;
    switch (what) {
    case 7:
    case 0x18:
    zero:
        v.x = 0;
        v.y = 0;
        v.z = 0;
        func_80026404_h1AC0(m, &v);
        ROT(&r, m, 0, 0, 0)
        break;
    case 0x19:
        o = func_8003099C_h1AC0(0)->o;
        goto side;
    case 0x1A:
        o = func_800309D0_h1AC0(0)->o;
    side:
        if (o->w84 > 0) {
            v.x = 0x800;
            v.y = 0;
            v.z = 0;
            func_80026404_h1AC0(m, &v);
            ROT(&r, m, 0, 0, 0)
        } else {
            v.x = -0x800;
            v.y = 0;
            v.z = 0;
            func_80026404_h1AC0(m, &v);
            ROT(&r, m, 0, 0x800, 0)
        }
        break;
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        q = func_800309D0_h1AC0(what - 0xD);
        if (q == 0) {
            goto zero;
        }
        o = q->o;
        func_800324F0_h1AC0(o, n, &c, m);
        ROT(&r, m, 0, o->hA6, 0)
        ret = o;
        break;
    case 0xA:
    case 0xB:
        q = func_8003099C_h1AC0(what - 9);
        if (q == 0) {
            goto zero;
        }
        o = q->o;
        func_800324F0_h1AC0(o, n, &c, m);
        ROT(&r, m, 0, o->hA6, 0)
        ret = o;
        break;
    case 1:
    case 9:
        q = func_8003099C_h1AC0(0);
        if (q == 0) {
            goto zero;
        }
        o = q->o;
        func_800324F0_h1AC0(o, n, &c, m);
        ROT(&r, m, 0, o->hA6, 0)
        ret = o;
        break;
    case 2:
    case 0xD:
        q = func_800309D0_h1AC0(0);
        if (q == 0) {
            goto zero;
        }
        o = q->o;
        func_800324F0_h1AC0(o, n, &c, m);
        ROT(&r, m, 0, o->hA6, 0)
        ret = o;
        break;
    case 8:
        q = func_8003099C_h1AC0(-1);
    target:
        if (q == 0) {
            goto zero;
        }
        if (!(q->b14 >> 7)) {
            o = q->o;
            if (o != 0) {
                func_800324F0_h1AC0(o, n, &c, m);
                ROT(&r, m, 0, o->hA6, 0)
                ret = o;
            }
        } else {
            Ev_h1AC0 *e = (Ev_h1AC0 *)q->o;

            if ((e->w1C->w8 & 0x3F) == 0x14) {
                func_800324F0_h1AC0(func_80041F6C_h1AC0(e->w1C), n, &c, m);
                ROT(&r, m, 0, o->hA6, 0)
                ret = o;
            } else {
                ROT(&r, m, 0, -func_80027684_h1AC0(e->w18 >> 4, e->w10 >> 4), 0)
                m->t[0] = e->h2;
                m->t[1] = e->h6;
                m->t[2] = e->hA;
            }
        }
        break;
    case 0xC:
        q = func_800309D0_h1AC0(-1);
        goto target;
    case 5: {
        Sv_h1AC0 mx, mn;

        i = 0;
        while ((q = func_80030934_h1AC0(i)) != 0) {
            func_800324F0_h1AC0(q->o, n, &D_8007EC28_h1AC0[i], &D_8007ED28_h1AC0);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        func_8002B070_h1AC0(D_8007EC28_h1AC0, i, &c, &mx, &mn);
        v.x = c.x;
        v.y = c.y;
        v.z = c.z;
        func_80026404_h1AC0(m, &v);
        ROT(D_8007EC28_h1AC0, m, 0, 0, 0)
        break;
    }
    case 3: {
        Sv_h1AC0 mx, mn;

        sum = 0;
        i = 0;
        while ((q = func_8003099C_h1AC0(i)) != 0) {
            o = q->o;
            sum += o->hA6 & 0xFFF;
            func_800324F0_h1AC0(o, n, &D_8007EC28_h1AC0[i], &D_8007ED28_h1AC0);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        func_8002B070_h1AC0(D_8007EC28_h1AC0, i, &c, &mx, &mn);
        v.x = c.x;
        v.y = c.y;
        v.z = c.z;
        func_80026404_h1AC0(m, &v);
        ROT(D_8007EC28_h1AC0, m, 0, sum, 0)
        break;
    }
    case 4: {
        Sv_h1AC0 mx, mn;

        sum = 0;
        i = 0;
        while ((q = func_800309D0_h1AC0(i)) != 0) {
            o = q->o;
            sum += o->hA6 & 0xFFF;
            func_800324F0_h1AC0(o, n, &D_8007EC28_h1AC0[i], &D_8007ED28_h1AC0);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        func_8002B070_h1AC0(D_8007EC28_h1AC0, i, &c, &mx, &mn);
        v.x = c.x;
        v.y = c.y;
        v.z = c.z;
        func_80026404_h1AC0(m, &v);
        ROT(D_8007EC28_h1AC0, m, 0, sum, 0)
        break;
    }
    case 0x16: {
        Sv_h1AC0 mx, mn;

        sum = 0;
        i = 0;
        while ((q = func_800309D0_h1AC0(i)) != 0) {
            o = q->o;
            sum += o->hA6 & 0xFFF;
            func_800324F0_h1AC0(o, n, &D_8007EC28_h1AC0[i], &D_8007ED28_h1AC0);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        func_8002B070_h1AC0(D_8007EC28_h1AC0, i, &c, &mx, &mn);
        c.y = 0;
        v.x = c.x;
        v.y = c.y;
        v.z = c.z;
        func_80026404_h1AC0(m, &v);
        ROT(D_8007EC28_h1AC0, m, 0, sum, 0)
        break;
    }
    case 0x17: {
        Sv_h1AC0 mx, mn;

        sum = 0;
        i = 0;
        while ((q = func_800309D0_h1AC0(i)) != 0) {
            o = q->o;
            sum += o->hA6 & 0xFFF;
            D_8007EC28_h1AC0[i].x = q->h4;
            D_8007EC28_h1AC0[i].y = q->h6;
            D_8007EC28_h1AC0[i].z = q->h8;
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        func_8002B070_h1AC0(D_8007EC28_h1AC0, i, &c, &mx, &mn);
        c.y = 0;
        v.x = c.x;
        v.y = c.y;
        v.z = c.z;
        func_80026404_h1AC0(m, &v);
        ROT(D_8007EC28_h1AC0, m, 0, sum, 0)
        break;
    }
    }
    return ret;
}

typedef struct { s16 vx, vy, vz, pad; } SV800321B8;
typedef struct { s32 vx, vy, vz, pad; } V800321B8;
typedef struct { s16 m[3][3]; s32 t[3]; } M800321B8;
extern M800321B8 *D_8007ED48;
extern s8 D_8007ED4C;
extern s8 D_8007ED4D;
extern s8 D_8007ED4E;
extern s8 D_8007ED4F;
extern s8 D_8007ED50;
extern s32 D_8007ED54;
extern s16 D_8006B476;
extern M800321B8 D_8006B3C0_m asm("D_8006B3C0");
int func_80031AC0();
int func_80027684();
int func_80025114();
int RotMatrix();
int ScaleMatrix();
extern u8 D_80043A20[];
s32 func_800321B8(M800321B8 *m, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    register u32 sp asm("$29");
    SV800321B8 a;
    SV800321B8 b;
    SV800321B8 rot;
    M800321B8 tmp;
    V800321B8 d;
    V800321B8 sq;
    V800321B8 sc;
    s32 len;
    s32 s;
    if (sp <= 0x1F80017F) {
        D_8007ED48 = m;
        D_8007ED4C = a1;
        D_8007ED4D = a2;
        D_8007ED4E = a3;
        D_8007ED4F = a4;
        D_8007ED50 = a5;
        if (D_8006B476 == 0) {
            __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(D_80043A20) : "$8", "memory");
        }
        D_8006B476++;
        D_8007ED54 = func_800321B8(D_8007ED48, D_8007ED4C, D_8007ED4D, D_8007ED4E, D_8007ED4F, D_8007ED50);
        D_8006B476--;
        if (D_8006B476 == 0) {
            __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory");
        }
        if (D_8006B476 < 0) {
            D_8006B476 = 0;
        }
        return D_8007ED54;
    }
    if (a1 == 0) {
        *m = D_8006B3C0_m;
        m->t[2] = 0;
        m->t[1] = 0;
        m->t[0] = 0;
        return;
    }
    func_80031AC0(m, a1, a2);
    if (a3 == 0) {
        return;
    }
    func_80031AC0(&tmp, a3, a4);
    a.vx = m->t[0];
    a.vy = m->t[1];
    a.vz = m->t[2];
    b.vx = tmp.t[0];
    b.vy = tmp.t[1];
    b.vz = tmp.t[2];
    d.vy = b.vy - a.vy;
    d.vx = b.vx - a.vx;
    d.vz = b.vz - a.vz;
    Square0(&d, &sq);
    len = SquareRoot0(sq.vx + sq.vz);
    rot.vx = 0;
    rot.vy = -func_80027684(d.vz, d.vx);
    rot.vz = func_80027684(d.vy, (len << 1) >> 1);
    RotMatrix(&rot, m);
    if (rot.vz & 0x3FF) {
        rot.vz++;
    }
    s = (len << 13) / func_80025114(rot.vz);
    sc.vy = 0x1000;
    a.vx += b.vx;
    a.vy += b.vy;
    a.vz += b.vz;
    a.vx /= 2;
    a.vy /= 2;
    a.vz /= 2;
    sc.vx = s;
    sc.vz = s;
    m->t[0] = a.vx;
    m->t[1] = a.vy;
    m->t[2] = a.vz;
    return ScaleMatrix(m, &sc);
}

typedef struct { s16 x, y, z, w; } Sv_h24F0;
typedef struct { s32 x, y, z, w; } Vc_h24F0;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mx_h24F0;
typedef struct Ob_h24F0 { u8 p[0x84]; s32 w84, w88, w8C; u8 p1[0x16]; u16 hA6; u8 p2[0x11A]; s16 h1C2; u8 p3[0x38]; struct Ob_h24F0 *w1FC; } Ob_h24F0;
extern void ApplyMatrixSV_h24F0(Mx_h24F0 *, s32, Sv_h24F0 *) asm("ApplyMatrixSV");
extern void func_80026404_h24F0(Mx_h24F0 *, Vc_h24F0 *) asm("func_80026404");
extern void func_80097854_h24F0(Ob_h24F0 *, s32, s32 *, Mx_h24F0 **) asm("func_80097854");
extern void memset_h24F0(void *, s32, s32) asm("memset");
extern void RotMatrix_h24F0(Sv_h24F0 *, Mx_h24F0 *) asm("RotMatrix");
void func_800324F0(Ob_h24F0 *p0, s32 n, Sv_h24F0 *o, Mx_h24F0 *m) {
    Ob_h24F0 *p = p0;
    Vc_h24F0 v;
    Sv_h24F0 r;
    s32 unused[2];
    s32 a;
    Mx_h24F0 *q;

    memset_h24F0(&r, 0, 8);
    if (p->w1FC != 0) {
        p = p->w1FC;
    }
    switch (n) {
    case 0:
        o->x = p->w84 >> 12;
        o->y = p->w88 >> 12;
        o->z = p->w8C >> 12;
        r.y = p->hA6;
        RotMatrix_h24F0(&r, m);
        break;
    case 1:
        o->x = p->w84 >> 12;
        o->y = (p->w88 >> 12) + p->h1C2;
        o->z = p->w8C >> 12;
        r.y = p->hA6;
        RotMatrix_h24F0(&r, m);
        break;
    case 0x22:
        o->x = p->w84 >> 12;
        o->y = 0;
        o->z = p->w8C >> 12;
        r.y = p->hA6;
        RotMatrix_h24F0(&r, m);
        break;
    case 0x23:
        o->x = p->w84 >> 12;
        o->y = (p->w88 >> 12) + p->h1C2 / 2;
        o->z = p->w8C >> 12;
        r.y = p->hA6;
        RotMatrix_h24F0(&r, m);
        break;
    default:
        func_80097854_h24F0(p, n - 2, &a, &q);
        ApplyMatrixSV_h24F0(q, a, o);
        o->x += q->t[0];
        o->y += q->t[1];
        o->z += q->t[2];
        *m = *q;
        break;
    }
    v.x = o->x;
    v.y = o->y;
    v.z = o->z;
    func_80026404_h24F0(m, &v);
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h276C;
typedef struct { s16 x, y, z, w; } Sv_h276C;
typedef struct { s32 x, y, z, w; } V4_h276C;
extern void VectorNormal_h276C(V4_h276C *, V4_h276C *) asm("VectorNormal");
extern void OuterProduct12_h276C(V4_h276C *, V4_h276C *, V4_h276C *) asm("OuterProduct12");
extern void ApplyMatrix_h276C(Mt_h276C *, Sv_h276C *, V4_h276C *) asm("ApplyMatrix");
/* Build a look-at matrix from eye, target and up vectors. */
void func_8003276C(Mt_h276C *m, Sv_h276C *eye, Sv_h276C *at, Sv_h276C *up) {
    V4_h276C d, z, x, y;

    d.x = at->x - eye->x;
    d.y = at->y - eye->y;
    d.z = at->z - eye->z;
    y.x = up->x;
    y.y = up->y;
    y.z = up->z;
    VectorNormal_h276C(&d, &z);
    OuterProduct12_h276C(&y, &z, &d);
    VectorNormal_h276C(&d, &x);
    OuterProduct12_h276C(&z, &x, &d);
    VectorNormal_h276C(&d, &y);
    m->m[0][0] = x.x;
    m->m[0][1] = x.y;
    m->m[0][2] = x.z;
    m->m[1][0] = y.x;
    m->m[1][1] = y.y;
    m->m[1][2] = y.z;
    m->m[2][0] = z.x;
    m->m[2][1] = z.y;
    m->m[2][2] = z.z;
    ApplyMatrix_h276C(m, eye, &d);
    m->t[0] = -d.x;
    m->t[1] = -d.y;
    m->t[2] = -d.z;
}

typedef struct {
    u8 pad0[8];
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Unk800328F0;
extern Unk800328F0 *D_8006B210;
extern s32 D_8006B23C;
extern u8 D_8006B22E;
extern s32 D_8007ED68;
extern u8 D_8006B238;

void func_800328F0(void) {
    Unk800328F0 *p;
    while ((p = D_8006B210) != NULL) {
        if (p->unk8 != 0) {
            func_8003D504(p->unk8);
            p->unk8 = 0;
        }
        if (p->unkC != 0) {
            func_8003D504(p->unkC);
            p->unkC = 0;
        }
        if (p->unk10 != 0) {
            func_8003D504(p->unk10);
            p->unk10 = 0;
        }
        func_80032B54(p);
        func_80033F20(p);
    }
    D_8006B23C = 0;
    D_8006B22E = 0;
    D_8007ED68 = 0;
    D_8006B238 = 0;
}

s32 func_80041F0C(s32, s32);
void *func_80041F6C(void *);
void func_80031074(void *, s32);
extern s32 D_8006B23C;
void func_800329B8(s32 arg0) {
    s32 v = func_80041F0C(0xC, arg0);
    if (v != 0) {
        func_80031074(func_80041F6C((void *)v), arg0);
        D_8006B23C = 0;
    }
}

typedef struct N32A08 { struct N32A08 *next; u8 pad[0x14]; s32 unk18; } N32A08;
extern N32A08 *D_8006B210_n asm("D_8006B210");
s32 func_80032A08(s32 arg0) {
    N32A08 *n = D_8006B210_n; if (n == NULL) return 0; do { if (arg0 == 0 || n->unk18 == arg0) return 1; n = n->next; } while (n != NULL); return 0;
}

typedef struct { s32 w[8]; } S32A54;
extern S32A54 D_8007ED70_s asm("D_8007ED70");
extern u8 D_8006B22E_b asm("D_8006B22E");
void func_80032A54(S32A54 *arg0) {
    D_8007ED70_s = *arg0;
    D_8006B22E_b = 1;
}

typedef struct N32AAC { struct N32AAC *next; s32 unk4; void *a; void *b; void *c; } N32AAC;
extern N32AAC *D_8006B210_z9 asm("D_8006B210");
void f_3D504_z9(void *) asm("func_8003D504");
void func_80032AAC(N32AAC *arg0) {
    N32AAC *n;
    for (n = arg0->next = D_8006B210_z9; n != NULL; n = n->next) {
        if (n->a != NULL) {
            f_3D504_z9(n->a);
            n->a = NULL;
        }
        if (n->b != NULL) {
            f_3D504_z9(n->b);
            n->b = NULL;
        }
        if (n->c != NULL) {
            f_3D504_z9(n->c);
            n->c = NULL;
        }
    }
    D_8006B210_z9 = arg0;
}

typedef struct Node80032B54 {
    struct Node80032B54 *next;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Node80032B54;
extern u8 D_800632FC[];

void func_80032B54(Node80032B54 *n) {
    Node80032B54 *p = (Node80032B54 *)D_8006B210;
    Node80032B54 *prev = NULL;
    Node80032B54 *next;
    Node80032B54 *q;
    while (p != NULL) {
        if (p == n) {
            if (prev != NULL) {
                prev->next = p->next;
            } else {
                next = p->next;
                for (q = (Node80032B54 *)D_8006B210; q != NULL; q = q->next) {
                    if (q->unk8 != 0) {
                        func_8003D504(q->unk8);
                        q->unk8 = 0;
                    }
                    if (q->unkC != 0) {
                        func_8003D504(q->unkC);
                        q->unkC = 0;
                    }
                    if (q->unk10 != 0) {
                        func_8003D504(q->unk10);
                        q->unk10 = 0;
                    }
                }
                D_8006B210 = (void *)next;
            }
            break;
        }
        prev = p;
        p = p->next;
    }
    if (p == NULL) {
        func_80029DD8(D_800632FC);
    }
}

typedef struct Unk80032C5C {
    struct Unk80032C5C *next;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Unk80032C5C;
typedef struct {
    s32 unk0;
    s32 unk4;
} Arg80032C5C;

void func_80032C5C(void *arg) {
    Arg80032C5C *arg0 = arg;
    Unk80032C5C *p;
restart:
    p = (Unk80032C5C *)D_8006B210;
    while (p != NULL) {
        if (p->unk18 == arg0->unk4 || p->unk4 == (s32)func_80041F6C(arg0)) {
            if (p->unk8 != 0) {
                func_8003D504(p->unk8);
                p->unk8 = 0;
            }
            if (p->unkC != 0) {
                func_8003D504(p->unkC);
                p->unkC = 0;
            }
            if (p->unk10 != 0) {
                func_8003D504(p->unk10);
                p->unk10 = 0;
            }
            func_80032B54(p);
            func_80033F20(p);
            goto restart;
        }
        p = p->next;
    }
}

void f_31074_a(void *, s32) asm("func_80031074");
extern s32 D_8006B23C_w asm("D_8006B23C");
void func_80032D40(s32 *arg0) {
    f_31074_a(func_80041F6C(arg0), arg0[1]);
    D_8006B23C_w = 0;
}

s32 func_8004208C(s32, s32, s32);
void func_80032C5C(void *);
void func_80032D78(s32 arg0) {
    s32 p = 0;
    while ((p = func_8004208C(p, 0xC, arg0)) != 0) {
        func_80032C5C(p);
    }
}

typedef struct N32DD0 { struct N32DD0 *next; s32 unk4; void *a; void *b; void *c; } N32DD0;
extern N32DD0 *D_8006B210_m asm("D_8006B210");
void f_3D504_g(void *) asm("func_8003D504");
void func_80032DD0(void) {
    N32DD0 *n;
    for (n = D_8006B210_m; n != NULL; n = n->next) {
        if (n->a != NULL) {
            f_3D504_g(n->a);
            n->a = NULL;
        }
        if (n->b != NULL) {
            f_3D504_g(n->b);
            n->b = NULL;
        }
        if (n->c != NULL) {
            f_3D504_g(n->c);
            n->c = NULL;
        }
    }
}

extern u16 D_8007ED58_h[] asm("D_8007ED58");
extern u16 D_8007ED98_h[] asm("D_8007ED98");
extern s32 D_8007ED90_w asm("D_8007ED90");
extern s32 D_8006B23C_x asm("D_8006B23C");
void func_80032E60(u16 *arg0, u16 *arg1, s32 arg2, s32 arg3) {
    D_8007ED58_h[0] = arg0[0];
    D_8007ED58_h[1] = arg0[1];
    D_8007ED58_h[2] = arg0[2];
    D_8007ED90_w = arg2;
    D_8007ED98_h[0] = arg1[0];
    D_8007ED98_h[1] = arg1[1];
    D_8007ED98_h[2] = arg1[2];
    D_8006B23C_x = arg3;
}

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_80032EB4;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR_80032EB4;

s32 func_80032EB4(SVECTOR_80032EB4 *a, SVECTOR_80032EB4 *b, s32 t) {
    VECTOR_80032EB4 d;
    VECTOR_80032EB4 sq;
    d.vx = (b->vx - a->vx) * t / 256;
    d.vy = (b->vy - a->vy) * t / 256;
    d.vz = (b->vz - a->vz) * t / 256;
    a->vx += d.vx;
    a->vy += d.vy;
    a->vz += d.vz;
    Square0(&d, &sq);
    return SquareRoot0(sq.vx + sq.vy + sq.vz);
}

typedef struct {
    s32 v[8];
} Unk80032FAC;
extern Unk80032FAC D_8007ED70;
extern Unk80032FAC *D_8007ED6C;
extern s32 D_8006B234;
extern s16 D_8006B230;
extern s16 D_8007EDE8;
extern s16 D_8007EDE2;

void func_80032FAC(Unk80032FAC *arg0) {
    u8 unused[0x60];
    if (D_8006B22E != 0) {
        *arg0 = D_8007ED70;
    }
    D_8006B22E = 0;
    D_8007ED6C = arg0;
    if (D_8006B234 != 0) {
        D_8006B230 = D_8006B234;
        func_8003C988(D_8007EDE8, D_8007EDE2, D_8006B230);
        func_800267A4(D_8006B230);
        D_8006B234 = 0;
    }
}

extern s32 D_8006B234;
void func_80033074(s32 arg0) {
    D_8006B234 = arg0;
}

typedef struct {
    u8 pad0[4];
    s16 unk4;
} Unk80033080_4;
typedef struct {
    u8 pad0[4];
    Unk80033080_4 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
} Unk80033080;
extern s16 D_1F800010;

void func_80033080(Unk80033080 *o) {
    s32 spd;
    s32 pad[2];
    s16 d = o->unk4->unk4;
    if (d != 0) {
        spd = 0x40000 / d;
        spd >>= 6;
    } else {
        spd = 0;
    }
    o->unk14 += spd * D_1F800010;
    if (o->unk14 >= 0x1000) {
        if ((Unk80033080 *)D_8006B210 == o) {
            o->unk14 = 0xFFF;
            func_80030B98(o);
        }
        if (o->unk8 != 0) {
            func_8003D504(o->unk8);
            o->unk8 = 0;
        }
        if (o->unkC != 0) {
            func_8003D504(o->unkC);
            o->unkC = 0;
        }
        if (o->unk10 != 0) {
            func_8003D504(o->unk10);
            o->unk10 = 0;
        }
        func_80032B54(o);
        func_80033F20(o);
    }
    if ((Unk80033080 *)D_8006B210 == o && D_1F800010 != 0) {
        func_80030B98(o);
    }
}

void func_800331AC(N32DD0 *arg0) {
    N32DD0 *n;
    for (n = D_8006B210_m; n != NULL; n = n->next) {
        if (n->a != NULL) {
            f_3D504_g(n->a);
            n->a = NULL;
        }
        if (n->b != NULL) {
            f_3D504_g(n->b);
            n->b = NULL;
        }
        if (n->c != NULL) {
            f_3D504_g(n->c);
            n->c = NULL;
        }
    }
    D_8006B210_m = arg0;
}

void func_8003324C(N32DD0 *arg0) {
    N32DD0 *n;
    N32DD0 *last = NULL;
    N32DD0 *m = D_8006B210_m;
    while (m != NULL) {
        last = m;
        m = last->next;
    }
    if (last != NULL) {
        last->next = arg0;
    } else {
        for (n = D_8006B210_m; n != NULL; n = n->next) {
            if (n->a != NULL) {
                f_3D504_g(n->a);
                n->a = NULL;
            }
            if (n->b != NULL) {
                f_3D504_g(n->b);
                n->b = NULL;
            }
            if (n->c != NULL) {
                f_3D504_g(n->c);
                n->c = NULL;
            }
        }
        D_8006B210_m = arg0;
    }
    arg0->next = NULL;
}

void func_80033324(void) {
}

typedef struct { s16 x, y, w, h; } Rc_h332C;
extern void LoadImage_h332C(Rc_h332C *, u16 *) asm("LoadImage");
s32 func_8003332C(s32 *a, s16 b, s16 c, s16 d, s16 e, s16 f, s16 g) {
    Rc_h332C r;
    s32 i, n, t;
    u16 *p;

    if (a == 0) {
        return 1;
    }
    n = *a;
    p = (u16 *)((u8 *)a + (n * 4 + 4));
    for (i = 0; i < n; i++) {
        t = *(s32 *)p;
        p += 2;
        if (t == 0x1100) {
            switch (b) {
            case 1:
                r.x = c + p[2];
                r.y = d + p[3];
                break;
            case 2:
                r.x = c + p[0] + p[2];
                r.y = d + p[1] + p[3];
                break;
            default:
                r.x = p[0] + p[2];
                r.y = p[1] + p[3];
                break;
            }
        p += 4;
        r.w = *p++;
        r.h = *p++;
        LoadImage_h332C(&r, p);
        p += r.w * r.h;
        } else if (t == 0x1101) {
            switch ((s16)e) {
            case 1:
                r.x = f + p[2];
                r.y = g + p[3];
                break;
            case 2:
                r.x = f + p[0] + p[2];
                r.y = g + p[1] + p[3];
                break;
            default:
                r.x = p[0] + p[2];
                r.y = p[1] + p[3];
                break;
            }
        p += 4;
        r.w = *p++;
        r.h = *p++;
        LoadImage_h332C(&r, p);
        p += r.w * r.h;
        } else {
            return 1;
        }
    }
    return 0;
}

typedef struct {
    s16 x, y, w, h;
} RECT_8003;
void LoadImage(void *, void *);
void func_80033530(s32 *tim) {
    RECT_8003 unused;
    s32 *p = tim + 2;
    if (tim[1] & 8) {
        p = (s32 *)((u8 *)p + tim[2]);
        LoadImage(tim + 3, tim + 5);
    }
    tim = p;
    LoadImage(tim + 1, tim + 3);
}

void func_80033588(s32 *tim, s32 cx, s32 cy, s32 px, s32 py) {
    RECT_8003 r;
    s32 *p = tim + 2;
    if (tim[1] & 8) {
        p = (s32 *)((u8 *)p + tim[2]);
        r = *(RECT_8003 *)(tim + 3);
        if (cx | cy) {
            r.x = cx;
            r.y = cy;
        }
        LoadImage(&r, tim + 5);
    }
    cx = (s32)p;
    r = *(RECT_8003 *)((s32 *)cx + 1);
    if (px | py) {
        r.x = px;
        r.y = py;
    }
    LoadImage(&r, (s32 *)cx + 3);
}

typedef struct { u8 *w0; u8 b4; u8 p[3]; s32 w8; s32 wC; } Bs_h3654;
extern void func_80033654_h3654(Bs_h3654 *, u8 *) asm("func_80033654");
extern u8 func_80042B20_h3654[] asm("func_80042B20");
extern u8 D_80063428_h3654[] asm("D_80063428");
extern void func_80029DD8_h3654(void *) asm("func_80029DD8");
static __inline__ void rd_h3654(Bs_h3654 *s) {
    if (s->b4 == 0x80) {
        s->w8 = *s->w0++;
        if (s->w8 == -1) {
            func_80029DD8_h3654(D_80063428_h3654);
        }
        s->wC++;
    }
}
static __inline__ s32 bit1_h3654(Bs_h3654 *s) {
    s32 r;
    rd_h3654(s);
    r = s->w8 & s->b4;
    s->b4 >>= 1;
    if (s->b4 == 0) {
        s->b4 = 0x80;
    }
    return r;
}
static __inline__ u32 bits_h3654(Bs_h3654 *s, s32 n) {
    u32 m = 1 << (n - 1);
    u32 r = 0;
    while (m != 0) {
        rd_h3654(s);
        if (s->w8 & s->b4) {
            r |= m;
        }
        m >>= 1;
        s->b4 >>= 1;
        if (s->b4 == 0) {
            s->b4 = 0x80;
        }
    }
    return r;
}
void func_80033654_h3654(Bs_h3654 *s, u8 *dst) {
    u8 *o = dst;
    s32 r;
    u8 *buf = func_80042B20_h3654;
    s32 c, p, n, i;

    s->w0 += 0xC;
    r = 1;
    while (1) {
        if (bit1_h3654(s) != 0) {
            c = bits_h3654(s, 8);
            *o++ = c;
            buf[r] = c;
            r = (r + 1) & 0xFFF;
        } else {
            p = bits_h3654(s, 12);
            if (p == 0) {
                break;
            }
            n = bits_h3654(s, 4) + 1;
            for (i = 0; i <= n; i++) {
                c = buf[(p + i) & 0xFFF];
                *o++ = c;
                buf[r] = c;
                r = (r + 1) & 0xFFF;
            }
        }
    }
}

typedef struct { s32 a; u8 b; u8 pad[3]; s32 c; s32 d; } S80033940;
void f_33654_t(S80033940 *) asm("func_80033654");
void func_80033940(s32 arg0) {
    S80033940 s;
    S80033940 *p = &s;
    p->a = arg0;
    p->c = 0;
    p->b = 0x80;
    p->d = 0;
    f_33654_t(p);
}

typedef struct {
    s32 *unk0;
    u8 unk4;
    s32 unk8;
    s32 unkC;
} Unk80033974;
s32 func_800339DC(s32 *);
s32 func_8003D8F4(s32, s32, s32);
void func_80033654(Unk80033974 *, s32);
s32 func_80033974(s32 *arg0, s32 arg1) {
    Unk80033974 s;
    Unk80033974 *p;
    s32 ret;
    ret = func_8003D8F4(func_800339DC(arg0), arg1, 1);
    p = &s;
    s.unk0 = arg0;
    p->unk8 = 0;
    p->unk4 = 0x80;
    p->unkC = 0;
    func_80033654(p, ret);
    return ret;
}

s32 func_800339DC(s32 *arg0) {
    return arg0[1];
}

s32 func_800339E8(void) {
    return 0;
}

typedef struct { u8 *p; u8 mask; u8 pad[3]; s32 cur; s32 count; } Bits339F0;
extern char D_80063428_s[] asm("D_80063428");
void f_29DD8_b(char *) asm("func_80029DD8");
s32 func_800339F0(Bits339F0 *arg0) {
    s32 r;
    if (arg0->mask == 0x80) {
        if ((arg0->cur = *arg0->p++) == -1) {
            f_29DD8_b(D_80063428_s);
        }
        arg0->count++;
    }
    r = arg0->cur & arg0->mask;
    arg0->mask >>= 1;
    if (arg0->mask == 0) {
        arg0->mask = 0x80;
    }
    return r != 0;
}

u32 func_80033A80(Bits339F0 *arg0, s32 arg1) {
    u32 bit = 1 << (arg1 - 1);
    u32 r = 0;
    while (bit != 0) {
        if (arg0->mask == 0x80) {
            if ((arg0->cur = *arg0->p++) == -1) {
                f_29DD8_b(D_80063428_s);
            }
            arg0->count++;
        }
        if (arg0->cur & arg0->mask) {
            r |= bit;
        }
        bit >>= 1;
        arg0->mask >>= 1;
        if (arg0->mask == 0) {
            arg0->mask = 0x80;
        }
    }
    return r;
}

void func_80033B58(s32 arg0, s32 *arg1) {
    arg1[0] = arg0;
    arg1[2] = 0;
    ((u8 *)arg1)[4] = 0x80;
    arg1[3] = 0;
}

typedef struct { s16 vx, vy, vz, pad; } Sv_h3B70;
typedef struct { s32 x, y, z, w; } V4_h3B70;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h3B70;
typedef struct { s32 x, y, z; u8 p3[0x7C]; u32 w88; } Ob_h3B70;
extern Mt_h3B70 *D_8007ED6C_h3B70 asm("D_8007ED6C");
extern void ApplyMatrix_h3B70(Mt_h3B70 *, Sv_h3B70 *, V4_h3B70 *) asm("ApplyMatrix");
extern void Square0_h3B70(V4_h3B70 *, V4_h3B70 *) asm("Square0");
extern s32 SquareRoot0_h3B70(s32) asm("SquareRoot0");
extern s16 D_8006B230_h3B70 asm("D_8006B230");
void func_80033B70(Ob_h3B70 *a, s32 *b, s32 *c) {
    Sv_h3B70 v;
    V4_h3B70 q, t;
    s32 l, k, m, r;

    v.vx = a->x >> 16;
    v.vy = a->y >> 16;
    v.vz = a->z >> 16;
    ApplyMatrix_h3B70(D_8007ED6C_h3B70, &v, &t);
    t.x += D_8007ED6C_h3B70->t[0];
    t.y += D_8007ED6C_h3B70->t[1];
    t.z += D_8007ED6C_h3B70->t[2];
    Square0_h3B70(&t, &q);
    l = SquareRoot0_h3B70(q.x + q.y + q.z);
    if (l > 0x4000) {
        m = 0;
    } else {
        m = (0x4000 - l) * 127 / 0x4000;
    }
    if (__builtin_abs(t.z) < (k = D_8006B230_h3B70) >> 2) {
        t.z = k >> 2;
    }
    r = t.x * k / __builtin_abs(t.z);
    if (r < 0) {
        if (r < -0x140) {
            r = 0x40;
        } else {
            r += 0x140;
            r = r * 127 / 320;
            r >>= 1;
            r += 0x40;
        }
    } else if (r > 0x140) {
        r = 0xC0;
    } else {
        r = r * 127 / 320;
        r >>= 1;
        r += 0x80;
    }
    *b = r;
    if ((a->w88 >> 12) & 1) {
        m = 0x7F;
    }
    *c = m;
}

typedef struct { u32 next : 16, prev : 15, used : 1; s32 w4; void *w8; } Bk_h3D80;
extern Bk_h3D80 *D_8006B240_h3D80 asm("D_8006B240");
extern Bk_h3D80 *D_8006B244_h3D80 asm("D_8006B244");
extern s32 D_8006B24C_h3D80 asm("D_8006B24C");
extern Bk_h3D80 *const D_1F800008_h3D80 asm("D_1F800008");
extern void func_8003BD2C_h3D80() asm("func_8003BD2C");
static __inline__ s32 sz(u32 a, u32 b) { return b - a; }
void *func_80033D80(s32 n, s32 a) {
    Bk_h3D80 *p, *q, *r;
    u32 b;
    s32 i;

    if (n & 3) {
        n &= ~3;
        n += 4;
    }
    if (D_8006B240_h3D80 != 0) {
        p = (Bk_h3D80 *)(D_8006B240_h3D80->next * 4 + (u32)D_1F800008_h3D80);
    } else {
        D_8006B240_h3D80 = (Bk_h3D80 *)((s32 *)D_1F800008_h3D80 + 1);
        p = (Bk_h3D80 *)(D_8006B240_h3D80->next * 4 + (u32)D_1F800008_h3D80);
    }
again:
    for (;;) {
        i = p->prev;
        if (i == 0) {
            if (D_8006B240_h3D80 != 0) {
                p = D_8006B244_h3D80;
                D_8006B240_h3D80 = 0;
                goto again;
            }
            return 0;
        }
        p = (Bk_h3D80 *)(i * 4 + (u32)D_1F800008_h3D80);
        if (p->used) {
            continue;
        }
        q = (Bk_h3D80 *)(p->next * 4 + (u32)D_1F800008_h3D80);
        if (sz((u32)(p + 1), (u32)q) < n) {
            continue;
        }
        D_8006B24C_h3D80++;
        r = (Bk_h3D80 *)((u8 *)(p->next * 4 + (u32)D_1F800008_h3D80) - (n + 0xC));
        if (r != p) {
        if ((u32)r - (u32)p >= 0xC) {
            r->next = ((u32)q - (u32)D_1F800008_h3D80) >> 2;
            D_8006B240_h3D80 = p;
            r->prev = ((u32)p - (u32)D_1F800008_h3D80) >> 2;
            q->prev = ((u32)r - (u32)D_1F800008_h3D80) >> 2;
            p->next = ((u32)r - (u32)D_1F800008_h3D80) >> 2;
            p = r;
        } else {
            D_8006B240_h3D80 = 0;
        }
        } else {
            D_8006B240_h3D80 = 0;
        }
        p->w4 = a;
        p->w8 = func_8003BD2C_h3D80;
        p->used = 1;
        return p + 1;
    }
}

typedef struct Blk80033F20 {
    u32 next : 16;
    u32 prev : 15;
    u32 used : 1;
} Blk80033F20;
extern Blk80033F20 *D_8006B240_b asm("D_8006B240");
extern s32 D_8006B24C;
extern Blk80033F20 *D_1F800008_b asm("D_1F800008");
void func_80033F20(Blk80033F20 *q) {
    Blk80033F20 *b = q - 3;
    Blk80033F20 *p;
    D_8006B240_b = b;
    b->used = 0;
    D_8006B24C--;
    if (b->prev != 0) {
        u32 base = (u32)D_1F800008_b;
        p = (Blk80033F20 *)(b->prev * 4 + base);
        if (!p->used) {
            p->next = b->next;
            q = (Blk80033F20 *)(b->next * 4 + base);
            q->prev = ((u32)p - base) >> 2;
            b = p;
        }
    }
    {
        u32 base = (u32)D_1F800008_b;
        q = (Blk80033F20 *)(b->next * 4 + base);
        if (!q->used) {
            b->next = q->next;
            q = (Blk80033F20 *)(q->next * 4 + base);
            q->prev = ((u32)b - base) >> 2;
        }
    }
}

typedef struct { s16 x, y, z, w; } S4_h4024;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h4024;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE; s32 w10, w14, w18; u8 p[0x34]; s16 h50, h52, h54, h56, h58, h5A, h5C, h5E, h60, h62, h64, h66, h68, h6A, h6C; u8 p1[0xE]; s16 h7C; u8 p2[0xA]; u32 w88; } Nd_h4024;
typedef struct { u8 b0, b1, b2, b3, b4, b5; } Ky_h4024;
extern s32 D_8007EDB4_h4024 asm("D_8007EDB4");
extern Nd_h4024 *func_800342B0_h4024(void *) asm("func_800342B0");
extern Ky_h4024 *func_80030814_h4024(s32, s32) asm("func_80030814");
extern Mt_h4024 D_8007EDC0_h4024 asm("D_8007EDC0");
extern void func_800321B8_h4024(Mt_h4024 *, s32, s32, s32, s32, s32) asm("func_800321B8");
extern s32 func_80027684_h4024(s32, s32) asm("func_80027684");
extern void RotMatrix_h4024(S4_h4024 *, Mt_h4024 *) asm("RotMatrix");
extern Mt_h4024 *D_8006B254_h4024 asm("D_8006B254");
extern Nd_h4024 *func_80041F6C_h4024(s32) asm("func_80041F6C");
extern void func_8003C7D0_h4024(void) asm("func_8003C7D0");
extern void func_8003B134_h4024(Nd_h4024 *, void *) asm("func_8003B134");
extern void func_8003C22C_h4024(Nd_h4024 *) asm("func_8003C22C");
extern void func_80043B30_h4024(Nd_h4024 *) asm("func_80043B30");
Nd_h4024 *func_80034024(Nd_h4024 *a) {
    S4_h4024 r;
    Nd_h4024 *q;
    Ky_h4024 *k;

    D_8007EDB4_h4024 = 0;
    q = func_800342B0_h4024(a);
    if (D_8007EDB4_h4024 != 0) {
        k = func_80030814_h4024(a->w14, 0x39);
        if (k != 0) {
            func_800321B8_h4024(&D_8007EDC0_h4024, k->b2, k->b3, k->b4, k->b5, 0);
        } else {
            r.x = 0;
            r.y = -func_80027684_h4024(q->w18 >> 4, q->w10 >> 4);
            r.z = 0;
            RotMatrix_h4024(&r, &D_8007EDC0_h4024);
        }
        D_8007EDC0_h4024.t[0] = q->h2;
        D_8007EDC0_h4024.t[1] = q->h6;
        D_8007EDC0_h4024.t[2] = q->hA;
        D_8006B254_h4024 = &D_8007EDC0_h4024;
        while (D_8007EDB4_h4024 != 0) {
            s32 i = 0;
            a = func_80041F6C_h4024(D_8007EDB4_h4024);
            D_8007EDB4_h4024 = 0;
            for (; i <= a->hE; i++) {
                Nd_h4024 *n = func_800342B0_h4024(a);
                if (n == 0) {
                    break;
                }
                func_8003B134_h4024(n, func_8003C7D0_h4024);
                if (n->h7C == 0) {
                    func_8003C22C_h4024(n);
                } else {
                    if ((q->w88 >> 8) & 1) {
                        n->h5C = q->h5C;
                        n->h5E = q->h5E;
                        n->h60 = q->h60;
                    }
                    if ((q->w88 >> 9) & 1) {
                        n->w10 = q->w10;
                        n->w14 = q->w14;
                        n->w18 = q->w18;
                    }
                    if ((q->w88 >> 10) & 1) {
                        n->h50 = q->h50;
                        n->h52 = q->h52;
                        n->h54 = q->h54;
                    }
                    if ((q->w88 >> 11) & 1) {
                        n->h68 = q->h68;
                        n->h6A = q->h6A;
                        n->h6C = q->h6C;
                    }
                    func_80043B30_h4024(n);
                }
            }
            D_8006B254_h4024 = 0;
        }
    }
    return q;
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_8002FE30", D_80063428);

INCLUDE_RODATA("asm/nonmatchings/game/unk_8002FE30", D_80063444);

#define gte_lddp_h42B0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mtc2 $12, $8" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldsv_h42B0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lhu $13, 0($12); lhu $14, 2($12); lhu $15, 4($12); mtc2 $13, $9; mtc2 $14, $10; mtc2 $15, $11" : : : "$12", "$13", "$14", "$15"); }
#define gte_gpf12_h42B0() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stsv_h42B0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $9; mfc2 $14, $10; mfc2 $15, $11; sh $13, 0($12); sh $14, 2($12); sh $15, 4($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldlvl_h42B0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_stlvl_h42B0(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { s16 x, y, z, w; } Sv_h42B0;
typedef struct { s32 x, y, z, w; } Vc_h42B0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h42B0;
typedef struct { s32 w0; s16 h4, h6, h8, hA, hC, hE; u32 w10; struct Ky_h42B0 *w14; } Em_h42B0;
typedef struct Ky_h42B0 { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10, h12; } Ky_h42B0;
typedef struct { u32 op : 9, len : 6, ext : 1, rest : 16; } Hd_h42B0;
typedef struct { s32 w0, w4; u32 w8; } Id_h42B0;
typedef struct { s32 w[18]; } S48_h42B0;
typedef struct { s32 w0; u8 p4[0x1E]; s16 h22; u8 p24[4]; u8 b28, b29, b2A, b2B; s32 w2C; u8 p30[0x44]; u16 h74, h76; u8 p78[6]; u16 h7E; u8 p80[0x38]; S48_h42B0 sB8; } Md_h42B0;
typedef struct Nd_h42B0 {
    s32 w0, w4, w8;
    Em_h42B0 *wC;
    s32 w10, w14, w18;
    Id_h42B0 *w1C;
    s32 w20, w24, w28, w2C;
    Mt_h42B0 m30;
    s16 h50, h52, h54, h56, h58, h5A, h5C, h5E, h60, h62, h64, h66, h68, h6A, h6C, h6E, h70, h72;
    u8 b74, b75, b76, b77, b78, b79;
    s16 h7A, h7C, h7E, h80;
    u16 h82;
    s16 h84;
    u8 b86, b87;
    u32 w88;
    s32 w8C, w90;
    union { s32 w; struct { s16 a, b; } h; struct { u32 b0 : 1, b1 : 1, r : 11, f : 3, hi : 16; } b; } w94;
    s32 w98;
    s16 h9C, h9E;
    Sv_h42B0 sA0;
    s32 wA8, wAC, wB0, wB4;
    s16 hB8, hBA, hBC, hBE, hC0, hC2, hC4, hC6, hC8, hCA, hCC, hCE;
    Md_h42B0 *wD0;
    s16 hD4, hD6;
    Mt_h42B0 mD8;
    s16 hF8, hFA;
} Nd_h42B0;
typedef struct { u32 next : 16, prev : 15, used : 1; void *w4; s32 w8; } Bk_h42B0;
extern Mt_h42B0 *D_8006B254_h42B0 asm("D_8006B254");
extern Bk_h42B0 *D_8006B244_h42B0 asm("D_8006B244");
extern Bk_h42B0 *D_8006B240_h42B0 asm("D_8006B240");
extern u8 *D_1F800008_h42B0 asm("D_1F800008");
extern u8 D_1F800000_h42B0 asm("D_1F800000");
extern Vc_h42B0 D_8007EDA0_h42B0 asm("D_8007EDA0");
extern s32 D_8007EDB4_h42B0 asm("D_8007EDB4");
extern void *D_8006B25C_h42B0[] asm("D_8006B25C");
extern struct { u8 p[0x14]; s32 w14; u8 p1[4]; } D_8007E8A8_h42B0[] asm("D_8007E8A8");
extern s16 D_8006B2C0_h42B0 asm("D_8006B2C0");
extern Mt_h42B0 D_8006B3C0_h42B0 asm("D_8006B3C0");
extern void func_80043B30_h42B0(void) asm("func_80043B30");
extern void func_800395D4_h42B0(void) asm("func_800395D4");
extern void func_800399FC_h42B0(void) asm("func_800399FC");
extern Nd_h42B0 *func_80033D80_h42B0(s32, void *) asm("func_80033D80");
extern s32 rand_h42B0(void) asm("rand");
extern void RotMatrix_h42B0(void *, Mt_h42B0 *) asm("RotMatrix");
extern void Square0_h42B0(Vc_h42B0 *, Vc_h42B0 *) asm("Square0");
extern s32 SquareRoot0_h42B0(s32) asm("SquareRoot0");
extern void ApplyMatrixLV_h42B0(Mt_h42B0 *, Vc_h42B0 *, Vc_h42B0 *) asm("ApplyMatrixLV");
extern void ApplyMatrixSV_h42B0(Mt_h42B0 *, void *, void *) asm("ApplyMatrixSV");
extern void ApplyMatrix_h42B0(Mt_h42B0 *, void *, Vc_h42B0 *) asm("ApplyMatrix");
extern void *func_80041F6C_h42B0(s32) asm("func_80041F6C");
extern u32 func_80041F0C_h42B0(s32, s32) asm("func_80041F0C");
extern void func_800A9EE0_h42B0(void *, s32) asm("func_800A9EE0");
extern void func_800A9E6C_h42B0(void *, s32) asm("func_800A9E6C");
extern s32 func_800321B8_h42B0(Mt_h42B0 *, s32, s32, s32, s32, s32) asm("func_800321B8");
extern void func_8002E948_h42B0(s32, s32, Sv_h42B0 *) asm("func_8002E948");
extern u16 func_8002B1CC_h42B0(s32, s32) asm("func_8002B1CC");
extern void VectorNormal_h42B0(Vc_h42B0 *, Vc_h42B0 *) asm("VectorNormal");
extern void ScaleMatrix_h42B0(Mt_h42B0 *, Vc_h42B0 *) asm("ScaleMatrix");
extern void ScaleMatrixL_h42B0(Mt_h42B0 *, Vc_h42B0 *) asm("ScaleMatrixL");
extern void RotMatrixZYX_gte_h42B0(void *, Mt_h42B0 *) asm("RotMatrixZYX_gte");
extern void RotMatrix_gte_h42B0(void *, Mt_h42B0 *) asm("RotMatrix_gte");
extern Id_h42B0 *func_8004208C_h42B0(Id_h42B0 *, s32, s32) asm("func_8004208C");
extern u8 *func_80030814_h42B0(void *, s32) asm("func_80030814");
extern Md_h42B0 *func_800954BC_h42B0(s32, s32) asm("func_800954BC");
extern void func_8009635C_h42B0(Md_h42B0 *, s32, s32) asm("func_8009635C");
extern void func_80096888_h42B0(Md_h42B0 *) asm("func_80096888");
extern void func_80094140_h42B0(Md_h42B0 *) asm("func_80094140");
extern void func_80094318_h42B0(Md_h42B0 *) asm("func_80094318");
extern Id_h42B0 *func_800420FC_h42B0(s32, s32, Md_h42B0 *) asm("func_800420FC");
extern void func_80096190_h42B0(Md_h42B0 *, s32) asm("func_80096190");
extern void func_800961A4_h42B0(Md_h42B0 *, s32) asm("func_800961A4");
extern void func_8003B12C_h42B0(Nd_h42B0 *, void *) asm("func_8003B12C");
extern Nd_h42B0 *func_8003BE00_h42B0(Nd_h42B0 *, void *) asm("func_8003BE00");
extern void func_8003C22C_h42B0(Nd_h42B0 *) asm("func_8003C22C");
extern void func_80033B70_h42B0(Nd_h42B0 *, s32 *, s32 *) asm("func_80033B70");
extern void func_8004A1DC_h42B0(void *, s32, s32, s32) asm("func_8004A1DC");
extern s32 func_8003C8CC_h42B0(void *, Em_h42B0 *) asm("func_8003C8CC");
extern void MatrixNormal_h42B0(Mt_h42B0 *, Mt_h42B0 *) asm("MatrixNormal");
extern s32 func_80027684_h42B0(s32, s32) asm("func_80027684");
extern void func_80031AC0_h42B0(Mt_h42B0 *, s32, s32) asm("func_80031AC0");
extern void func_8003B258_h42B0(Em_h42B0 *) asm("func_8003B258");
#define GET_h42B0(a, b) ((u16)k->a | ((u16)k->b << 16))
#define SET_h42B0(a, b, t, v) { u32 r = func_80041F0C_h42B0(t, v); k->a = r; k->b = r >> 16; }
#define REF_h42B0(t) if (GET_h42B0(h4, h6) == 0) { if (GET_h42B0(h8, hA) != 0) SET_h42B0(h4, h6, t, GET_h42B0(h8, hA)) }
#define B_h42B0(n) (((u8 *)k)[n])
#define RND_h42B0(d, c, sh) t = d; if (c) t += ((rand_h42B0() & 0xFFFF) * c) >> sh; d = t;
#define RN0_h42B0(c) ((c) ? ((rand_h42B0() & 0xFFFF) * (c)) >> 16 : 0)
#define SCL_h42B0(src) { gte_lddp_h42B0(scl); gte_ldsv_h42B0(src); gte_gpf12_h42B0(); gte_stsv_h42B0(&s); }
#define VAL_h42B0(n) func_8003C8CC_h42B0(&k->n, a)
extern Nd_h42B0 *func_800342B0_h42B0(Em_h42B0 *a) asm("func_800342B0");
Nd_h42B0 *func_800342B0_h42B0(Em_h42B0 *a) {
    Mt_h42B0 m, m2;
    Sv_h42B0 s, rt;
    Vc_h42B0 v;
    Sv_h42B0 p, ac;
    Hd_h42B0 hd;
    s32 px, py;
    Nd_h42B0 *o;
    Nd_h42B0 *x;
    Mt_h42B0 *mt;
    Ky_h42B0 *k;
    Md_h42B0 *md;
    Id_h42B0 *id;
    s32 t, n;
    s32 z;
    u16 *hp;
    s32 cnt;
    u8 ex;
    u8 fr = 0;
    u8 fs = 0;
    u16 scl = 0;

    mt = D_8006B254_h42B0;
    if ((a->w10 >> 10) & 1) {
        D_8006B240_h42B0 = (Bk_h42B0 *)(D_8006B244_h42B0->prev * 4 + (u32)D_1F800008_h42B0);
    }
    ex = (a->w10 >> 9) & 1;
    if (ex) {
        o = func_80033D80_h42B0(0xFC, func_80043B30_h42B0);
        x = o;
        x->wD0 = 0;
    } else {
        ex = (a->w10 >> 1) & 1;
        if (ex) {
            o = func_80033D80_h42B0(0xD8, func_80043B30_h42B0);
            x = o;
            x->wD0 = 0;
        } else {
            o = func_80033D80_h42B0(0x94, func_80043B30_h42B0);
        }
    }
    if (o == 0) return 0;
    o->wC = a;
    o->h84 = 0;
    o->w90 = 0;
    o->w8C = 0;
    k = a->w14;
    while (k != 0) {
        hp = (u16 *)&hd;
        *hp = k->h0;
        if (hd.op == 0) break;
        switch (hd.op) {
        case 65:
            s.x = k->h2;
            s.y = k->h4;
            s.z = k->h6;
            s.x += rand_h42B0() % (k->h8 + 1) - k->h8 / 2;
            s.y += rand_h42B0() % (k->hA + 1) - k->hA / 2;
            s.z += rand_h42B0() % (k->hC + 1) - k->hC / 2;
            RotMatrix_h42B0(&s, &m);
            v.x = o->w10 >> 12;
            v.y = o->w14 >> 12;
            v.z = o->w18 >> 12;
            Square0_h42B0(&v, &v);
            v.x = SquareRoot0_h42B0(v.x + v.z + v.y);
            v.y = 0;
            v.z = 0;
            ApplyMatrixLV_h42B0(&m, &v, &v);
            if (mt != 0) ApplyMatrixLV_h42B0(mt, &v, &v);
            o->w10 = v.x << 12;
            o->w14 = v.y << 12;
            o->w18 = v.z << 12;
            break;
        case 63:
            if (o->w1C == 0) break;
            if ((o->w1C->w8 & 0x3F) == 0x14) {
                func_800A9EE0_h42B0(func_80041F6C_h42B0((s32)o->w1C), 0);
            } else {
                func_800A9EE0_h42B0(o, 1);
            }
            o->w88 |= 0x80000000;
            break;
        case 64:
            if (o->w1C == 0) break;
            if ((o->w1C->w8 & 0x3F) == 0x14) {
                func_800A9E6C_h42B0(func_80041F6C_h42B0((s32)o->w1C), 0);
            } else {
                func_800A9E6C_h42B0(o, 1);
            }
            o->w88 |= 0x80000000;
            break;
        case 62:
            if (ex == 0) break;
            REF_h42B0(0x18)
            if (GET_h42B0(h4, h6) == 0) break;
            md = func_80041F6C_h42B0(GET_h42B0(h4, h6));
            if (mt != 0) {
                o->mD8 = *mt;
            } else {
                func_800321B8_h42B0(&o->mD8, md->b28, md->b29, md->b2A, md->b2B, 0);
            }
            x->wD0 = md;
            o->hF8 = k->h2;
            o->hFA = o->h7C;
            func_8002E948_h42B0(md->w2C, 0, &s);
            ApplyMatrixSV_h42B0(&o->mD8, &s, &s);
            s.x += o->mD8.t[0];
            s.y += o->mD8.t[1];
            s.z += o->mD8.t[2];
                o->w0 = s.x << 16;
                o->w4 = s.y << 16;
                o->w8 = s.z << 16;
            break;
        case 61:
            REF_h42B0(0x18)
            if (GET_h42B0(h4, h6) == 0) break;
            md = func_80041F6C_h42B0(GET_h42B0(h4, h6));
            if (mt == 0) func_800321B8_h42B0((Mt_h42B0 *)md, md->b28, md->b29, md->b2A, md->b2B, 0);
            if (a->h6 != 0) {
                func_8002E948_h42B0(md->w2C, func_8002B1CC_h42B0(((a->h8 - a->h4) << 12) / a->h6, k->h2 & 7), &s);
                if (mt == 0) {
                    ApplyMatrixSV_h42B0((Mt_h42B0 *)md, &s, &s);
                    s.x += ((Mt_h42B0 *)md)->t[0];
                    s.y += ((Mt_h42B0 *)md)->t[1];
                    s.z += ((Mt_h42B0 *)md)->t[2];
                } else {
                    ApplyMatrixSV_h42B0(mt, &s, &s);
                    s.x += mt->t[0];
                    s.y += mt->t[1];
                    s.z += mt->t[2];
                }
                o->w0 = s.x << 16;
                o->w4 = s.y << 16;
                o->w8 = s.z << 16;
            }
            break;
        case 58:
            o->h84 = k->h2;
            if (k->h4 != 0) o->h84 += rand_h42B0() % k->h4;
            break;
        case 52:
            v.x = o->w0 - D_8007EDA0_h42B0.x;
            v.y = o->w4 - D_8007EDA0_h42B0.y;
            v.z = o->w8 - D_8007EDA0_h42B0.z;
            v.x >>= 16;
            v.y >>= 16;
            v.z >>= 16;
            VectorNormal_h42B0(&v, &v);
            gte_lddp_h42B0((u16)k->h2);
            gte_ldlvl_h42B0(&v);
            gte_gpf12_h42B0();
            gte_stlvl_h42B0(&v);
            v.x <<= 3;
            v.y <<= 3;
            v.z <<= 3;
            o->w10 += v.x;
            o->w14 += v.y;
            o->w18 += v.z;
            break;
        case 49:
            o->b86 = B_h42B0(2);
            break;
        case 50:
            o->h82 = k->h2;
            break;
        case 51:
            REF_h42B0(0xA)
            o->w90 = GET_h42B0(h4, h6);
            break;
        case 69:
            REF_h42B0(0xA)
            D_8007EDB4_h42B0 = GET_h42B0(h4, h6);
            break;
        case 60:
            REF_h42B0(0xA)
            o->w8C = GET_h42B0(h4, h6);
            break;
        case 48:
            if (GET_h42B0(h4, h6) != 0) mt = (Mt_h42B0 *)GET_h42B0(h4, h6);
            break;
        case 57: {
            s16 *r;

            z = (s32)&m2;
            mt = (Mt_h42B0 *)z;
            r = (s16 *)func_800321B8_h42B0((Mt_h42B0 *)z, B_h42B0(2), B_h42B0(3), B_h42B0(4), B_h42B0(5), 0);
            if (r != 0) {
                z = (u16)k->h6;
                if (z & 2) scl = r[0xFA];
                if (z & 4) {
                    v.x = r[0xFA];
                    v.y = r[0xFA];
                    v.z = r[0xFA];
                    ScaleMatrix_h42B0(mt, &v);
                }
            }
            break;
        }
        case 39:
            t = k->h2;
            n = k->h4;
            if (k->hC != 0) n += a->h8 * k->hC / 2048;
            if (k->hE != 0) t += a->h8 * k->hE / 2048;
            {
                s32 r = (rand_h42B0() & 0x7FFF) * t;

                r >>= 15;
                s.x = (n + r) << D_1F800000_h42B0;
            }
            s.y = 0;
            s.z = 0;
            rt.x = rand_h42B0();
            rt.y = rand_h42B0();
            rt.z = 0;
            RotMatrix_gte_h42B0(&rt, &m);
            v.x = k->h6;
            v.y = k->h8;
            v.z = k->hA;
            ScaleMatrixL_h42B0(&m, &v);
            ApplyMatrix_h42B0(&m, &s, &v);
            if (mt != 0) {
                s.x = v.x;
                s.y = v.y;
                s.z = v.z;
                ApplyMatrix_h42B0(mt, &s, &v);
            }
            o->w0 += v.x << 16;
            o->w4 += v.y << 16;
            o->w8 += v.z << 16;
            break;
        case 53:
            if (ex == 0) break;
            x->w94.h.a = k->h4;
            x->w94.h.b = k->h6;
            x->w94.b.b1 = 0;
            x->w94.b.b0 = 0;
            o->w88 |= 0x20000000;
            break;
        case 55:
            if (ex == 0) break;
            if (GET_h42B0(h8, hA) == 0) { if (GET_h42B0(hC, hE) != 0) SET_h42B0(h8, hA, 0xE, GET_h42B0(hC, hE)) }
            x->w98 = GET_h42B0(h8, hA);
            x->h9C = 0;
            x->h9E = k->h4;
            x->w94.b.f = (u16)k->h2;
            if (x->w98 != 0) x->w94.b.b1 = 1;
            break;
        case 73: {
            Md_h42B0 *m3;

            if (o->w1C == 0) break;
            if ((o->w1C->w8 & 0x3F) != 0x14) break;
            cnt = k->h8;
            id = o->w1C;
            if (((id->w8 >> 8) & 0x3F) == 0) {
                n = id->w4;
                while ((id = func_8004208C_h42B0(id, 0x14, n)) != 0) {
                    if (((id->w8 >> 8) & 0x3F) != 0) break;
                }
                if (id != 0) {
                    o->w1C = id;
                    *(u16 *)(func_80030814_h42B0(a->w14, 5) + 4) = (u32)id;
                    *(u16 *)(func_80030814_h42B0(a->w14, 5) + 6) = (u32)id >> 16;
                }
            }
            m3 = func_80041F6C_h42B0((s32)o->w1C);
            if (B_h42B0(5) != 0) {
                Md_h42B0 *q = func_800954BC_h42B0(m3->w0, 0);

                q->h74 = m3->h74;
                q->h76 = m3->h76;
                func_8009635C_h42B0(q, 0, 0);
                func_80096888_h42B0(q);
                func_80094140_h42B0(q);
                func_80094318_h42B0(q);
                q->sB8 = m3->sB8;
                o->w1C = func_800420FC_h42B0(0x14, o->w1C->w4, q);
                m3 = q;
                o->w88 |= 0x40000000;
                o->w88 |= 0x80000000;
            }
            if (B_h42B0(4) != 0) func_80096190_h42B0(m3, 0x100);
            else func_800961A4_h42B0(m3, 0x100);
            if (B_h42B0(3) != 0) func_80096190_h42B0(m3, 0x200);
            else func_800961A4_h42B0(m3, 0x200);
            if (B_h42B0(2) != 0) m3->h22 = 1;
            else m3->h22 = 0;
            m3->h7E &= 0xFFFE;
            x->hD4 = k->h6;
            if (cnt == 0) cnt = 1;
            func_8009635C_h42B0(m3, o->b79, cnt);
            func_80096888_h42B0(m3);
            func_80094140_h42B0(m3);
            func_80094318_h42B0(m3);
            break;
        }
        case 54:
            if (ex == 0) break;
            x->wA8 = 0;
            x->wAC = 0;
            x->wB0 = k->hA;
            x->wB4 = k->hC;
            x->sA0 = *(Sv_h42B0 *)&k->h2;
            x->w94.b.b0 = 1;
            break;
        case 6:
            ((s16 *)&o->w88)[0] = k->h4;
            ((s16 *)&o->w88)[1] = k->h6;
            if ((o->w88 >> 4) & 1) {
                o->b86 = 0xFF;
                o->h82 = 0;
            }
            break;
        case 4:
            o->b79 = o->b78 = B_h42B0(2);
            break;
        case 5:
            if (GET_h42B0(h4, h6) == 0) SET_h42B0(h4, h6, k->hC, GET_h42B0(h8, hA))
            o->h7A = k->h2;
            if ((o->w1C = (Id_h42B0 *)GET_h42B0(h4, h6)) == 0) break;
            func_8003B12C_h42B0(o, D_8006B25C_h42B0[k->hC]);
            if ((s32)(o->w88 & 7) < 5) break;
            switch (k->hC) {
            case 0x11: {
                s32 i, j;
                Nd_h42B0 *q;
                u8 c;

                j = 0;
                o->w88 |= 0x80000000;
                for (i = 0; i != 3; i++, j++) {
                    if (D_8007E8A8_h42B0[i].w14 == 0) break;
                }
                c = 2;
                if (i != 3) c = j;
again:
                q = 0;
                while ((q = func_8003BE00_h42B0(q, func_80043B30_h42B0)) != 0) {
                    if (q != o && q->w1C == o->w1C && q->h7A == c) {
                        func_8003C22C_h42B0(q);
                        goto again;
                    }
                }
                o->h7A = c;
                break;
            }
            case 0x16:
                D_8006B2C0_h42B0 <<= 1;
                if (D_8006B2C0_h42B0 > 0x100) D_8006B2C0_h42B0 = 1;
                o->h7A = D_8006B2C0_h42B0;
                func_80033B70_h42B0(o, &px, &py);
                func_8004A1DC_h42B0(func_80041F6C_h42B0((s32)o->w1C), D_8006B2C0_h42B0, px, py);
                break;
            case 0xE:
                func_8003B12C_h42B0(o, func_800395D4_h42B0);
                break;
            case 3:
                func_8003B12C_h42B0(o, func_800399FC_h42B0);
                break;
            }
            break;
        case 72:
            if (GET_h42B0(h4, h6) != 0) func_8003B12C_h42B0(o, (void *)GET_h42B0(h4, h6));
            break;
        case 10:
            if (mt != 0) {
                s.x = k->h2;
                s.y = k->h4;
                s.z = k->h6;
                ApplyMatrix_h42B0(mt, &s, &v);
            } else {
                v.x = k->h2;
                v.y = k->h4;
                v.z = k->h6;
            }
            v.x <<= 6;
            v.y <<= 6;
            v.z <<= 6;
            o->w10 = v.x;
            o->w14 = v.y;
            o->w18 = v.z;
            break;
        case 67:
            x->hB8 = 0;
            x->hBA = 0;
            x->hBC = 0;
            if (scl != 0) {
                SCL_h42B0(&k->h2)
                x->hBE = s.x;
                x->hC0 = s.y;
                x->hC2 = s.z;
            } else {
                x->hBE = k->h2;
                x->hC0 = k->h4;
                x->hC2 = k->h6;
            }
            fs = 1;
            break;
        case 68:
            x->hC4 = 0;
            x->hC6 = 0;
            x->hC8 = 0;
            x->hCA = k->h2;
            x->hCC = k->h4;
            x->hCE = k->h6;
            fr = 1;
            break;
        case 11:
            if (mt != 0) {
                s.x = k->h2;
                s.y = k->h4;
                s.z = k->h6;
                ApplyMatrix_h42B0(mt, &s, &v);
            } else {
                v.x = k->h2;
                v.y = k->h4;
                v.z = k->h6;
            }
            RND_h42B0(o->w10, v.x, 10)
            RND_h42B0(o->w14, v.y, 10)
            RND_h42B0(o->w18, v.z, 10)
            break;
        case 47:
            v.x = VAL_h42B0(h2) >> 10;
            v.y = VAL_h42B0(hA) >> 10;
            v.z = VAL_h42B0(h12) >> 10;
            if (mt != 0) ApplyMatrixLV_h42B0(mt, &v, &v);
            o->w10 += v.x;
            o->w14 += v.y;
            o->w18 += v.z;
            break;
        case 8:
            if (mt != 0) {
                p.x = k->h2;
                p.y = k->h4;
                p.z = k->h6;
                if (!((o->w88 >> 15) & 1)) {
                    ApplyMatrixSV_h42B0(mt, &p, &p);
                    p.x += mt->t[0];
                    p.y += mt->t[1];
                    p.z += mt->t[2];
                }
                o->w0 = p.x << 16;
                o->w4 = p.y << 16;
                o->w8 = p.z << 16;
            } else {
                o->w0 = k->h2 << 16;
                o->w4 = k->h4 << 16;
                o->w8 = k->h6 << 16;
            }
            D_8007EDA0_h42B0.x = o->w0;
            D_8007EDA0_h42B0.y = o->w4;
            D_8007EDA0_h42B0.z = o->w8;
            break;
        case 12:
            if (mt != 0) {
                ac.x = k->h2;
                ac.y = k->h4;
                ac.z = k->h6;
                ac.x <<= 3;
                ac.y <<= 3;
                ac.z <<= 3;
                ApplyMatrixSV_h42B0(mt, &ac, &ac);
                o->w20 = ac.x;
                o->w28 = ac.z;
                o->w24 = ac.y;
            } else {
                o->w24 = k->h4 << 3;
                o->w20 = k->h2 << 3;
                o->w28 = k->h6 << 3;
            }
            break;
        case 15:
            o->h7C = k->h2;
            break;
        case 18:
            if (scl != 0) {
                SCL_h42B0(&k->h2)
                o->h50 = s.x;
                o->h52 = s.y;
                o->h54 = s.z;
            } else {
                o->h50 = k->h2;
                o->h52 = k->h4;
                o->h54 = k->h6;
            }
            break;
        case 25:
            o->h5C = k->h2;
            o->h5E = k->h4;
            o->h60 = k->h6;
            break;
        case 59:
            if (mt == 0) break;
            MatrixNormal_h42B0(mt, &m);
            o->h5E += func_80027684_h42B0(m.m[2][2], m.m[2][0]);
            break;
        case 66:
            if (mt != 0) {
                u8 *q = func_80030814_h42B0(a->w14, 0x39);

                if (q == 0) goto norm;
                {
                    func_80031AC0_h42B0(&m, q[2], q[3]);
                    if (q[4] == 0) {
                        o->h5E += func_80027684_h42B0(m.m[2][2], m.m[2][0]);
                    } else {
                        s.x = m.t[0];
                        s.y = m.t[1];
                        s.z = m.t[2];
                        func_80031AC0_h42B0(&m, q[4], q[5]);
                        v.x = m.t[0] - s.x;
                        v.y = m.t[1] - s.y;
                        v.z = m.t[2] - s.z;
                        o->h5E -= func_80027684_h42B0(v.z, v.x);
                        Square0_h42B0(&v, &v);
                        o->h60 += func_80027684_h42B0(m.t[1] - s.y, SquareRoot0_h42B0(v.x + v.z));
                    }
                    break;
                }
            }
        case 70:
            if (mt == 0) break;
norm:
            MatrixNormal_h42B0(mt, &m);
            o->h5E += func_80027684_h42B0(m.m[2][2], m.m[2][0]);
            o->h60 -= func_80027684_h42B0(m.m[1][0], m.m[1][1]);
            break;
        case 32:
            o->h68 = k->h2;
            o->h6A = k->h4;
            o->h6C = k->h6;
            break;
        case 3:
            o->h7E = k->h2;
            break;
        case 9:
            v.x = VAL_h42B0(h2);
            v.y = VAL_h42B0(hA);
            v.z = VAL_h42B0(h12);
            if (mt != 0) ApplyMatrixLV_h42B0(mt, &v, &v);
            o->w0 += v.x;
            o->w4 += v.y;
            o->w8 += v.z;
            break;
        case 13:
            o->w20 += VAL_h42B0(h2) >> 13;
            o->w24 += VAL_h42B0(hA) >> 13;
            o->w28 += VAL_h42B0(h12) >> 13;
            break;
        case 14:
            RND_h42B0(o->w20, k->h2, 13)
            RND_h42B0(o->w24, k->h4, 13)
            RND_h42B0(o->w28, k->h6, 13)
            break;
        case 16:
            o->h7C += k->h2;
            break;
        case 17:
            if (o->h7C != 0) {
                o->h7C += VAL_h42B0(h2) >> 16;
                if (o->h7C <= 0) o->h7C = -1;
            }
            break;
        case 20:
            s.x = VAL_h42B0(h2) >> 16;
            s.y = VAL_h42B0(hA) >> 16;
            s.z = VAL_h42B0(h12) >> 16;
            if (scl != 0) SCL_h42B0(&s)
            o->h50 += s.x;
            o->h52 += s.y;
            o->h54 += s.z;
            break;
        case 19:
            s.x = RN0_h42B0(k->h2);
            s.y = RN0_h42B0(k->h4);
            s.z = RN0_h42B0(k->h6);
            if (scl != 0) SCL_h42B0(&s)
            o->h50 += s.x;
            o->h52 += s.y;
            o->h54 += s.z;
            break;
        case 21:
            if (scl != 0) {
                SCL_h42B0(&k->h2)
                o->h56 = s.x;
                o->h58 = s.y;
                o->h5A = s.z;
            } else {
                o->h56 = k->h2;
                o->h58 = k->h4;
                o->h5A = k->h6;
            }
            break;
        case 22:
            s.x = VAL_h42B0(h2) >> 16;
            s.y = VAL_h42B0(hA) >> 16;
            s.z = VAL_h42B0(h12) >> 16;
            if (scl != 0) SCL_h42B0(&s)
            o->h56 += s.x;
            o->h58 += s.y;
            o->h5A += s.z;
            break;
        case 24:
            s.x = RN0_h42B0(k->h2);
            s.y = RN0_h42B0(k->h4);
            s.z = RN0_h42B0(k->h6);
            if (scl != 0) SCL_h42B0(&s)
            o->h56 += s.x;
            o->h58 += s.y;
            o->h5A += s.z;
            break;
        case 26:
            RND_h42B0(o->h5C, k->h2, 16)
            RND_h42B0(o->h5E, k->h4, 16)
            RND_h42B0(o->h60, k->h6, 16)
            break;
        case 27:
            o->h62 = k->h2;
            o->h64 = k->h4;
            o->h66 = k->h6;
            break;
        case 28:
            o->h5C += VAL_h42B0(h2) >> 16;
            o->h5E += VAL_h42B0(hA) >> 16;
            o->h60 += VAL_h42B0(h12) >> 16;
            break;
        case 30:
            RND_h42B0(o->h62, k->h2, 16)
            RND_h42B0(o->h64, k->h4, 16)
            RND_h42B0(o->h66, k->h6, 16)
            break;
        case 31:
            o->h62 += VAL_h42B0(h2) >> 16;
            o->h64 += VAL_h42B0(hA) >> 16;
            o->h66 += VAL_h42B0(h12) >> 16;
            break;
        case 33:
            o->h68 += VAL_h42B0(h2) >> 16;
            o->h6A += VAL_h42B0(hA) >> 16;
            o->h6C += VAL_h42B0(h12) >> 16;
            break;
        case 35:
            o->h6E += VAL_h42B0(h2) >> 16;
            o->h70 += VAL_h42B0(hA) >> 16;
            o->h72 += VAL_h42B0(h12) >> 16;
            break;
        case 34:
            o->h6E = k->h2;
            o->h70 = k->h4;
            o->h72 = k->h6;
            break;
        case 37:
            RND_h42B0(o->h68, k->h2, 16)
            RND_h42B0(o->h6A, k->h4, 16)
            RND_h42B0(o->h6C, k->h6, 16)
            break;
        case 38:
            RND_h42B0(o->h6E, k->h2, 16)
            RND_h42B0(o->h70, k->h4, 16)
            RND_h42B0(o->h72, k->h6, 16)
            break;
        case 56:
            {
                s32 i;

                for (i = 0; i != o->h7C; i++) {
                    o->w0 += o->w10 << D_1F800000_h42B0;
                    o->w4 += o->w14 << D_1F800000_h42B0;
                    o->w8 += o->w18 << D_1F800000_h42B0;
                    o->w10 += o->w20;
                    o->w14 += o->w24;
                    o->w18 += o->w28;
                    if (o->h84 != 0) {
                        o->w10 = ((o->w10 >> 6) * o->h84) >> 6;
                        o->w14 = ((o->w14 >> 6) * o->h84) >> 6;
                        o->w18 = ((o->w18 >> 6) * o->h84) >> 6;
                    }
                    if ((o->w88 >> 4) & 1) {
                        if (o->w4 > (o->h82 << D_1F800000_h42B0) << 16) {
                            o->w14 = -o->w14 * o->b86 / 256;
                            o->w4 = (o->h82 << D_1F800000_h42B0) << 16;
                        }
                    }
                }
                if (o->h84 != 0) o->h84 = 0x1000000 / o->h84;
                o->w10 = -o->w10;
                o->w14 = -o->w14;
                o->w18 = -o->w18;
            }
            break;
        }
        if (hd.ext) {
            k = *(Ky_h42B0 **)((u8 *)k + ((((*(u32 *)k >> 9) & 0x3F) + 3) & 0x7C));
        } else {
            k = (Ky_h42B0 *)((u8 *)k + hd.len);
        }
    }
    if (o->h5C != 0 || o->h5E != 0 || o->h60 != 0) {
        if ((o->w88 >> 16) & 1) {
            RotMatrixZYX_gte_h42B0(&o->h5C, &o->m30);
        } else {
            RotMatrix_gte_h42B0(&o->h5C, &o->m30);
        }
    } else {
        o->m30 = D_8006B3C0_h42B0;
    }
    if (o->h50 != 0 || o->h52 != 0 || o->h54 != 0) {
        v.x = o->h50;
        v.y = o->h52;
        v.z = o->h54;
        ScaleMatrix_h42B0(&o->m30, &v);
    }
    if (o->h62 != 0 || o->h64 != 0 || o->h66 != 0) fr = 1;
    o->w88 = (o->w88 & 0xFFDFFFFF) | (fr << 21);
    if (o->h50 != 0x1000 || o->h52 != 0x1000 || o->h54 != 0x1000 || o->h56 != 0 || o->h58 != 0 || o->h5A != 0) fs = 1;
    o->w88 = (o->w88 & 0xFFBFFFFF) | (fs << 22);
    if (o->h7C == 0) {
        Bk_h42B0 *b;

restart:
        b = (Bk_h42B0 *)(D_1F800008_h42B0 + 4);
        while (b->next != 0) {
            if (b->used && b->w4 == (void *)func_80043B30_h42B0) {
                z = (s32)(b + 1);

                if (((Nd_h42B0 *)z)->wC == a && (Nd_h42B0 *)z != o) {
                    func_8003C22C_h42B0((Nd_h42B0 *)z);
                    goto restart;
                }
            }
            b = (Bk_h42B0 *)(b->next * 4 + (u32)D_1F800008_h42B0);
        }
        if (!(a->w10 & 1)) func_8003B258_h42B0(a);
        a->w10 |= 1;
        o->w90 = (s32)a;
    }
    o->b74 = o->h68 >> 4;
    o->b75 = o->h6A >> 4;
    o->b76 = o->h6C >> 4;
    return o;
}

typedef struct { u8 p[4]; u8 r, g, b, c; s16 x0, y0, x1, y1, x2, y2, x3, y3; } P4_h69FC;
typedef union { struct { u8 r, g, b, c; } c; struct { u32 rgb : 24, x : 8; } b; } Cl_h69FC;
typedef struct { u8 p[0x14]; P4_h69FC *w14; } Sp_h69FC;
typedef struct No_h69FC { struct No_h69FC *w0; union { s32 w4; struct { s16 h4, h6; } s; } u; s16 h8; u16 hA; s16 hC, hE; u32 w10; s32 w14; } No_h69FC;
typedef struct { s16 h0, h2; } H2_h69FC;
extern s32 D_8006B258_h69FC asm("D_8006B258");
extern Cl_h69FC D_8007EDEC_h69FC asm("D_8007EDEC");
extern Cl_h69FC D_8007EDF0_h69FC asm("D_8007EDF0");
extern s32 *D_8007EDFC_h69FC asm("D_8007EDFC");
extern u8 D_8007EDE0_h69FC asm("D_8007EDE0");
extern u8 D_8007EDE1_h69FC asm("D_8007EDE1");
extern void func_80011554_h69FC(P4_h69FC *) asm("func_80011554");
extern void func_80011474_h69FC(P4_h69FC *, s32) asm("func_80011474");
extern void AddPrim_h69FC(void *, void *) asm("AddPrim");
extern void func_8003CCF8_h69FC(void *, s32) asm("func_8003CCF8");
extern s32 D_8006B420_h69FC[] asm("D_8006B420");
extern s32 VSync_h69FC(s32) asm("VSync");
extern u16 D_80086FB0_h69FC asm("D_80086FB0");
extern No_h69FC *D_8006B248_h69FC asm("D_8006B248");
extern s16 D_1F800010_h69FC asm("D_1F800010");
extern u8 D_8006B3F4_h69FC asm("D_8006B3F4");
extern No_h69FC *D_803DEFCC_h69FC asm("D_803DEFCC");
extern H2_h69FC *func_80030814_h69FC(s32, s32) asm("func_80030814");
extern void func_80034024_h69FC(No_h69FC *) asm("func_80034024");
extern void func_8003B258_h69FC(No_h69FC *) asm("func_8003B258");
extern s32 rand_h69FC(void) asm("rand");
extern s32 D_800A123C_h69FC asm("D_800A123C");
extern s32 D_8007E870_h69FC asm("D_8007E870");
extern s32 D_1F800008_h69FC asm("D_1F800008");
extern void func_80043F0C_h69FC(void) asm("func_80043F0C");
extern s32 D_8006B250_h69FC asm("D_8006B250");
extern P4_h69FC *D_1F800014_h69FC asm("D_1F800014");
static __inline__ void fade_h69FC(s32 *ot, u8 *c, s32 k) {
    P4_h69FC *p = D_1F800014_h69FC;
    D_1F800014_h69FC = p + 1;
    func_80011554_h69FC(p);
    if (k != 0) {
        func_80011474_h69FC(p, 1);
        k--;
    }
    p->r = c[0];
    p->g = c[1];
    p->b = c[2];
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0x160;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0x110;
    p->x3 = 0x160;
    p->y3 = 0x110;
    AddPrim_h69FC(ot, p);
    func_8003CCF8_h69FC(ot, D_8006B420_h69FC[k]);
}
static __inline__ void rep_h69FC(No_h69FC *n) {
    s32 j;
    for (j = 0; j <= n->hE; j++) {
        func_80034024_h69FC(n);
    }
}
s32 func_800369FC(void) {
    u8 *c;
    s32 *ot;
    No_h69FC *n;
    s32 i, nx, q, w;

    if (D_8006B258_h69FC == 0) {
        ot = D_8007EDFC_h69FC + 5;
        c = (u8 *)&D_8007EDEC_h69FC;
        w = *(s32 *)c;
        if (w & 0xFFFFFF) {
            fade_h69FC(ot, c, D_8007EDE0_h69FC);
        }
        c = (u8 *)&D_8007EDF0_h69FC;
        w = *(s32 *)c;
        if (w & 0xFFFFFF) {
            fade_h69FC(ot + 1, c, D_8007EDE1_h69FC);
        }
    }
    D_80086FB0_h69FC = VSync_h69FC(1);
    for (n = D_8006B248_h69FC; n != 0; n = n->w0) {
        for (i = 0; i != D_1F800010_h69FC; i++) {
            n->h8++;
            if (n->h8 & 0x8000) {
                n->h8 = n->u.s.h4 + 1;
            }
            if (D_8006B3F4_h69FC != 0 && n == D_803DEFCC_h69FC && func_80030814_h69FC(n->w14, 0xF)->h2 != 0) {
                if (--n->hC != -1) {
                    continue;
                }
                rep_h69FC(n);
            } else if (n->u.w4 != 0) {
                if (n->u.s.h4 >= n->h8) {
                    continue;
                }
                if (n->u.s.h6 != 0) {
                    if (n->h8 < n->u.s.h6 + n->u.s.h4) {
                        if (--n->hC != -1) {
                            continue;
                        }
                        rep_h69FC(n);
                    } else {
                        if ((n->w10 & 1) == 0) {
                            func_8003B258_h69FC(n);
                        }
                        n->w10 |= 1;
                        continue;
                    }
                } else {
                    if (--n->hC != -1) {
                        continue;
                    }
                    rep_h69FC(n);
                }
            } else {
                if (--n->hC != -1) {
                    continue;
                }
                rep_h69FC(n);
            }
            n->hC = n->hA;
            if ((n->w10 >> 3) & 0x3F) {
                n->hC += rand_h69FC() % (s32)((n->w10 >> 3) & 0x3F) * 2;
            }
        }
    }
    D_80086FB0_h69FC = VSync_h69FC(1) - D_80086FB0_h69FC;
    D_8007E870_h69FC = D_800A123C_h69FC;
    if (D_1F800008_h69FC != 0) {
        func_80043F0C_h69FC();
        for (q = D_1F800008_h69FC + 4; *(u16 *)q != 0; q = nx) {
            nx = *(u16 *)q * 4 + D_1F800008_h69FC;
            if (*(s32 *)q < 0) {
                (*(void (**)(s32))(q + 8))(q + 0xC);
            }
        }
    }
    D_8007E870_h69FC = 0;
    D_8006B250_h69FC += D_1F800010_h69FC;
}

typedef union { s32 w; struct { u16 lo; s16 hi; } h; } FX36F4C;
typedef struct { s16 vx, vy, vz, pad; } SV36F4C;
typedef struct {
    u8 pad0[0x20];
    s32 u20;
    u8 pad24[4];
    u8 u28, u29, u2A, u2B;
    s32 u2C;
} P36F4C;
typedef struct {
    s32 u0, u4, u8, uC, u10, u14, u18;
    u8 pad1C[0x56 - 0x1C];
    s16 u56, u58, u5A;
    u8 pad5C[6];
    s16 u62, u64, u66;
    u8 pad68[0x7C - 0x68];
    s16 u7C;
    u8 pad7E[0x94 - 0x7E];
    u32 u94;
    u8 pad98[0xA8 - 0x98];
    s32 uA8, uAC, uB0, uB4;
    u16 uB8, uBA, uBC;
    s16 uBE, uC0, uC2;
    u16 uC4, uC6, uC8;
    s16 uCA, uCC, uCE;
    P36F4C *uD0;
    u8 padD4[4];
    M800321B8 uD8;
    u8 padF8[0];
    s16 uF8, uFA;
} O36F4C;
extern s16 D_1F800010;
extern u8 D_1F800000;
s32 func_8002B1CC(s32, s32);
void func_8002E948();
int ApplyMatrixSV();
void func_80036F4C(O36F4C *o) {
    O36F4C *e = o;
    s32 v[4];
    SV36F4C sv;
    M800321B8 m;
    s32 pad[2];
    M800321B8 *mp;
    P36F4C *p;
    s32 i;
    s32 n;
    s32 sh;
    if ((o->u94 >> 19) & 1) {
        v[0] = o->u56 << 16;
        v[1] = o->u58 << 16;
        v[2] = o->u5A << 16;
        v[0] |= o->uB8;
        v[1] |= o->uBA;
        v[2] |= o->uBC;
        for (i = 0; i != D_1F800010; i++) {
            v[0] += e->uBE << 5;
            v[1] += e->uC0 << 5;
            v[2] += e->uC2 << 5;
        }
        o->u56 = v[0] >> 16;
        o->u58 = v[1] >> 16;
        o->u5A = v[2] >> 16;
        e->uB8 = v[0];
        e->uBA = v[1];
        e->uBC = v[2];
    }
    if ((e->u94 >> 20) & 1) {
        v[0] = (o->u62 << 16) | e->uC4;
        v[1] = (o->u64 << 16) | e->uC6;
        v[2] = (o->u66 << 16) | e->uC8;
        for (i = 0; i != D_1F800010; i++) {
            v[0] += e->uCA << 5;
            v[1] += e->uCC << 5;
            v[2] += e->uCE << 5;
        }
        o->u62 = v[0] >> 16;
        o->u64 = v[1] >> 16;
        o->u66 = v[2] >> 16;
        e->uC4 = v[0];
        e->uC6 = v[1];
        e->uC8 = v[2];
    }
    if (e->u94 & 1) {
        e->uA8 += e->uB0 * D_1F800010;
        e->uAC += e->uB4 * D_1F800010;
    }
    p = e->uD0;
    if (p != NULL && o->uFA != o->u7C) {
        func_8002E948(p->u2C, (u16)func_8002B1CC(((o->uFA - o->u7C) << 12) / o->uFA, o->uF8), &sv);
        if (p->u20 & 1) {
            func_800321B8(&m, p->u28, p->u29, p->u2A, p->u2B, 0);
            mp = &m;
        } else {
            mp = &o->uD8;
        }
        ApplyMatrixSV(mp, &sv, &sv);
        sv.vx += mp->t[0];
        sv.vy += mp->t[1];
        sv.vz += mp->t[2];
        v[0] = sv.vx << 16;
        v[1] = sv.vy << 16;
        v[2] = sv.vz << 16;
        if (D_1F800010 != 0) {
            sh = D_1F800000;
            o->u10 = ((v[0] - o->u0) >> sh) / D_1F800010;
            o->u14 = ((v[1] - o->u4) >> sh) / D_1F800010;
            o->u18 = ((v[2] - o->u8) >> sh) / D_1F800010;
        }
    }
}

#define gte_lddp_h7320(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mtc2 $12, $8" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldsv_h7320(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lhu $13, 0($12); lhu $14, 2($12); lhu $15, 4($12); mtc2 $13, $9; mtc2 $14, $10; mtc2 $15, $11" : : : "$12", "$13", "$14", "$15"); }
#define gte_gpf0_h7320() __asm__ volatile ("nop; nop; gpf 0")
#define gte_stsv_h7320(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $9; mfc2 $14, $10; mfc2 $15, $11; sh $13, 0($12); sh $14, 2($12); sh $15, 4($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { s16 x, y, z, w; } Sv_h7320;
typedef struct { s32 x, y, z, w; } Vc_h7320;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7320;
typedef struct { u8 b0, b1, b2, b3, b4, b5; } Ky_h7320;
typedef struct { u8 p[0xE]; s16 hE; u8 p1[4]; s32 w14; } Em_h7320;
typedef struct Nd_h7320 {
    s32 w0, w4, w8;
    Em_h7320 *wC;
    s32 w10, w14, w18, w1C, w20, w24, w28, w2C;
    Mt_h7320 m30;
    u16 h50, h52, h54, h56, h58, h5A, h5C, h5E;
    s16 h60;
    u16 h62, h64, h66, h68, h6A, h6C, h6E, h70, h72;
    u8 b74, b75, b76, b77, p78[4];
    s16 h7C;
    u8 p7E[6];
    s16 h84, h86;
    u32 w88, w8C;
    s32 w90;
    u8 p94[0x14];
    s32 wA8, wAC;
} Nd_h7320;
extern s16 D_8006B476_h7320 asm("D_8006B476");
extern Nd_h7320 *D_8007EDB0_h7320 asm("D_8007EDB0");
extern u8 D_80043A20_h7320[] asm("D_80043A20");
extern s16 D_1F800010_h7320 asm("D_1F800010");
extern u8 D_1F800000_h7320 asm("D_1F800000");
extern Mt_h7320 *D_8006B254_h7320 asm("D_8006B254");
extern Mt_h7320 D_8006B3C0_h7320 asm("D_8006B3C0");
extern Ky_h7320 *func_80030814_h7320(s32, s32) asm("func_80030814");
extern void func_800321B8_h7320(Mt_h7320 *, s32, s32, s32, s32, s32) asm("func_800321B8");
extern Em_h7320 *func_80041F6C_h7320(s32) asm("func_80041F6C");
extern Nd_h7320 *func_80034024_h7320(Em_h7320 *) asm("func_80034024");
extern void func_8003C22C_h7320(Nd_h7320 *) asm("func_8003C22C");
extern void ApplyMatrixLV_h7320(Mt_h7320 *, Vc_h7320 *, Vc_h7320 *) asm("ApplyMatrixLV");
extern void RotMatrixZYX_gte_h7320(void *, Mt_h7320 *) asm("RotMatrixZYX_gte");
extern void RotMatrix_gte_h7320(void *, Mt_h7320 *) asm("RotMatrix_gte");
extern void func_80043B30_h7320(Nd_h7320 *) asm("func_80043B30");
extern void func_8003C7D0_h7320(void) asm("func_8003C7D0");
extern void func_8003B134_h7320(Nd_h7320 *, void *) asm("func_8003B134");
void func_80037320(Nd_h7320 *o) {
    register u32 sp asm("$29");
    Mt_h7320 m;
    Sv_h7320 s;
    Vc_h7320 v;
    s32 unused[18];
    Em_h7320 *e;
    Ky_h7320 *k;
    s32 i;
    u8 f = 0;

    if (sp <= 0x1F8001FF) {
        D_8007EDB0_h7320 = o;
        if (D_8006B476_h7320 == 0) {
            __asm__ volatile ("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(D_80043A20_h7320) : "$8", "memory");
        }
        D_8006B476_h7320++;
        func_80037320(D_8007EDB0_h7320);
        D_8006B476_h7320--;
        if (D_8006B476_h7320 == 0) {
            __asm__ volatile ("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory");
        }
        if (D_8006B476_h7320 < 0) {
            D_8006B476_h7320 = 0;
        }
        return;
    }
    e = o->wC;
    if (o->h7C <= 0) {
        s32 d = D_1F800010_h7320;

        D_1F800010_h7320 = o->h7C + D_1F800010_h7320;
        if (D_1F800010_h7320 > 0) {
            gte_lddp_h7320(D_1F800010_h7320);
            gte_ldsv_h7320(&o->h6E);
            gte_gpf0_h7320();
            gte_stsv_h7320(&s);
            o->h68 += s.x;
            o->h6A += s.y;
            o->h6C += s.z;
o->b76 = (o->h6C & 0xFF0) >> 4;
o->b74 = (o->h68 & 0xFF0) >> 4;
o->b75 = (o->h6A & 0xFF0) >> 4;
            gte_ldsv_h7320(&o->h62);
            gte_gpf0_h7320();
            gte_stsv_h7320(&s);
            o->h5C += s.x;
            o->h5E += s.y;
            o->h60 += s.z;
            gte_ldsv_h7320(&o->h56);
            gte_gpf0_h7320();
            gte_stsv_h7320(&s);
            o->h50 += s.x;
            o->h52 += s.y;
            o->h54 += s.z;
            for (i = D_1F800010_h7320; i != 0; i--) {
                o->w0 += o->w10 << D_1F800000_h7320;
                o->w4 += o->w14 << D_1F800000_h7320;
                o->w8 += o->w18 << D_1F800000_h7320;
                o->w10 += o->w20;
                o->w14 += o->w24;
                o->w18 += o->w28;
                if (o->h84 != 0) {
                    o->w10 = ((o->w10 >> 6) * o->h84) >> 6;
                    o->w14 = ((o->w14 >> 6) * o->h84) >> 6;
                    o->w18 = ((o->w18 >> 6) * o->h84) >> 6;
                }
            }
        }
        D_1F800010_h7320 = d;
    }
    k = func_80030814_h7320(e->w14, 0x39);
    if (k != 0) {
        func_800321B8_h7320(&m, k->b2, k->b3, k->b4, k->b5, 0);
        f = 1;
        if (!((o->w88 >> 19) & 1)) {
            m.t[0] = m.t[1] = m.t[2] = 0;
        } else {
            m.t[0] = ((s16 *)&o->w0)[1];
            m.t[1] = ((s16 *)&o->w4)[1];
            m.t[2] = ((s16 *)&o->w8)[1];
        }
        D_8006B254_h7320 = &m;
    }
    e = func_80041F6C_h7320(o->w90);
    for (i = 0; i <= e->hE; i++) {
        Nd_h7320 *n = func_80034024_h7320(e);

        if (n == 0) {
            break;
        }
        if (n->h7C == 0) {
            func_8003C22C_h7320(n);
        } else {
            s32 d;

            if (!((o->w88 >> 18) & 1)) {
                if (!((o->w88 >> 19) & 1)) {
                    if (f && !((n->w88 >> 15) & 1) && ((o->w88 >> 15) & 1)) {
                        v.x = ((s16 *)&o->w0)[1];
                        v.y = ((s16 *)&o->w4)[1];
                        v.z = ((s16 *)&o->w8)[1];
                        ApplyMatrixLV_h7320(&m, &v, &v);
                        v.x += m.t[0];
                        v.y += m.t[1];
                        v.z += m.t[2];
                        o->w0 = v.x << 16;
                        o->w4 = v.y << 16;
                        o->w8 = v.z << 16;
                    }
                    n->w0 = o->w0;
                    n->w4 = o->w4;
                    n->w8 = o->w8;
                } else if (!f) {
                    n->w0 += o->w0;
                    n->w4 += o->w4;
                    n->w8 += o->w8;
                }
            }
            if ((o->w88 >> 8) & 1) {
                n->h5C = o->h5C;
                n->h5E = o->h5E;
                n->h60 = o->h60;
                if (*(s32 *)&n->h5C != 0 || n->h60 != 0) {
                    if (((u16 *)&n->w88)[1] & 1) {
                        RotMatrixZYX_gte_h7320(&n->h5C, &n->m30);
                    } else {
                        RotMatrix_gte_h7320(&n->h5C, &n->m30);
                    }
                } else {
                    n->m30 = D_8006B3C0_h7320;
                }
            }
            if ((o->w88 >> 9) & 1) {
                n->w10 = o->w10;
                n->w14 = o->w14;
                n->w18 = o->w18;
            }
            if ((o->w88 >> 10) & 1) {
                n->h50 = o->h50;
                n->h52 = o->h52;
                n->h54 = o->h54;
            }
            if (*(s32 *)&o->h50 != 0x10001000 || *(s32 *)&o->h54 != 0x1000 || *(s32 *)&o->h58 != 0) {
                o->w88 |= 0x400000;
            }
            if ((o->w88 >> 11) & 1) {
                n->h68 = o->h68;
                n->h6A = o->h6A;
                n->h6C = o->h6C;
            }
            if (((o->w88 >> 20) & 1) && ((o->w88 >> 29) & 1) && ((n->w88 >> 29) & 1)) {
                n->wA8 = o->wA8;
                n->wAC = o->wAC;
            }
            d = D_1F800010_h7320;
            D_1F800010_h7320 = 0;
            func_80043B30_h7320(n);
            D_1F800010_h7320 = d;
            if (o < n) {
                func_8003B134_h7320(n, func_8003C7D0_h7320);
            }
        }
    }
    D_8006B254_h7320 = 0;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7B40;
typedef struct { s16 x, y, z, w; } Sv_h7B40;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18; u8 p[0x70]; s32 w8C; } Ob_h7B40;
typedef struct { u8 p[0xA]; u16 hA; s16 hC, hE; u32 f0 : 3, f3 : 6, f9 : 23; } Em_h7B40;
extern s32 func_80027684_h7B40(s32, s32) asm("func_80027684");
extern void RotMatrix_h7B40(Sv_h7B40 *, Mt_h7B40 *) asm("RotMatrix");
extern Mt_h7B40 *D_8006B254_h7B40 asm("D_8006B254");
extern Em_h7B40 *func_80041F6C_h7B40(s32) asm("func_80041F6C");
extern s16 D_1F800010_h7B40 asm("D_1F800010");
extern s32 func_80034024_h7B40(Em_h7B40 *) asm("func_80034024");
extern void func_80043B30_h7B40(s32) asm("func_80043B30");
extern s32 rand_h7B40() asm("rand");
void func_80037B40(Ob_h7B40 *o) {
    Mt_h7B40 m;
    Sv_h7B40 r;
    Em_h7B40 *e;
    s32 i, j, t;

    r.x = 0;
    r.y = -func_80027684_h7B40(o->w18 >> 4, o->w10 >> 4);
    r.z = 0;
    RotMatrix_h7B40(&r, &m);
    m.t[0] = o->w0 >> 16;
    m.t[1] = o->w4 >> 16;
    m.t[2] = o->w8 >> 16;
    D_8006B254_h7B40 = &m;
    e = func_80041F6C_h7B40(o->w8C);
    for (j = 0; j != D_1F800010_h7B40; j++) {
        e->hC--;
        if (e->hC == -1) {
            for (i = 0; i <= e->hE; i++) {
                t = func_80034024_h7B40(e);
                if (t != 0) {
                    func_80043B30_h7B40(t);
                }
            }
            e->hC = e->hA;
            if (e->f3 != 0) {
                e->hC += rand_h7B40() % e->f3 * 2;
            }
        }
    }
    D_8006B254_h7B40 = 0;
}

typedef struct {
    s16 vx, vy, vz, pad;
} SV_80037CA8;
typedef struct {
    u8 pad0[8];
    u16 unk8;
} Unk80037CA8_90;
typedef struct {
    u8 pad0[0x50];
    SV_80037CA8 unk50;
    u8 pad58[4];
    SV_80037CA8 unk5C;
    u8 pad64[4];
    SV_80037CA8 unk68;
    u8 pad70[0x18];
    u32 unk88;
    u8 pad8C[4];
    Unk80037CA8_90 *unk90;
} Unk80037CA8;
extern s16 D_1F800010;
extern u8 D_8006B3F4;
extern void *D_803DEFCC;
void func_8033398C(void *, void *);
void func_8003A4C0(void *, void *);

void func_80037CA8(Unk80037CA8 *o) {
    SV_80037CA8 a;
    SV_80037CA8 c;
    SV_80037CA8 b;
    s32 pad[4];
    Unk80037CA8_90 *p = o->unk90;
    u32 f;
    p->unk8 += D_1F800010;
    f = o->unk88;
    if ((f >> 8) & 1) {
        a.vx = o->unk5C.vx;
        a.vy = o->unk5C.vy;
        a.vz = o->unk5C.vz;
    }
    if ((f >> 10) & 1) {
        b.vx = o->unk50.vx;
        b.vy = o->unk50.vy;
        b.vz = o->unk50.vz;
    }
    if ((f >> 11) & 1) {
        c.vx = o->unk68.vx;
        c.vy = o->unk68.vy;
        c.vz = o->unk68.vz;
    }
    if (D_8006B3F4 != 0 && p == D_803DEFCC) {
        func_8033398C(p, o);
    } else {
        func_8003A4C0(p, o);
    }
    if ((f >> 8) & 1) {
        o->unk5C.vx = a.vx;
        o->unk5C.vy = a.vy;
        o->unk5C.vz = a.vz;
    }
    if ((f >> 10) & 1) {
        o->unk50.vx = b.vx;
        o->unk50.vy = b.vy;
        o->unk50.vz = b.vz;
    }
    if ((f >> 11) & 1) {
        o->unk68.vx = c.vx;
        o->unk68.vy = c.vy;
        o->unk68.vz = c.vz;
    }
}

typedef struct { s16 m[3][3]; s32 t[3]; } M_E68;
typedef struct { s32 vx, vy, vz, pad; } V_E68;
typedef struct { s16 vx, vy, vz, pad; } SV_E68;
typedef struct { u8 pad[0x14]; u8 *u14; } C_E68;
typedef struct {
    u8 pad0[2];
    s16 u2;
    u8 pad4[2];
    s16 u6;
    u8 pad8[2];
    s16 uA;
    C_E68 *uC;
    u8 pad10[0xC];
    u32 *u1C;
    u8 pad20[0x10];
    M_E68 m;
    u8 pad50[0x2A];
    s16 u7A;
    u8 pad7C[0xC];
    u32 u88;
} O_E68;
extern M_E68 *D_8007ED6C_e asm("D_8007ED6C");
extern s32 D_8006B2C4;
void ApplyMatrixLV(void *, void *, void *);
void MulMatrix0(void *, void *, void *);
void SetMulMatrix(void *, void *);
s32 RotTransPers(void *, void *, void *, void *);
void func_80097854(void *, s32, void *, void *);
#define gte_SetRotMatrix_e(r0) __asm__ volatile ("addu $12, %0, $0; lw $13, 0($12); lw $14, 4($12); ctc2 $13, $0; ctc2 $14, $1; lw $13, 8($12); lw $14, 12($12); lw $15, 16($12); ctc2 $13, $2; ctc2 $14, $3; ctc2 $15, $4" : : "r"(r0) : "$12", "$13", "$14", "$15")
#define gte_SetTransMatrix_e(r0) __asm__ volatile ("addu $12, %0, $0; lw $13, 20($12); lw $14, 24($12); ctc2 $13, $5; lw $15, 28($12); ctc2 $14, $6; ctc2 $15, $7" : : "r"(r0) : "$12", "$13", "$14", "$15")
#define gte_ldv0_e(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $0, 0($12); lwc2 $1, 4($12)" : : "r"(r0) : "$12")
#define gte_rtv0_e() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_stlvnl_e(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $25, 0($12); swc2 $26, 4($12); swc2 $27, 8($12)" : : "r"(r0) : "$12", "memory")
#define gte_ldv3_e(r0, r1, r2) __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$13"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$14"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)")
#define gte_rtpt_e() __asm__ volatile ("nop; nop; rtpt")
#define gte_stsxy3_e(r0, r1, r2) __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$13"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$14"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "memory")
#define gte_stflg_e(r0) __asm__ volatile ("addu $12, %0, $0; cfc2 $13, $31; nop; sw $13, 0($12)" : : "r"(r0) : "$12", "$13", "memory")
#define gte_stszotz_e(r0) __asm__ volatile ("addu $12, %0, $0; mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : "r"(r0) : "$12", "$13", "memory")
s32 func_80037E68(O_E68 *arg0) {
    O_E68 *o = arg0;
    V_E68 v;
    SV_E68 sv;
    M_E68 tm;
    union { M_E68 m; s32 s[8]; } u;
    M_E68 m2;
    s32 a;
    M_E68 *b;
    u32 flag;
    s32 otz;
    s32 ip;
    C_E68 *c;
    M_E68 *mp;
    u8 *s0;
    u8 *s3;
    u8 *p;
    u16 *q;
    s32 i;
    s32 r;
    s32 n;
    s32 x;

    if (!((o->u88 >> 25) & 1)) {
        x = o->u2;
        sv.vx = x;
        x = o->u6;
        sv.vy = x;
        x = o->uA;
        sv.vz = x;
        gte_SetRotMatrix_e(D_8007ED6C_e);
        gte_ldv0_e(&sv);
        gte_rtv0_e();
        gte_stlvnl_e(&v);
    } else {
        v.vx = o->u2;
        v.vy = o->u6;
        v.vz = o->uA;
    }
    if ((o->u88 >> 15) & 1) {
        c = o->uC;
        s0 = func_80030814(c->u14, 0x30);
        if (s0 != NULL) {
            mp = (M_E68 *)(*(u16 *)(s0 + 4) | (*(u16 *)(s0 + 6) << 16));
            v.vx = o->u2;
            v.vy = o->u6;
            v.vz = o->uA;
            ApplyMatrixLV(mp, &v, &v);
            v.vx += mp->t[0];
            v.vy += mp->t[1];
            v.vz += mp->t[2];
            ApplyMatrixLV(D_8007ED6C_e, &v, &v);
        } else {
            s0 = func_80030814(c->u14, 0x39);
            if (s0 != NULL) {
                s3 = (u8 *)func_800321B8((M800321B8 *)&u.m, s0[2], s0[3], s0[4], s0[5], 0);
                mp = &u.m;
                v.vx = o->u2;
                v.vy = o->u6;
                v.vz = o->uA;
                ApplyMatrixLV(mp, &v, &v);
                v.vx += mp->t[0];
                v.vy += mp->t[1];
                v.vz += mp->t[2];
                ApplyMatrixLV(D_8007ED6C_e, &v, &v);
                if (*(u8 *)&o->u88 >> 7) {
                    if (s3 != NULL) {
                        if (s0[3] >= 2) {
                            func_80097854(s3, s0[3] - 2, &a, &b);
                            MulMatrix0(b, &o->m, &o->m);
                        } else {
                            RotMatrix(s3 + 0xA4, &m2);
                            MulMatrix0(&m2, &o->m, &o->m);
                        }
                    }
                }
            }
        }
    }
    if ((o->u88 >> 26) & 1) {
        if (!((o->u88 >> 24) & 1)) {
            SetMulMatrix(D_8007ED6C_e, &o->m);
            tm.t[0] = D_8007ED6C_e->t[0] + v.vx;
            tm.t[1] = D_8007ED6C_e->t[1] + v.vy;
            tm.t[2] = D_8007ED6C_e->t[2] + v.vz;
            gte_SetTransMatrix_e(&tm);
        } else {
            SetMulMatrix(D_8007ED6C_e, &o->m);
            tm.t[0] = v.vx;
            tm.t[1] = v.vy;
            tm.t[2] = v.vz + (D_8006B230 << D_1F800000);
            gte_SetTransMatrix_e(&tm);
        }
    } else {
        if (!((o->u88 >> 24) & 1)) {
            tm.t[0] = D_8007ED6C_e->t[0] + v.vx;
            tm.t[1] = D_8007ED6C_e->t[1] + v.vy;
            tm.t[2] = D_8007ED6C_e->t[2] + v.vz;
            gte_SetTransMatrix_e(&tm);
            gte_SetRotMatrix_e(&o->m);
        } else {
            tm.t[0] = v.vx;
            tm.t[1] = v.vy;
            tm.t[2] = v.vz + (D_8006B230 << D_1F800000);
            gte_SetTransMatrix_e(&tm);
            gte_SetRotMatrix_e(&o->m);
        }
    }
    r = 0;
    if ((o->u88 >> 28) & 1) {
        if ((o->u1C[2] & 0x3F) == 0xE) {
            p = func_80041F6C(o->u1C);
            r = 1;
            gte_ldv3_e(p + 0x28, p + 0x30, p + 0x38);
            gte_rtpt_e();
            gte_stsxy3_e(&u.s[2], &u.s[3], &u.s[4]);
            gte_ldv3_e(p + 0x40, p + 0x48, p + 0x50);
            gte_rtpt_e();
            gte_stsxy3_e(&u.s[5], &u.s[6], &u.s[7]);
            gte_stflg_e(&flag);
            gte_stszotz_e(&otz);
            if (!(flag & 0x40000000)) {
                i = 0;
                n = 6;
                q = (u16 *)&u.s[2];
                do {
                    if ((u32)(q[0] - 1) < 0x15F) goto zero;
                    if ((u16)(q[1] + 0x1F) < 0xFF) goto zero;
                    i++;
                    q += 2;
                } while (i != n);
                goto done;
            zero:
                r = 0;
            done:;
            }
        } else {
            otz = RotTransPers(&D_8006B2C4, &u.s[0], &ip, &flag);
            r = flag >> 31;
        }
        if ((o->u88 >> 12) & 1) {
            if ((D_8006B230 * 2) < otz) {
                o->u7A = 1;
            } else {
                o->u7A = 2;
            }
        }
    }
    return r;
}

typedef struct { s16 x, y, z, w; } Sv_h8554;
typedef struct { s16 x, y, w, h; } Rc_h8554;
typedef union { Sv_h8554 s; Rc_h8554 r; } Un_h8554;
typedef struct { u8 p[3]; u8 b3, r0, g0, b0, b7; s16 x0, y0; u8 r1, g1, b1, p1; s16 x1, y1; s16 x2, y2; } Pr_h8554;
typedef struct { s32 w0; u32 w4; } Hd_h8554;
typedef struct { u8 p[2]; s16 h2; u8 p1[2]; s16 h6; u8 p2[2]; s16 hA; u8 p3[4]; s32 w10, w14, w18; Hd_h8554 *w1C; u8 p4[0x54]; u8 b74, b75, b76; u8 p5[7]; s16 h7E; u8 p6[8]; u32 w88; } Tk_h8554;
extern s32 func_80037E68_h8554(Tk_h8554 *) asm("func_80037E68");
extern void SetDrawMove_h8554(void *, Rc_h8554 *, s32, s32) asm("SetDrawMove");
extern s32 func_80011554_h8554(void *) asm("func_80011554");
extern void func_800116D4_h8554(void *) asm("func_800116D4");
extern void func_80011474_h8554(void *, s32) asm("func_80011474");
extern s32 RotTransPers4_h8554(s32, s32, s32, s32, s16 *, s16 *, s16 *, s16 *, s32 *, s32 *) asm("RotTransPers4");
extern s32 RotTransPers3_h8554(Sv_h8554 *, Sv_h8554 *, Sv_h8554 *, s16 *, s16 *, s32 *, s32 *, s32 *) asm("RotTransPers3");
extern void DpqColor_h8554(u8 *, s32, u8 *) asm("DpqColor");
extern void func_8003CCF8_h8554(s32 *, s32) asm("func_8003CCF8");
extern s32 AddPrim_h8554(s32 *, void *) asm("AddPrim");
extern s32 *D_8007EE0C_h8554 asm("D_8007EE0C");
extern Sv_h8554 D_800A32E8_h8554 asm("D_800A32E8");
extern s32 D_8006B2F4_h8554[] asm("D_8006B2F4");
extern u8 D_8006B3EE_h8554 asm("D_8006B3EE");
extern u8 D_8006B30C_h8554 asm("D_8006B30C");
extern s32 D_8006B420_h8554[] asm("D_8006B420");
extern u8 *D_1F800014_h8554 asm("D_1F800014");
extern u8 D_1F800000_h8554 asm("D_1F800000");
/* Queue a VRAM copy of r to (x, y). */
static __inline__ void MoveRect_h8554(void *p, Rc_h8554 *r, s16 x, s16 y) {
    SetDrawMove_h8554(p, r, x, y);
    AddPrim_h8554(D_8007EE0C_h8554, p);
}
/* Draw one of the simple map objects, chosen by its four-letter name. */
void func_80038554(Tk_h8554 *a) {
    Sv_h8554 s;
    Sv_h8554 v0;
    Un_h8554 u;
    Rc_h8554 r2;
    s32 f0, pp, p1, f1;
    Pr_h8554 *p, *mv, *mv2;
    s32 z, n, t;
    s32 x, y, w;
    Rc_h8554 *rp;
    t = func_80037E68_h8554(a);
    switch (a->w1C->w4) {
    case 0x6F726373: /* "scro": scroll a 64x128 texture up by one line, wrapping around */
        rp = &u.r;
        u.r.x = 0;
        u.r.y = 0xEE;
        u.r.h = 1;
        u.r.w = 0x40;
        mv = (Pr_h8554 *)D_1F800014_h8554;
        D_1F800014_h8554 += 0x18;
        MoveRect_h8554(mv, rp, 0x140, 0x1FF);
        r2.x = 0x140;
        r2.y = 0x180;
        r2.h = 0x80;
        r2.w = 0x40;
        r2.h--;
        r2.y++;
        mv2 = (Pr_h8554 *)D_1F800014_h8554;
        D_1F800014_h8554 += 0x18;
        MoveRect_h8554(mv2, &r2, 0x140, 0x180);
        u.r.x = 0x140;
        u.r.y = 0x180;
        u.r.h = 1;
        u.r.w = 0x40;
        mv = (Pr_h8554 *)D_1F800014_h8554;
        D_1F800014_h8554 += 0x18;
        MoveRect_h8554(mv, rp, 0, 0xEE);
        break;
    case 0x306E7573: /* "sun0": keep the position of the sun */
        x = a->h2;
        s.x = x;
        y = a->h6;
        s.y = y;
        w = a->hA;
        D_800A32E8_h8554.x = x;
        D_800A32E8_h8554.y = y;
        s.z = w;
        D_800A32E8_h8554.z = w;
        break;
    case 0x74616C66: /* "flat": flat quad */
        if ((u8)t == 0) {
            p = (Pr_h8554 *)D_1F800014_h8554;
            D_1F800014_h8554 += 0x18;
            func_80011554_h8554(p);
            if (a->w88 & 7) {
                func_80011474_h8554(p, 1);
            }
            p->r0 = a->b74;
            p->g0 = a->b75;
            p->b0 = a->b76;
            z = RotTransPers4_h8554(D_8006B2F4_h8554[0], D_8006B2F4_h8554[1], D_8006B2F4_h8554[2], D_8006B2F4_h8554[3], &p->x0, (s16 *)&p->r1, &p->x2, &p->x1, &n, &f0) >> D_8006B3EE_h8554;
            if (!(0x4000 & f0)) {
                if (((a->w88 >> 17) & 1) && D_8006B30C_h8554) {
                    DpqColor_h8554(&p->r0, n, &p->r0);
                }
                z += a->h7E;
                if (z > 0xFFF) {
                    z = 0xFFF;
                }
                if (z < 0) {
                    z = 0;
                }
                if ((a->w88 >> 23) & 1) {
                    AddPrim_h8554(a->h7E + D_8007EE0C_h8554, p);
                    if (a->w88 & 7) {
                        func_8003CCF8_h8554(D_8007EE0C_h8554 + a->h7E, D_8006B420_h8554[(a->w88 & 7) - 1]);
                    }
                } else {
                    AddPrim_h8554(D_8007EE0C_h8554 + z, p);
                    if (a->w88 & 7) {
                        func_8003CCF8_h8554(D_8007EE0C_h8554 + z, D_8006B420_h8554[(a->w88 & 7) - 1]);
                    }
                }
            }
        }
        break;
    case 0x656E696C: /* "line": line from the origin against the movement */
        if ((u8)t == 0) {
            p = (Pr_h8554 *)D_1F800014_h8554;
            D_1F800014_h8554 += 0x14;
            func_800116D4_h8554(p);
            if (a->w88 & 7) {
                func_80011474_h8554(p, 1);
            }
            p->r0 = a->b74;
            p->g0 = a->b75;
            p->b0 = a->b76;
            p->r1 = 0;
            p->g1 = 0;
            p->b1 = 0;
            v0.x = 0;
            v0.y = 0;
            v0.z = 0;
            u.s.x = -a->w10 >> (12 - D_1F800000_h8554);
            u.s.y = -a->w14 >> (12 - D_1F800000_h8554);
            u.s.z = -a->w18 >> (12 - D_1F800000_h8554);
            z = RotTransPers3_h8554(&v0, &u.s, &v0, &p->x0, &p->x1, &pp, &p1, &f1) >> D_8006B3EE_h8554;
            if (!(f1 & 0x4000)) {
                if (((a->w88 >> 17) & 1) && D_8006B30C_h8554) {
                    DpqColor_h8554(&p->r0, p1, &p->r0);
                }
                z += a->h7E;
                if (z > 0xFFF) {
                    z = 0xFFF;
                }
                if (z < 0) {
                    z = 0;
                }
                if ((a->w88 >> 23) & 1) {
                    AddPrim_h8554(D_8007EE0C_h8554 + a->h7E, p);
                    if (a->w88 & 7) {
                        func_8003CCF8_h8554(D_8007EE0C_h8554 + a->h7E, D_8006B420_h8554[(a->w88 & 7) - 1]);
                    }
                } else {
                    AddPrim_h8554(D_8007EE0C_h8554 + z, p);
                    if (a->w88 & 7) {
                        func_8003CCF8_h8554(D_8007EE0C_h8554 + z, D_8006B420_h8554[(a->w88 & 7) - 1]);
                    }
                }
            }
        }
    }
}

typedef struct { s16 x, y, z, w; } S4_h8AD0;
typedef struct { s32 x, y, z, w; } V4_h8AD0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h8AD0;
typedef struct { u8 p[0x12]; s16 h12; u8 p0[0x18]; s32 w2C; u8 p1[0x54]; s32 w84, w88, w8C; u8 p2[0x14]; S4_h8AD0 vA4; S4_h8AD0 vAC; u8 p3[4]; s32 wB8; u8 p4[0x20]; s32 wDC; } Mo_h8AD0;
typedef struct { s32 x, y, z, wC, w10, w14, w18, w1C; u8 p1[0x30]; S4_h8AD0 v50; u8 p2[4]; S4_h8AD0 v5C; u8 p3[0x10]; s32 w74; s16 h78, h7A; u8 p4[0xC]; u32 a0 : 13, a13 : 2, a15 : 14, a29 : 1, a30 : 2; u8 p5[8]; u32 b0 : 21, b21 : 1, b22 : 10; u8 p6[0x3C]; u16 hD4; } Tk_h8AD0;
extern Mo_h8AD0 *func_80041F6C_h8AD0(s32) asm("func_80041F6C");
extern void func_80095820_h8AD0(Mo_h8AD0 *, s32 *) asm("func_80095820");
extern u16 D_1F800010_h8AD0 asm("D_1F800010");
extern void Square0_h8AD0(V4_h8AD0 *, V4_h8AD0 *) asm("Square0");
extern s32 SquareRoot0_h8AD0(s32) asm("SquareRoot0");
extern s32 func_80027684_h8AD0(s32, s32) asm("func_80027684");
extern void RotMatrix_h8AD0(S4_h8AD0 *, Mt_h8AD0 *) asm("RotMatrix");
extern Mt_h8AD0 *D_800A1258_h8AD0 asm("D_800A1258");
extern void func_80096354_h8AD0(Mo_h8AD0 *, s16) asm("func_80096354");
extern void func_80096888_h8AD0(Mo_h8AD0 *) asm("func_80096888");
extern void func_80094140_h8AD0(Mo_h8AD0 *) asm("func_80094140");
extern void func_80094318_h8AD0(Mo_h8AD0 *) asm("func_80094318");
extern void func_80094118_h8AD0(Mo_h8AD0 *, s32) asm("func_80094118");
extern s32 D_8007EE0C_h8AD0 asm("D_8007EE0C");
extern void func_8009950C_h8AD0(Mo_h8AD0 *, s32) asm("func_8009950C");
void func_80038AD0(Tk_h8AD0 *pp) {
    Tk_h8AD0 *p = pp; /* FAKE: the copy only steers register allocation */
    s32 unused[8];
    V4_h8AD0 v, q;
    S4_h8AD0 a;
    Mt_h8AD0 t;
    s32 k[2];
    s32 r;
    Mo_h8AD0 *m = func_80041F6C_h8AD0(p->w1C);

    if (p->a29) {
        m->w2C = p->w74;
        m->w84 = p->x >> 4;
        m->w88 = p->y >> 4;
        m->w8C = p->z >> 4;
        m->vA4.x = p->v5C.x;
        m->vA4.y = p->v5C.y;
        m->vA4.z = p->v5C.z;
        m->vAC.x = p->v50.x;
        m->vAC.y = p->v50.y;
        m->vAC.z = p->v50.z;
        if (p->b21) {
            func_80095820_h8AD0(m, k);
            if (p->h7A < k[0]) {
                if (p->a13) {
                    v.x = p->w10 >> 8;
                    v.y = p->w14 >> 8;
                    v.z = p->w18 >> 8;
                    Square0_h8AD0(&v, &q);
                    r = SquareRoot0_h8AD0(q.x + q.z);
                    a.x = 0;
                    a.y = -func_80027684_h8AD0(v.z, v.x);
                    if (p->a13 & 2) {
                        a.z = 0;
                    } else {
                        a.z = func_80027684_h8AD0(v.y, r);
                    }
                    RotMatrix_h8AD0(&a, &t);
                    D_800A1258_h8AD0 = &t;
                }
                func_80096354_h8AD0(m, D_1F800010_h8AD0 * p->hD4);
                func_80096888_h8AD0(m);
                func_80094140_h8AD0(m);
                func_80094318_h8AD0(m);
                D_800A1258_h8AD0 = 0;
            }
            func_80094118_h8AD0(m, D_8007EE0C_h8AD0);
            if (m->wB8 != 0 || m->wDC != 0) {
                func_8009950C_h8AD0(m, D_8007EE0C_h8AD0);
            }
        }
    }
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h8D28;
typedef struct { s16 x, y, z, w; } Sv_h8D28;
typedef struct { u8 p[0x14]; s32 w14; } Oa_h8D28;
typedef struct { s32 w0, w4, w8; Oa_h8D28 *wC; u8 p[0xC]; s32 w1C; u8 p1[0x54]; s32 w74[5]; u32 w88; } Ob_h8D28;
typedef union { u8 b[8]; u16 h[4]; } Op_h8D28;
extern Op_h8D28 *func_80030814_h8D28(s32, s32) asm("func_80030814");
extern void ApplyMatrixSV_h8D28(Mt_h8D28 *, Sv_h8D28 *, Sv_h8D28 *) asm("ApplyMatrixSV");
extern void func_800321B8_h8D28(Mt_h8D28 *, s32, s32, s32, s32, s32) asm("func_800321B8");
extern s32 func_80041F6C_h8D28(s32) asm("func_80041F6C");
extern s32 D_8007EE0C_h8D28 asm("D_8007EE0C");
extern void func_800201C4_h8D28(s32, Sv_h8D28 *, s32, s32) asm("func_800201C4");
void func_80038D28(Ob_h8D28 *o) {
    Sv_h8D28 v;
    Mt_h8D28 m;
    Mt_h8D28 *p;
    Op_h8D28 *op;
    Oa_h8D28 *a;
    s32 *q = o->w74;

    if ((o->w88 >> 15) & 1) {
        a = o->wC;
        op = func_80030814_h8D28(a->w14, 0x30);
        if (op != 0) {
            p = (Mt_h8D28 *)(op->h[2] | (op->h[3] << 16));
            v.x = o->w0 >> 16;
            v.y = o->w4 >> 16;
            v.z = o->w8 >> 16;
            ApplyMatrixSV_h8D28(p, &v, &v);
            v.x += p->t[0];
            v.y += p->t[1];
            v.z += p->t[2];
        } else {
            op = func_80030814_h8D28(a->w14, 0x39);
            if (op != 0) {
                func_800321B8_h8D28(&m, op->b[2], op->b[3], op->b[4], op->b[5], 0);
                p = &m;
                v.x = o->w0 >> 16;
                v.y = o->w4 >> 16;
                v.z = o->w8 >> 16;
                ApplyMatrixSV_h8D28(p, &v, &v);
                v.x += p->t[0];
                v.y += p->t[1];
                v.z += p->t[2];
            }
        }
    } else {
        v.x = o->w0 >> 16;
        v.y = o->w4 >> 16;
        v.z = o->w8 >> 16;
    }
    func_800201C4_h8D28(func_80041F6C_h8D28(o->w1C), &v, D_8007EE0C_h8D28, *q);
}

typedef struct { s16 x, y, z, w; } Sv_h8ED4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h8ED4;
typedef struct { s32 x, y, z, w; } V4_h8ED4;
typedef struct { u8 p[0x14]; s32 w14; } Oi_h8ED4;
typedef struct { u8 b0, b1, b2, b3, b4, b5; } Q_h8ED4;
typedef struct { u8 p0[2]; s16 h2; u8 p1[2]; s16 h6; u8 p2[2]; s16 hA; Oi_h8ED4 *wC; u8 p3[0x40]; s16 h50; u8 p4[0xA]; s16 h5C; u8 p5[0x16]; s16 h74, h76, h78, h7A; u8 p6[0xC]; u32 w88; } Ch_h8ED4;
extern Q_h8ED4 *func_80030814_h8ED4(s32, s32) asm("func_80030814");
extern void func_800321B8_h8ED4(Mt_h8ED4 *, u8, u8, u8, u8, s32) asm("func_800321B8");
extern void ApplyMatrixLV_h8ED4(Mt_h8ED4 *, V4_h8ED4 *, V4_h8ED4 *) asm("ApplyMatrixLV");
extern void func_80021B54_h8ED4(s32, V4_h8ED4 *, s16 *, s32, s32) asm("func_80021B54");
extern u8 D_8006B3F4_h8ED4 asm("D_8006B3F4");
extern Oi_h8ED4 *D_803DEFCC_h8ED4 asm("D_803DEFCC");
extern void func_8033D084_h8ED4(Sv_h8ED4 *) asm("func_8033D084");
void func_80038ED4(Ch_h8ED4 *a) {
    Sv_h8ED4 u0;
    V4_h8ED4 v;
    Mt_h8ED4 u1;
    union { Mt_h8ED4 m; Sv_h8ED4 s; } m;
    s16 *o = &a->h74;
    Q_h8ED4 *q;

    if (((a->w88 >> 15) & 1) && (q = func_80030814_h8ED4(a->wC->w14, 0x39)) != 0) {
        func_800321B8_h8ED4(&m.m, q->b2, q->b3, q->b4, q->b5, 0);
        v.x = a->h2;
        v.y = a->h6;
        v.z = a->hA;
        ApplyMatrixLV_h8ED4(&m.m, &v, &v);
        v.x += m.m.t[0];
        v.y += m.m.t[1];
        v.z += m.m.t[2];
    } else {
        v.x = a->h2;
        v.y = a->h6;
        v.z = a->hA;
    }
    func_80021B54_h8ED4(a->h7A, &v, o, a->h50, a->h5C);
    if (D_8006B3F4_h8ED4 != 0 && D_803DEFCC_h8ED4 == a->wC) {
        m.s.x = v.x;
        m.s.y = v.y;
        m.s.z = v.z;
        func_8033D084_h8ED4(&m.s);
    }
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h9038;
typedef struct { s16 x, y, z, p; } SV_h9038;
typedef struct { u8 p[0x1C]; s32 w1C; u8 p1[6]; u16 h26; } Mo_h9038;
typedef struct { u8 p[0x1C]; s32 w1C; u8 p1[0x10]; Mt_h9038 m30; u8 p2[0x24]; s32 w74; u8 p3[6]; u16 h7E; u8 p4[8]; u32 c0 : 3, c3 : 14, c17 : 1, c18 : 5, c23 : 1, c24 : 5, c29 : 1, c30 : 2; u8 p5[8]; u32 e0 : 9, e9 : 4, e13 : 3, e16 : 1, e17 : 1, e18 : 1, e19 : 13; s32 w98; u16 h9C, h9E; s32 wA0[2]; s32 fa0 : 8, fa8 : 16, fa24 : 8; s32 fb0 : 8, fb8 : 16, fb24 : 8; } Tk_h9038;
extern u8 func_80037E68_h9038(Tk_h9038 *) asm("func_80037E68");
extern Mo_h9038 *func_80041F6C_h9038(s32) asm("func_80041F6C");
extern s32 D_800A1204_h9038 asm("D_800A1204");
extern Mt_h9038 *D_8007ED6C_h9038 asm("D_8007ED6C");
extern s32 func_80027684_h9038(s16, s16) asm("func_80027684");
extern void RotMatrix_h9038(SV_h9038 *, Mt_h9038 *) asm("RotMatrix");
extern void MulMatrix_h9038(Mt_h9038 *, Mt_h9038 *) asm("MulMatrix");
extern void SetMulMatrix_h9038(Mt_h9038 *, Mt_h9038 *) asm("SetMulMatrix");
extern u16 D_1F800010_h9038 asm("D_1F800010");
extern s32 func_8002B1CC_h9038(s16, s32) asm("func_8002B1CC");
extern Mt_h9038 *D_8007E86C_h9038 asm("D_8007E86C");
extern void PushMatrix_h9038(void) asm("PushMatrix");
extern Mt_h9038 D_8006AF0C_h9038 asm("D_8006AF0C");
extern Mt_h9038 D_8006AEEC_h9038 asm("D_8006AEEC");
extern void MulMatrix0_h9038(Mt_h9038 *, Mt_h9038 *, Mt_h9038 *) asm("MulMatrix0");
extern void SetLightMatrix_h9038(Mt_h9038 *) asm("SetLightMatrix");
extern void SetColorMatrix_h9038(Mt_h9038 *) asm("SetColorMatrix");
extern void func_8003C304_h9038(s32, s32, s32) asm("func_8003C304");
extern void PopMatrix_h9038(void) asm("PopMatrix");
extern u8 D_8006B30C_h9038 asm("D_8006B30C");
extern s32 D_8007EE0C_h9038 asm("D_8007EE0C");
extern void func_8001C4A0_h9038(s32, Mo_h9038 *, Mo_h9038 *, s16, s32, s32, s32, s32 *, s32, s32) asm("func_8001C4A0");
extern void func_8008EF24_h9038(Mo_h9038 *, s32) asm("func_8008EF24");
extern void func_8008EF68_h9038(Mo_h9038 *, s32) asm("func_8008EF68");
extern void func_8008EF38_h9038(Mo_h9038 *, s32) asm("func_8008EF38");
extern void func_8008EF80_h9038(Mo_h9038 *, void *) asm("func_8008EF80");
extern void func_8008EF88_h9038(Mo_h9038 *) asm("func_8008EF88");
extern void func_80090E44_h9038(Mo_h9038 *, s32) asm("func_80090E44");
extern void func_80092754_h9038() asm("func_80092754");
void func_80039038(Tk_h9038 *a0) {
    Tk_h9038 *s;
    Mt_h9038 mt;
    SV_h9038 r;
    Mt_h9038 rm;
    Mt_h9038 lm;
    s32 fl[2];
    s32 wd, f2;
    u8 c;
    Mo_h9038 *m, *tex;
    s32 tm;
    u16 old;

    c = func_80037E68_h9038(a0);
    s = a0;
    m = func_80041F6C_h9038(s->w1C);
    m->h26 = s->h7E;
    m->w1C = s->w74;
    if (s->c23) {
        old = D_800A1204_h9038;
        D_800A1204_h9038 = 0xE;
    }
    if (s->c29) {
        Tk_h9038 *t;
        tex = 0;
        t = s;
        if (*(s32 *)((u8 *)s + 0x94) & 0x70000) {
            mt = *D_8007ED6C_h9038;
            if (s->e17) {
                r.x = 0;
                r.y = func_80027684_h9038(mt.m[2][0], mt.m[2][2]) & 0xFFF;
                r.z = 0;
                RotMatrix_h9038(&r, &rm);
                MulMatrix_h9038(&mt, &rm);
            }
            if (s->e16) {
                mt.m[1][0] = 0;
                mt.m[1][1] = 0x1000;
                mt.m[1][2] = 0;
                mt.m[0][1] = 0;
                mt.m[2][1] = 0;
            }
            SetMulMatrix_h9038(&mt, &s->m30);
        }
        wd = *(s32 *)((u8 *)t + 0x94);
        fl[0] = wd & 0x1FF;
        if (wd & 2) {
            tex = func_80041F6C_h9038(t->w98);
            if (t->w98 == 0) {
                fl[0] ^= 2;
            }
            t->h9C += t->h9E * D_1F800010_h9038;
            tm = func_8002B1CC_h9038(t->h9C, t->e13);
        }
        if (c != 0) {
            return;
        }
        D_8007E86C_h9038 = &s->m30;
        if (fl[0] & 8) {
            PushMatrix_h9038();
            MulMatrix0_h9038(&D_8006AF0C_h9038, D_8007E86C_h9038, &lm);
            SetLightMatrix_h9038(&lm);
            SetColorMatrix_h9038(&D_8006AEEC_h9038);
            func_8003C304_h9038(0x20, 0x20, 0x20);
            PopMatrix_h9038();
        }
        if (s->c17 && D_8006B30C_h9038 != 0) {
            fl[0] |= 0x200;
        }
        f2 = fl[0];
        func_8001C4A0_h9038(f2, m, tex, tm, D_8007EE0C_h9038, t->fa8, t->fb8, t->wA0, s->c0, s->w74);
    } else {
        if (c != 0) {
            return;
        }
        if (s->c0) {
            func_8008EF24_h9038(m, 2);
            func_8008EF68_h9038(m, s->c0 - 1);
        } else {
            func_8008EF38_h9038(m, 2);
        }
        if (s->c17 && D_8006B30C_h9038 != 0) {
            func_8008EF80_h9038(func_80041F6C_h9038(s->w1C), func_80092754_h9038);
        } else {
            func_8008EF88_h9038(func_80041F6C_h9038(s->w1C));
        }
        func_80090E44_h9038(m, D_8007EE0C_h9038);
    }
    if (s->c23) {
        D_800A1204_h9038 = (s16)old;
    }
}

typedef struct { u8 p[0x1C]; s32 w1C; u8 p1[0x54]; s32 w74; u8 b78, b79; s16 h7A, h7C, h7E; u8 p2[8]; u32 w88; } Ob_h944C;
extern u8 func_80037E68_h944C(Ob_h944C *) asm("func_80037E68");
extern s16 D_1F800010_h944C asm("D_1F800010");
extern s32 func_80041F6C_h944C(s32) asm("func_80041F6C");
extern s32 D_8007EE0C_h944C asm("D_8007EE0C");
extern u8 D_8006B30C_h944C asm("D_8006B30C");
extern u8 func_80039C70_h944C(s32, s32, s32, s32, s32, s32, s32, s32) asm("func_80039C70");
void func_8003944C(Ob_h944C *o) {
    u8 r = func_80037E68_h944C(o);
    s32 n;

    if (o->b79 != 0) {
        for (n = D_1F800010_h944C; n != 0; n--) {
            if (--o->b78 == 0) {
                o->b78 = o->b79;
                o->h7A++;
            }
        }
    }
    if (!r) {
        if (!func_80039C70_h944C(D_8007EE0C_h944C, func_80041F6C_h944C(o->w1C), o->h7A, o->w88 & 7, o->w74, o->h7E, (o->w88 >> 23) & 1, ((o->w88 >> 17) & 1) && D_8006B30C_h944C)) {
            o->h7A = 1;
            func_80039C70_h944C(D_8007EE0C_h944C, func_80041F6C_h944C(o->w1C), o->h7A, o->w88 & 7, o->w74, o->h7E, (o->w88 >> 23) & 1, ((o->w88 >> 17) & 1) && D_8006B30C_h944C);
        }
    }
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h95D4;
typedef struct { s16 x, y, z, p; } SV_h95D4;
typedef struct { u8 p[0x1C]; s32 w1C; u8 p1[6]; u16 h26; } Mo_h95D4;
typedef struct { u8 p[0x1C]; s32 w1C; u8 p1[0x10]; Mt_h95D4 m30; u8 p2[0x24]; s32 w74; u8 p3[6]; u16 h7E; u8 p4[8]; u32 c0 : 3, c3 : 14, c17 : 1, c18 : 5, c23 : 1, c24 : 5, c29 : 1, c30 : 2; u8 p5[8]; u32 e0 : 9, e9 : 4, e13 : 3, e16 : 1, e17 : 1, e18 : 1, e19 : 13; s32 w98; u16 h9C, h9E; s32 wA0[2]; s32 fa0 : 8, fa8 : 16, fa24 : 8; s32 fb0 : 8, fb8 : 16, fb24 : 8; } Tk_h95D4;
extern u8 func_80037E68_h95D4(Tk_h95D4 *) asm("func_80037E68");
extern Mo_h95D4 *func_80041F6C_h95D4(s32) asm("func_80041F6C");
extern s32 D_800A1204_h95D4 asm("D_800A1204");
extern Mt_h95D4 *D_8007ED6C_h95D4 asm("D_8007ED6C");
extern s32 func_80027684_h95D4(s16, s16) asm("func_80027684");
extern void RotMatrix_h95D4(SV_h95D4 *, Mt_h95D4 *) asm("RotMatrix");
extern void MulMatrix_h95D4(Mt_h95D4 *, Mt_h95D4 *) asm("MulMatrix");
extern void SetMulMatrix_h95D4(Mt_h95D4 *, Mt_h95D4 *) asm("SetMulMatrix");
extern u16 D_1F800010_h95D4 asm("D_1F800010");
extern s32 func_8002B1CC_h95D4(s16, s32) asm("func_8002B1CC");
extern Mt_h95D4 *D_8007E86C_h95D4 asm("D_8007E86C");
extern void PushMatrix_h95D4(void) asm("PushMatrix");
extern Mt_h95D4 D_8006AF0C_h95D4 asm("D_8006AF0C");
extern Mt_h95D4 D_8006AEEC_h95D4 asm("D_8006AEEC");
extern void MulMatrix0_h95D4(Mt_h95D4 *, Mt_h95D4 *, Mt_h95D4 *) asm("MulMatrix0");
extern void SetLightMatrix_h95D4(Mt_h95D4 *) asm("SetLightMatrix");
extern void SetColorMatrix_h95D4(Mt_h95D4 *) asm("SetColorMatrix");
extern void func_8003C304_h95D4(s32, s32, s32) asm("func_8003C304");
extern void PopMatrix_h95D4(void) asm("PopMatrix");
extern u8 D_8006B30C_h95D4 asm("D_8006B30C");
extern s32 D_8007EE0C_h95D4 asm("D_8007EE0C");
extern void func_8001C4A0_h95D4(s32, Mo_h95D4 *, Mo_h95D4 *, s16, s32, s32, s32, s32 *, s32, s32) asm("func_8001C4A0");
extern void func_8008EF24_h95D4(Mo_h95D4 *, s32) asm("func_8008EF24");
extern void func_8008EF68_h95D4(Mo_h95D4 *, s32) asm("func_8008EF68");
extern void func_8008EF38_h95D4(Mo_h95D4 *, s32) asm("func_8008EF38");
extern void func_8008EF80_h95D4(Mo_h95D4 *, void *) asm("func_8008EF80");
extern void func_8008EF88_h95D4(Mo_h95D4 *) asm("func_8008EF88");
extern void func_80090E44_h95D4(Mo_h95D4 *, s32) asm("func_80090E44");
extern void func_80092754_h95D4() asm("func_80092754");
void func_800395D4(Tk_h95D4 *a0) {
    Tk_h95D4 *s;
    Mt_h95D4 lm;
    s32 fl[2];
    s32 wd, f2;
    u8 c;
    Mo_h95D4 *m, *tex;
    s32 tm;

    c = func_80037E68_h95D4(a0);
    s = a0;
    m = func_80041F6C_h95D4(s->w1C);
    m->h26 = s->h7E;
    m->w1C = s->w74;
    if (s->c29) {
        Tk_h95D4 *t;
        tex = 0;
        wd = *(s32 *)((u8 *)s + 0x94);
        t = s;
        fl[0] = wd & 0x1FF;
        if (wd & 2) {
            tex = func_80041F6C_h95D4(s->w98);
            if (tex == 0) {
                fl[0] ^= 2;
            }
            s->h9C += s->h9E * D_1F800010_h95D4;
            tm = func_8002B1CC_h95D4(s->h9C, s->e13);
        }
        if (c != 0) {
            return;
        }
        D_8007E86C_h95D4 = &s->m30;
        if (fl[0] & 8) {
            PushMatrix_h95D4();
            MulMatrix0_h95D4(&D_8006AF0C_h95D4, D_8007E86C_h95D4, &lm);
            SetLightMatrix_h95D4(&lm);
            SetColorMatrix_h95D4(&D_8006AEEC_h95D4);
            func_8003C304_h95D4(0x20, 0x20, 0x20);
            PopMatrix_h95D4();
        }
        if (s->c17 && D_8006B30C_h95D4 != 0) {
            fl[0] |= 0x200;
        }
        if (s->c0 == 5) {
            f2 = fl[0];
            func_8001C4A0_h95D4(f2, m, tex, tm, D_8007EE0C_h95D4, t->fa8, t->fb8, t->wA0, 2, s->w74);
            f2 = fl[0];
            func_8001C4A0_h95D4(f2, m, tex, tm, D_8007EE0C_h95D4, t->fa8, t->fb8, t->wA0, 3, s->w74);
        } else {
            f2 = fl[0];
            func_8001C4A0_h95D4(f2, m, tex, tm, D_8007EE0C_h95D4, t->fa8, t->fb8, t->wA0, 3, s->w74);
            f2 = fl[0];
            func_8001C4A0_h95D4(f2, m, tex, tm, D_8007EE0C_h95D4, t->fa8, t->fb8, t->wA0, 2, s->w74);
        }
        *(s32 *)&t->wA0[2] += *(s32 *)&t->wA0[4] * *(s16 *)&D_1F800010_h95D4;
        *(s32 *)&t->wA0[3] += *(s32 *)&t->wA0[5] * *(s16 *)&D_1F800010_h95D4;
    } else {
        if (c != 0) {
            return;
        }
        if (s->c17 && D_8006B30C_h95D4 != 0) {
            func_8008EF80_h95D4(func_80041F6C_h95D4(s->w1C), func_80092754_h95D4);
        } else {
            func_8008EF88_h95D4(func_80041F6C_h95D4(s->w1C));
        }
        func_8008EF24_h95D4(m, 2);
        if (s->c0 == 5) {
            func_8008EF68_h95D4(m, 1);
            func_80090E44_h95D4(m, D_8007EE0C_h95D4);
            func_8008EF68_h95D4(m, 2);
            func_80090E44_h95D4(m, D_8007EE0C_h95D4);
        } else {
            func_8008EF68_h95D4(m, 2);
            func_80090E44_h95D4(m, D_8007EE0C_h95D4);
            func_8008EF68_h95D4(m, 1);
            func_80090E44_h95D4(m, D_8007EE0C_h95D4);
        }
    }
}

typedef struct { u8 p[0x1C]; s32 w1C; u8 p1[0x54]; s32 w74; u8 p2[2]; s16 h7A; u8 p3[2]; s16 h7E; u8 p4[8]; u32 q0 : 3; u32 q3 : 14; u32 q17 : 1; u32 q18 : 5; u32 q23 : 1; u32 q24 : 8; } No_h99FC;
extern void func_800399FC_h99FC(No_h99FC *) asm("func_800399FC");
extern u8 func_80037E68_h99FC(No_h99FC *) asm("func_80037E68");
extern void *func_80041F6C_h99FC(s32) asm("func_80041F6C");
extern u8 func_80039C70_h99FC(s32, void *, s32, s32, s32, s32, s32, s32) asm("func_80039C70");
extern s32 D_8007EE0C_h99FC asm("D_8007EE0C");
extern u8 D_8006B30C_h99FC asm("D_8006B30C");
void func_800399FC_h99FC(No_h99FC *s) {
    if (func_80037E68_h99FC(s) == 0) {
        if (s->q0 == 5) {
            if (func_80039C70_h99FC(D_8007EE0C_h99FC, func_80041F6C_h99FC(s->w1C), s->h7A, 2, s->w74, s->h7E, s->q23, s->q17 && D_8006B30C_h99FC) == 0) {
                s->h7A = 1;
                func_80039C70_h99FC(D_8007EE0C_h99FC, func_80041F6C_h99FC(s->w1C), s->h7A, 2, s->w74, s->h7E, s->q23, s->q17);
            }
            func_80039C70_h99FC(D_8007EE0C_h99FC, func_80041F6C_h99FC(s->w1C), s->h7A, 3, s->w74, s->h7E, s->q23, s->q17);
        } else {
            if (func_80039C70_h99FC(D_8007EE0C_h99FC, func_80041F6C_h99FC(s->w1C), s->h7A, 3, s->w74, s->h7E, s->q23, s->q17 && D_8006B30C_h99FC) == 0) {
                s->h7A = 1;
                func_80039C70_h99FC(D_8007EE0C_h99FC, func_80041F6C_h99FC(s->w1C), s->h7A, 3, s->w74, s->h7E, s->q23, s->q17);
            }
            func_80039C70_h99FC(D_8007EE0C_h99FC, func_80041F6C_h99FC(s->w1C), s->h7A, 2, s->w74, s->h7E, s->q23, s->q17);
        }
    }
}

#define gte_ldv3_h9C70(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h9C70() __asm__ volatile ("nop; nop"); __asm__ volatile ("rtpt")
#define gte_stsxy3_h9C70(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldv0_h9C70(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtps_h9C70() __asm__ volatile ("nop; nop"); __asm__ volatile ("rtps")
#define gte_stsxy_h9C70(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stflg_h9C70(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h9C70(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stdp_h9C70(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $8, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldrgb_h9C70(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $6, 0($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_lddp_h9C70(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mtc2 $12, $8" : : : "$12", "$13", "$14", "$15"); }
#define gte_dpcs_h9C70() __asm__ volatile ("nop; nop; dpcs")
#define gte_strgb_h9C70(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $22, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { u32 addr : 24, len : 8; } Tg_h9C70;
typedef struct { s16 x, y, z, w; } Sv_h9C70;
typedef struct { s32 x, y, z, w; } Vc_h9C70;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h9C70;
typedef struct { u8 r, g, b, c; } Col_h9C70;
typedef struct { s16 x, y; u8 u, v; u16 clut; u8 w, h; u16 tp; } Fr_h9C70;
typedef struct { u16 n, p; Fr_h9C70 f[1]; } Hd_h9C70;
typedef struct { u16 h0, h2; u8 p[8]; u16 of[1]; } Fl_h9C70;
typedef struct { union { u32 tag; struct { u8 p[3], len; } s; } t; Col_h9C70 c; s32 x0; s32 uv0; s32 x1; s32 uv1; s32 x2; u8 u2, v2; u16 p2; s32 x3; u8 u3, v3; u16 p3; } Pk_h9C70;
extern u8 *D_1F800014_h9C70 asm("D_1F800014");
extern u8 *D_1F80000C_h9C70 asm("D_1F80000C");
extern u8 D_1F800000_h9C70 asm("D_1F800000");
extern u8 D_8006B3EE_h9C70 asm("D_8006B3EE");
extern Sv_h9C70 D_8006B3A0_h9C70[4] asm("D_8006B3A0");
s32 func_80039C70(u32 *ot, Fl_h9C70 *fl, s32 n, s32 mode, s32 col, s32 zo, u8 fix, u8 dq) {
    s32 flg, otz, dp;
    s32 abr = (mode - 1) & 3;
    Hd_h9C70 *h;
    Fr_h9C70 *f;
    s32 i, cnt;
    Pk_h9C70 *p;
    Sv_h9C70 *a, *b, *c, *d;
    u32 *t, uv;

    if (fl->h2 < n) return 0;
    if (--n == -1) return 1;
    h = (Hd_h9C70 *)(fl->of[n] + (u32)fl);
    cnt = h->n;
    f = h->f;
    for (i = 0; i != cnt; i++, f++) {
        p = (Pk_h9C70 *)D_1F800014_h9C70;
        D_1F800014_h9C70 = (u8 *)(p + 1);
        if (D_1F800014_h9C70 > D_1F80000C_h9C70) {
            D_1F800014_h9C70 = (u8 *)p;
            return;
        }
        D_8006B3A0_h9C70[0].x = f->x << D_1F800000_h9C70;
        D_8006B3A0_h9C70[0].y = f->y << D_1F800000_h9C70;
        D_8006B3A0_h9C70[1].x = (f->x + f->w) << D_1F800000_h9C70;
        D_8006B3A0_h9C70[1].y = f->y << D_1F800000_h9C70;
        D_8006B3A0_h9C70[2].x = f->x << D_1F800000_h9C70;
        D_8006B3A0_h9C70[2].y = (f->y + f->h) << D_1F800000_h9C70;
        D_8006B3A0_h9C70[3].x = (f->x + f->w) << D_1F800000_h9C70;
        D_8006B3A0_h9C70[3].y = (f->y + f->h) << D_1F800000_h9C70;
        switch ((f->tp >> 9) & 3) {
        case 0:
            a = &D_8006B3A0_h9C70[0];
            b = &D_8006B3A0_h9C70[1];
            c = &D_8006B3A0_h9C70[2];
            d = &D_8006B3A0_h9C70[3];
            break;
        case 1:
            a = &D_8006B3A0_h9C70[1];
            b = &D_8006B3A0_h9C70[0];
            c = &D_8006B3A0_h9C70[3];
            d = &D_8006B3A0_h9C70[2];
            break;
        case 2:
            a = &D_8006B3A0_h9C70[2];
            b = &D_8006B3A0_h9C70[3];
            c = &D_8006B3A0_h9C70[0];
            d = &D_8006B3A0_h9C70[1];
            break;
        case 3:
            a = &D_8006B3A0_h9C70[3];
            b = &D_8006B3A0_h9C70[2];
            c = &D_8006B3A0_h9C70[1];
            d = &D_8006B3A0_h9C70[0];
            break;
        }
        gte_ldv3_h9C70(a, b, c);
        gte_rtpt_h9C70();
        gte_stsxy3_h9C70(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h9C70(d);
        gte_rtps_h9C70();
        gte_stsxy_h9C70(&p->x3);
        gte_stflg_h9C70(&flg);
        if (i == 0) {
            if (fix) {
                otz = zo;
            } else {
                gte_stszotz_h9C70(&otz);
                otz = (otz >> D_8006B3EE_h9C70) + zo;
                if (otz >= 0x1000) otz = 0xFFF;
                if (otz < 0) otz = 0;
            }
        }
        if (flg < 0) {
            D_1F800014_h9C70 -= sizeof(Pk_h9C70);
            break;
        }
        ((Tg_h9C70 *)p)->addr = ((Tg_h9C70 *)&ot[otz])->addr;
        ot[otz] = (ot[otz] & 0xFF000000) | ((u32)p & 0xFFFFFF);
        *(s32 *)&p->c = col;
        p->uv0 = *(s32 *)&f->u;
        uv = *(u16 *)&f->u;
        uv += ((*(u32 *)&f->w & 0xFFFF00FF) | (abr << 21));
        p->uv1 = uv - 1;
        p->u2 = f->u;
        p->v2 = f->v + f->h - 1;
        p->u3 = f->u + f->w - 1;
        p->v3 = f->v + f->h - 1;
        p->t.s.len = 9;
        p->c.c = 0x2C;
        if (mode) p->c.c = 0x2E;
        if (dq) {
            gte_stdp_h9C70(&dp);
            gte_ldrgb_h9C70(&p->c);
            gte_lddp_h9C70(dp);
            gte_dpcs_h9C70();
            gte_strgb_h9C70(&p->c);
        }
    }
    return 1;
}

extern u8 *D_1F800008_z4 asm("D_1F800008");
typedef struct { u32 w0; u32 link : 16; u32 mid : 15; u32 top : 1; } H3A118;
typedef struct { u32 link : 16; u32 mid : 15; u32 top : 1; } G3A118;
extern G3A118 *D_8006B244_z4 asm("D_8006B244");
extern u8 D_8007EDEC_z4[] asm("D_8007EDEC");
extern u8 D_8007EDF0_z4[] asm("D_8007EDF0");
extern u8 D_8006B454_z4 asm("D_8006B454");
extern u8 D_8006B30C_z4 asm("D_8006B30C");
void f_32DD0_z4(void) asm("func_80032DD0");
void f_3B330_z4(void) asm("func_8003B330");
void f_328F0_z4(void) asm("func_800328F0");
void f_29F04_z4(void) asm("func_80029F04");
void func_8003A118(void) {
    H3A118 *p;
    f_32DD0_z4();
    p = (H3A118 *)D_1F800008_z4;
    if (p != NULL) {
        G3A118 *q = D_8006B244_z4;
        p->mid = 0;
        p->link = ((u32)q - (u32)p) >> 2;
        p->top = 0;
        q->mid = 1;
        q->link = 0;
        q->top = 1;
    }
    f_3B330_z4();
    f_328F0_z4();
    f_29F04_z4();
    D_8007EDEC_z4[0] = 0;
    D_8007EDEC_z4[1] = 0;
    D_8007EDEC_z4[2] = 0;
    D_8007EDF0_z4[0] = 0;
    D_8007EDF0_z4[1] = 0;
    D_8007EDF0_z4[2] = 0;
    D_8006B454_z4 = 0;
    D_8006B30C_z4 = 0;
}

typedef struct { u16 k : 9; u16 n : 6; u16 lk : 1; u16 z; } Nk_hA1F8;
typedef struct { u8 p[4]; u16 h4, h6, h8, hA, hC, hE; u32 q0 : 1; u32 q1 : 1; u32 q2 : 1; u32 q3 : 7; u32 q10 : 1; u32 q11 : 21; Nk_hA1F8 *w14; Nk_hA1F8 n[1]; } Bo_hA1F8;
typedef struct { s32 w0, w4; u32 k : 6; u32 b6 : 1; u32 b : 1; u32 pk : 6; u32 r : 17; u32 f31 : 1; Bo_hA1F8 *wC; Bo_hA1F8 b1; } Tw_hA1F8;
extern Tw_hA1F8 *func_8003A1F8_hA1F8(Tw_hA1F8 *, s32) asm("func_8003A1F8");
extern Bo_hA1F8 *func_80041F6C_hA1F8(Tw_hA1F8 *) asm("func_80041F6C");
extern Tw_hA1F8 *func_8003D8F4_hA1F8(s32, s32, s32) asm("func_8003D8F4");
extern void func_80041F94_hA1F8(Tw_hA1F8 *) asm("func_80041F94");
extern void func_80041EB4_hA1F8(Tw_hA1F8 *, s32) asm("func_80041EB4");
extern void memcpy_hA1F8(void *, void *, s32) asm("memcpy");
extern void func_8003B258_hA1F8(Bo_hA1F8 *) asm("func_8003B258");
extern void func_8003B238_hA1F8(Bo_hA1F8 *) asm("func_8003B238");
extern Tw_hA1F8 *func_80040DD0_hA1F8(Tw_hA1F8 *) asm("func_80040DD0");
#define W10(q) (*(u32 *)((u8 *)(q) + 0x10))
static __inline__ Nk_hA1F8 *nx_hA1F8(Nk_hA1F8 *p) {
    if (p->lk) {
        return *(Nk_hA1F8 **)((s32)p + (((*(u32 *)p >> 9 & 0x3F) + 3) & ~3));
    }
    return (Nk_hA1F8 *)((s32)p + p->n);
}
Tw_hA1F8 *func_8003A1F8_hA1F8(Tw_hA1F8 *a, s32 b) {
    Bo_hA1F8 *o = func_80041F6C_hA1F8(a);
    Bo_hA1F8 *q;
    Nk_hA1F8 *p, *p2, *d;
    Tw_hA1F8 *t;
    u32 f, w;
    s32 sz = 0x18;

    p = o->w14;
    if (p != 0) {
        do {
            sz += p->n;
            p = nx_hA1F8(p);
            if (p->k == 0) {
                sz += p->n;
                break;
            }
        } while (p != 0);
    }
    sz += 0x18;
    t = func_8003D8F4_hA1F8(sz, b, 1);
    func_80041F94_hA1F8(t);
    t->wC = &t->b1;
    q = t->wC;
    t->k = a->k;
    t->pk = a->pk;
    t->b = 1;
    t->w4 = 0x6F646173;
    t->f31 = 0;
    func_80041EB4_hA1F8(t, 0);
    q->h4 = o->h4;
    q->h6 = o->h6;
    q->h8 = o->h8;
    q->hA = o->hA;
    q->hC = o->hC;
    q->hE = o->hE;
    *(u32 *)((u8 *)q + 0x10) = *(u32 *)((u8 *)o + 0x10) | 1;
    q->w14 = q->n;
    d = q->n;
    p2 = o->w14;
    if (p2 != 0) {
        do {
            memcpy_hA1F8(d, p2, p2->n);
            d->lk = 0;
            p2 = nx_hA1F8(p2);
            if (d->k == 0) {
                break;
            }
            d = (Nk_hA1F8 *)((s32)d + d->n);
        } while (p2 != 0);
    }
    w = W10(q);
    f = (w >> 2) & 1;
    if (f) {
        if (!(w & 1)) {
            func_8003B258_hA1F8(q);
        }
    } else if (w & 1) {
        func_8003B238_hA1F8(q);
        if (q->q10) {
            q->h8 = 0;
            q->hC = 1;
        }
    }
    W10(q) = (W10(q) & ~1) | f;
    func_80040DD0_hA1F8(t);
    return t;
}

typedef struct { s16 amp, freq, phase, pad; } W_A4C0;
typedef struct { u16 hdr; W_A4C0 w[3]; } R_A4C0;
typedef struct { u32 op : 9; u32 len : 6; u32 jmp : 1; u32 pad : 16; } H_A4C0;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } M_A4C0;
typedef struct { s32 vx, vy, vz, pad; } V_A4C0;
typedef struct {
    V_A4C0 pos;
    u8 pad10[0x20];
    M_A4C0 m;
    s16 scale[3];
    s16 a56[3];
    s16 rot[3];
    s16 a62[3];
    s16 a68[3];
    s16 a6E[3];
    u8 pad74[0x14];
    s32 flags;
} O_A4C0;
typedef struct { u8 pad0[8]; u16 t; u8 pad[0xA]; u8 *rec; } C_A4C0;
extern M_A4C0 D_8006B3C0_a asm("D_8006B3C0");
s32 rsin_a(s32) asm("func_80025044");
void RotMatrix_a(s16 *, M_A4C0 *) asm("RotMatrix_gte");
void RotMatrixZYX_a(s16 *, M_A4C0 *) asm("RotMatrixZYX_gte");
void ScaleMatrix_a(M_A4C0 *, V_A4C0 *) asm("ScaleMatrix");

static inline s32 wave_A4C0(C_A4C0 *c, W_A4C0 *w) {
    s32 v;
    if (w->freq != 0) {
        v = rsin_a((c->t & 0xFFF) * w->freq + w->phase) * w->amp * 16;
    } else {
        v = 0;
    }
    return v;
}

void f_A4C0(C_A4C0 *c, O_A4C0 *o) asm("func_8003A4C0");
void f_A4C0(C_A4C0 *c, O_A4C0 *o) {
    R_A4C0 *r;
    V_A4C0 x;
    V_A4C0 d;
    V_A4C0 s;
    u16 hb[2];

    for (r = (R_A4C0 *)c->rec; r != NULL;) {
        *(u16 *)hb = r->hdr;
        if (((H_A4C0 *)hb)->op == 0) {
            break;
        }
        switch (((H_A4C0 *)hb)->op) {
        case 8:
            o->pos.vx = r->w[0].amp << 16;
            o->pos.vy = r->w[0].freq << 16;
            o->pos.vz = r->w[0].phase << 16;
            break;
        case 0x12:
            o->scale[0] = r->w[0].amp;
            o->scale[1] = r->w[0].freq;
            o->scale[2] = r->w[0].phase;
            break;
        case 0x19:
            o->rot[0] = r->w[0].amp;
            o->rot[1] = r->w[0].freq;
            o->rot[2] = r->w[0].phase;
            break;
        case 0x20:
            o->a68[0] = r->w[0].amp;
            o->a68[1] = r->w[0].freq;
            o->a68[2] = r->w[0].phase;
            break;
        case 9:
            d.vx = wave_A4C0(c, &r->w[0]);
            d.vy = wave_A4C0(c, &r->w[1]);
            d.vz = wave_A4C0(c, &r->w[2]);
            o->pos.vx += d.vx;
            o->pos.vy += d.vy;
            o->pos.vz += d.vz;
            break;
        case 0x14:
            o->scale[0] += wave_A4C0(c, &r->w[0]) >> 16;
            o->scale[1] += wave_A4C0(c, &r->w[1]) >> 16;
            o->scale[2] += wave_A4C0(c, &r->w[2]) >> 16;
            break;
        case 0x16:
            o->a56[0] += wave_A4C0(c, &r->w[0]) >> 16;
            o->a56[1] += wave_A4C0(c, &r->w[1]) >> 16;
            o->a56[2] += wave_A4C0(c, &r->w[2]) >> 16;
            break;
        case 0x1B:
            o->a62[0] = r->w[0].amp;
            o->a62[1] = r->w[0].freq;
            o->a62[2] = r->w[0].phase;
            break;
        case 0x1C:
            o->rot[0] += wave_A4C0(c, &r->w[0]) >> 16;
            o->rot[1] += wave_A4C0(c, &r->w[1]) >> 16;
            o->rot[2] += wave_A4C0(c, &r->w[2]) >> 16;
            break;
        case 0x1F:
            o->a62[0] += wave_A4C0(c, &r->w[0]) >> 16;
            o->a62[1] += wave_A4C0(c, &r->w[1]) >> 16;
            o->a62[2] += wave_A4C0(c, &r->w[2]) >> 16;
            break;
        case 0x21:
            o->a68[0] += wave_A4C0(c, &r->w[0]) >> 16;
            o->a68[1] += wave_A4C0(c, &r->w[1]) >> 16;
            o->a68[2] += wave_A4C0(c, &r->w[2]) >> 16;
            break;
        case 0x23:
            o->a6E[0] += wave_A4C0(c, &r->w[0]) >> 16;
            o->a6E[1] += wave_A4C0(c, &r->w[1]) >> 16;
            o->a6E[2] += wave_A4C0(c, &r->w[2]) >> 16;
            break;
        case 0x22:
            o->a6E[0] = r->w[0].amp;
            o->a6E[1] = r->w[0].freq;
            o->a6E[2] = r->w[0].phase;
            break;
        }
        if (((H_A4C0 *)hb)->jmp) {
            r = *(R_A4C0 **)((u8 *)r + ((((H_A4C0 *)r)->len + 3) & 0x7C));
        } else {
            r = (R_A4C0 *)((u8 *)r + ((H_A4C0 *)hb)->len);
        }
    }
    if (*(s32 *)&o->rot[0] != 0 || o->rot[2] != 0) {
        if (*(u16 *)((u8 *)o + 0x8A) & 1) {
            RotMatrixZYX_a(o->rot, &o->m);
        } else {
            RotMatrix_a(o->rot, &o->m);
        }
    } else {
        o->m = D_8006B3C0_a;
    }
    if (*(s32 *)&o->scale[0] != 0 || o->scale[2] != 0) {
        s.vx = o->scale[0];
        s.vy = o->scale[1];
        s.vz = o->scale[2];
        ScaleMatrix_a(&o->m, &s);
    }
    if (o->a62[0] != 0 || *(s32 *)&o->a62[1] != 0) {
        o->flags |= 0x200000;
    }
    if (*(s32 *)&o->scale[0] != 0x10001000 || *(s32 *)&o->scale[2] != 0x1000 || *(s32 *)&o->a56[1] != 0) {
        o->flags |= 0x400000;
    }
}

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
} OAFE4;
typedef struct {
    u8 pad0[0xC];
    void *unkC;
    u8 pad10[0x6C];
    s16 unk7C;
} EAFE4;
typedef struct {
    Blk80033F20 hdr;
    void (*fn)();
    s32 pad8;
    EAFE4 e;
} BAFE4;
void func_8003B258();
void func_8003C22C();
void func_80043B30();
void func_8003AFE4(s32 arg0) {
    s32 n = 0;
    OAFE4 *o;
    BAFE4 *p;
    while ((n = func_8004208C(n, 10, arg0)) != 0) {
        o = func_80041F6C((void *)n);
        if (!(o->unk10 & 1)) {
            func_8003B258(o);
        }
        o->unk10 |= 1;
        if (D_1F800008_b != NULL) {
        restart:
            p = (BAFE4 *)(D_1F800008_b + 1);
            if (p->hdr.next != 0) {
                do {
                    if (p->hdr.used && p->fn == func_80043B30) {
                        EAFE4 *e = &p->e;
                        if (e->unkC == o) {
                            if (e->unk7C == 0) {
                                func_8003C22C(e);
                                goto restart;
                            }
                            e->unk7C = 1;
                        }
                    }
                    p = (BAFE4 *)(p->hdr.next * 4 + (u32)D_1F800008_b);
                } while (p->hdr.next != 0);
            }
        }
    }
}

void func_8003B12C(s32 *arg0, s32 arg1) {
    arg0[-1] = arg1;
}

void func_8003B134(s32 *arg0, s32 arg1) {
    arg0[-2] = arg1;
}

typedef struct H8003B13C {
    u32 lo : 16;
    u32 mid : 15;
    u32 top : 1;
} H8003B13C;
typedef struct B8003B13C {
    s32 unk0;
    H8003B13C h;
} B8003B13C;
extern char D_80063444[];
extern B8003B13C *D_1F800008_ asm("D_1F800008");
extern H8003B13C *D_8006B244_ asm("D_8006B244");
extern s32 D_8006B240;
extern s32 D_8006B24C;
extern u8 D_8006B30C;
void func_8003DB78(char *);
s32 func_8003D8F4(s32, s32, s32);

void func_8003B13C(s32 size, s32 arg1) {
    B8003B13C *p;
    H8003B13C *end;
    func_8003DB78(D_80063444);
    p = (B8003B13C *)func_8003D8F4(size, arg1, 1);
    D_1F800008_ = p;
    D_8006B244_ = end = (H8003B13C *)((u8 *)p + size - 0xC);
    D_8006B240 = 0;
    D_8006B24C = 0;
    D_8006B30C = 0;
    p->h.mid = 0;
    p->h.lo = ((u32)end - (u32)p) >> 2;
    p->h.top = 0;
    end->mid = 1;
    end->lo = 0;
    end->top = 1;
}

void func_8003B210(void **arg0) {
    ((void (*)(void))arg0[-1])();
}

typedef struct Unk8003B238 {
    struct Unk8003B238 *next;
    s32 unk4;
    s16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u32 unk10;
} Unk8003B238;
extern Unk8003B238 *D_8006B248;
void func_8003B238(Unk8003B238 *arg0) {
    arg0->next = D_8006B248;
    D_8006B248 = arg0;
    arg0->unk8 = 0;
    arg0->unkC = arg0->unkA;
}

void func_8003B258(Unk8003B238 *arg0) {
    Unk8003B238 *prev = NULL;
    Unk8003B238 *n;
    for (n = D_8006B248; n != NULL; n = n->next) {
        if (n == arg0) {
            if (prev != NULL) {
                prev->next = n->next;
            } else {
                D_8006B248 = n->next;
            }
            return;
        }
        prev = n;
    }
}

s32 f_34024_a(void) asm("func_80034024");
s32 func_8003B2B0(void) {
    s32 r = f_34024_a();
    if (r == 0) {
        func_80029D9C();
    }
    return r;
}

void f_3D504_a(void *) asm("func_8003D504");
extern s32 D_8006B240_w asm("D_8006B240");
extern s32 D_8006B244_w asm("D_8006B244");
extern u8 D_8006B30C_b asm("D_8006B30C");
void func_8003B2E8(void) {
    f_3D504_a(D_1F800008_b);
    D_1F800008_b = 0;
    D_8006B240_w = 0;
    D_8006B244_w = 0;
    D_8006B30C_b = 0;
}

typedef struct { u8 pad[8]; s16 h8; s16 hA; s16 hC; s16 hE; u32 w10; } S3B330b;
extern s32 D_8006B250_z3 asm("D_8006B250");
void *f_4208C_z3(void *, s32, s32) asm("func_8004208C");
S3B330b *f_41F6C_z3(void *) asm("func_80041F6C");
void f_3B258_z3(void *) asm("func_8003B258");
void f_3B238_z3(void *) asm("func_8003B238");
void func_8003B330(void) {
    void *p = NULL;
    D_8006B250_z3 = 0;
    while ((p = f_4208C_z3(p, 10, 0)) != NULL) {
        S3B330b *q = f_41F6C_z3(p);
        u32 w = q->w10;
        u32 b2 = (w >> 2) & 1;
        q->h8 = 0;
        if (b2) {
            if (!(w & 1)) {
                f_3B258_z3(q);
            }
        } else if (w & 1) {
            f_3B238_z3(q);
            if ((q->w10 >> 10) & 1) {
                q->h8 = 0;
                q->hC = 1;
            }
        }
        q->hC = 1;
        q->w10 = (q->w10 & ~1) | b2;
    }
}

extern s32 D_8006B258;
extern s32 D_8006B24C;
extern u8 D_8007EDEC[];
extern u8 D_8007EDF0[];
extern u8 D_8006B454;
extern u8 D_8006B30C;
void func_8003BC80(u8);
void func_8003B420(void) {
    D_8006B248 = 0;
    D_8006B258 = 0;
    D_8006B24C = 0;
    D_8007EDEC[0] = 0;
    D_8007EDEC[1] = 0;
    D_8007EDEC[2] = 0;
    D_8007EDF0[0] = 0;
    D_8007EDF0[1] = 0;
    D_8007EDF0[2] = 0;
    D_8006B454 = 0;
    D_8006B30C = 0;
    func_8003BC80(0);
}

s16 *f_30814_a(s32, s32) asm("func_80030814");
void func_8003B490(void *arg0, u16 *arg1) {
    u16 *p = f_30814_a(((s32 *)func_80041F6C(arg0))[5], 8);
    if (p != NULL) {
        p[1] = arg1[0];
        p[2] = arg1[1];
        p[3] = arg1[2];
    }
}

void func_8003B4F0(void *arg0, u16 *arg1) {
    u16 *p = f_30814_a(((s32 *)func_80041F6C(arg0))[5], 8);
    if (p != NULL) {
        arg1[0] = p[1];
        arg1[1] = p[2];
        arg1[2] = p[3];
    }
}

void func_8003B550(void *arg0, u32 arg1) {
    s16 *p = f_30814_a(((s32 *)func_80041F6C(arg0))[5], 0x30);
    if (p != NULL) {
        p[2] = arg1;
        p[3] = arg1 >> 16;
    }
}

void func_8003B594(void *arg0) {
    Unk8003B238 *n = func_80041F6C(arg0);
    if (n->unk10 & 1) {
        func_8003B238(n);
        if ((n->unk10 >> 10) & 1) {
            n->unk8 = 0;
            n->unkC = 1;
        }
    }
    n->unkC = 1;
    n->unk8 = 0;
    n->unk10 &= ~1;
}

void f_3B258_a(void *) asm("func_8003B258");
void func_8003B610(void *arg0) {
    u32 *p = func_80041F6C(arg0);
    if (!(p[4] & 1)) {
        f_3B258_a(p);
    }
    p[4] |= 1;
}

typedef struct { u8 pad[8]; s16 h8; s16 hA; s16 hC; s16 hE; u32 b0 : 1; u32 b1 : 9; u32 b10 : 1; u32 rest : 21; } S3B660;
void *f_4208C_z7(void *, s32, s32) asm("func_8004208C");
S3B660 *f_41F6C_z7(void *) asm("func_80041F6C");
void f_3B238_z7(void *) asm("func_8003B238");
void func_8003B660(s32 arg0) {
    void *p = NULL;
    while ((p = f_4208C_z7(p, 10, arg0)) != NULL) {
        S3B660 *q = f_41F6C_z7(p);
        if (q->b0) {
            f_3B238_z7(q);
            if (q->b10) {
                q->h8 = 0;
                q->hC = 1;
            }
        }
        q->h8 = 0;
        q->hC = 1;
        q->b0 = 0;
    }
}

typedef struct { u8 pad[0x10]; u32 w10; } S3B720b;
void *f_4208C_d(void *, s32, s32) asm("func_8004208C");
S3B720b *f_41F6C_d(void *) asm("func_80041F6C");
void f_3B258_d(void *) asm("func_8003B258");
void func_8003B720(s32 arg0) {
    void *p = NULL;
    while ((p = f_4208C_d(p, 10, arg0)) != NULL) {
        S3B720b *q = f_41F6C_d(p);
        if (!(q->w10 & 1)) {
            f_3B258_d(q);
        }
        q->w10 = (q->w10 & ~1) | 1;
    }
}

typedef struct { s32 w; void *fn; s32 p8; } Bk_hB7BC;
extern u8 *D_1F800008_hB7BC asm("D_1F800008");
void *func_80033D80_hB7BC(s32, void *) asm("func_80033D80");
void func_8003C22C_hB7BC(void *) asm("func_8003C22C");
void func_80043B30_hB7BC(void) asm("func_80043B30");
void func_8003C930_hB7BC(void) asm("func_8003C930");
void L8003F63C_hB7BC(void) asm(".L8003F63C");
static __inline__ void *al_hB7BC(s32 size, void *own) {
    void *r;
    Bk_hB7BC *k;
    u8 *p;
outer:
    for (;;) {
        r = func_80033D80_hB7BC(size, own);
        if (r != 0) {
            return r;
        }
        k = (Bk_hB7BC *)(D_1F800008_hB7BC + 4);
        while (*(u16 *)k != 0) {
            if (k->w < 0) {
                p = (u8 *)(k + 1);
                if (k->fn == (void *)func_80043B30_hB7BC && *(s16 *)(p + 0x7C) != 0) {
                    func_8003C22C_hB7BC(p);
                    goto outer;
                }
            }
            k = (Bk_hB7BC *)((*(u16 *)k << 2) + (u32)D_1F800008_hB7BC);
        }
        L8003F63C_hB7BC();
    }
}
void func_8003B7BC(s32 a, s32 b, s32 c) {
    s32 *r = al_hB7BC(0xC, func_8003C930_hB7BC);
    r[0] = a;
    r[2] = b;
    r[1] = c;
}

typedef struct { u8 pad[0x10]; u32 w10; } S3B8C8;
S3B8C8 *f_41F6C_z4(void *) asm("func_80041F6C");
void f_3B258_z4(void *) asm("func_8003B258");
void f_3C22C_z4(void *) asm("func_8003C22C");
void func_80043B30(void);
void func_8003B8C8(void *arg0) {
    S3B8C8 *o = f_41F6C_z4(arg0);
    u8 *e;
    if (!(o->w10 & 1)) {
        f_3B258_z4(o);
    }
    o->w10 |= 1;
    if (D_1F800008_z4 == NULL) {
        return;
    }
again:
    e = D_1F800008_z4 + 4;
    if (*(u16 *)e == 0) {
        return;
    }
    do {
        if (*(s32 *)e < 0 && *(void **)(e + 4) == func_80043B30) {
            u8 *q = e + 0xC;
            if (*(void **)(q + 0xC) == o) {
                f_3C22C_z4(q);
                goto again;
            }
        }
        e = (u8 *)((*(u16 *)e << 2) + (s32)D_1F800008_z4);
    } while (*(u16 *)e != 0);
}

extern s16 D_1F800010_z7 asm("D_1F800010");
extern u8 D_1F800000_z7 asm("D_1F800000");
s32 func_8003B9A8(u8 *arg0) {
    s32 h = *(s16 *)(arg0 + 0x7C);
    s32 pos;
    s32 vel;
    s32 n;
    s32 acc;
    if (h != 0 && h - D_1F800010_z7 <= 0) {
        return 1;
    }
    pos = *(s32 *)(arg0 + 4);
    vel = *(s32 *)(arg0 + 0x14);
    acc = *(s32 *)(arg0 + 0x24);
    for (n = D_1F800010_z7; n != 0; n--) {
        pos += vel << D_1F800000_z7;
        vel += acc;
        if (*(s16 *)(arg0 + 0x84) != 0) {
            vel = ((vel >> 6) * *(s16 *)(arg0 + 0x84)) >> 6;
        }
    }
    if (((*(u32 *)(arg0 + 0x88) >> 4) & 1) && ((*(u16 *)(arg0 + 0x82) << D_1F800000_z7) << 16) < pos) {
        return 1;
    }
    return 0;
}

s32 func_8003BA64(u8 *arg0) {
    u16 *p = *(u16 **)(arg0 + 0x14);
    s32 n = 0x18;
    if (p != NULL) {
        do {
            u32 h = *p;
            n += (h >> 9) & 0x3F;
            if (h & 0x8000) {
                p = *(u16 **)((u8 *)p + ((((*(u32 *)p >> 9) & 0x3F) + 3) & ~3));
            } else {
                p = (u16 *)((u8 *)p + ((h >> 9) & 0x3F));
            }
            if (!(*p & 0x1FF)) {
                n += (*p >> 9) & 0x3F;
                break;
            }
        } while (p != NULL);
    }
    return n;
}

s32 *f_3D8F4_a(s32, s32, s32) asm("func_8003D8F4");
void f_3F884_b(void *, s32) asm("func_8003F884");
extern s32 D_8006B240_y asm("D_8006B240");
extern s32 D_8006B244_y asm("D_8006B244");
extern s32 D_8006B248_y asm("D_8006B248");
extern s32 D_8006B258_y asm("D_8006B258");
extern s32 D_1F800008_y asm("D_1F800008");
s32 *func_8003BAF0(s32 arg0) {
    s32 *p = f_3D8F4_a(12, arg0, 1);
    s32 a, b, c, n;
    f_3F884_b(p, 12);
    a = D_1F800008_y;
    b = D_8006B244_y;
    c = D_8006B248_y;
    n = D_8006B258_y;
    D_8006B240_y = 0;
    D_1F800008_y = 0;
    D_8006B244_y = 0;
    D_8006B248_y = 0;
    p[0] = a;
    p[1] = b;
    p[2] = c;
    D_8006B258_y = n + 1;
    return p;
}

extern s32 D_1F800008_w asm("D_1F800008");
extern s32 D_8006B244_x asm("D_8006B244");
extern s32 D_8006B248_x asm("D_8006B248");
extern s32 D_8006B258_x asm("D_8006B258");
void f_3D504_b(void *) asm("func_8003D504");
void func_8003BB78(s32 *arg0) {
    D_1F800008_w = arg0[0];
    D_8006B244_x = arg0[1];
    D_8006B248_x = arg0[2];
    D_8006B258_x--;
    f_3D504_b(arg0);
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u32 unk10;
    void *unk14;
    u8 unk18[1];
} Unk8003BBC8;

void func_8003BBC8(Unk8003BBC8 *p) {
    u32 f;
    if (p->unk14 == NULL) {
        p->unk14 = p->unk18;
        p->unk10 |= 1;
        f = (p->unk10 >> 2) & 1;
        if (f) {
            if (!(p->unk10 & 1)) {
                func_8003B258((Unk8003B238 *)p);
            }
        } else if (p->unk10 & 1) {
            func_8003B238((Unk8003B238 *)p);
            if ((p->unk10 >> 10) & 1) {
                p->unk8 = 0;
                p->unkC = 1;
            }
        }
        p->unk10 = (p->unk10 & ~1) | f;
    }
}

extern u8 D_8006B30C;
extern u8 D_800B61EC[];

void func_8003BC80(u8 arg0) {
    s32 i;
    s32 *p;
    D_8006B30C = arg0;
    if (arg0 != 0) {
        i = 0;
        while ((p = (s32 *)func_80030934(i++)) != NULL) {
            func_80096178(*p, D_800B61EC);
        }
    } else {
        i = 0;
        while ((p = (s32 *)func_80030934(i++)) != NULL) {
            if (*(u8 **)(*p + 0x1F8) == D_800B61EC) {
                func_80096180(*p);
            }
        }
    }
}

void func_8003BD2C(void) {
}

extern u8 *D_1F800008_hBD34 asm("D_1F800008");
void func_80043B30_hBD34(void) asm("func_80043B30");
extern s32 func_80041F6C_hBD34(s32) asm("func_80041F6C");
u8 *func_8003BD34(u8 *a, s32 b) {
    u8 *e, *p;
    s32 k;
    s32 o = func_80041F6C_hBD34(b);
    if (D_1F800008_hBD34 == 0) {
        goto no;
    }
    if (a == 0) {
        e = D_1F800008_hBD34 + 4;
    } else {
        k = *(u16 *)(a - 0xC);
        if (k == 0) {
            goto no;
        }
        e = (u8 *)((k << 2) + (s32)D_1F800008_hBD34);
    }
    while (*(u16 *)e != 0) {
        if (*(s32 *)e < 0 && *(void **)(e + 4) == (void *)func_80043B30_hBD34) {
            p = e + 0xC;
            if (*(s32 *)(p + 0xC) == o) {
                return p;
            }
        }
        e = (u8 *)((*(u16 *)e << 2) + (s32)D_1F800008_hBD34);
    }
no:
    return 0;
}

extern u8 *D_1F800008_c asm("D_1F800008");
void *func_8003BE00(u8 *arg0, void *arg1) {
    u8 *e;
    if (D_1F800008_c == NULL) {
        return NULL;
    }
    if (arg0 == NULL) {
        e = D_1F800008_c + 4;
    } else {
        e = (u8 *)((*(u16 *)(arg0 - 0xC) << 2) + (s32)D_1F800008_c);
    }
    while (*(u16 *)e != 0) {
        if (*(s32 *)e < 0 && *(void **)(e + 4) == arg1) {
            return e + 0xC;
        }
        e = (u8 *)((*(u16 *)e << 2) + (s32)D_1F800008_c);
    }
    return NULL;
}

s16 func_8003BEA0(void *arg0) {
    return ((s16 *)func_80041F6C(arg0))[3];
}

typedef struct { u8 pad[8]; s16 h8; s16 hA; s16 hC; s16 hE; u32 b0 : 1; u32 b1 : 9; u32 b10 : 1; u32 rest : 21; } S3BEC4;
void f_3B238_e(void *) asm("func_8003B238");
void func_8003BEC4(S3BEC4 *arg0, s32 arg1) {
    if (arg1 != 0) {
        if (!arg0->b0) {
            f_3B258_d(arg0);
        }
    } else if (arg0->b0) {
        f_3B238_e(arg0);
        if (arg0->b10) {
            arg0->h8 = 0;
            arg0->hC = 1;
        }
    }
    arg0->b0 = arg1;
}

typedef struct { u8 pad[0x10]; u32 w10; } S3BF6C;
extern u8 *D_1F800008_z5 asm("D_1F800008");
void f_3B258_z5(void *) asm("func_8003B258");
void f_3C22C_z5(void *) asm("func_8003C22C");
void func_80043B30(void);
void func_8003BF6C(S3BF6C *arg0) {
    u8 *e;
    if (!(arg0->w10 & 1)) {
        f_3B258_z5(arg0);
    }
    arg0->w10 |= 1;
    if (D_1F800008_z5 == NULL) {
        return;
    }
again:
    e = D_1F800008_z5 + 4;
    if (*(u16 *)e == 0) {
        return;
    }
    do {
        if (*(s32 *)e < 0 && *(void **)(e + 4) == func_80043B30) {
            u8 *q = e + 0xC;
            if (*(void **)(q + 0xC) == arg0) {
                f_3C22C_z5(q);
                goto again;
            }
        }
        e = (u8 *)((*(u16 *)e << 2) + (s32)D_1F800008_z5);
    } while (*(u16 *)e != 0);
}

void func_8003C048(S3BF6C *arg0) {
    u8 *e;
    if (!(arg0->w10 & 1)) {
        f_3B258_z5(arg0);
    }
    arg0->w10 |= 1;
    if (D_1F800008_z5 == NULL) {
        return;
    }
again:
    e = D_1F800008_z5 + 4;
    if (*(u16 *)e == 0) {
        return;
    }
    do {
        if (*(s32 *)e < 0 && *(void **)(e + 4) == func_80043B30) {
            u8 *q = e + 0xC;
            if (*(void **)(q + 0xC) == arg0) {
                if (*(s16 *)(q + 0x7C) == 0) {
                    f_3C22C_z5(q);
                    goto again;
                }
                *(s16 *)(q + 0x7C) = 1;
            }
        }
        e = (u8 *)((*(u16 *)e << 2) + (s32)D_1F800008_z5);
    } while (*(u16 *)e != 0);
}

S3BF6C *f_41F6C_z2(void *) asm("func_80041F6C");
void func_8003C138(void *arg0) {
    S3BF6C *o = f_41F6C_z2(arg0);
    u8 *e;
    if (!(o->w10 & 1)) {
        f_3B258_z5(o);
    }
    o->w10 |= 1;
    if (D_1F800008_z5 == NULL) {
        return;
    }
again:
    e = D_1F800008_z5 + 4;
    if (*(u16 *)e == 0) {
        return;
    }
    do {
        if (*(s32 *)e < 0 && *(void **)(e + 4) == func_80043B30) {
            u8 *q = e + 0xC;
            if (*(void **)(q + 0xC) == o) {
                if (*(s16 *)(q + 0x7C) == 0) {
                    f_3C22C_z5(q);
                    goto again;
                }
                *(s16 *)(q + 0x7C) = 1;
            }
        }
        e = (u8 *)((*(u16 *)e << 2) + (s32)D_1F800008_z5);
    } while (*(u16 *)e != 0);
}

typedef struct {
    u8 pad0[8];
    u32 unk8;
} Unk8003C22C_1C;
typedef struct {
    u8 pad0[0x1C];
    Unk8003C22C_1C *unk1C;
    u8 pad20[0x5A];
    s16 unk7A;
    u8 pad7C[0xC];
    s32 unk88;
} Unk8003C22C;
extern u8 D_8006B479;
extern Unk8003C22C *D_800D9AE8;
extern Unk8003C22C *D_800D9AB8;

void func_8003C22C(Unk8003C22C *o) {
    if (o->unk88 < 0) {
        if (o->unk1C != NULL) {
            if (((u32)o->unk88 >> 30) & 1) {
                func_80095578(func_80041F6C(o->unk1C));
                func_800421E8(o->unk1C);
            } else if ((o->unk1C->unk8 & 0x3F) == 0x11) {
                func_80021C0C(o->unk7A);
            }
        }
        if (D_8006B479 == 1) {
            if (D_800D9AE8 == o) {
                D_800D9AE8 = NULL;
            }
            if (D_800D9AB8 == o) {
                D_800D9AB8 = NULL;
            }
        }
    }
    func_80033F20(o);
}

void f_SetBackColor_a(s32, s32, s32) asm("SetBackColor");
extern u8 D_8006B308_a[] asm("D_8006B308");
void func_8003C304(s32 arg0, s32 arg1, s32 arg2) {
    f_SetBackColor_a(arg0, arg1, arg2);
    D_8006B308_a[0] = arg0;
    D_8006B308_a[1] = arg1;
    D_8006B308_a[2] = arg2;
}

extern u8 *D_1F800014_z5 asm("D_1F800014");
extern s32 D_8006B420_z5[] asm("D_8006B420");
void f_11554_z5(void *) asm("func_80011554");
void f_11474_z5(void *, s32) asm("func_80011474");
void AddPrim_z5(void *, void *) asm("AddPrim");
void f_3CCF8_z5(void *, s32) asm("func_8003CCF8");
void func_8003C354(u8 *arg0, s32 arg1, void *arg2) {
    u8 *p = D_1F800014_z5;
    D_1F800014_z5 = p + 0x18;
    f_11554_z5(p);
    if (arg1 != 0) {
        f_11474_z5(p, 1);
        arg1--;
    }
    p[4] = arg0[0];
    p[5] = arg0[1];
    p[6] = arg0[2];
    *(s16 *)(p + 0x8) = 0;
    *(s16 *)(p + 0xA) = 0;
    *(s16 *)(p + 0xC) = 0x160;
    *(s16 *)(p + 0xE) = 0;
    *(s16 *)(p + 0x10) = 0;
    *(s16 *)(p + 0x12) = 0x110;
    *(s16 *)(p + 0x14) = 0x160;
    *(s16 *)(p + 0x16) = 0x110;
    AddPrim_z5(arg2, p);
    f_3CCF8_z5(arg2, D_8006B420_z5[arg1]);
}

typedef struct { u32 next : 16; u32 prev : 15; u32 used : 1; void *fn; s32 pad; u8 o[1]; } Bk_hC42C;
typedef struct { u8 p[0xC]; void *wC; u8 p1[0x80]; void *w90; } Ob_hC42C;
extern u8 *D_1F800008_hC42C asm("D_1F800008");
extern u8 func_80043B30_hC42C[] asm("func_80043B30");
/* Clear the links to a in every object of this kind. */
void func_8003C42C(void *a) {
    u8 *h = D_1F800008_hC42C;
    Bk_hC42C *b;

    if (h != 0) {
        for (b = (Bk_hC42C *)(h + 4); b->next != 0; b = (Bk_hC42C *)(b->next * 4 + (s32)D_1F800008_hC42C)) {
            if (b->used && b->fn == func_80043B30_hC42C) {
                Ob_hC42C *o = (Ob_hC42C *)b->o;

                if (o->w90 == a) {
                    o->w90 = 0;
                }
            }
        }
    }
}

s32 f_3B9A8_a() asm("func_8003B9A8");
s32 f_4A26C_a() asm("func_8004A26C");
s32 f_33B70_a() asm("func_80033B70");
s32 f_4A5E4_a() asm("func_8004A5E4");
s32 f_4A6D0_a() asm("func_8004A6D0");
void func_8003C4B8(u8 *arg0) {
    s32 a;
    s32 b;
    u8 *p = arg0;
    if (f_3B9A8_a(arg0) & 0xFF) {
        f_4A26C_a(*(s16 *)(arg0 + 0x7A));
    }
    f_33B70_a(p, &a, &b);
    f_4A5E4_a(0, *(s16 *)(p + 0x7A), b);
    f_4A6D0_a(0, *(s16 *)(p + 0x7A), a);
}

u8 f_37E68_z3(void *) asm("func_80037E68");
u8 *f_41F6C_z3b(void *) asm("func_80041F6C");
void f_A3E3C_z3(void *, s32) asm("func_800A3E3C");
extern s32 D_8007EE0C_z3 asm("D_8007EE0C");
void func_8003C52C(u8 *arg0) {
    u8 r;
    u8 *a;
    u8 *o;
    r = f_37E68_z3(arg0);
    a = arg0;
    o = f_41F6C_z3b(*(void **)(a + 0x1C));
    if (r == 0) {
        *(u16 *)(o + 0x1C) = *(u16 *)(a + 0x7E);
        if (*(u32 *)(a + 0x88) & 7) {
            *(u16 *)(o + 0x12) |= 2;
            *(u16 *)(o + 0x18) |= 0x62;
            *(u16 *)(o + 0x18) |= ((a[0x88] & 7) - 1) << 5;
        } else {
            *(u16 *)(o + 0x12) &= ~2;
            *(u16 *)(o + 0x18) &= ~2;
        }
        if ((*(u32 *)(a + 0x88) >> 12) & 1) {
            *(u16 *)(o + 0x12) |= 0x8000;
        } else {
            *(u16 *)(o + 0x12) &= 0x7FFF;
        }
        *(s32 *)(o + 0x14) = *(s32 *)(a + 0x74);
        f_A3E3C_z3(o, D_8007EE0C_z3);
    }
}

typedef struct B8003C630 {
    s32 w;
    void *fn;
    s32 pad8;
} B8003C630;
extern u8 *SPAD_BASE asm("D_1F800008");
void *f_33D80_g(s32, s32) asm("func_80033D80");
void f_3C22C_g(void *) asm("func_8003C22C");
void f_43B30_g(void) asm("func_80043B30");
void L8003F63C_g(void) asm(".L8003F63C");
void *func_8003C630(s32 size, s32 owner) {
    void *r;
    B8003C630 *b;
    u8 *p;
outer:
    for (;;) {
        r = f_33D80_g(size, owner);
        if (r != NULL) {
            return r;
        }
        b = (B8003C630 *)(SPAD_BASE + 4);
        while (*(u16 *)b != 0) {
            if (b->w < 0) {
                p = (u8 *)(b + 1);
                if (b->fn == (void *)f_43B30_g && *(s16 *)(p + 0x7C) != 0) {
                    f_3C22C_g(p);
                    goto outer;
                }
            }
            b = (B8003C630 *)((*(u16 *)b << 2) + (u32)SPAD_BASE);
        }
        L8003F63C_g();
    }
}

typedef struct { u8 pad[0xA]; s16 hA; s16 hC; s16 hE; u32 b0 : 3; u32 b3 : 6; u32 rest : 23; } S3C714;
void f_34024_z7(void *) asm("func_80034024");
s32 rand_z7(void) asm("rand");
void func_8003C714(S3C714 *arg0) {
    if (--arg0->hC == -1) {
        s32 i;
        for (i = 0; i <= arg0->hE; i++) {
            f_34024_z7(arg0);
        }
        arg0->hC = arg0->hA;
        if (arg0->b3 != 0) {
            arg0->hC += (rand_z7() % arg0->b3) * 2;
        }
    }
}

void func_80043B30();
void func_8003C7D0(s32 *arg0) {
    func_8003B134(arg0, (s32)func_80043B30);
}

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR_8003C7F4;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_8003C7F4;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX_8003C7F4;
typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x14];
    MATRIX_8003C7F4 unk30;
    u8 pad50[0x38];
    u32 unk88;
} Unk8003C7F4;

void func_8003C7F4(Unk8003C7F4 *o) {
    VECTOR_8003C7F4 v;
    VECTOR_8003C7F4 sq;
    SVECTOR_8003C7F4 rot;
    MATRIX_8003C7F4 m;
    s32 len;
    v.vx = o->unk10 >> 8;
    v.vy = o->unk14 >> 8;
    v.vz = o->unk18 >> 8;
    Square0(&v, &sq);
    len = SquareRoot0(sq.vx + sq.vz);
    rot.vx = 0;
    rot.vy = -func_80027684(v.vz, v.vx);
    if ((o->unk88 >> 13) & 2) {
        rot.vz = 0;
    } else {
        rot.vz = func_80027684(v.vy, len);
    }
    RotMatrix(&rot, &m);
    MulMatrix0(&m, &o->unk30, &o->unk30);
}

s32 func_80025044(s32);
s32 func_8003C8CC(s16 *arg0, u16 *arg1) {
    s32 ret = 0;
    if (arg0[1] != 0) {
        ret = func_80025044((arg1[4] & 0xFFF) * arg0[1] + arg0[2]) * arg0[0] * 16;
    }
    return ret;
}

typedef struct { s32 t; s32 arg; void (*fn)(s32); } T3C930;
extern s16 D_1F800010_h asm("D_1F800010");
void f_33F20_d(void *) asm("func_80033F20");
void func_8003C930(T3C930 *arg0) {
    arg0->t -= D_1F800010_h;
    if (arg0->t < 0) {
        arg0->fn(arg0->arg);
        f_33F20_d(arg0);
    }
}

void SetFogNearFar(s32, s32, s32);
extern s16 D_8007EDE8;
extern s16 D_8007EDE2;
void func_8003C988(s32 arg0, s32 arg1, s32 arg2) {
    SetFogNearFar(arg0, arg1, arg2);
    D_8007EDE8 = arg0;
    D_8007EDE2 = arg1;
}

void f_SetFarColor_a(s32, s32, s32) asm("SetFarColor");
extern u8 D_8007EDE4_a[] asm("D_8007EDE4");
void func_8003C9C8(s32 arg0, s32 arg1, s32 arg2) {
    f_SetFarColor_a(arg0, arg1, arg2);
    D_8007EDE4_a[0] = arg0;
    D_8007EDE4_a[1] = arg1;
    D_8007EDE4_a[2] = arg2;
}

