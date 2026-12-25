/* A test program that the game never loads: a floor of lines, seen by the camera (miyatest.prg). */
#include "field.h"

/* Not in field.h: */
s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *xy0, s32 *xy1, s32 *xy2, s32 *p, s32 *flag);
extern u8 gTestBuffer;                   /* which of the two buffers */
extern s8 gTestFrameWait;                   /* vertical blanks to wait for besides the first */

#define GRID 0x1000                     /* length of start line; between them it is start quarter */
#define EDGE (-0x4000)                  /* the floor goes from here to 0x4000 */
#define FAR_END 0xFFE                   /* place in the ordering table, behind nearly everything */

/* Use another stack. */
#define pushStack(top) __asm__ ("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(top) : "t0", "memory")
#define popStack() __asm__ ("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory")
#define FAST_STACK 0x1F8003FC           /* at the end of the fast memory */

/* Does nothing. */
void miyatestEmpty1(void) {
}

/* A gray line from a to b on the floor. */
#define DRAW_LINE() \
    SetLineF2(line); \
    SetSemiTrans(line, 0); \
    line->r0 = 0x60; \
    line->g0 = 0x60; \
    line->b0 = 0x60; \
    RotTransPers3(&start, &end, &start, (s32 *)&line->x0, (s32 *)&line->x1, &xy2, &depthPart, &flag); \
    AddPrim(&gOt[FAR_END], line);

/* The floor: 32 lines each way, in 8 pieces. The last edge on two sides is missing. */
void miyatestDrawFloor(void) {
    SVECTOR start, end;
    s32 xy2, depthPart, flag;
    s32 i, j;
    LINE_F2 *line;
    s16 y = 0;
    s16 z = EDGE;
    s16 x = EDGE;

    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    for (i = 0; i != 32; i++) {
        for (j = 0; j != 8; j++) {
            start.vz = z + j * GRID;
            line = (LINE_F2 *)gPacket;
            gPacket = (u8 *)(line + 1);
            start.vx = x + i * (GRID / 4);
            start.vy = y;
            end.vx = x + i * (GRID / 4);
            end.vy = y;
            end.vz = z + (j + 1) * GRID;
            DRAW_LINE()
        }
    }
    for (i = 0; i != 32; i++) {
        for (j = 0; j != 8; j++) {
            start.vx = x + j * GRID;
            line = (LINE_F2 *)gPacket;
            gPacket = (u8 *)(line + 1);
            start.vy = y;
            start.vz = z + i * (GRID / 4);
            end.vx = x + (j + 1) * GRID;
            end.vy = y;
            end.vz = z + i * (GRID / 4);
            DRAW_LINE()
        }
    }
}

/* What a frame draws. */
void miyatestDraw(void) {
    miyatestDrawFloor();
}

/* Does nothing. */
void miyatestEmpty2(void) {
}

/* One frame. */
void miyatestFrame(void) {
    s32 n;
    DrawBuffer *old = gDrawBuffer;
    DrawBuffer *buffer = gDrawBuffers;

    if (old == buffer) {
        buffer++;
    }
    gDrawBuffer = buffer;
    gOtFront = gOt = buffer->ot;
    dbgSetOt(&buffer->ot[2]);
    gOtFront = gDrawBuffer->ot2;
    dbgSetOt(&gDrawBuffer->ot2[2]);
    ClearOTagR(gOt, 0x1000);
    ClearOTagR(gOtFront, 8);
    gTestBuffer = 1 - gTestBuffer;
    packetBufferUse(gTestBuffer);
    cameraUse(gCameraMatrix);
    frameUpdate();
    pushStack(FAST_STACK);
    miyatestDraw();
    popStack();
    gCpuLines = VSync(1);
    DrawSync(0);
    gGpuLines = VSync(1);
    if (gTestFrameWait > 10) {
        gTestFrameWait = 10;
    }
    n = gTestFrameWait;
    if (n == 0) {
        VSync(0);
    } else {
        VSync(n + 1);
    }
    PutDispEnv(&gDrawBuffer->disp);
    PutDrawEnv(&gDrawBuffer->draw);
    DrawOTag(&gDrawBuffer->ot[0xFFF]);
    DrawOTag(&gDrawBuffer->ot2[7]);
}

