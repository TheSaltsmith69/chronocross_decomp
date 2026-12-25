#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801CB0AC, see
 * docs/effect_commands.md). */
enum {
    EFC_FREE = 0x180,     /* s dummy, s dummy */
    EFC_CHANGE = 0x181,   /* s dummy, s dummy */
};

typedef struct {
    s32 col;
    u32 a, b;
} Prim;
typedef struct {
    u8 tag[3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    CVECTOR c1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    CVECTOR c2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
} Gt3;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim2;
typedef struct {
    u8 addr[3];
    u8 len;
    CVECTOR c0;
    s32 xy0;
    u32 uvclut;
    CVECTOR c1;
    s32 xy1;
    u32 uvtpage;
    CVECTOR c2;
    s32 xy2;
    u16 uv2, pad26;
    CVECTOR c3;
    s32 xy3;
    u16 uv3, pad32;
} PolyGT4;
typedef struct {
    s32 col;
    u32 a, b;
} Prim3;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim4;
typedef struct {
    SVECTOR p0;
    SVECTOR p1;
    s32 vel[3];
    u8 pad1C[0x4];
    u16 uv0, uv1, tpage, clut;
    s32 t, tmax;
} Spark;
typedef struct {
    u8 addr[3];
    u8 len, r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad;
} PolyFT3;
typedef struct {
    s16 a, b;
} Pair;
typedef struct {
    SVECTOR pos;
    SVECTOR pos2;
    s32 dx, dy, dz, pad1C;
    Pair uv;
    u16 attr, clut;
    s32 timer, delay;
} Spark2;

extern s32 D_800A1204;
extern SVECTOR D_801CB040;
extern VECTOR D_801CB048;
extern s32 D_801CB08C;
extern s32 D_801CB090;
extern s32 D_801CB094;
extern s32 D_801CB098[2];
extern s32 D_801CB0A0;
extern s32 D_801CB0A4;
extern s32 D_801CB0A8;
extern u8 D_801CB0AC[];
extern u16 D_801CB100;
extern u16 D_801CB102;
extern CVECTOR D_801CB104;
extern u16 D_801CB108;
extern u16 D_801CB10A;
extern u32 *D_801CB10C;
extern MATRIX D_801CB120[];
extern s32 D_801CB160[];
extern SVECTOR D_801CB168;
extern SVECTOR D_801CB170[4];
extern CVECTOR D_801CB190[4];
extern u16 D_801CB1A0[8];
extern SVECTOR *D_801CB1B0[2][5];
extern CVECTOR *D_801CB1E0[2][5];
extern u16 D_801CB210[2][5];
extern u16 D_801CB224;
extern u16 D_801CB226_y4 asm("D_801CB224+2");
extern Actor *D_801CB22C;
extern BattleChar *D_801CB230;
extern u16 D_801CB366 asm("D_801CB224+2");

void halfMatrixSet(s32 n, MATRIX *src);
void halfHiddenSet(s32 arg0, s32 arg1);
void splitHeightSet(s32 arg0);
void splitActorDraw(Actor *obj, u32 *arg1);
void drawParts(Actor *obj, u32 *arg1);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv01, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void drawQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv01, u32 uv23);
s32 edgeCut(SVECTOR *p0, SVECTOR *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y, SVECTOR *outp, s8 *outc, u16 *outuv);
s32 splitDrawTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, u32 uv01, u16 uv2);
s32 splitDrawQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, CVECTOR *c3, u32 uv01, u32 uv23);
void sparkParts(Actor *obj, s32 arg1);
void sparkTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim3 *p);
void sparkQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim4 *p);
s32 sparkTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, u32 uv01, u16 uv2);
s32 sparkQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, CVECTOR *c3, u32 uv01, u32 uv23);
void rotatePoint(SVECTOR *p, SVECTOR *c, s16 angle, s16 axis);
void sparkTask(Spark *sp);
s32 sparkMake(void);
void commandFree();
void commandChange();
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_FREE/EFC_CHANGE run the effects, others go to the
 * default handler. Modes 0, EFC_FREE, EFC_CHANGE, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_FREE:
        commandFree(arg1);
        break;
    case EFC_CHANGE:
        commandChange(arg1);
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

/* Store a 32-byte record in slot N. */
void halfMatrixSet(s32 n, MATRIX *src) {
    D_801CB120[n] = *src;
}

/* Hide (1) or show (0) the half n of the cut model. */
void halfHiddenSet(s32 arg0, s32 arg1) {
    D_801CB160[arg0] = arg1;
}

/* The height at which the model is cut in two. */
void splitHeightSet(s32 arg0) {
    D_801CB094 = arg0;
}

/* Per-frame update of the effect object: refresh its model and matrices, load the camera
 * matrix into the GTE, draw, and publish the object's position (in whole units). */
