#include "common.h"
#include "battle.h"
#include "game.h"

/* What happens once per frame and at every vertical blank, reset, shaking the picture. */

extern s32 gLastFrameTime;                /* VSync(-1) at the last frame */
extern s32 gScreenMiddleX, gScreenMiddleY;    /* middle of the screen for the GTE */
extern u8 gResetHalfway;                 /* never set: the reset would go only halfway */
extern u8 gResetAllowed;                 /* the buttons for a reset work */
extern u8 gUnusedB47E; /* only cleared */
extern u8 gTimeStopped;                 /* time stands still */
extern u8 gUpdatesStopped;                 /* nothing is updated */
void ReadGeomOffset(s32 *x, s32 *y);
void L8003F63C(void) asm(".L8003F63C");   /* its label: it looks like a part of the function before it */

void cameraMoveStep(void);            /* start with the text of this frame */
void updateParticles(void);           /* particles and tasks */
void fightersMove(void);
void fightersDraw(void);
void pauseRun(void);                  /* pause */

/* Developers' tools, not on the disc. */
void func_803356C8(void);
void func_80336850(void);
void func_80336CD8(void);
void func_803389D4(void);
extern s32 D_80350710;                /* speed that is set there, ... */
extern u8 D_80350714;                 /* ... if this is on */
/* Lets the developers' PC work (the library's name for it). */
#define pollhost() __asm__ volatile (".word 0x1000D")

/* Use another stack. */
#define pushStack(top) __asm__ ("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(top) : "t0", "memory")
#define popStack() __asm__ ("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory")
#define FAST_STACK 0x1F8003FC         /* at the end of the fast memory */

/* Blur, first part: draw the last picture on itself, which sets the mask bit of every pixel. As a texture it
 * can be blended then. */
void blurMaskPicture(void) {
    DRAWENV env;
    RECT r;
    s32 tileW = 0x40;
    s32 w, h, tileH, i, j;
    DR_STP *stp;

    GetDrawEnv(&env);
    r = env.clip;
    w = r.w;
    h = r.h;
    tileH = h;
    if (gPacket + sizeof(POLY_FT4) * w / tileW * h / tileH < gPacketEnd) {
        stp = (DR_STP *)gPacket;
        gPacket = (u8 *)(stp + 1);
        setlen(stp, 2);
        stp->code[0] = 0xE6000000;
        stp->code[1] = 0;
        AddPrim(gOtFront, stp);
        for (i = 0; i < w / tileW; i++) {
            for (j = 0; j < h / tileH; j++) {
                s32 x = i * tileW;
                s32 y = j * tileH;
                POLY_FT4 *poly = (POLY_FT4 *)gPacket;

                gPacket = (u8 *)(poly + 1);
                SetPolyFT4(poly);
                SetShadeTex(poly, 1);
                poly->code |= 2;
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
                AddPrim(gOtFront, poly);
            }
        }
        stp = (DR_STP *)gPacket;
        gPacket = (u8 *)(stp + 1);
        setlen(stp, 2);
        stp->code[0] = 0xE6000001;
        stp->code[1] = 0;
        AddPrim(gOtFront, stp);
    }
}

