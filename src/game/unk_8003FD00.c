#include "common.h"
#include "battle.h"
#include "game.h"

/* The pause screen. */

typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u32 ot[32];
} PauseBuffer;

extern char D_800622E8[];             /* "ver.build 5585 ...", the date is 2000-4-18 with 100 for the year */
extern u8 D_8006B3F9;                 /* 0: with the settings for tests */
extern u8 D_8006B43D;                 /* controller vibration is on */
extern u8 D_800724E4;                 /* the world map shows which world it is, home or another; story byte 0x52 */
extern u8 D_8007E788;                 /* that can be switched on and off; story byte 0x50 */
extern u32 *D_8007EC18;               /* where func_8002FE30 draws */
extern s32 D_8007EE10;                /* VSync(-1) at the last frame */
extern u8 *D_8007EE20[2];             /* packet buffers, see unk_8003CB78.c */
extern u8 *D_8007EE38;                /* start of the one in use */
extern s16 D_80086FC8;                /* angle for the color */

void func_8002BB70(s32 on);           /* set D_8006B43D */
void L8003F63C(void) asm(".L8003F63C");   /* soft reset */
void func_800404F4(u32 *ot);
void func_80040780(void);
void func_8004A4AC(u32);              /* stop the sound ... */
void func_8004A518(u32);              /* ... and go on */
s32 AverageZ3(s32 z0, s32 z1, s32 z2);
/* Developers' tools, not on the disc. */
void func_80336E48(void);
void func_803395E8(void);
/* Lets the developers' PC work (the library's name for it). */
#define pollhost() __asm__ volatile (".word 0x1000D")

/* Use another stack. */
#define pushStack(top) __asm__ ("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(top) : "t0", "memory")
#define popStack() __asm__ ("addiu $sp, $sp, 4\nlw $sp, 0($sp)\nnop" : : : "memory")

#define drawText(x, y, n) func_80042928(x, y, (s32)text, n, ot, 3, 0x808080);

/* Pause until start is pressed. The buffers for packets, which nobody needs now, keep what was in the video
 * memory where the grey picture goes. */
