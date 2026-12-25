#include "battle.h"
#include "game.h"
#include "battle_effect.h"
#include "game/particle_parts.h"

/* The developers' printf. */

/* Text of dbgPrintf. */
typedef union {
    SPRT_16 s;        /* the font is 8 x 8, but the packet looks the same */
    TILE t;
} TextPrim;
extern char gHexDigits[];             /* the digits */
extern u8 gDbgNoLetters;                 /* don't show letters, only what is behind them */
extern u8 gDbgNarrow;                 /* narrow letters */
extern u8 gDbgLetterWidth;                 /* their width */
extern volatile s32 gDbgPcFile;       /* a file on the PC that gets a copy, 0: none */
extern u8 gDbgBoxes;                 /* gray boxes behind the letters instead of a shadow */
extern DVECTOR gDbgPos;            /* where the next letter goes */
extern DVECTOR gDbgFontPos;            /* where the font is */
extern u8 gDbgFontLine;                 /* its line in the texture page */
extern u16 gDbgFontTPage, gDbgFontClut;    /* its texture page and colors */
extern char gDbgText[];
extern u32 *gDbgOt;
extern CVECTOR gDbgColor;
extern RECT gDbgWindow;
extern u8 *gToolsPacket;                /* next free packet of the developers' own buffer */

char *strcpy(char *dst, const char *src);
u32 strlen(const char *s);
s32 atoi(char *s);
void SetSprt8(void *p);               /* start a SPRT_8 */
void SetTile(void *p);                /* start a TILE */
s32 func_8031BA1C(s32 fd, void *src, s32 size);  /* write to a file on the PC */
void dbgPuts(char *str);

/* printf for the developers. %d %x %s; %b: TRUE! or FALSE, %B: ON! or OFF, %c: color of the text.
 * A width is possible, with a 0 in front of it as well. */