/* Second part: draw the last picture over the new one, moved and turned a little. */
void blurDraw(void) {
    DRAWENV env;
    RECT r;
    MATRIX matrix;
    VECTOR t;
    SVECTOR v0, v1, v2, v3;
    s32 depthPart, flg;
    s32 oldH, i, j, w, h, tileW, tileH;
    POLY_FT4 *poly;

    GetDrawEnv(&env);
    r = env.clip;
    w = r.w;
    h = r.h;
    SetGeomOffset(gScreenMiddleX + gBlurMiddle.vx, gScreenMiddleY + gBlurMiddle.vy);
    oldH = ReadGeomScreen();
    tileW = 0x50;
    SetGeomScreen(0x400);
    RotMatrixZYX(&gBlurRotation, &matrix);
    t.vx = gBlurMove.vx;
    t.vy = gBlurMove.vy;
    t.vz = gBlurMove.vz + 0x1000;
    TransMatrix(&matrix, &t);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    tileH = h;
    if (gPacket + w * sizeof(POLY_FT4) / tileW * h / tileH < gPacketEnd) {
        for (i = 0; i < w / tileW; i++) {
            for (j = 0; j < h / tileH; j++) {
                poly = (POLY_FT4 *)gPacket;
                gPacket += sizeof(POLY_FT4);
                SetPolyFT4(poly);
                SetShadeTex(poly, 0);
                poly->code |= 2;
                poly->r0 = gBlurColor.r;
                poly->g0 = gBlurColor.g;
                poly->b0 = gBlurColor.b;
                poly->u0 = (r.x + i * tileW) & 0x3F;
                poly->v0 = r.y + j * tileH;
                poly->u1 = ((r.x + i * tileW) & 0x3F) + tileW;
                poly->v1 = r.y + j * tileH;
                poly->u2 = (r.x + i * tileW) & 0x3F;
                poly->v2 = r.y + j * tileH + tileH;
                poly->u3 = ((r.x + i * tileW) & 0x3F) + tileW;
                poly->v3 = r.y + j * tileH + tileH;
                v0.vx = (i * tileW - gScreenMiddleX) * 4;
                v0.vy = (j * tileH - gScreenMiddleY) * 4;
                v0.vz = 0;
                v1.vx = (i * tileW - gScreenMiddleX + tileW) * 4;
                v1.vy = (j * tileH - gScreenMiddleY) * 4;
                v1.vz = 0;
                v2.vx = (i * tileW - gScreenMiddleX) * 4;
                v2.vy = (j * tileH - gScreenMiddleY + tileH) * 4;
                v2.vz = 0;
                v3.vx = (i * tileW - gScreenMiddleX + tileW) * 4;
                v3.vy = (j * tileH - gScreenMiddleY + tileH) * 4;
                v3.vz = 0;
                RotTransPers4(&v0, &v1, &v2, &v3, (s32 *)&poly->x0, (s32 *)&poly->x1, (s32 *)&poly->x2, (s32 *)&poly->x3, &depthPart, &flg);
                poly->tpage = GetTPage(2, gBlurBlend, r.x + i * tileW, r.y);
                AddPrim(gOtFront + 1, poly);
            }
        }
        /* bug: when there is no room for the packets these are not set back */
        SetGeomScreen(oldH);
        SetGeomOffset(gScreenMiddleX, gScreenMiddleY);
    }
}

/* Wait until a multiple of n vertical blanks has passed; the game goes on as if there were fewer. */
#define waitFrames(n) \
    s32 k = 1, all = n, d, rest; \
    MUSIC \
top: \
    d = gFrames - all; \
    if (d > 0) { \
        k++; \
        all = n * k; \
        goto top; \
    } \
    rest = -d; \
    gFrames = k; \
    if (rest != 0) { \
        if (rest == 1) { \
            rest = 0; \
        } \
        VSync(rest); \
    }

/* Wait n frames. */
static inline void slowMotion(s32 n) {
#define MUSIC
    waitFrames(n)
#undef MUSIC
}

/* Wait n frames, with the sounds at half speed. */
static inline void slowGame(s32 n) {
#define MUSIC soundSetSpeed(-1);
    waitFrames(n)
#undef MUSIC
}

/* A piece of the memory that memAlloc gives out, see memory.c. */
typedef struct MemBlock {
    struct MemBlock *next;
    u32 prev : 21, kind : 3, rest : 8;
} MemBlock;
extern MemBlock *gMemFirst;