void func_8003FD00(void) {
    DRAWENV oldDraw;
    DISPENV oldDisp;
    PauseBuffer buffers[2];
    RECT r;
    u8 *oldBuffers[2];
    u8 *oldPacket, *oldEnd, *oldStart, *image;
    PauseBuffer *b;
    u32 *ot;
    s32 i, rumble;
    Resource *text;
    s32 x, y;

    rumble = 0;
    if ((u32)func_8003DC64(D_8007EE20[0]) > 0x37FFF) {
        D_8006B394 = 1;
        func_8004A4AC(0);
        DrawSync(0);
        D_8007E9E8[0].pressed = D_8007E9E8[0].held = 0xFFFF;
        VSync(0);
        r.x = 0;
        r.y = 0x100;
        r.w = 0x140;
        r.h = 0xE0;
        oldPacket = D_1F800014;
        oldEnd = D_1F80000C;
        oldStart = D_8007EE38;
        oldBuffers[0] = D_8007EE20[0];
        oldBuffers[1] = D_8007EE20[1];
        image = D_8007EE20[0];
        D_8007EE20[0] = image + 0x28000;
        D_8007EE20[1] = image + 0x2C000;
        StoreImage(&r, image);
        GetDrawEnv(&oldDraw);
        GetDispEnv(&oldDisp);
        D_1F800014 = D_8007EE20[0];
        pushStack(0x1F8003FC);
        func_80040780();
        popStack();
        SetDefDispEnv(&buffers[0].disp, 0x140, 0, 0x140, 0xE0);
        SetDefDrawEnv(&buffers[1].draw, 0x140, 0, 0x140, 0xE0);
        SetDefDrawEnv(&buffers[0].draw, 0, 0, 0x140, 0xE0);
        SetDefDispEnv(&buffers[1].disp, 0, 0, 0x140, 0xE0);
        for (i = 0; i != 2; i++) {
            buffers[i].disp.screen = oldDisp.screen;
            buffers[i].draw.isbg = 1;
            buffers[i].draw.dtd = 1;
            buffers[i].draw.r0 = 0x3C;
            buffers[i].draw.g0 = 0x78;
            buffers[i].draw.b0 = 0x78;
        }
        if (oldDisp.disp.x < 0x140) {
            b = &buffers[0];
            i = 0;
        } else {
            b = &buffers[1];
            i = 1;
        }
        text = func_80041F0C(3, 0x73756170 /* "paus" */);
        while (1) {
            b = b == &buffers[0] ? &buffers[1] : &buffers[0];
            ot = b->ot;
            ClearOTagR(ot, 0x20);
            i = 1 - i;
            func_8002B6C0();
            D_8007EE38 = D_1F800014 = D_8007EE20[i];
            D_1F80000C = D_8007EE38 + 0x2000;
            if (D_8006B3F7 == 0) {
                pollhost();
            }
            func_80030680();
            func_800404F4(ot);
            D_8007EC18 = ot;
            /* L1 L2 R1 R2 select start */
            if ((D_8007E9E8[0].raw & 0x90F) == 0x90F) {
                L8003F63C();
            }
            if (D_8006B3F9 == 0) {
                func_8002FE30("\n%s\n", D_800622E8);
                func_8002FE30("debug %B\n", D_8006B456);
                func_800307CC(1);
                if (D_8007E9E8[0].pressed & 0x10) {
                    if (D_8006B456 = (D_8006B456 == 0)) {
                        D_8006B457 = D_8006B456;
                    }
                }
                func_8002FE30("disp key %B\n\0\0\0" /* FAKE: padding, last string of the object */, D_8006B3EF);
                if (D_8007E9E8[0].pressed & 0x20) {
                    D_8006B3EF = D_8006B3EF == 0;
                }
            }
            if (D_8006B3F7 == 0 && (D_8007E9E8[0].pressed & 0x100)) {
                func_80336E48();
                func_803395E8();
            }
            if (D_8007E9E8[0].pressed & (PAD_LEFT | PAD_RIGHT)) {
                func_8002BB70(D_8006B43D == 0);
                if (PadInfoAct(0, -1, 1) == 0) {
                    D_8006B43D = 0;
                }
                if (D_8006B43D != 0) {
                    rumble = 0xE0;
                }
            }
            if (rumble != 0) {
                func_8002BB1C(&D_8007E9E8[0], 0, rumble);
                rumble -= 10;
                if (rumble < 0) {
                    rumble = 0;
                }
            }
            if (text != 0) {
                /* 1: pause, 2, 3: vibration on, off, 4, 5: name of the world on the map on, off */
                x = oldDisp.disp.w / 2;
                y = oldDisp.disp.h / 2;
                drawText(x, y - 0x14, 1)
                if (PadInfoAct(0, -1, 1) != 0) {
                    if (D_8006B43D != 0) {
                        drawText(x, y + 4, 2)
                    } else {
                        drawText(x, y + 4, 3)
                    }
                }
                if (D_8006B479 == 0 && D_8006EBC8.h2310[0] >= 0x34 && D_8007E788 != 0) {
                    if (D_800724E4 != 0) {
                        drawText(x, y + 0x18, 4)
                    } else {
                        drawText(x, y + 0x18, 5)
                    }
                    if (D_8007E9E8[0].pressed & (PAD_UP | PAD_DOWN)) {
                        D_800724E4 = D_800724E4 == 0;
                    }
                }
            }
            DrawSync(0);
            VSync(0);
            PutDispEnv(&b->disp);
            if (D_8007E9E8[0].pressed & PAD_START) {
                break;
            }
            PutDrawEnv(&b->draw);
            DrawOTag(&b->ot[31]);
        }
        /* go on with the buffer that was in use */
        if (b->draw.clip.x != oldDraw.clip.x) {
            b = b == &buffers[0] ? &buffers[1] : &buffers[0];
            ot = b->ot;
            ClearOTagR(ot, 0x20);
            i = 1 - i;
            D_8007EE38 = D_1F800014 = D_8007EE20[i];
            func_800404F4(ot);
            DrawSync(0);
            VSync(0);
            PutDispEnv(&oldDisp);
            PutDrawEnv(&oldDraw);
            if (D_8006B479 == 1) {
                DrawOTag(&b->ot[31]);
            }
        }
        DrawSync(0);
        D_1F800014 = oldPacket;
        D_1F80000C = oldEnd;
        D_8007EE38 = oldStart;
        r.x = 0;
        r.y = 0x100;
        r.w = 0x140;
        r.h = 0xE0;
        D_8007EE20[0] = oldBuffers[0];
        D_8007EE20[1] = oldBuffers[1];
        LoadImage(&r, image);
        DrawSync(0);
        D_8006B394 = 0;
        func_8004A518(0);
        D_8007EC18 = D_8007EE0C;
        D_8007EE10 = VSync(-1);
        VSync(0);
        func_8002B6C0();
    }
}

