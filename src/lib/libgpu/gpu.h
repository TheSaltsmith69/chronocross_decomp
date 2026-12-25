/* The graphics library (libgpu): its state, its functions and the registers. */
#ifndef GPU_H
#define GPU_H

#define PSYQ_TYPES_ONLY
#include "psyq.h"

typedef struct {
    u8 type;            /* line of gVramWidths, gVramHeights */
    u8 queued;          /* 1: drawing goes through the queue */
    u8 level;           /* SetGraphDebug: 1: check rectangles, 2: print everything */
    u8 reverse;
    s16 w, h;           /* of the video memory */
    volatile s32 busy;  /* something was queued: call sync when all is done */
    s32 (*sync)();      /* DrawSyncCallback */
    DRAWENV draw;       /* 0x10, the last one that was set */
    DISPENV disp;       /* 0x6C */
} GraphState;

/* GPU_table: the functions for this machine. */
typedef struct {
    char *version;
    s32 (*addque)();
    s32 (*addque2)();   /* (func, arg1, size of arg1 if it is to be copied, arg2) */
    s32 (*clr)();       /* fill a rectangle */
    s32 (*ctl)();       /* control command */
    s32 (*cwb)();       /* send words */
    s32 (*cwc)();       /* send a list by DMA */
    s32 (*drs)();       /* read a picture */
    s32 (*dws)();       /* write a picture */
    s32 (*exeque)();
    s32 (*getctl)();
    s32 (*otc)();       /* clear an ordering table by DMA */
    s32 (*param)();
    s32 (*reset)();
    u32 (*status)();
    s32 (*sync)();
} GraphFuncs;

/* What waits in the queue. */
typedef struct {
    s32 (*func)();
    u32 arg1, arg2;
    u32 data[21];       /* copy of what arg1 points to */
} GraphCall;

/* The part of the screen a picture of a certain width covers. */
typedef struct { u16 start, end; } ScreenRange;

/* Bits of *gpuStatusReg and *gGpuDmaChcr. */
#define GPU_READY 0x04000000
#define GPU_CAN_READ 0x08000000
#define GPU_DMA_BUSY 0x01000000

extern GraphState GEnv;
extern u8 GEnv_debug;           /* GEnv.level */
extern u8 GEnv_reverse;         /* GEnv.reverse */
extern GraphFuncs *GPU_table;
extern s32 (*GPU_printf)();
extern s32 gVramWidths[];
extern s32 gVramHeights[];
extern ScreenRange gScreenRanges[2][5];
extern u8 gDotClocks[];
extern u32 gOtLast;
extern u8 gOtEnd[];
extern u32 gMovePacket[];
extern u32 gClearPacket[];
extern u32 gClearPacketEnd[];
extern u8 gGpuControlCopy[];
extern volatile GraphCall gGpuQueue[];
extern volatile s32 _qin;
extern volatile s32 _qout;
extern s32 gAddqueMask;
extern s32 gExequeMask;
extern s32 gGpuResetMask;
extern s32 gGpuAlarmTime;
extern s32 gGpuAlarmCount;

extern volatile u32 *gpuStatusReg;
extern volatile u32 *gGpuData;
extern volatile u32 *gGpuDmaMadr;
extern volatile u32 *gGpuDmaBcr;
extern volatile u32 *gGpuDmaChcr;
extern volatile u32 *gOtDmaMadr;
extern volatile u32 *gOtDmaBcr;
extern volatile u32 *gOtDmaChcr;
extern volatile u32 *gGpuDpcr;
/* the same registers for break.c and param.c */
extern volatile u32 *gGpuStatus1;
extern volatile u32 *gGpuDmaMadr1;
extern volatile u32 *gGpuDmaBcr1;
extern volatile u32 *gGpuDmaChcr1;
extern volatile u32 *gGpuControl2;
extern volatile u32 *gGpuData2;