/* Everything that the field, battles and menus have in common, once per frame. */
void frameUpdate(void) {
    s16 count[8];
    s32 i, framesLeft, total, largest, size;
    MemBlock *block;

    if (PadChkVsync != 0) {    /* bug: () is missing, so this is always true */
        controllersRead();
    }
    /* L1 L2 R1 R2 select start */
    if ((gControllers[0].raw & 0x90F) == 0x90F && gResetAllowed != 0 && gPauseAllowed != 0) {
        L8003F63C();
    }
    if (gPauseAllowed != 0 && gDevMachine == 0 && (gControllers[0].pressed & PAD_START)) {
        pauseRun();
    }
    if (gEffectLoadStep != 0) {
        effectLoadStep();
    }
    if (gEffectStartsLoaded != 0 && gEffectLoadStep == 0 && filesLoading() == 0) {
        effectStart();
        semaphoreDown();
        gEffectStartsLoaded = 0;
    }
    actionCheckEnd();
    if (gTimeStopped != 0) {
        gFrames = 0;
    } else if (gFrames >= 0) {
        gFrames = VSync(-1) - gLastFrameTime;
        if (gFrames < 0) {
            gFrames = 0;
        }
        if (gFrames > 10) {
            gFrames = 10;
        }
        if (gSlowMotion >= 2) {
            slowMotion(gSlowMotion);
        } else if (gFrameVblanks != 0) {
            framesLeft = gFrames - gFrameVblanks;
            if (framesLeft <= 0) {
                gFrames = 1;
                gFrameVblanksLeft = -framesLeft + 1;
            } else {
                gFrames = framesLeft + 1;
                gFrameVblanksLeft = 0;
            }
        }
    } else {
        gFrames = 1;
    }
    if (gTimeShifterAllowed != 0 && gProgramKind == 1) {
        /* Time Shifter: R2 fast, L2 slow */
        if (gTimeShifterNow != 0) {
            if (gControllers[0].held & 2) {
                gFrames *= 2;
                soundSetSpeed(1);
            } else if (gControllers[0].held & 1) {
                slowGame(2);
            } else {
                soundSetSpeed(0);
            }
        } else {
            soundSetSpeed(0);
        }
    }
    gLastFrameTime = VSync(-1);
    cameraMoveStep();
    dbgTextReset();
    if (gDevEndlessElements != 0 && filesLoading() != 0) {
        dbgPrintf("cd read");
    }
    if (gDevMachine != 0) {
        if (gDevKeysShown != 0) {
            s16 lines = gGpuLines < gCpuLines ? gCpuLines : gGpuLines;

            dbgPrintf("CPU:GPU,FPS=%4d:%4d,%4d-%d/60\n", gCpuLines, gGpuLines, lines / 256 + 1, 60 / (lines / 256 + 1));
        }
        func_803389D4();
        func_80336850();
    }
    if (gNoTestTools == 0) {
        pollhost();
        if (D_80350714 != 0 && D_80350710 != 0) {
            gFrames = D_80350710;
        }
    }
    if (gUpdatesStopped == 0) {
        if (gSemaphoreUps > 0) {
            while (--gSemaphoreUps != -1) {
                semaphoreDown();
            }
            gSemaphoreUps = 0;
        }
        pushStack(FAST_STACK);
        allocVertexBuffer(gMostVerts + 0x14, 1);
        fightersMove();
        effectFrame();
        updateParticles();
        ReadGeomOffset(&gScreenMiddleX, &gScreenMiddleY);
        fightersDraw();
        freeVertexBuffer();
        if (gBlurOn != 0) {
            blurMaskPicture();
            blurDraw();
        }
        popStack();
    }
    if (gDevKeysShown != 0 && gProgramKind != 2) {
        dbgPrintf("\n\n\nstart =%B\n", gControllers[0].held & 0x800);
        dbgPrintf("select=%B\n", gControllers[0].held & 0x100);
        dbgPrintf("RR=%B\n", gControllers[0].held & 0x20);
        dbgPrintf("RL=%B\n", gControllers[0].held & 0x80);
        dbgPrintf("RU=%B\n", gControllers[0].held & 0x10);
        dbgPrintf("RD=%B\n", gControllers[0].held & 0x40);
        dbgPrintf("R1=%B\n", gControllers[0].held & 0x8);
        dbgPrintf("L1=%B\n", gControllers[0].held & 0x4);
        dbgPrintf("R2=%B\n", gControllers[0].held & 0x2);
        dbgPrintf("L2=%B\n", gControllers[0].held & 0x1);
        dbgPrintf("LR=%B\n", gControllers[0].held & 0x2000);
        dbgPrintf("LL=%B\n", gControllers[0].held & 0x8000);
        dbgPrintf("LU=%B\n", gControllers[0].held & 0x1000);
        dbgPrintf("LD=%B\n", gControllers[0].held & 0x4000);
        for (i = 0; i != 8; i++) {
            count[i] = 0;
        }
        largest = total = 0;
        for (block = gMemFirst; block != 0; block = block->next) {
            size = ((s32)block->next - (s32)block) & 0x7FFFFF;
            if (block->next == 0) {
                size = 0;
            }
            if (block->kind == 0) {
                if (largest < size) {
                    largest = size;
                }
                total += size;
            }
            if (size != 0) {
                count[block->kind]++;
            }
        }
        /* how many pieces of memory each of the programmers has */
        dbgPrintf("free  %d\n", count[0]);
        dbgPrintf("miya  %d\n", count[1]);
        dbgPrintf("yoshi %d\n", count[2]);
        dbgPrintf("hig   %d\n", count[3]);
        dbgPrintf("kazu  %d\n", count[4]);
        dbgPrintf("other %d\n", count[5]);
        dbgPrintf("ohno  %d\n", count[6]);
        dbgPrintf("ker   %d\n", count[7]);
        dbgPrintf("bigest %x\n", largest);
        dbgPrintf("total  %x\n", total);
    }
}

