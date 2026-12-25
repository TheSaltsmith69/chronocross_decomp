/* A test program that the game never loads: a floor of lines, seen by the camera (miyatest.prg). */
#include "field.h"

/* Not in field.h: */
s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *xy0, s32 *xy1, s32 *xy2, s32 *p, s32 *flag);
extern u8 D_8006B43C;                   /* which of the two buffers */
extern s8 D_8006B396;                   /* vertical blanks to wait for besides the first */

#define GRID 0x1000                     /* length of a line; between them it is a quarter */
#define EDGE (-0x4000)                  /* the floor goes from here to 0x4000 */
#define FAR_END 0xFFE                   /* place in the ordering table, behind nearly everything */

/* Use another stack. */
#define pushStack(top) __asm__ ("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(top) : "t0", "memory")
#define popStack() __asm__ ("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory")
#define FAST_STACK 0x1F8003FC           /* at the end of the fast memory */

void miyatestEmpty1(void) {
}

/* A gray line from a to b on the floor. */
#define DRAW_LINE() \
    func_800116B4(p); \
    func_80011474(p, 0); \
    p->r0 = 0x60; \
    p->g0 = 0x60; \
    p->b0 = 0x60; \
    RotTransPers3(&a, &b, &a, (s32 *)&p->x0, (s32 *)&p->x1, &xy2, &dp, &flag); \
    AddPrim(&D_8007EE0C[FAR_END], p);

/* The floor: 32 lines each way, in 8 pieces. The last edge on two sides is missing. */
void miyatestDrawFloor(void) {
    SVECTOR a, b;
    s32 xy2, dp, flag;
    s32 i, j;
    LINE_F2 *p;
    s16 y = 0;
    s16 z = EDGE;
    s16 x = EDGE;

    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    for (i = 0; i != 32; i++) {
        for (j = 0; j != 8; j++) {
            a.vz = z + j * GRID;
            p = (LINE_F2 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            a.vx = x + i * (GRID / 4);
            a.vy = y;
            b.vx = x + i * (GRID / 4);
            b.vy = y;
            b.vz = z + (j + 1) * GRID;
            DRAW_LINE()
        }
    }
    for (i = 0; i != 32; i++) {
        for (j = 0; j != 8; j++) {
            a.vx = x + j * GRID;
            p = (LINE_F2 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            a.vy = y;
            a.vz = z + i * (GRID / 4);
            b.vx = x + (j + 1) * GRID;
            b.vy = y;
            b.vz = z + i * (GRID / 4);
            DRAW_LINE()
        }
    }
}

/* What a frame draws. */
void miyatestDraw(void) {
    miyatestDrawFloor();
}

void miyatestEmpty2(void) {
}

/* One frame. */
void miyatestFrame(void) {
    s32 n;
    DrawBuffer *old = D_80086FB4;
    DrawBuffer *buffer = D_8007EE88;

    if (old == buffer) {
        buffer++;
    }
    D_80086FB4 = buffer;
    D_8007EDFC = D_8007EE0C = buffer->ot;
    dbgSetOt(&buffer->ot[2]);
    D_8007EDFC = D_80086FB4->ot2;
    dbgSetOt(&D_80086FB4->ot2[2]);
    ClearOTagR(D_8007EE0C, 0x1000);
    ClearOTagR(D_8007EDFC, 8);
    D_8006B43C = 1 - D_8006B43C;
    packetBufferUse(D_8006B43C);
    cameraUse(D_8007ED6C);
    frameUpdate();
    pushStack(FAST_STACK);
    miyatestDraw();
    popStack();
    D_8007EDF8 = VSync(1);
    DrawSync(0);
    D_8007EDFA = VSync(1);
    if (D_8006B396 > 10) {
        D_8006B396 = 10;
    }
    n = D_8006B396;
    if (n == 0) {
        VSync(0);
    } else {
        VSync(n + 1);
    }
    PutDispEnv(&D_80086FB4->disp);
    PutDrawEnv(&D_80086FB4->draw);
    DrawOTag(&D_80086FB4->ot[0xFFF]);
    DrawOTag(&D_80086FB4->ot2[7]);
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
            POLY_FT4 *p = (POLY_FT4 *)D_1F800014;
            s32 x = i * size;
            s32 y = j * size;

            D_1F800014 = (u8 *)(p + 1);
            func_80011574(p);
            func_800114A4(p, 0);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->code |= 2;
            p->u0 = (r.x + x) & 0x3F;
            p->v0 = r.y + y;
            p->u1 = ((r.x + x) & 0x3F) + size;
            p->v1 = r.y + y;
            p->u2 = (r.x + x) & 0x3F;
            p->v2 = r.y + y + size;
            p->u3 = ((r.x + x) & 0x3F) + size;
            p->v3 = r.y + y + size;
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + size;
            p->y1 = y;
            p->x2 = x;
            p->y2 = y + size;
            p->x3 = x + size;
            p->y3 = y + size;
            p->tpage = GetTPage(2, 3, r.x + x, r.y);
            AddPrim(D_8007EE0C, p);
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
    DrawBuffer *p, *q;

    func_80026784(0xA0, 0x70);
    cameraSetLens(0x200);
    SetDefDispEnv(&D_8007EE88[0].disp, 0x140, 0, 0x140, 0xE0);
    q = &D_8007EE88[1];
    SetDefDrawEnv(&q->draw, 0x140, 0, 0x140, 0xE0);
    p = &D_8007EE88[0];
    SetDefDrawEnv(&p->draw, 0, 0, 0x140, 0xE0);
    SetDefDispEnv(&D_8007EE88[1].disp, 0, 0, 0x140, 0xE0);
    SET_BUFFER(p)
    SET_BUFFER(q)
}

void miyatestLoop(void) {
    s32 unused[2]; /* FAKE: unused */

    SetDispMask(1);
    while (1) {
        miyatestFrame();
    }
}

/* What miyatestScreenInit does for each buffer; nothing calls it. */
void miyatestBufferInit(DrawBuffer *b) {
    b->draw.isbg = 1;
    b->draw.dtd = 1;
    b->draw.r0 = 0x3C;
    b->draw.g0 = 0x78;
    b->draw.b0 = 0x78;
    b->disp.screen.x = 0;
    b->disp.screen.y = 0xA;
    b->disp.screen.w = 0x100;
    b->disp.screen.h = 0xD8;
}

void miyatestInit(void);

/* The program. It never ends. */
void miyatestMain(void) {
    s32 unused[2]; /* FAKE: unused */

    miyatestScreenInit();
    miyatestInit();
    dbgSetNarrow(0);
    D_1F800000 = 6;
    packetBuffersMake(240000, 0);
    taskMemoryMake(0x10000, 0);
    SetDispMask(1);
    while (1) {
        miyatestFrame();
    }
}

void miyatestInit(void) {
    miyatestEmpty2();
}
