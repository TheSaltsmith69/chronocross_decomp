/* PsyQ library types, packet macros and GTE macros used by the game code.
 * Layouts and names follow Sony's libgte.h / libgpu.h. Only what converted files need is
 * here; add to it as more files are converted. */
#ifndef PSYQ_H
#define PSYQ_H

#include "common.h"

/* libgte */
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 r, g, b, cd; } CVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

/* libgpu */
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { RECT disp, screen; u8 isinter, isrgb24, pad0, pad1; } DISPENV;
typedef struct { u8 addr[3]; u8 len; } __attribute__((aligned(4))) P_TAG;  /* first word of every packet */
typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd, dfe, isbg, r0, g0, b0;
    u32 dr_env[16];
} DRAWENV;
typedef struct { u32 addr : 24, len : 8; } OT_TAG;  /* the same word for addPrim */
typedef struct { P_TAG tag; u32 code[1]; } DR_TPAGE;
typedef struct { P_TAG tag; u32 code[2]; } DR_MODE;
typedef struct { P_TAG tag; u32 code[2]; } DR_TWIN;
typedef struct { P_TAG tag; u32 code[2]; } DR_AREA;
typedef struct { P_TAG tag; u32 code[2]; } DR_OFFSET;
typedef struct { P_TAG tag; u32 code[15]; } DR_ENV;
typedef struct { P_TAG tag; u32 code[5]; } DR_MOVE;
typedef struct { P_TAG tag; u32 code[2]; } DR_STP;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
} POLY_F3;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} POLY_F4;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
} POLY_FT3;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
} POLY_GT3;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;

typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
} SPRT_16;
typedef SPRT_16 SPRT_8;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    u32 pad;
} LINE_F3;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
    u32 pad;
} LINE_F4;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} POLY_G3;
typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;

typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u32 pad;
} LINE_G4;

#define setaddr(p, a) (((OT_TAG *)(p))->addr = (u32)(a))
#define getaddr(p) (((OT_TAG *)(p))->addr)
#define addPrim(ot, p) { setaddr(p, getaddr(ot)); setaddr(ot, p); }
#define setRGB0(p, _r, _g, _b) { (p)->r0 = _r; (p)->g0 = _g; (p)->b0 = _b; }
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) { (p)->x0 = _x0; (p)->y0 = _y0; (p)->x1 = _x1; (p)->y1 = _y1; (p)->x2 = _x2; (p)->y2 = _y2; (p)->x3 = _x3; (p)->y3 = _y3; }
#define setXYWH(p, _x, _y, _w, _h) { (p)->x0 = _x; (p)->y0 = _y; (p)->x1 = _x + _w; (p)->y1 = _y; (p)->x2 = _x; (p)->y2 = _y + _h; (p)->x3 = _x + _w; (p)->y3 = _y + _h; }
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) { (p)->u0 = _u0; (p)->v0 = _v0; (p)->u1 = _u1; (p)->v1 = _v1; (p)->u2 = _u2; (p)->v2 = _v2; (p)->u3 = _u3; (p)->v3 = _v3; }
#define setUV3(p, _u0, _v0, _u1, _v1, _u2, _v2) { (p)->u0 = _u0; (p)->v0 = _v0; (p)->u1 = _u1; (p)->v1 = _v1; (p)->u2 = _u2; (p)->v2 = _v2; }
#define setUVWH(p, _u, _v, _w, _h) { (p)->u0 = _u; (p)->v0 = _v; (p)->u1 = _u + _w; (p)->v1 = _v; (p)->u2 = _u; (p)->v2 = _v + _h; (p)->u3 = _u + _w; (p)->v3 = _v + _h; }
#define setRECT(r, _x, _y, _w, _h) { (r)->x = _x; (r)->y = _y; (r)->w = _w; (r)->h = _h; }
#define getTPage(tp, abr, x, y) ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3f))
#define setlen(p, n) ((p)->tag.len = (n))
#define setcode(p, c) ((p)->code = (c))
#define setPolyF3(p) (setlen(p, 4), setcode(p, 0x20))
#define setPolyF4(p) (setlen(p, 5), setcode(p, 0x28))
#define setPolyFT4(p) (setlen(p, 9), setcode(p, 0x2C))
#define setPolyFT3(p) (setlen(p, 7), setcode(p, 0x24))
#define setPolyGT3(p) (setlen(p, 9), setcode(p, 0x34))
#define setPolyGT4(p) (setlen(p, 12), setcode(p, 0x3C))
#define setPolyG3(p) (setlen(p, 6), setcode(p, 0x30))
#define setLineF2(p) (setlen(p, 3), setcode(p, 0x40))
#define setLineF3(p) (setlen(p, 5), setcode(p, 0x48), (p)->pad = 0x55555555)
#define setLineG2(p) (setlen(p, 4), setcode(p, 0x50))
#define setLineF4(p) (setlen(p, 6), setcode(p, 0x4C), (p)->pad = 0x55555555)
#define setSprt(p) (setlen(p, 4), setcode(p, 0x64))
#define setSprt16(p) (setlen(p, 3), setcode(p, 0x7C))
#define setPolyG4(p) (setlen(p, 8), setcode(p, 0x38))
#define getTexWindow(r) ((r) ? (0xE2000000 | (((r)->y & 0xFF) >> 3) << 15 | (((r)->x & 0xFF) >> 3) << 10 | ((~((r)->h - 1) & 0xFF) >> 3) << 5 | ((~((r)->w - 1) & 0xFF) >> 3)) : 0)
#define setTexWindow(p, r) { setlen(p, 2); (p)->code[0] = getTexWindow(r); (p)->code[1] = 0; }
#define setDrawTPage(p, dfe, dtd, tpage) (setlen(p, 1), (p)->code[0] = 0xE1000000 | ((dtd) ? 0x200 : 0) | ((dfe) ? 0x400 : 0) | ((tpage) & 0x9FF))