#define inUse(c) (!((c)->actor->flags & 1) && (((c)->flags >> 1) & 1))

void updateActors(void);

/* Move the characters. */
void fightersMove(void) {
    s32 i;
    BattleChar *who;
    Actor *actor;

    i = 0;
    updateActors();
    while ((who = lookupChar(i++)) != 0) {
        if (inUse(who)) {
            actorUpdateMotion(who->actor);
        }
    }
    i = 0;
    while ((who = lookupChar(i++)) != 0) {
        if (inUse(who)) {
            actorBoneMatrices(who->actor);
        }
    }
    i = 0;
    while ((who = lookupChar(i++)) != 0) {
        if (inUse(who)) {
            actorWorldMatrices(who->actor);
        }
    }
    actor = gActorMadeLast;
    if (actor != 0) {
        scriptRun(actor);
        actorSetMotionSpeed(gActorMadeLast, gFrames * gActorMadeLast->scriptSpeed);
        if (!(actor->flags & 1)) {
            actorUpdateMotion(gActorMadeLast);
            actorBoneMatrices(gActorMadeLast);
            actorWorldMatrices(gActorMadeLast);
            trailsDraw(gActorMadeLast);
        }
    }
}

#define ASM_CLOBBER "$12", "$13", "$14", "$15"
#define ASM_REG(n, v) __asm__ volatile ("addu $" #n ", %0, $0" : : "r"(v) : ASM_CLOBBER);
#define gteLdv3(r0, r1, r2) { ASM_REG(12, r0) ASM_REG(13, r1) ASM_REG(14, r2) __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : ASM_CLOBBER); }
#define gteStsxy3(r0, r1, r2) { ASM_REG(12, r0) ASM_REG(13, r1) ASM_REG(14, r2) __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : ASM_CLOBBER, "memory"); }
#define gteStflg(r0) { ASM_REG(12, r0) __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : ASM_CLOBBER, "memory"); }
#define setVec(v, x, y, z) \
    v.vx = x; \
    v.vy = y; \
    v.vz = z;

extern MATRIX gNoRotation;             /* no rotation */

