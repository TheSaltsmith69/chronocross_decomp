#include "common.h"

/* near-twin of func_801EE2F4 (0 immediates changed) */
s32 func_80041F0C_n6_b708(s32, s32) asm("func_80041F0C");
void func_80041F6C_n6_b708(s32) asm("func_80041F6C");
extern s32 D_8006EB1C_b708 asm("D_8006EB1C");
extern u8 D_801F4D9C_n6_1F279C_b708[] asm("D_801F279C");
/* Read a little-endian word from the table at byte offset `ofs`, open it with mode 3,
 * remember the handle and start it. */
void func_801EADE0(u8 ofs) {
    s32 h;

    h = func_80041F0C_n6_b708(3, D_801F4D9C_n6_1F279C_b708[ofs] + (D_801F4D9C_n6_1F279C_b708[ofs + 1] << 8)
                                + (D_801F4D9C_n6_1F279C_b708[ofs + 2] << 16) + (D_801F4D9C_n6_1F279C_b708[ofs + 3] << 24));
    D_8006EB1C_b708 = h;
    func_80041F6C_n6_b708(h);
}

s32 func_80042928_b49(s16, s16, s32, s32, s32, s32, s32) asm("func_80042928");
extern s32 D_8006EB1C_b49 asm("D_8006EB1C");
extern s32 D_80086FB4_b49 asm("D_80086FB4");

void func_801EAE50(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80042928_b49(arg0, arg1, D_8006EB1C_b49, arg2, D_80086FB4_b49 + 0x70, arg3, arg4);
}

s32 func_80042928_b50(s16, s16, s32, s32, s32, s32, s32) asm("func_80042928");
extern s32 D_8006EB1C_b50 asm("D_8006EB1C");
extern s32 D_80086FB4_b50 asm("D_80086FB4");

void func_801EAEA8(s16 arg0, s16 arg1, s32 arg2) {
    func_80042928_b50(arg0, arg1, D_8006EB1C_b50, arg2, D_80086FB4_b50 + 0x70, 0, 0x80808080);
}

extern s32 D_801F2730_b4 asm("D_801F2730");
s32 func_801EAF00(s32 arg0, s32 arg1)
{
  s32 temp;
  s32 *__base_D_801F2730;
  s32 *temp2;
  __base_D_801F2730 = &D_801F2730_b4;
  temp2 = (void *) ((arg1 & 0xFF) * 2);
  temp2 = (void *) (((char *) temp2) + ((s32) __base_D_801F2730));
  temp = (*temp2) & (arg0 & 0xFFFFu);
  return temp;
}

extern u8 D_801F4FD8_hmAF20[] asm("D_801F4FD8");
void func_801EAF20(u32 a0) { u32 d = 100000000; s32 i; for (i = 0; i < 9; i++) { D_801F4FD8_hmAF20[i] = a0 / d; a0 %= d; d /= 10; } for (i = 1; i < 9; i++) { if (D_801F4FD8_hmAF20[i] != 0) { if (D_801F4FD8_hmAF20[i - 1] == 0) D_801F4FD8_hmAF20[i - 1] = 0xFF; return; } D_801F4FD8_hmAF20[i - 1] = 0xFF; } }

u32 func_801EAFD0(u32 *p) {
    u32 n = p[0];
    u32 i;
    for (i = 0; i < n; i++) {
        p[i + 1] = (u32)p + p[i + 1];
    }
    return n;
}

extern u8 D_8006EB5D_hB008 asm("D_8006EB5D");
extern u8 D_801F2726_hB008 asm("D_801F2726");
extern u8 D_8006EBC1_hB008 asm("D_8006EBC1");
extern u16 D_8006EBBE_hB008 asm("D_8006EBBE");
extern void func_8004A18C_hB008() asm("func_8004A18C");
void func_801EB008(u16 a0) {
    u8 r = 1;
    if (!(D_8006EB5D_hB008 & 1) && D_801F2726_hB008 != 0) {
        if (D_8006EBBE_hB008 == 0x1D8) {
            r = D_8006EBC1_hB008 == 2;
        }
        if (D_8006EBBE_hB008 == 0x1DD) {
            r = 0;
        }
        if (r) {
            func_8004A18C_hB008(a0, 1, 0x80, 0x7F);
        }
    }
}

extern u8 D_8006EBC1_hB09C asm("D_8006EBC1");
extern u16 D_8007E9EA_hB09C asm("D_8007E9EA");
extern u16 D_8006EBBE_hB09C asm("D_8006EBBE");
extern u8 D_801F2998_hB09C[] asm("D_801F2998");
extern s32 PadChkVsync_hB09C() asm("PadChkVsync");
extern u8 D_8006B3F4_hB09C asm("D_8006B3F4");
extern u8 D_801F27D8_hB09C asm("D_801F27D8");
extern u8 D_801F27E0_hB09C asm("D_801F27E0");
void func_801EB09C(void) {
    s32 i;
    s32 pad = D_8007E9EA_hB09C;

    if (D_8006EBC1_hB09C == 1 || D_8006EBC1_hB09C == 3 || D_8006EBC1_hB09C == 4 || D_8006EBBE_hB09C == 0x1DD) {
        D_801F2998_hB09C[0] = 5;
        return;
    }
    if (PadChkVsync_hB09C() != 0) {
        for (i = 0; i < 2; i++) {
            D_801F2998_hB09C[i] = 0;
            if (pad & 0x1000) {
                D_801F2998_hB09C[i] = 4;
            } else if (pad & 0x4000) {
                D_801F2998_hB09C[i] = 2;
            } else if (pad & 0x20) {
                D_801F2998_hB09C[i] = 5;
            } else if (pad & 0x40) {
                D_801F2998_hB09C[i] = 6;
            } else if (pad & 0x10) {
                D_801F2998_hB09C[i] = 8;
            } else if (pad & 0x80) {
                D_801F2998_hB09C[i] = 7;
            } else if (pad & 0x800) {
                D_801F2998_hB09C[i] = 0xF;
            } else if (pad & 0x100) {
                D_801F2998_hB09C[i] = 0x10;
            } else if (pad & 0x200) {
                if (D_8006B3F4_hB09C != 0) {
                    D_801F2998_hB09C[i] = 0xE;
                } else {
                    D_801F2998_hB09C[i] = 5;
                }
            } else if (pad & 0x400) {
                if (D_8006B3F4_hB09C != 0) {
                    D_801F2998_hB09C[i] = 0xD;
                } else {
                    D_801F2998_hB09C[i] = 6;
                }
            }
        }
    } else {
        u8 *p;

        i = 1;
        p = D_801F2998_hB09C + i;
        for (; i >= 0; i--) {
            *p-- = 0;
        }
    }
    if (D_801F27D8_hB09C == D_801F2998_hB09C[0]) {
        if (--D_801F27E0_hB09C == 0) {
            D_801F27E0_hB09C = 0x10;
            D_801F27D8_hB09C = 0;
        } else {
            D_801F2998_hB09C[0] = 0;
        }
    } else {
        D_801F27D8_hB09C = D_801F2998_hB09C[0];
        D_801F27E0_hB09C = 0x10;
    }
}

extern u8 D_8005783C_r[] asm("D_8005783C");
u8 *func_801EB29C(s32 arg0, s32 arg1) { u8 *base = D_8005783C_r; u8 *t = base + ((s32 *)base)[arg0 + 1]; return t + ((u16 *)t)[arg1]; }

s32 func_8003D8F4_hB2C8(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_hB2C8(s32) asm("func_8003D504");
extern u8 *D_800723E0_hB2C8 asm("D_800723E0");
void func_801EB2C8(s32 a0, s32 a1, u16 *a2) {
    u8 *buf;
    u8 *p;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    k = a0 * 11;
    buf = (u8 *)func_8003D8F4_hB2C8(0x100, 0, 3);
    p = buf;
    s = (u16 *)(D_800723E0_hB2C8 + k * 2);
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
    func_8003D504_hB2C8(buf);
}

typedef struct { s16 x, y, w, h; } Rc_hB414;
typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x40A]; } Un_hB414;
extern u8 func_801EB414_hB414(s32, u16 *, u16 *, s32, u8, u16 *, u8, u16 *, u16 *) asm("func_801EB414");
extern u8 *D_801F502C_hB414 asm("D_801F502C");
extern u8 *func_801EB29C_hB414() asm("func_801EB29C");
extern u8 D_801F4FD0_hB414[] asm("D_801F4FD0");
extern u8 D_800719B0_hB414[][16] asm("D_800719B0");
extern Un_hB414 D_801F29A8_hB414[] asm("D_801F29A8");
extern u16 D_8006EBBE_hB414 asm("D_8006EBBE");
extern u8 D_8006400C_hB414[] asm("D_8006400C");
extern u8 D_80072580_hB414[] asm("D_80072580");
extern void func_801EB2C8_hB414(s32, s32, u16 *) asm("func_801EB2C8");
extern void LoadImage_hB414(Rc_hB414 *, u16 *) asm("LoadImage");
u8 func_801EB414_hB414(s32 a, u16 *p0, u16 *p1, s32 slot, u8 flag, u16 *p2, u8 mode, u16 *p3, u16 *p4) {
    Rc_hB414 r;
    u8 buf[0x18];
    s32 i, j, n, m, c;
    s32 w = 0;
    u8 *s;
    u8 ok, f, k;
    u8 *q;

    switch (mode) {
    case 0:
        n = 5;
        s = D_801F502C_hB414 + a * 8;
        s = D_801F502C_hB414 + *(u16 *)s;
        k = 0;
        break;
    case 1:
    case 4:
        n = 3;
        s = func_801EB29C_hB414(4, a);
        k = 1;
        if (mode == 4) {
            k = 3;
        }
        break;
    case 2:
        n = 5;
        s = func_801EB29C_hB414(0, a);
        k = 1;
        break;
    case 3:
        n = 2;
        s = D_800719B0_hB414[D_801F4FD0_hB414[a]];
        for (m = 0, q = s; m < 12; q++) {
            buf[m++] = *q;
        }
        if (D_801F29A8_hB414[a].b2D == 0x31 || D_801F29A8_hB414[a].b2D == 0x33) {
            s = func_801EB29C_hB414(1, 0x31);
        }
        if (D_8006EBBE_hB414 == 0x186 && D_801F4FD0_hB414[a] == 1) {
            for (j = 0; j < 12; j++) {
                buf[j] = D_8006400C_hB414[j];
            }
            s = buf;
        }
        k = 2;
        break;
    }
    f = flag ^ 1;
    for (i = 0; i < n; i++) {
        j = 0;
        ok = 1;
        while (ok && j < 4) {
            if (*s >= 0x20) {
                c = *s - 0x20;
                w += D_80072580_hB414[c];
                s++;
                switch (i) {
                case 0:
                    func_801EB2C8_hB414(c, j, p0);
                    break;
                case 1:
                    func_801EB2C8_hB414(c, j, p1);
                    break;
                case 2:
                    func_801EB2C8_hB414(c, j, p2);
                    break;
                case 3:
                    func_801EB2C8_hB414(c, j, p3);
                    break;
                case 4:
                    func_801EB2C8_hB414(c, j, p4);
                    break;
                }
                j++;
            } else {
                ok = 0;
            }
        }
        r.w = 4;
        r.h = 12;
        r.x = k * 64 + (s32)((u32)(i * 4) + 0x200u) + f * 32 + slot / 20 * 32; /* FAKE: the unsigned cast fixes the order of the adds */
        r.y = slot % 20 * 12 + 0x100;
        switch (i) {
        case 0:
            LoadImage_hB414(&r, p0);
            break;
        case 1:
            LoadImage_hB414(&r, p1);
            break;
        case 2:
            LoadImage_hB414(&r, p2);
            break;
        case 3:
            LoadImage_hB414(&r, p3);
            break;
        case 4:
            LoadImage_hB414(&r, p4);
            break;
        }
    }
    return w;
}

void func_801EB414_hmB7EC(s32, s32, s32, s32, u8, s32, u8, s32, s32) asm("func_801EB414");
void func_801EB7EC(s32 a0, s32 a1, s32 a2, s32 a3, u8 a4, s32 a5, u8 a6) { func_801EB414_hmB7EC(a0, a1, a2, a3, a4, a5, a6, 0, 0); }

void func_801EB414_hmB82C(s32, s32, s32, s32, u8, s32, u8, s32, s32) asm("func_801EB414");
void func_801EB82C(s32 a0, s32 a1, s32 a2, s32 a3, u8 a4, s32 a5, u8 a6, s32 a7, s32 a8) { func_801EB414_hmB82C(a0, a1, a2, a3, a4, a5, a6, a7, a8); }