void splitActorDraw(Actor *obj, u32 *arg1) {
    SVECTOR a;
    SVECTOR b;
    VECTOR c;
    VECTOR d;

    a = D_801CB040;
    memset(&b, 0, sizeof(b));
    c = D_801CB048;
    memset(&d, 0, sizeof(d));
    actorBoneMatrices(obj);
    actorWorldMatrices(obj);
    actorGetBox(obj, (SVECTOR *)((u8 *)obj + 0x1E4), (SVECTOR *)((u8 *)obj + 0x1EC));
    shadowDraw(obj, arg1);
    actorSkin(obj, D_800A123C, D_800A1240);
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    drawParts(obj, arg1);
    D_801CB168.vx = obj->pos.vx >> 12;
    D_801CB168.vy = obj->pos.vy >> 12;
    D_801CB168.vz = obj->pos.vz >> 12;
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void drawParts(Actor *obj, u32 *arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *m0, *m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB10C = arg1;
    D_801CB08C = 0;
    m0 = D_800A123C;
    nparts = *obj->model->meshes;
    m1 = D_800A1240;
    for (i = 0; i < nparts; i++) {
        D_801CB104 = obj->colors[i];
        D_801CB104.r = D_801CB104.r * obj->color.r / 128;
        D_801CB104.g = D_801CB104.g * obj->color.g / 128;
        D_801CB104.b = D_801CB104.b * obj->color.b / 128;
        D_801CB102 = obj->clut;
        D_801CB100 = obj->tpage & 0xFF9F;
        cd = D_801CB104.cd;
        D_801CB100 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CB104.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CB104.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CB104.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CB104.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CB104.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CB104.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    drawTris(m0, m1, p->a, (Prim *)p->b);
                    break;
                case 0x2C:
                    drawQuads(m0, m1, p->a, (Prim2 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR c0, c1, c2;
    SVECTOR *s;
    s32 pos;
    SVECTOR *d0, *d1, *d2;
    CVECTOR *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB090 = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CB10A = f0;
        D_801CB108 = f1;
        cur = tex;
        D_801CB090++;
        if (i0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i0);
            s->pad = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i1);
            s->pad = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i2);
            s->pad = i2;
            v2 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a >> 16;
            tex = a;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.pad;
        col = p->col;
        w1 = v1.pad;
        w2 = v2.pad;
        c0 = *(CVECTOR *)((u8 *)cols + (w0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (w1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (w2 >> 1));
        splitDrawTri(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsz3c(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

/* Draw one gouraud textured triangle; normals give environment-map coordinates when requested. */
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv01, u16 uv2) {
    s32 sz[4];
    s32 flag;
    s32 otz;
    Gt3 *p;

    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flag);
    gte_nclip();
    gte_stopz(&otz);
    if (otz <= 0 || flag < 0) {
        return;
    }
    if ((u8 *)((Gt3 *)D_1F800014 + 2) > D_1F80000C) {
        return;
    }
    p = (Gt3 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    gte_stopz(&otz);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    if (D_801CB104.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (otz < sz[1]) {
            otz = sz[1];
        }
        if (otz < sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= D_800A1204;
    p->c0 = D_801CB104;
    p->c1 = D_801CB104;
    p->c2 = D_801CB104;
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801CB104.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CB102 + ((s16)D_801CB10A << 6)) << 16);
    *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CB100 + (s16)D_801CB108) << 16);
    *(u16 *)&p->u2 = uv2;
    if (D_801CB104.cd & 0x60) {
        p->u0 = ((s8)n0->r >> 1) + 0x40;
        p->v0 = ((s8)n0->g >> 1) - 0x40;
        p->u1 = ((s8)n1->r >> 1) + 0x40;
        p->v1 = ((s8)n1->g >> 1) - 0x40;
        p->u2 = ((s8)n2->r >> 1) + 0x40;
        p->v2 = ((s8)n2->g >> 1) - 0x40;
        if (!(D_801CB104.cd & 0x80)) {
            p->tpage = ((D_801CB104.cd & 0xC) << 3) | 0x95;
            p->clut = 0x3BC0;
        }
        if (D_801CB104.cd & 0x40) {
            SetSemiTrans(p, 1);
            AddPrim(&D_801CB10C[otz], p);
            p = (Gt3 *)D_1F800014;
            D_1F800014 = (u8 *)(p + 1);
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            p->c0 = D_801CB104;
            p->c1 = D_801CB104;
            p->c2 = D_801CB104;
            p->len = 9;
            p->c0.cd = 0x34;
            if (D_801CB104.cd & 2) {
                SetSemiTrans(p, 1);
            } else {
                SetSemiTrans(p, 0);
            }
            *(u32 *)&p->u0 = (uv01 & 0xFFFF) | ((D_801CB102 + ((s16)D_801CB10A << 6)) << 16);
            *(u32 *)&p->u1 = (uv01 >> 16) | ((D_801CB100 + (s16)D_801CB108) << 16);
            *(u16 *)&p->u2 = uv2;
        }
    }
    AddPrim(&D_801CB10C[otz], p);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    SVECTOR *s;
    SVECTOR *d0, *d1, *d2, *d3;
    s32 pos, n, k, col, col2;
    u32 a, b;
    u16 f0, f1;
    s16 i0, i1, i2, i3, j0, j1, j2, j3;

    pos = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a;
    i3 = a >> 16;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        j0 = i0;
        j1 = i1;
        j2 = i2;
        j3 = i3;
        D_801CB10A = f0;
        D_801CB108 = f1;
        if (j0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j0);
            s->pad = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j1);
            s->pad = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j2);
            s->pad = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j3);
            s->pad = j3;
            v3 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a;
            i3 = a >> 16;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        *d3 = v3;
        pos += 32;
        n--;
        col2 = p->col2;
        j0 = v0.pad;
        j1 = v1.pad;
        j2 = v2.pad;
        j3 = v3.pad;
        col = p->col;
        c0 = *(CVECTOR *)((u8 *)cols + (j0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (j1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (j2 >> 1));
        c3 = *(CVECTOR *)((u8 *)cols + (j3 >> 1));
        splitDrawQuad(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define gte_ldv0_x4(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))

#define gte_ldv3_x4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))

#define gte_rtps_x4() __asm__ volatile ("nop; nop; rtps")

#define gte_rtpt_x4() __asm__ volatile ("nop; nop; rtpt")

#define gte_nclip_x4() __asm__ volatile ("nop; nop; nclip")

#define gte_avsz3_x4() __asm__ volatile ("nop; nop; avsz3")

#define gte_stflg_x4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_stopz_x4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stotz_x4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy_x4(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3c_x4(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

#define gte_stsz3c_x4(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

/* Draws a textured, gouraud-shaded quad (two GT4 prims when the draw flags ask for an extra
   environment-mapped pass, with UVs taken from the vertex normals). */
void drawQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2,
                   CVECTOR *n3, u32 uv01, u32 uv23) {
    s32 sxy[3];
    s32 sz[3];
    s32 flg;
    s32 otz;
    PolyGT4 *prim;
    u32 tp;

    gte_ldv3_x4(v0, v1, v2);
    gte_rtpt_x4();
    gte_stflg_x4(&flg);
    gte_nclip_x4();
    gte_stopz_x4(&otz);
    gte_stsxy3c_x4(sxy);
    gte_ldv0_x4(v3);
    gte_rtps_x4();
    if (otz <= 0) {
        gte_nclip_x4();
        gte_stopz_x4(&otz);
        if (otz >= 0) {
            return;
        }
    }
    gte_stflg_x4(&flg);
    if (flg < 0) {
        return;
    }
    if ((u8 *)((PolyGT4 *)D_1F800014 + 2) > D_1F80000C) {
        return;
    }
    prim = (PolyGT4 *)D_1F800014;
    D_1F800014 = (u8 *)(prim + 1);
    *(s32 *)((u8 *)prim + 0x8) = sxy[0];
    *(s32 *)((u8 *)prim + 0x14) = sxy[1];
    *(s32 *)((u8 *)prim + 0x20) = sxy[2];
    gte_stsxy_x4(&prim->xy3);
    if (D_801CB104.cd & 0x10) {
        gte_stsz3c_x4(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3_x4();
        gte_stotz_x4(&otz);
    }
    otz >>= D_800A1204;
    if (otz >> (14 - D_800A1204)) {
        return;
    }
    prim->c0 = D_801CB104;
    prim->c1 = D_801CB104;
    prim->c2 = D_801CB104;
    prim->c3 = D_801CB104;
    prim->len = 0xC;
    prim->c0.cd = 0x3C;
    if (D_801CB104.cd & 2) {
            SetSemiTrans(prim, 1);
        } else {
            SetSemiTrans(prim, 0);
        }
    *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CB102 + ((s16)D_801CB10A << 6)) << 16);
    tp = (uv01 >> 16) | ((D_801CB100 + (s16)D_801CB108) << 16);
    *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
    *(u16 *)((u8 *)prim + 0x24) = uv23;
    *(u32 *)((u8 *)prim + 0x18) = tp;
    if (D_801CB104.cd & 0x60) {
        ((u8 *)&prim->uvclut)[0] = ((s8)n0->r >> 1) + 0x40;
        ((u8 *)&prim->uvclut)[1] = ((s8)n0->g >> 1) - 0x40;
        ((u8 *)&prim->uvtpage)[0] = ((s8)n1->r >> 1) + 0x40;
        ((u8 *)&prim->uvtpage)[1] = ((s8)n1->g >> 1) - 0x40;
        ((u8 *)&prim->uv2)[0] = ((s8)n2->r >> 1) + 0x40;
        ((u8 *)&prim->uv2)[1] = ((s8)n2->g >> 1) - 0x40;
        ((u8 *)&prim->uv3)[0] = ((s8)n3->r >> 1) + 0x40;
        ((u8 *)&prim->uv3)[1] = ((s8)n3->g >> 1) - 0x40;
        if (!(D_801CB104.cd & 0x80)) {
            ((u16 *)&prim->uvtpage)[1] = ((D_801CB104.cd & 0xC) << 3) | 0x95;
            ((u16 *)&prim->uvclut)[1] = 0x3BC0;
        }
        if (D_801CB104.cd & 0x40) {
            SetSemiTrans(prim, 1);
            AddPrim(D_801CB10C + otz, prim);
            prim = (PolyGT4 *)D_1F800014;
            D_1F800014 = (u8 *)(prim + 1);
            *(s32 *)((u8 *)prim + 0x8) = sxy[0];
            *(s32 *)((u8 *)prim + 0x14) = sxy[1];
            *(s32 *)((u8 *)prim + 0x20) = sxy[2];
            gte_stsxy_x4(&prim->xy3);
            prim->c0 = D_801CB104;
            prim->c1 = D_801CB104;
            prim->c2 = D_801CB104;
            prim->c3 = D_801CB104;
            prim->len = 0xC;
            prim->c0.cd = 0x3C;
            if (D_801CB104.cd & 2) {
            SetSemiTrans(prim, 1);
        } else {
            SetSemiTrans(prim, 0);
        }
            *(u32 *)((u8 *)prim + 0xC) = (uv01 & 0xFFFF) | ((D_801CB102 + ((s16)D_801CB10A << 6)) << 16);
            tp = (uv01 >> 16) | ((D_801CB100 + (s16)D_801CB108) << 16);
            *(u16 *)((u8 *)prim + 0x30) = uv23 >> 16;
            *(u16 *)((u8 *)prim + 0x24) = uv23;
            *(u32 *)((u8 *)prim + 0x18) = tp;
        }
    }
    AddPrim(D_801CB10C + otz, prim);
}

/* Clips edge p0-p1 at height y: if the edge crosses y, interpolates the point, its colour and its
   texture coordinates there and returns 1; otherwise returns 0. The d != 0 test is redundant
   (equal heights already returned), as in the original. */
s32 edgeCut(SVECTOR *p0, SVECTOR *p1, s8 *c0, s8 *c1, u16 uv0, u16 uv1, s32 y,
                  SVECTOR *outp, s8 *outc, u16 *outuv) {
    s32 d;
    s16 dy;
    s32 t0, t1;
    u8 u0, u1, v0, v1;
    u8 u, v;

    if (p0->vy < y && p1->vy < y) {
        return 0;
    }
    if (p0->vy > y && p1->vy > y) {
        return 0;
    }
    if (p0->vy == p1->vy) {
        return 0;
    }
    d = p1->vy - p0->vy;
    dy = y - p0->vy;
    if (d != 0) {
        t0 = (dy << 12) / d;
        u0 = uv0 >> 8;
        u1 = uv1 >> 8;
        v0 = uv0;
        v1 = uv1;
        t0 = 0x1000 - t0;
        t1 = 0x1000 - t0;
        LoadAverageShort12(p0, p1, t0, t1, outp);
        u = ((u32)u0 * t0 + (u32)u1 * t1) >> 12;
        outc[0] = (c0[0] * t0 + c1[0] * t1) >> 12;
        v = ((u32)v0 * t0 + (u32)v1 * t1) >> 12;
        outc[1] = (c0[1] * t0 + c1[1] * t1) >> 12;
        outc[2] = (c0[2] * t0 + c1[2] * t1) >> 12;
    }
    *outuv = (u << 8) | v;
    return 1;
}

#define CNT_h76B4_h76CC D_801CB098[D_801CB0A0]

#define EDGE_h76B4_h76CC(pa, pb, ca, cb, uva, uvb) \
    D_801CB224 = uva; \
    D_801CB1B0[D_801CB0A0][CNT_h76B4_h76CC] = pa; \
    D_801CB366 = uvb; \
    D_801CB1E0[D_801CB0A0][CNT_h76B4_h76CC] = ca; \
    D_801CB210[D_801CB0A0][CNT_h76B4_h76CC] = uva; \
    CNT_h76B4_h76CC++; \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, D_801CB224, D_801CB366, y, &D_801CB170[D_801CB0A4], (s8 *)&D_801CB190[D_801CB0A4], &D_801CB1A0[D_801CB0A4])) { \
        D_801CB1B0[D_801CB0A0][CNT_h76B4_h76CC] = &D_801CB170[D_801CB0A4]; \
        D_801CB1E0[D_801CB0A0][CNT_h76B4_h76CC] = &D_801CB190[D_801CB0A4]; \
        D_801CB210[D_801CB0A0][CNT_h76B4_h76CC] = D_801CB1A0[D_801CB0A4]; \
        CNT_h76B4_h76CC++; \
        D_801CB0A0 = (D_801CB0A0 + 1) & 1; \
        D_801CB1B0[D_801CB0A0][CNT_h76B4_h76CC] = &D_801CB170[D_801CB0A4]; \
        D_801CB1E0[D_801CB0A0][CNT_h76B4_h76CC] = &D_801CB190[D_801CB0A4]; \
        D_801CB210[D_801CB0A0][CNT_h76B4_h76CC] = D_801CB1A0[D_801CB0A4]; \
        D_801CB0A4++; \
        CNT_h76B4_h76CC++; \
    }

