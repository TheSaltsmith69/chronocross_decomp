#include "common.h"
#include "battle.h"
#include "game.h"

/* What happens once per frame and at every vertical blank, reset, shaking the picture. */

extern s32 D_8007EE10;                /* VSync(-1) at the last frame */
extern s32 D_8007EE60, D_8007EE64;    /* middle of the screen for the GTE */
extern u8 D_8006B3F8;                 /* never set: the reset would go only halfway */
extern u8 D_8006B43F;                 /* the buttons for a reset work */
extern u8 D_8006B47E;
extern u8 D_8006B484;                 /* time stands still */
extern u8 D_8006B485;                 /* nothing is updated */
void ReadGeomOffset(s32 *x, s32 *y);
void L8003F63C(void) asm(".L8003F63C");   /* its label: it looks like a part of the function before it */

void func_80030AA0(void);             /* start with the text of this frame */
void func_800369FC(void);             /* particles and tasks */
void func_8003EC44(void);
void func_8003EE10(void);
void func_8003FD00(void);             /* pause */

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
void func_8003DD74(void) {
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
    if (D_1F800014 + sizeof(POLY_FT4) * w / tileW * h / tileH < D_1F80000C) {
        stp = (DR_STP *)D_1F800014;
        D_1F800014 = (u8 *)(stp + 1);
        setlen(stp, 2);
        stp->code[0] = 0xE6000000;
        stp->code[1] = 0;
        AddPrim(D_8007EDFC, stp);
        for (i = 0; i < w / tileW; i++) {
            for (j = 0; j < h / tileH; j++) {
                s32 x = i * tileW;
                s32 y = j * tileH;
                POLY_FT4 *p = (POLY_FT4 *)D_1F800014;

                D_1F800014 = (u8 *)(p + 1);
                func_80011574(p);
                func_800114A4(p, 1);
                p->code |= 2;
                p->u0 = (r.x + x) & 0x3F;
                p->v0 = r.y + y;
                p->u1 = ((r.x + x) & 0x3F) + tileW;
                p->v1 = r.y + y;
                p->u2 = (r.x + x) & 0x3F;
                p->v2 = r.y + y + tileH;
                p->u3 = ((r.x + x) & 0x3F) + tileW;
                p->v3 = r.y + y + tileH;
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + tileW;
                p->y1 = y;
                p->x2 = x;
                p->y2 = y + tileH;
                p->x3 = x + tileW;
                p->y3 = y + tileH;
                p->tpage = GetTPage(2, 0, r.x + x, r.y);
                AddPrim(D_8007EDFC, p);
            }
        }
        stp = (DR_STP *)D_1F800014;
        D_1F800014 = (u8 *)(stp + 1);
        setlen(stp, 2);
        stp->code[0] = 0xE6000001;
        stp->code[1] = 0;
        AddPrim(D_8007EDFC, stp);
    }
}