typedef struct { u8 p[0x2D]; u8 b2D; u8 p1[0x40A]; } Un_hB874;
typedef struct { u8 p[3]; u8 b3, r, g, b, b7; s16 x, y; u8 u, v; u16 clut; s16 w, h; } Sp_hB874;
typedef struct { u8 p[3]; u8 b3; u32 w4; } Dr_hB874;
extern u16 func_801EB874_hB874(s16, s16, u8, u8, u8) asm("func_801EB874");
extern u8 *D_801F502C_hB874 asm("D_801F502C");
extern u8 *func_801EB29C_hB874() asm("func_801EB29C");
extern Un_hB874 D_801F29A8_hB874[] asm("D_801F29A8");
extern u8 D_801F4FD0_hB874[] asm("D_801F4FD0");
extern u8 D_800719B0_hB874[][16] asm("D_800719B0");
extern u8 *D_1F800014_hB874 asm("D_1F800014");
extern u16 GetClut_hB874(s32, s32) asm("GetClut");
extern u16 GetTPage_hB874(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_hB874(s32, void *) asm("AddPrim");
extern s32 D_80086FB4_hB874 asm("D_80086FB4");
extern void memmove_hB874(void *, void *, s32) asm("memmove");
extern u8 D_80072580_hB874[] asm("D_80072580");
u16 func_801EB874_hB874(s16 x, s16 y, u8 a, u8 b, u8 c) {
    u8 *s;
    s32 n, i, w;
    s32 t = a;
    Sp_hB874 *p, *q;
    Dr_hB874 *d;

    switch (b) {
    case 0:
        n = 20;
        s = D_801F502C_hB874 + a * 8;
        s = D_801F502C_hB874 + *(u16 *)s;
        break;
    case 3:
        n = 12;
        s = func_801EB29C_hB874(4, c);
        break;
    case 1:
        n = 20;
        s = func_801EB29C_hB874(0, c);
        break;
    case 4:
        n = 12;
        s = func_801EB29C_hB874(4, c);
        b = 1;
        break;
    case 2:
        n = 6;
        if (D_801F29A8_hB874[c].b2D == 0x31 || D_801F29A8_hB874[a].b2D == 0x33) {
            s = func_801EB29C_hB874(1, 0x31);
        } else {
            s = D_800719B0_hB874[D_801F4FD0_hB874[c]];
        }
        break;
    }
    for (i = 0, w = 0; i < n; i++, s++) {
        p = (Sp_hB874 *)D_1F800014_hB874;
        D_1F800014_hB874 += 0x14;
        p->b3 = 4;
        p->b7 = 0x64;
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
        p->x = x + w;
        p->y = y;
        p->w = 12;
        p->h = 12;
        p->u = i / 4 * 16 + t / 20 * 0x80;
        p->v = t % 20 * 12;
        p->clut = GetClut_hB874(i % 4 * 16 + 0x100, 0xFF);
        AddPrim_hB874(D_80086FB4_hB874 + 0x70, p);
        q = (Sp_hB874 *)D_1F800014_hB874;
        D_1F800014_hB874 += 0x14;
        memmove_hB874(q, p, 0x14);
        q->x = x + w + 1;
        q->y = y + 1;
        q->clut = GetClut_hB874(i % 4 * 16 + 0x140, 0xFF);
        AddPrim_hB874(D_80086FB4_hB874 + 0x70, q);
        if (*s != 0) {
            w += D_80072580_hB874[*s - 0x20];
        }
    }
    d = (Dr_hB874 *)D_1F800014_hB874;
    D_1F800014_hB874 += 8;
    d->b3 = 1;
    d->w4 = (GetTPage_hB874(0, 0, b * 64 + 0x200, 0x100) & 0x9FF) | 0xE1000000;
    AddPrim_hB874(D_80086FB4_hB874 + 0x70, d);
    return w;
}

extern void func_801EBBE4_hBBE4(void) asm("func_801EBBE4");
extern s32 D_801F5248_hBBE4[] asm("D_801F5248");
extern s32 D_801F52E8_hBBE4[] asm("D_801F52E8");
extern s32 D_801F5388_hBBE4[] asm("D_801F5388");
extern s32 D_801F5428_hBBE4[] asm("D_801F5428");
extern s32 D_801F54C8_hBBE4[] asm("D_801F54C8");
extern u8 D_801F5E90_hBBE4[] asm("D_801F5E90");
extern s32 func_8003D8F4_hBBE4(s32, s32, s32) asm("func_8003D8F4");
extern void bzero_hBBE4(s32, s32) asm("bzero");
extern void func_801EB82C_hBBE4(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_801EB82C");
extern void DrawSync_hBBE4(s32) asm("DrawSync");
extern void func_8003D504_hBBE4(s32) asm("func_8003D504");
extern s32 func_801EB7EC_hBBE4(s32, s32, s32, s32, s32, s32, s32) asm("func_801EB7EC");
void func_801EBBE4_hBBE4(void) {
    s32 i;

    for (i = 0; i < 38; i++) {
        D_801F5248_hBBE4[i] = func_8003D8F4_hBBE4(0x100, 0, 3);
        D_801F52E8_hBBE4[i] = func_8003D8F4_hBBE4(0x100, 0, 3);
        D_801F5388_hBBE4[i] = func_8003D8F4_hBBE4(0x100, 0, 3);
        D_801F5428_hBBE4[i] = func_8003D8F4_hBBE4(0x100, 0, 3);
        D_801F54C8_hBBE4[i] = func_8003D8F4_hBBE4(0x100, 0, 3);
        bzero_hBBE4(D_801F5248_hBBE4[i], 0x100);
        bzero_hBBE4(D_801F52E8_hBBE4[i], 0x100);
        bzero_hBBE4(D_801F5388_hBBE4[i], 0x100);
        bzero_hBBE4(D_801F5428_hBBE4[i], 0x100);
        bzero_hBBE4(D_801F54C8_hBBE4[i], 0x100);
        func_801EB82C_hBBE4(i, D_801F5248_hBBE4[i], D_801F52E8_hBBE4[i], i, 1, D_801F5388_hBBE4[i], 0, D_801F5428_hBBE4[i], D_801F54C8_hBBE4[i]);
    }
    DrawSync_hBBE4(0);
    for (i = 0; i < 38; i++) {
        func_8003D504_hBBE4(D_801F5248_hBBE4[i]);
        func_8003D504_hBBE4(D_801F52E8_hBBE4[i]);
        func_8003D504_hBBE4(D_801F5388_hBBE4[i]);
        func_8003D504_hBBE4(D_801F5428_hBBE4[i]);
        func_8003D504_hBBE4(D_801F54C8_hBBE4[i]);
    }
    for (i = 0; i < 3; i++) {
        D_801F5248_hBBE4[i] = func_8003D8F4_hBBE4(0x100, 0, 3);
        D_801F52E8_hBBE4[i] = func_8003D8F4_hBBE4(0x100, 0, 3);
        bzero_hBBE4(D_801F5248_hBBE4[i], 0x100);
        bzero_hBBE4(D_801F52E8_hBBE4[i], 0x100);
        D_801F5E90_hBBE4[i] = func_801EB7EC_hBBE4(i, D_801F5248_hBBE4[i], D_801F52E8_hBBE4[i], i, 1, D_801F5388_hBBE4[i], 3);
    }
    DrawSync_hBBE4(0);
    for (i = 0; i < 3; i++) {
        func_8003D504_hBBE4(D_801F5248_hBBE4[i]);
        func_8003D504_hBBE4(D_801F52E8_hBBE4[i]);
    }
}

extern u8 *D_80086FB4_hmBED4 asm("D_80086FB4"); extern u8 D_8007EE88_hmBED4[] asm("D_8007EE88"); extern s32 D_801F299C_hmBED4 asm("D_801F299C"); extern u8 D_8006EB78_hmBED4[] asm("D_8006EB78"); extern u8 *D_8007EE0C_hmBED4 asm("D_8007EE0C"); extern u8 *D_8007EDFC_hmBED4 asm("D_8007EDFC");
void ClearOTagR_hmBED4(u8 *, s32) asm("ClearOTagR"); void func_8003CC2C_hmBED4(s32) asm("func_8003CC2C"); void func_80032FAC_hmBED4(u8 *) asm("func_80032FAC"); void func_800307F8_hmBED4(u8 *) asm("func_800307F8"); void func_8003E444_hmBED4(void) asm("func_8003E444"); void func_801EB09C_hmBED4(s32) asm("func_801EB09C");
void func_801EBED4(void) { D_80086FB4_hmBED4 = (D_80086FB4_hmBED4 == D_8007EE88_hmBED4) ? D_8007EE88_hmBED4 + 0x4090 : D_8007EE88_hmBED4; ClearOTagR_hmBED4(D_80086FB4_hmBED4 + 0x70, 0x1000); ClearOTagR_hmBED4(D_80086FB4_hmBED4 + 0x4070, 8); D_801F299C_hmBED4 = D_801F299C_hmBED4 == 0; func_8003CC2C_hmBED4(D_801F299C_hmBED4); func_80032FAC_hmBED4(D_8006EB78_hmBED4); D_8007EE0C_hmBED4 = D_80086FB4_hmBED4 + 0x70; D_8007EDFC_hmBED4 = D_80086FB4_hmBED4 + 0x70; func_800307F8_hmBED4(D_80086FB4_hmBED4 + 0x78); D_8007EDFC_hmBED4 = D_80086FB4_hmBED4 + 0x4070; func_800307F8_hmBED4(D_80086FB4_hmBED4 + 0x4078); func_8003E444_hmBED4(); func_801EB09C_hmBED4(0); }

s32 DrawOTag_b51(s32) asm("DrawOTag");
s32 DrawSync_b51(s32) asm("DrawSync");
s32 PutDispEnv_b51(s32) asm("PutDispEnv");
s32 PutDrawEnv_b51(s32) asm("PutDrawEnv");
s16 VSync_b51(s32) asm("VSync");
extern s16 D_8007EDF8_b51 asm("D_8007EDF8");
extern s16 D_8007EDFA_b51 asm("D_8007EDFA");
extern s32 D_80086FB4_b51 asm("D_80086FB4");

void func_801EBF9C(void) {
    s16 temp_s0;
    s16 temp_v0;

    temp_s0 = VSync_b51(1);
    DrawSync_b51(0);
    temp_v0 = VSync_b51(1);
    D_8007EDF8_b51 = temp_s0;
    D_8007EDFA_b51 = temp_v0;
    VSync_b51(0);
    PutDispEnv_b51(D_80086FB4_b51 + 0x5C);
    PutDrawEnv_b51(D_80086FB4_b51);
    DrawOTag_b51(D_80086FB4_b51 + 0x406C);
    DrawOTag_b51(D_80086FB4_b51 + 0x408C);
}

typedef struct { s16 x, y, w, h; } RC020;
extern s32 D_8007ED6C_hmC020 asm("D_8007ED6C"); extern u8 D_801F2998_hmC020 asm("D_801F2998");
void ClearImage_hmC020(RC020 *, s32, s32, s32) asm("ClearImage"); void func_801EBED4_hmC020(void) asm("func_801EBED4"); void func_801EBF9C_hmC020(void) asm("func_801EBF9C"); void SetRotMatrix_hmC020(s32) asm("SetRotMatrix"); void SetTransMatrix_hmC020(s32) asm("SetTransMatrix");
void func_801EC020(void) { RC020 r; r.x = 0; r.y = 0; r.w = 0x80; r.h = 0x100; ClearImage_hmC020(&r, 0xFF, 0, 0); D_801F2998_hmC020 = 0; do { func_801EBED4_hmC020(); SetRotMatrix_hmC020(D_8007ED6C_hmC020); SetTransMatrix_hmC020(D_8007ED6C_hmC020); func_801EBF9C_hmC020(); } while (D_801F2998_hmC020 != 5); }

typedef struct { s32 w0[0x21]; s16 h84[0x40]; } Rs_hC0C4;
typedef struct { u8 p[0xB8]; s16 hB8; u8 q[0x104]; u8 b1BE; u8 r[0x279]; } Un_hC0C4;
typedef struct { u8 p[0x2310]; s16 h2310[0x200]; } Sv_hC0C4;
typedef struct { u8 p[0x28]; u8 b28, b29; } Wk_hC0C4;
typedef struct { u8 p[0x38]; s16 h38[8]; } Gr_hC0C4;
typedef struct { s32 p[3]; s32 wC, w10; s32 q[15]; s32 w50, w54; } Fx_hC0C4;
typedef struct { u8 p[0x80]; u32 w80; } Hd_hC0C4;
extern s32 func_8009561C_hC0C4(s32) asm("func_8009561C");
extern void func_80095578_hC0C4(s32) asm("func_80095578");
extern void func_80040928_hC0C4(s32) asm("func_80040928");
extern void func_8003D504_hC0C4(s32) asm("func_8003D504");
extern void *memmove_hC0C4(void *, void *, u32) asm("memmove");
extern void func_800C3D98_hC0C4(void) asm("func_800C3D98");
extern void func_800C3E60_hC0C4(void) asm("func_800C3E60");
extern u16 func_801EAF00_hC0C4(u16, u8) asm("func_801EAF00");
extern void func_80041C0C_hC0C4(s32) asm("func_80041C0C");
extern void func_8003B2E8_hC0C4(void) asm("func_8003B2E8");
extern void func_8003CCB0_hC0C4(void) asm("func_8003CCB0");
extern void func_80098720_hC0C4(void) asm("func_80098720");
extern void SetRotMatrix_hC0C4(s32) asm("SetRotMatrix");
extern void SetTransMatrix_hC0C4(s32) asm("SetTransMatrix");
extern struct { u8 v; } D_8006EB5D_hC0C4 asm("D_8006EB5D");
extern Sv_hC0C4 D_8006EBC8_hC0C4 asm("D_8006EBC8");
extern Rs_hC0C4 *D_800DDB30_hC0C4 asm("D_800DDB30");
extern u8 D_800DA612_hC0C4[] asm("D_800DA612");
extern s32 D_800723B4_hC0C4 asm("D_800723B4");
extern s32 D_800723BC_hC0C4 asm("D_800723BC");
extern s32 D_800723C4_hC0C4 asm("D_800723C4");
extern s32 D_800723CC_hC0C4 asm("D_800723CC");
extern s32 D_800723D4_hC0C4 asm("D_800723D4");
extern s32 D_800723DC_hC0C4 asm("D_800723DC");
extern s32 D_800723E8_hC0C4 asm("D_800723E8");
extern s32 D_800723EC_hC0C4 asm("D_800723EC");
extern s32 D_800723F0_hC0C4 asm("D_800723F0");
extern Un_hC0C4 D_800DB078_hC0C4[] asm("D_800DB078");
extern Un_hC0C4 D_801F29A8_hC0C4[] asm("D_801F29A8");
extern s32 D_800DA6D8_hC0C4[] asm("D_800DA6D8");
extern u16 D_8006EBBE_hC0C4 asm("D_8006EBBE");
extern s32 D_8006EBA0_hC0C4 asm("D_8006EBA0");
extern s32 D_8006EBA4_hC0C4 asm("D_8006EBA4");
extern s32 D_8006EBA8_hC0C4 asm("D_8006EBA8");
extern s32 D_8006EBAC_hC0C4 asm("D_8006EBAC");
extern s32 D_8006EBB8_hC0C4 asm("D_8006EBB8");
extern Wk_hC0C4 D_800DA980_hC0C4 asm("D_800DA980");
extern s32 D_801F5E98_hC0C4 asm("D_801F5E98");
extern u8 D_801F28A8_hC0C4[] asm("D_801F28A8");
extern u8 D_800DAD08_hC0C4[] asm("D_800DAD08");
extern u8 D_801F4FD0_hC0C4[] asm("D_801F4FD0");
extern u8 D_801F5018_hC0C4[] asm("D_801F5018");
extern u8 D_801F501C_hC0C4[] asm("D_801F501C");
extern u8 D_801F5014_hC0C4[] asm("D_801F5014");
extern s16 D_801F4FE8_hC0C4[] asm("D_801F4FE8");
extern s16 D_801F5568_hC0C4[] asm("D_801F5568");
extern s16 D_801F57C8_hC0C4[] asm("D_801F57C8");
extern s16 D_801F5A28_hC0C4[] asm("D_801F5A28");
extern s16 D_801F5B58_hC0C4[] asm("D_801F5B58");
extern s16 D_801F5C88_hC0C4[] asm("D_801F5C88");
extern Gr_hC0C4 D_801F5DB8_hC0C4[] asm("D_801F5DB8");
extern s16 D_801F5048_hC0C4[] asm("D_801F5048");
extern s16 D_801F5058_hC0C4[] asm("D_801F5058");
extern u8 D_801F5E93_hC0C4 asm("D_801F5E93");
extern u8 D_801F5E94_hC0C4 asm("D_801F5E94");
extern s32 D_800DA6D0_hC0C4 asm("D_800DA6D0");
extern u8 D_800DDCCC_hC0C4 asm("D_800DDCCC");
extern u8 D_8006EAC0_hC0C4 asm("D_8006EAC0");
extern Fx_hC0C4 D_800DAA58_hC0C4 asm("D_800DAA58");
extern Hd_hC0C4 *D_800DDB5C_hC0C4 asm("D_800DDB5C");
extern s32 D_800DDF44_hC0C4 asm("D_800DDF44");
extern u8 D_800DA718_hC0C4[] asm("D_800DA718");
extern s32 D_8007ED6C_hC0C4 asm("D_8007ED6C");
extern u16 D_800DDBC4_hC0C4 asm("D_800DDBC4");
extern s32 D_800DDF38_hC0C4 asm("D_800DDF38");
extern s32 D_800DDEE8_hC0C4 asm("D_800DDEE8");
extern s32 D_800DDEF0_hC0C4 asm("D_800DDEF0");
extern s32 D_800DA6F4_hC0C4 asm("D_800DA6F4");

s32 func_801EC0C4(void) {
    s32 i, j;
    s32 t, n;

    if (!(D_8006EB5D_hC0C4.v & 1)) {
        for (i = 0; i < 8; i++) {
            D_8006EBC8_hC0C4.h2310[i + 0x1E8] = D_800DDB30_hC0C4->h84[i];
        }
        for (i = 0; i < 16; i++) {
            D_8006EBC8_hC0C4.h2310[i + 0x1F0] = D_800DDB30_hC0C4->h84[i + 0x30];
        }
    }
    if (D_800DA612_hC0C4[0] != 0xFF) {
        func_8009561C_hC0C4(D_800723B4_hC0C4);
    }
    if (D_800DB078_hC0C4[0].b1BE) {
        func_80040928_hC0C4(D_800DA6D8_hC0C4[0]);
    }
    func_8003D504_hC0C4(D_800DA6D8_hC0C4[0]);
    if (D_8006EBBE_hC0C4 != 0x1DD) {
        if (D_800DA612_hC0C4[1] != 0xFF) {
            func_8009561C_hC0C4(D_800723BC_hC0C4);
        }
        if (D_800DB078_hC0C4[1].b1BE) {
            func_80040928_hC0C4(D_800DA6D8_hC0C4[1]);
        }
        func_8003D504_hC0C4(D_800DA6D8_hC0C4[1]);
        if (D_800DA612_hC0C4[2] != 0xFF) {
            func_8009561C_hC0C4(D_800723C4_hC0C4);
        }
        if (D_800DB078_hC0C4[2].b1BE) {
            func_80040928_hC0C4(D_800DA6D8_hC0C4[2]);
        }
        func_8003D504_hC0C4(D_800DA6D8_hC0C4[2]);
        func_8003D504_hC0C4(D_8006EBA4_hC0C4);
        func_8003D504_hC0C4(D_8006EBA8_hC0C4);
    }
    func_8003D504_hC0C4(D_8006EBA0_hC0C4);
    if (D_800DA980_hC0C4.b28) {
        D_801F5E98_hC0C4 = D_800DB078_hC0C4[D_800DA980_hC0C4.b29].hB8;
        if (D_801F5E98_hC0C4 >= 0) {
            n = 0; /* FAKE: overwritten below, only steers register allocation */
        }
        do { /* FAKE: only steers register allocation */
            n = D_800DA980_hC0C4.b29;
        } while (0);
        memmove_hC0C4(&D_800DB078_hC0C4[n], &D_800DB078_hC0C4[9], 0x438);
        n = D_800DA980_hC0C4.b29;
        D_800DB078_hC0C4[n].hB8 = D_801F5E98_hC0C4;
    }
    for (D_801F5E98_hC0C4 = 0; D_801F5E98_hC0C4 < 9; D_801F5E98_hC0C4++) {
        memmove_hC0C4(&D_801F29A8_hC0C4[D_801F5E98_hC0C4], &D_800DB078_hC0C4[D_801F5E98_hC0C4], 0x438);
    }
    memmove_hC0C4(D_801F28A8_hC0C4, D_800DAD08_hC0C4, 0xF0);
    for (i = 0; i < 3; i++) {
        D_801F4FD0_hC0C4[i] = D_800DA612_hC0C4[i];
        D_801F5018_hC0C4[i] = 0;
        D_801F501C_hC0C4[i] = 0;
        D_801F5014_hC0C4[i] = 0xFF;
        for (j = 0; j < 7; j++) {
            D_801F4FE8_hC0C4[i * 7 + j] = 0;
        }
        for (j = 0; j < 0x30; j++) {
            D_801F5568_hC0C4[i * 0x30 + j] = D_801F57C8_hC0C4[i * 0x30 + j] = D_801F5A28_hC0C4[i * 0x30 + j] = D_801F5B58_hC0C4[i * 0x30 + j] = D_801F5C88_hC0C4[i * 0x30 + j] = 0;
        }
        for (j = 0; j < 8; j++) {
            D_801F5DB8_hC0C4[i].h38[j] = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        D_801F5058_hC0C4[i] = 0;
        D_801F5048_hC0C4[i] = 0;
    }
    D_801F5E93_hC0C4 = D_800DDCCC_hC0C4;
    D_801F5E94_hC0C4 = D_8006EAC0_hC0C4;
    func_8003D504_hC0C4(D_800DA6D0_hC0C4);
    func_8003D504_hC0C4(D_800DAA58_hC0C4.wC);
    func_8003D504_hC0C4(D_800DAA58_hC0C4.w10);
    func_8003D504_hC0C4(D_800DAA58_hC0C4.w50);
    func_8003D504_hC0C4(D_800DAA58_hC0C4.w54);
    for (i = 0; i < D_800DDB5C_hC0C4->w80; i++) {
        func_8003D504_hC0C4(D_800DDB30_hC0C4->w0[i]);
    }
    func_8003D504_hC0C4((s32)D_800DDB30_hC0C4);
    func_8003D504_hC0C4(D_800DDF44_hC0C4);
    for (i = 0; i < 3; i++) {
        if (D_800DA612_hC0C4[i] != 0xFF) {
            D_800DA718_hC0C4[i] = i;
        }
    }
    D_800DA718_hC0C4[3] = 0xFF;
    i = 7;
    while (i) {
        i--;
        func_800C3D98_hC0C4();
        SetRotMatrix_hC0C4(D_8007ED6C_hC0C4);
        SetTransMatrix_hC0C4(D_8007ED6C_hC0C4);
        func_800C3E60_hC0C4();
    }
    for (i = 3; i < 9; i++) {
        if (func_801EAF00_hC0C4(D_800DDBC4_hC0C4, i)) {
            switch (i) {
            case 3:
                t = D_800723CC_hC0C4;
                break;
            case 4:
                t = D_800723D4_hC0C4;
                break;
            case 5:
                t = D_800723DC_hC0C4;
                break;
            case 6:
                t = D_800723E8_hC0C4;
                break;
            case 7:
                t = D_800723EC_hC0C4;
                break;
            case 8:
                t = D_800723F0_hC0C4;
                break;
            }
            func_8009561C_hC0C4(t);
            func_80095578_hC0C4(t);
        }
    }
    func_8003D504_hC0C4(D_8006EBAC_hC0C4);
    func_80041C0C_hC0C4(D_800DDF38_hC0C4);
    func_800C3D98_hC0C4();
    func_800C3E60_hC0C4();
    func_800C3D98_hC0C4();
    func_800C3E60_hC0C4();
    func_8003D504_hC0C4(D_800DDF38_hC0C4);
    func_8003D504_hC0C4(D_800DDEF0_hC0C4);
    func_8003D504_hC0C4(D_800DA6F4_hC0C4);
    func_80041C0C_hC0C4(D_800DDEE8_hC0C4);
    func_8003D504_hC0C4(D_800DDEE8_hC0C4);
    func_8003D504_hC0C4(D_8006EBB8_hC0C4);
    func_80098720_hC0C4();
    func_8003B2E8_hC0C4();
    func_8003CCB0_hC0C4();
}

typedef struct { s32 a, b; } Ld_hC7E8;
extern void func_800C3D98_hC7E8(void) asm("func_800C3D98");
extern void func_800C3E60_hC7E8(void) asm("func_800C3E60");
extern u8 D_800DA612_hC7E8[] asm("D_800DA612");
extern u8 D_8006EBB0_hC7E8[] asm("D_8006EBB0");
extern void func_8004582C_hC7E8(s32) asm("func_8004582C");
extern u8 D_8006EB5D_hC7E8 asm("D_8006EB5D");
extern Ld_hC7E8 D_801F4FA8_hC7E8[] asm("D_801F4FA8");
extern s32 func_80044924_hC7E8(s32) asm("func_80044924");
extern s32 func_8003D8F4_hC7E8(s32, s32, s32) asm("func_8003D8F4");
extern void func_80046698_hC7E8(Ld_hC7E8 *, s32) asm("func_80046698");
extern void *D_8007ED6C_hC7E8 asm("D_8007ED6C");
extern void SetRotMatrix_hC7E8(void *) asm("SetRotMatrix");
extern void SetTransMatrix_hC7E8(void *) asm("SetTransMatrix");
extern s32 func_80044DD4_hC7E8(void) asm("func_80044DD4");
extern void func_80033588_hC7E8(s32, s32, s32, s32, s32) asm("func_80033588");
extern void func_8003D504_hC7E8(s32) asm("func_8003D504");
extern u8 func_8002A040_hC7E8(s32) asm("func_8002A040");
extern void func_8009CA98_hC7E8(void) asm("func_8009CA98");
extern void func_800308A4_hC7E8(void) asm("func_800308A4");
extern void DrawSync_hC7E8(s32) asm("DrawSync");
extern void VSync_hC7E8(s32) asm("VSync");
extern void func_801EC0C4_hC7E8(void) asm("func_801EC0C4");
#define FR() func_800C3D98_hC7E8(); SetRotMatrix_hC7E8(D_8007ED6C_hC7E8); SetTransMatrix_hC7E8(D_8007ED6C_hC7E8)
void func_801EC7E8(void) {
    s32 h[3];
    u16 id[3];
    s32 i;
    u8 r;

    func_800C3D98_hC7E8();
    func_800C3E60_hC7E8();
    func_800C3D98_hC7E8();
    func_800C3E60_hC7E8();
    id[0] = id[1] = id[2] = 0;
    for (i = 0; i < 3; i++) {
        if (D_800DA612_hC7E8[i] != 0xFF) {
            id[i] = D_8006EBB0_hC7E8[i];
        }
    }
    func_8004582C_hC7E8(0x10);
    if ((D_8006EB5D_hC7E8 & 3) == 0) {
        for (i = 0; i < 3; i++) {
            h[i] = func_8003D8F4_hC7E8(func_80044924_hC7E8(id[i] + 2), 0, 3);
            D_801F4FA8_hC7E8[i].a = id[i] + 2;
            D_801F4FA8_hC7E8[i].b = h[i];
        }
        D_801F4FA8_hC7E8[3].a = 0;
        D_801F4FA8_hC7E8[3].b = 0;
        func_80046698_hC7E8(D_801F4FA8_hC7E8, 0x80);
    }
    r = 1;
    do {
        FR();
        if (func_80044DD4_hC7E8() == 0) {
            for (i = 0; i < 3; i++) {
                if ((D_8006EB5D_hC7E8 & 3) == 0) {
                    func_80033588_hC7E8(h[i], 0x100, i + 0xED, 0x1C0 + i * 0x10, 0x100);
                }
            }
            r = 0;
        }
        func_800C3E60_hC7E8();
    } while (r);
    FR();
    func_800C3E60_hC7E8();
    if ((D_8006EB5D_hC7E8 & 3) == 0) {
        for (i = 0; i < 3; i++) {
            func_8003D504_hC7E8(h[i]);
        }
    }
    while (func_8002A040_hC7E8(0) != 0) {
        FR();
        func_800C3E60_hC7E8();
    }
    func_8009CA98_hC7E8();
    func_800308A4_hC7E8();
    FR();
    func_800C3E60_hC7E8();
    DrawSync_hC7E8(0);
    VSync_hC7E8(0);
    func_801EC0C4_hC7E8();
    DrawSync_hC7E8(0);
    VSync_hC7E8(0);
}

typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C; } Rs_hCAEC;
extern s32 D_80042AE0_hCAEC asm("D_80042AE0");
extern Rs_hCAEC *D_8006EB08_hCAEC asm("D_8006EB08");
extern s32 D_8006EB0C_hCAEC asm("D_8006EB0C");
extern s32 D_8006EB18_hCAEC asm("D_8006EB18");
extern u8 D_8006EBC0_hCAEC asm("D_8006EBC0");
extern u8 D_8006EB5D_hCAEC asm("D_8006EB5D");
extern u8 D_801F27E1_hCAEC asm("D_801F27E1");
extern s32 D_801F5020_hCAEC asm("D_801F5020");
extern s32 D_801F5024_hCAEC asm("D_801F5024");
extern s32 D_801F5028_hCAEC asm("D_801F5028");
extern s32 D_801F502C_hCAEC asm("D_801F502C");
extern s32 D_801F5030_hCAEC asm("D_801F5030");
extern s32 D_801F5034_hCAEC asm("D_801F5034");
extern s32 D_801F5038_hCAEC asm("D_801F5038");
extern s32 func_80033974_hCAEC(s32, s32) asm("func_80033974");
extern void func_8003B13C_hCAEC(s32, s32) asm("func_8003B13C");
extern void func_8003CB78_hCAEC(s32, s32) asm("func_8003CB78");
extern void func_8003DB78_hCAEC(char *) asm("func_8003DB78");
extern void func_8003DB84_hCAEC(s32) asm("func_8003DB84");
extern void func_80041AEC_hCAEC(s32) asm("func_80041AEC");
extern void func_80041FD4_hCAEC(s32) asm("func_80041FD4");
extern void func_80042004_hCAEC(s32) asm("func_80042004");
extern void func_80042214_hCAEC(s32) asm("func_80042214");
extern s32 func_80044924_hCAEC(s32) asm("func_80044924");
extern s32 func_80044DD4_hCAEC(void) asm("func_80044DD4");
extern void func_8004582C_hCAEC(s32) asm("func_8004582C");
extern void memmove_hCAEC(s32, s32, s32) asm("memmove");
extern s32 func_8003D8F4_hCAEC(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_hCAEC(s32) asm("func_8003D504");
extern void func_801EAFD0_hCAEC(Rs_hCAEC *) asm("func_801EAFD0");
extern void func_801EBBE4_hCAEC(void) asm("func_801EBBE4");
void func_801ECAEC(void) {
    s32 n;
    s32 unused[2];

    func_8003DB84_hCAEC(D_80042AE0_hCAEC);
    if (D_8006EBC0_hCAEC != 0) {
        func_8004582C_hCAEC(8);
        n = func_80044924_hCAEC(2) + 3;
        n &= ~3;
        func_8003DB84_hCAEC(D_80042AE0_hCAEC + n);
    }
    func_8003CB78_hCAEC(0x9C40, 0);
    func_8003B13C_hCAEC(0x100, 0);
    func_8004582C_hCAEC(8);
    n = func_80044924_hCAEC(9) + 3;
    n &= ~3;
    if ((D_8006EB5D_hCAEC & 3) == 0) {
        func_8003DB78_hCAEC("ovs resource");
        D_8006EB18_hCAEC = func_8003D8F4_hCAEC(n, 0, 3);
        memmove_hCAEC(D_8006EB18_hCAEC, D_8006EB0C_hCAEC, n);
        func_8003D504_hCAEC(D_8006EB0C_hCAEC);
        func_80041AEC_hCAEC(D_8006EB18_hCAEC);
        func_80042004_hCAEC(D_8006EB18_hCAEC);
        func_80041FD4_hCAEC(D_8006EB18_hCAEC);
        func_80042214_hCAEC(D_8006EB18_hCAEC);
        func_801EAFD0_hCAEC(D_8006EB08_hCAEC);
        func_8003DB78_hCAEC("pg data");
        D_801F5030_hCAEC = func_80033974_hCAEC(D_8006EB08_hCAEC->w14, 0);
        func_8003DB78_hCAEC("exit mes");
        D_801F502C_hCAEC = func_80033974_hCAEC(D_8006EB08_hCAEC->w10, 0);
        func_8003DB78_hCAEC("grow data");
        D_801F5020_hCAEC = func_80033974_hCAEC(D_8006EB08_hCAEC->w4, 0);
        func_8003DB78_hCAEC("elm mask");
        D_801F5024_hCAEC = func_80033974_hCAEC(D_8006EB08_hCAEC->w8, 0);
        func_8003DB78_hCAEC("ditem data");
        D_801F5028_hCAEC = func_80033974_hCAEC(D_8006EB08_hCAEC->wC, 0);
        func_8003DB78_hCAEC("item data");
        D_801F5034_hCAEC = func_80033974_hCAEC(D_8006EB08_hCAEC->w18, 0);
        func_8003DB78_hCAEC("lv99 data");
        D_801F5038_hCAEC = func_80033974_hCAEC(D_8006EB08_hCAEC->w1C, 0);
        func_8003D504_hCAEC((s32)D_8006EB08_hCAEC);
        func_801EBBE4_hCAEC();
    }
    D_801F27E1_hCAEC = 0;
    while (func_80044DD4_hCAEC() != 0) {
    }
}

s32 func_80044DD4_b52() asm("func_80044DD4");
s32 func_8004582C_b52(s32) asm("func_8004582C");
s32 func_80045F14_b52(s32, s32, s32) asm("func_80045F14");
extern s32 D_80042AE0_b52 asm("D_80042AE0");
extern u8 D_8006EBC0_b52 asm("D_8006EBC0");
extern u8 D_801F27E1_b52 asm("D_801F27E1");

void func_801ECD60(void) {
    if (D_8006EBC0_b52 != 0) {
        func_8004582C_b52(8);
        func_80045F14_b52(2, D_80042AE0_b52, 0);
        do {

        } while (func_80044DD4_b52() != 0);
        D_801F27E1_b52 += 1;
    }
}

extern u8 D_8006EBC0_hCDC0 asm("D_8006EBC0");
extern u8 D_801F27E1_hCDC0 asm("D_801F27E1");
extern s32 func_80044DD4_hCDC0() asm("func_80044DD4");
extern void VSync_hCDC0() asm("VSync");
extern void func_8003FA64_hCDC0() asm("func_8003FA64");
extern void func_8001B13C_hCDC0() asm("func_8001B13C");
void func_801ECDC0(void) {
    if (D_8006EBC0_hCDC0 != 0) {
        switch (D_801F27E1_hCDC0) {
        case 1:
            if (func_80044DD4_hCDC0() == 0) {
                D_801F27E1_hCDC0++;
            }
            break;
        case 2:
            VSync_hCDC0(0);
            func_8003FA64_hCDC0();
            VSync_hCDC0(0);
            func_8001B13C_hCDC0();
            D_801F27E1_hCDC0++;
            break;
        }
    }
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_CE54;
extern PFT4_CE54 *D_1F800014_hmCE54 asm("D_1F800014"); extern u8 *D_80086FB4_hmCE54 asm("D_80086FB4");
void AddPrim_hmCE54(void *, void *) asm("AddPrim"); u16 GetTPage_hmCE54(s32, s32, s32, s32) asm("GetTPage"); u16 GetClut_hmCE54(s32, s32) asm("GetClut");
void func_801ECE54(void) { s32 i, j; for (i = 0; i < 8; i++) { s32 ya, xb; j = 0; ya = i << 5; xb = 0x20; for (; j < 10; j++) { PFT4_CE54 *p = D_1F800014_hmCE54; D_1F800014_hmCE54 = p + 1; ((u8 *)p)[3] = 9; p->code = 0x2C; p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; p->clut = GetClut_hmCE54(0x1D0, 0xF1); p->tpage = GetTPage_hmCE54(0, 0, 0x380, 0x110); p->x1 = xb; p->x3 = xb; p->v2 = 0x30; p->v3 = 0x30; p->u0 = 0; p->v0 = 0x10; p->u1 = 0x20; p->v1 = 0x10; p->u2 = 0; p->u3 = 0x20; p->x0 = j << 5; p->y0 = ya; p->y1 = ya; p->x2 = j << 5; p->y2 = (i + 1) << 5; p->y3 = (i + 1) << 5; AddPrim_hmCE54(D_80086FB4_hmCE54 + 0x70, p); xb += 0x20; } } }

typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } Ft_hCFA4;
extern u8 D_801F4FD0_hCFA4[] asm("D_801F4FD0");
extern Ft_hCFA4 *D_1F800014_hCFA4 asm("D_1F800014");
extern void func_80011474_hCFA4(void *, s32) asm("func_80011474");
extern u16 GetClut_hCFA4(s32, s32) asm("GetClut");
extern u16 GetTPage_hCFA4(s32, s32, s32, s32) asm("GetTPage");
extern u8 *D_80086FB4_hCFA4 asm("D_80086FB4");
extern void AddPrim_hCFA4(void *, void *) asm("AddPrim");
void func_801ECFA4(void) {
    s32 i;
    Ft_hCFA4 *p;

    for (i = 0; i < 3; i++) {
        if (D_801F4FD0_hCFA4[i] != 0xFF) {
            s32 h = 0xE0;

            p = D_1F800014_hCFA4;
            D_1F800014_hCFA4 = p + 1;
            p->len = 9;
            p->code = 0x2C;
            p->r = 0x80;
            p->g = 0x80;
            p->b = 0x80;
            func_80011474_hCFA4(p, 1);
            p->clut = GetClut_hCFA4(0x100, i + 0xED);
            p->tpage = GetTPage_hCFA4(1, 0, 0x1C0, 0x100) | 0x10;
            p->x0 = i * 40 + 0x10;
            p->y0 = 0;
            p->x1 = i * 40 + 0x30;
            p->y1 = 0;
            p->x2 = i * 40 + 0x10;
            p->y2 = h;
            p->x3 = i * 40 + 0x30;
            p->y3 = h;
            p->u0 = i * 32;
            p->v0 = 0;
            p->u1 = i * 32 + 0x20;
            p->v1 = 0;
            p->u2 = i * 32;
            p->v2 = h;
            p->u3 = i * 32 + 0x20;
            p->v3 = h;
            AddPrim_hCFA4(D_80086FB4_hCFA4 + 0x70, p);
        }
    }
}

s32 func_801EADE0_b53(s32) asm("func_801EADE0");
s32 func_801EAE50_b53(s32, s32, u8, s32, s32) asm("func_801EAE50");
extern u8 D_801F27E6_b53 asm("D_801F27E6");
extern u8 D_801F27E9_b53 asm("D_801F27E9");

void func_801ED0F4(void) {
    if (D_801F27E9_b53 == 0) {
        func_801EADE0_b53(0x24);
        func_801EAE50_b53(0x134, 0x10, D_801F27E6_b53, 2, 0x60606060);
    }
}

typedef struct { u8 p[0x38]; u16 h38[8]; } Gd_hD144;
typedef struct { u8 p[0x16]; s16 h16; u8 b18[6]; u8 p1[0x9A]; s16 hB8; u8 p2[0x12]; u16 hCC[80]; u8 p3[2]; s16 h16E; u8 p4[0x1A4]; u16 h314[0x10]; u16 h334[0x82]; } Ch_hD144;
extern void func_801EADE0_hD144(s32) asm("func_801EADE0");
extern void func_801EAE50_hD144(s16, s16, u16, s32, s32) asm("func_801EAE50");
extern void func_801EAEA8_hD144(s16, s16, s32) asm("func_801EAEA8");
extern void func_801EAF20_hD144(s32) asm("func_801EAF20");
extern u8 D_801F4FD0_hD144[] asm("D_801F4FD0");
extern u8 D_801F5018_hD144[] asm("D_801F5018");
extern s16 D_801F4FE8_hD144[] asm("D_801F4FE8");
extern u16 D_801F2818_hD144[] asm("D_801F2818");
extern u16 D_801F2828_hD144[] asm("D_801F2828");
extern u16 D_801F27E2_hD144 asm("D_801F27E2");
extern u32 D_801F271C_hD144 asm("D_801F271C");
extern Gd_hD144 D_801F5DB8_hD144[] asm("D_801F5DB8");
extern Ch_hD144 D_801F29A8_hD144[] asm("D_801F29A8");
extern u8 D_80072580_hD144[] asm("D_80072580");
extern u8 D_801F4FD8_hD144[] asm("D_801F4FD8");
extern u16 D_801F27F0_hD144[] asm("D_801F27F0");
extern u16 D_801F27FC_hD144[] asm("D_801F27FC");
/* Draw the party's status columns on the result screen. */
void func_801ED144(void) {
    s32 k, i, j, m, c, w, f;
    s32 xa, ya, yb, xc, xd, wx;
    u8 *p;

    /* FAKE: the ({ }) sums below keep each offset apart from D_801F27E2 */
    for (k = 0; k < 3; k++) {
        if (D_801F4FD0_hD144[k] == 0xFF) continue;
        if (D_801F5018_hD144[k]) {
            func_801EADE0_hD144(0x2C);
            for (i = 0; i < 7; i++) {
                if (D_801F4FE8_hD144[k * 7 + i]) {
                    func_801EAE50_hD144(D_801F27E2_hD144 + ({ D_801F2818_hD144[i] - 8; }), k * 0x3C + ({ D_801F2828_hD144[i] + 0x20; }), 1, 4, 0x808080);
                }
            }
            func_801EADE0_hD144(0x18);
            c = 3;
            if ((D_801F271C_hD144 & 0x1F) >= 0x11) {
                c = 2;
            }
            for (i = 0; i < 8; i++) {
                xa = i * 4 + 0x66;
                for (j = 0; j < 10; j++) {
                    ya = j * 2 + 0x26;
                    if ((D_801F5DB8_hD144[k].h38[i] >> j) & 1) {
                        func_801EAE50_hD144(D_801F27E2_hD144 + xa, k * 0x3C + ya, c, 1, -1);
                    }
                }
            }
        }
        func_801EADE0_hD144(0x18);
        for (i = 0; i < 8; i++) {
            c = 2;
            if (D_801F29A8_hD144[k].h16E >= i) {
                c = 3;
            }
            for (j = 0; j < 10; j++) {
                yb = j * 2 + 0x26;
                if (D_801F29A8_hD144[k].hCC[i * 10 + j]) {
                    func_801EAE50_hD144(D_801F27E2_hD144 + ({ i * 4 + 0x66; }), k * 0x3C + yb, c, 1, -1);
                }
            }
        }
        func_801EADE0_hD144(0x20);
        w = 0;
        for (i = 0; i < 6; i++) {
            wx = w + 0xC;
            func_801EAEA8_hD144(D_801F27E2_hD144 + wx, k * 0x3C + 0x28, D_801F29A8_hD144[k].h314[i]);
            w += D_80072580_hD144[D_801F29A8_hD144[k].h334[i] - 0x20];
        }
        func_801EAF20_hD144(D_801F29A8_hD144[k].hB8);
        for (i = 0, f = 0; i < 3; i++) {
            xc = i * 8 + 0x20;
            if (D_801F4FD8_hD144[i + 6] != 0 || f != 0 || i == 2) {
                func_801EAEA8_hD144(D_801F27E2_hD144 + xc, k * 0x3C + 0x34, D_801F4FD8_hD144[i + 6] + 0x65);
                f++;
            }
        }
        func_801EAF20_hD144(D_801F29A8_hD144[k].h16);
        for (i = 0, f = 0; i < 3; i++) {
            xd = i * 8 + 0x40;
            if (D_801F4FD8_hD144[i + 6] != 0xFF || f != 0) {
                func_801EAEA8_hD144(D_801F27E2_hD144 + xd, k * 0x3C + 0x34, D_801F4FD8_hD144[i + 6] + 0x65);
                f++;
            }
        }
        p = D_801F29A8_hD144[k].b18;
        for (m = 0; m < 6; m++) {
            func_801EAF20_hD144(p[m]);
            for (i = 0, f = 0; i < 2; i++) {
                if (D_801F4FD8_hD144[i + 7] != 0 || f != 0 || i == 1) {
                    func_801EAEA8_hD144(D_801F27E2_hD144 + ({ D_801F27F0_hD144[m] - 8; }) + i * 8 + 2, k * 0x3C + (D_801F27FC_hD144[m] + 0x20), D_801F4FD8_hD144[i + 7] + 0x65);
                    f++;
                }
            }
        }
        func_801EADE0_hD144(0x2C);
        func_801EAEA8_hD144(D_801F27E2_hD144, k * 0x3C + 0x20, 2);
    }
}

extern void func_801EADE0_hD758(u8) asm("func_801EADE0");
extern void func_801EAF20_hD758(s32) asm("func_801EAF20");
extern s32 D_801F2714_hD758 asm("D_801F2714");
extern u8 D_801F4FD8_hD758[] asm("D_801F4FD8");
extern u16 D_801F2808_hD758[] asm("D_801F2808");
extern u16 D_801F27E4_hD758 asm("D_801F27E4");
extern void func_801EAEA8_hD758(s16, s16, s32) asm("func_801EAEA8");
void func_801ED758(void) {
    s32 i, n;

    func_801EADE0_hD758(0x20);
    func_801EAF20_hD758(D_801F2714_hD758);
    for (i = 0, n = 0; i < 7; i++) {
        if (D_801F4FD8_hD758[i + 2] != 0 || n != 0 || i == 6) {
            n++;
            func_801EAEA8_hD758(D_801F2808_hD758[i] + 0xD4, D_801F27E4_hD758 + 0x90, D_801F4FD8_hD758[i + 2] + 0x65);
        }
    }
    if (D_801F4FD8_hD758[2] != 0xFF) {
        func_801EAEA8_hD758(0xDC, D_801F27E4_hD758 + 0x90, 0x8A);
    }
    if (D_801F4FD8_hD758[5] != 0xFF) {
        func_801EAEA8_hD758(0xFC, D_801F27E4_hD758 + 0x90, 0x8A);
    }
}

extern void func_801EB874_hD894(s16, s16, u8, s32, s32) asm("func_801EB874");
extern void func_801EAF20_hD894(s32) asm("func_801EAF20");
extern s16 D_801F4FE8_hD894[] asm("D_801F4FE8");
extern u8 D_801F4FD8_hD894[] asm("D_801F4FD8");
extern u8 D_801F5018_hD894[] asm("D_801F5018");
extern u8 D_801F501C_hD894[] asm("D_801F501C");
void func_801ED894(void) {
    s32 i, j, k;
    s32 x, y;

    for (i = 0; i < 3; i++) {
        if (D_801F5018_hD894[i] != 0 && D_801F501C_hD894[i] != 0) {
            func_801EB874_hD894(0xB4, 0x42, i, 2, (u8)i);
            y = 0;
            for (j = 0; j < 7; j++) {
                if (D_801F4FE8_hD894[i * 7 + j] != 0) {
                    func_801EB874_hD894(0xC0, y * 14 + 0x52, j + 0xB, 0, 0);
                    func_801EAF20_hD894(D_801F4FE8_hD894[i * 7 + j]);
                    x = 0;
                    for (k = 0; k < 3; k++) {
                        if (D_801F4FD8_hD894[k + 6] != 0xFF) {
                            func_801EB874_hD894(x * 12 + 0xF0, y * 14 + 0x52, D_801F4FD8_hD894[k + 6] + 1, 0, 0);
                            x++;
                        }
                    }
                    y++;
                }
            }
        }
    }
}

extern void func_801EB874_hDA10(s16, s16, u8, s32, s32) asm("func_801EB874");
extern u16 D_801F2838_hDA10[] asm("D_801F2838");
extern u16 D_801F2848_hDA10[] asm("D_801F2848");
extern u32 D_801F271C_hDA10 asm("D_801F271C");
extern void func_801EADE0_hDA10(s32) asm("func_801EADE0");
extern void func_801EAEA8_hDA10(s32, s16, s32) asm("func_801EAEA8");
extern s16 D_801F2858_hDA10[] asm("D_801F2858");
extern s16 D_801F2722_hDA10 asm("D_801F2722");
void func_801EDA10(void) {
    s32 i;
    s32 f = (D_801F271C_hDA10 >> 4) & 1;

    for (i = 0; i < 8; i++) {
        func_801EB874_hDA10(D_801F2838_hDA10[i] + 0xA8, D_801F2848_hDA10[i] + 0x32, i + 0x12, 0, 0);
    }
    func_801EADE0_hDA10(0x1C);
    func_801EAEA8_hDA10(0xA8, D_801F2858_hDA10[D_801F2722_hDA10] * 16 + 0x72, f + 1);
}

extern void func_801EB874_hDAF4(s16, s16, u8, s32, s32) asm("func_801EB874");
extern void func_801EADE0_hDAF4(s32) asm("func_801EADE0");
extern void func_801EAEA8_hDAF4(s16, s16, s32) asm("func_801EAEA8");
extern u16 D_801F5048_hDAF4[] asm("D_801F5048");
extern u16 D_801F5058_hDAF4[] asm("D_801F5058");
extern u8 D_801F5068_hDAF4[] asm("D_801F5068");
void func_801EDAF4(void) {
    s32 i, n;

    func_801EB874_hDAF4(0xBA, 0x3E, 0x23, 0, 0);
    for (i = 0, n = 0; i < 6; i++) {
        if (D_801F5048_hDAF4[i] != 0) {
            if (D_801F5058_hDAF4[i] & 0x8000) {
                func_801EB874_hDAF4(D_801F5068_hDAF4[i] + 0xB8, n * 18 + 0x51, n, 4, (u8)D_801F5048_hDAF4[i]);
                func_801EADE0_hDAF4((D_801F5058_hDAF4[i] << 2) & 0xFC);
                func_801EAEA8_hDAF4(0xAC, n * 18 + 0x4F, 3);
            } else {
                func_801EB874_hDAF4(0xC2, n * 18 + 0x50, n, 1, (u8)D_801F5048_hDAF4[i]);
                func_801EADE0_hDAF4(0x28);
                func_801EAEA8_hDAF4(0xB0, n * 18 + 0x4E, D_801F5058_hDAF4[i] + 1);
            }
            n++;
        }
    }
}

typedef struct { u8 p[0x2DE5]; u8 b2DE5; u8 p1[0x2C6]; s16 h30AC, h30AE; } Sv_hDC5C;
typedef struct { u8 p[7]; u8 b7, b8; } Dg_hDC5C;
extern void func_801EDC5C_hDC5C(void) asm("func_801EDC5C");
extern u8 D_801F2860_hDC5C asm("D_801F2860");
extern s16 D_801F285E_hDC5C asm("D_801F285E");
extern void func_801EADE0_hDC5C(s32) asm("func_801EADE0");
extern void func_801EAE50_hDC5C(s32, s32, s32, s32, s32) asm("func_801EAE50");
extern s32 func_801EB874_hDC5C(s16, s16, u8, s32, s32) asm("func_801EB874");
extern void func_801EAF20_hDC5C(s16) asm("func_801EAF20");
extern Sv_hDC5C D_8006EBC8_hDC5C asm("D_8006EBC8");
extern Dg_hDC5C D_801F4FD8_hDC5C asm("D_801F4FD8");
extern s16 D_80071C74_hDC5C asm("D_80071C74");
void func_801EDC5C_hDC5C(void) {
    s32 i;
    s32 x;

    if (D_801F2860_hDC5C != 0) {
        D_801F285E_hDC5C -= 4;
        if (D_801F285E_hDC5C < 0x40) {
            D_801F285E_hDC5C = 0x40;
            D_801F2860_hDC5C = 0;
        }
    } else {
        D_801F285E_hDC5C += 4;
        if (D_801F285E_hDC5C > 0x80) {
            D_801F285E_hDC5C = 0x80;
            D_801F2860_hDC5C = 1;
        }
    }
    func_801EADE0_hDC5C(0x2C);
    func_801EAE50_hDC5C(0xEC, 0x3C, 4, 4, (D_801F285E_hDC5C << 24) | (D_801F285E_hDC5C << 16) | (D_801F285E_hDC5C << 8) | D_801F285E_hDC5C);
    func_801EB874_hDC5C(0xB4, 0x42, 0x1A, 0, 0);
    func_801EB874_hDC5C(0xD8, 0x52, 0x1B, 0, 0);
    func_801EB874_hDC5C(0x100, 0x52, 0x1C, 0, 0);
    func_801EAF20_hDC5C(D_8006EBC8_hDC5C.h30AE);
    if (D_801F4FD8_hDC5C.b7 != 0xFF) {
        func_801EB874_hDC5C(0xE8, 0x52, D_801F4FD8_hDC5C.b7 + 1, 0, 0);
    }
    func_801EB874_hDC5C(0xF4, 0x52, D_801F4FD8_hDC5C.b8 + 1, 0, 0);
    func_801EAF20_hDC5C(D_8006EBC8_hDC5C.h30AC);
    i = 0;
    if (D_801F4FD8_hDC5C.b7 != 0xFF) {
        func_801EB874_hDC5C(0x108, 0x52, D_801F4FD8_hDC5C.b7 + 1, 0, 0);
        i = 1;
    }
    func_801EB874_hDC5C(i * 12 + 0x108, 0x52, D_801F4FD8_hDC5C.b8 + 1, 0, 0);
    x = func_801EB874_hDC5C(0xAC, 0x82, 0, 2, 0);
    if (D_8006EBC8_hDC5C.b2DE5 != 0xFF) {
        func_801EB874_hDC5C(x + 0xAC, 0x82, 0x1D, 0, 0);
    } else {
        func_801EB874_hDC5C(x + 0xAC, 0x82, 0x24, 0, 0);
    }
    if (D_80071C74_hDC5C != 99) {
        for (i = 0; i < 2; i++) {
            func_801EB874_hDC5C(0xAC, i * 16 + 0x92, i + 0x1E, 0, 0);
        }
    } else {
        for (i = 0; i < 2; i++) {
            func_801EB874_hDC5C(0xAC, i * 16 + 0x92, i + 0x20, 0, 0);
        }
    }
}

extern void func_801EDF44_hDF44(void) asm("func_801EDF44");
extern void func_801EB874_hq9(s16, s16, u8, s32, s32) asm("func_801EB874");
extern void func_801EADE0_hq9(s32) asm("func_801EADE0");
extern void func_801EAEA8_hq9(s16, s16, s32) asm("func_801EAEA8");
extern void func_801EAF20_hq9(u16) asm("func_801EAF20");
extern u8 D_801F4FD8_hq9[] asm("D_801F4FD8");
extern u8 D_801F5078_hq9[] asm("D_801F5078");
extern u16 D_801F5118_hq9[] asm("D_801F5118");
extern u16 D_801F5B58_hq9[] asm("D_801F5B58");
extern u16 D_801F5C88_hq9[] asm("D_801F5C88");
extern u16 D_801F57C8_hq9[] asm("D_801F57C8");
extern u16 D_801F5A28_hq9[] asm("D_801F5A28");
extern u8 D_801F272C_hq9[] asm("D_801F272C");
extern s16 D_801F2722_hq9 asm("D_801F2722");
void func_801EDF44_hDF44(void)
{
  s32 i;
  s32 n;
  s32 k;
  s32 o;
  u16 *q;
  u8 *d;
  func_801EB874_hq9(0xC0, 0x3E, 0x22, 0, 0);
  n = (i = 0);
  for (; i < 0x90; i++)
  {
    if (D_801F5B58_hq9[i] == 0)
    {
      continue;
    }
    o = i * 2;
    q = (u16 *) (((u8 *) D_801F5C88_hq9) + o);
    if ((*q) != 0)
    {
      func_801EB874_hq9(D_801F5078_hq9[n] + 0xB8, (n * 0x12) + 0x50, n, 3, (u8) D_801F5B58_hq9[i]);
      func_801EADE0_hq9(0x38);
      func_801EAEA8_hq9(0x118, (n * 0x12) + 0x52, 0xA);
      k = 0;
      func_801EAF20_hq9(*q);
      if (D_801F4FD8_hq9[7] != 0xFF)
      {
        func_801EAEA8_hq9(0x11E, (n * 0x12) + 0x52, D_801F4FD8_hq9[7] + 0xB);
        if (1)
        {
          k = 1;
        }
      }
      func_801EAEA8_hq9(0x11E + (k * 6), (n * 0x12) + 0x52, D_801F4FD8_hq9[8] + 0xB);
      func_801EADE0_hq9((D_801F5118_hq9[n] << 2) & 0xFC);
      func_801EAEA8_hq9(0xAC, (n * 0x12) + 0x4E, 3);
      n++;
    }
  }

  if (D_801F272C_hq9[D_801F2722_hq9] == 0)
  {
    for (i = 0; i < 0x90; i++)
    {
      if (D_801F57C8_hq9[i] == 0)
      {
        continue;
      }
      o = 2;
      o = i * o;
      q = (u16 *) (((u8 *) D_801F5A28_hq9) + o);
      if ((*q) != 0)
      {
        func_801EB874_hq9(D_801F5078_hq9[n] + 0xB8, (n * 0x12) + 0x50, n, 3, (u8) D_801F57C8_hq9[i]);
        func_801EADE0_hq9(0x38);
        func_801EAEA8_hq9(0x118, (n * 0x12) + 0x52, 0xA);
        k = 0;
        func_801EAF20_hq9(*q);
        if (D_801F4FD8_hq9[7] != 0xFF)
        {
          func_801EAEA8_hq9(0x11E, (n * 0x12) + 0x52, D_801F4FD8_hq9[7] + 0xB);
          k = 1;
        }
        func_801EAEA8_hq9(0x11E + (k * 6), (n * 0x12) + 0x52, D_801F4FD8_hq9[8] + 0xB);
        func_801EADE0_hq9((D_801F5118_hq9[n] << 2) & 0xFC);
        func_801EAEA8_hq9(0xAC, (n * 0x12) + 0x4E, 3);
        n++;
      }
    }

  }
}

s32 func_801EADE0_b54(s32) asm("func_801EADE0");
s32 func_801EAEA8_b54(s32, s16, s32) asm("func_801EAEA8");
s32 func_801ED758_b54() asm("func_801ED758");
s32 func_801ED894_b54() asm("func_801ED894");
s32 func_801EDA10_b54() asm("func_801EDA10");
s32 func_801EDAF4_b54() asm("func_801EDAF4");
s32 func_801EDC5C_b54() asm("func_801EDC5C");
s32 func_801EDF44_b54() asm("func_801EDF44");
extern u8 D_801F2728_b54 asm("D_801F2728");
extern s16 D_801F27E4_b54 asm("D_801F27E4");
extern u8 D_801F27E7_b54 asm("D_801F27E7");

void func_801EE278(void) {
    if (D_801F27E7_b54 != 0) {
        func_801ED758_b54();
    }
    switch (D_801F27E7_b54) {
    case 1:
    case 2:
        if (D_801F2728_b54 == 0) {
            func_801ED894_b54();
        } else {
            func_801EDC5C_b54();
        }
        break;
    case 3:
        func_801EDA10_b54();
        break;
    case 4:
        func_801EDF44_b54();
        break;
    case 5:
        func_801EDAF4_b54();
        break;
    }
    func_801EADE0_b54(0x2C);
    func_801EAEA8_b54(0xB0, D_801F27E4_b54, 3);
}

extern u8 D_801F27E9_hE358 asm("D_801F27E9");
extern u8 D_801F27E8_hE358 asm("D_801F27E8");
extern s16 D_801F27EA_hE358 asm("D_801F27EA");
extern s16 D_801F27EC_hE358 asm("D_801F27EC");
extern s16 D_801F27E2_hE358 asm("D_801F27E2");
extern s16 D_801F27E4_hE358 asm("D_801F27E4");
extern u8 D_801F27E7_hE358 asm("D_801F27E7");
void func_801EE358(void) {
    if (D_801F27E9_hE358 != 0) {
        if (D_801F27E8_hE358 != 0) {
            D_801F27E2_hE358 = D_801F27EA_hE358 + 8;
            D_801F27E4_hE358 = D_801F27EC_hE358 + 0x32;
            if (D_801F27EA_hE358 / 8 != 0) {
                D_801F27EA_hE358 -= D_801F27EA_hE358 / 8;
                D_801F27EC_hE358 -= D_801F27EC_hE358 / 8;
            } else {
                D_801F27EA_hE358--;
                D_801F27EC_hE358++;
            }
            if (D_801F27EA_hE358 == 0) {
                D_801F27E2_hE358 = 8;
                D_801F27E4_hE358 = 0x32;
                D_801F27EA_hE358 = 0x18;
                D_801F27EC_hE358 = -0x18;
                D_801F27E9_hE358 = 0;
                D_801F27E8_hE358 = 0;
                D_801F27E7_hE358 = 1;
            }
        } else {
            D_801F27E2_hE358 = D_801F27EA_hE358 + 8;
            D_801F27E4_hE358 = D_801F27EC_hE358 + 0x32;
            D_801F27EA_hE358 += D_801F27EA_hE358 / 8;
            D_801F27EC_hE358 += D_801F27EC_hE358 / 8;
        }
    }
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PF4_E4BC;
typedef struct { u32 tag; u32 code; } DT_E4BC;
typedef struct { u8 pad[0x14]; u8 *prim; } SP_E4BC;
extern u8 *D_80086FB4_hmE4BC asm("D_80086FB4");
void func_801EADE0_hmE4BC(s32) asm("func_801EADE0"); void func_801EAEA8_hmE4BC(s32, s32, s32) asm("func_801EAEA8"); void func_80011554_hmE4BC(void *) asm("func_80011554"); void func_80011474_hmE4BC(void *, s32) asm("func_80011474"); void AddPrim_hmE4BC(void *, void *) asm("AddPrim"); void SetDrawTPage_hmE4BC(void *, s32, s32, s32) asm("SetDrawTPage");
void func_801EE4BC(void) { PF4_E4BC *p; DT_E4BC *t; func_801EADE0_hmE4BC(0x34); func_801EAEA8_hmE4BC(0xA0, 0x70, 1); p = (PF4_E4BC *)((SP_E4BC *)0x1F800000)->prim; ((SP_E4BC *)0x1F800000)->prim = (u8 *)(p + 1); func_80011554_hmE4BC(p); p->x0 = 0; p->y0 = 0; p->x1 = 0x140; p->y1 = 0; p->x2 = 0; p->y2 = 0xE0; p->x3 = 0x140; p->y3 = 0xE0; p->r0 = 0x50; p->g0 = 0x50; p->b0 = 0x50; func_80011474_hmE4BC(p, 1); AddPrim_hmE4BC(D_80086FB4_hmE4BC + 0x70, p); t = (DT_E4BC *)((SP_E4BC *)0x1F800000)->prim; ((SP_E4BC *)0x1F800000)->prim = (u8 *)(t + 1); SetDrawTPage_hmE4BC(t, 0, 0, 0x40); AddPrim_hmE4BC(D_80086FB4_hmE4BC + 0x70, t); }

typedef struct { u8 p[0x2C]; u8 b2C; u8 p1[0x73]; u16 hA0, hA2; u8 p2[0x394]; } Pp_hE5A4;
typedef struct { u8 p[0x26E2]; u16 h26E2; } Gs_hE5A4;
extern u8 D_8006EAC0_hE5A4 asm("D_8006EAC0");
extern u16 D_800723F8_hE5A4[] asm("D_800723F8");
extern u16 D_801F2864_hE5A4[] asm("D_801F2864");
extern Pp_hE5A4 D_801F29A8_hE5A4[] asm("D_801F29A8");
extern u16 D_8006EBB4_hE5A4 asm("D_8006EBB4");
extern s32 func_801EAF00_hE5A4(s32, s32) asm("func_801EAF00");
extern u8 D_8006EBBC_hE5A4 asm("D_8006EBBC");
extern u16 D_801F2884_hE5A4[] asm("D_801F2884");
extern s32 func_80019690_hE5A4(s32, s32) asm("func_80019690");
extern u16 *D_801F5028_hE5A4 asm("D_801F5028");
extern Gs_hE5A4 D_8006EBC8_hE5A4 asm("D_8006EBC8");
extern u16 D_801F5048_hE5A4[] asm("D_801F5048");
extern u16 D_801F5058_hE5A4[] asm("D_801F5058");
extern s32 D_801F2714_hE5A4 asm("D_801F2714");
void func_801EE5A4(void) {
    u16 m = 0;
    s32 i, j, n;
    u8 f;
    s32 g;

    i = 0;
    g = D_8006EAC0_hE5A4;
    g &= 0x80;
    f = g == 0;
    for (; i < 6; i++) {
        m |= D_800723F8_hE5A4[i];
    }
    for (i = 3, n = 0; i < 9; i++) {
        if ((u16)func_801EAF00_hE5A4(D_8006EBB4_hE5A4, (u8)i) != 0) {
            if (D_8006EBBC_hE5A4 == 0) {
                u16 a = D_801F2864_hE5A4[i];
                u8 r = 1;
                u16 it;
                if (f && (m & a)) {
                    for (j = 0; j < 6; j++) {
                        if (D_800723F8_hE5A4[j] & a) {
                            break;
                        }
                    }
                    it = D_801F2884_hE5A4[j];
                    r = 0;
                }
                if (r) {
                    u16 q = func_80019690_hE5A4(0, 0x63);
                    s32 l = D_801F29A8_hE5A4[i].b2C;
                    u16 w = D_801F29A8_hE5A4[i].hA0 * 4;
                    it = 0;
                    if (q < l / 20) {
                        it = D_801F5028_hE5A4[w + 1];
                    } else if (q < l / 2) {
                        it = D_801F5028_hE5A4[w];
                    }
                }
                if (it != 0) {
                    if ((it & 0x8000) && it == 0x25) {
                        D_8006EBC8_hE5A4.h26E2 &= 0xFFDF;
                    }
                    D_801F5048_hE5A4[n] = it & 0x7FFF;
                    D_801F5058_hE5A4[n] = it & 0x8000;
                    n++;
                }
            }
            D_801F2714_hE5A4 += D_801F29A8_hE5A4[i].hA2;
        }
    }
}

typedef struct { u8 p[0xB]; u8 bB; u8 p1[4]; } Ea_hE800;
typedef struct { u8 p[0xA]; u8 bA, bB; } Eb_hE800;
extern u16 D_801F5048_hE800[] asm("D_801F5048");
extern u16 D_801F5058_hE800[] asm("D_801F5058");
extern Ea_hE800 *D_801F5030_hE800 asm("D_801F5030");
extern Eb_hE800 *D_801F5034_hE800 asm("D_801F5034");
extern u8 D_801F2750_hE800[] asm("D_801F2750");
extern s32 D_801F5248_hE800[] asm("D_801F5248");
extern s32 D_801F52E8_hE800[] asm("D_801F52E8");
extern s32 D_801F5388_hE800[] asm("D_801F5388");
extern s32 D_801F5428_hE800[] asm("D_801F5428");
extern s32 D_801F54C8_hE800[] asm("D_801F54C8");
extern u8 D_801F5068_hE800[] asm("D_801F5068");
extern s32 func_8003D8F4_hE800(s32, s32, s32) asm("func_8003D8F4");
extern void bzero_hE800(s32, s32) asm("bzero");
extern s32 func_801EB82C_hE800(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_801EB82C");
extern void DrawSync_hE800(s32) asm("DrawSync");
extern void func_8003D504_hE800(s32) asm("func_8003D504");
void func_801EE800(void) {
    s32 i, n, md, v, k;
    Ea_hE800 *pa;
    Eb_hE800 *pb;


    i = 0;
    n = i;
    for (; i < 6; i++) {
        if (D_801F5048_hE800[i] != 0) {
            k = D_801F5058_hE800[i];
            if (k & 0x8000) {
                md = 1;
                pa = &D_801F5030_hE800[D_801F5048_hE800[i]];
                D_801F5058_hE800[i] = (D_801F2750_hE800[pa->bB & 0x3F] - 1) | k;
            } else {
                md = 2;
                pb = &D_801F5034_hE800[D_801F5048_hE800[i]];
                D_801F5058_hE800[i] = (pb->bA & 0xF) | k;
            }
            D_801F5248_hE800[n] = func_8003D8F4_hE800(0x100, 0, 3);
            D_801F52E8_hE800[n] = func_8003D8F4_hE800(0x100, 0, 3);
            D_801F5388_hE800[n] = func_8003D8F4_hE800(0x100, 0, 3);
            D_801F5428_hE800[n] = func_8003D8F4_hE800(0x100, 0, 3);
            D_801F54C8_hE800[n] = func_8003D8F4_hE800(0x100, 0, 3);
            bzero_hE800(D_801F5248_hE800[n], 0x100);
            bzero_hE800(D_801F52E8_hE800[n], 0x100);
            bzero_hE800(D_801F5388_hE800[n], 0x100);
            bzero_hE800(D_801F5428_hE800[n], 0x100);
            bzero_hE800(D_801F54C8_hE800[n], 0x100);
            D_801F5068_hE800[i] = func_801EB82C_hE800(D_801F5048_hE800[i], D_801F5248_hE800[n], D_801F52E8_hE800[n], n, 1, D_801F5388_hE800[n], md, D_801F5428_hE800[i], D_801F54C8_hE800[i]);
            D_801F5068_hE800[i] = (0x60 - D_801F5068_hE800[i]) / 2;
            n++;
        }
    }
    DrawSync_hE800(0);
    for (i = 0; i < n; i++) {
        func_8003D504_hE800(D_801F5248_hE800[i]);
        func_8003D504_hE800(D_801F52E8_hE800[i]);
        func_8003D504_hE800(D_801F5388_hE800[i]);
        func_8003D504_hE800(D_801F5428_hE800[i]);
        func_8003D504_hE800(D_801F54C8_hE800[i]);
    }
}

typedef struct { u8 p[0xB]; u8 bB; u8 p1[4]; } It_hEB0C;
extern void func_801EEB0C_hEB0C(void) asm("func_801EEB0C");
extern u8 D_801F2750_hEB0C[] asm("D_801F2750");
extern u16 D_801F5B58_hEB0C[] asm("D_801F5B58");
extern u16 D_801F57C8_hEB0C[] asm("D_801F57C8");
extern u16 D_801F5118_hEB0C[] asm("D_801F5118");
extern It_hEB0C *D_801F5030_hEB0C asm("D_801F5030");
extern s32 D_801F5248_hEB0C[] asm("D_801F5248");
extern s32 D_801F52E8_hEB0C[] asm("D_801F52E8");
extern s32 D_801F5388_hEB0C[] asm("D_801F5388");
extern u8 D_801F5078_hEB0C[] asm("D_801F5078");
extern s32 func_8003D8F4_hEB0C(s32, s32, s32) asm("func_8003D8F4");
extern void bzero_hEB0C(s32, s32) asm("bzero");
extern s32 func_801EB7EC_hEB0C(u16, s32, s32, s32, s32, s32, s32) asm("func_801EB7EC");
extern void func_8003D504_hEB0C(s32) asm("func_8003D504");
extern s32 DrawSync_hEB0C(s32) asm("DrawSync");
void func_801EEB0C_hEB0C(void) {
    s32 i, n, m;

    for (i = 0, n = 0; i < 0x90; i++) {
        if (D_801F5B58_hEB0C[i] != 0) {
            It_hEB0C *t = D_801F5030_hEB0C;
            t += D_801F5B58_hEB0C[i];
            D_801F5118_hEB0C[n] |= D_801F2750_hEB0C[t->bB & 0x3F] - 1;
            D_801F5248_hEB0C[n] = func_8003D8F4_hEB0C(0x100, 0, 3);
            D_801F52E8_hEB0C[n] = func_8003D8F4_hEB0C(0x100, 0, 3);
            D_801F5388_hEB0C[n] = func_8003D8F4_hEB0C(0x100, 0, 3);
            bzero_hEB0C(D_801F5248_hEB0C[n], 0x100);
            bzero_hEB0C(D_801F52E8_hEB0C[n], 0x100);
            bzero_hEB0C(D_801F5388_hEB0C[n], 0x100);
            D_801F5078_hEB0C[n] = func_801EB7EC_hEB0C(D_801F5B58_hEB0C[i], D_801F5248_hEB0C[n], D_801F52E8_hEB0C[n], n, 1, D_801F5388_hEB0C[n], 4);
            D_801F5078_hEB0C[n] = (0x60 - D_801F5078_hEB0C[n]) / 2;
            n++;
        }
    }
    DrawSync_hEB0C(0);
    for (i = 0; i < n; i++) {
        func_8003D504_hEB0C(D_801F5248_hEB0C[i]);
        func_8003D504_hEB0C(D_801F52E8_hEB0C[i]);
        func_8003D504_hEB0C(D_801F5388_hEB0C[i]);
    }
    m = n;
    for (i = 0; i < 0x90; i++) {
        if (D_801F57C8_hEB0C[i] != 0) {
            It_hEB0C *t = D_801F5030_hEB0C;
            t += D_801F57C8_hEB0C[i];
            D_801F5118_hEB0C[n] |= D_801F2750_hEB0C[t->bB & 0x3F] - 1;
            D_801F5248_hEB0C[n] = func_8003D8F4_hEB0C(0x100, 0, 3);
            D_801F52E8_hEB0C[n] = func_8003D8F4_hEB0C(0x100, 0, 3);
            D_801F5388_hEB0C[n] = func_8003D8F4_hEB0C(0x100, 0, 3);
            bzero_hEB0C(D_801F5248_hEB0C[n], 0x100);
            bzero_hEB0C(D_801F52E8_hEB0C[n], 0x100);
            bzero_hEB0C(D_801F5388_hEB0C[n], 0x100);
            D_801F5078_hEB0C[n] = func_801EB7EC_hEB0C(D_801F57C8_hEB0C[i], D_801F5248_hEB0C[n], D_801F52E8_hEB0C[n], n, 1, D_801F5388_hEB0C[n], 4);
            D_801F5078_hEB0C[n] = (0x60 - D_801F5078_hEB0C[n]) / 2;
            n++;
        }
    }
    DrawSync_hEB0C(0);
    for (i = m; i < n; i++) {
        func_8003D504_hEB0C(D_801F5248_hEB0C[i]);
        func_8003D504_hEB0C(D_801F52E8_hEB0C[i]);
        func_8003D504_hEB0C(D_801F5388_hEB0C[i]);
    }
}

typedef struct { u8 p[3]; u8 b3; u8 p1[0x2C]; u16 h30[8]; u16 h40[0x46]; } Ch_hEEE4;
typedef struct { u8 p[0x30AC]; s16 h30AC; u8 p1[6]; u16 h30B4[4][8]; } Sv8_hEEE4;
extern Ch_hEEE4 D_8006EBC8_hEEE4[] asm("D_8006EBC8");
extern u8 *D_801F5024_hEEE4 asm("D_801F5024");
void func_801EEEE4(u8 a) {
    s32 i, j, k;
    u32 v;
    u8 r;
    Ch_hEEE4 *c = &D_8006EBC8_hEEE4[a];
    u16 *q = ((Sv8_hEEE4 *)D_8006EBC8_hEEE4)->h30B4[a];

    for (i = 0; i < ((Sv8_hEEE4 *)D_8006EBC8_hEEE4)->h30AC; i++) {
        v = D_801F5024_hEEE4[i * 8 + c->b3];
        if (v != 0xFF) {
            r = v / 10;
            q[r] |= 1 << (v % 10);
        }
    }
    for (i = 0; i < 0x30; i++) {
        c->h40[i] |= 0x4000;
    }
    for (i = 0, k = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if ((c->h30[i] >> j) & 1) {
                if ((q[i] >> j) & 1) {
                    c->h40[k] &= 0xBFFF;
                } else {
                    c->h40[k] |= 0x4000;
                }
                k++;
            }
        }
    }
}

typedef struct { u8 p[3]; u8 b3; u8 p1[0x2C]; u16 h30[8]; u16 h40[0x46]; } Ch_hF068;
typedef struct { u8 p[0x30AC]; s16 h30AC; u8 p1[6]; u16 h30B4[4][8]; } Sv8_hF068;
typedef struct { u8 p[0x40]; u16 h40[0x1FC]; } Pg_hF068;
typedef struct { u8 p[0x38]; u16 h38[8]; } Nw_hF068;
extern void func_801EF068_hF068(void) asm("func_801EF068");
extern Ch_hF068 D_8006EBC8_hF068[] asm("D_8006EBC8");
extern u8 *D_801F5024_hF068 asm("D_801F5024");
extern u8 D_801F4FD0_hF068[] asm("D_801F4FD0");
extern Pg_hF068 D_801F29A8_hF068[] asm("D_801F29A8");
extern Nw_hF068 D_801F5DB8_hF068[] asm("D_801F5DB8");
extern void *memmove_hF068(void *, void *, s32) asm("memmove");
#define SV ((Sv8_hF068 *)D_8006EBC8_hF068)
/* Rebuild the learned-element bits, first for the party of three, then for everyone else. */
void func_801EF068_hF068(void) {
    s32 i, j, k, n;
    u8 v;
    Ch_hF068 *c;
    u16 *q;
    Pg_hF068 *e;

    for (i = 0; i < 3; i++) {
        if (D_801F4FD0_hF068[i] != 0xFF) {
            c = &D_8006EBC8_hF068[D_801F4FD0_hF068[i]];
            q = SV->h30B4[D_801F4FD0_hF068[i]];
            e = &D_801F29A8_hF068[i];
            memmove_hF068(D_801F5DB8_hF068[i].h38, q, 0x10);
            for (j = 0; j < SV->h30AC + 1; j++) {
                v = D_801F5024_hF068[j * 8 + c->b3];
                if (v != 0xFF) {
                    if ((c->h30[(u8)(v / 10U)] >> (u8)(v % 10U)) & 1) {
                        q[(u8)(v / 10U)] |= 1 << (u8)(v % 10U);
                    }
                }
            }
            for (j = 0; j < 8; j++) {
                D_801F5DB8_hF068[i].h38[j] = ~D_801F5DB8_hF068[i].h38[j];
                D_801F5DB8_hF068[i].h38[j] &= q[j];
            }
            for (j = 0; j < 0x30; j++) {
                c->h40[j] |= 0x4000;
                e->h40[j] |= 0x4000;
            }
            for (j = 0, k = 0; j < 8; j++) {
                for (n = 0; n < 10; n++) {
                    if ((c->h30[j] >> n) & 1) {
                        if ((q[j] >> n) & 1) {
                            c->h40[k] &= 0xBFFF;
                            e->h40[k] &= 0xBFFF;
                        } else {
                            c->h40[k] |= 0x4000;
                            e->h40[k] |= 0x4000;
                        }
                        k++;
                    }
                }
            }
        }
    }
    for (i = 0; i < 0x2C; i++) {
        if (D_801F4FD0_hF068[0] != i && D_801F4FD0_hF068[1] != i && D_801F4FD0_hF068[2] != i) {
            c = &D_8006EBC8_hF068[i];
            q = SV->h30B4[i];
            for (j = 0; j < SV->h30AC + 1; j++) {
                v = D_801F5024_hF068[j * 8 + c->b3];
                if (v != 0xFF) {
                    if ((c->h30[(u8)(v / 10U)] >> (u8)(v % 10U)) & 1) {
                        q[(u8)(v / 10U)] |= 1 << (u8)(v % 10U);
                    }
                }
            }
            for (j = 0; j < 0x30; j++) {
                c->h40[j] |= 0x4000;
            }
            for (j = 0, k = 0; j < 8; j++) {
                for (n = 0; n < 10; n++) {
                    if ((c->h30[j] >> n) & 1) {
                        if ((q[j] >> n) & 1) {
                            c->h40[k] &= 0xBFFF;
                        } else {
                            c->h40[k] |= 0x4000;
                        }
                        k++;
                    }
                }
            }
        }
    }
}

extern u16 func_80019690_hF538(s32, s32) asm("func_80019690");
extern u16 D_801F5E9C_hF538 asm("D_801F5E9C");
u32 func_801EF538(s32 a) {
    u32 x;
    s32 k;

    x = func_80019690_hF538(1, 999);
    k = a * 1000;
    x *= k;
    x = x / D_801F5E9C_hF538;
    x *= 2;
    if (x % 1000000 >= 500000) {
        x += 1000000;
    }
    return x / 1000000;
}

typedef struct { u8 p[0x16]; s16 h16; u8 b18, b19, b1A, b1B, b1C, b1D; u8 p0[0x9A]; u16 hB8; u8 p1[2]; u16 hBC; s16 hBE; u8 bC0, bC1, bC2, bC3, bC4, bC5, bC6, bC7, bC8, bC9, bCA, bCB; } Pc_hF5F8;
typedef struct { u16 h0; u8 b2, b3, b4, b5, b6, b7; } Mx_hF5F8;
extern void func_801EF5F8_hF5F8(s32) asm("func_801EF5F8");
extern Pc_hF5F8 D_8006EBC8_hF5F8[] asm("D_8006EBC8");
extern Mx_hF5F8 *D_801F5038_hF5F8 asm("D_801F5038");
extern u8 D_801F4FD0_hF5F8[] asm("D_801F4FD0");
extern s16 D_801F5E9C_hF5F8 asm("D_801F5E9C");
extern u16 D_80071C74_hF5F8 asm("D_80071C74");
extern s32 func_801EF538_hF5F8(s32) asm("func_801EF538");
void func_801EF5F8_hF5F8(s32 id) {
    Pc_hF5F8 *p = &D_8006EBC8_hF5F8[id];
    Mx_hF5F8 *q = &D_801F5038_hF5F8[id];

    if (D_801F4FD0_hF5F8[0] != id && D_801F4FD0_hF5F8[1] != id && D_801F4FD0_hF5F8[2] != id) {
        p->h16 += p->hBE;
        p->hB8 += p->hBE;
        p->b18 += p->bC1;
        p->b19 += p->bC5;
        p->b1A += p->bC3;
        p->b1B += p->bC7;
        p->b1C += p->bC9;
        p->b1D += p->bCB;
    }
    D_801F5E9C_hF5F8 = 0x65 - D_80071C74_hF5F8;
    p->bC1 = p->bC3 = p->bC5 = p->bC7 = p->bC9 = p->bCB = p->hBE = 0;
    p->hBC = p->h16;
    p->bC0 = p->b18;
    p->bC2 = p->b1A;
    p->bC4 = p->b19;
    p->bC6 = p->b1B;
    p->bC8 = p->b1C;
    p->bCA = p->b1D;
    if (q->h0 > p->h16) {
        p->hBE = func_801EF538_hF5F8(q->h0 - p->h16) + 2;
        if (q->h0 < p->h16 + p->hBE) {
            p->hBE = q->h0 - p->h16;
        }
    }
    if (q->b2 > p->b18) {
        p->bC1 = func_801EF538_hF5F8(q->b2 - p->b18);
        if (q->b2 < p->b18 + p->bC1) {
            p->bC1 = q->b2 - p->b18;
        }
    }
    if (q->b4 > p->b1A) {
        p->bC3 = func_801EF538_hF5F8(q->b4 - p->b1A);
        if (q->b4 < p->b1A + p->bC3) {
            p->bC3 = q->b4 - p->b1A;
        }
    }
    if (q->b3 > p->b19) {
        p->bC5 = func_801EF538_hF5F8(q->b3 - p->b19);
        if (q->b3 < p->b19 + p->bC5) {
            p->bC5 = q->b3 - p->b19;
        }
    }
    if (q->b5 > p->b1B) {
        p->bC7 = func_801EF538_hF5F8(q->b5 - p->b1B);
        if (q->b5 < p->b1B + p->bC7) {
            p->bC7 = q->b5 - p->b1B;
        }
    }
    if (q->b6 > p->b1C) {
        p->bC9 = func_801EF538_hF5F8(q->b6 - p->b1C);
        if (q->b6 < p->b1C + p->bC9) {
            p->bC9 = q->b6 - p->b1C;
        }
    }
    if (q->b7 > p->b1D) {
        p->bCB = func_801EF538_hF5F8(q->b7 - p->b1D);
        if (q->b7 < p->b1D + p->bCB) {
            p->bCB = q->b7 - p->b1D;
        }
    }
}

extern double func_801EA070_hF96C(s32) asm("func_801EA070");
extern double func_800188B4_hF96C(double, double) asm("func_800188B4");
extern double func_801EA7A0_hF96C(double, double) asm("func_801EA7A0");
extern double func_801EA190_hF96C(double, double) asm("func_801EA190");
extern double func_801EA590_hF96C(double, double) asm("func_801EA590");
extern s32 __gedf2_hF96C(double, double) asm("__gedf2");
extern s32 func_801EAAD0_hF96C(double, double) asm("func_801EAAD0");
extern s8 D_801F5E9E_hF96C asm("D_801F5E9E");
double func_801EF96C(s16 a)
{
  u8 b[8];
  double v;
  double r;
  double w;
  double d;
  s32 i;
  short s;
  v = func_801EA070_hF96C(a);
  s = D_801F5E9E_hF96C;
  w = 1.0;
  d = func_801EA070_hF96C(s);
  if (s < 0)
  {
    d = func_800188B4_hF96C(d, 256.0);
  }
  r = func_801EA190_hF96C(v, func_801EA7A0_hF96C(d, 10.0));
  for (i = 0; i < 6; i++)
  {
    b[i] = 0;
    if (__gedf2_hF96C(r, w) >= 0)
    {
      do
      {
        r = func_801EA590_hF96C(r, w);
        b[i]++;
      }
      while (func_801EAAD0_hF96C(func_801EA590_hF96C(r, w), w) > 0);
    }
    w = func_801EA7A0_hF96C(w, 10.0);
  }

  for (i = 5; i > 0; i--)
  {
    if (b[i] >= 5)
    {
      b[i - 1]++;
    }
  }

  s = (s8) b[0];
  d = func_801EA070_hF96C(s);
  if (s < 0)
  {
    d = func_800188B4_hF96C(d, 256.0);
  }
  return d;
}

/* the double operators call this build's own copies of the libgcc routines */
__asm__(".set __floatsidf, func_801EA070");
__asm__(".set __adddf3, func_800188B4");
__asm__(".set __subdf3, func_801EA590");
__asm__(".set __divdf3, func_801EA7A0");
__asm__(".set __muldf3, func_801EA190");
__asm__(".set __gtdf2, func_801EAAD0");
__asm__(".set __fixunsdfsi, func_8002872C");
extern double func_80018694_hFB50(double) asm("func_80018694");
extern u32 D_80071C70_hFB50 asm("D_80071C70");
extern s16 D_801F5EA0_hFB50 asm("D_801F5EA0");
u16 func_801EFB50(s16 a, double b, s16 c) {
    double da, dc, du, de, d, r, x;

    da = a;
    dc = c;
    du = D_80071C70_hFB50;
    de = D_801F5EA0_hFB50;
    d = (da + b) - dc;
    r = d * func_80018694_hFB50(du / de) * 0.5;
    x = r;
    if (x >= 1.0) {
        do {
            x -= 1.0;
        } while (x - 1.0 > 1.0);
    }
    if (x >= 0.5) {
        r += 1.0;
    }
    return (u32)r;
}

typedef struct { u8 p[0x16]; s16 h16; u8 b18, b19, b1A, b1B, b1C, b1D; u8 p1[0x41A]; } Bt_hFD64;
typedef struct { u16 h0; u8 b2, b3, b4, b5, b6, b7; } Ea_hFD64;
extern Bt_hFD64 D_801F29A8_hFD64[] asm("D_801F29A8");
extern u8 D_801F4FD0_hFD64[] asm("D_801F4FD0");
extern Ea_hFD64 *D_801F5038_hFD64 asm("D_801F5038");
extern s16 D_801F4FE8_hFD64[] asm("D_801F4FE8");
void func_801EFD64(s32 a) {
    Bt_hFD64 *p = &D_801F29A8_hFD64[a];
    Ea_hFD64 *e = &D_801F5038_hFD64[D_801F4FD0_hFD64[a]];

    if (D_801F4FE8_hFD64[a * 7] != 0 && e->h0 < p->h16 + D_801F4FE8_hFD64[a * 7]) {
        D_801F4FE8_hFD64[a * 7] = e->h0 - (u16)p->h16;
    }
    if (D_801F4FE8_hFD64[a * 7 + 1] != 0 && e->b2 < p->b18 + D_801F4FE8_hFD64[a * 7 + 1]) {
        D_801F4FE8_hFD64[a * 7 + 1] = e->b2 - p->b18;
    }
    if (D_801F4FE8_hFD64[a * 7 + 2] != 0 && e->b3 < p->b19 + D_801F4FE8_hFD64[a * 7 + 2]) {
        D_801F4FE8_hFD64[a * 7 + 2] = e->b3 - p->b19;
    }
    if (D_801F4FE8_hFD64[a * 7 + 3] != 0 && e->b4 < p->b1A + D_801F4FE8_hFD64[a * 7 + 3]) {
        D_801F4FE8_hFD64[a * 7 + 3] = e->b4 - p->b1A;
    }
    if (D_801F4FE8_hFD64[a * 7 + 4] != 0 && e->b5 < p->b1B + D_801F4FE8_hFD64[a * 7 + 4]) {
        D_801F4FE8_hFD64[a * 7 + 4] = e->b5 - p->b1B;
    }
    if (D_801F4FE8_hFD64[a * 7 + 5] != 0 && e->b6 < p->b1C + D_801F4FE8_hFD64[a * 7 + 5]) {
        D_801F4FE8_hFD64[a * 7 + 5] = e->b6 - p->b1C;
    }
    if (D_801F4FE8_hFD64[a * 7 + 6] != 0 && e->b7 < p->b1D + D_801F4FE8_hFD64[a * 7 + 6]) {
        D_801F4FE8_hFD64[a * 7 + 6] = e->b7 - p->b1D;
    }
}

typedef struct { u8 p[0x16]; s16 h16; u8 b18, b19, b1A, b1B, b1C, b1D; u8 p0[0x92]; s32 wB0; u8 p1[4]; u16 hB8; u8 p2[2]; s16 hBC; s16 hBE; u8 bC0, bC1, bC2, bC3, bC4, bC5, bC6, bC7, bC8, bC9, bCA, bCB; u8 p3[0x36C]; } Pc_h0000;
typedef struct { double d[9]; } Gr_h0000;
typedef struct { u8 b0, b1; s16 h2; } Ex_h0000;
typedef struct { u8 p[0x30A8]; u32 w30A8; s16 h30AC; s16 h30AE; } Sv_h0000;
extern double func_801EF96C_h0000(s16) asm("func_801EF96C");
extern u16 func_801EFB50_h0000(s16, double, s16) asm("func_801EFB50");
extern void func_801EFD64_h0000(s32) asm("func_801EFD64");
extern void func_801EB008_h0000(s32) asm("func_801EB008");
extern void func_801EF068_h0000(void) asm("func_801EF068");
extern u8 D_8006EAC0_h0000 asm("D_8006EAC0");
extern s16 D_80071C74_h0000 asm("D_80071C74");
extern Ex_h0000 *D_801F5020_h0000 asm("D_801F5020");
extern s16 D_801F5EA0_h0000 asm("D_801F5EA0");
extern u8 D_801F5E9E_h0000 asm("D_801F5E9E");
extern u8 D_801F4FD0_h0000[] asm("D_801F4FD0");
extern Pc_h0000 D_801F29A8_h0000[] asm("D_801F29A8");
extern Gr_h0000 D_801F5DB8_h0000[] asm("D_801F5DB8");
extern s16 D_801F4FE8_h0000[] asm("D_801F4FE8");
extern u8 D_801F5014_h0000[] asm("D_801F5014");
extern Sv_h0000 D_8006EBC8_h0000 asm("D_8006EBC8");
extern u8 D_801F2728_h0000 asm("D_801F2728");
extern u8 D_801F2729_h0000 asm("D_801F2729");
__asm__(".set __ltdf2, func_801EA610");
/* Work out how much each party member's stats grow after the battle. */
void func_801F0000(void) {
    s32 i, j, n;
    s16 gain, sum;
    double min;
    Pc_h0000 *p;

    if (!(D_8006EAC0_h0000 & 0x80)) {
        if (D_80071C74_h0000 < 99) {
            Ex_h0000 *e = &D_801F5020_h0000[D_80071C74_h0000];

            D_801F5EA0_h0000 = e->h2 * e->b0;
            gain = e->h2;
            D_801F5E9E_h0000 = e->b1;
            for (i = 0, min = 0.0; i < 3; i++) {
                if (D_801F4FD0_h0000[i] != 0xFF) {
                    p = &D_801F29A8_h0000[i];

                    D_801F5DB8_h0000[i].d[0] = func_801EF96C_h0000(p->hBE);
                    if (D_801F5DB8_h0000[i].d[0] < min) {
                        D_801F5DB8_h0000[i].d[0] = min;
                    }
                    D_801F5DB8_h0000[i].d[1] = func_801EF96C_h0000(p->bC1);
                    if (D_801F5DB8_h0000[i].d[1] < min) {
                        D_801F5DB8_h0000[i].d[1] = min;
                    }
                    D_801F5DB8_h0000[i].d[2] = func_801EF96C_h0000(p->bC3);
                    if (D_801F5DB8_h0000[i].d[2] < min) {
                        D_801F5DB8_h0000[i].d[2] = min;
                    }
                    D_801F5DB8_h0000[i].d[3] = func_801EF96C_h0000(p->bC5);
                    if (D_801F5DB8_h0000[i].d[3] < min) {
                        D_801F5DB8_h0000[i].d[3] = min;
                    }
                    D_801F5DB8_h0000[i].d[4] = func_801EF96C_h0000(p->bC7);
                    if (D_801F5DB8_h0000[i].d[4] < min) {
                        D_801F5DB8_h0000[i].d[4] = min;
                    }
                    D_801F5DB8_h0000[i].d[5] = func_801EF96C_h0000(p->bC9);
                    if (D_801F5DB8_h0000[i].d[5] < min) {
                        D_801F5DB8_h0000[i].d[5] = min;
                    }
                    D_801F5DB8_h0000[i].d[6] = func_801EF96C_h0000(p->bCB);
                    if (D_801F5DB8_h0000[i].d[6] < min) {
                        D_801F5DB8_h0000[i].d[6] = min;
                    }
                }
            }
            D_8006EBC8_h0000.w30A8 += gain;
            if (D_8006EBC8_h0000.w30A8 > D_801F5EA0_h0000) {
                D_8006EBC8_h0000.w30A8 = D_801F5EA0_h0000;
            }
            for (i = 0; i < 3; i++) {
                if (D_801F4FD0_h0000[i] != 0xFF) {
                    p = &D_801F29A8_h0000[i];

                    if (!(p->wB0 & 0x80)) {
                D_801F4FE8_h0000[i * 7] = func_801EFB50_h0000(p->hBC, D_801F5DB8_h0000[i].d[0], p->h16);
                if (D_801F4FE8_h0000[i * 7] < 0) {
                    D_801F4FE8_h0000[i * 7] = 0;
                }
                D_801F4FE8_h0000[i * 7 + 1] = func_801EFB50_h0000(p->bC0, D_801F5DB8_h0000[i].d[1], p->b18);
                if (D_801F4FE8_h0000[i * 7 + 1] < 0) {
                    D_801F4FE8_h0000[i * 7 + 1] = 0;
                }
                D_801F4FE8_h0000[i * 7 + 2] = func_801EFB50_h0000(p->bC4, D_801F5DB8_h0000[i].d[3], p->b19);
                if (D_801F4FE8_h0000[i * 7 + 2] < 0) {
                    D_801F4FE8_h0000[i * 7 + 2] = 0;
                }
                D_801F4FE8_h0000[i * 7 + 3] = func_801EFB50_h0000(p->bC2, D_801F5DB8_h0000[i].d[2], p->b1A);
                if (D_801F4FE8_h0000[i * 7 + 3] < 0) {
                    D_801F4FE8_h0000[i * 7 + 3] = 0;
                }
                D_801F4FE8_h0000[i * 7 + 4] = func_801EFB50_h0000(p->bC6, D_801F5DB8_h0000[i].d[4], p->b1B);
                if (D_801F4FE8_h0000[i * 7 + 4] < 0) {
                    D_801F4FE8_h0000[i * 7 + 4] = 0;
                }
                D_801F4FE8_h0000[i * 7 + 5] = func_801EFB50_h0000(p->bC8, D_801F5DB8_h0000[i].d[5], p->b1C);
                if (D_801F4FE8_h0000[i * 7 + 5] < 0) {
                    D_801F4FE8_h0000[i * 7 + 5] = 0;
                }
                D_801F4FE8_h0000[i * 7 + 6] = func_801EFB50_h0000(p->bCA, D_801F5DB8_h0000[i].d[6], p->b1D);
                if (D_801F4FE8_h0000[i * 7 + 6] < 0) {
                    D_801F4FE8_h0000[i * 7 + 6] = 0;
                }
                    func_801EFD64_h0000(i);
                    }
                }
            }
        }
    } else if (D_80071C74_h0000 < 99) {
        func_801EB008_h0000(0x14);
        D_801F2729_h0000 = 1;
        D_801F2728_h0000 = 1;
        for (i = 0; i < 3; i++) {
            if (D_801F4FD0_h0000[i] != 0xFF && !(D_801F29A8_h0000[i].wB0 & 0x80)) {
                D_801F4FE8_h0000[i * 7] = D_801F29A8_h0000[i].hBE;
                D_801F4FE8_h0000[i * 7 + 1] = D_801F29A8_h0000[i].bC1;
                D_801F4FE8_h0000[i * 7 + 2] = D_801F29A8_h0000[i].bC5;
                D_801F4FE8_h0000[i * 7 + 3] = D_801F29A8_h0000[i].bC3;
                D_801F4FE8_h0000[i * 7 + 4] = D_801F29A8_h0000[i].bC7;
                D_801F4FE8_h0000[i * 7 + 5] = D_801F29A8_h0000[i].bC9;
                D_801F4FE8_h0000[i * 7 + 6] = D_801F29A8_h0000[i].bCB;
                func_801EFD64_h0000(i);
            }
        }
        D_8006EBC8_h0000.w30A8 = 0;
        D_8006EBC8_h0000.h30AC++;
        D_8006EBC8_h0000.h30AE++;
        if (D_8006EBC8_h0000.h30AC < 99) {
            func_801EF068_h0000();
        } else {
            D_801F2728_h0000 = 2;
        }
    }
    for (n = i = 0; i < 3; i++) {
        sum = 0;
        for (j = 0; j < 7; j++) {
            sum |= D_801F4FE8_h0000[i * 7 + j];
        }
        if (sum) {
            D_801F5014_h0000[n++] = i;
        }
    }
}

s32 func_8003D504_b55(s32) asm("func_8003D504");
s32 func_801EE5A4_b55() asm("func_801EE5A4");
s32 func_801EE800_b55() asm("func_801EE800");
s32 func_801F0000_b55() asm("func_801F0000");
extern u8 D_8006EBC1_b55 asm("D_8006EBC1");
extern s32 D_801F2714_b55 asm("D_801F2714");
extern u8 D_801F27E1_b55 asm("D_801F27E1");
extern s32 D_801F5020_b55 asm("D_801F5020");
extern s32 D_801F5024_b55 asm("D_801F5024");
extern s32 D_801F5028_b55 asm("D_801F5028");
extern s32 D_801F5034_b55 asm("D_801F5034");
extern s32 D_801F5038_b55 asm("D_801F5038");
extern u8 D_801F5E93_b55 asm("D_801F5E93");

void func_801F06A4(void) {
    if (D_8006EBC1_b55 == 0) {
        func_801F0000_b55();
        func_801EE5A4_b55();
        if (D_801F5E93_b55 != 0) {
            D_801F2714_b55 = (D_801F2714_b55 * 0x7D) / 100;
        }
        func_801EE800_b55();
    }
    func_8003D504_b55(D_801F5020_b55);
    func_8003D504_b55(D_801F5028_b55);
    func_8003D504_b55(D_801F5024_b55);
    func_8003D504_b55(D_801F5034_b55);
    func_8003D504_b55(D_801F5038_b55);
    D_801F27E1_b55 += 1;
}

typedef struct { u8 pad[0x16]; s16 x16; u8 pad1[0xB0 - 0x18]; s32 xB0; u8 pad2[4]; s16 xB8; u8 pad3[0x438 - 0xBA]; } E0784_h0784;
extern u8 D_801F4FD0_h0784[] asm("D_801F4FD0");
extern u8 D_801F2890_h0784 asm("D_801F2890");
extern E0784_h0784 D_801F29A8_h0784[] asm("D_801F29A8");
s32 func_801F0784(void) {
    s32 r = 1;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_801F4FD0_h0784[i] != 0xFF && !(D_801F29A8_h0784[i].xB0 & 0x80) && D_801F29A8_h0784[i].xB8 < D_801F29A8_h0784[i].x16) {
            r = 0;
            D_801F2890_h0784++;
        }
    }
    return r;
}

typedef struct { u8 p[0xA]; u8 bA; u8 p1[5]; } It_h080C;
extern void func_801F080C_h080C(u16 *, u16 *) asm("func_801F080C");
extern u16 D_801F5568_h080C[] asm("D_801F5568");
extern u16 D_801F5698_h080C[] asm("D_801F5698");
extern u8 D_801F2724_h080C asm("D_801F2724");
extern It_h080C *D_801F5030_h080C asm("D_801F5030");
extern u8 D_801F2890_h080C asm("D_801F2890");
void func_801F080C_h080C(u16 *a, u16 *b) {
    s32 cnt[6];
    s32 i, j, k, n;

    for (i = 0; i < 0x90; i++) D_801F5568_h080C[i] = D_801F5698_h080C[i] = 0;
    for (i = 5; i >= 0; i--) cnt[i] = 0;
    for (i = 0; i < D_801F2724_h080C; i++) {
        u16 v = a[i];
        It_h080C *g = &D_801F5030_h080C[v];
        u8 f = g->bA;

        k = f & 3;
        if ((f & 0x80) != 0) {
            D_801F5568_h080C[k * 0x30 + cnt[k * 2]] = v;
            D_801F5698_h080C[k * 0x30 + cnt[k * 2]] = b[i];
            cnt[k * 2]++;
        } else {
            {
                s32 o = k * 2;
                s32 m = (o + k) * 0x10;
                s32 h = cnt[o + 1] + 0x18;
                D_801F5568_h080C[m + h] = v;
            }
            {
                s32 h = cnt[k * 2 + 1] + 0x18;
                D_801F5698_h080C[k * 0x30 + h] = b[i];
            }
            cnt[k * 2 + 1]++;
        }
    }
    if (D_801F2890_h080C >= 2) {
        n = 0;
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2]; j++) {
                a[n] = D_801F5568_h080C[i * 0x30 + j];
                b[n] = D_801F5698_h080C[i * 0x30 + j];
                n++;
            }
        }
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2 + 1]; j++) {
                s32 h = j + 0x18;
                a[n] = D_801F5568_h080C[i * 0x30 + h];
                b[n] = D_801F5698_h080C[i * 0x30 + h];
                n++;
            }
        }
    } else {
        n = 0;
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2 + 1]; j++) {
                s32 h = j + 0x18;
                a[n] = D_801F5568_h080C[i * 0x30 + h];
                b[n] = D_801F5698_h080C[i * 0x30 + h];
                n++;
            }
        }
        for (i = 2; i >= 0; i--) {
            for (j = 0; j < cnt[i * 2]; j++) {
                a[n] = D_801F5568_h080C[i * 0x30 + j];
                b[n] = D_801F5698_h080C[i * 0x30 + j];
                n++;
            }
        }
    }
}