void dbgPrintf(char *fmt, ...) {
    char buf[0x80];
    char out[0x80];
    char *args;
    char *p;
    char *dst;
    char *q;
    char *s;
    char *t;
    u8 zero;
    u8 width;
    u8 c;
    u8 kind;
    s32 n;
    s32 i;
    s32 v;

#define nextArg(T) (args += 4, *(T *)(args - 4))
    zero = 0;
    *(u32 *)&gDbgColor = 0x80808080;
    args = (char *)&fmt + 4;
    p = fmt;
    dst = gDbgText;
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
            kind = *p;
            *t = 0;
            width = atoi(buf);
            strcpy(out, "");
            p++;
            switch (kind) {
            case 'C':
                do { /* FAKE: only steers register allocation */
                    v = nextArg(s32);
                } while (0);
                *(u32 *)&gDbgColor = v;
                break;
            case 'c':
                v = nextArg(s32);
                *(u32 *)&gDbgColor = v;
                break;
            case 'B':
                v = nextArg(s32);
                if (v) {
                    strcpy(out, "ON!");
                } else {
                    strcpy(out, "OFF");
                }
                break;
            case 'b':
                v = nextArg(s32);
                if (v) {
                    strcpy(out, "TRUE!");
                } else {
                    strcpy(out, "FALSE");
                }
                break;
            case 'S':
            case 's':
                strcpy(out, nextArg(char *));
                break;
            case 'X':
            case 'x':
                v = nextArg(s32);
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
                    *q++ = gHexDigits[(u32)v >> 28];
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
                v = nextArg(s32);
                numberToText(v, buf, 8, 0, '0');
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
    dbgPuts(gDbgText);
}

/* Take a packet for text: with the tools for tests there is another buffer for it. */
#define nextTextPacket(p, size) \
    if (gDevMachine != 0) { \
        p = (TextPrim *)gToolsPacket; \
        gToolsPacket = (u8 *)p + size; \
    } else { \
        p = (TextPrim *)gPacket; \
        gPacket = (u8 *)p + size; \
    }

/* Show a text at the place where the last one ended. */
void dbgPuts(char *str) {
    s32 step, n;
    u32 e;
    u32 ch;
    u32 bt;
    u32 k;
    u32 c;
    TextPrim *p, *q;
    u8 *s;

    if (gDbgPcFile != 0) {
        func_8031BA1C(gDbgPcFile, str, strlen(str));
    }
    step = 8;
    if (gDbgNarrow != 0) {
        step = 6;
    }
    s = str;
    while ((ch = *s) != 0) {
        c = ch;
        s++;
        switch (c & 0xFF) {
        case '\t':
            n = step * 4;
            gDbgPos.vx--;
            e = step * 4;
            gDbgPos.vx = (gDbgPos.vx + e) & ~e;
            break;
        case '\n':
            gDbgPos.vx = gDbgWindow.x;
            gDbgPos.vy += step;
            break;
        default:
            if ((c & 0xFF) == ' ') {
                gDbgPos.vx += step;
            } else if ((c & 0xFF) >= ' ') {
                if (gDbgWindow.x + gDbgWindow.w < gDbgPos.vx) {
                    gDbgPos.vx = gDbgWindow.x;
                    gDbgPos.vy += step;
                }
                if (gDevMachine == 0) {
                    p = (TextPrim *)gPacket;
                    gPacket = (u8 *)(p + 1);
                    if (gPacketEnd < gPacket) {
                        gPacket = (u8 *)p;
                        return;
                    }
                } else {
                    p = (TextPrim *)gToolsPacket;
                    gToolsPacket = (u8 *)(p + 1);
                }
                SetSprt8(p);
                SetSemiTrans(p, 0);
                p->s.r0 = gDbgColor.r;
                p->s.g0 = gDbgColor.g;
                p->s.b0 = gDbgColor.b;
                bt = c & 0x7F;
                c = (s8)bt;
                if (c >= 0x60) {
                    c = bt - 0x20;    /* no small letters */
                }
                e = c;
                k = e - 0x20;
                {
                    s32 a, u, v, clut;

                    a = k >> 5;
                    a &= 1;
                    u = (k & 0x1F) * 8;
                    v = ((k >> 3) & 8) + gDbgFontLine;
                    clut = gDbgFontClut + a + gDbgNarrow * 2;
                    p->s.u0 = u;
                    p->s.clut = clut;
                    p->s.v0 = v;
                }
                p->s.x0 = gDbgPos.vx;
                p->s.y0 = gDbgPos.vy;
                if (p->s.y0 > 0xE0) {
                    if (gDevMachine != 0) {
                        gToolsPacket -= sizeof(TextPrim);
                    } else {
                        gPacket -= sizeof(TextPrim);
                    }
                    break;
                }
                if (p->s.y0 < 0) {
                    if (gDevMachine != 0) {
                        gToolsPacket -= sizeof(TextPrim);
                    } else {
                        gPacket -= sizeof(TextPrim);
                    }
                    break;
                }
                if (gDbgNoLetters == 0) {
                    AddPrim(gDbgOt, p);
                }
                gDbgPos.vx += step;
                if (gDbgBoxes == 0) {
                    nextTextPacket(q, sizeof(TextPrim))
                    *q = *p;
                    SetShadeTex(q, 0);
                    q->s.r0 = 0;
                    q->s.g0 = 0;
                    q->s.b0 = 0;
                    q->s.x0++;
                    q->s.y0++;
                    AddPrim(gDbgOt, q);
                }
                if (gDbgBoxes != 0) {
                    nextTextPacket(q, sizeof(TextPrim))
                    SetTile(q);
                    SetSemiTrans(q, 1);
                    q->t.r0 = 0x60;
                    q->t.g0 = 0x60;
                    q->t.b0 = 0x60;
                    q->t.w = step;
                    q->t.h = step;
                    q->t.x0 = p->s.x0;
                    q->t.y0 = p->s.y0;
                    AddPrim(gDbgOt, q);
                }
                nextTextPacket(q, sizeof(DR_TPAGE))
                SetDrawTPage((DR_TPAGE *)q, 0, 0, gDbgFontTPage);
                AddPrim(gDbgOt, q);
            }
            break;
        }
    }
}

/* Start again at the top of the window. */
void dbgTextReset(void) {
    gDbgPcFile = 0;
    gDbgPos.vx = gDbgWindow.x;
    gDbgPos.vy = gDbgWindow.y;
}

/* Load the font to (x, y), its colors to the lines below. */
void dbgFontLoad(s32 x, s32 y) {
    gDbgFontPos.vx = x;
    gDbgFontPos.vy = y;
    gDbgFontClut = GetClut(x, y + 8);
    gDbgFontTPage = GetTPage(0, 2, x, y);
    gFontTim[0x98 / 2] = x;
    gFontTim[0x9A / 2] = y;
    gFontTim[0xC / 2] = x;
    gFontTim[0xE / 2] = y + 8;
    timLoad((s32 *)gFontTim);
}

/* The window for the text. */
void dbgTextWindow(s32 x, s32 y, s32 w, s32 h, s32 unused1, s32 unused2) {
    *(u32 *)&gDbgColor = 0x80808080;
    gDbgWindow.x = x;
    gDbgWindow.y = y;
    gDbgWindow.w = w;
    gDbgWindow.h = h;
    dbgSetNarrow(0);
}

/* Where the next text goes. */
DVECTOR dbgGetPos(void) {
    return gDbgPos;
}

/* ... and set it. */
void dbgSetPos(DVECTOR pos) {
    gDbgPos.vx = pos.vx;
    gDbgPos.vy = pos.vy;
}

/* Letters 6 pixels wide, not 8. */
void dbgSetNarrow(u8 narrow) {
    gDbgNarrow = narrow;
    if (narrow) {
        gDbgLetterWidth = 6;
    } else {
        gDbgLetterWidth = 8;
    }
}

/* The ordering table the text is drawn into. */
void dbgSetOt(u32 *ot) {
    gDbgOt = ot;
}

/* Are the debug letters narrow? */
u8 dbgIsNarrow(void) {
    return gDbgNarrow;
}
