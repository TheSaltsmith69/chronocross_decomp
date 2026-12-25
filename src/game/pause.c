#include "common.h"
#include "battle.h"
#include "game.h"

/* The pause screen. */

typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u32 ot[32];
} PauseBuffer;

extern char gBuildText[];             /* "ver.build 5585 ...", the date is 2000-4-18 with 100 for the year */
extern u8 gNoTestSettings;                 /* 0: with the settings for tests */
extern u8 gVibrationOn;                 /* controller vibration is on */
extern u8 gShowsWorldName;                 /* the world map shows which world it is, home or another; story byte 0x52 */
extern u8 gWorldNameAllowed;                 /* that can be switched on and off; story byte 0x50 */
extern u32 *gDbgOt;               /* where dbgPrintf draws */
extern s32 gLastFrameTime;                /* VSync(-1) at the last frame */
extern u8 *gPacketBuffers[2];             /* packet buffers, see memory.c */
extern u8 *gPacketStart;                /* start of the one in use */
extern s16 gPauseColorAngle;                /* angle for the color */

void controllerSetVibration(s32 isOn);  /* set gVibrationOn */
void L8003F63C(void) asm(".L8003F63C");   /* soft reset */
void pauseDrawPicture(u32 *ot);
void pauseMakeGrey(void);
void soundPause(u32);                 /* stop the sound ... */
void soundResume(u32);                /* ... and go on */
s32 AverageZ3(s32 z0, s32 z1, s32 z2);
/* Developers' tools, not on the disc. */
void func_80336E48(void);
void func_803395E8(void);
/* Lets the developers' PC work (the library's name for it). */
#define pollhost() __asm__ volatile (".word 0x1000D")

/* Use another stack. */
#define pushStack(top) __asm__ ("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(top) : "t0", "memory")
#define popStack() __asm__ ("addiu $sp, $sp, 4\nlw $sp, 0($sp)\nnop" : : : "memory")

#define drawText(x, y, n) shapeDrawResource(x, y, text, n, ot, 3, 0x808080);

/* Pause until start is pressed. The buffers for packets, which nobody needs now, keep what was in the video
 * memory where the grey picture goes. */
void pauseRun(void) {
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
    if ((u32)memSize(gPacketBuffers[0]) > 0x37FFF) {
        gFramesStop = 1;
        soundPause(0);
        DrawSync(0);
        gControllers[0].pressed = gControllers[0].held = 0xFFFF;
        VSync(0);
        r.x = 0;
        r.y = 0x100;
        r.w = 0x140;
        r.h = 0xE0;
        oldPacket = gPacket;
        oldEnd = gPacketEnd;
        oldStart = gPacketStart;
        oldBuffers[0] = gPacketBuffers[0];
        oldBuffers[1] = gPacketBuffers[1];
        image = gPacketBuffers[0];
        gPacketBuffers[0] = image + 0x28000;
        gPacketBuffers[1] = image + 0x2C000;
        StoreImage(&r, image);
        GetDrawEnv(&oldDraw);
        GetDispEnv(&oldDisp);
        gPacket = gPacketBuffers[0];
        pushStack(0x1F8003FC);
        pauseMakeGrey();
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
        text = resourceFind(3, 0x73756170 /* "paus" */);
        while (1) {
            b = b == &buffers[0] ? &buffers[1] : &buffers[0];
            ot = b->ot;
            ClearOTagR(ot, 0x20);
            i = 1 - i;
            controllersRead();
            gPacketStart = gPacket = gPacketBuffers[i];
            gPacketEnd = gPacketStart + 0x2000;
            if (gNoTestTools == 0) {
                pollhost();
            }
            dbgTextReset();
            pauseDrawPicture(ot);
            gDbgOt = ot;
            /* L1 L2 R1 R2 select start */
            if ((gControllers[0].raw & 0x90F) == 0x90F) {
                L8003F63C();
            }
            if (gNoTestSettings == 0) {
                dbgPrintf("\n%s\n", gBuildText);
                dbgPrintf("debug %B\n", gDevEndlessElements);
                dbgSetNarrow(1);
                if (gControllers[0].pressed & 0x10) {
                    if (gDevEndlessElements = (gDevEndlessElements == 0)) {
                        gTimeShifterAllowed = gDevEndlessElements;
                    }
                }
                dbgPrintf("disp key %B\n\0\0\0" /* FAKE: padding, last string of the object */, gDevKeysShown);
                if (gControllers[0].pressed & 0x20) {
                    gDevKeysShown = gDevKeysShown == 0;
                }
            }
            if (gNoTestTools == 0 && (gControllers[0].pressed & 0x100)) {
                func_80336E48();
                func_803395E8();
            }
            if (gControllers[0].pressed & (PAD_LEFT | PAD_RIGHT)) {
                controllerSetVibration(gVibrationOn == 0);
                if (PadInfoAct(0, -1, 1) == 0) {
                    gVibrationOn = 0;
                }
                if (gVibrationOn != 0) {
                    rumble = 0xE0;
                }
            }
            if (rumble != 0) {
                controllerRumble(&gControllers[0], 0, rumble);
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
                    if (gVibrationOn != 0) {
                        drawText(x, y + 4, 2)
                    } else {
                        drawText(x, y + 4, 3)
                    }
                }
                if (gProgramKind == 0 && gSave.story[0] >= 0x34 && gWorldNameAllowed != 0) {
                    if (gShowsWorldName != 0) {
                        drawText(x, y + 0x18, 4)
                    } else {
                        drawText(x, y + 0x18, 5)
                    }
                    if (gControllers[0].pressed & (PAD_UP | PAD_DOWN)) {
                        gShowsWorldName = gShowsWorldName == 0;
                    }
                }
            }
            DrawSync(0);
            VSync(0);
            PutDispEnv(&b->disp);
            if (gControllers[0].pressed & PAD_START) {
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
            gPacketStart = gPacket = gPacketBuffers[i];
            pauseDrawPicture(ot);
            DrawSync(0);
            VSync(0);
            PutDispEnv(&oldDisp);
            PutDrawEnv(&oldDraw);
            if (gProgramKind == 1) {
                DrawOTag(&b->ot[31]);
            }
        }
        DrawSync(0);
        gPacket = oldPacket;
        gPacketEnd = oldEnd;
        gPacketStart = oldStart;
        r.x = 0;
        r.y = 0x100;
        r.w = 0x140;
        r.h = 0xE0;
        gPacketBuffers[0] = oldBuffers[0];
        gPacketBuffers[1] = oldBuffers[1];
        LoadImage(&r, image);
        DrawSync(0);
        gFramesStop = 0;
        soundResume(0);
        gDbgOt = gOt;
        gLastFrameTime = VSync(-1);
        VSync(0);
        controllersRead();
    }
}