extern u8 D_801F2724_hm0BD0 asm("D_801F2724"); extern u16 D_801F5B58_hm0BD0[] asm("D_801F5B58"); extern u16 D_801F5568_hm0BD0[] asm("D_801F5568"); extern u16 D_801F5C88_hm0BD0[] asm("D_801F5C88"); void func_801F080C_hm0BD0(u16 *, u16 *) asm("func_801F080C");
void func_801F0BD0(void) { u8 pad[0x18]; s32 i, j, n = 0; for (i = 0; i < D_801F2724_hm0BD0; i++) { for (j = 0; j < 0x90; j++) { if (D_801F5B58_hm0BD0[j] == D_801F5568_hm0BD0[i]) { D_801F5C88_hm0BD0[j]++; break; } if (D_801F5B58_hm0BD0[j] == 0) { n++; D_801F5B58_hm0BD0[j] = D_801F5568_hm0BD0[i]; D_801F5C88_hm0BD0[j] = 1; break; } } } D_801F2724_hm0BD0 = n; func_801F080C_hm0BD0(D_801F5B58_hm0BD0, D_801F5C88_hm0BD0); }

typedef struct { u8 pad[0x2B98]; u16 a[0xC0]; } S0CA4_h0CA4;
extern S0CA4_h0CA4 D_8006EBC8_h0CA4 asm("D_8006EBC8");
u16 func_801F0CA4(u16 a0) {
    u8 r = 1;
    s32 i;
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_h0CA4.a[i] == a0) {
            r = 0;
            break;
        }
    }
    if (r) {
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8_h0CA4.a[i] == 0) {
                D_8006EBC8_h0CA4.a[i] = a0;
                break;
            }
        }
    }
    return i;
}

