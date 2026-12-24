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
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

/* libgpu */
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { RECT disp, screen; u8 isinter, isrgb24, pad0, pad1; } DISPENV;
typedef struct { u8 addr[3]; u8 len; } P_TAG;   /* first word of every packet */
typedef struct { P_TAG tag; u32 code[5]; } DR_MOVE;
typedef struct { P_TAG tag; u32 code[2]; } DR_STP;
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

#define setlen(p, n) ((p)->tag.len = (n))

void AddPrim(void *ot, void *p);
void *memcpy(void *dst, const void *src, u32 n);
void SetDrawMove(DR_MOVE *p, RECT *rect, s32 x, s32 y);
DISPENV *GetDispEnv(DISPENV *env);
s32 GetTPage(s32 tp, s32 abr, s32 x, s32 y);

void *memset(void *dst, s32 c, u32 n);
s32 rand(void);

MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
MATRIX *CompMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void Square0(VECTOR *v0, VECTOR *v1);
s32 SquareRoot0(s32 a);
void ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
s32 VectorNormal(VECTOR *v0, VECTOR *v1);
void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2);
s32 DrawSync(s32 mode);
s32 LoadImage(RECT *rect, void *p);
s32 StoreImage(RECT *rect, void *p);
s32 MoveImage(RECT *rect, s32 x, s32 y);

/* inline GTE code */
#define gte_ldv0(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldv3(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtps() __asm__ volatile ("nop; nop; rtps")
#define gte_rtpt() __asm__ volatile ("nop; nop; rtpt")
#define gte_stsxy(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
/* the first three corners of a POLY_GT3 / POLY_GT4 */
#define gte_stsxy3_gt3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")

#endif
