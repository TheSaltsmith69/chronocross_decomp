#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_CRASH = 0x100,           /* s lenge, s col_lenge, s takasa, c hahen, c random, s zengo, s sayuu */
    EFC_MUSIC_LOAD = 0x101,
    EFC_MUSIC_START = 0x102,
    EFC_MUSIC_STOP = 0x103,             /* s dummuy music */
    EFC_OVER_RAP = 0x104,               /* v camera */
    EFC_OVER_OUT = 0x105,
    EFC_OVER_OUT2 = 0x106,
    EFC_HIDE_ENVELOP = 0x107,           /* s envelop num */
    EFC_SHOW_ENVELOP = 0x108,           /* s envelop num */
    EFC_ENVMAP_FADEOUT = 0x109,
    EFC_ENVMAP_FADEOUT_RESET = 0x10A,
    EFC_BOSS_HYOUJI = 0x10B,
    EFC_EYE_CON = 0x10C,                /* s eye_number */
    EFC_OVER_FLASH_MASK = 0x10D,        /* c mode, c r, c g, c b */
    EFC_FOG_KID = 0x10E,
    EFC_FOG_OFF_KID = 0x10F,
};

typedef struct {
    s32 w0;
    s16 h4, h6;
    union { s32 w8; s16 h8; u8 b8[8]; s16 h[8]; } u;
} Arg;
typedef struct {
    s16 h0;
    u16 h2;
    union { s32 w4; s16 h[2]; } u;
    s16 h8, hA;
    BattleChar *wC;
    s16 h10, h12, h14;
} S6898;
typedef struct {
    s32 w0;
    s16 h4, h6;
    CVECTOR a;
    CVECTOR b;
} Tk;
typedef struct {
    u32 f0 : 1;
    u32 f1 : 3;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
    u32 f7 : 25;
    s16 h4, h6, h8, hA;
    u8 bC, bD, bE, bF;
    s32 w10;
    s16 h14[4];
} Cm;
typedef struct Sc {
    struct Sc *next;
    Cm *w4;
    s32 w8, wC, w10;
    s16 h14, h16;
    s32 w18;
    MATRIX m;
} Sc;
typedef struct {
    s16 t, max;
    Sc *x4;
} S6818;
typedef struct {
    Actor *m;
    s16 h4, h6, h8, hA, hC, hE;
} Ac;
typedef struct {
    s16 h0, h2, h4, h6, h8, hA;
    Ac *wC;
    s16 h10, h12, h14;
} Tk2;
typedef struct {
    s16 x, y;
} Xy;
typedef struct {
    u8 pad0[0x1F4];
    s16 h1F4;
} Ob;
typedef struct {
    u8 pad0[0x3];
    u8 n;
    u32 c[2];
} Dr;
typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} Tl;
typedef struct {
    u8 t0, t1, t2, len, r0, g0, b0, code;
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
} F4;
typedef struct {
    u8 pad0[0x70];
    u32 ot[0x1000];
    u8 pad4070[0x20];
} Db;
typedef struct {
    u32 next : 16;
    u32 mid : 15;
    u32 used : 1;
    u32 w4;
    void (*fn_h7C64)(void *);
    u8 data[4];
} Ev;
typedef struct {
    SVECTOR v[4];
    u8 uv[8];
    u16 tpage, clut, clut2;
    u8 quad;
} Def;
typedef struct {
    u8 pad0[0x1C];
    Def *def;
    u8 pad20[0x54];
    u32 col;
    u8 pad78[0x6];
    s16 zofs;
} Obj;
typedef struct {
    u32 tag, col;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
} Ft3;
typedef struct {
    u32 tag, col;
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
} Ft4;
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} F4_2;
typedef struct {
    u32 tag;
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
    u16 p3;
    u8 r3, g3, b3, p4;
    s16 x3, y3;
    u8 u3, v3;
    u16 p5;
} Gt;
typedef struct {
    u8 u0, v0, u1, v1, u2, v2;
    s16 i2, i0, i1;
} T3;
typedef struct {
    u32 c;
    s16 i0, i1, i2, i3;
} T4;
typedef struct {
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
    s16 i0, i1, i2, i3;
} T5;

void ClearImage(RECT *, s32, s32, s32);
void ClearOTagR(u32 *, s32);
extern Sc *gCameraTasks;
extern SVECTOR gCameraPos;
extern SVECTOR gCameraLookAt;
extern SVECTOR gCameraUp;
extern u16 gCameraRoll;
extern u8 gAttackLoaded;
extern MATRIX gNoRotation;
extern u8 gOtShift;
extern s8 gDevKeysShown;
extern u8 gPictureTPage[];
extern u8 gTestBuffer;
extern u8 gTimeShifterNow;
extern MATRIX gCameraMatrixNext;
extern u32 *gOtFront;
extern s32 gDepthShift;
extern s32 gMostVerts;
void fighterDraw(Actor *a, u32 *ot);
extern u8 gDbgCameraFormat[];
extern Sc *gSecondCamera;
extern u8 gMainCameraFade;
extern s32 gSecondCameraFade;
extern RECT gPictureRects[];
extern Ac *gDissolveGen; /* particles for where the character dissolves */
extern Ac *gDissolveGen2;
extern u8 gEffectCommands[];
extern Db *gMixBuffer;
extern u32 *gOtBefore;
extern u32 *gOtFrontBefore;
extern CVECTOR gCoverColor;
extern u8 gCoverBlend;
extern Db *gMixBuffers;
extern u8 gTimeShifterBefore;
extern u8 gPaletteBefore[];
extern u16 gPaletteNow[];
void DrawOTag(u32 *);
void ScaleMatrix(MATRIX *, VECTOR *);
void SetPolyFT3(void *);
void SetTile(Tl *);
void songChangeInPieces(s32);
void effectLasdes2End(void);
s32 songChangeInPiecesStep(void);
void SetGeomScreen(s32);
s32 curveTime(s32, s32);
void pathAt(s32, u16, SVECTOR *);
void dbgSetOt(u32 *);
s32 cameraScriptStart(s32, s32);
void cameraMakePaths(void *, s32 *, s32 *, s32 *, s32, s32, s32);
Ob *charPlaceBetween(MATRIX *, s32, s32, s32, s32, s32);
void lookAtMatrix(MATRIX *, SVECTOR *, SVECTOR *, SVECTOR *);
void cameraScriptEndByName();
void cameraMovePoint(SVECTOR *, SVECTOR *, s32);
VECTOR *particleMakeAll(s32);
void screenCover(u32 *, s32, u32 *);
void packetAddCopy(u32 *, u8 *);
void actorSetDraw(s32, s32 *);
void actorResetDraw(s32);
void actorDrawWeapons(Actor *, s32);
void scriptRun(Actor *);
void updateActors(void);
void trailsDraw(Actor *);
void charsDrawOnScreen(void);
void secondCameraUpdate(Sc *);
void programFrame(void);