typedef struct { u8 p[0xB0]; u32 wB0; u8 p0[0x18]; u16 hCC[0x50]; u8 p1[2]; s16 h16E; u8 p2[0x64]; u16 h1D4[0x50]; u16 h274[0x50]; u8 p3[0x124]; } Pp_h0D24;
typedef struct { u8 p[0xA]; u8 bA, bB; u8 p1[4]; } Tb_h0D24;
typedef struct { u8 p[0x2B98]; u16 h2B98[0xC0]; u8 b2D18[0x65C]; u8 b3374[0x100]; } Gm_h0D24;
extern u8 D_8006EB5D_h0D24 asm("D_8006EB5D");
extern u8 func_801F0784_h0D24(void) asm("func_801F0784");
extern u8 D_801F4FD0_h0D24[] asm("D_801F4FD0");
extern Pp_h0D24 D_801F29A8_h0D24[] asm("D_801F29A8");
extern Tb_h0D24 *D_801F5030_h0D24 asm("D_801F5030");
extern u16 D_801F5568_h0D24[] asm("D_801F5568");
extern u8 D_801F2724_h0D24 asm("D_801F2724");
extern u8 D_801F2725_h0D24 asm("D_801F2725");
extern u16 func_801F0CA4_h0D24(s32) asm("func_801F0CA4");
extern Gm_h0D24 D_8006EBC8_h0D24 asm("D_8006EBC8");
extern u16 D_801F57C8_h0D24[] asm("D_801F57C8");
extern u16 D_801F58F8_h0D24[] asm("D_801F58F8");
extern void func_801F0BD0_h0D24(void) asm("func_801F0BD0");
s32 func_801F0D24(void) {
    s32 i, j;
    u8 r;

    if (D_8006EB5D_h0D24 & 3) {
        return 1;
    }
    r = func_801F0784_h0D24();
    if (r == 0) {
        for (i = 0; i < 3; i++) {
            Pp_h0D24 *p = &D_801F29A8_h0D24[i];
            s32 o = i * 0x438;
            if (D_801F4FD0_h0D24[i] != 0xFF && (p->wB0 & 0x80) == 0 && p->h16E >= 0) {
                j = (p->h16E + 1) * 10 - 1;
                if (j >= 0) {
                    do {
                        if ((((Pp_h0D24 *)((u8 *)D_801F29A8_h0D24 + (j * 2 + o)))->h1D4[0] & 0xC1) == 0 && p->hCC[j] < 0x80) {
                            s32 h = p->hCC[j];
                            Tb_h0D24 *e = D_801F5030_h0D24;
                            e += h;
                            if (e->bB & 0x40) {
                                if ((e->bA & 0x40) == 0) {
                                    D_801F5568_h0D24[D_801F2724_h0D24] = h;
                                    D_801F2724_h0D24++;
                                } else {
                                    u32 m = ((Pp_h0D24 *)((u8 *)D_801F29A8_h0D24 + (j * 2 + o)))->h274[0];
                                    if (m != 0xFFFF) {
                                        if ((m & 1) == 0) {
                                            s32 z = func_801F0CA4_h0D24(h);
                                            D_8006EBC8_h0D24.b2D18[z] += D_8006EBC8_h0D24.b3374[m >> 1] & 7;
                                            D_8006EBC8_h0D24.b3374[(u16)(m >> 1)] &= 0xF0;
                                        } else {
                                            s32 z = func_801F0CA4_h0D24(h);
                                            s32 q = m >> 1;
                                            D_8006EBC8_h0D24.b2D18[z] += (D_8006EBC8_h0D24.b3374[q] & 0x70) >> 4;
                                            D_8006EBC8_h0D24.b3374[(u16)q] &= 0xF;
                                        }
                                    }
                                }
                            }
                        }
                    } while (--j >= 0);
                }
            }
        }
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8_h0D24.h2B98[i] != 0 && D_8006EBC8_h0D24.b2D18[i] != 0) {
                s32 h = D_8006EBC8_h0D24.h2B98[i];
                Tb_h0D24 *e = &D_801F5030_h0D24[h];
                if ((e->bB & 0x40) && (e->bA & 0x40)) {
                    D_801F57C8_h0D24[D_801F2725_h0D24] = h;
                    D_801F58F8_h0D24[D_801F2725_h0D24] = i;
                    D_801F2725_h0D24++;
                }
            }
        }
        if (D_801F2724_h0D24 != 0) {
            func_801F0BD0_h0D24();
        }
        if (D_801F2724_h0D24 == 0 && D_801F2725_h0D24 == 0) {
            r = 1;
        }
    }
    return r;
}