/* Draw the characters that can be seen: twelve points of the box around each are tried. */
void fightersDraw(void) {
    Actor *list[16];
    MATRIX matrix;
    s32 unused[4];
    SVECTOR v[3];
    s32 unused2[18];
    DVECTOR sxy[3];
    s32 unused3[8];
    s32 flg;
    s32 i, j, k;
    s16 count;
    BattleChar *who;
    Actor *actor;

    i = 0;
    count = 0;
    while ((who = lookupChar(i++)) != 0) {
        if (!((who->flags >> 1) & 1)) continue;
        actor = who->actor;
        if (actor->flags & 1) continue;
        gNoRotation.t[0] = actor->bones->local.t[0];
        gNoRotation.t[1] = 0;
        gNoRotation.t[2] = actor->bones->local.t[2];
        RotMatrix(&actor->rot, &matrix);
        matrix.t[0] = actor->pos.vx >> 12;
        matrix.t[1] = actor->pos.vy >> 12;
        matrix.t[2] = actor->pos.vz >> 12;
        CompMatrix(&matrix, &gNoRotation, &matrix);
        CompMatrix(gActorCamera, &matrix, &matrix);
        do { do { /* FAKE: the loops decide registers */
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
        } while (0); } while (0);
        for (j = 0; j != 4; j++) {
            switch (j) {
            case 0:
                setVec(v[0], actor->max.vx, 0, actor->min.vz)
                setVec(v[1], actor->min.vx, 0, actor->min.vz)
                setVec(v[2], actor->max.vx, 0, actor->max.vz)
                break;
            case 1:
                setVec(v[0], actor->min.vx, 0, actor->max.vz)
                setVec(v[1], actor->max.vx, actor->min.vy, actor->max.vz)
                setVec(v[2], actor->min.vx, actor->min.vy, actor->max.vz)
                break;
            case 2:
                setVec(v[0], actor->max.vx, actor->min.vy, actor->min.vz)
                setVec(v[1], actor->min.vx, actor->min.vy, actor->min.vz)
                setVec(v[2], 0, actor->min.vy / 2, 0)
                break;
            case 3:
                setVec(v[0], actor->max.vx, actor->min.vy / 2, 0)
                setVec(v[1], actor->min.vx, actor->min.vy / 2, 0)
                setVec(v[2], 0, actor->min.vy / 2, actor->min.vz)
                break;
            }
            gteLdv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gteStsxy3(&sxy[0], &sxy[1], &sxy[2]);
            gteStflg(&flg);
            if (flg & 0x40000000) continue;
            for (k = 0; k != 3; k++) {
                if ((sxy[k].vx > -0x20 && sxy[k].vx < 0x160) && (sxy[k].vy > -0x20 && sxy[k].vy < 0x100)) {
                    list[count++] = actor;
                    goto next;
                }
            }
        }
    next:;
    }
    for (i = 0; i != count; i++) {
        actorDrawWeapons(list[i], gOt);
    }
    for (i = 0; i != count; i++) {
        actor = list[i];
        actorDraw(actor, gOt);
    }
    if (gActorMadeLast != 0) {
        actorDraw(gActorMadeLast, gOt);
    }
}

/* Shaking the picture: how much, 0x100 is a pixel. */
extern s32 gShakeFrames;                /* frames until it is ... */
extern DVECTOR gShakeSize;            /* ... this much */
extern DVECTOR gShakeSpeed;            /* change per frame */
extern DVECTOR gShakeNow;            /* now */

/* At every vertical blank: shake the picture. */
void shakeStep(void) {
    DISPENV env;
    s32 t;

    if (gFrames != 0) {
        if (gShakeFrames != 0) {
            gShakeFrames--;
            gShakeNow.vy += gShakeSpeed.vy;
            gShakeNow.vx += gShakeSpeed.vx;
            if (gShakeFrames == 0) {
                gShakeNow.vy = gShakeSize.vy;
                gShakeNow.vx = gShakeSize.vx;
            }
        }
        if (((u16)gShakeNow.vy >> 8) != 0 || ((u16)gShakeNow.vx >> 8) != 0) {
            GetDispEnv(&env);
            env.screen.x = ((rand() & 0xFFFF) * (gShakeNow.vx >> 8)) / 0x10000 + gShakeNow.vx / 512;
            t = ((rand() & 0xFFFF) * (gShakeNow.vy >> 8)) / 0x10000;
            env.screen.y = t + (s16)(gShakeNow.vy / 512 + 10);
            PutDispEnv(&env);
        }
    }
}

