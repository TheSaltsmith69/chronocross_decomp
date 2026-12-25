#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C7B94, see
 * docs/effect_commands.md). */
enum {
    EFC_DETH = 0x180,    /* s VELO, s DMY */
    EFC_FREE = 0x181,
    EFC_ERASE = 0x182,
};

typedef struct {
    s32 col;
    u32 a, b;
} Prim;
typedef struct {
    u8 u, v;
    u16 c;
} Uv;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    Uv uv0;
    CVECTOR c1;
    s32 x1;
    Uv uv1;
    CVECTOR c2;
    s32 x2;
    Uv uv2;
} Pk;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim2;
typedef struct {
    s16 x, y;
} Xy;
typedef struct {
    u8 u, v;
    u16 c;
} Uv2;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    Xy x0;
    Uv2 uv0;
    CVECTOR c1;
    Xy x1;
    Uv2 uv1;
    CVECTOR c2;
    Xy x2;
    Uv2 uv2;
    CVECTOR c3;
    s32 x3;
    Uv2 uv3;
} Pk2;

extern s32 D_800A1204;
extern s32 D_800A1258;
extern u8 D_801C7B94[];
extern s32 D_801C7BF4;
extern s32 D_801C7BF8;
extern s32 D_801C7BFC;
extern s32 D_801C7C00;
extern s32 D_801C7C08;
extern s32 D_801C7C0C;
extern BattleChar *D_801C7C14;
extern u16 D_801C7C20[];
extern u16 *D_801C7E20[];
extern u16 *D_801C7E28[];
extern s32 D_801C7E30;
extern s32 D_801C7E38;
extern SVECTOR D_801C7E40[];
extern s32 D_801C7E70;
extern s32 D_801C7E74;
extern u16 D_801C7E78;
extern u16 D_801C7E7A;
extern CVECTOR D_801C7E7C;
extern u16 D_801C7E80;
extern u16 D_801C7E82;
extern s32 *D_801C7E84;
extern u8 D_801C7E90[];

void commandDeth(EffectMsg *arg0);
void commandFree();
void commandErase(EffectMsg *a);
void programStart(void);
void holesFollowParticles(void);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *a, CVECTOR *o, CVECTOR *c);
void workClear(void);
void actorDrawShaded(Actor *a0, u32 *a1);
void drawParts(Actor *obj, u32 *arg1);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_DETH/EFC_FREE/EFC_ERASE run the effects, others go
 * to the default handler. Modes 0, EFC_DETH, EFC_FREE, EFC_ERASE, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_DETH:
        commandDeth(arg1);
        break;
    case EFC_FREE:
        commandFree(arg1);
        break;
    case EFC_ERASE:
        commandErase(arg1);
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

/* Effect setup: grabs the target actor, then saves its two palette rows from VRAM. */
void commandDeth(EffectMsg *arg0) {
    RECT rect;
    BattleChar *h;
    Actor *obj;
    u16 clut;
    s32 i;
    s32 t;

    t = arg0->h[2];
    D_801C7BF8 = EFC_DETH;
    D_801C7BFC = 0;
    D_801C7C00 = t;
    h = lookupCaster(0);
    obj = h->actor;
    D_801C7C14 = h;
    obj->loop = 0;
    actorStartMotion(obj, 0x80, 0x1E);
    actorClearFlags(obj, ACTOR_HIDDEN);
    clut = obj->clut;
    rect.w = 0x100;
    D_801C7E70 = (clut & 0x3F) << 4;
    D_801C7E74 = clut >> 6;
    rect.x = D_801C7E70;
    rect.y = D_801C7E74;
    rect.h = 1;
    for (i = 0; i < 2; i++) {
        D_801C7E20[i] = memAlloc(0x200, 0, 6);
        D_801C7E28[i] = memAlloc(0x200, 0, 6);
        StoreImage(&rect, D_801C7E20[i]);
        DrawSync(0);
        rect.y++;
    }
}

/* Uploads two palette rows to VRAM, then frees the source buffers. */
void commandFree() {
    RECT rect;

    rect.w = 0x100;
    rect.h = 1;
    rect.x = *(u16 *)&D_801C7E70;
    rect.y = *(u16 *)&D_801C7E74;
    LoadImage(&rect, D_801C7E20[0]);
    DrawSync(0);
    rect.y++;
    LoadImage(&rect, D_801C7E20[1]);
    DrawSync(0);
    memFree(D_801C7E20[0]);
    memFree(D_801C7E20[1]);
    memFree(D_801C7E28[0]);
    memFree(D_801C7E28[1]);
}