/* Draw a triangle that may straddle the split height, each part with its own matrix. */
s32 splitDrawTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, u32 uv01, u16 uv2) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB0A0 = 0;
    D_801CB098[1] = 0;
    y = D_801CB094;
    D_801CB098[0] = 0;
    D_801CB0A4 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        SetRotMatrix(&D_801CB120[0]);
        SetTransMatrix(&D_801CB120[0]);
        if (D_801CB160[0] == 0) {
            drawTri(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        SetRotMatrix(&D_801CB120[1]);
        SetTransMatrix(&D_801CB120[1]);
        if (D_801CB160[1] == 0) {
            drawTri(v0, v1, v2, c0, c1, c2, uv01, uv2);
        }
        return 2;
    }
    EDGE_h76B4_h76CC(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h76B4_h76CC(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h76B4_h76CC(v2, v0, c2, c0, uv2, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CB1B0[i][0]->vy >= y - 2 && D_801CB1B0[i][1]->vy >= y - 2 && D_801CB1B0[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CB160[side] == 0) {
            SetRotMatrix(&D_801CB120[side]);
            SetTransMatrix(&D_801CB120[side]);
            if (D_801CB098[i] == 3) {
                uv0 = D_801CB210[i][0] | (D_801CB210[i][1] << 16);
                uvs = D_801CB210[i][2];
                drawTri(D_801CB1B0[i][0], D_801CB1B0[i][1], D_801CB1B0[i][2], D_801CB1E0[i][0], D_801CB1E0[i][1], D_801CB1E0[i][2], uv0, uvs);
            } else {
                uv0 = D_801CB210[i][0] | (D_801CB210[i][1] << 16);
                uv1 = D_801CB210[i][3] | (D_801CB210[i][2] << 16);
                drawQuad(D_801CB1B0[i][0], D_801CB1B0[i][1], D_801CB1B0[i][3], D_801CB1B0[i][2], D_801CB1E0[i][0], D_801CB1E0[i][1], D_801CB1E0[i][3], D_801CB1E0[i][2], uv0, uv1);
            }
        }
    }
}

#define CNT_h8058 D_801CB098[D_801CB0A0]

#define EDGE_h8058(pa, pb, ca, cb, uva, uvb) \
    D_801CB224 = uva; \
    D_801CB1B0[D_801CB0A0][CNT_h8058] = pa; \
    D_801CB366 = uvb; \
    D_801CB1E0[D_801CB0A0][CNT_h8058] = ca; \
    D_801CB210[D_801CB0A0][CNT_h8058] = uva; \
    CNT_h8058++; \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, D_801CB224, D_801CB366, y, &D_801CB170[D_801CB0A4], (s8 *)&D_801CB190[D_801CB0A4], &D_801CB1A0[D_801CB0A4])) { \
        D_801CB1B0[D_801CB0A0][CNT_h8058] = &D_801CB170[D_801CB0A4]; \
        D_801CB1E0[D_801CB0A0][CNT_h8058] = &D_801CB190[D_801CB0A4]; \
        D_801CB210[D_801CB0A0][CNT_h8058] = D_801CB1A0[D_801CB0A4]; \
        CNT_h8058++; \
        D_801CB0A0 = (D_801CB0A0 + 1) & 1; \
        D_801CB1B0[D_801CB0A0][CNT_h8058] = &D_801CB170[D_801CB0A4]; \
        D_801CB1E0[D_801CB0A0][CNT_h8058] = &D_801CB190[D_801CB0A4]; \
        D_801CB210[D_801CB0A0][CNT_h8058] = D_801CB1A0[D_801CB0A4]; \
        D_801CB0A4++; \
        CNT_h8058++; \
    }