typedef struct { u8 pad[0x16]; s16 x16; u8 pad1[0xB0 - 0x18]; s32 xB0; u8 pad2[4]; s16 xB8; u8 pad3[0x438 - 0xBA]; } E1074_h1074;
extern u8 D_801F4FD0_h1074[] asm("D_801F4FD0");
extern E1074_h1074 D_801F29A8_h1074[] asm("D_801F29A8");
s32 func_801F1074(s32 a0, u8 a1) {
    s32 r = 0;
    E1074_h1074 *p;
    if (D_801F4FD0_h1074[a1] != 0xFF) {
        p = &D_801F29A8_h1074[a1];
        if (!(p->xB0 & 0x80) && p->xB8 < p->x16) {
            p->xB8 += a0;
            r = 1;
            if (p->xB8 >= p->x16) {
                p->xB8 = p->x16;
            }
        }
    }
    return r;
}

typedef struct { u8 pad[0xA]; u8 b; u8 pad2[5]; } S1110;
extern S1110 *D_801F5030_hm1110 asm("D_801F5030"); extern u16 D_801F2894_hm1110[] asm("D_801F2894"); u8 func_801F1074_hm1110(s16, u8) asm("func_801F1074");
void func_801F1110(u16 a0) { S1110 *p; u8 b; s16 v; s32 i; p = &D_801F5030_hm1110[a0]; b = p->b; v = D_801F2894_hm1110[b & 3]; if (b & 0x80) { for (i = 0; i < 3; i++) func_801F1074_hm1110(v, i); } else { for (i = 0; i < 3; i++) { if (func_801F1074_hm1110(v, i)) break; } } }

