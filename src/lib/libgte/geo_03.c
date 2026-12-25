#include "psyq.h"

void OuterProduct12(VECTOR *, VECTOR *, VECTOR *);
s32 VectorNormal(VECTOR *, VECTOR *);

/* Make a matrix orthonormal, starting from rows 0 and 1. */
s32 MatrixNormal_0(MATRIX *m, MATRIX *n) {
    VECTOR a, b, c;

    a.vx = m->m[0][0];
    a.vy = m->m[0][1];
    a.vz = m->m[0][2];
    b.vx = m->m[1][0];
    b.vy = m->m[1][1];
    b.vz = m->m[1][2];
    OuterProduct12(&a, &b, &c);
    OuterProduct12(&b, &c, &a);
    VectorNormal(&a, &a);
    VectorNormal(&b, &b);
    VectorNormal(&c, &c);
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

/* Make a matrix orthonormal, starting from rows 1 and 2. */
s32 MatrixNormal_1(MATRIX *m, MATRIX *n) {
    VECTOR a, b, c;

    b.vx = m->m[1][0];
    b.vy = m->m[1][1];
    b.vz = m->m[1][2];
    c.vx = m->m[2][0];
    c.vy = m->m[2][1];
    c.vz = m->m[2][2];
    OuterProduct12(&b, &c, &a);
    OuterProduct12(&a, &b, &c);
    VectorNormal(&a, &a);
    VectorNormal(&b, &b);
    VectorNormal(&c, &c);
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

/* Make a matrix orthonormal, starting from rows 2 and 0. */
s32 MatrixNormal_2(MATRIX *m, MATRIX *n) {
    VECTOR a, b, c;

    c.vx = m->m[2][0];
    c.vy = m->m[2][1];
    c.vz = m->m[2][2];
    a.vx = m->m[0][0];
    a.vy = m->m[0][1];
    a.vz = m->m[0][2];
    OuterProduct12(&c, &a, &b);
    OuterProduct12(&b, &c, &a);
    VectorNormal(&a, &a);
    VectorNormal(&b, &b);
    VectorNormal(&c, &c);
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