/* Second part: draw the last picture over the new one, moved and turned a little. */
void func_8003E074(void) {
    DRAWENV env;
    RECT r;
    MATRIX m;
    VECTOR t;
    SVECTOR v0, v1, v2, v3;
    s32 dp, flg;
    s32 oldH, i, j, w, h, tileW, tileH;
    POLY_FT4 *p;

    GetDrawEnv(&env);
    r = env.clip;
    w = r.w;
    h = r.h;
    func_80026784(D_8007EE60 + D_8006B470.vx, D_8007EE64 + D_8006B470.vy);
    oldH = func_80026734();
    tileW = 0x50;
    func_800267A4(0x400);
    RotMatrixZYX(&D_8006B45C, &m);
    t.vx = D_8006B464.vx;
    t.vy = D_8006B464.vy;
    t.vz = D_8006B464.vz + 0x1000;
    func_80026404(&m, &t);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    tileH = h;
    if (D_1F800014 + w * sizeof(POLY_FT4) / tileW * h / tileH < D_1F80000C) {
        for (i = 0; i < w / tileW; i++) {
            for (j = 0; j < h / tileH; j++) {
                p = (POLY_FT4 *)D_1F800014;
                D_1F800014 += sizeof(POLY_FT4);
                func_80011574(p);
                func_800114A4(p, 0);
                p->code |= 2;
                p->r0 = D_8006B46C.r;
                p->g0 = D_8006B46C.g;
                p->b0 = D_8006B46C.b;
                p->u0 = (r.x + i * tileW) & 0x3F;
                p->v0 = r.y + j * tileH;
                p->u1 = ((r.x + i * tileW) & 0x3F) + tileW;
                p->v1 = r.y + j * tileH;
                p->u2 = (r.x + i * tileW) & 0x3F;
                p->v2 = r.y + j * tileH + tileH;
                p->u3 = ((r.x + i * tileW) & 0x3F) + tileW;
                p->v3 = r.y + j * tileH + tileH;
                v0.vx = (i * tileW - D_8007EE60) * 4;
                v0.vy = (j * tileH - D_8007EE64) * 4;
                v0.vz = 0;
                v1.vx = (i * tileW - D_8007EE60 + tileW) * 4;
                v1.vy = (j * tileH - D_8007EE64) * 4;
                v1.vz = 0;
                v2.vx = (i * tileW - D_8007EE60) * 4;
                v2.vy = (j * tileH - D_8007EE64 + tileH) * 4;
                v2.vz = 0;
                v3.vx = (i * tileW - D_8007EE60 + tileW) * 4;
                v3.vy = (j * tileH - D_8007EE64 + tileH) * 4;
                v3.vz = 0;
                RotTransPers4(&v0, &v1, &v2, &v3, (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3, &dp, &flg);
                p->tpage = GetTPage(2, D_8006B478, r.x + i * tileW, r.y);
                AddPrim(D_8007EDFC + 1, p);
            }
        }
        /* bug: when there is no room for the packets these are not set back */
        func_800267A4(oldH);
        func_80026784(D_8007EE60, D_8007EE64);
    }
}

/* Wait until a multiple of n vertical blanks has passed; the game goes on as if there were fewer. */
#define waitFrames(n) \
    s32 k = 1, all = n, d, rest; \
    MUSIC \
top: \
    d = D_1F800010 - all; \
    if (d > 0) { \
        k++; \
        all = n * k; \
        goto top; \
    } \
    rest = -d; \
    D_1F800010 = k; \
    if (rest != 0) { \
        if (rest == 1) { \
            rest = 0; \
        } \
        VSync(rest); \
    }
static inline void slowMotion(s32 n) {
#define MUSIC
    waitFrames(n)
#undef MUSIC
}
static inline void slowGame(s32 n) {
#define MUSIC func_8004A3A8(-1);
    waitFrames(n)
#undef MUSIC
}

/* A piece of the memory that func_8003D8F4 gives out, see unk_8003CB78.c. */
typedef struct MemBlock {
    struct MemBlock *next;
    u32 prev : 21, kind : 3, rest : 8;
} MemBlock;
extern MemBlock *D_8007EE54;

/* Everything that the field, battles and menus have in common, once per frame. */
void func_8003E444(void) {
    s16 count[8];
    s32 i, d, total, largest, size;
    MemBlock *b;

    if (PadChkVsync != 0) {    /* bug: () is missing, so this is always true */
        func_8002B6C0();
    }
    /* L1 L2 R1 R2 select start */
    if ((D_8007E9E8[0].raw & 0x90F) == 0x90F && D_8006B43F != 0 && D_8006B43E != 0) {
        L8003F63C();
    }
    if (D_8006B43E != 0 && D_8006B3F4 == 0 && (D_8007E9E8[0].pressed & PAD_START)) {
        func_8003FD00();
    }
    if (D_8006B474 != 0) {
        func_8002BC90();
    }
    if (D_8006AF50 != 0 && D_8006B474 == 0 && func_80044DD4() == 0) {
        func_8002BFC4();
        func_8002B434();
        D_8006AF50 = 0;
    }
    func_8002B4C8();
    if (D_8006B484 != 0) {
        D_1F800010 = 0;
    } else if (D_1F800010 >= 0) {
        D_1F800010 = VSync(-1) - D_8007EE10;
        if (D_1F800010 < 0) {
            D_1F800010 = 0;
        }
        if (D_1F800010 > 10) {
            D_1F800010 = 10;
        }
        if (D_8006B47B >= 2) {
            slowMotion(D_8006B47B);
        } else if (D_8006B47C != 0) {
            d = D_1F800010 - D_8006B47C;
            if (d <= 0) {
                D_1F800010 = 1;
                D_8006B47D = -d + 1;
            } else {
                D_1F800010 = d + 1;
                D_8006B47D = 0;
            }
        }
    } else {
        D_1F800010 = 1;
    }
    if (D_8006B457 != 0 && D_8006B479 == 1) {
        /* Time Shifter: R2 fast, L2 slow */
        if (D_8006B440 != 0) {
            if (D_8007E9E8[0].held & 2) {
                D_1F800010 *= 2;
                func_8004A3A8(1);
            } else if (D_8007E9E8[0].held & 1) {
                slowGame(2);
            } else {
                func_8004A3A8(0);
            }
        } else {
            func_8004A3A8(0);
        }
    }
    D_8007EE10 = VSync(-1);
    func_80030AA0();
    func_80030680();
    if (D_8006B456 != 0 && func_80044DD4() != 0) {
        func_8002FE30("cd read");
    }
    if (D_8006B3F4 != 0) {
        if (D_8006B3EF != 0) {
            s16 lines = D_8007EDFA < D_8007EDF8 ? D_8007EDF8 : D_8007EDFA;

            func_8002FE30("CPU:GPU,FPS=%4d:%4d,%4d-%d/60\n", D_8007EDF8, D_8007EDFA, lines / 256 + 1, 60 / (lines / 256 + 1));
        }
        func_803389D4();
        func_80336850();
    }
    if (D_8006B3F7 == 0) {
        pollhost();
        if (D_80350714 != 0 && D_80350710 != 0) {
            D_1F800010 = D_80350710;
        }
    }
    if (D_8006B485 == 0) {
        if (D_8006AF30 > 0) {
            while (--D_8006AF30 != -1) {
                func_8002B434();
            }
            D_8006AF30 = 0;
        }
        pushStack(FAST_STACK);
        allocVertexBuffer(D_800A125C + 0x14, 1);
        func_8003EC44();
        func_8002BE64();
        func_800369FC();
        ReadGeomOffset(&D_8007EE60, &D_8007EE64);
        func_8003EE10();
        freeVertexBuffer();
        if (D_8006B454 != 0) {
            func_8003DD74();
            func_8003E074();
        }
        popStack();
    }
    if (D_8006B3EF != 0 && D_8006B479 != 2) {
        func_8002FE30("\n\n\nstart =%B\n", D_8007E9E8[0].held & 0x800);
        func_8002FE30("select=%B\n", D_8007E9E8[0].held & 0x100);
        func_8002FE30("RR=%B\n", D_8007E9E8[0].held & 0x20);
        func_8002FE30("RL=%B\n", D_8007E9E8[0].held & 0x80);
        func_8002FE30("RU=%B\n", D_8007E9E8[0].held & 0x10);
        func_8002FE30("RD=%B\n", D_8007E9E8[0].held & 0x40);
        func_8002FE30("R1=%B\n", D_8007E9E8[0].held & 0x8);
        func_8002FE30("L1=%B\n", D_8007E9E8[0].held & 0x4);
        func_8002FE30("R2=%B\n", D_8007E9E8[0].held & 0x2);
        func_8002FE30("L2=%B\n", D_8007E9E8[0].held & 0x1);
        func_8002FE30("LR=%B\n", D_8007E9E8[0].held & 0x2000);
        func_8002FE30("LL=%B\n", D_8007E9E8[0].held & 0x8000);
        func_8002FE30("LU=%B\n", D_8007E9E8[0].held & 0x1000);
        func_8002FE30("LD=%B\n", D_8007E9E8[0].held & 0x4000);
        for (i = 0; i != 8; i++) {
            count[i] = 0;
        }
        largest = total = 0;
        for (b = D_8007EE54; b != 0; b = b->next) {
            size = ((s32)b->next - (s32)b) & 0x7FFFFF;
            if (b->next == 0) {
                size = 0;
            }
            if (b->kind == 0) {
                if (largest < size) {
                    largest = size;
                }
                total += size;
            }
            if (size != 0) {
                count[b->kind]++;
            }
        }
        /* how many pieces of memory each of the programmers has */
        func_8002FE30("free  %d\n", count[0]);
        func_8002FE30("miya  %d\n", count[1]);
        func_8002FE30("yoshi %d\n", count[2]);
        func_8002FE30("hig   %d\n", count[3]);
        func_8002FE30("kazu  %d\n", count[4]);
        func_8002FE30("other %d\n", count[5]);
        func_8002FE30("ohno  %d\n", count[6]);
        func_8002FE30("ker   %d\n", count[7]);
        func_8002FE30("bigest %x\n", largest);
        func_8002FE30("total  %x\n", total);
    }
}

#define inUse(c) (!((c)->actor->flags & 1) && (((c)->w14 >> 1) & 1))

void updateActors(void);

/* Move the characters. */
void func_8003EC44(void) {
    s32 i;
    BattleChar *c;
    Actor *a;

    i = 0;
    updateActors();
    while ((c = func_80030934(i++)) != 0) {
        if (inUse(c)) {
            actorUpdateMotion(c->actor);
        }
    }
    i = 0;
    while ((c = func_80030934(i++)) != 0) {
        if (inUse(c)) {
            actorBoneMatrices(c->actor);
        }
    }
    i = 0;
    while ((c = func_80030934(i++)) != 0) {
        if (inUse(c)) {
            actorWorldMatrices(c->actor);
        }
    }
    a = D_8006B480;
    if (a != 0) {
        scriptRun(a);
        actorSetMotionSpeed(D_8006B480, D_1F800010 * D_8006B480->h2A);
        if (!(a->flags & 1)) {
            actorUpdateMotion(D_8006B480);
            actorBoneMatrices(D_8006B480);
            actorWorldMatrices(D_8006B480);
            func_800B42B8(D_8006B480);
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

extern MATRIX D_8006B3C0;             /* no rotation */

/* Draw the characters that can be seen: twelve points of the box around each are tried. */
void func_8003EE10(void) {
    Actor *list[16];
    MATRIX m;
    s32 unused[4];
    SVECTOR v[3];
    s32 unused2[18];
    DVECTOR sxy[3];
    s32 unused3[8];
    s32 flg;
    s32 i, j, k;
    s16 count;
    BattleChar *c;
    Actor *a;

    i = 0;
    count = 0;
    while ((c = func_80030934(i++)) != 0) {
        if (!((c->w14 >> 1) & 1)) continue;
        a = c->actor;
        if (a->flags & 1) continue;
        D_8006B3C0.t[0] = a->bones->local.t[0];
        D_8006B3C0.t[1] = 0;
        D_8006B3C0.t[2] = a->bones->local.t[2];
        RotMatrix(&a->rot, &m);
        m.t[0] = a->pos.vx >> 12;
        m.t[1] = a->pos.vy >> 12;
        m.t[2] = a->pos.vz >> 12;
        CompMatrix(&m, &D_8006B3C0, &m);
        CompMatrix(D_800A1274, &m, &m);
        do { do { /* FAKE: the loops decide registers */
            SetRotMatrix(&m);
            SetTransMatrix(&m);
        } while (0); } while (0);
        for (j = 0; j != 4; j++) {
            switch (j) {
            case 0:
                setVec(v[0], a->max.vx, 0, a->min.vz)
                setVec(v[1], a->min.vx, 0, a->min.vz)
                setVec(v[2], a->max.vx, 0, a->max.vz)
                break;
            case 1:
                setVec(v[0], a->min.vx, 0, a->max.vz)
                setVec(v[1], a->max.vx, a->min.vy, a->max.vz)
                setVec(v[2], a->min.vx, a->min.vy, a->max.vz)
                break;
            case 2:
                setVec(v[0], a->max.vx, a->min.vy, a->min.vz)
                setVec(v[1], a->min.vx, a->min.vy, a->min.vz)
                setVec(v[2], 0, a->min.vy / 2, 0)
                break;
            case 3:
                setVec(v[0], a->max.vx, a->min.vy / 2, 0)
                setVec(v[1], a->min.vx, a->min.vy / 2, 0)
                setVec(v[2], 0, a->min.vy / 2, a->min.vz)
                break;
            }
            gteLdv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gteStsxy3(&sxy[0], &sxy[1], &sxy[2]);
            gteStflg(&flg);
            if (flg & 0x40000000) continue;
            for (k = 0; k != 3; k++) {
                if ((sxy[k].vx > -0x20 && sxy[k].vx < 0x160) && (sxy[k].vy > -0x20 && sxy[k].vy < 0x100)) {
                    list[count++] = a;
                    goto next;
                }
            }
        }
    next:;
    }
    for (i = 0; i != count; i++) {
        actorDrawWeapons(list[i], D_8007EE0C);
    }
    for (i = 0; i != count; i++) {
        a = list[i];
        actorDraw(a, D_8007EE0C);
    }
    if (D_8006B480 != 0) {
        actorDraw(D_8006B480, D_8007EE0C);
    }
}

/* Shaking the picture: how much, 0x100 is a pixel. */
extern s32 D_80086FA8;                /* frames until it is ... */
extern DVECTOR D_80086FAC;            /* ... this much */
extern DVECTOR D_80086FB8;            /* change per frame */
extern DVECTOR D_80086FBC;            /* now */

void func_8003F2A8(void) {
    DISPENV env;
    s32 t;

    if (D_1F800010 != 0) {
        if (D_80086FA8 != 0) {
            D_80086FA8--;
            D_80086FBC.vy += D_80086FB8.vy;
            D_80086FBC.vx += D_80086FB8.vx;
            if (D_80086FA8 == 0) {
                D_80086FBC.vy = D_80086FAC.vy;
                D_80086FBC.vx = D_80086FAC.vx;
            }
        }
        if (((u16)D_80086FBC.vy >> 8) != 0 || ((u16)D_80086FBC.vx >> 8) != 0) {
            GetDispEnv(&env);
            env.screen.x = ((rand() & 0xFFFF) * (D_80086FBC.vx >> 8)) / 0x10000 + D_80086FBC.vx / 512;
            t = ((rand() & 0xFFFF) * (D_80086FBC.vy >> 8)) / 0x10000;
            env.screen.y = t + (s16)(D_80086FBC.vy / 512 + 10);
            PutDispEnv(&env);
        }
    }
}

/* Something to call at every vertical blank. */
typedef struct VBlankCall {
    void (*func)(struct VBlankCall *);
    struct VBlankCall *next;
} VBlankCall;
extern VBlankCall *D_8006B48C;

/* What the library writes for each port. */
typedef struct {
    u8 status;        /* 0: there is something, 0xFF: nothing */
    u8 kind;          /* high half: 1: a mouse */
    u16 buttons;      /* the bytes the other way round, 0: held */
    u8 rest[0x20];
} PadPort;
extern PadPort D_8007EAA8[2];
void func_80029B8C(PadPort *);
extern u8 D_8006B458;                 /* collect the buttons, too */
extern u16 D_8007EE08;                /* ... here */

/* At every vertical blank. */
void func_8003F414(void) {
    VBlankCall *t;

    if (D_8006B394 == 0) {
        D_8006B488++;
        func_8003F2A8();
        for (t = D_8006B48C; t != 0; t = t->next) {
            t->func(t);
        }
        if (D_8006B3F4 != 0 && D_8007EAA8[1].status == 0 && (D_8007EAA8[1].kind >> 4) == 1) {
            func_80029B8C(&D_8007EAA8[1]);
        }
    }
    if (D_8006B458 != 0) {
        if (PadGetState(0) < 2) {
            D_8007E9E8[0].motors = 0;
            D_8007EE08 = 0;
        } else {
            D_8007EE08 |= ~((D_8007EAA8[0].buttons >> 8) | ((D_8007EAA8[0].buttons & 0xFF) << 8));
        }
    }
}

#define redScreen(r) \
    ClearImage(&r, 0xFF, 0, 0); \
    DrawSync(0); \
    while (1) { \
        if (D_8007E9E8[0].pressed & PAD_START) { \
            break; \
        } \
        if (D_8006B3F7 == 0) { \
            pollhost(); \
        } \
        VSync(0); \
        func_8002B6C0(); \
    }

/* Something is wrong: a red screen until start is pressed. */
void func_8003F528(void) {
    RECT r;

    if (D_8006B476 == 0) {
        pushStack(D_80043A20);
    }
    D_8006B476++;
    SetDispMask(1);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0xE0;
    redScreen(r)
    D_8006B476--;
    if (D_8006B476 == 0) {
        popStack();
    }
    if (D_8006B476 < 0) {
        D_8006B476 = 0;
    }
}

void func_8002BC2C(Controller *c);    /* stop its motors */
void func_80022964(void);             /* EnterCriticalSection */
void func_80022974(void);             /* ExitCriticalSection */
void func_80049FB0(void);
void func_800458F4(void);
void func_80044304(void);
void func_8003FC70(void);
void func_8003F934(void);
void func_8003B420(void);
void func_80042364(void);
void func_800328F0(void);
void func_80029F04(void);
void func_800308A4(void);
void func_8001912C(void);
void func_80042AE8(void);             /* start the main program again */

static inline void setUp(void) {
    D_8007E9E8[0].motors = 0;
    D_8006B480 = 0;
    D_8006B455 = 0;
    D_8006B47E = 0;
    D_8006B47B = 0;
    D_8006B47C = 0;
    D_8006B476 = 0;
    func_8003F934();
    func_8003B420();
    func_80042364();
    if (D_8006B3F4 != 0) {
        func_80336CD8();
        func_803356C8();
    }
    func_800328F0();
    func_80029F04();
    func_8002B400();
    func_8002BE30();
    func_800308A4();
}

/* Soft reset: stop everything and set the game up again. */
void L8003F63C(void) {
    func_8002BC2C(&D_8007E9E8[0]);
    VSyncCallback(0);
    DrawSyncCallback(0);
    func_80022974();
    func_8004A26C(0, 0xFFFFFF);
    func_80049FB0();
    func_800458F4();
    func_80044EE0(0);
    func_80044304();
    PadStopCom();
    DrawSync(0);
    VSync(0);
    func_8003FC70();
    ResetCallback();
    VSync(4);
    DrawSync(0);
    SetDispMask(0);
    ResetGraph(0);
    VSync(4);
    func_8003FA64();
    if (D_8006B3F8 == 0) {
        setUp();
        initActors();
        func_8001912C();
        ResetCallback();
        SetDispMask(0);
        func_80042AE8();
    }
}

void func_8003F7D4(void) {
    setUp();
}

/* Fill with 0. */
void func_8003F884(void *dst, u32 size) {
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
void func_8003F8C4(s32 *call) {
    VBlankCall *prev = 0;
    VBlankCall *t;

    for (t = D_8006B48C; t != 0; t = t->next) {
        if (t == (VBlankCall *)call) {
            if (prev != 0) {
                prev->next = t->next;
            } else {
                D_8006B48C = t->next;
            }
        }
        prev = t;
    }
}

/* Add one. */
void func_8003F920(s32 *call) {
    ((VBlankCall *)call)->next = D_8006B48C;
    D_8006B48C = (VBlankCall *)call;
}

void func_8003F934(void) {
    D_8006B48C = 0;
}

/* Play the sound with this name. */
void func_8003F940(s32 name, s32 voices, s32 pan, s32 volume) {
    Resource *r = func_80041F0C(0x16, name);

    if (r != 0) {
        func_8004A1DC(func_80041F6C(r), voices, pan, volume);
    }
}

/* Do not shake any more. */
void func_8003F9AC(void) {
    D_80086FBC.vy = 0;
    D_80086FBC.vx = 0;
    D_80086FB8.vy = 0;
    D_80086FB8.vx = 0;
    D_80086FA8 = 0;
}

/* Shake it: x, y in pixels, reached after so many frames. */
void func_8003F9D8(s32 x, s32 y, s32 frames) {
    if (frames != 0) {
        s32 speedY, speedX;

        y <<= 8;
        speedY = (y - D_80086FBC.vy) / frames;
        x <<= 8;
        speedX = (x - D_80086FBC.vx) / frames;
        D_80086FAC.vy = y;
        D_80086FAC.vx = x;
        D_80086FA8 = frames;
        D_80086FB8.vy = speedY;
        D_80086FB8.vx = speedX;
    } else {
        D_80086FBC.vy = y << 8;
        D_80086FBC.vx = x << 8;
        D_80086FA8 = 0;
    }
}

void func_80042B20(void);             /* 1,024 times nop, then the return */

/* Empty the instruction cache: run a function that is as large as it and does nothing. The unpacker uses its
 * place as a window, so it is written again first. */
void func_8003FA64(void) {
    s32 *p = (s32 *)func_80042B20;
    s32 i;

    func_80022964();
    for (i = 0; i != 0x400; i++) {
        *p++ = 0;
    }
    func_80042B20();
    func_80022974();
}

/* As func_8003F528, on the same stack. Nobody calls it. */
void func_8003FAB4(void) {
    RECT r;

    SetDispMask(1);
    r.w = 640;
    r.x = 0;
    r.y = 0;
    r.h = 224;
    redScreen(r)
}

void func_80095A08(Actor *, s16 *size);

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
void func_8003FB60(Actor *a) {
    s16 size[12];
    s32 t;

    func_80095A08(a, size);
    toScale(t, size[1], 1067)
    a->effectSize = t;
    toScale(t, SquareRoot0(size[0] * size[0] + size[2] * size[2]), 572)
    a->effectWidth = t;
}