typedef struct { u8 p[0x2B98]; u16 h2B98[0xC0]; u8 b2D18[0xC0]; } Iv_h11C0;
extern u8 D_8006EBC1_h11C0 asm("D_8006EBC1");
extern u8 D_8006401D_h11C0 asm("D_8006401D");
extern u8 D_801F2724_h11C0 asm("D_801F2724");
extern u8 D_801F2725_h11C0 asm("D_801F2725");
extern u16 D_801F5C88_h11C0[] asm("D_801F5C88");
extern u16 D_801F5B58_h11C0[] asm("D_801F5B58");
extern void func_801F1110_h11C0(s32) asm("func_801F1110");
extern u8 func_801F0784_h11C0(void) asm("func_801F0784");
extern Iv_h11C0 D_8006EBC8_h11C0 asm("D_8006EBC8");
extern u16 D_801F58F8_h11C0[] asm("D_801F58F8");
extern u16 D_801F57C8_h11C0[] asm("D_801F57C8");
extern u16 D_801F5A28_h11C0[] asm("D_801F5A28");
void func_801F11C0(u8 a)
{
  u8 r = 0;
  s32 i;
  u8 n;
  u8 m;
  if (((D_8006EBC1_h11C0 != 1) && (D_8006EBC1_h11C0 != 3)) && (D_8006EBC1_h11C0 != 4))
  {
    D_8006401D_h11C0 = 1;
    for (i = 0; i < D_801F2724_h11C0; i++)
    {
      if (D_801F5B58_h11C0[i] != 0)
      {
        m = D_801F5C88_h11C0[i];
        while (m != 0)
        {
          func_801F1110_h11C0(D_801F5B58_h11C0[i]);
          m--;
          if (1)
          {
            r = func_801F0784_h11C0();
            if (r)
            {
              break;
            }
          }
        }

        D_801F5C88_h11C0[i] -= m;
        r = func_801F0784_h11C0();
        if (r)
        {
          break;
        }
      }
    }

    for (i++; i < D_801F2724_h11C0; i++)
    {
      D_801F5C88_h11C0[i] = 0;
    }

    if ((r == 0) && (a == 0))
    {
      for (i = 0; i < D_801F2725_h11C0; i++)
      {
        if (D_801F57C8_h11C0[i] != 0)
        {
          n = D_8006EBC8_h11C0.b2D18[D_801F58F8_h11C0[i]];
          m = n;
          while (n != 0)
          {
            func_801F1110_h11C0(D_801F57C8_h11C0[i]);
            n--;
            if ((--D_8006EBC8_h11C0.b2D18[D_801F58F8_h11C0[i]]) == 0)
            {
              D_8006EBC8_h11C0.h2B98[D_801F58F8_h11C0[i]] = 0;
            }
            if (func_801F0784_h11C0())
            {
              break;
            }
          }

          D_801F5A28_h11C0[i] = m - n;
          if (func_801F0784_h11C0())
          {
            break;
          }
        }
      }

    }
  }
}