void commandErase(EffectMsg *a) {
    RECT r;
    s32 i, w, n, t;
    u32 c;
    BattleChar *ac;

    t = a->h[2];
    n = 0x5DC / (t - 0xF);
    D_801C7BF8 = EFC_ERASE;
    D_801C7BFC = 0;
    D_801C7E30 = -0x5DC;
    D_801C7C00 = t;
    D_801C7E38 = n;
    D_801C7C14 = lookupTarget(0);
    c = D_801C7C14->actor->clut;
    r.w = 0x100;
    r.h = 1;
    r.x = (c & 0x3F) << 4;
    r.y = c >> 6;
    StoreImage(&r, D_801C7C20);
    DrawSync(0);
    for (i = 0, w = 0xFFFF; i < 0x100; i++) {
        if (D_801C7C20[i] != 0) {
            D_801C7C20[i] = w;
        }
    }
    r.x = 0x100;
    r.y = 0xEC;
    r.w = 0x100;
    r.h = 1;
    LoadImage(&r, D_801C7C20);
    DrawSync(0);
    r.y++;
    LoadImage(&r, D_801C7C20);
    DrawSync(0);
}

void programStart(void) {
    BattleChar *p = lookupCaster(0);
    Actor *q = p->actor;
    D_801C7C14 = p;
    actorClearFlags(q, ACTOR_HIDDEN);
    workClear();
    toolsAddCommands(D_801C7B94);
    effectScriptStart();
}

/* The holes in the model are where the particles are. */
void holesFollowParticles(void) {
    s32 i;
    Resource *r;
    VECTOR *p;
    for (i = 0; i < 6; i++) {
        r = resourceFind(0xA, ((i + '0') << 24) + 0x6B6968);
        if (r != 0) {
            p = 0;
            while ((p = (VECTOR *)genNextParticle((Particle *)p, r)) != 0) {
                D_801C7E40[i].vx = p->vx >> 16;
                D_801C7E40[i].vy = p->vy >> 16;
                D_801C7E40[i].vz = p->vz >> 16;
            }
        }
    }
}

void programFrame(void) {
    RECT rc;
    Actor *m;
    s32 i, j, f;
    u8 b;
    s32 r, g;
    u8 r2, g2, b2;
    u16 l;
    u32 px;
    u16 *d;
    s32 v;

    D_801C7BF4 += D_1F800010;
    D_801C7C14 = lookupCaster(0);
    m = D_801C7C14->actor;
    holesFollowParticles();
    switch (D_801C7BF8) {
    case EFC_DETH:
        D_801C7BFC += D_1F800010;
        if (D_801C7BFC > D_801C7C00) {
            D_801C7BF8 = 0;
        } else {
            f = (D_801C7BFC << 12) / D_801C7C00;
            rc.x = *(u16 *)&D_801C7E70;
            rc.y = *(u16 *)&D_801C7E74;
            rc.w = 0x100;
            rc.h = 1;
            v = 0x1000 - f;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 0x100; j++) {
                    px = D_801C7E20[i][j];
                    d = (u16 *)(j * 2 + (s32)D_801C7E28[i]);
                    r = px >> 10;
                    g = px >> 5;
                    r &= 0x1F;
                    g &= 0x1F;
                    b = *(u8 *)&D_801C7E20[i][j] & 0x1F;
                    l = (r + g + b) / 3;
                    r2 = (u32)(l * f + r * v) >> 12;
                    g2 = (u32)(l * f + g * v) >> 12;
                    b2 = (u32)(l * f + b * v) >> 12;
                    if (px != 0) {
                        *d = (r2 << 10) | -0x8000 | (g2 << 5) | b2;
                    } else {
                        *d = 0;
                    }
                }
                LoadImage(&rc, D_801C7E28[i]);
                DrawSync(0);
                rc.y++;
            }
        }
        break;
    case EFC_ERASE:
        D_801C7BFC += D_1F800010;
        if (D_801C7BFC > D_801C7C00) {
            D_801C7BF8 = 0;
            m->pos.vy = 0;
            actorClearFlags(m, ACTOR_TRANSLUCENT);
        } else {
            actorClearFlags(m, ACTOR_HIDDEN);
            D_800A1258 = 0;
            D_800A1274 = D_8007ED6C;
            actorUpdateMotion(m);
            actorBoneMatrices(m);
            actorWorldMatrices(m);
            actorSetFlags(m, ACTOR_TRANSLUCENT);
            actorSetBlend(m, 1);
            actorDrawShaded(m, D_8007EE0C);
            actorSetFlags(m, ACTOR_HIDDEN);
        }
        break;
    }
    j = 5;
    do {
        j--;
    } while (j >= 0);
}

