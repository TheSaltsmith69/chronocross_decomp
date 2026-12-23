#include "common.h"

/* Size of the buffer needed for a text; newlines round up to 16 characters. */
s32 func_801D2804(u8 *s) {
    s32 n = 0;
    s32 m;

    while (*s != 0 && n < 0x100) {
        if (*s == 10) {
            n = (n / 16 + 1) * 16;
            s++;
        } else {
            if ((u8)(*s + 0x7F) < 0x18) {
                s += 2;
            } else {
                s++;
            }
            n++;
        }
    }
    if (n < 0x10) {
        m = n * 32;
    } else {
        m = ((n - 1) / 16 + 1) * 512;
    }
    return (m + 0x10) * 4;
}

extern s32 func_801D28B0_h28B0(u8 *, s32 *, s32, s32, s32, s32, s32, s32) asm("func_801D28B0");
extern void bzero_h28B0(void *, s32) asm("bzero");
extern s32 func_803152B4_h28B0(s32) asm("func_803152B4");
extern u8 *Krom2RawAdd_h28B0(s32) asm("Krom2RawAdd");
extern s32 func_80314D88_h28B0(s32) asm("func_80314D88");
extern void bcopy_h28B0(void *, void *, s32) asm("bcopy");
extern void func_80043B28_h28B0(char *, ...) asm("func_80043B28");
/* Draw a line of 15x15 kanji ROM glyphs into a 4-bit TIM image. */
s32 func_801D28B0_h28B0(u8 *s, s32 *buf, s32 px, s32 py, s32 cx, s32 cy, s32 cn, s32 cw) {
    struct { u16 img[0x100][16]; u16 out[0x8000]; } w;
    s32 i, j, m, n, k, sz, more, x, row;
    u16 code;
    u8 *g;
    u16 *q;

    n = 0;
    bzero_h28B0(w.img, 0x2000);
    bzero_h28B0(w.out, 0x10000);
    k = 0;
    while (*s != 0 && n < 0x100) {
        if (*s == 10) {
            n = (n / 16 + 1) * 16;
            s++;
        } else {
            if ((u8)(*s - 0x81) < 0x18) {
                code = (s[0] << 8) | s[1];
                s += 2;
            } else {
                code = func_803152B4_h28B0(*s);
                if (code == 0) {
                    goto bad;
                }
                s++;
            }
            if ((u16)(code - 0x8140) < 0x37F) {
                g = Krom2RawAdd_h28B0(0x8140);
            } else if ((u16)(code - 0x889F) < 0xFD4) {
                g = Krom2RawAdd_h28B0(0x889F);
            } else {
                goto err;
            }
            bcopy_h28B0(g + func_80314D88_h28B0(code) * 30, w.img[n], 0x1E);
            n++;
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            for (m = 0; m < 16; m++, k += 4) {
                x = i * 16 + m;
                more = x < n;
                if (more) {
                    q = (u16 *)(j * 2 + (x * 32 + (s32)w.img));
                    w.out[k] = (((*q >> 7) & 1)) | (((*q >> 6) & 1) << 4) | (((*q >> 5) & 1) << 8) | (((*q >> 4) & 1) << 12);
                    w.out[1 + k] = (((*q >> 3) & 1)) | (((*q >> 2) & 1) << 4) | (((*q >> 1) & 1) << 8) | ((*q & 1) << 12);
                    w.out[2 + k] = (((*q >> 15) & 1)) | (((*q >> 14) & 1) << 4) | (((*q >> 13) & 1) << 8) | (((*q >> 12) & 1) << 12);
                    w.out[3 + k] = (((*q >> 11) & 1)) | (((*q >> 10) & 1) << 4) | (((*q >> 9) & 1) << 8) | (((*q >> 8) & 1) << 12);
                }
            }
        }
        if (!more) {
            break;
        }
    }
    if (n < 0x10) {
        sz = n * 32;
    } else {
        sz = ((n - 1) / 16 + 1) * 512;
    }
    bzero_h28B0(buf, (sz + 0x10) * 4);
    buf[0] = 0x10;
    buf[1] = 8;
    buf[2] = 0x2C;
    buf[3] = (cy << 16) | cx;
    buf[4] = 0x10010;
    buf[5] = (cn << 16) | cw;
    buf[13] = (sz + 3) * 4;
    buf[14] = (py << 16) | px;
    buf[15] = (((n - 1) / 16 + 1) << 20) | (n < 0x11 ? ((n - 1) % 16 + 1) * 4 : 0x40);
    if (n < 0x10) {
        x = 0;
        m = 0;
        for (j = 0; j < sz; j++, x += 2) {
            if (x % 64 >= n * 4) {
                m++;
                x = m * 64;
            }
            buf[0x10 + j] = w.out[x] | (w.out[1 + x] << 16);
        }
        return 0;
err:
        func_80043B28_h28B0("bad sjis code 0x%x\n", code);
bad:
        return -1;
    } else {
        for (j = 0; j < sz * 2; j += 2) {
            buf[0x10 + j / 2] = w.out[j] | (w.out[1 + j] << 16);
        }
    }
    return 0;
}
