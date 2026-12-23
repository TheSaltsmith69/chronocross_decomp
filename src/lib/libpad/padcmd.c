#include "common.h"

void _padSetAct(u8 *p, u8 *act, s32 len) {
    *(u8 **)(p + 0x28) = act;
    p[0x34] = len;
}

void _padSetCmd(u8 *p, s32 cmd, u8 *buf, s32 len) {
    p[0x37] = cmd;
    *(u8 **)(p + 0x2C) = buf;
    p[0x36] = len;
}

void func_800156D8_s(u8 *) asm("func_800156D8");
void func_800156EC_s(u8 *, s32) asm("func_800156EC");
void func_8001572C_s(u8 *, s32) asm("func_8001572C");
void _padSendAtLoadInfo(u8 *p) {
    switch (p[0x46]) {
    case 2:
        func_800156D8_s(p);
        break;
    case 3:
        func_800156EC_s(p, p[0xE4]);
        break;
    case 4:
        func_8001572C_s(p, p[0x47]);
        break;
    }
}

typedef struct { u8 b0, m, n, len, b4; } Act_hInfo;
typedef struct { u8 len; u8 *ptr; } Aln_hInfo;
typedef struct Pd_hInfo { u16 *w0; Act_hInfo *w4; u8 *w8; struct Pd_hInfo *wC; u8 p10[0x27]; u8 b37; s32 w38; u8 *w3C; u8 *w40; volatile u8 b44; u8 b45, b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_hInfo;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_hInfo;
typedef struct { volatile s32 s, m; } Irq_hInfo;
extern Sio_hInfo *D_80063FCC_hInfo asm("D_80063FCC");
extern Irq_hInfo *D_80063FC8_hInfo asm("D_80063FC8");
extern s32 D_80063FAC_hInfo asm("D_80063FAC");
extern s32 D_80063FA8_hInfo asm("D_80063FA8");
extern s32 D_80063FC0_hInfo[] asm("D_80063FC0");
extern Pd_hInfo *D_80063F9C_hInfo asm("D_80063F9C");
extern s32 D_80063F30_hInfo asm("D_80063F30");
extern Sio_hInfo *D_80063F34_hInfo asm("D_80063F34");
extern s32 D_80063F3C_hInfo asm("D_80063F3C");
extern u32 D_8006EA60_hInfo asm("D_8006EA60");
extern u32 D_8006EA64_hInfo asm("D_8006EA64");
extern u8 *D_8006E7C0_hInfo asm("D_8006E7C0");
extern s32 (*D_80063F68_hInfo)(s32) asm("D_80063F68");
extern void (*D_80063F6C_hInfo)(Pd_hInfo *) asm("D_80063F6C");
extern s32 (*D_80063F70_hInfo)(Pd_hInfo *, s32) asm("D_80063F70");
extern void (*D_80063F74_hInfo)(Pd_hInfo *) asm("D_80063F74");
extern void (*D_80063F88_hInfo)(Pd_hInfo *) asm("D_80063F88");
extern void (*D_80063F8C_hInfo)(Pd_hInfo *) asm("D_80063F8C");
extern s32 _padGetActSize_hInfo(Pd_hInfo *) asm("_padGetActSize");
extern void func_80014EAC_hInfo(Pd_hInfo *, void *) asm("func_80014EAC");
extern void setRC2wait_hInfo(s32) asm("setRC2wait");
extern s32 func_800185F4_hInfo(void) asm("func_800185F4");
extern s32 func_80016F60_hInfo(void) asm("func_80016F60");
extern void _padWaitRXready_hInfo(void) asm("_padWaitRXready");
extern s32 func_80016CE8_hInfo(Pd_hInfo *, s32) asm("func_80016CE8");
extern s32 func_80016AD8_hInfo(Pd_hInfo *, s32) asm("func_80016AD8");
s32 _padRecvAtLoadInfo(Pd_hInfo *p) {
    u16 v;
    s32 n;

    switch (p->b46) {
    case 2:
        if (p->w3C[7] != 0) {
            return 0;
        }
        if (p->bE3 == p->w3C[3] && p->bE4 == p->w3C[4] && p->bE9 == p->w3C[5] && p->bEA == p->w3C[6]) {
            p->hEE = 0;
        } else {
            p->hEE = 0xFFFF;
        }
        p->bE3 = p->w3C[3];
        p->bE4 = p->w3C[4];
        p->hE6 = 0;
        p->bE9 = p->w3C[5];
        p->bEA = p->w3C[6];
        p->hEC = 0;
        if (p->hEE != 0) {
            return 0;
        }
        p->bEB = 0;
        break;
    case 3:
        if (p->w3C[2] != 0) {
            goto zero;
        }
        if (p->w3C[3] != 0) {
            goto zero;
        }
        p->hE6 = v = p->w3C[5] + (p->w3C[4] << 8);
        if (p->hEE != v) {
            p->hEE = v;
        zero:
            return 0;
        }
        p->hEE = 0xFFFF;
        p->bEB = 0;
        p->b47 = 0;
        break;
    case 4:
        if (p->w3C[2] != 0) {
            goto zero;
        }
        if (p->w3C[3] != 0) {
            goto zero;
        }
        n = p->hEC;
        n += 8;
        n += (p->w3C[4] + 3) & 0x1FC;
        p->hEC = n;
        if (++p->b47 < p->bEA) {
            goto zero;
        }
        if (_padGetActSize_hInfo(p) > 0x80) {
            D_80063F6C_hInfo(p);
            p->b46 = 0xFE;
            p->b49 = 2;
            goto zero;
        }
        if (p->hEE != p->hEC) {
            p->hEE = p->hEC;
            p->b47 = 0;
            p->hEC = 0;
            return 0;
        }
        p->hEE = 0;
        p->bEB = 0;
        p->b46 = 0xFF;
        func_80014EAC_hInfo(p, p->b63);
        p->b46 = 2;
        goto zero;
    }
    return 1;
}

s32 _padGetActSize(u8 *p) {
    s32 a = ((p[0xE3] + 1) >> 1) << 2;
    s32 b = ((p[0xE9] * 5 + 3) & 0xFFC) + 4;
    return a + b + *(u16 *)(p + 0xEC);
}

typedef struct { s32 w0, w4, w8; s32 pC[2]; void *w14, *w18; u8 p1[0x2A]; u8 b46, b47, b48, b49; u8 p4A[0x99]; u8 bE3; u8 pE4[5]; u8 bE9; } Pd_h4EAC;
extern s32 (*D_80063F84_h4EAC)(Pd_h4EAC *) asm("D_80063F84");
extern void func_80014F80_h4EAC(void) asm("func_80014F80");
extern void func_80015028_h4EAC(void) asm("func_80015028");
s32 func_80014EAC(Pd_h4EAC *p, s32 n) {
    s32 a;
    if (n == 0 || p->w4 != 0 || D_80063F84_h4EAC(p) != 0) {
        return 0;
    }
    a = ((n + 3) >> 2) * 4;
    p->b49 = 4;
    p->w0 = a;
    p->b46 = 1;
    p->b47 = 0;
    p->w14 = func_80014F80_h4EAC;
    p->w18 = func_80015028_h4EAC;
    a += ((p->bE3 + 1) >> 1) * 4;
    p->w4 = a;
    a += (p->bE9 * 5 + 3) & 0xFFC;
    p->w8 = a;
    return 1;
}

void func_800156EC_f(u8 *, s32) asm("func_800156EC");
void func_8001570C_f(u8 *, s32) asm("func_8001570C");
void func_8001572C_f(u8 *, s32) asm("func_8001572C");
void func_8001574C_f(u8 *) asm("func_8001574C");
void func_80014F80(u8 *p) {
    switch (p[0x46]) {
    case 2:
        func_800156EC_f(p, p[0x47]);
        break;
    case 3:
        func_8001570C_f(p, p[0x47]);
        break;
    case 4:
        if (p[0x48] == 0) {
            func_8001572C_f(p, p[0x47]);
        } else {
            func_8001574C_f(p);
        }
        break;
    }
}

typedef struct { u8 b0, m, n, len, b4; } Act_h5028;
typedef struct { u8 len; u8 *ptr; } Aln_h5028;
typedef struct Pd_h5028 { u16 *w0; Act_h5028 *w4; u8 *w8; struct Pd_h5028 *wC; u8 p10[0x27]; u8 b37; s32 w38; u8 *w3C; u8 *w40; volatile u8 b44; u8 b45, b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h5028;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h5028;
typedef struct { volatile s32 s, m; } Irq_h5028;
extern Sio_h5028 *D_80063FCC_h5028 asm("D_80063FCC");
extern Irq_h5028 *D_80063FC8_h5028 asm("D_80063FC8");
extern s32 D_80063FAC_h5028 asm("D_80063FAC");
extern s32 D_80063FA8_h5028 asm("D_80063FA8");
extern s32 D_80063FC0_h5028[] asm("D_80063FC0");
extern Pd_h5028 *D_80063F9C_h5028 asm("D_80063F9C");
extern s32 D_80063F30_h5028 asm("D_80063F30");
extern Sio_h5028 *D_80063F34_h5028 asm("D_80063F34");
extern s32 D_80063F3C_h5028 asm("D_80063F3C");
extern u32 D_8006EA60_h5028 asm("D_8006EA60");
extern u32 D_8006EA64_h5028 asm("D_8006EA64");
extern u8 *D_8006E7C0_h5028 asm("D_8006E7C0");
extern s32 (*D_80063F68_h5028)(s32) asm("D_80063F68");
extern void (*D_80063F6C_h5028)(Pd_h5028 *) asm("D_80063F6C");
extern s32 (*D_80063F70_h5028)(Pd_h5028 *, s32) asm("D_80063F70");
extern void (*D_80063F74_h5028)(Pd_h5028 *) asm("D_80063F74");
extern void (*D_80063F88_h5028)(Pd_h5028 *) asm("D_80063F88");
extern void (*D_80063F8C_h5028)(Pd_h5028 *) asm("D_80063F8C");
extern s32 _padGetActSize_h5028(Pd_h5028 *) asm("_padGetActSize");
extern void func_80014EAC_h5028(Pd_h5028 *, void *) asm("func_80014EAC");
extern void setRC2wait_h5028(s32) asm("setRC2wait");
extern s32 func_800185F4_h5028(void) asm("func_800185F4");
extern s32 func_80016F60_h5028(void) asm("func_80016F60");
extern void _padWaitRXready_h5028(void) asm("_padWaitRXready");
extern s32 func_80016CE8_h5028(Pd_h5028 *, s32) asm("func_80016CE8");
extern s32 func_80016AD8_h5028(Pd_h5028 *, s32) asm("func_80016AD8");
static __inline__ s32 lo_h5028(s32 x) { return x & 0x7F; }
static __inline__ s32 h7_h5028(s32 x) { return x >> 7; }
s32 func_80015028(Pd_h5028 *p) {
    Act_h5028 *a;
    Aln_h5028 *q;
    u8 *s;
    s32 n;

    switch (p->b46) {
    case 2:
        if (p->w3C[2] != 0 || p->w3C[3] != 0) {
            return 0;
        }
        p->w0[p->b47] = p->w3C[5] + (p->w3C[4] << 8);
        if (p->hEE != p->w0[p->b47]) {
            p->hEE = p->w0[p->b47];
            return 0;
        }
        p->hEE = 0;
        p->bEB = 0;
        p->b47++;
        if (p->b47 < p->bE3) {
            return 0;
        }
        p->b47 = 0;
        break;
    case 3:
        if (p->w3C[2] != 0 || p->w3C[3] != 0) {
            return 0;
        }
        a = &p->w4[p->b47];
        if (a->b0 == p->w3C[4] && a->m == lo_h5028(((volatile u8 *)p->w3C)[5]) && a->n == p->w3C[6] && a->len == p->w3C[7] && a->b4 == h7_h5028(p->w3C[5])) {
            p->hEE = 0;
        } else {
            p->hEE = 0xFFFF;
        }
        a->b0 = p->w3C[4];
        a->m = lo_h5028(p->w3C[5]);
        a->n = p->w3C[6];
        a->len = p->w3C[7];
        a->b4 = h7_h5028(p->w3C[5]);
        if (p->hEE != 0) {
            return 0;
        }
        p->bEB = 0;
        p->b47++;
        if (p->b47 < p->bE9) {
            return 0;
        }
        p->b47 = 0;
        p->b48 = 0;
        break;
    case 4:
        if (p->w3C[2] != 0) {
            p->b48 = 0;
            return 0;
        }
        q = (Aln_h5028 *)p->w8 + p->b47;
        if (p->b48 == 0) {
            n = 3;
            q->len = p->b48 = p->w3C[4];
            s = p->w3C + 5;
            if (p->b47 == 0) {
                D_8006E7C0_h5028 = q->ptr = p->w8 + p->bEA * 8;
            } else {
                D_8006E7C0_h5028 = q->ptr = q[-1].ptr + ((q[-1].len + 3) & 0x1FC);
            }
        } else {
            n = 5;
            s = p->w3C + 3;
        }
        for (n--; n != -1; n--) {
            if (p->b48 == 0) {
                break;
            }
            if (D_8006E7C0_h5028 >= &p->bE3) {
                p->b47 = 0;
                p->b48 = 0;
                return 0;
            }
            if (*D_8006E7C0_h5028 != *s) {
                p->hEE = 0xFFFF;
            }
            *D_8006E7C0_h5028++ = *s++;
            p->b48--;
        }
        if (p->b48 != 0) {
            return 0;
        }
        if (p->hEE != 0) {
            p->hEE = 0;
            p->b48 = 0;
            return 0;
        }
        p->b47++;
        if (p->b47 >= p->bEA) {
            p->b49 = 6;
            p->b46 = 0xFE;
            p->bEB = 0;
            return 0;
        }
        p->b48 = 0;
        p->bEB = 0;
        return 0;
    }
    return 1;
}

extern s32 (*D_80063F84_p)(u8 *) asm("D_80063F84");
void func_800154A4_p(void) asm("func_800154A4");
void func_80015488_p(void) asm("func_80015488");
s32 _padSetActAlign(u8 *p, void *data) {
    if (D_80063F84_p(p) != 0) {
        return 0;
    }
    p[0x46] = 1;
    *(void **)(p + 0x14) = func_80015488_p;
    *(void **)(p + 0x20) = data;
    *(void **)(p + 0x18) = func_800154A4_p;
    return 1;
}

void func_80015488(u8 *p) {
    p[0x37] = 0x4D;
    p[0x36] = 6;
    *(s32 *)(p + 0x2C) = *(s32 *)(p + 0x20);
}

typedef struct { s32 w0; u8 *w4; s32 p8[6]; u8 *w20; u8 p24[0x22]; u8 b46; u8 p47[0x16]; u8 b5D[6]; u8 p63[0x86]; u8 bE9; } Pd_h54A4;

s32 func_800154A4(Pd_h54A4 *p) {
    s32 i, j, n, k;
    u8 *q;
    for (i = 0; i < p->bE9; i++) {
        q = p->w20;
        k = 0;
        for (j = 5; j >= 0; j--) {
            if (*q++ == i) {
                k++;
            }
        }
        n = p->w4[i * 5 + 2];
        q = p->w20;
        if (n == 0) {
            n = 1;
        }
        for (j = 0; j < 6; j++) {
            if (*q++ == i) {
                if (k < n) {
                    p->b5D[j] = 0xFF;
                    k--;
                } else {
                    p->b5D[j] = i;
                }
            }
        }
    }
    p->b46 = 0xFE;
    return 0;
}

typedef struct { s32 w0[5]; void *w14, *w18; u8 p1[0x2A]; u8 b46; u8 p47[10]; u8 b51, b52, b53; u8 p54[0x90]; u8 bE4; } Pd_hMode;
extern s32 (*D_80063F84_hMode)(Pd_hMode *) asm("D_80063F84");
extern void func_80015604_hMode(void) asm("func_80015604");
extern void func_80015658_hMode(void) asm("func_80015658");
s32 _padSetMainMode(p, mode, lock) Pd_hMode *p; u8 mode; u8 lock; {
    if (D_80063F84_hMode(p) != 0) {
        return 0;
    }
    p->b46 = 1;
    p->w14 = func_80015604_hMode;
    p->w18 = func_80015658_hMode;
    p->b51 = mode;
    p->b52 = lock;
    p->b53 = mode == p->bE4;
    return 1;
}

void func_80015604(u8 *arg0)
{
  unsigned int new_var;
  u8 temp_v1;
  temp_v1 = *((u8 *) (arg0 + 0x46));
  switch (temp_v1)
  {
    case 2:
      new_var = *((u8 *) (arg0 + 0x46));
      *((s8 *) (arg0 + 0x37)) = 0x44;
      *((u8 **) (arg0 + 0x2C)) = (u8 *) (arg0 + 0x51);
      *((u8 *) (arg0 + 0x36)) = new_var;
      return;

    case 3:
      *((s8 *) (arg0 + 0x37)) = 0x4D;
      *((u8 **) (arg0 + 0x2C)) = (u8 *) (arg0 + 0x5D);
      *((u8 *) (arg0 + 0x36)) = 6U;
      return;

  }

}

extern void (*D_80063F6C_p)(void) asm("D_80063F6C");
s32 func_80015658(u8 *p) {
    if (p[0x53] != 0) {
        if (p[0x46] == 2) {
            return 1;
        }
        p[0x46] = 0xFE;
    } else {
        D_80063F6C_p();
    }
    return 0;
}

void _padCmdParaMode(u8 *p, s32 mode) {
    p[0x37] = 0x43;
    *(u8 **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

void func_800156D8(u8 *p) {
    p[0x37] = 0x45;
    *(s32 *)(p + 0x2C) = 0;
    p[0x36] = 0;
}

void func_800156EC(u8 *p, s32 mode) {
    p[0x37] = 0x4C;
    *(u8 **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

void func_8001570C(u8 *p, s32 mode) {
    p[0x37] = 0x46;
    *(u8 **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

void func_8001572C(u8 *p, s32 mode) {
    p[0x37] = 0x47;
    *(u8 **)(p + 0x2C) = p + 0x24;
    p[0x24] = mode;
    p[0x36] = 1;
}

void func_8001574C(u8 *p) {
    p[0x37] = 0x4B;
    *(s32 *)(p + 0x2C) = 0;
    p[0x36] = 0;
}