#ifndef PSYQ_TYPES_ONLY     /* libgpu defines these functions itself */
void AddPrim(void *ot, void *p);
void *memcpy(void *dst, const void *src, u32 n);
void SetDrawMove(DR_MOVE *p, RECT *rect, s32 x, s32 y);
DISPENV *GetDispEnv(DISPENV *env);
u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
u16 GetClut(s32 x, s32 y);
DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
DRAWENV *PutDrawEnv(DRAWENV *env);
DISPENV *PutDispEnv(DISPENV *env);
void SetDispMask(s32 mask);
DRAWENV *GetDrawEnv(DRAWENV *env);
void SetDrawEnv(DR_ENV *p, DRAWENV *env);
void SetDrawOffset(DR_OFFSET *p, u16 *ofs);
void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
void SetDrawStp(DR_STP *p, s32 on);
void DrawPrim(void *p);
void SetTexWindow(DR_TWIN *p, RECT *tw);
void SetDrawArea(DR_AREA *p, RECT *r);
void SetLineF3(LINE_F3 *p);
void SetDrawTPage(DR_TPAGE *p, s32 dfe, s32 dtd, s32 tpage);
void SetLineF4(LINE_F4 *p);
void ClearOTagR(u32 *ot, s32 n);
void ClearOTag(u32 *ot, s32 n);
void DrawOTag(u32 *p);
s32 BreakDraw(void);               /* stop drawing; what is left, or -1 */
void ContinueDraw(u32 *ot, s32 rest);
s32 IsIdleGPU(s32 n);
void ClearImage(RECT *, s32, s32, s32);
s32 VSync(s32 mode);
s32 PadChkVsync(void);
s32 GetODE(void);
void ResetGraph(s32 mode);
void VSyncCallback(void (*func)(void));
void ResetCallback(void);
void PadInitDirect(u8 *a, u8 *b);
void PadStartCom(void);
void PadStopCom(void);
void ChangeClearPAD(s32 on);
void InitCARD(s32 on);
void SsUtReverbOff(void);
void SpuSetReverb(s32 on);
void *DrawSyncCallback(void *func);

void *memmove(void *dst, void *src, s32 n);
void bzero(void *p, s32 n);
void *memset(void *dst, s32 c, u32 n);
s32 rand(void);

