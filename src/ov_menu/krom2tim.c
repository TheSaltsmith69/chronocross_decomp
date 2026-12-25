#include "common.h"

/* Size of the buffer needed for a text; newlines round up to 16 characters. */
s32 GetTimSize(u8 *text) {
    s32 n = 0;
    s32 imageSize;

    while (*text != 0 && n < 0x100) {
        if (*text == 10) {
            n = (n / 16 + 1) * 16;
            text++;
        } else {
            if ((u8)(*text + 0x7F) < 0x18) {
                text += 2;
            } else {
                text++;
            }
            n++;
        }
    }
    if (n < 0x10) {
        imageSize = n * 32;
    } else {
        imageSize = ((n - 1) / 16 + 1) * 512;
    }
    return (imageSize + 0x10) * 4;
}

extern void bzero(void *, s32);
extern s32 func_803152B4(s32);
extern u8 *Krom2RawAdd(s32);
extern s32 func_80314D88(s32);
extern void bcopy(void *, void *, s32);
extern void printfStub(char *, ...);
/* Draw a line of 15x15 kanji ROM glyphs into a 4-bit TIM image. */
s32 Krom2Tim(u8 *text, s32 *buf, s32 imageX, s32 imageY, s32 clutX, s32 clutY, s32 nclutRows, s32 nclutColors) {
    struct { u16 img[0x100][16]; u16 out[0x8000]; } w;
    s32 i, j, count, n, k, nwords, more, x;
    u16 code;
    u8 *g;
    u16 *dots;

    n = 0;
    bzero(w.img, 0x2000);
    bzero(w.out, 0x10000);
    k = 0;
    while (*text != 0 && n < 0x100) {
        if (*text == 10) {
            n = (n / 16 + 1) * 16;
            text++;
        } else {
            if ((u8)(*text - 0x81) < 0x18) {
                code = (text[0] << 8) | text[1];
                text += 2;
            } else {
                code = func_803152B4(*text);
                if (code == 0) {
                    return -1;
                }
                text++;
            }
            if ((u16)(code - 0x8140) < 0x37F) {
                g = Krom2RawAdd(0x8140);
            } else if ((u16)(code - 0x889F) < 0xFD4) {
                g = Krom2RawAdd(0x889F);
            } else {
                printfStub("bad sjis code 0x%x\n", code);
                return -1;
            }
            bcopy(g + func_80314D88(code) * 30, w.img[n], 0x1E);
            n++;
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            for (count = 0; count < 16; count++, k += 4) {
                x = i * 16 + count;
                more = x < n;
                if (more) {
                    dots = (u16 *)(j * 2 + (x * 32 + (s32)w.img));
                    w.out[k] = (((*dots >> 7) & 1)) | (((*dots >> 6) & 1) << 4) | (((*dots >> 5) & 1) << 8) | (((*dots >> 4) & 1) << 12);
                    w.out[1 + k] = (((*dots >> 3) & 1)) | (((*dots >> 2) & 1) << 4) | (((*dots >> 1) & 1) << 8) | ((*dots & 1) << 12);
                    w.out[2 + k] = (((*dots >> 15) & 1)) | (((*dots >> 14) & 1) << 4) | (((*dots >> 13) & 1) << 8) | (((*dots >> 12) & 1) << 12);
                    w.out[3 + k] = (((*dots >> 11) & 1)) | (((*dots >> 10) & 1) << 4) | (((*dots >> 9) & 1) << 8) | (((*dots >> 8) & 1) << 12);
                }
            }
        }
        if (!more) {
            break;
        }
    }
    if (n < 0x10) {
        nwords = n * 32;
    } else {
        nwords = ((n - 1) / 16 + 1) * 512;
    }
    bzero(buf, (nwords + 0x10) * 4);
    buf[0] = 0x10;
    buf[1] = 8;
    buf[2] = 0x2C;
    buf[3] = (clutY << 16) | clutX;
    buf[4] = 0x10010;
    buf[5] = (nclutRows << 16) | nclutColors;
    buf[13] = (nwords + 3) * 4;
    buf[14] = (imageY << 16) | imageX;
    buf[15] = (((n - 1) / 16 + 1) << 20) | (n < 0x11 ? ((n - 1) % 16 + 1) * 4 : 0x40);
    if (n < 0x10) {
        x = 0;
        count = 0;
        for (j = 0; j < nwords; j++, x += 2) {
            if (x % 64 >= n * 4) {
                count++;
                x = count * 64;
            }
            buf[0x10 + j] = w.out[x] | (w.out[1 + x] << 16);
        }
        return 0;
        printfStub("bad sjis code 0x%x\n", code);
        return -1;
    } else {
        for (j = 0; j < nwords * 2; j += 2) {
            buf[0x10 + j / 2] = w.out[j] | (w.out[1 + j] << 16);
        }
    }
    return 0;
}