void programEnd(void) {
    Actor *temp_s0;
    BattleChar *temp_v0;

    temp_v0 = lookupCaster(0);
    temp_s0 = temp_v0->actor;
    D_801C7C14 = temp_v0;
    actorStartMotion(temp_s0, 1, 1);
    temp_s0->loop = 1;
    toolsRemoveCommands(D_801C7B94);
}

void vertexColor(SVECTOR *a, CVECTOR *o, CVECTOR *c) {
    SVECTOR d;
    s32 n = 0x80;
    s32 i;

    if (D_801C7BF8 == EFC_ERASE) {
        if (D_801C7E90[a->pad >> 3] == 0) {
            for (i = 0; i < 6; i++) {
                d.vx = a->vx - D_801C7E40[i].vx;
                d.vy = a->vy - D_801C7E40[i].vy;
                d.vz = a->vz - D_801C7E40[i].vz;
                if (d.vx * d.vx + d.vy * d.vy + d.vz * d.vz < 90000) {
                    n = 0;
                    D_801C7E90[a->pad >> 3] = 1;
                }
            }
        } else {
            n = 0;
        }
    }
    o->r = n * c->r >> 7;
    o->g = n * c->g >> 7;
    o->b = n * c->b >> 7;
}

/* Clear the 2000-byte work buffer, walking it from the end. */
void workClear(void) {
    s32 i = 1999;
    u8 *p = D_801C7E90 + i;

    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}

void actorDrawShaded(Actor *a0, u32 *a1) {
    if (D_801C7BF8 == EFC_ERASE && D_801C7BFC >= 0x8D) {
        D_801C7C0C += D_1F800010 * 10;
    }
    actorGetBox(a0, (SVECTOR *)((u8 *)a0 + 0x1E4), (SVECTOR *)((u8 *)a0 + 0x1EC));
    actorSkin(a0, D_800A123C, D_800A1240);
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    drawParts(a0, a1);
}