extern char gResetGraphId[];
extern char gResetGraphVersion[];
extern char gResetGraphFormat[];
extern char gGraphDebugFormat[];
extern char gGraphQueueFormat[];
extern char gGetGraphDebugFormat[];
extern char gDispMaskFormat[];
extern char gDrawSyncFormat[];
extern char gBadRectFormat[];
extern char gRectNameFormat[];
extern char gRectFormat[];
extern char gClearImageName[];
extern char gClearImage2Name[];
extern char gLoadImageName[];
extern char gLoadImage2Name[];
extern char gStoreImageName[];
extern char gMoveImageName[];
extern char gClearOTagFormat[];
extern char gClearOTagRFormat[];
extern char gDrawOTagFormat[];
extern char gPutDrawEnvFormat[];
extern char gDrawOTagEnvFormat[];
extern char gPutDispEnvFormat[];
extern char gGpuTimeoutFormat[];
extern char gTPageFormat[];
extern char gClutFormat[];

/* break.c */
u32 BreakDraw(void);
s32 IsIdleGPU(s32 max);
void ContinueDraw(u32 *a, u32 *b);

/* e03.c */
DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);

/* e04.c */
DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);

/* p00.c */
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);

/* p01.c */
u16 GetClut(s32 x, s32 y);

/* param.c */
void GetDrawEnv2(u8 *p);
void GetDrawMode(u32 *p);
void GetTexWindow(u32 *p);
void GetDrawArea(u32 *p);
void GetDrawOffset(u32 *p);
u32 gpuGetInfo(s32 x);

/* sys.c */
s32 ResetGraph(s32 mode);
u8 SetGraphDebug(u8 level);
s32 SetGraphQueue(s32 mode);
s32 GetGraphDebug(void);
s32 (*DrawSyncCallback(s32 (*func)()))();
void SetDispMask(s32 mask);
s32 DrawSync(s32 mode);
void checkRECT(char *name, RECT *r);
s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
s32 ClearImage2(RECT *rect, u8 r, u8 g, u8 b);
s32 LoadImage(RECT *rect, u32 *p);
s32 StoreImage(RECT *rect, u32 *p);
s32 MoveImage(RECT *r, s32 x, s32 y);
u32 *ClearOTag(u32 *ot, s32 n);
u32 *ClearOTagR(u32 *ot, s32 n);
void DrawPrim(u32 *p);
void DrawOTag(u32 *ot);
DRAWENV *PutDrawEnv(DRAWENV *env);
void DrawOTagEnv(u32 *ot, DRAWENV *env);
DRAWENV *GetDrawEnv(DRAWENV *env);
DISPENV *PutDispEnv(DISPENV *env);
DISPENV *GetDispEnv(DISPENV *env);
u32 GetODE(void);
void SetDrawArea(DR_AREA *p, RECT *r);
void SetDrawOffset(DR_OFFSET *p, s16 *ofs);
void SetDrawEnv(u32 *p0, DRAWENV *e);
void SetDrawEnv2(u32 *p0, DRAWENV *e);
u32 get_mode(s32 dfe, s32 dtd, s32 tpage);
u32 get_cs(s16 x, s16 y);
u32 get_ce(s16 x, s16 y);
u32 get_ofs(s32 x, s32 y);
u32 get_tw(RECT *tw);
u32 _status(void);
s32 _otc(u32 *a, s32 n0);
s32 _clr(RECT *r, u32 c);
s32 _dws(RECT *r, u32 *p);
s32 _drs(RECT *r, u32 *p);
void _ctl(u32 x);
u8 _getctl(s32 arg0);
s32 _cwb(u32 *src, s32 n);
void _cwc(u32 *list);
u32 _param(u32 x);
void _addque(s32 (*f)(), u32 *p, u32 arg);
s32 _addque2(s32 (*f)(), u32 *p, s32 n, u32 arg);
s32 _exeque(void);
s32 _reset(s32 mode);
s32 _sync(s32 mode);
void gpuSetAlarm(void);
s32 gpuGetAlarm(void);
s32 _version(s32 mode);
s32 LoadImage2(RECT *rect, u32 *p);
s32 StoreImage2(RECT *rect, u32 *p);
s32 MoveImage2(RECT *r, s32 x, s32 y);
s32 DrawOTag2(u32 *p);
void _GPU_ResetCallback(void);
void gpuMemset(u8 *p, s32 c, s32 n);

/* other libraries */
s32 printfStub();
s32 ResetCallback();
s32 DMACallback(s32, void *);
s32 SetIntrMask(s32);
s32 VSync(s32);
s32 GetVideoMode(void);

#endif