/* Something to call at every vertical blank. */
typedef struct VBlankCall {
    void (*func)(struct VBlankCall *);
    struct VBlankCall *next;
} VBlankCall;
extern VBlankCall *gVblankCalls;

/* What the library writes for each port. */
typedef struct {
    u8 status;        /* 0: there is something, 0xFF: nothing */
    u8 kind;          /* high half: 1: a mouse */
    u16 buttons;      /* the bytes the other way round, 0: held */
    u8 rest[0x20];
} PadPort;
extern PadPort gPadBuffers[2];
void toolsMouse(PadPort *);
extern u8 gVblankReadsButtons;                 /* collect the buttons, too */
extern u16 gVblankButtons;                /* ... here */

/* At every vertical blank. */
void vblankCallback(void) {
    VBlankCall *t;

    if (gFramesStop == 0) {
        gPlayTime++;
        shakeStep();
        for (t = gVblankCalls; t != 0; t = t->next) {
            t->func(t);
        }
        if (gDevMachine != 0 && gPadBuffers[1].status == 0 && (gPadBuffers[1].kind >> 4) == 1) {
            toolsMouse(&gPadBuffers[1]);
        }
    }
    if (gVblankReadsButtons != 0) {
        if (PadGetState(0) < 2) {
            gControllers[0].motors = 0;
            gVblankButtons = 0;
        } else {
            gVblankButtons |= ~((gPadBuffers[0].buttons >> 8) | ((gPadBuffers[0].buttons & 0xFF) << 8));
        }
    }
}

#define redScreen(r) \
    ClearImage(&r, 0xFF, 0, 0); \
    DrawSync(0); \
    while (1) { \
        if (gControllers[0].pressed & PAD_START) { \
            break; \
        } \
        if (gNoTestTools == 0) { \
            pollhost(); \
        } \
        VSync(0); \
        controllersRead(); \
    }

/* Something is wrong: a red screen until start is pressed. */
void redScreenShow(void) {
    RECT r;

    if (gBigStackUses == 0) {
        pushStack(gBigStackTop);
    }
    gBigStackUses++;
    SetDispMask(1);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0xE0;
    redScreen(r)
    gBigStackUses--;
    if (gBigStackUses == 0) {
        popStack();
    }
    if (gBigStackUses < 0) {
        gBigStackUses = 0;
    }
}

void controllerClear(Controller *controller);  /* stop its motors */
void EnterCriticalSection(void);
void ExitCriticalSection(void);
void soundExit(void);
void filesCancel(void);
void discStopSlow(void);
void SpuQuit(void);
void vblankCallsClear(void);
void particlesClear(void);
void resourcesInit(void);
void cameraScriptEndAll(void);
void timelinesEndAll(void);
void clearFinders(void);
void StopCARD(void);
void programRestart(void);             /* start the main program again */

/* Clear everything that a program may have left behind. */
static inline void setUp(void) {
    gControllers[0].motors = 0;
    gActorMadeLast = 0;
    gBossFight = 0;
    gUnusedB47E = 0;
    gSlowMotion = 0;
    gFrameVblanks = 0;
    gBigStackUses = 0;
    vblankCallsClear();
    particlesClear();
    resourcesInit();
    if (gDevMachine != 0) {
        func_80336CD8();
        func_803356C8();
    }
    cameraScriptEndAll();
    timelinesEndAll();
    semaphoreReset();
    effectClear();
    clearFinders();
}

/* Soft reset: stop everything and set the game up again. */
void L8003F63C(void) {
    controllerClear(&gControllers[0]);
    VSyncCallback(0);
    DrawSyncCallback(0);
    ExitCriticalSection();
    soundStop(0, 0xFFFFFF);
    soundExit();
    filesCancel();
    filesWait(0);
    discStopSlow();
    PadStopCom();
    DrawSync(0);
    VSync(0);
    SpuQuit();
    ResetCallback();
    VSync(4);
    DrawSync(0);
    SetDispMask(0);
    ResetGraph(0);
    VSync(4);
    instructionCacheClear();
    if (gResetHalfway == 0) {
        setUp();
        initActors();
        StopCARD();
        ResetCallback();
        SetDispMask(0);
        programRestart();
    }
}