/* Draw a quad that may straddle the split height, each part with its own matrix. */
s32 splitDrawQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, CVECTOR *c3, u32 uv01, u32 uv23) {
    s32 y, i, side;
    u32 uv0, uv1;
    u16 uvs;

    D_801CB0A0 = 0;
    D_801CB098[1] = 0;
    y = D_801CB094;
    D_801CB098[0] = 0;
    D_801CB0A4 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        SetRotMatrix(&D_801CB120[0]);
        SetTransMatrix(&D_801CB120[0]);
        if (D_801CB160[0] == 0) {
            drawQuad(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        SetRotMatrix(&D_801CB120[1]);
        SetTransMatrix(&D_801CB120[1]);
        if (D_801CB160[1] == 0) {
            drawQuad(v0, v1, v2, v3, c0, c1, c2, c3, uv01, uv23);
        }
        return 2;
    }
    EDGE_h8058(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h8058(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_h8058(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_h8058(v2, v0, c2, c0, uv23, uv01);
    for (i = 0; i < 2; i++) {
        side = 0;
        if (D_801CB1B0[i][0]->vy >= y - 2 && D_801CB1B0[i][1]->vy >= y - 2 && D_801CB1B0[i][2]->vy >= y - 2) {
            side = 1;
        }
        if (D_801CB160[side] == 0) {
            SetRotMatrix(&D_801CB120[side]);
            SetTransMatrix(&D_801CB120[side]);
            switch (D_801CB098[i]) {
            case 3:
                uv0 = D_801CB210[i][0] | (D_801CB210[i][1] << 16);
                uvs = D_801CB210[i][2];
                drawTri(D_801CB1B0[i][0], D_801CB1B0[i][1], D_801CB1B0[i][2], D_801CB1E0[i][0], D_801CB1E0[i][1], D_801CB1E0[i][2], uv0, uvs);
                break;
            case 4:
                uv0 = D_801CB210[i][0] | (D_801CB210[i][1] << 16);
                uv1 = D_801CB210[i][3] | (D_801CB210[i][2] << 16);
                drawQuad(D_801CB1B0[i][0], D_801CB1B0[i][1], D_801CB1B0[i][3], D_801CB1B0[i][2], D_801CB1E0[i][0], D_801CB1E0[i][1], D_801CB1E0[i][3], D_801CB1E0[i][2], uv0, uv1);
                break;
            case 5:
                uv0 = D_801CB210[i][0] | (D_801CB210[i][1] << 16);
                uvs = D_801CB210[i][2];
                drawTri(D_801CB1B0[i][0], D_801CB1B0[i][1], D_801CB1B0[i][2], D_801CB1E0[i][0], D_801CB1E0[i][1], D_801CB1E0[i][2], uv0, uvs);
                uv0 = D_801CB210[i][0] | (D_801CB210[i][2] << 16);
                uv1 = D_801CB210[i][4] | (D_801CB210[i][3] << 16);
                drawQuad(D_801CB1B0[i][0], D_801CB1B0[i][2], D_801CB1B0[i][4], D_801CB1B0[i][3], D_801CB1E0[i][0], D_801CB1E0[i][2], D_801CB1E0[i][4], D_801CB1E0[i][3], uv0, uv1);
                break;
            }
        }
    }
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
void sparkParts(Actor *obj, s32 arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *m0, *m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801CB0A8 = arg1;
    D_801CB08C = 0;
    m0 = D_800A123C;
    nparts = *obj->model->meshes;
    m1 = D_800A1240;
    for (i = 0; i < nparts; i++) {
        D_801CB104 = obj->colors[i];
        D_801CB104.r = D_801CB104.r * obj->color.r / 128;
        D_801CB104.g = D_801CB104.g * obj->color.g / 128;
        D_801CB104.b = D_801CB104.b * obj->color.b / 128;
        D_801CB102 = obj->clut;
        D_801CB100 = obj->tpage & 0xFF9F;
        cd = D_801CB104.cd;
        D_801CB104.cd = cd & 0xF2;
        D_801CB100 |= (cd & 0xC) << 3;
        if (obj->flags & 2) {
            D_801CB104.cd |= 2;
        }
        if (obj->flags & 0x100) {
            D_801CB104.cd |= 1;
        }
        if (obj->flags & 0x20) {
            D_801CB104.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801CB104.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801CB104.cd |= 0x80;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801CB104.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    sparkTris(m0, m1, p->a, (Prim3 *)p->b);
                    break;
                case 0x2C:
                    sparkQuads(m0, m1, p->a, (Prim4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void sparkTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim3 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR c0, c1, c2;
    SVECTOR *s;
    s32 pos;
    SVECTOR *d0, *d1, *d2;
    CVECTOR *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    D_801CB090 = 0;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801CB10A = f0;
        D_801CB108 = f1;
        cur = tex;
        D_801CB090++;
        if (i0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i0);
            s->pad = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i1);
            s->pad = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i2);
            s->pad = i2;
            v2 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a >> 16;
            tex = a;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.pad;
        col = p->col;
        w1 = v1.pad;
        w2 = v2.pad;
        c0 = *(CVECTOR *)((u8 *)cols + (w0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (w1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (w2 >> 1));
        sparkTri(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void sparkQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim4 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    SVECTOR *s;
    SVECTOR *d0, *d1, *d2, *d3;
    s32 pos, n, k, col, col2;
    u32 a, b;
    u16 f0, f1;
    s16 i0, i1, i2, i3, j0, j1, j2, j3;

    pos = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a;
    i3 = a >> 16;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        j0 = i0;
        j1 = i1;
        j2 = i2;
        j3 = i3;
        D_801CB10A = f0;
        D_801CB108 = f1;
        if (j0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j0);
            s->pad = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j1);
            s->pad = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j2);
            s->pad = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j3);
            s->pad = j3;
            v3 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a;
            i3 = a >> 16;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        *d3 = v3;
        pos += 32;
        n--;
        col2 = p->col2;
        j0 = v0.pad;
        j1 = v1.pad;
        j2 = v2.pad;
        j3 = v3.pad;
        col = p->col;
        c0 = *(CVECTOR *)((u8 *)cols + (j0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (j1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (j2 >> 1));
        c3 = *(CVECTOR *)((u8 *)cols + (j3 >> 1));
        sparkQuad(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        p++;
    }
}

#define CNT_h96F0_h9708 D_801CB098[D_801CB0A0]

#define EDGE_h96F0_h9708(pa, pb, ca, cb, uva, uvb) \
    D_801CB224 = uva; \
    D_801CB1B0[D_801CB0A0][CNT_h96F0_h9708] = pa; \
    D_801CB366 = uvb; \
    D_801CB210[D_801CB0A0][CNT_h96F0_h9708] = uva; \
    CNT_h96F0_h9708++; \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, D_801CB224, D_801CB366, y, &D_801CB170[D_801CB0A4], (s8 *)&D_801CB190[D_801CB0A4], &D_801CB1A0[D_801CB0A4])) { \
        D_801CB1B0[D_801CB0A0][CNT_h96F0_h9708] = &D_801CB170[D_801CB0A4]; \
        D_801CB1E0[D_801CB0A0][CNT_h96F0_h9708] = &D_801CB190[D_801CB0A4]; \
        D_801CB210[D_801CB0A0][CNT_h96F0_h9708] = D_801CB1A0[D_801CB0A4]; \
        CNT_h96F0_h9708++; \
        D_801CB0A0 = (D_801CB0A0 + 1) & 1; \
        D_801CB1B0[D_801CB0A0][CNT_h96F0_h9708] = &D_801CB170[D_801CB0A4]; \
        D_801CB1E0[D_801CB0A0][CNT_h96F0_h9708] = &D_801CB190[D_801CB0A4]; \
        D_801CB210[D_801CB0A0][CNT_h96F0_h9708] = D_801CB1A0[D_801CB0A4]; \
        D_801CB0A4++; \
        CNT_h96F0_h9708++; \
    }

/* Triangle version of sparkQuad: split at height D_801CB094 into the polygons above and below. */
s32 sparkTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, u32 uv01, u16 uv2) {
    s32 y;

    D_801CB0A0 = 0;
    D_801CB098[1] = 0;
    y = D_801CB094;
    D_801CB098[0] = 0;
    D_801CB0A4 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy) {
        return 2;
    }
    EDGE_h96F0_h9708(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_h96F0_h9708(v1, v2, c1, c2, uv01 >> 16, uv2);
    EDGE_h96F0_h9708(v2, v0, c2, c0, uv2, uv01);
    return sparkMake();
}

#define CNT_y4 D_801CB098[D_801CB0A0]

#define EDGE_y4(pa, pb, ca, cb, uva, uvb)                                                        \
    D_801CB224 = uva;                                                                    \
    D_801CB1B0[D_801CB0A0][CNT_y4] = pa;                                                 \
    D_801CB226_y4 = uvb;                                                                    \
    D_801CB210[D_801CB0A0][CNT_y4] = uva;                                                \
    CNT_y4++;                                                                                  \
    if (edgeCut(pa, pb, (s8 *)ca, (s8 *)cb, D_801CB224, D_801CB226_y4, y,                 \
                         &D_801CB170[D_801CB0A4], (s8 *)&D_801CB190[D_801CB0A4],         \
                         &D_801CB1A0[D_801CB0A4])) {                                     \
        D_801CB1B0[D_801CB0A0][CNT_y4] = &D_801CB170[D_801CB0A4];                  \
        D_801CB1E0[D_801CB0A0][CNT_y4] = &D_801CB190[D_801CB0A4];                  \
        D_801CB210[D_801CB0A0][CNT_y4] = D_801CB1A0[D_801CB0A4];                   \
        CNT_y4++;                                                                              \
        D_801CB0A0 = (D_801CB0A0 + 1) & 1;                                               \
        D_801CB1B0[D_801CB0A0][CNT_y4] = &D_801CB170[D_801CB0A4];                  \
        D_801CB1E0[D_801CB0A0][CNT_y4] = &D_801CB190[D_801CB0A4];                  \
        D_801CB210[D_801CB0A0][CNT_y4] = D_801CB1A0[D_801CB0A4];                   \
        D_801CB0A4++;                                                                       \
        CNT_y4++;                                                                              \
    }

/* Splits quad v0 v1 v3 v2 at height D_801CB094 into the polygons above and below it (two vertex
   lists, switching list at each crossing). Returns 1 if the quad is wholly at or above the line,
   2 if wholly below. */
s32 sparkQuad(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *c0, CVECTOR *c1,
                  CVECTOR *c2, CVECTOR *c3, u32 uv01, u32 uv23) {
    s32 y;

    D_801CB0A0 = 0;
    D_801CB098[1] = 0;
    y = D_801CB094;
    D_801CB098[0] = 0;
    D_801CB0A4 = 0;
    if (y >= v0->vy && y >= v1->vy && y >= v2->vy && y >= v3->vy) {
        return 1;
    }
    if (y < v0->vy && y < v1->vy && y < v2->vy && y < v3->vy) {
        return 2;
    }
    EDGE_y4(v0, v1, c0, c1, uv01, uv01 >> 16);
    EDGE_y4(v1, v3, c1, c3, uv01 >> 16, uv23 >> 16);
    EDGE_y4(v3, v2, c3, c2, uv23 >> 16, uv23);
    EDGE_y4(v2, v0, c2, c0, uv23, uv01);
    return sparkMake();
}

/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void rotatePoint(SVECTOR *p, SVECTOR *c, s16 angle, s16 axis) {
    SVECTOR d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos(angle) - d.vz * rsin(angle)) >> 12;
        p->vz = (d.vy * rsin(angle) + d.vz * rcos(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin(angle) + d.vx * rcos(angle)) >> 12;
        p->vz = (d.vz * rcos(angle) - d.vx * rsin(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos(angle) - d.vy * rsin(angle)) >> 12;
        p->vy = (d.vx * rsin(angle) + d.vy * rcos(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

#define gte_ldv3_s4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))

#define gte_rtpt_s4() __asm__ volatile ("nop; nop; rtpt")

#define gte_avsz3_s4() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz_s4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3_ft3_s4(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

/* Spark update and draw: steps the timer (forwards or backwards; the spark ends at either end),
   bends a small triangle around the segment midpoint, moves it along its velocity and draws it
   as a textured triangle that darkens with time. */
void sparkTask(Spark *sp) {
    SVECTOR v0;
    SVECTOR v1;
    SVECTOR v2;
    SVECTOR mid;
    u8 unused[0x10];
    s32 otz;
    s32 ang;
    s32 col;
    PolyFT3 *prim;

    if (D_801CB0A8 != 0) {
        if (--sp->t < 0) {
            taskFree(sp);
        }
    } else if (++sp->t >= sp->tmax) {
        taskFree(sp);
    }
    ang = (sp->t << 24) >> 16;
    mid.vx = (sp->p0.vx + sp->p1.vx) >> 1;
    mid.vy = (sp->p0.vy + sp->p1.vy) >> 1;
    mid.vz = (sp->p0.vz + sp->p1.vz) >> 1;
    v0 = sp->p0;
    v1 = sp->p1;
    v2.vx = v0.vx + 5;
    v2.vy = v0.vy + 5;
    v2.vz = v0.vz + 5;
    rotatePoint(&v0, &mid, ang, 2);
    rotatePoint(&v1, &mid, ang, 2);
    rotatePoint(&v2, &mid, ang, 2);
    v0.vx += sp->vel[0] * sp->t;
    v0.vy += sp->vel[1] * sp->t;
    v0.vz += sp->vel[2] * sp->t;
    v1.vx += sp->vel[0] * sp->t;
    v1.vy += sp->vel[1] * sp->t;
    v1.vz += sp->vel[2] * sp->t;
    v2.vx += sp->vel[0] * sp->t;
    v2.vy += sp->vel[1] * sp->t;
    v2.vz += sp->vel[2] * sp->t;
    col = -0x70 - sp->t * 14;
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    prim = (PolyFT3 *)D_1F800014;
    D_1F800014 = (u8 *)(prim + 1);
    gte_ldv3_s4(&v0, &v1, &v2);
    gte_rtpt_s4();
    gte_stsxy3_ft3_s4(prim);
    gte_avsz3_s4();
    gte_stotz_s4(&otz);
    *(u16 *)((u8 *)prim + 0x16) = sp->tpage;
    *(u16 *)((u8 *)prim + 0xE) = sp->clut;
    *(u16 *)((u8 *)prim + 0xC) = sp->uv0;
    *(u16 *)((u8 *)prim + 0x14) = sp->uv1;
    *(u16 *)((u8 *)prim + 0x1C) = sp->uv1;
    otz >>= D_800A1204;
    *((u8 *)prim + 0x3) = 7;
    *((u8 *)prim + 0x4) = col;
    *((u8 *)prim + 0x5) = col;
    *((u8 *)prim + 0x6) = col;
    *((u8 *)prim + 0x7) = 0x24;
    SetSemiTrans(prim, 1);
    AddPrim(D_8007EE0C + otz, prim);
}

/* Spawn one spark task (once the effect is past stage 1) with a random X/Z drift. */
s32 sparkMake(void) {
    Spark2 *s;

    if (D_801CB0A4 >= 2) {
        s = taskAlloc(0x30, sparkTask);
        if (s != NULL) {
            s->timer = 0;
            s->pos = D_801CB170[0];
            s->pos2 = D_801CB170[1];
            s->uv.a = (*(Pair *)D_801CB1A0).a;
            s->uv.b = (*(Pair *)D_801CB1A0).b;
            s->attr = (D_801CB100 & 0xFF9F) | 0x20;
            s->clut = D_801CB102;
            s->dx = (rand() % 3 - 1) * 3;
            s->dy = -1;
            s->dz = (rand() % 3 - 1) * 3;
            if (D_801CB0A8 != 0) {
                s->timer = 10;
                s->delay = 0;
            } else {
                s->timer = 0;
                s->delay = 10;
            }
        }
    }
}

void commandFree() {
    fighterReplace();
}

void commandChange() {
    fighterReplaceLoad();
}

void programStart(void) {
    Resource *e;
    Actor *k;
    s32 i;

    toolsAddCommands(D_801CB0AC);
    effectScriptStart();
    e = resourceFind(0x14, 0x30746361);
    if (e != 0) {
        k = resourceData(e);
        actorSetTexture(k, 1, 0, 0x1C0, 0x100);
        actorSetClut(k, 0x100, 0xE2);
        scriptStart(k, 0, 0);
    }
    if (resourceFind(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((D_801CB230 = lookupCaster(i)) != 0) {
            D_801CB230->hC = 0x80;
            scriptStart(D_801CB230->actor, 0x80, D_801CB230->b1A);
            i++;
        }
        semaphoreUp();
    }
    D_801CB230 = lookupCaster(-1);
    D_801CB22C = D_801CB230->actor;
    actorSetFlags(D_801CB22C, ACTOR_HIDDEN);
    D_801CB230 = lookupCaster(0);
    D_801CB22C = D_801CB230->actor;
    actorClearFlags(D_801CB22C, ACTOR_HIDDEN);
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(D_801CB0AC);
}
