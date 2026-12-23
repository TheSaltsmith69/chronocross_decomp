#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } Mtx_n0;
typedef struct { s32 vx, vy, vz, pad; } Vec_n0;
void OuterProduct12_n0(Vec_n0 *, Vec_n0 *, Vec_n0 *) asm("OuterProduct12");
void VectorNormal_n0(Vec_n0 *, Vec_n0 *) asm("VectorNormal");
/* Make a matrix orthonormal, starting from rows 0 and 1. */
s32 MatrixNormal_0(Mtx_n0 *m, Mtx_n0 *n) {
    Vec_n0 a, b, c;

    a.vx = m->m[0][0];
    a.vy = m->m[0][1];
    a.vz = m->m[0][2];
    b.vx = m->m[1][0];
    b.vy = m->m[1][1];
    b.vz = m->m[1][2];
    OuterProduct12_n0(&a, &b, &c);
    OuterProduct12_n0(&b, &c, &a);
    VectorNormal_n0(&a, &a);
    VectorNormal_n0(&b, &b);
    VectorNormal_n0(&c, &c);
    n->m[0][0] = a.vx;
    n->m[0][1] = a.vy;
    n->m[0][2] = a.vz;
    n->m[1][0] = b.vx;
    n->m[1][1] = b.vy;
    n->m[1][2] = b.vz;
    n->m[2][0] = c.vx;
    n->m[2][1] = c.vy;
    n->m[2][2] = c.vz;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mtx_n1;
typedef struct { s32 vx, vy, vz, pad; } Vec_n1;
void OuterProduct12_n1(Vec_n1 *, Vec_n1 *, Vec_n1 *) asm("OuterProduct12");
void VectorNormal_n1(Vec_n1 *, Vec_n1 *) asm("VectorNormal");
/* Make a matrix orthonormal, starting from rows 1 and 2. */
void MatrixNormal_1(Mtx_n1 *m, Mtx_n1 *n) {
    Vec_n1 a, b, c;

    b.vx = m->m[1][0];
    b.vy = m->m[1][1];
    b.vz = m->m[1][2];
    c.vx = m->m[2][0];
    c.vy = m->m[2][1];
    c.vz = m->m[2][2];
    OuterProduct12_n1(&b, &c, &a);
    OuterProduct12_n1(&a, &b, &c);
    VectorNormal_n1(&a, &a);
    VectorNormal_n1(&b, &b);
    VectorNormal_n1(&c, &c);
    n->m[0][0] = a.vx;
    n->m[0][1] = a.vy;
    n->m[0][2] = a.vz;
    n->m[1][0] = b.vx;
    n->m[1][1] = b.vy;
    n->m[1][2] = b.vz;
    n->m[2][0] = c.vx;
    n->m[2][1] = c.vy;
    n->m[2][2] = c.vz;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mtx_n2;
typedef struct { s32 vx, vy, vz, pad; } Vec_n2;
void OuterProduct12_n2(Vec_n2 *, Vec_n2 *, Vec_n2 *) asm("OuterProduct12");
void VectorNormal_n2(Vec_n2 *, Vec_n2 *) asm("VectorNormal");
/* Make a matrix orthonormal, starting from rows 2 and 0. */
void MatrixNormal_2(Mtx_n2 *m, Mtx_n2 *n) {
    Vec_n2 a, b, c;

    c.vx = m->m[2][0];
    c.vy = m->m[2][1];
    c.vz = m->m[2][2];
    a.vx = m->m[0][0];
    a.vy = m->m[0][1];
    a.vz = m->m[0][2];
    OuterProduct12_n2(&c, &a, &b);
    OuterProduct12_n2(&b, &c, &a);
    VectorNormal_n2(&a, &a);
    VectorNormal_n2(&b, &b);
    VectorNormal_n2(&c, &c);
    n->m[0][0] = a.vx;
    n->m[0][1] = a.vy;
    n->m[0][2] = a.vz;
    n->m[1][0] = b.vx;
    n->m[1][1] = b.vy;
    n->m[1][2] = b.vz;
    n->m[2][0] = c.vx;
    n->m[2][1] = c.vy;
    n->m[2][2] = c.vz;
}