/* Set everything up again, before each program. */
void gameSetUp(void) {
    setUp();
}

/* Fill with 0. */
void memClear(void *dst, u32 size) {
    while (size > 4) {
        *(s32 *)dst = 0;
        size -= 4;
        dst = (u8 *)dst + 4;
    }
    while (size != 0) {
        *(u8 *)dst = 0;
        size--;
        dst = (u8 *)dst + 1;
    }
}

/* Remove a call from the list. */
void vblankCallRemove(s32 *call) {
    VBlankCall *prev = 0;
    VBlankCall *t;

    for (t = gVblankCalls; t != 0; t = t->next) {
        if (t == (VBlankCall *)call) {
            if (prev != 0) {
                prev->next = t->next;
            } else {
                gVblankCalls = t->next;
            }
        }
        prev = t;
    }
}

/* Add one. */
void vblankCallAdd(s32 *call) {
    ((VBlankCall *)call)->next = gVblankCalls;
    gVblankCalls = (VBlankCall *)call;
}

/* No calls. */
void vblankCallsClear(void) {
    gVblankCalls = 0;
}

/* Play the sound with this name. */
void soundPlayByName(s32 name, s32 voices, s32 pan, s32 volume) {
    Resource *res = resourceFind(0x16, name);

    if (res != 0) {
        soundPlayData(resourceData(res), voices, pan, volume);
    }
}

/* Do not shake any more. */
void shakeStop(void) {
    gShakeNow.vy = 0;
    gShakeNow.vx = 0;
    gShakeSpeed.vy = 0;
    gShakeSpeed.vx = 0;
    gShakeFrames = 0;
}

/* Shake it: x, y in pixels, reached after so many frames. */
void shakeStart(s32 x, s32 y, s32 frames) {
    if (frames != 0) {
        s32 speedY, speedX;

        y <<= 8;
        speedY = (y - gShakeNow.vy) / frames;
        x <<= 8;
        speedX = (x - gShakeNow.vx) / frames;
        gShakeSize.vy = y;
        gShakeSize.vx = x;
        gShakeFrames = frames;
        gShakeSpeed.vy = speedY;
        gShakeSpeed.vx = speedX;
    } else {
        gShakeNow.vy = y << 8;
        gShakeNow.vx = x << 8;
        gShakeFrames = 0;
    }
}

void instructionCacheFill(void);      /* 1,024 times nop, then the return */

/* Empty the instruction cache: run a function that is as large as it and does nothing. The unpacker uses its
 * place as a window, so it is written again first. */
void instructionCacheClear(void) {
    s32 *word = (s32 *)instructionCacheFill;
    s32 i;

    EnterCriticalSection();
    for (i = 0; i != 0x400; i++) {
        *word++ = 0;
    }
    instructionCacheFill();
    ExitCriticalSection();
}

/* As redScreenShow, on the same stack. Nobody calls it. */
void redScreenShow2(void) {
    RECT r;

    SetDispMask(1);
    r.w = 640;
    r.x = 0;
    r.y = 0;
    r.h = 224;
    redScreen(r)
}

void actorGetModelSize(Actor *, s16 *size);

#define toScale(t, value, normal) \
    t = ((value) << 12) / normal; \
    t -= 0x1000; \
    t /= 2; \
    t += 0x1000; \
    if (t > 0x10000) { \
        t = 0x8000; \
    } \
    if (t < 0x300) { \
        t = 0x300; \
    }

/* How large effects are on a character: half as different from normal as its height, and as its width.
 * bug: 0x8000 and more is below 0 in the s16. */
void actorSetEffectSize(Actor *actor) {
    s16 size[12];
    s32 t;

    actorGetModelSize(actor, size);
    toScale(t, size[1], 1067)
    actor->effectSize = t;
    toScale(t, SquareRoot0(size[0] * size[0] + size[2] * size[2]), 572)
    actor->effectWidth = t;
}