void drawParts(Actor *obj, u32 *arg1) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *m0, *m1;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

    D_801C7E84 = (s32 *)arg1;
    m0 = D_800A123C;
    nparts = *obj->model->meshes;
    m1 = D_800A1240;
    for (i = 0; i < nparts; i++) {
        D_801C7E7C = obj->colors[i];
        D_801C7E7C.r = D_801C7E7C.r * obj->color.r / 128;
        D_801C7E7C.g = D_801C7E7C.g * obj->color.g / 128;
        D_801C7E7C.b = D_801C7E7C.b * obj->color.b / 128;
        D_801C7E7A = obj->clut;
        D_801C7E78 = obj->tpage;
        if (!(obj->flags & 2)) {
            D_801C7E78 &= 0xFF9F;
            cd = D_801C7E7C.cd;
            D_801C7E78 |= (cd & 0xC) << 3;
        }
        D_801C7E7C.cd &= 0xF2;
        if (obj->flags & 2) {
            D_801C7E7C.cd |= 2;
        }
        if (obj->flags & 0x20) {
            D_801C7E7C.cd |= 0x20;
        }
        if (obj->flags & 0x40) {
            D_801C7E7C.cd |= 0x40;
        }
        if (obj->flags & 0x80) {
            D_801C7E7C.cd |= 0x80;
        }
        if (i == 1) {
            D_801C7C08 = 1;
        } else {
            D_801C7C08 = 0;
        }
        actorMeshPrims(obj, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(D_801C7E7C.cd & 1)) {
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
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        D_801C7E82 = f0;
        D_801C7E80 = f1;
        cur = tex;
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
        drawTri(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsz3c(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2) {
    CVECTOR cl[3];
    s32 sz[4];
    s32 flg, otz;
    u32 tp;
    Pk *p = (Pk *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    if (D_801C7E7C.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= D_800A1204;
    vertexColor(a, &cl[0], &D_801C7E7C);
    vertexColor(b, &cl[1], &D_801C7E7C);
    vertexColor(c, &cl[2], &D_801C7E7C);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801C7E7C.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7E7A + ((s16)D_801C7E82 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7E78 + (s16)D_801C7E80) << 16);
    *(u16 *)&p->uv2 = uv2;
    SetSemiTrans(p, 1);
    AddPrim(&D_801C7E84[otz], p);
    p = (Pk *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->len = 9;
    p->c0.cd = 0x34;
    if (D_801C7E7C.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    tp = D_801C7E78 & 0xFF9F;
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((((s16)D_801C7E82 << 6) + 0x3B10) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | (((tp | 0x40) + (s16)D_801C7E80) << 16);
    *(u16 *)&p->uv2 = uv2;
    AddPrim(D_801C7E84 + otz + 1, p);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    SVECTOR *s;
    SVECTOR *d0, *d1, *d2, *d3;
    s32 pos, m, n, k, col, col2;
    u32 a, b;
    u16 f0, f1;
    s16 i0, i1, i2, i3, j0, j1, j2, j3;

    pos = 0;
    m = 0;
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
        D_801C7E82 = f0;
        D_801C7E80 = f1;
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
        col = p->col;
        col2 = p->col2;
        j0 = v0.pad;
        j1 = v1.pad;
        j2 = v2.pad;
        j3 = v3.pad;
        c0 = *(CVECTOR *)((u8 *)cols + (j0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (j1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (j2 >> 1));
        c3 = *(CVECTOR *)((u8 *)cols + (j3 >> 1));
        if (D_801C7C08 != 0 && m >= 8) {
            v0.vy += *(s16 *)&D_801C7C0C;
            v1.vy += *(s16 *)&D_801C7C0C;
            v2.vy += *(s16 *)&D_801C7C0C;
            v3.vy += *(s16 *)&D_801C7C0C;
        } else if ((u32)(m - 16) < 48) {
            v0.vy += *(s16 *)&D_801C7C0C;
            v1.vy += *(s16 *)&D_801C7C0C;
            v2.vy += *(s16 *)&D_801C7C0C;
            v3.vy += *(s16 *)&D_801C7C0C;
        }
        if (v0.vy > 0) v0.vy = 0;
        if (v1.vy > 0) v1.vy = 0;
        if (v2.vy > 0) v2.vy = 0;
        if (v3.vy > 0) v3.vy = 0;
        drawQuad(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        n--;
        p++;
        m++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2) {
    Xy sxy[4];
    CVECTOR cl[4];
    s32 sz[4];
    s32 flg, otz;
    u32 tp;
    Pk2 *p = (Pk2 *)D_1F800014;

    D_1F800014 = (u8 *)(p + 1);
    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3c(sxy);
    gte_ldv0(d);
    gte_rtps();
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&p->x3);
    if (D_801C7E7C.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= D_800A1204;
    if (otz >> (0xE - D_800A1204)) return;
    vertexColor(a, &cl[0], &D_801C7E7C);
    vertexColor(b, &cl[1], &D_801C7E7C);
    vertexColor(c, &cl[2], &D_801C7E7C);
    vertexColor(d, &cl[3], &D_801C7E7C);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->c3 = cl[3];
    p->len = 0xC;
    p->c0.cd = 0x3C;
    if (D_801C7E7C.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((D_801C7E7A + ((s16)D_801C7E82 << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((D_801C7E78 + (s16)D_801C7E80) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    AddPrim(D_801C7E84 + otz + 1, p);
    p = (Pk2 *)D_1F800014;
    D_1F800014 = (u8 *)(p + 1);
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&p->x3);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->c3 = cl[3];
    p->len = 0xC;
    p->c0.cd = 0x3C;
    if (D_801C7E7C.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    tp = D_801C7E78 & 0xFF9F;
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((((s16)D_801C7E82 << 6) + 0x3B10) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | (((tp | 0x40) + (s16)D_801C7E80) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    AddPrim(D_801C7E84 + otz + 1, p);
}