/* Draw the grey picture; its color changes all the time. */
void pauseDrawPicture(u32 *ot) {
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
    gPauseColorAngle += 6;
    red = (rcos(gPauseColorAngle) + 0x1000) >> 7;
    blue = (rsin(gPauseColorAngle) + 0x1000) >> 7;
    for (i = 0; i < w / tileW; i++) {
        for (j = 0; j < h / tileH; j++) {
            s32 x, y;
            POLY_FT4 *poly = (POLY_FT4 *)gPacket;

            gPacket = (u8 *)(poly + 1);
            x = i * tileW;
            y = j * tileH;
            SetPolyFT4(poly);
            SetShadeTex(poly, 0);
            poly->r0 = red - 0x80;
            poly->g0 = 0x80;
            poly->b0 = blue - 0x80;
            poly->u0 = (r.x + x) & 0x3F;
            poly->v0 = r.y + y;
            poly->u1 = ((r.x + x) & 0x3F) + tileW;
            poly->v1 = r.y + y;
            poly->u2 = (r.x + x) & 0x3F;
            poly->v2 = r.y + y + tileH;
            poly->u3 = ((r.x + x) & 0x3F) + tileW;
            poly->v3 = r.y + y + tileH;
            poly->x0 = x;
            poly->y0 = y;
            poly->x1 = x + tileW;
            poly->y1 = y;
            poly->x2 = x;
            poly->y2 = y + tileH;
            poly->x3 = x + tileW;
            poly->y3 = y + tileH;
            poly->tpage = GetTPage(2, 0, r.x + x, r.y);
            AddPrim(ot + 2, poly);
        }
    }
}

/* Make a grey copy of the picture at 0, 0x100, in five strips: while one is worked on, the next one is read. */
void pauseMakeGrey(void) {
    DISPENV env;
    RECT r;
    u16 *dot, *even = (u16 *)gPacket, *odd = (u16 *)((u8 *)even + 0x8000);
    s32 i, n;

    GetDispEnv(&env);
    r = env.disp;
    r.w = 0x40;
    StoreImage(&r, even);
    DrawSync(0);
    for (i = 0; i != 5; i++) {
        if (i & 1) {
            dot = odd;
        } else {
            dot = even;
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
            u16 color = *dot;
            /* the GTE's average of three depths, here of red, green and blue */
            s32 grey = AverageZ3((color & 0x1F) << 2, (color & 0x3E0) >> 3, (color & 0x7C00) >> 8);

            *dot++ = grey | (grey << 5) | (grey << 10) | 0x8000;
            n++;
        } while (n != 0x4000);
        r.x = i << 6;
        r.y = 0x100;
        LoadImage(&r, dot - 0x4000);
    }
    DrawSync(0);
}