/* Draw the picture on the screen over the new one, half transparent. Nothing calls it. The game has something like it in
 * blurMaskPicture. */
void miyatestBlurScreen(void) {
    DISPENV env;
    RECT r;
    s32 size, w, h;
    s32 i, j;

    GetDispEnv(&env);
    r = env.disp;
    size = 0x40;
    w = r.w;
    h = r.h;
    for (i = 0; i < w / size; i++) {
        for (j = 0; j < h / size; j++) {
            POLY_FT4 *poly = (POLY_FT4 *)gPacket;
            s32 x = i * size;
            s32 y = j * size;

            gPacket = (u8 *)(poly + 1);
            SetPolyFT4(poly);
            SetShadeTex(poly, 0);
            poly->r0 = 0x80;
            poly->g0 = 0x80;
            poly->b0 = 0x80;
            poly->code |= 2;
            poly->u0 = (r.x + x) & 0x3F;
            poly->v0 = r.y + y;
            poly->u1 = ((r.x + x) & 0x3F) + size;
            poly->v1 = r.y + y;
            poly->u2 = (r.x + x) & 0x3F;
            poly->v2 = r.y + y + size;
            poly->u3 = ((r.x + x) & 0x3F) + size;
            poly->v3 = r.y + y + size;
            poly->x0 = x;
            poly->y0 = y;
            poly->x1 = x + size;
            poly->y1 = y;
            poly->x2 = x;
            poly->y2 = y + size;
            poly->x3 = x + size;
            poly->y3 = y + size;
            poly->tpage = GetTPage(2, 3, r.x + x, r.y);
            AddPrim(gOt, poly);
        }
    }
}

/* Background color (60, 120, 120), and the picture on the television. */
#define SET_BUFFER(b) \
    b->draw.isbg = 1; \
    b->draw.dtd = 1; \
    b->draw.r0 = 0x3C; \
    b->draw.g0 = 0x78; \
    b->draw.b0 = 0x78; \
    b->disp.screen.x = 0; \
    b->disp.screen.y = 0xA; \
    b->disp.screen.w = 0x100; \
    b->disp.screen.h = 0xD8;

/* The screen: two buffers of 320 * 224. */
void miyatestScreenInit(void) {
    DrawBuffer *buffer0, *buffer1;

    SetGeomOffset(0xA0, 0x70);
    cameraSetLens(0x200);
    SetDefDispEnv(&gDrawBuffers[0].disp, 0x140, 0, 0x140, 0xE0);
    buffer1 = &gDrawBuffers[1];
    SetDefDrawEnv(&buffer1->draw, 0x140, 0, 0x140, 0xE0);
    buffer0 = &gDrawBuffers[0];
    SetDefDrawEnv(&buffer0->draw, 0, 0, 0x140, 0xE0);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 0x140, 0xE0);
    SET_BUFFER(buffer0)
    SET_BUFFER(buffer1)
}

/* Picture on, then frame after frame without end. */
void miyatestLoop(void) {
    s32 unused[2]; /* FAKE: unused */

    SetDispMask(1);
    while (1) {
        miyatestFrame();
    }
}

/* What miyatestScreenInit does for each buffer; nothing calls it. */
void miyatestBufferInit(DrawBuffer *buffer) {
    buffer->draw.isbg = 1;
    buffer->draw.dtd = 1;
    buffer->draw.r0 = 0x3C;
    buffer->draw.g0 = 0x78;
    buffer->draw.b0 = 0x78;
    buffer->disp.screen.x = 0;
    buffer->disp.screen.y = 0xA;
    buffer->disp.screen.w = 0x100;
    buffer->disp.screen.h = 0xD8;
}

void miyatestInit(void);

/* The program. It never ends. */
void miyatestMain(void) {
    s32 unused[2]; /* FAKE: unused */

    miyatestScreenInit();
    miyatestInit();
    dbgSetNarrow(0);
    gGteShift = 6;
    packetBuffersMake(240000, 0);
    taskMemoryMake(0x10000, 0);
    SetDispMask(1);
    while (1) {
        miyatestFrame();
    }
}

/* Before the first frame: nothing to do. */
void miyatestInit(void) {
    miyatestEmpty2();
}