typedef struct { u8 p[0x16]; s16 h16; u8 b18[6]; u8 p1[0x9A]; s16 hB8; u8 p2[0x37E]; } Pl_h1458;
extern Pl_h1458 D_801F29A8_h1458[] asm("D_801F29A8");
extern s16 D_801F4FE8_h1458[] asm("D_801F4FE8");
void func_801F1458(u8 a) {
    Pl_h1458 *p = &D_801F29A8_h1458[a];

    p->h16 += D_801F4FE8_h1458[a * 7];
    if (p->h16 >= 1000) {
        p->h16 = 999;
    }
    p->hB8 += D_801F4FE8_h1458[a * 7];
    if (p->hB8 >= 1000) {
        p->hB8 = 999;
    }
    p->b18[0] += D_801F4FE8_h1458[a * 7 + 1];
    p->b18[1] += D_801F4FE8_h1458[a * 7 + 2];
    p->b18[2] += D_801F4FE8_h1458[a * 7 + 3];
    p->b18[3] += D_801F4FE8_h1458[a * 7 + 4];
    p->b18[4] += D_801F4FE8_h1458[a * 7 + 5];
    p->b18[5] += D_801F4FE8_h1458[a * 7 + 6];
}

extern u8 D_801F2728_h15B4 asm("D_801F2728");
extern u8 D_801F2718_h15B4 asm("D_801F2718");
extern u8 D_801F5014_h15B4[] asm("D_801F5014");
extern void func_801F1458_h15B4(u8) asm("func_801F1458");
extern s16 D_801F289A_h15B4 asm("D_801F289A");
extern u8 D_801F2998_h15B4 asm("D_801F2998");
extern void func_8003E444_h15B4(void) asm("func_8003E444");
extern s32 DrawSync_h15B4(s32) asm("DrawSync");
extern s32 VSync_h15B4(s32) asm("VSync");
extern void func_8002BC2C_h15B4(void *) asm("func_8002BC2C");
extern u8 D_8007E9E8_h15B4[] asm("D_8007E9E8");
extern void func_801EB008_h15B4(s32) asm("func_801EB008");
extern u8 D_801F27E7_h15B4 asm("D_801F27E7");
extern u8 D_801F501C_h15B4[] asm("D_801F501C");
extern u8 D_801F5018_h15B4[] asm("D_801F5018");
static __inline__ void wt_h15B4(void) {
    while (--D_801F289A_h15B4 != 0) {
        func_8003E444_h15B4();
        D_801F2998_h15B4 = 0;
        DrawSync_h15B4(0);
        VSync_h15B4(0);
    }
    D_801F289A_h15B4 = 0x1E;
}
void func_801F15B4(void) {
    if (D_801F2728_h15B4 == 0) {
        if (D_801F2718_h15B4 != 0) {
            if (D_801F5014_h15B4[0] != 0xFF) {
                func_801F1458_h15B4(D_801F5014_h15B4[0]);
            }
            D_801F2718_h15B4 = 0;
            D_801F2998_h15B4 = 0;
            wt_h15B4();
        }
        if (D_801F2998_h15B4 == 5) {
            func_8002BC2C_h15B4(D_8007E9E8_h15B4);
            D_801F2998_h15B4 = 0;
            D_801F5014_h15B4[0] = D_801F5014_h15B4[1];
            D_801F5014_h15B4[1] = D_801F5014_h15B4[2];
            D_801F5014_h15B4[2] = 0xFF;
            func_801EB008_h15B4(8);
            if (D_801F5014_h15B4[0] != 0xFF) {
                func_801F1458_h15B4(D_801F5014_h15B4[0]);
            }
            if (D_801F5014_h15B4[0] == 0xFF) {
                D_801F27E7_h15B4 = 2;
            }
            wt_h15B4();
        }
        D_801F501C_h15B4[2] = 0;
        D_801F501C_h15B4[1] = 0;
        D_801F501C_h15B4[0] = 0;
        if (D_801F5014_h15B4[0] != 0xFF) {
            D_801F5018_h15B4[D_801F5014_h15B4[0]] = 1;
            D_801F501C_h15B4[D_801F5014_h15B4[0]] = 1;
            D_801F2998_h15B4 = 0;
        }
    } else if (D_801F2998_h15B4 == 5) {
        func_8002BC2C_h15B4(D_8007E9E8_h15B4);
        D_801F2998_h15B4 = 0;
        D_801F2728_h15B4 = 0;
    }
}

s32 func_801F06A4_b56() asm("func_801F06A4");
s32 func_801F15B4_b56() asm("func_801F15B4");
extern u8 D_8006EB5D_b56 asm("D_8006EB5D");
extern u8 D_801F2718_b56 asm("D_801F2718");
extern s8 D_801F27E7_b56 asm("D_801F27E7");
extern s8 D_801F2998_b56 asm("D_801F2998");

void func_801F17E4(void) {
    if (D_8006EB5D_b56 & 3) {
        D_801F27E7_b56 = 2;
        return;
    }
    if (D_801F2718_b56 == 1) {
        func_801F06A4_b56();
        D_801F2998_b56 = 0;
        D_801F2718_b56 = 2;
        return;
    }
    func_801F15B4_b56();
}

typedef struct { u8 b0, b1; } Bb_h1858;
extern u8 D_Q_h1858 asm("D_801F289C+1");
extern s32 func_80044DD4_h1858(void) asm("func_80044DD4");
extern Bb_h1858 D_801F289C_h1858 asm("D_801F289C");
extern void func_8002E430_h1858(s32, s32, s32, s32, s32) asm("func_8002E430");
extern void func_801EB008_h1858(s32) asm("func_801EB008");
extern u8 D_801F27E9_h1858 asm("D_801F27E9");
s32 func_801F1858(void) {
    s32 r = 1;

    while (func_80044DD4_h1858() != 0) {
    }
    if (D_801F289C_h1858.b0 != 0) {
        func_8002E430_h1858(0xFF, 0xFF, 0xFF, -1, 0x1E);
        func_801EB008_h1858(0x41);
        D_801F27E9_h1858 = 1;
        D_801F289C_h1858.b0 = 0;
    } else {
        D_Q_h1858++;
        if (D_Q_h1858 >= 0x1E) {
            r = 0;
        }
    }
    return r;
}

typedef struct { u8 p[0x26E0]; u16 h26E0; u8 p1[0x9CE]; s32 w30B0; } Sv9_h1900;
extern u8 D_801F2998_h1900 asm("D_801F2998");
extern s16 D_801F2722_h1900 asm("D_801F2722");
extern void func_801EB008_h1900(s32) asm("func_801EB008");
extern void func_8002BC2C_h1900(void *) asm("func_8002BC2C");
extern u8 D_8007E9E8_h1900[] asm("D_8007E9E8");
extern Sv9_h1900 D_8006EBC8_h1900 asm("D_8006EBC8");
extern void func_801EEB0C_h1900() asm("func_801EEB0C");
extern void func_801F11C0_h1900(s32) asm("func_801F11C0");
extern u8 D_801F272C_h1900[] asm("D_801F272C");
extern u8 D_801F27E7_h1900 asm("D_801F27E7");
extern s16 D_801F289A_h1900 asm("D_801F289A");
extern void func_8003E444_h1900() asm("func_8003E444");
extern s32 DrawSync_h1900(s32) asm("DrawSync");
extern s32 VSync_h1900(s32) asm("VSync");
void func_801F1900(void) {
    switch (D_801F2998_h1900) {
    case 2:
        D_801F2722_h1900++;
        if (D_801F2722_h1900 >= 3) {
            D_801F2722_h1900 = 0;
        }
        func_801EB008_h1900(1);
        break;
    case 4:
        D_801F2722_h1900--;
        if (D_801F2722_h1900 < 0) {
            D_801F2722_h1900 = 2;
        }
        func_801EB008_h1900(1);
        break;
    case 5:
        func_8002BC2C_h1900(D_8007E9E8_h1900);
        D_801F2998_h1900 = 0;
        if (D_801F2722_h1900 != 2) {
            if (D_8006EBC8_h1900.w30B0 & 1) {
                D_8006EBC8_h1900.h26E0 = D_801F2722_h1900;
            }
            func_801EEB0C_h1900();
            func_801F11C0_h1900(D_801F272C_h1900[D_801F2722_h1900]);
            func_801EB008_h1900(8);
            D_801F27E7_h1900 = 4;
            D_801F2998_h1900 = 0;
        } else {
            func_801EB008_h1900(8);
            D_801F27E7_h1900 = 5;
            D_801F2998_h1900 = 0;
            while (--D_801F289A_h1900 != 0) {
                func_8003E444_h1900();
                D_801F2998_h1900 = 0;
                DrawSync_h1900(0);
                VSync_h1900(0);
            }
            D_801F289A_h1900 = 0x1E;
        }
        break;
    case 6:
        func_801EB008_h1900(6);
        D_801F27E7_h1900 = 5;
        D_801F2998_h1900 = 0;
        break;
    }
}