/* Draw the grey picture; its color changes all the time. */
void func_800404F4(u32 *ot) {
    RECT r;
    s32 unused[8];
    s32 tileW, w, h, tileH;
    s32 i, j;
    s32 red, blue;

    r.x = 0;
    r.y = 0x100;
    r.w = 0x140;
    r.h = 0xE0;
    w = 0x140;
    h = 0xE0;
    tileH = 7;
    tileW = 0x40;
    D_80086FC8 += 6;
    red = (func_80025114(D_80086FC8) + 0x1000) >> 7;
    blue = (func_80025044(D_80086FC8) + 0x1000) >> 7;
    for (i = 0; i < w / tileW; i++) {
        for (j = 0; j < h / tileH; j++) {
            s32 x, y;
            POLY_FT4 *p = (POLY_FT4 *)D_1F800014;

            D_1F800014 = (u8 *)(p + 1);
            x = i * tileW;
            y = j * tileH;
            func_80011574(p);
            func_800114A4(p, 0);
            p->r0 = red - 0x80;
            p->g0 = 0x80;
            p->b0 = blue - 0x80;
            p->u0 = (r.x + x) & 0x3F;
            p->v0 = r.y + y;
            p->u1 = ((r.x + x) & 0x3F) + tileW;
            p->v1 = r.y + y;
            p->u2 = (r.x + x) & 0x3F;
            p->v2 = r.y + y + tileH;
            p->u3 = ((r.x + x) & 0x3F) + tileW;
            p->v3 = r.y + y + tileH;
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + tileW;
            p->y1 = y;
            p->x2 = x;
            p->y2 = y + tileH;
            p->x3 = x + tileW;
            p->y3 = y + tileH;
            p->tpage = GetTPage(2, 0, r.x + x, r.y);
            AddPrim(ot + 2, p);
        }
    }
}

/* Make a grey copy of the picture at 0, 0x100, in five strips: while one is worked on, the next one is read. */
void func_80040780(void) {
    DISPENV env;
    RECT r;
    u16 *p, *even = (u16 *)D_1F800014, *odd = (u16 *)((u8 *)even + 0x8000);
    s32 i, n;

    GetDispEnv(&env);
    r = env.disp;
    r.w = 0x40;
    StoreImage(&r, even);
    DrawSync(0);
    for (i = 0; i != 5; i++) {
        if (i & 1) {
            p = odd;
        } else {
            p = even;
        }
        r = env.disp;
        r.x += (i + 1) * 0x40;
        r.w = 0x40;
        if (i != 5) {    /* always: probably 4 was meant, there is no sixth strip */
            if (i & 1) {
                StoreImage(&r, even);
            } else {
                StoreImage(&r, odd);
            }
        }
        n = 0;
        do {
            u16 c = *p;
            /* the GTE's average of three depths, here of red, green and blue */
            s32 grey = AverageZ3((c & 0x1F) << 2, (c & 0x3E0) >> 3, (c & 0x7C00) >> 8);

            *p++ = grey | (grey << 5) | (grey << 10) | 0x8000;
            n++;
        } while (n != 0x4000);
        r.x = i << 6;
        r.y = 0x100;
        LoadImage(&r, p - 0x4000);
    }
    DrawSync(0);
}