MATRIX *RotMatrix(SVECTOR *r, MATRIX *matrix);
MATRIX *CompMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
MATRIX *RotMatrix_gte(SVECTOR *r, MATRIX *matrix);
MATRIX *RotMatrixZYX(SVECTOR *r, MATRIX *matrix);
MATRIX *RotMatrixZYX_gte(SVECTOR *r, MATRIX *matrix);
void PushMatrix(void);
void PopMatrix(void);
s32 RotTrans(SVECTOR *v0, VECTOR *v1, s32 *flag);
s32 RotAverageNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);
void ApplyMatrixLV(MATRIX *matrix, VECTOR *v0, VECTOR *v1);
void SetBackColor(s32 r, s32 g, s32 b);
void SetFarColor(s32 r, s32 g, s32 b);
void SetFogNear(s32 near, s32 h);
void InitGeom(void);
void OuterProduct12(VECTOR *v0, VECTOR *v1, VECTOR *v2);
s32 CatPrim(void *p0, void *p1);
s32 MargePrim(void *p0, void *p1);
s32 MatrixNormal(MATRIX *m, MATRIX *n);
s32 MatrixNormal_0(MATRIX *m, MATRIX *n);
s32 MatrixNormal_1(MATRIX *m, MATRIX *n);
s32 MatrixNormal_2(MATRIX *m, MATRIX *n);
void ScaleMatrix(MATRIX *matrix, VECTOR *v);
s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
void SetRotMatrix(MATRIX *matrix);
void SetTransMatrix(MATRIX *matrix);
void Square0(VECTOR *v0, VECTOR *v1);
s32 SquareRoot0(s32 a);
void ApplyMatrix(MATRIX *matrix, SVECTOR *v0, VECTOR *v1);
void ApplyMatrixSV(MATRIX *matrix, SVECTOR *v0, SVECTOR *v1);
void RotTransSV(SVECTOR *v0, SVECTOR *v1, s32 *flag);
s32 VectorNormal(VECTOR *v0, VECTOR *v1);
void ApplyRotMatrix(SVECTOR *v0, VECTOR *v1);
void SetLightMatrix(MATRIX *matrix);
void SetColorMatrix(MATRIX *matrix);
void NormalColorCol(SVECTOR *normal, CVECTOR *in, CVECTOR *out);
void ColorMatCol(SVECTOR *normal, CVECTOR *in, CVECTOR *out, s32 power);
void DpqColor(CVECTOR *in, s32 p, CVECTOR *out);
void DpqColor3(CVECTOR *in0, CVECTOR *in1, CVECTOR *in2, s32 p, CVECTOR *out0, CVECTOR *out1, CVECTOR *out2);
void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2);
s32 DrawSync(s32 mode);
s32 LoadImage(RECT *rect, void *p);
s32 StoreImage(RECT *rect, void *p);
s32 LoadImage2(RECT *rect, void *p);
s32 StoreImage2(RECT *rect, void *p);
s32 MoveImage(RECT *rect, s32 x, s32 y);
s32 MoveImage2(RECT *rect, s32 x, s32 y);
s32 PadGetState(s32 port);
s32 PadInfoAct(s32 port, s32 act, s32 term);   /* about the motors of a controller */
#endif

/* memory card, files, events */
typedef struct DIRENTRY {
    char name[20];
    s32 attr, size;
    struct DIRENTRY *next;
    s32 head;
    char system[4];
} DIRENTRY;
DIRENTRY *firstfile(char *name, DIRENTRY *d);
DIRENTRY *nextfile(DIRENTRY *d);
s32 PClseek(s32 fd, s32 offset, s32 from);
/* Commands for the drive. */
enum {
    CdlNop = 1, CdlSetloc, CdlPlay, CdlForward, CdlBackward, CdlReadN, CdlStandby, CdlStop, CdlPause, CdlInit, CdlMute,
    CdlDemute, CdlSetfilter, CdlSetmode, CdlGetparam, CdlGetlocL, CdlGetlocP, CdlGetTN = 0x13, CdlGetTD, CdlSeekL,
    CdlSeekP, CdlReadS = 0x1B
};
/* What the callbacks get. */
enum { CdlNoIntr, CdlDataReady, CdlComplete, CdlAcknowledge, CdlDataEnd, CdlDiskError };
#define CdlStatShellOpen 0x10       /* first byte of the result: the lid is or was open */
#define CdlModeSpeed     0x80       /* for CdlSetmode: double speed, ... */
#define CdlModeSize1     0x20       /* ... sectors of 2,340 bytes */
s32 CdInit(void);
s32 CdSetDebug(s32 level);
void CdDataCallback(void *func);
s32 CdDataSync(s32 mode);
s32 CdStatus(void);
s32 CdMode(void);
s32 CdReady(s32 mode, u8 *result);
s32 CdSync(s32 mode, u8 *result);
s32 CdSyncCallback(void *func);
s32 CdReadyCallback(void *func);
s32 CdControl(u8 command, u8 *param, u8 *result);
s32 CdControlF(u8 command, u8 *param);
s32 CdGetSector(void *dst, s32 words);
s32 CdPosToInt(u8 *pos);
void CdFlush(void);
s32 open(char *name, s32 mode);
s32 PCopen(char *name, s32 flags, s32 perms);   /* files on the PC of a developer */
s32 PCread(s32 fd, void *buf, s32 n);
u8 *CdIntToPos(s32 sector, u8 *pos);
s32 CdControlB(s32 command, u8 *param, u8 *result);
s32 close(s32 fd);
s32 lseek(s32 fd, s32 offset, s32 whence);
s32 read(s32 fd, void *buf, s32 n);
s32 write(s32 fd, void *buf, s32 n);
void _card_clear(s32 port);
s32 OpenEvent(u32 desc, s32 spec, s32 mode, void *func);
s32 CloseEvent(s32 event);
s32 EnableEvent(s32 event);
s32 TestEvent(s32 event);
void UnDeliverEvent(u32 desc, s32 spec);
#define SwCARD 0xF4000001
#define HwCARD 0xF0000011
#define EvSpIOE 4
#define EvSpERROR 0x8000
#define EvSpTIMOUT 0x100
#define EvSpNEW 0x2000
#define EvMdINTR 0x1000
#define EvMdNOINTR 0x2000
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, char *src);
char *strstr(char *s, char *find);
u32 strtoul(char *s, char **end, u32 base);