void songChangeTask(s32 arg0);
void coverColorTask(Tk *t);
u8 *coverColorFade(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void commandOverFlashMask(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void paletteFadeTask(s16 *obj);
void secondCameraFadeInTask(S6818 *a0);
void secondCameraFadeOutTask(S6898 *a0);
void mainCameraFadeOutTask(S6898 *a0);
void dissolveTask(Tk2 *t);
void programStart(void);
void charsUpdate(void);
s32 pathCountPoints(Cm *arg0);
void secondCameraLookAt(void);
void pictureKeep(void);
void pictureMix(void);
void programEnd(void);
void particleDrawTwice(Obj *obj);
void dissolveDraw(Actor *o, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx);

s32 programMain(s32 mode, Arg *a) {
    s32 ret;

    switch (mode) {
    case EFC_FOG_KID:
        actorSetDraw((s32)resourceData(fileFindResource(0x14, 0, gEffectFile->flags & 0x3F)), (s32 *)fighterDraw);
        break;
    case EFC_FOG_OFF_KID:
        actorResetDraw((s32)resourceData(fileFindResource(0x14, 0, gEffectFile->flags & 0x3F)));
        break;
    case EFC_OVER_FLASH_MASK:
        commandOverFlashMask(a->u.b8[1], a->u.b8[2], a->u.b8[3], a->u.b8[0], a->h4);
        break;
    case EFC_EYE_CON: {
            RECT r = gPictureRects[a->u.h8];
            DR_MOVE *p = (DR_MOVE *)gPacket;
            gPacket = (u8 *)p + 0x18;
            SetDrawMove(p, &r, 0x3C4, 0x32);
            AddPrim(gOtFront, p);
            break;
        }
    case EFC_BOSS_HYOUJI:
        lookupTarget(0)->actor->flags &= ~0x800;
        break;
    case EFC_ENVMAP_FADEOUT: {
            S6898 *t = taskAllocMust(4, paletteFadeTask);
            t->h0 = 0;
            t->h2 = a->h4;
            break;
        }
    case EFC_ENVMAP_FADEOUT_RESET: {
            RECT r;
            r.x = 0;
            r.y = 0xEF;
            r.w = 0x100;
            r.h = 1;
            LoadImage(&r, gPaletteBefore);
            break;
        }
    case EFC_SHOW_ENVELOP:
        actorClearMeshFlags(lookupTarget(0)->actor, a->u.h8, 1);
        break;
    case EFC_HIDE_ENVELOP:
        actorSetMeshFlags(lookupTarget(0)->actor, a->u.h8, 1);
        break;
    case EFC_OVER_OUT2: {
            S6898 *t = taskAllocMust(4, mainCameraFadeOutTask);
            t->h0 = 0;
            t->h2 = a->h4;
            mainCameraFadeOutTask(t);
            break;
        }
    case EFC_OVER_OUT: {
            S6898 *t = taskAllocMust(4, secondCameraFadeOutTask);
            t->h0 = 0;
            t->h2 = a->h4;
            secondCameraFadeOutTask(t);
            break;
        }
    case EFC_OVER_RAP: {
            Resource *n = resourceFind(0xC, a->u.w8);
            if (n != 0) {
                s32 m = cameraScriptStart((s32)resourceData(n), n->name);
                if (m != 0) {
                    RECT r;
                    S6898 *t;
                    r.x = 0x1C0;
                    r.y = 0x100;
                    r.w = 0x140;
                    r.h = 0xE0;
                    ClearImage(&r, 0, 0, 0);
                    taskEndAllOf(secondCameraFadeInTask);
                    t = taskAllocMust(8, secondCameraFadeInTask);
                    t->h0 = 0;
                    t->h2 = a->h4;
                    gSecondCameraFade = 0;
                    t->u.w4 = m;
                    *(s32 *)&gMainCameraFade = 0;
                }
            }
            break;
        }
    case EFC_MUSIC_LOAD:
        if (gMixBuffers != 0) {
            memFree(gMixBuffers);
            gMixBuffers = 0;
        }
        songChangeInPieces(0x3B);
        taskAllocMust(0x20, songChangeTask);
        break;
    case EFC_MUSIC_STOP:
        if (gMixBuffers != 0) {
            memFree(gMixBuffers);
            gMixBuffers = 0;
        }
        songChangeInPieces(a->u.h8);
        while (songChangeInPiecesStep() == 0);
    case EFC_MUSIC_START:
        effectLasdes2End();
        if (gMixBuffers == 0) {
            gMixBuffers = memAlloc(0x8120, 1, 1);
        }
        break;
    case EFC_TARGET_CRASH: {
            BattleChar *o = lookupTarget(0);
            S6898 *t = taskAllocMust(0x18, dissolveTask);
            t->h0 = 0;
            t->h2 = a->h4;
            t->wC = o;
            t->u.h[0] = a->u.h8;
            t->u.h[1] = a->u.h[1];
            t->h8 = a->u.h[2];
            t->hA = a->u.b8[6];
            t->h10 = a->u.b8[7];
            t->h12 = a->u.h[4];
            t->h14 = a->u.h[5];
            break;
        }
    case 0x59: {
            BattleChar *o = lookupTarget(a->u.h[1]);
            if (o != 0) {
                Actor *q = o->actor;
                q->loop = a->u.h[2];
                q->scriptSpeed = a->u.h[3] + 0x40;
                actorStartMotion(o->actor, a->u.h8, 0x20);
            }
            break;
        }
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, (EffectMsg *)a);
        break;
    default:
        ret = effectCommand(mode, (EffectMsg *)a);
        break;
    }
    return ret;
}

void songChangeTask(s32 arg0) {
    if (songChangeInPiecesStep() != 0) {
        taskFree((void *)arg0);
    }
}

/* Blend the screen colour from a to b over h6 ticks. */
void coverColorTask(Tk *t) {
    CVECTOR c;

    if (gFrames != 0) {
        if (t->h6 != 0) {
            c.r = t->a.r + (t->b.r - t->a.r) * t->h4 / t->h6;
            c.g = t->a.g + (t->b.g - t->a.g) * t->h4 / t->h6;
            c.b = t->a.b + (t->b.b - t->a.b) * t->h4 / t->h6;
        }
        t->h4 += gFrames;
        if (t->h6 < t->h4) {
            c = t->b;
            taskFree(t);
        }
        gCoverColor = c;
    }
}

/* Start a fade of the color that covers the screen. */
u8 *coverColorFade(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = taskAllocMust(0x10, coverColorTask);
    *(u16 *)(p + 4) = 0;
    p[0xC] = arg0;
    p[0xD] = arg1;
    p[0xE] = arg2;
    *(u16 *)(p + 6) = arg4;
}

void commandOverFlashMask(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Tk *p = NULL;
again:
    while ((p = taskFindNext(p, coverColorTask)) != NULL) {
        if (p->w0 & 1) {
            taskFree(p);
            goto again;
        }
    }
    if (gCoverColor.r == arg0 && gCoverColor.g == arg1 && gCoverColor.b == arg2 &&
        (gCoverBlend == arg3 || arg3 == -1)) {
        return;
    }
    p = (Tk *)coverColorFade(arg0, arg1, arg2, arg3, arg4);
    p->w0 |= 1;
    *(CVECTOR *)((u8 *)p + 8) = gCoverColor;
    if (arg3 != -1) {
        gCoverBlend = arg3;
    }
    coverColorTask(p);
}

#define gte_lddp_t(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")

#define gte_ldlvl_t(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")

#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")

#define gte_stlvl_t(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")

/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void paletteFadeTask(s16 *obj) {
    s32 c[3];
    RECT rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj[0] += gFrames;
    if (obj[1] < t) {
        level = 0;
        taskFree(obj);
    } else {
        level = 0x100 - (t << 8) / obj[1];
    }
    src = (u16 *)gPaletteBefore;
    dst = gPaletteNow;
    gte_lddp_t(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_t(c);
        gte_gpf12();
        gte_stlvl_t(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, gPaletteNow);
}

/* Mix in the picture of a second camera script. */
void secondCameraFadeInTask(S6818 *a0) {
    gSecondCamera = a0->x4;
    a0->t += gFrames;
    if (a0->t > a0->max) {
        gSecondCameraFade = 0x80;
        taskFree(a0);
    } else {
        gSecondCameraFade = (a0->t << 7) / a0->max;
    }
}

/* Fade the second camera's picture out, then end its script. */
void secondCameraFadeOutTask(S6898 *a0) {
    a0->h0 += gFrames;
    if (a0->h0 > (s16)a0->h2) {
        gSecondCameraFade = 0;
        taskFree(a0);
        cameraScriptEndByName(gSecondCamera->w18);
    } else {
        gSecondCameraFade = 0x80 - (a0->h0 << 7) / (s16)a0->h2;
    }
}

/* Fade the main camera's picture out, then end its script: the second camera is left. */
void mainCameraFadeOutTask(S6898 *a0) {
    a0->h0 += gFrames;
    if (a0->h0 > (s16)a0->h2) {
        *(s32 *)&gMainCameraFade = 0xFF;
        taskFree(a0);
        if (gSecondCamera != 0 && gCameraTasks != gSecondCamera) {
            cameraScriptEndByName(gCameraTasks->w18);
        }
    } else {
        *(s32 *)&gMainCameraFade = (a0->h0 * 255) / (s16)a0->h2;
    }
}

/* Dissolve a model over time. */
void dissolveTask(Tk2 *t) {
    Actor *k = t->wC->m;
    s32 n;

    k->flags |= 0x800;
    t->h0 += gFrames;
    if (t->h2 < t->h0) {
        taskFree(t);
    } else {
        n = t->h4 * t->h0 / t->h2;
        actorUpdateMotion(k);
        actorBoneMatrices(k);
        actorWorldMatrices(k);
        dissolveDraw(k, n + t->h6, t->h6, t->h8, t->hA, t->h10, t->h12, t->h14);
    }
    if (gDissolveGen != 0) {
        gDissolveGen->h8 += gFrames;
    }
    if (gDissolveGen2 != 0) {
        gDissolveGen2->h8 += gFrames;
    }
}

void programStart(void) {
    RECT r;
    RECT unused;
    s32 i = 0;
    Resource *e;
    BattleChar *ac;

    while ((ac = lookupChar(i++)) != 0) {
        ac->actor->flags |= 1;
    }
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    e = resourceFind(0xA, 0x3065696B);
    if (e != 0) {
        gDissolveGen = resourceData(e);
    }
    e = resourceFind(0xA, 0x3165696B);
    if (e != 0) {
        gDissolveGen2 = resourceData(e);
    }
    lookupTarget(0)->actor->signal = 8;
    r.x = 0;
    r.y = 0xEF;
    r.w = 0x100;
    r.h = 1;
    StoreImage(&r, gPaletteBefore);
    gMixBuffers = memAlloc(0x8120, 1, 1);
    gTimeShifterBefore = gTimeShifterNow;
    gPauseAllowed = 0;
    gTimeShifterNow = 0;
}

/* Motions and matrices of all characters. */
void charsUpdate(void) {
    BattleChar *ac;
    Actor *k;
    s32 i;

    i = 0;
    while ((ac = lookupChar(i++)) != 0) {
        if (!(ac->actor->flags & 0x800) && ((ac->flags >> 1) & 1)) {
            actorUpdateMotion(ac->actor);
        }
    }
    i = 0;
    while ((ac = lookupChar(i++)) != 0) {
        if (!(ac->actor->flags & 0x800) && ((ac->flags >> 1) & 1)) {
            actorBoneMatrices(ac->actor);
        }
    }
    i = 0;
    while ((ac = lookupChar(i++)) != 0) {
        if (!(ac->actor->flags & 0x800) && ((ac->flags >> 1) & 1)) {
            actorWorldMatrices(ac->actor);
        }
    }
    k = gActorMadeLast;
    if (k != 0) {
        scriptRun(k);
        actorSetMotionSpeed(gActorMadeLast, (u16)gFrames * (u16)gActorMadeLast->scriptSpeed);
        if (!(k->flags & 1)) {
            actorUpdateMotion(gActorMadeLast);
            actorBoneMatrices(gActorMadeLast);
            actorWorldMatrices(gActorMadeLast);
            trailsDraw(gActorMadeLast);
        }
    }
}

#define gte_ldv3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }

#define gte_stsxy3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stflg_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

/* Draw the characters that are on the screen, with their weapons. */
void charsDrawOnScreen(void) {
    Actor *list[16];
    MATRIX m;
    s32 pad[4];
    SVECTOR v[3];
    s32 pad2[18];
    Xy sxy[3];
    s32 pad3[8];
    s32 flg;
    s32 i, j, k;
    s16 cnt;
    BattleChar *e;
    Actor *o;

    i = 0;
    cnt = 0;
    while ((e = lookupChar(i++)) != 0) {
        if (!((e->flags >> 1) & 1)) continue;
        o = e->actor;
        if (o->flags & 0x800) continue;
        gNoRotation.t[0] = o->bones->local.t[0];
        gNoRotation.t[1] = 0;
        gNoRotation.t[2] = o->bones->local.t[2];
        RotMatrix(&o->rot, &m);
        m.t[0] = o->pos.vx >> 12;
        m.t[1] = o->pos.vy >> 12;
        m.t[2] = o->pos.vz >> 12;
        CompMatrix(&m, &gNoRotation, &m);
        CompMatrix(gActorCamera, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        for (j = 0; j != 4; j++) {
            switch (j) {
            case 0:
                v[0].vx = o->max.vx;
                v[0].vy = 0;
                v[0].vz = o->min.vz;
                v[1].vx = o->min.vx;
                v[1].vy = 0;
                v[1].vz = o->min.vz;
                v[2].vx = o->max.vx;
                v[2].vy = 0;
                v[2].vz = o->max.vz;
                break;
            case 1:
                v[0].vx = o->min.vx;
                v[0].vy = 0;
                v[0].vz = o->max.vz;
                v[1].vx = o->max.vx;
                v[1].vy = o->min.vy;
                v[1].vz = o->max.vz;
                v[2].vx = o->min.vx;
                v[2].vy = o->min.vy;
                v[2].vz = o->max.vz;
                break;
            case 2:
                v[0].vx = o->max.vx;
                v[0].vy = o->min.vy;
                v[0].vz = o->min.vz;
                v[1].vx = o->min.vx;
                v[1].vy = o->min.vy;
                v[1].vz = o->min.vz;
                v[2].vx = 0;
                v[2].vy = o->min.vy / 2;
                v[2].vz = 0;
                break;
            case 3:
                v[0].vx = o->max.vx;
                v[0].vy = o->min.vy / 2;
                v[0].vz = 0;
                v[1].vx = o->min.vx;
                v[1].vy = o->min.vy / 2;
                v[1].vz = 0;
                v[2].vx = 0;
                v[2].vy = o->min.vy / 2;
                v[2].vz = o->min.vz;
                break;
            }
            gte_ldv3_t(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3_t(&sxy[0], &sxy[1], &sxy[2]);
            gte_stflg_t(&flg);
            if (flg & 0x40000000) continue;
            for (k = 0; k != 3; k++) {
                if ((sxy[k].x > -0x20 && sxy[k].x < 0x160) && (sxy[k].y > -0x20 && sxy[k].y < 0x100)) {
                    list[cnt++] = o;
                    goto next;
                }
            }
        }
    next:;
    }
    for (i = 0; i != cnt; i++) {
        actorDrawWeapons(list[i], (s32)gOt);
    }
    for (i = 0; i != cnt; i++) {
        o = list[i];
        o->flags &= 0xFFFE;
        actorDraw(o, gOt);
        o->flags |= 1;
    }
    if (gActorMadeLast != 0) {
        actorDraw(gActorMadeLast, gOt);
    }
}

/* The number of points in a camera path. */
s32 pathCountPoints(Cm *arg0) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = arg0->w10;
    if (var_v0 <= 0) {
        var_v1 = 0;
        if (var_v0 != 0) {
            do {
                var_v0 = *(s32 *)var_v0; /* m2c-fix */
                var_v1 += 1;
            } while (var_v0 != 0);
        }
        var_v0 = var_v1;
    }
    return var_v0;
}

/* Rebuild the view matrix with the camera rolled by gCameraRoll_h72DC. */
void secondCameraLookAt(void) {
    SVECTOR up;
    SVECTOR r;
    VECTOR d;
    MATRIX m;

    d.vx = gCameraLookAt.vx - gCameraPos.vx;
    d.vy = gCameraLookAt.vy - gCameraPos.vy;
    d.vz = gCameraLookAt.vz - gCameraPos.vz;
    r.vy = ratan2(-d.vx, -d.vz);
    r.vx = 0;
    r.vz = gCameraRoll << 2;
    RotMatrix(&r, &m);
    up.vx = 0;
    up.vy = 0x1000;
    up.vz = 0;
    ApplyMatrixSV(&m, &up, &gCameraUp);
    lookAtMatrix(&m, &gCameraPos, &gCameraLookAt, &gCameraUp);
    *gCameraMatrix = m;
}

/* What the main program does for the running camera script, for the second one. */
void secondCameraUpdate(Sc *s) {
    Cm *c = s->w4;
    SVECTOR v;
    VECTOR d, e;
    SVECTOR q;
    s32 tmp[2];
    Ob *o;
    s32 t, a;

    if (s->w8 == 0) {
        if (c->w10 < 0) {
            cameraMakePaths((void *)c->w10, &s->w8, &s->wC, &s->w10, c->h8, pathCountPoints(c), 1);
        } else {
            cameraMakePaths(c->h14, &s->w8, &s->wC, &s->w10, c->h8, pathCountPoints(c), 0);
        }
    }
    if (c->f0) {
        o = charPlaceBetween(&s->m, c->bC, c->bD, c->bE, c->bF, 0);
        if (c->f5 && o != 0) {
            d.vx = o->h1F4;
            d.vy = o->h1F4;
            d.vz = o->h1F4;
            ScaleMatrix(&s->m, &d);
        }
    }
    t = curveTime(s->h14, c->h6);
    pathAt(s->w8, t, &v);
    ApplyMatrixSV(&s->m, &v, &v);
    v.vx += s->m.t[0];
    v.vy += s->m.t[1];
    v.vz += s->m.t[2];
    cameraMovePoint(&gCameraPos, &v, c->hA);
    if (c->f6) {
        d.vx = gCameraPos.vx;
        d.vy = 0;
        d.vz = gCameraPos.vz;
        Square0(&d, &e);
        if (SquareRoot0(e.vx + e.vz) > 0x1800) {
            a = ratan2(gCameraPos.vz, gCameraPos.vx);
            gCameraPos.vx = rcos(a) * 0x1800 / 0x1000;
            gCameraPos.vz = rsin(a) * 0x1800 / 0x1000;
        }
    }
    pathAt(s->wC, t, &v);
    ApplyMatrixSV(&s->m, &v, &v);
    v.vx += s->m.t[0];
    v.vy += s->m.t[1];
    v.vz += s->m.t[2];
    cameraMovePoint(&gCameraLookAt, &v, c->hA);
    pathAt(s->w10, t, &v);
    SetGeomScreen(v.vx);
    gCameraRoll = v.vy;
    if (!c->f4 && c->bC != 0) {
        if (gCameraPos.vy > 0) {
            gCameraPos.vy = 0;
        }
    }
    secondCameraLookAt();
    if (!c->f4 && c->bC != 0) {
        q.vx = gCameraPos.vx;
        q.vy = gCameraPos.vy;
        q.vz = gCameraPos.vz;
        q.vy = 0;
        ApplyMatrixSV(&gCameraMatrixNext, &q, &q);
        q.vx += gCameraMatrixNext.t[0];
        q.vy += gCameraMatrixNext.t[1];
        q.vz += gCameraMatrixNext.t[2];
        if (q.vy < 0x100) {
            gCameraMatrixNext.t[1] += 0x100;
            gCameraMatrixNext.t[1] -= q.vy;
        }
    }
    if (gDevKeysShown != 0 && gDevMachine != 0) {
        memClear(tmp, 8);
        tmp[0] = s->w18;
        dbgPrintf(gDbgCameraFormat, tmp);
    }
    if (gAttackLoaded == 0) {
        if (s->w8 != 0) {
            memFree((void *)s->w8);
            s->w8 = 0;
        }
        if (s->wC != 0) {
            memFree((void *)s->wC);
            s->wC = 0;
        }
        if (s->w10 != 0) {
            memFree((void *)s->w10);
            s->w10 = 0;
        }
    }
}

/* Copy the shown frame aside, then clear the screen to black. */
void pictureKeep(void) {
    RECT r;
    DISPENV d;
    Dr *p;
    DR_MOVE *q;
    Tl *t;

    p = (Dr *)gPacket;
    gPacket += 0xC;
    p->n = 2;
    p->c[0] = 0xE6000000;
    p->c[1] = 0;
    AddPrim(gOt, p);
    GetDispEnv(&d);
    r = d.disp;
    q = (DR_MOVE *)gPacket;
    gPacket += 0x18;
    SetDrawMove(q, &r, 0x1C0, 0x100);
    AddPrim(gOt, q);
    p = (Dr *)gPacket;
    gPacket += 0xC;
    p->n = 2;
    p->c[0] = 0xE6000001;
    p->c[1] = 0;
    AddPrim(gOt, p);
    t = (Tl *)gPacket;
    gPacket += 0x10;
    SetTile(t);
    t->r = t->g = t->b = 0;
    t->x = 0;
    t->y = 0;
    t->w = 0x140;
    t->h = 0xE0;
    AddPrim(gOtFront + 3, t);
}

/* Draw the picture that was kept over this one, gSecondCameraFade bright. */
void pictureMix(void) {
    RECT r;
    s32 pad[10];
    s32 n, w, h, m;
    s32 i, j;

    r.x = 0x1C0;
    r.y = 0x100;
    r.w = 0x140;
    r.h = 0xE0;
    w = 0x140;
    h = 0xE0;
    m = 0xE0;
    n = 0x40;
    if (gPacket + w / n * sizeof(F4) >= gPacketEnd) {
        return;
    }
    for (i = 0; i < w / n; i++) {
        for (j = 0; j < h / m; j++) {
            s32 x, y;
            F4 *p = (F4 *)gPacket;
            gPacket = (u8 *)(p + 1);
            x = i * n;
            y = j * m;
            SetPolyFT4(p);
            SetShadeTex(p, 0);
p->r0 = *(u8 *)&gSecondCameraFade;
p->g0 = *(u8 *)&gSecondCameraFade;
p->b0 = *(u8 *)&gSecondCameraFade;
p->code |= 2;
            p->u0 = (r.x + x) & 0x3F;
            p->v0 = r.y + y;
            p->u1 = ((r.x + x) & 0x3F) + n;
            p->v1 = r.y + y;
            p->u2 = (r.x + x) & 0x3F;
            p->v2 = r.y + y + m;
            p->u3 = ((r.x + x) & 0x3F) + n;
            p->v3 = r.y + y + m;
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + n;
            p->y1 = y;
            p->x2 = x;
            p->y2 = y + m;
            p->x3 = x + n;
            p->y3 = y + m;
            p->tpage = (u16)GetTPage(2, 1, r.x + x, r.y);
            AddPrim(gOt, p);
        }
    }
}

#define BEGIN_FRAME \
    gFrames = 0; \
    gOtBefore = gOt; \
    gOtFrontBefore = gOtFront; \
    gMixBuffer = &gMixBuffers[gTestBuffer]; \
    gOtFront = gOt = gMixBuffer->ot; \
    dbgSetOt(&gMixBuffer->ot[2]); \
    ClearOTagR(gOt, 0x1000)

#define RUN_FRAME \
    charsUpdate(); \
    if (gTaskMemory != 0) { \
        e = (Ev *)(gTaskMemory + 1); \
        while (e->next != 0) { \
            nx = (Ev *)(e->next * 4 + (s32)gTaskMemory); \
            if (e->used) { \
                e->fn_h7C64(e->data); \
            } \
            e = nx; \
        } \
    } \
    charsDrawOnScreen(); \
    t = (Tl *)gPacket; \
    gPacket = (u8 *)(t + 1); \
    SetTile(t); \
    SetSemiTrans(t, 1); \
    t->r = t->g = t->b = gMainCameraFade; \
    t->x = 0; \
    t->y = 0; \
    t->w = 0x140; \
    t->h = 0xE0; \
    AddPrim(gOt + 2, t); \
    packetAddCopy(gOt + 2, gPictureTPage); \
    pictureMix(); \
    ot = gOt; \
    if (*(u32 *)&gCoverColor & 0xFFFFFF) { \
        screenCover((u32 *)&gCoverColor, gCoverBlend, ot); \
    } \
    DrawOTag(gOt + 0xFFF)

#define END_FRAME \
    gFrames = save; \
    gOt = gOtBefore; \
    gOtFront = gOtFrontBefore

void programFrame(void) {
    s32 save = gFrames;
    Sc *a = gSecondCamera;
    Sc *p, *x;
    u32 *ot;
    Ev *e, *nx;
    Tl *t;

    if (a != 0) {
        p = gCameraTasks;
        if (p != 0 && p != a) {
            x = a;
            while (p != 0) {
                if (p == x) {
                    goto found;
                }
                p = p->next;
            }
        }
        gSecondCamera = 0;
        BEGIN_FRAME;
        RUN_FRAME;
        END_FRAME;
        updateActors();
        charsUpdate();
        charsDrawOnScreen();
        return;
found:
        BEGIN_FRAME;
        updateActors();
        RUN_FRAME;
        END_FRAME;
        secondCameraUpdate(gSecondCamera);
        updateActors();
        charsUpdate();
        charsDrawOnScreen();
        pictureKeep();
    } else {
        updateActors();
        charsUpdate();
        charsDrawOnScreen();
        {
        u32 *o2 = gOt;
        if (*(u32 *)&gCoverColor & 0xFFFFFF) {
            screenCover((u32 *)&gCoverColor, gCoverBlend, o2);
        }
        }
    }
}

void programEnd(void) {
    s32 temp_a0;
    s32 var_s0;
    Actor *temp_v1;
    BattleChar *temp_v0;

    var_s0 = 0;
loop_1:
    temp_a0 = var_s0;
    var_s0 += 1;
    temp_v0 = lookupChar(temp_a0);
    if (temp_v0 != NULL) {
        temp_v1 = temp_v0->actor;
        temp_v1->flags = (u16) (temp_v1->flags & 0xFFFE);
        goto loop_1;
    }
    toolsRemoveCommands(gEffectCommands);
    if (gMixBuffers != 0) {
        memFree(gMixBuffers);
        gMixBuffers = 0;
    }
    gPauseAllowed = 1;
    gTimeShifterNow = gTimeShifterBefore;
}

#define gte_ldv0_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }

#define gte_stsxy_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stszotz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

/* Draw one textured triangle or quad twice: additive first, then a subtractive copy with its own clut. */
void particleDrawTwice(Obj *obj) {
    s32 flag, otz;
    Def *def;
    u32 *ot;

    if ((u8)particleSetGte((Particle *)obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        Ft4 *p, *q;

        p = (Ft4 *)gPacket;
        gPacket += sizeof(Ft4);
        if (gPacketEnd < gPacket) {
            gPacket = (u8 *)p;
            return;
        }
        p->col = obj->col;
        SetPolyFT4(p);
        SetSemiTrans(p, 1);
        SetShadeTex(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->u3 = def->uv[6];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->v3 = def->uv[7];
        gte_ldv3_t(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt();
        gte_stsxy3_t(&p->x0, &p->x1, &p->x2);
        gte_ldv0_t(&def->v[3]);
        gte_rtps();
        gte_stsxy_t(&p->x3);
        gte_stflg_t(&flag);
        if (flag < 0) {
            gPacket -= sizeof(Ft4);
            return;
        }
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_stszotz_t(&otz);
        otz >>= gOtShift;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag *)p)->addr = ((Tag *)&gOt[otz])->addr;
        ((Tag *)&gOt[otz])->addr = (u32)p;
        q = (Ft4 *)gPacket;
        gPacket += sizeof(Ft4);
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim(&gOt[otz], q);
    } else {
        Ft3 *p, *q;

        p = (Ft3 *)gPacket;
        gPacket += sizeof(Ft3);
        if (gPacketEnd < gPacket) {
            gPacket = (u8 *)p;
            return;
        }
        p->col = obj->col;
        SetPolyFT3(p);
        SetSemiTrans(p, 1);
        SetShadeTex(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_ldv3_t(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt();
        gte_stsxy3_t(&p->x0, &p->x1, &p->x2);
        gte_stflg_t(&flag);
        if (flag < 0) {
            gPacket -= sizeof(Ft3);
            return;
        }
        gte_stszotz_t(&otz);
        otz >>= gOtShift;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag *)p)->addr = ((Tag *)&gOt[otz])->addr;
        ((Tag *)&gOt[otz])->addr = (u32)p;
        q = (Ft3 *)gPacket;
        gPacket += sizeof(Ft3);
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim(&gOt[otz], q);
    }
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void dissolveDraw(Actor *o, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx) {
    SVECTOR buf[32];
    MATRIX m; /* not used in this version */
    VECTOR d, c, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    SVECTOR *pts;
    s32 cnt;
    u8 cr, cg, cb;
    u32 *p;
    u32 j;
    u8 semi;
    s32 n, r, k;
    u8 part;
    SVECTOR *v0, *v1, *v2, *v3, *t;
    Gt *pk;
    s32 l;
    F4_2 *pf;
    T3 *q3;
    T4 *q4;

    pts = memAlloc(gMostVerts * 8, 1, 1);
    o->flags |= 1;
    actorTransformVerts(o, &gVertBuffer);
    d.vx = o->pos.vx >> 12;
    d.vy = o->pos.vy >> 12;
    d.vz = o->pos.vz >> 12;
    c.vx = d.vx;
    c.vy = d.vy;
    c.vz = d.vz;
    c.vy += yofs;
    c.vx += dx;
    c.vz += dz;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    cnt = 0;
    num = *o->model->meshes;
    cr = o->color.r;
    cg = o->color.g;
    cb = o->color.b;
    i = 0;
    if (num > 0) {
        do {
            semi = o->colors[i].cd & 2;
            tp = o->tpage;
            tp |= (o->colors[i].cd & 0xC) << 3;
            cl = o->clut;
            actorMeshPrims(o, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (T3 *)*p++;
                    if (!(o->colors[i].cd & 1)) {
                        while (--n != -1) {
                            pk = (void *)gPacket;
                            gPacket += 0x28;
                            SetPolyGT3(pk);
                            if (q3->i0 >= 0) {
                                v0 = &gVertBuffer[(q3->i0 >> 1) / 8];
                            } else {
                                v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q3->i1 >= 0) {
                                v1 = &gVertBuffer[(q3->i1 >> 1) / 8];
                            } else {
                                v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q3->i2 >= 0) {
                                v2 = &gVertBuffer[q3->i2 / 8];
                            } else {
                                v2 = &buf[(r + q3->i2 / 8) & 0x1F];
                            }
                            r += 2;
                            r &= 0x1F;
                            gte_ldv3_t(v0, v1, v2);
                            gte_rtpt();
                            gte_stflg_t(&flg);
                            gte_nclip();
                            gte_stopz_t(&opz);
                            (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                            (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                            (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                            (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                            (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                            (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                            (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                            (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                            (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                            if (opz > 0 && flg >= 0) {
                                gte_stsxy3_t(&pk->x0, &pk->x1, &pk->x2);
                                gte_stszotz_t(&otz);
                                otz >>= gDepthShift;
                                d.vx = v0->vx - c.vx;
                                d.vy = v0->vy - c.vy;
                                d.vz = v0->vz - c.vz;
                                Square0(&d, &d);
                                k = SquareRoot0(d.vx + d.vy + d.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    pk->r0 = k * cr / range;
                                    pk->g0 = k * cg / range;
                                    pk->b0 = k * cb / range;
                                    part = 1;
                                } else {
                                    pk->r0 = cr;
                                    pk->g0 = cg;
                                    pk->b0 = cb;
                                }
                                d.vx = v1->vx - c.vx;
                                d.vy = v1->vy - c.vy;
                                d.vz = v1->vz - c.vz;
                                Square0(&d, &d);
                                k = SquareRoot0(d.vx + d.vy + d.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    pk->r1 = k * cr / range;
                                    pk->g1 = k * cg / range;
                                    pk->b1 = k * cb / range;
                                    part = 1;
                                } else {
                                    pk->r1 = cr;
                                    pk->g1 = cg;
                                    pk->b1 = cb;
                                }
                                d.vx = v2->vx - c.vx;
                                d.vy = v2->vy - c.vy;
                                d.vz = v2->vz - c.vz;
                                Square0(&d, &d);
                                k = SquareRoot0(d.vx + d.vy + d.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    pk->r2 = k * cr / range;
                                    pk->g2 = k * cg / range;
                                    pk->b2 = k * cb / range;
                                    part = 1;
                                } else {
                                    pk->r2 = cr;
                                    pk->g2 = cg;
                                    pk->b2 = cb;
                                }
                                pk->u0 = q3->u0;
                                pk->u1 = q3->u1;
                                pk->u2 = q3->u2;
                                pk->v0 = q3->v0;
                                pk->v1 = q3->v1;
                                pk->v2 = q3->v2;
                                pk->tpage = tp;
                                pk->clut = cl;
                                if (q3->i0 & 1) {
                                    pk->clut = cl + 0x40;
                                }
                                if (q3->i1 & 1) {
                                    pk->tpage++;
                                }
                                pk->tpage = (pk->tpage & 0xFF9F) | 0x20;
                                if (pk->r0 != 0 || pk->r1 != 0 || pk->r2 != 0) {
                                    if (part == 0) {
                                        if (semi != 0) {
                                            SetSemiTrans(pk, 1);
                                        }
                                        AddPrim(&gOt[otz], pk);
                                    } else {
                                        SetSemiTrans(pk, 1);
                                        AddPrim(&gOt[otz], pk);
                                        if (pk->r0 < 0x30) {
                                            t = &pts[cnt];
                                            t->vx = 0;
                                            t->vy = 0;
                                            t->vz = 0;
                                            t->vx += v0->vx;
                                            t->vy += v0->vy;
                                            t->vz += v0->vz;
                                            t->vx += v1->vx;
                                            t->vy += v1->vy;
                                            t->vz += v1->vz;
                                            t->vx += v2->vx;
                                            t->vy += v2->vy;
                                            t->vz += v2->vz;
                                            cnt++;
                                            t->vx /= 3;
                                            t->vy /= 3;
                                            t->vz /= 3;
                                        }
                                    }
                                }
                            }
                            q3++;
                        }
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (T4 *)*p++;
                    if (!(o->colors[i].cd & 1)) {
                        while (--n != -1) {
                            pf = (void *)gPacket;
                            gPacket += 0x14;
                            SetPolyF3(pf);
                            SetSemiTrans(pf, 0);
                            SetShadeTex(pf, 1);
                            if (q4->i0 >= 0) {
                                v0 = &gVertBuffer[q4->i0 / 8];
                            } else {
                                v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i1 >= 0) {
                                v1 = &gVertBuffer[q4->i1 / 8];
                            } else {
                                v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i2 >= 0) {
                                v2 = &gVertBuffer[q4->i2 / 8];
                            } else {
                                v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                            }
                            r += 2;
                            r &= 0x1F;
                            gte_ldv3_t(v0, v1, v2);
                            gte_rtpt();
                            gte_stflg_t(&flg);
                            gte_nclip();
                            gte_stopz_t(&opz);
                            (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                            (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                            (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                            (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                            (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                            (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                            (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                            (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                            (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                            if (opz > 0 && flg >= 0) {
                                gte_stsxy3_t(&pf->x0, &pf->x1, &pf->x2);
                                gte_stszotz_t(&otz);
                                otz >>= gDepthShift;
                                AddPrim(&gOt[otz], pf);
                            }
                            q4++;
                        }
                    }
                    break;
                case 0x28: /* flat quads */
                    p++;
                    q4 = (T4 *)*p++;
                    if (!(o->colors[i].cd & 1)) {
                        while (--n != -1) {
                            if (q4->i0 >= 0) {
                                v0 = &gVertBuffer[q4->i0 / 8];
                            } else {
                                v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i1 >= 0) {
                                v1 = &gVertBuffer[q4->i1 / 8];
                            } else {
                                v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i2 >= 0) {
                                v2 = &gVertBuffer[q4->i2 / 8];
                            } else {
                                v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i3 >= 0) {
                                v3 = &gVertBuffer[q4->i3 / 8];
                            } else {
                                v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            pf = (void *)gPacket;
                            gPacket += 0x18;
                            SetPolyF4(pf);
                            SetSemiTrans(pf, 0);
                            SetShadeTex(pf, 1);
                            gte_ldv3_t(v0, v1, v2);
                            gte_rtpt();
                            gte_stflg_t(&flg);
                            gte_nclip();
                            gte_stopz_t(&opz);
                            gte_stsxy3_t(&pf->x0, &pf->x1, &pf->x2);
                            gte_ldv0_t(v3);
                            gte_rtps();
                            gte_nclip();
                            gte_stopz_t(&opz2);
                            gte_stsxy_t(&pf->x3);
                            (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                            (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                            (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                            (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                            (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                            (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                            (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                            (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                            (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                            (buf + ((r - 1) & 0x1F))->vx = v3->vx;
                            (buf + ((r - 1) & 0x1F))->vy = v3->vy;
                            (buf + ((r - 1) & 0x1F))->vz = v3->vz;
                            if ((opz > 0 || opz2 <= 0) && flg >= 0) {
                                gte_avsz4();
                                gte_stszotz_t(&otz);
                                otz >>= gDepthShift;
                                AddPrim(&gOt[otz], pf);
                            }
                            q4++;
                        }
                    }
                    break;
                case 0x2C: /* textured quads */
                    {
                        T5 *q5;
                        p++;
                        q5 = (T5 *)*p++;
                        if (!(o->colors[i].cd & 1)) {
                            while (--n != -1) {
                                if (q5->i0 >= 0) {
                                    v0 = &gVertBuffer[(q5->i0 >> 1) / 8];
                                } else {
                                    v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (q5->i1 >= 0) {
                                    v1 = &gVertBuffer[(q5->i1 >> 1) / 8];
                                } else {
                                    v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (q5->i2 >= 0) {
                                    v2 = &gVertBuffer[q5->i2 / 8];
                                } else {
                                    v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (q5->i3 >= 0) {
                                    v3 = &gVertBuffer[q5->i3 / 8];
                                } else {
                                    v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                pk = (void *)gPacket;
                                gPacket += 0x34;
                                SetPolyGT4(pk);
                                gte_ldv3_t(v0, v1, v2);
                                gte_rtpt();
                                gte_stflg_t(&flg);
                                gte_nclip();
                                gte_stopz_t(&opz);
                                gte_stsxy3_t(&pk->x0, &pk->x1, &pk->x2);
                                gte_ldv0_t(v3);
                                gte_rtps();
                                gte_nclip();
                                gte_stopz_t(&opz2);
                                gte_stsxy_t(&pk->x3);
                                (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                                (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                                (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                                (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                                (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                                (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                                (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                                (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                                (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                                (buf + ((r - 1) & 0x1F))->vx = v3->vx;
                                (buf + ((r - 1) & 0x1F))->vy = v3->vy;
                                (buf + ((r - 1) & 0x1F))->vz = v3->vz;
                                if ((opz > 0 || opz2 <= 0) && flg >= 0) {
                                    gte_avsz4();
                                    gte_stszotz_t(&otz);
                                    otz >>= gDepthShift;
                                    d2.vx = v0->vx - c.vx;
                                    d2.vy = v0->vy - c.vy;
                                    d2.vz = v0->vz - c.vz;
                                    Square0(&d2, &d2);
                                    k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        pk->r0 = k * cr / range;
                                        pk->g0 = k * cg / range;
                                        pk->b0 = k * cb / range;
                                        part = 1;
                                    } else {
                                        pk->r0 = cr;
                                        pk->g0 = cg;
                                        pk->b0 = cb;
                                    }
                                    d2.vx = v1->vx - c.vx;
                                    d2.vy = v1->vy - c.vy;
                                    d2.vz = v1->vz - c.vz;
                                    Square0(&d2, &d2);
                                    k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        pk->r1 = k * cr / range;
                                        pk->g1 = k * cg / range;
                                        pk->b1 = k * cb / range;
                                        part = 1;
                                    } else {
                                        pk->r1 = cr;
                                        pk->g1 = cg;
                                        pk->b1 = cb;
                                    }
                                    d2.vx = v2->vx - c.vx;
                                    d2.vy = v2->vy - c.vy;
                                    d2.vz = v2->vz - c.vz;
                                    Square0(&d2, &d2);
                                    k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        pk->r2 = k * cr / range;
                                        pk->g2 = k * cg / range;
                                        pk->b2 = k * cb / range;
                                        part = 1;
                                    } else {
                                        pk->r2 = cr;
                                        pk->g2 = cg;
                                        pk->b2 = cb;
                                    }
                                    d2.vx = v3->vx - c.vx;
                                    d2.vy = v3->vy - c.vy;
                                    d2.vz = v3->vz - c.vz;
                                    Square0(&d2, &d2);
                                    k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        pk->r3 = k * cr / range;
                                        pk->g3 = k * cg / range;
                                        pk->b3 = k * cb / range;
                                        part = 1;
                                    } else {
                                        pk->r3 = cr;
                                        pk->g3 = cg;
                                        pk->b3 = cb;
                                    }
                                    pk->u0 = q5->u0;
                                    pk->u1 = q5->u1;
                                    pk->u2 = q5->u2;
                                    pk->u3 = q5->u3;
                                    pk->v0 = q5->v0;
                                    pk->v1 = q5->v1;
                                    pk->v2 = q5->v2;
                                    pk->v3 = q5->v3;
                                    pk->tpage = tp;
                                    pk->clut = cl;
                                    if (q5->i0 & 1) {
                                        pk->clut = cl + 0x40;
                                    }
                                    if (q5->i1 & 1) {
                                        pk->tpage++;
                                    }
                                    pk->tpage = (pk->tpage & 0xFF9F) | 0x20;
                                    if (pk->r0 != 0 || pk->r1 != 0 || pk->r2 != 0 || pk->r3 != 0) {
                                        if (part == 0) {
                                            if (semi != 0) {
                                                SetSemiTrans(pk, 1);
                                            }
                                            AddPrim(&gOt[otz], pk);
                                        } else {
                                            SetSemiTrans(pk, 1);
                                            AddPrim(&gOt[otz], pk);
                                            if (pk->r0 < 0x30) {
                                                t = &pts[cnt];
                                                t->vx = 0;
                                                t->vy = 0;
                                                t->vz = 0;
                                                t->vx += v0->vx;
                                                t->vy += v0->vy;
                                                t->vz += v0->vz;
                                                t->vx += v1->vx;
                                                t->vy += v1->vy;
                                                t->vz += v1->vz;
                                                t->vx += v2->vx;
                                                t->vy += v2->vy;
                                                t->vz += v2->vz;
                                                t->vx += v3->vx;
                                                t->vy += v3->vy;
                                                t->vz += v3->vz;
                                                cnt++;
                                                t->vx /= 4;
                                                t->vy /= 4;
                                                t->vz /= 4;
                                            }
                                        }
                                    }
                                }
                                q5++;
                            }
                        }
                    }
                    break;
                }
            }
            i++;
        } while (i < num);
    }
    if (gDissolveGen != 0) {
        for (l = 0; l != rate * gFrames; l++) {
            k = rand() % cnt;
            if (cnt != 0) {
                VECTOR *e;
                t = &pts[k];
                e = particleMakeAll((s32)gDissolveGen);
                if (e != 0) {
                    e->vx = t->vx << 16;
                    e->vy = t->vy << 16;
                    e->vz = t->vz << 16;
                }
                if (gDissolveGen2 != 0) {
                    if (rand() % (odds + 1) == 0) {
                        e = particleMakeAll((s32)gDissolveGen2);
                        if (e != 0) {
                            e->vx = t->vx << 16;
                            e->vy = t->vy << 16;
                            e->vz = t->vz << 16;
                        }
                    }
                }
            }
        }
    }
    memFree(pts);
}