typedef struct { u8 p[0x26E0]; u16 h26E0; u8 p1[0x9CE]; s32 w30B0; } Gs_h1AE4;
extern u8 D_801F27E7_h1AE4 asm("D_801F27E7");
extern s32 D_801F28A0_h1AE4 asm("D_801F28A0");
extern void func_801F17E4_h1AE4(void) asm("func_801F17E4");
extern u8 func_801F0D24_h1AE4(void) asm("func_801F0D24");
extern Gs_h1AE4 D_8006EBC8_h1AE4 asm("D_8006EBC8");
extern u16 D_801F2722_h1AE4 asm("D_801F2722");
extern void func_801F1900_h1AE4(void) asm("func_801F1900");
extern u8 D_8006EB5D_h1AE4 asm("D_8006EB5D");
extern u8 D_801F2998_h1AE4 asm("D_801F2998");
extern void func_8002BC2C_h1AE4(void *) asm("func_8002BC2C");
extern u8 D_8007E9E8_h1AE4[] asm("D_8007E9E8");
extern void func_801EB008_h1AE4(s32) asm("func_801EB008");
extern u8 D_801F27E6_h1AE4 asm("D_801F27E6");
extern s16 D_801F289A_h1AE4 asm("D_801F289A");
extern void func_8003E444_h1AE4(void) asm("func_8003E444");
extern s32 DrawSync_h1AE4(s32) asm("DrawSync");
extern s32 VSync_h1AE4(s32) asm("VSync");
extern u8 D_801F272A_h1AE4 asm("D_801F272A");
extern u8 func_801F1858_h1AE4(void) asm("func_801F1858");
static __inline__ s32 chk_h1AE4(u8 x) {
    s32 r = 1;
    if (x == 0) {
        r = 1;
    }
    if (x == 1) {
        r = 1;
    }
    return r;
}
u8 func_801F1AE4(void)
{
  u8 r = 1;
  u8 k = 0;
  unsigned char new_var;
  new_var = chk_h1AE4(r);
  switch (D_801F27E7_h1AE4)
  {
    case 1:
      if ((++D_801F28A0_h1AE4) >= 4)
    {
      func_801F17E4_h1AE4();
    }
      break;

    case 2:
      if (new_var)
    {
      k = func_801F0D24_h1AE4();
      if (D_8006EBC8_h1AE4.w30B0 & 1)
      {
        D_801F2722_h1AE4 = D_8006EBC8_h1AE4.h26E0;
      }
    }
      D_801F27E7_h1AE4 = (k * 2) + 3;
      break;

    case 3:
      func_801F1900_h1AE4();
      break;

    case 4:
      if (D_8006EB5D_h1AE4 & 3)
    {
      D_801F27E7_h1AE4 = 6;
    }
    else
      if (D_801F2998_h1AE4 == 5)
    {
      func_8002BC2C_h1AE4(D_8007E9E8_h1AE4);
      D_801F2998_h1AE4 = 0;
      func_801EB008_h1AE4(8);
      D_801F27E7_h1AE4 = 5;
    }
      break;

    case 5:
      if (D_8006EB5D_h1AE4 & 3)
    {
      D_801F27E7_h1AE4 = 6;
    }
    else
    {
      D_801F27E6_h1AE4 = 6;
      if (D_801F2998_h1AE4 == 5)
      {
        func_8002BC2C_h1AE4(D_8007E9E8_h1AE4);
        D_801F2998_h1AE4 = 0;
        D_801F27E7_h1AE4 = 6;
        func_801EB008_h1AE4(8);
        while ((--D_801F289A_h1AE4) != 0)
        {
          func_8003E444_h1AE4();
          D_801F2998_h1AE4 = 0;
          DrawSync_h1AE4(0);
          VSync_h1AE4(0);
        }

        D_801F289A_h1AE4 = 0x1E;
      }
    }
      break;

    case 6:
      D_801F2998_h1AE4 = 0;
      D_801F272A_h1AE4 = 1;
      r = func_801F1858_h1AE4();
      break;

  }

  return r;
}

extern u8 D_801F2727_hm1D00 asm("D_801F2727"); extern u8 D_8006EB5D_hm1D00 asm("D_8006EB5D"); extern s32 D_801F28A4_hm1D00 asm("D_801F28A4"); extern u8 D_801F27E7_hm1D00 asm("D_801F27E7");
void func_801EE4BC_hm1D00(void) asm("func_801EE4BC"); s32 func_801F1AE4_hm1D00(void) asm("func_801F1AE4"); void func_801EE358_hm1D00(void) asm("func_801EE358"); void func_801ED0F4_hm1D00(void) asm("func_801ED0F4"); void func_801ED144_hm1D00(void) asm("func_801ED144"); void func_801EE278_hm1D00(void) asm("func_801EE278"); void func_801ECFA4_hm1D00(void) asm("func_801ECFA4"); void func_801ECE54_hm1D00(void) asm("func_801ECE54");
u8 func_801F1D00(void) { s32 r = 1; if (D_801F2727_hm1D00 != 0) { if (D_8006EB5D_hm1D00 & 3) goto end; func_801EE4BC_hm1D00(); } else { r = func_801F1AE4_hm1D00(); if (!(D_8006EB5D_hm1D00 & 3)) { func_801EE358_hm1D00(); } else if (D_801F28A4_hm1D00 != 0) { D_801F27E7_hm1D00 = 1; D_801F28A4_hm1D00 = 0; } } if (!(D_8006EB5D_hm1D00 & 3)) { func_801ED0F4_hm1D00(); func_801ED144_hm1D00(); func_801EE278_hm1D00(); func_801ECFA4_hm1D00(); func_801ECE54_hm1D00(); } end: return r; }

typedef struct { u8 p[0x2B98]; u16 id[0xC0]; u8 cnt[0xC0]; } Iv_h1DE8;
extern Iv_h1DE8 D_8006EBC8_h1DE8 asm("D_8006EBC8");
/* Take up to n of item id from the inventory; returns how many were taken. */
u8 func_801F1DE8(u16 id, s16 n) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_h1DE8.id[i] == id) {
            s16 c = D_8006EBC8_h1DE8.cnt[i];

            r = c;
            if (r - n <= 0) {
                D_8006EBC8_h1DE8.cnt[i] = 0;
                D_8006EBC8_h1DE8.id[i] = 0;
                /* FAKE: leaves no code; the nesting raises the weight of r, so it gets its register first */
                do { do { do { do { do { do { do { do {
                    if (r) c = 1;
                } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
            } else {
                r = n;
                D_8006EBC8_h1DE8.cnt[i] = c - n;
            }
        }
    }
    return r;
}

typedef struct { u8 p[0xCC]; } Ch_h1E5C;
typedef struct { Ch_h1E5C c[1]; u8 p[0x264C]; u16 h2718[0x180]; u8 b2A18[0x180]; u16 h2B98[0xC0]; u8 b2D18[0xC0]; u8 p1[8]; s32 w2DE0; u8 p2[0x590]; u8 b3374[1]; } Sa_h1E5C;
typedef struct { u8 p[0x16]; s16 h16; u8 p1[0x98]; s32 wB0, wB4; s16 hB8; u8 p2[0x12]; u16 hCC[0xD4]; u16 h274[0xE2]; } Un_h1E5C;
typedef struct { u8 p[0xA]; u8 bA, bB; u8 p1[4]; } Ea_h1E5C;
extern void DrawSync_h1E5C(s32) asm("DrawSync");
extern void VSync_h1E5C(s32) asm("VSync");
extern Sa_h1E5C D_8006EBC8_h1E5C asm("D_8006EBC8");
extern u8 D_801F4FD0_h1E5C[] asm("D_801F4FD0");
extern Un_h1E5C D_801F29A8_h1E5C[] asm("D_801F29A8");
extern u8 D_8006EB5D_h1E5C asm("D_8006EB5D");
extern u16 D_8006EBBE_h1E5C asm("D_8006EBBE");
extern u8 D_8006EBC1_h1E5C asm("D_8006EBC1");
extern Ea_h1E5C *D_801F5030_h1E5C asm("D_801F5030");
extern s32 func_801F1DE8_h1E5C(s32, s32) asm("func_801F1DE8");
extern void *memmove_h1E5C(void *, void *, s32) asm("memmove");
extern u8 D_801F2729_h1E5C asm("D_801F2729");
extern s16 D_80071C74_h1E5C asm("D_80071C74");
extern void func_801EF5F8_h1E5C(s32) asm("func_801EF5F8");
extern s32 D_801F2714_h1E5C asm("D_801F2714");
extern u16 D_801F5048_h1E5C[] asm("D_801F5048");
extern u16 D_801F5058_h1E5C[] asm("D_801F5058");
extern void func_8003CCB0_h1E5C(void) asm("func_8003CCB0");
extern void func_8003B2E8_h1E5C(void) asm("func_8003B2E8");
extern void func_8003D504_h1E5C(s32) asm("func_8003D504");
extern s32 D_801F502C_h1E5C asm("D_801F502C");
extern s32 D_8006EB18_h1E5C asm("D_8006EB18");
extern void func_80041C0C_h1E5C(s32) asm("func_80041C0C");
extern void SetDispMask_h1E5C(s32) asm("SetDispMask");
s32 func_801F1E5C(void) {
    u8 ok[8];
    s32 i, j;
    u32 v;
    u32 n;
    u8 f;
    s32 o, r;
    Sa_h1E5C *g, *s;
    Un_h1E5C *e, *row;
    u32 m;

    DrawSync_h1E5C(0);
    VSync_h1E5C(0);
    for (i = 0, g = &D_8006EBC8_h1E5C; i < 3; i++) {
        row = &D_801F29A8_h1E5C[i];
        o = i * 0x438;
        if ((D_8006EB5D_h1E5C & 1) == 0 && D_801F4FD0_h1E5C[i] != 0xFF) {
            ok[i] = 1;
            row->wB4 = 0;
            row->wB0 &= 0x39;
            if (D_8006EBBE_h1E5C == 0x1D8 && D_8006EBC1_h1E5C != 2) {
                row->wB0 = 0;
                e = row;
            } else {
                e = row;
            }
            if (e->hB8 > e->h16) {
                e->hB8 = e->h16;
            }
            if (e->wB0 & 0x80) {
                ok[i] = 0;
            }
            if (e->hB8 == 0) {
                e->hB8 = 1;
            }
            for (j = 0; j < 0x50; j++) {
                Ea_h1E5C *q = &D_801F5030_h1E5C[e->hCC[j]];

                if (q->bA & 0x40) {
                    v = ((Un_h1E5C *)((u8 *)D_801F29A8_h1E5C + (j * 2 + o)))->h274[0];
                    if (v != 0xFFFF) {
                        /* top up the stack from the inventory, to at most 5 */
                        if ((v & 1) == 0) {
                            s = (Sa_h1E5C *)((v >> 1) + (s32)g);
                            m = s->b3374[0] & 7;
                            n = (u8)m;
                            if (m) m = 1; /* FAKE: leaves no code, keeps m alive */
                            if (n < 5) {
                                r = 5;
                                r -= n;
                                r = func_801F1DE8_h1E5C(e->hCC[j], r);
                                s->b3374[0] = (s->b3374[0] & 0x70) | (n + r);
                            }
                        } else {
                            s = (Sa_h1E5C *)((v >> 1) + (s32)g);
                            m = s->b3374[0] & 0x70;
                            n = (u8)m >> 4;
                            if (n < 5) {
                                r = 5;
                                r -= n;
                                r = func_801F1DE8_h1E5C(e->hCC[j], r);
                                s->b3374[0] = (s->b3374[0] & 7) | ((n + r) << 4);
                            }
                        }
                    }
                }
            }
            memmove_h1E5C((u8 *)(D_801F4FD0_h1E5C[i] * 0xCC + (s32)g), e, 0xCC);
        }
    }
    if (D_801F2729_h1E5C != 0 && D_80071C74_h1E5C < 0x63) {
        for (i = 0; i < 0x2C; i++) {
            func_801EF5F8_h1E5C(i);
        }
    }
    D_8006EBC8_h1E5C.w2DE0 += D_801F2714_h1E5C;
    if (D_8006EBC8_h1E5C.w2DE0 > 0x98967F) {
        D_8006EBC8_h1E5C.w2DE0 = 0x98967F;
    }
    for (i = 0; i < 6; i++) {
        if (D_801F5058_h1E5C[i] & 0x8000) {
            f = 1;
            for (j = 0; j < 0xC0; j++) {
                if (D_801F5048_h1E5C[i] != 0 && D_801F5048_h1E5C[i] == D_8006EBC8_h1E5C.h2B98[j]) {
                    D_8006EBC8_h1E5C.b2D18[j]++;
                    if (D_8006EBC8_h1E5C.b2D18[j] >= 100) {
                        D_8006EBC8_h1E5C.b2D18[j] = 99;
                    }
                    f = 0;
                    break;
                }
            }
            if (f) {
                for (j = 0; j < 0xC0; j++) {
                    if (D_801F5048_h1E5C[i] != 0 && D_8006EBC8_h1E5C.h2B98[j] == 0) {
                        D_8006EBC8_h1E5C.h2B98[j] = D_801F5048_h1E5C[i];
                        D_8006EBC8_h1E5C.b2D18[j] = 1;
                        break;
                    }
                }
            }
        } else {
            f = 1;
            for (j = 0; j < 0x180; j++) {
                if (D_801F5048_h1E5C[i] != 0 && D_801F5048_h1E5C[i] == D_8006EBC8_h1E5C.h2718[j]) {
                    D_8006EBC8_h1E5C.b2A18[j]++;
                    if (D_8006EBC8_h1E5C.b2A18[j] >= 100) {
                        D_8006EBC8_h1E5C.b2A18[j] = 99;
                    }
                    f = 0;
                    break;
                }
            }
            if (f) {
                for (j = 0; j < 0x180; j++) {
                    if (D_801F5048_h1E5C[i] != 0 && D_8006EBC8_h1E5C.h2718[j] == 0) {
                        D_8006EBC8_h1E5C.h2718[j] = D_801F5048_h1E5C[i];
                        D_8006EBC8_h1E5C.b2A18[j] = 1;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_h1E5C.h2B98[i] == 0) {
            D_8006EBC8_h1E5C.b2D18[i] = 0;
        }
        if (D_8006EBC8_h1E5C.b2D18[i] == 0) {
            D_8006EBC8_h1E5C.h2B98[i] = 0;
        }
        if (D_8006EBC8_h1E5C.b2D18[i] >= 100) {
            D_8006EBC8_h1E5C.b2D18[i] = 99;
        }
    }
    DrawSync_h1E5C(0);
    VSync_h1E5C(0);
    func_8003CCB0_h1E5C();
    func_8003B2E8_h1E5C();
    if ((D_8006EB5D_h1E5C & 3) == 0) {
        func_8003D504_h1E5C((s32)D_801F5030_h1E5C);
        func_8003D504_h1E5C(D_801F502C_h1E5C);
        func_80041C0C_h1E5C(D_8006EB18_h1E5C);
        func_8003D504_h1E5C(D_8006EB18_h1E5C);
    }
    DrawSync_h1E5C(0);
    VSync_h1E5C(0);
    DrawSync_h1E5C(0);
    VSync_h1E5C(0);
    SetDispMask_h1E5C(1);
}

typedef struct { s16 x, y, w, h; } Rc_h23F0;
typedef struct { u8 p[0xC]; s32 wC; } Pd_h23F0;
extern void ClearImage_h23F0(Rc_h23F0 *, s32, s32, s32) asm("ClearImage");
extern Pd_h23F0 D_8007E9E8_h23F0 asm("D_8007E9E8");
extern s32 D_8006B3E8_h23F0 asm("D_8006B3E8");
extern s32 D_801F5EA4_h23F0 asm("D_801F5EA4");
extern void func_8002BC2C_h23F0(void *) asm("func_8002BC2C");
extern void func_801EC7E8_h23F0() asm("func_801EC7E8");
extern void func_801ECAEC_h23F0() asm("func_801ECAEC");
extern u8 D_8006B43E_h23F0 asm("D_8006B43E");
extern u8 D_801F2998_h23F0 asm("D_801F2998");
extern u8 D_8006EBC1_h23F0 asm("D_8006EBC1");
extern u16 D_8006EBBE_h23F0 asm("D_8006EBBE");
extern u8 D_801F2726_h23F0 asm("D_801F2726");
extern void SetDispMask_h23F0(s32) asm("SetDispMask");
extern void func_8002E430_h23F0(s32, s32, s32, s32, s32) asm("func_8002E430");
extern void func_8002E2EC_h23F0(s32, s32, s32, s32, s32) asm("func_8002E2EC");
extern void func_801ECD60_h23F0() asm("func_801ECD60");
extern void func_801EB008_h23F0(s32) asm("func_801EB008");
extern void func_801EBED4_h23F0() asm("func_801EBED4");
extern void func_801EBF9C_h23F0() asm("func_801EBF9C");
extern u8 D_801F272A_h23F0 asm("D_801F272A");
extern void *D_8007ED6C_h23F0 asm("D_8007ED6C");
extern void SetRotMatrix_h23F0(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h23F0(void *) asm("SetTransMatrix");
extern void func_801ECDC0_h23F0() asm("func_801ECDC0");
extern u8 func_801F1D00_h23F0() asm("func_801F1D00");
extern s32 D_801F271C_h23F0 asm("D_801F271C");
extern s32 func_80044DD4_h23F0() asm("func_80044DD4");
extern void func_801F1E5C_h23F0() asm("func_801F1E5C");
void func_801F23F0(void) {
    Rc_h23F0 r;
    u8 k = 1;

    r.x = 0x200;
    r.y = 0x100;
    r.w = 0xC0;
    r.h = 0x100;
    ClearImage_h23F0(&r, 0, 0, 0);
    D_801F5EA4_h23F0 = D_8006B3E8_h23F0;
    D_8006B3E8_h23F0 = 0x3F;
    D_8007E9E8_h23F0.wC = 0;
    func_8002BC2C_h23F0(&D_8007E9E8_h23F0);
    func_801EC7E8_h23F0();
    D_8006B43E_h23F0 = 0;
    func_801ECAEC_h23F0();
    D_801F2998_h23F0 = 0;
    if (D_8006EBC1_h23F0 == 1 || D_8006EBC1_h23F0 == 3 || D_8006EBC1_h23F0 == 4 || D_8006EBBE_h23F0 == 0x1DD) {
        D_801F2726_h23F0 = 0;
        SetDispMask_h23F0(0);
    }
    func_8002E430_h23F0(0x40, 0x40, 0x40, 3, 0);
    func_8002E430_h23F0(0, 0, 0, -1, 0x3C);
    func_8002E2EC_h23F0(0, 0, 0, -1, 0);
    func_801ECD60_h23F0();
    func_801EB008_h23F0(0x47);
    func_801EBED4_h23F0();
    func_801EBF9C_h23F0();
    func_801EBED4_h23F0();
    func_801EBF9C_h23F0();
    func_801EBED4_h23F0();
    func_801EBF9C_h23F0();
    D_801F272A_h23F0 = 0;
    while (k) {
        func_801EBED4_h23F0();
        SetRotMatrix_h23F0(D_8007ED6C_h23F0);
        SetTransMatrix_h23F0(D_8007ED6C_h23F0);
        func_801ECDC0_h23F0();
        k = func_801F1D00_h23F0();
        func_801EBF9C_h23F0();
        D_801F271C_h23F0++;
    }
    while (func_80044DD4_h23F0() != 0) {
    }
    func_801F1E5C_h23F0();
    D_8006B3E8_h23F0 = D_801F5EA4_h23F0;
}

INCLUDE_RODATA("asm/ov_result/nonmatchings/result_801EA000", D_801F2704);