/* inline GTE code */
#define gte_ldv0(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldv3(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtps() __asm__ volatile ("nop; nop; rtps")
#define gte_rtpt() __asm__ volatile ("nop; nop; rtpt")
#define gte_stsxy(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_SetRotMatrix(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
/* the first three corners of a POLY_GT3 / POLY_GT4 */
#define gte_stsxy3_gt3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_ldv1(r0) __asm__ volatile ("lwc2 $2, 0(%0); lwc2 $3, 4(%0)" : : "r"(r0))
#define gte_ldv2(r0) __asm__ volatile ("lwc2 $4, 0(%0); lwc2 $5, 4(%0)" : : "r"(r0))
#define gte_stv012c(r0) __asm__ volatile ("swc2 $0, 0(%0); swc2 $1, 4(%0); swc2 $2, 8(%0); swc2 $3, 12(%0); swc2 $4, 16(%0); swc2 $5, 20(%0)" : : "r"(r0) : "memory")
#define gte_ldsxy3(r0, r1, r2) __asm__ volatile ("mtc2 %0, $12; mtc2 %2, $14; mtc2 %1, $13" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_ldopv1(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; lw $14, 8(%0); ctc2 $13, $2; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldopv2(r0) __asm__ volatile ("lwc2 $11, 8(%0); lwc2 $9, 0(%0); lwc2 $10, 4(%0)" : : "r"(r0))
#define gte_op12() __asm__ volatile ("nop; nop; op 1")
#define gte_ldclmv(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 6(%0); lhu $14, 12(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_rtir() __asm__ volatile ("nop; nop; mvmva 1, 0, 3, 3, 0")
#define gte_stclmv(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 6(%0); sh $14, 12(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ldlv0(r0) __asm__ volatile ("lhu $13, 4(%0); lhu $12, 0(%0); sll $13, $13, 16; or $12, $12, $13; mtc2 $12, $0; lwc2 $1, 8(%0)" : : "r"(r0) : "$12", "$13")
#define gte_stlvnl(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
#define gte_ldlvl(r0) __asm__ volatile ("lwc2 $9, 0(%0); lwc2 $10, 4(%0); lwc2 $11, 8(%0)" : : "r"(r0))
#define gte_sqr0() __asm__ volatile ("nop; nop; sqr 0")
#define gte_ldsxy0(r0) __asm__ volatile ("mtc2 %0, $12" : : "r"(r0))
#define gte_ldsxy1(r0) __asm__ volatile ("mtc2 %0, $13" : : "r"(r0))
#define gte_nclip() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")
#define gte_stv0(r0) __asm__ volatile ("swc2 $0, 0(%0); swc2 $1, 4(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_f3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 12(%0); swc2 $14, 16(%0)" : : "r"(r0) : "memory")
/* the first three corners of a POLY_FT3 */
#define gte_stsxy3_ft3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz(r0) __asm__ volatile ("swc2 $19, 0(%0)" : : "r"(r0) : "memory")
#define gte_stszotz(r0) __asm__ volatile ("mfc2 $12, $19; nop; sra $12, $12, 2; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsz3c(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

#define gte_stsz3(r0, r1, r2) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 0(%1); swc2 $19, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy0(r0) __asm__ volatile ("swc2 $12, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")
#define gte_rtv0() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_stsv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_rt() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stlvsv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; andi $12, $12, 0xFFFF; sll $13, $13, 16; or $12, $12, $13; sw $12, 0(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_SetBackColor(r, g, b) __asm__ volatile ("sll $12, %0, 4; sll $13, %1, 4; sll $14, %2, 4; ctc2 $12, $13; ctc2 $13, $14; ctc2 $14, $15" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")
#define gte_ldrgb(r0) __asm__ volatile ("lwc2 $6, 0(%0)" : : "r"(r0))
#define gte_strgb(r0) __asm__ volatile ("swc2 $22, 0(%0)" : : "r"(r0) : "memory")
#define gte_strgb3(r0, r1, r2) __asm__ volatile ("swc2 $20, 0(%0); swc2 $21, 0(%1); swc2 $22, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_nccs() __asm__ volatile ("nop; nop; nccs")
#define gte_ncct() __asm__ volatile ("nop; nop; ncct")
/* addPrim that sets the length as well: n is length << 8 */
#define gte_AddPrim(ot, p, n) __asm__ volatile ("lw $12, 0(%0); lui $13, " #n "; or $12, $12, $13; lui $13, 0x00FF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")

#endif
