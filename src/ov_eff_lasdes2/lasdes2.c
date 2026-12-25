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
    s16 time;
    u16 duration;
    union { s32 camera; struct { s16 travel, range; } edge; } u;
    s16 yofs, rate;         /* 0x08 */
    BattleChar *target;   /* 0x0C */
    s16 odds, dz, dx;   /* 0x10 */
} CameraFadeOut;
typedef struct {
    s32 flags;
    s16 time, duration;
    CVECTOR from;
    CVECTOR to;
} CoverFade;
typedef struct {
    u32 follow : 1;
    u32 mode : 3;
    u32 free : 1;
    u32 sized : 1;
    u32 near : 1;
    u32 rest : 25;
    s16 length, curve, timing, speed;
    u8 who, part, who2, part2;   /* 0x0C */
    s32 count;            /* 0x10 */
    s16 points[4];        /* 0x14 */
} CameraMove;
typedef struct CameraTask {
    struct CameraTask *next;
    CameraMove *script;
    s32 eye, at, lens;     /* 0x08 */
    s16 time, pad16;       /* 0x14 */
    s32 name;             /* 0x18 */
    MATRIX m;
} CameraTask;
typedef struct {
    s16 t, max;
    CameraTask *camera;
} CameraFadeIn;
typedef struct {
    s16 time, duration, travel, range, yofs, rate;
    BattleChar *target;   /* 0x0C */
    s16 odds, dz, dx;   /* 0x10 */
} Dissolve;
typedef struct {
    s16 x, y;
} Point;
typedef struct {
    u8 pad0[0x3];
    u8 n;
    u32 c[2];
} MaskPacket;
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
} TileFT4;
typedef struct {
    u8 pad0[0x70];
    u32 ot[0x1000];
    u8 pad4070[0x20];
} MixBuffer;
typedef struct {
    u32 next : 16;
    u32 prev : 15;
    u32 used : 1;
    u32 func;
    void (*draw)(void *);
    u8 data[4];
} TaskHead;
typedef struct {
    SVECTOR v[4];
    u8 uv[8];
    u16 tpage, clut, clut2;
    u8 quad;
} ShardShape;
typedef struct {
    u8 pad0[0x1C];
    ShardShape *def;
    u8 pad20[0x54];
    u32 col;
    u8 pad78[0x6];
    s16 zofs;
} ShardParticle;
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
} PolyFT3;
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
} PolyFT4;
typedef struct {
    u8 u0, v0, u1, v1, u2, v2;
    s16 i2, i0, i1;
} FaceT3;
typedef struct {
    u32 c;
    s16 i0, i1, i2, i3;
} FaceF4;
typedef struct {
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
    s16 i0, i1, i2, i3;
} FaceT4;

void ClearImage(RECT *, s32, s32, s32);
void ClearOTagR(u32 *, s32);
extern CameraTask *gCameraTasks;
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
void fighterDraw(Actor *actor, u32 *ot);
extern u8 gDbgCameraFormat[];
extern CameraTask *gSecondCamera;
extern u8 gMainCameraFade;
extern s32 gSecondCameraFade;
extern RECT gPictureRects[];
extern ParticleGen *gDissolveGen; /* particles for where the character dissolves */
extern ParticleGen *gDissolveGen2;
extern u8 gEffectCommands[];
extern MixBuffer *gMixBuffer;
extern u32 *gOtBefore;
extern u32 *gOtFrontBefore;
extern CVECTOR gCoverColor;
extern u8 gCoverBlend;
extern MixBuffer *gMixBuffers;
extern u8 gTimeShifterBefore;
extern u8 gPaletteBefore[];
extern u16 gPaletteNow[];
void DrawOTag(u32 *);
void ScaleMatrix(MATRIX *, VECTOR *);
void SetPolyFT3(void *);
void SetTile(TILE *);
void songChangeInPieces(s32);
void effectLasdes2End(void);
s32 songChangeInPiecesStep(void);
void SetGeomScreen(s32);
s32 curveTime(s32, s32);
void pathAt(s32, u16, SVECTOR *);
void dbgSetOt(u32 *);
s32 cameraScriptStart(s32, s32);
void cameraMakePaths(void *, s32 *, s32 *, s32 *, s32, s32, s32);
Actor *charPlaceBetween(MATRIX *, s32, s32, s32, s32, s32);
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
void secondCameraUpdate(CameraTask *);
void programFrame(void);

void songChangeTask(s32 task);
void coverColorTask(CoverFade *t);
CoverFade *coverColorFade(s32 r, s32 g, s32 b, s32 blend, s32 frames);
void commandOverFlashMask(s32 r, s32 g, s32 b, s32 blend, s32 frames);
void paletteFadeTask(s16 *obj);
void secondCameraFadeInTask(CameraFadeIn *fade);
void secondCameraFadeOutTask(CameraFadeOut *fade);
void mainCameraFadeOutTask(CameraFadeOut *fade);
void dissolveTask(Dissolve *dissolve);
void programStart(void);
void charsUpdate(void);
s32 pathCountPoints(CameraMove *path);
void secondCameraLookAt(void);
void pictureKeep(void);
void pictureMix(void);
void programEnd(void);
void particleDrawTwice(ShardParticle *obj);
void dissolveDraw(Actor *actor, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_FOG_KID:
        actorSetDraw((s32)resourceData(fileFindResource(0x14, 0, gEffectFile->flags & 0x3F)), (s32 *)fighterDraw);
        break;
    case EFC_FOG_OFF_KID:
        actorResetDraw((s32)resourceData(fileFindResource(0x14, 0, gEffectFile->flags & 0x3F)));
        break;
    case EFC_OVER_FLASH_MASK:
        commandOverFlashMask(msg->b[9], msg->b[10], msg->b[11], msg->b[8], msg->h[2]);
        break;
    case EFC_EYE_CON: {
            RECT r = gPictureRects[msg->h[4]];
            DR_MOVE *move = (DR_MOVE *)gPacket;
            gPacket = (u8 *)move + 0x18;
            SetDrawMove(move, &r, 0x3C4, 0x32);
            AddPrim(gOtFront, move);
            break;
        }
    case EFC_BOSS_HYOUJI:
        lookupTarget(0)->actor->flags &= ~0x800;
        break;
    case EFC_ENVMAP_FADEOUT: {
            CameraFadeOut *t = taskAllocMust(4, paletteFadeTask);
            t->time = 0;
            t->duration = msg->h[2];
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
        actorClearMeshFlags(lookupTarget(0)->actor, msg->h[4], 1);
        break;
    case EFC_HIDE_ENVELOP:
        actorSetMeshFlags(lookupTarget(0)->actor, msg->h[4], 1);
        break;
    case EFC_OVER_OUT2: {
            CameraFadeOut *t = taskAllocMust(4, mainCameraFadeOutTask);
            t->time = 0;
            t->duration = msg->h[2];
            mainCameraFadeOutTask(t);
            break;
        }
    case EFC_OVER_OUT: {
            CameraFadeOut *t = taskAllocMust(4, secondCameraFadeOutTask);
            t->time = 0;
            t->duration = msg->h[2];
            secondCameraFadeOutTask(t);
            break;
        }
    case EFC_OVER_RAP: {
            Resource *res = resourceFind(0xC, msg->w[2]);
            if (res != 0) {
                s32 camera = cameraScriptStart((s32)resourceData(res), res->name);
                if (camera != 0) {
                    RECT r;
                    CameraFadeOut *t;
                    r.x = 0x1C0;
                    r.y = 0x100;
                    r.w = 0x140;
                    r.h = 0xE0;
                    ClearImage(&r, 0, 0, 0);
                    taskEndAllOf(secondCameraFadeInTask);
                    t = taskAllocMust(8, secondCameraFadeInTask);
                    t->time = 0;
                    t->duration = msg->h[2];
                    gSecondCameraFade = 0;
                    t->u.camera = camera;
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
        songChangeInPieces(msg->h[4]);
        while (songChangeInPiecesStep() == 0);
    case EFC_MUSIC_START:
        effectLasdes2End();
        if (gMixBuffers == 0) {
            gMixBuffers = memAlloc(0x8120, 1, 1);
        }
        break;
    case EFC_TARGET_CRASH: {
            BattleChar *who = lookupTarget(0);
            CameraFadeOut *t = taskAllocMust(0x18, dissolveTask);
            t->time = 0;
            t->duration = msg->h[2];
            t->target = who;
            t->u.edge.travel = msg->h[4];
            t->u.edge.range = msg->h[5];
            t->yofs = msg->h[6];
            t->rate = msg->b[14];
            t->odds = msg->b[15];
            t->dz = msg->h[8];
            t->dx = msg->h[9];
            break;
        }
    case 0x59: {
            BattleChar *who = lookupTarget(msg->h[5]);
            if (who != 0) {
                Actor *actor = who->actor;
                actor->loop = msg->h[6];
                actor->scriptSpeed = msg->h[7] + 0x40;
                actorStartMotion(who->actor, msg->h[4], 0x20);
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
        ret = effectCommand(2, (EffectMsg *)msg);
        break;
    default:
        ret = effectCommand(mode, (EffectMsg *)msg);
        break;
    }
    return ret;
}

/* Task: change the song piece by piece until it is done. */
void songChangeTask(s32 task) {
    if (songChangeInPiecesStep() != 0) {
        taskFree((void *)task);
    }
}

/* Blend the screen colour from a to b over h6 ticks. */
void coverColorTask(CoverFade *t) {
    CVECTOR color;

    if (gFrames != 0) {
        if (t->duration != 0) {
            color.r = t->from.r + (t->to.r - t->from.r) * t->time / t->duration;
            color.g = t->from.g + (t->to.g - t->from.g) * t->time / t->duration;
            color.b = t->from.b + (t->to.b - t->from.b) * t->time / t->duration;
        }
        t->time += gFrames;
        if (t->duration < t->time) {
            color = t->to;
            taskFree(t);
        }
        gCoverColor = color;
    }
}

/* Start a fade of the color that covers the screen. */
CoverFade *coverColorFade(s32 r, s32 g, s32 b, s32 blend, s32 frames) {
    CoverFade *fade = taskAllocMust(0x10, coverColorTask);
    fade->time = 0;
    fade->to.r = r;
    fade->to.g = g;
    fade->to.b = b;
    fade->duration = frames;
}

/* Command OVER_FLASH_MASK: fade the color that covers the screen to another one. A fade that this command started
 * before ends; nothing happens if the color is already there. */
void commandOverFlashMask(s32 r, s32 g, s32 b, s32 blend, s32 frames) {
    CoverFade *fade = NULL;
again:
    while ((fade = taskFindNext(fade, coverColorTask)) != NULL) {
        if (fade->flags & 1) {
            taskFree(fade);
            goto again;
        }
    }
    if (gCoverColor.r == r && gCoverColor.g == g && gCoverColor.b == b &&
        (gCoverBlend == blend || blend == -1)) {
        return;
    }
    fade = coverColorFade(r, g, b, blend, frames);
    fade->flags |= 1;
    fade->from = gCoverColor;
    if (blend != -1) {
        gCoverBlend = blend;
    }
    coverColorTask(fade);
}

#define gte_lddp_t(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")

#define gte_ldlvl_t(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")

#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")

#define gte_stlvl_t(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")

/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void paletteFadeTask(s16 *obj) {
    s32 parts[3];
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
        parts[0] = *src & 0x1F;
        parts[1] = *src & 0x3E0;
        parts[2] = *src & 0x7C00;
        gte_ldlvl_t(parts);
        gte_gpf12();
        gte_stlvl_t(parts);
        i++;
        src++;
        *dst++ = ((u16)parts[0] & 0x1F) | ((u16)parts[1] & 0x3E0) | ((u16)parts[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, gPaletteNow);
}

/* Mix in the picture of a second camera script. */
void secondCameraFadeInTask(CameraFadeIn *fade) {
    gSecondCamera = fade->camera;
    fade->t += gFrames;
    if (fade->t > fade->max) {
        gSecondCameraFade = 0x80;
        taskFree(fade);
    } else {
        gSecondCameraFade = (fade->t << 7) / fade->max;
    }
}

/* Fade the second camera's picture out, then end its script. */
void secondCameraFadeOutTask(CameraFadeOut *fade) {
    fade->time += gFrames;
    if (fade->time > (s16)fade->duration) {
        gSecondCameraFade = 0;
        taskFree(fade);
        cameraScriptEndByName(gSecondCamera->name);
    } else {
        gSecondCameraFade = 0x80 - (fade->time << 7) / (s16)fade->duration;
    }
}

/* Fade the main camera's picture out, then end its script: the second camera is left. */
void mainCameraFadeOutTask(CameraFadeOut *fade) {
    fade->time += gFrames;
    if (fade->time > (s16)fade->duration) {
        *(s32 *)&gMainCameraFade = 0xFF;
        taskFree(fade);
        if (gSecondCamera != 0 && gCameraTasks != gSecondCamera) {
            cameraScriptEndByName(gCameraTasks->name);
        }
    } else {
        *(s32 *)&gMainCameraFade = (fade->time * 255) / (s16)fade->duration;
    }
}

/* Dissolve a model over time. */
void dissolveTask(Dissolve *dissolve) {
    Actor *actor = dissolve->target->actor;
    s32 n;

    actor->flags |= 0x800;
    dissolve->time += gFrames;
    if (dissolve->duration < dissolve->time) {
        taskFree(dissolve);
    } else {
        n = dissolve->travel * dissolve->time / dissolve->duration;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        dissolveDraw(actor, n + dissolve->range, dissolve->range, dissolve->yofs, dissolve->rate, dissolve->odds, dissolve->dz, dissolve->dx);
    }
    if (gDissolveGen != 0) {
        gDissolveGen->time += gFrames;
    }
    if (gDissolveGen2 != 0) {
        gDissolveGen2->time += gFrames;
    }
}

/* Start: hide everybody, keep the palette that the end puts back and get memory for the mixed pictures. No pause. */
void programStart(void) {
    RECT rect;
    RECT unused;
    s32 i = 0;
    Resource *res;
    BattleChar *who;

    while ((who = lookupChar(i++)) != 0) {
        who->actor->flags |= 1;
    }
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    res = resourceFind(0xA, 0x3065696B);
    if (res != 0) {
        gDissolveGen = resourceData(res);
    }
    res = resourceFind(0xA, 0x3165696B);
    if (res != 0) {
        gDissolveGen2 = resourceData(res);
    }
    lookupTarget(0)->actor->signal = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage(&rect, gPaletteBefore);
    gMixBuffers = memAlloc(0x8120, 1, 1);
    gTimeShifterBefore = gTimeShifterNow;
    gPauseAllowed = 0;
    gTimeShifterNow = 0;
}

/* Motions and matrices of all characters. */
void charsUpdate(void) {
    BattleChar *who;
    Actor *actor;
    s32 i;

    i = 0;
    while ((who = lookupChar(i++)) != 0) {
        if (!(who->actor->flags & 0x800) && ((who->flags >> 1) & 1)) {
            actorUpdateMotion(who->actor);
        }
    }
    i = 0;
    while ((who = lookupChar(i++)) != 0) {
        if (!(who->actor->flags & 0x800) && ((who->flags >> 1) & 1)) {
            actorBoneMatrices(who->actor);
        }
    }
    i = 0;
    while ((who = lookupChar(i++)) != 0) {
        if (!(who->actor->flags & 0x800) && ((who->flags >> 1) & 1)) {
            actorWorldMatrices(who->actor);
        }
    }
    actor = gActorMadeLast;
    if (actor != 0) {
        scriptRun(actor);
        actorSetMotionSpeed(gActorMadeLast, (u16)gFrames * (u16)gActorMadeLast->scriptSpeed);
        if (!(actor->flags & 1)) {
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
    MATRIX matrix;
    s32 pad[4];
    SVECTOR v[3];
    s32 pad2[18];
    Point sxy[3];
    s32 pad3[8];
    s32 flg;
    s32 i, j, k;
    s16 cnt;
    BattleChar *who;
    Actor *actor;

    i = 0;
    cnt = 0;
    while ((who = lookupChar(i++)) != 0) {
        if (!((who->flags >> 1) & 1)) continue;
        actor = who->actor;
        if (actor->flags & 0x800) continue;
        gNoRotation.t[0] = actor->bones->local.t[0];
        gNoRotation.t[1] = 0;
        gNoRotation.t[2] = actor->bones->local.t[2];
        RotMatrix(&actor->rot, &matrix);
        matrix.t[0] = actor->pos.vx >> 12;
        matrix.t[1] = actor->pos.vy >> 12;
        matrix.t[2] = actor->pos.vz >> 12;
        CompMatrix(&matrix, &gNoRotation, &matrix);
        CompMatrix(gActorCamera, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        for (j = 0; j != 4; j++) {
            switch (j) {
            case 0:
                v[0].vx = actor->max.vx;
                v[0].vy = 0;
                v[0].vz = actor->min.vz;
                v[1].vx = actor->min.vx;
                v[1].vy = 0;
                v[1].vz = actor->min.vz;
                v[2].vx = actor->max.vx;
                v[2].vy = 0;
                v[2].vz = actor->max.vz;
                break;
            case 1:
                v[0].vx = actor->min.vx;
                v[0].vy = 0;
                v[0].vz = actor->max.vz;
                v[1].vx = actor->max.vx;
                v[1].vy = actor->min.vy;
                v[1].vz = actor->max.vz;
                v[2].vx = actor->min.vx;
                v[2].vy = actor->min.vy;
                v[2].vz = actor->max.vz;
                break;
            case 2:
                v[0].vx = actor->max.vx;
                v[0].vy = actor->min.vy;
                v[0].vz = actor->min.vz;
                v[1].vx = actor->min.vx;
                v[1].vy = actor->min.vy;
                v[1].vz = actor->min.vz;
                v[2].vx = 0;
                v[2].vy = actor->min.vy / 2;
                v[2].vz = 0;
                break;
            case 3:
                v[0].vx = actor->max.vx;
                v[0].vy = actor->min.vy / 2;
                v[0].vz = 0;
                v[1].vx = actor->min.vx;
                v[1].vy = actor->min.vy / 2;
                v[1].vz = 0;
                v[2].vx = 0;
                v[2].vy = actor->min.vy / 2;
                v[2].vz = actor->min.vz;
                break;
            }
            gte_ldv3_t(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3_t(&sxy[0], &sxy[1], &sxy[2]);
            gte_stflg_t(&flg);
            if (flg & 0x40000000) continue;
            for (k = 0; k != 3; k++) {
                if ((sxy[k].x > -0x20 && sxy[k].x < 0x160) && (sxy[k].y > -0x20 && sxy[k].y < 0x100)) {
                    list[cnt++] = actor;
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
        actor = list[i];
        actor->flags &= 0xFFFE;
        actorDraw(actor, gOt);
        actor->flags |= 1;
    }
    if (gActorMadeLast != 0) {
        actorDraw(gActorMadeLast, gOt);
    }
}

/* The number of points in a camera path. */
s32 pathCountPoints(CameraMove *path) {
    s32 point;
    s32 n;

    point = path->count;
    if (point <= 0) {
        n = 0;
        if (point != 0) {
            do {
                point = *(s32 *)point; /* m2c-fix */
                n += 1;
            } while (point != 0);
        }
        point = n;
    }
    return point;
}

/* Rebuild the view matrix with the camera rolled by gCameraRoll. */
void secondCameraLookAt(void) {
    SVECTOR up;
    SVECTOR r;
    VECTOR delta;
    MATRIX matrix;

    delta.vx = gCameraLookAt.vx - gCameraPos.vx;
    delta.vy = gCameraLookAt.vy - gCameraPos.vy;
    delta.vz = gCameraLookAt.vz - gCameraPos.vz;
    r.vy = ratan2(-delta.vx, -delta.vz);
    r.vx = 0;
    r.vz = gCameraRoll << 2;
    RotMatrix(&r, &matrix);
    up.vx = 0;
    up.vy = 0x1000;
    up.vz = 0;
    ApplyMatrixSV(&matrix, &up, &gCameraUp);
    lookAtMatrix(&matrix, &gCameraPos, &gCameraLookAt, &gCameraUp);
    *gCameraMatrix = matrix;
}

/* What the main program does for the running camera script, for the second one. */
void secondCameraUpdate(CameraTask *camera) {
    CameraMove *move = camera->script;
    SVECTOR v;
    VECTOR scale, squares;
    SVECTOR eye;
    s32 tmp[2];
    Actor *actor;
    s32 t, angle;

    if (camera->eye == 0) {
        if (move->count < 0) {
            cameraMakePaths((void *)move->count, &camera->eye, &camera->at, &camera->lens, move->timing, pathCountPoints(move), 1);
        } else {
            cameraMakePaths(move->points, &camera->eye, &camera->at, &camera->lens, move->timing, pathCountPoints(move), 0);
        }
    }
    if (move->follow) {
        actor = charPlaceBetween(&camera->m, move->who, move->part, move->who2, move->part2, 0);
        if (move->sized && actor != 0) {
            scale.vx = actor->effectSize;
            scale.vy = actor->effectSize;
            scale.vz = actor->effectSize;
            ScaleMatrix(&camera->m, &scale);
        }
    }
    t = curveTime(camera->time, move->curve);
    pathAt(camera->eye, t, &v);
    ApplyMatrixSV(&camera->m, &v, &v);
    v.vx += camera->m.t[0];
    v.vy += camera->m.t[1];
    v.vz += camera->m.t[2];
    cameraMovePoint(&gCameraPos, &v, move->speed);
    if (move->near) {
        scale.vx = gCameraPos.vx;
        scale.vy = 0;
        scale.vz = gCameraPos.vz;
        Square0(&scale, &squares);
        if (SquareRoot0(squares.vx + squares.vz) > 0x1800) {
            angle = ratan2(gCameraPos.vz, gCameraPos.vx);
            gCameraPos.vx = rcos(angle) * 0x1800 / 0x1000;
            gCameraPos.vz = rsin(angle) * 0x1800 / 0x1000;
        }
    }
    pathAt(camera->at, t, &v);
    ApplyMatrixSV(&camera->m, &v, &v);
    v.vx += camera->m.t[0];
    v.vy += camera->m.t[1];
    v.vz += camera->m.t[2];
    cameraMovePoint(&gCameraLookAt, &v, move->speed);
    pathAt(camera->lens, t, &v);
    SetGeomScreen(v.vx);
    gCameraRoll = v.vy;
    if (!move->free && move->who != 0) {
        if (gCameraPos.vy > 0) {
            gCameraPos.vy = 0;
        }
    }
    secondCameraLookAt();
    if (!move->free && move->who != 0) {
        eye.vx = gCameraPos.vx;
        eye.vy = gCameraPos.vy;
        eye.vz = gCameraPos.vz;
        eye.vy = 0;
        ApplyMatrixSV(&gCameraMatrixNext, &eye, &eye);
        eye.vx += gCameraMatrixNext.t[0];
        eye.vy += gCameraMatrixNext.t[1];
        eye.vz += gCameraMatrixNext.t[2];
        if (eye.vy < 0x100) {
            gCameraMatrixNext.t[1] += 0x100;
            gCameraMatrixNext.t[1] -= eye.vy;
        }
    }
    if (gDevKeysShown != 0 && gDevMachine != 0) {
        memClear(tmp, 8);
        tmp[0] = camera->name;
        dbgPrintf(gDbgCameraFormat, tmp);
    }
    if (gAttackLoaded == 0) {
        if (camera->eye != 0) {
            memFree((void *)camera->eye);
            camera->eye = 0;
        }
        if (camera->at != 0) {
            memFree((void *)camera->at);
            camera->at = 0;
        }
        if (camera->lens != 0) {
            memFree((void *)camera->lens);
            camera->lens = 0;
        }
    }
}

/* Copy the shown frame aside, then clear the screen to black. */
void pictureKeep(void) {
    RECT rect;
    DISPENV env;
    MaskPacket *packet;
    DR_MOVE *move;
    TILE *t;

    packet = (MaskPacket *)gPacket;
    gPacket += 0xC;
    packet->n = 2;
    packet->c[0] = 0xE6000000;
    packet->c[1] = 0;
    AddPrim(gOt, packet);
    GetDispEnv(&env);
    rect = env.disp;
    move = (DR_MOVE *)gPacket;
    gPacket += 0x18;
    SetDrawMove(move, &rect, 0x1C0, 0x100);
    AddPrim(gOt, move);
    packet = (MaskPacket *)gPacket;
    gPacket += 0xC;
    packet->n = 2;
    packet->c[0] = 0xE6000001;
    packet->c[1] = 0;
    AddPrim(gOt, packet);
    t = (TILE *)gPacket;
    gPacket += 0x10;
    SetTile(t);
    t->r0 = t->g0 = t->b0 = 0;
    t->x0 = 0;
    t->y0 = 0;
    t->w = 0x140;
    t->h = 0xE0;
    AddPrim(gOtFront + 3, t);
}

/* Draw the picture that was kept over this one, gSecondCameraFade bright. */
void pictureMix(void) {
    RECT rect;
    s32 pad[10];
    s32 n, w, h, stripHeight;
    s32 i, j;

    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x140;
    rect.h = 0xE0;
    w = 0x140;
    h = 0xE0;
    stripHeight = 0xE0;
    n = 0x40;
    if (gPacket + w / n * sizeof(TileFT4) >= gPacketEnd) {
        return;
    }
    for (i = 0; i < w / n; i++) {
        for (j = 0; j < h / stripHeight; j++) {
            s32 x, y;
            TileFT4 *tile = (TileFT4 *)gPacket;
            gPacket = (u8 *)(tile + 1);
            x = i * n;
            y = j * stripHeight;
            SetPolyFT4(tile);
            SetShadeTex(tile, 0);
            tile->r0 = *(u8 *)&gSecondCameraFade;
            tile->g0 = *(u8 *)&gSecondCameraFade;
            tile->b0 = *(u8 *)&gSecondCameraFade;
            tile->code |= 2;
            tile->u0 = (rect.x + x) & 0x3F;
            tile->v0 = rect.y + y;
            tile->u1 = ((rect.x + x) & 0x3F) + n;
            tile->v1 = rect.y + y;
            tile->u2 = (rect.x + x) & 0x3F;
            tile->v2 = rect.y + y + stripHeight;
            tile->u3 = ((rect.x + x) & 0x3F) + n;
            tile->v3 = rect.y + y + stripHeight;
            tile->x0 = x;
            tile->y0 = y;
            tile->x1 = x + n;
            tile->y1 = y;
            tile->x2 = x;
            tile->y2 = y + stripHeight;
            tile->x3 = x + n;
            tile->y3 = y + stripHeight;
            tile->tpage = (u16)GetTPage(2, 1, rect.x + x, rect.y);
            AddPrim(gOt, tile);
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
        entry = (TaskHead *)(gTaskMemory + 1); \
        while (entry->next != 0) { \
            next = (TaskHead *)(entry->next * 4 + (s32)gTaskMemory); \
            if (entry->used) { \
                entry->draw(entry->data); \
            } \
            entry = next; \
        } \
    } \
    charsDrawOnScreen(); \
    t = (TILE *)gPacket; \
    gPacket = (u8 *)(t + 1); \
    SetTile(t); \
    SetSemiTrans(t, 1); \
    t->r0 = t->g0 = t->b0 = gMainCameraFade; \
    t->x0 = 0; \
    t->y0 = 0; \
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

/* Every frame: draw everybody, twice if the second camera is running: once for its picture and once for the screen. */
void programFrame(void) {
    s32 save = gFrames;
    CameraTask *camera = gSecondCamera;
    CameraTask *task, *x;
    u32 *ot;
    TaskHead *entry, *next;
    TILE *t;

    if (camera != 0) {
        task = gCameraTasks;
        if (task != 0 && task != camera) {
            x = camera;
            while (task != 0) {
                if (task == x) {
                    goto found;
                }
                task = task->next;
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
        u32 *otEntry = gOt;
        if (*(u32 *)&gCoverColor & 0xFFFFFF) {
            screenCover((u32 *)&gCoverColor, gCoverBlend, otEntry);
        }
        }
    }
}

/* End: show everybody again and give back the memory; pausing is allowed again. */
void programEnd(void) {
    s32 i;
    Actor *actor;
    BattleChar *who;

    i = 0;
    while ((who = lookupChar(i++)) != NULL) {
        actor = who->actor;
        actor->flags = (u16) (actor->flags & 0xFFFE);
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
void particleDrawTwice(ShardParticle *obj) {
    s32 flag, otz;
    ShardShape *def;

    if ((u8)particleSetGte((Particle *)obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        PolyFT4 *poly, *polyCopy;

        poly = (PolyFT4 *)gPacket;
        gPacket += sizeof(PolyFT4);
        if (gPacketEnd < gPacket) {
            gPacket = (u8 *)poly;
            return;
        }
        poly->col = obj->col;
        SetPolyFT4(poly);
        SetSemiTrans(poly, 1);
        SetShadeTex(poly, 0);
        poly->clut = def->clut;
        poly->tpage = def->tpage;
        poly->u0 = def->uv[0];
        poly->u1 = def->uv[2];
        poly->u2 = def->uv[4];
        poly->u3 = def->uv[6];
        poly->v0 = def->uv[1];
        poly->v1 = def->uv[3];
        poly->v2 = def->uv[5];
        poly->v3 = def->uv[7];
        gte_ldv3_t(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt();
        gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
        gte_ldv0_t(&def->v[3]);
        gte_rtps();
        gte_stsxy_t(&poly->x3);
        gte_stflg_t(&flag);
        if (flag < 0) {
            gPacket -= sizeof(PolyFT4);
            return;
        }
        poly->tpage = (poly->tpage & 0xFF9F) | 0x20;
        gte_stszotz_t(&otz);
        otz >>= gOtShift;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((OT_TAG *)poly)->addr = ((OT_TAG *)&gOt[otz])->addr;
        ((OT_TAG *)&gOt[otz])->addr = (u32)poly;
        polyCopy = (PolyFT4 *)gPacket;
        gPacket += sizeof(PolyFT4);
        *polyCopy = *poly;
        polyCopy->tpage = (polyCopy->tpage & 0xFF9F) | 0x40;
        polyCopy->clut = def->clut2;
        AddPrim(&gOt[otz], polyCopy);
    } else {
        PolyFT3 *poly, *polyCopy;

        poly = (PolyFT3 *)gPacket;
        gPacket += sizeof(PolyFT3);
        if (gPacketEnd < gPacket) {
            gPacket = (u8 *)poly;
            return;
        }
        poly->col = obj->col;
        SetPolyFT3(poly);
        SetSemiTrans(poly, 1);
        SetShadeTex(poly, 0);
        poly->clut = def->clut;
        poly->tpage = def->tpage;
        poly->u0 = def->uv[0];
        poly->u1 = def->uv[2];
        poly->u2 = def->uv[4];
        poly->v0 = def->uv[1];
        poly->v1 = def->uv[3];
        poly->v2 = def->uv[5];
        poly->tpage = (poly->tpage & 0xFF9F) | 0x20;
        gte_ldv3_t(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt();
        gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
        gte_stflg_t(&flag);
        if (flag < 0) {
            gPacket -= sizeof(PolyFT3);
            return;
        }
        gte_stszotz_t(&otz);
        otz >>= gOtShift;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((OT_TAG *)poly)->addr = ((OT_TAG *)&gOt[otz])->addr;
        ((OT_TAG *)&gOt[otz])->addr = (u32)poly;
        polyCopy = (PolyFT3 *)gPacket;
        gPacket += sizeof(PolyFT3);
        *polyCopy = *poly;
        polyCopy->tpage = (polyCopy->tpage & 0xFF9F) | 0x40;
        polyCopy->clut = def->clut2;
        AddPrim(&gOt[otz], polyCopy);
    }
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void dissolveDraw(Actor *actor, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx) {
    SVECTOR buf[32];
    MATRIX matrix; /* not used in this version */
    VECTOR place, center, delta;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tpage, clut, num;
    SVECTOR *pts;
    s32 cnt;
    u8 red, green, blue;
    u32 *words;
    u32 j;
    u8 semi;
    s32 n, r, k;
    u8 part;
    SVECTOR *v0, *v1, *v2, *v3, *t;
    POLY_GT4 *poly;
    s32 count;
    POLY_F4 *flat;
    FaceT3 *face3;
    FaceF4 *face4;

    pts = memAlloc(gMostVerts * 8, 1, 1);
    actor->flags |= 1;
    actorTransformVerts(actor, &gVertBuffer);
    place.vx = actor->pos.vx >> 12;
    place.vy = actor->pos.vy >> 12;
    place.vz = actor->pos.vz >> 12;
    center.vx = place.vx;
    center.vy = place.vy;
    center.vz = place.vz;
    center.vy += yofs;
    center.vx += dx;
    center.vz += dz;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    cnt = 0;
    num = *actor->model->meshes;
    red = actor->color.r;
    green = actor->color.g;
    blue = actor->color.b;
    i = 0;
    if (num > 0) {
        do {
            semi = actor->colors[i].cd & 2;
            tpage = actor->tpage;
            tpage |= (actor->colors[i].cd & 0xC) << 3;
            clut = actor->clut;
            actorMeshPrims(actor, i, &hdr);
            words = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *words >> 16;
                r = 0;
                switch (*words & 0xFF) {
                case 0x24: /* textured triangles */
                    words++;
                    face3 = (FaceT3 *)*words++;
                    if (!(actor->colors[i].cd & 1)) {
                        while (--n != -1) {
                            poly = (void *)gPacket;
                            gPacket += 0x28;
                            SetPolyGT3(poly);
                            if (face3->i0 >= 0) {
                                v0 = &gVertBuffer[(face3->i0 >> 1) / 8];
                            } else {
                                v0 = &buf[(r + (face3->i0 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (face3->i1 >= 0) {
                                v1 = &gVertBuffer[(face3->i1 >> 1) / 8];
                            } else {
                                v1 = &buf[(r + (face3->i1 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (face3->i2 >= 0) {
                                v2 = &gVertBuffer[face3->i2 / 8];
                            } else {
                                v2 = &buf[(r + face3->i2 / 8) & 0x1F];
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
                                gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
                                gte_stszotz_t(&otz);
                                otz >>= gDepthShift;
                                place.vx = v0->vx - center.vx;
                                place.vy = v0->vy - center.vy;
                                place.vz = v0->vz - center.vz;
                                Square0(&place, &place);
                                k = SquareRoot0(place.vx + place.vy + place.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    poly->r0 = k * red / range;
                                    poly->g0 = k * green / range;
                                    poly->b0 = k * blue / range;
                                    part = 1;
                                } else {
                                    poly->r0 = red;
                                    poly->g0 = green;
                                    poly->b0 = blue;
                                }
                                place.vx = v1->vx - center.vx;
                                place.vy = v1->vy - center.vy;
                                place.vz = v1->vz - center.vz;
                                Square0(&place, &place);
                                k = SquareRoot0(place.vx + place.vy + place.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    poly->r1 = k * red / range;
                                    poly->g1 = k * green / range;
                                    poly->b1 = k * blue / range;
                                    part = 1;
                                } else {
                                    poly->r1 = red;
                                    poly->g1 = green;
                                    poly->b1 = blue;
                                }
                                place.vx = v2->vx - center.vx;
                                place.vy = v2->vy - center.vy;
                                place.vz = v2->vz - center.vz;
                                Square0(&place, &place);
                                k = SquareRoot0(place.vx + place.vy + place.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    poly->r2 = k * red / range;
                                    poly->g2 = k * green / range;
                                    poly->b2 = k * blue / range;
                                    part = 1;
                                } else {
                                    poly->r2 = red;
                                    poly->g2 = green;
                                    poly->b2 = blue;
                                }
                                poly->u0 = face3->u0;
                                poly->u1 = face3->u1;
                                poly->u2 = face3->u2;
                                poly->v0 = face3->v0;
                                poly->v1 = face3->v1;
                                poly->v2 = face3->v2;
                                poly->tpage = tpage;
                                poly->clut = clut;
                                if (face3->i0 & 1) {
                                    poly->clut = clut + 0x40;
                                }
                                if (face3->i1 & 1) {
                                    poly->tpage++;
                                }
                                poly->tpage = (poly->tpage & 0xFF9F) | 0x20;
                                if (poly->r0 != 0 || poly->r1 != 0 || poly->r2 != 0) {
                                    if (part == 0) {
                                        if (semi != 0) {
                                            SetSemiTrans(poly, 1);
                                        }
                                        AddPrim(&gOt[otz], poly);
                                    } else {
                                        SetSemiTrans(poly, 1);
                                        AddPrim(&gOt[otz], poly);
                                        if (poly->r0 < 0x30) {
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
                            face3++;
                        }
                    }
                    break;
                case 0x20: /* flat triangles */
                    words++;
                    face4 = (FaceF4 *)*words++;
                    if (!(actor->colors[i].cd & 1)) {
                        while (--n != -1) {
                            flat = (void *)gPacket;
                            gPacket += 0x14;
                            SetPolyF3(flat);
                            SetSemiTrans(flat, 0);
                            SetShadeTex(flat, 1);
                            if (face4->i0 >= 0) {
                                v0 = &gVertBuffer[face4->i0 / 8];
                            } else {
                                v0 = &buf[(r + (face4->i0 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (face4->i1 >= 0) {
                                v1 = &gVertBuffer[face4->i1 / 8];
                            } else {
                                v1 = &buf[(r + (face4->i1 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (face4->i2 >= 0) {
                                v2 = &gVertBuffer[face4->i2 / 8];
                            } else {
                                v2 = &buf[(r + face4->i2 / 8) & 0x1F];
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
                                gte_stsxy3_t(&flat->x0, &flat->x1, &flat->x2);
                                gte_stszotz_t(&otz);
                                otz >>= gDepthShift;
                                AddPrim(&gOt[otz], flat);
                            }
                            face4++;
                        }
                    }
                    break;
                case 0x28: /* flat quads */
                    words++;
                    face4 = (FaceF4 *)*words++;
                    if (!(actor->colors[i].cd & 1)) {
                        while (--n != -1) {
                            if (face4->i0 >= 0) {
                                v0 = &gVertBuffer[face4->i0 / 8];
                            } else {
                                v0 = &buf[(r + face4->i0 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (face4->i1 >= 0) {
                                v1 = &gVertBuffer[face4->i1 / 8];
                            } else {
                                v1 = &buf[(r + face4->i1 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (face4->i2 >= 0) {
                                v2 = &gVertBuffer[face4->i2 / 8];
                            } else {
                                v2 = &buf[(r + face4->i2 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (face4->i3 >= 0) {
                                v3 = &gVertBuffer[face4->i3 / 8];
                            } else {
                                v3 = &buf[(r + face4->i3 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            flat = (void *)gPacket;
                            gPacket += 0x18;
                            SetPolyF4(flat);
                            SetSemiTrans(flat, 0);
                            SetShadeTex(flat, 1);
                            gte_ldv3_t(v0, v1, v2);
                            gte_rtpt();
                            gte_stflg_t(&flg);
                            gte_nclip();
                            gte_stopz_t(&opz);
                            gte_stsxy3_t(&flat->x0, &flat->x1, &flat->x2);
                            gte_ldv0_t(v3);
                            gte_rtps();
                            gte_nclip();
                            gte_stopz_t(&opz2);
                            gte_stsxy_t(&flat->x3);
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
                                AddPrim(&gOt[otz], flat);
                            }
                            face4++;
                        }
                    }
                    break;
                case 0x2C: /* textured quads */
                    {
                        FaceT4 *faceT4;
                        words++;
                        faceT4 = (FaceT4 *)*words++;
                        if (!(actor->colors[i].cd & 1)) {
                            while (--n != -1) {
                                if (faceT4->i0 >= 0) {
                                    v0 = &gVertBuffer[(faceT4->i0 >> 1) / 8];
                                } else {
                                    v0 = &buf[(r + (faceT4->i0 >> 1) / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (faceT4->i1 >= 0) {
                                    v1 = &gVertBuffer[(faceT4->i1 >> 1) / 8];
                                } else {
                                    v1 = &buf[(r + (faceT4->i1 >> 1) / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (faceT4->i2 >= 0) {
                                    v2 = &gVertBuffer[faceT4->i2 / 8];
                                } else {
                                    v2 = &buf[(r + faceT4->i2 / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (faceT4->i3 >= 0) {
                                    v3 = &gVertBuffer[faceT4->i3 / 8];
                                } else {
                                    v3 = &buf[(r + faceT4->i3 / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                poly = (void *)gPacket;
                                gPacket += 0x34;
                                SetPolyGT4(poly);
                                gte_ldv3_t(v0, v1, v2);
                                gte_rtpt();
                                gte_stflg_t(&flg);
                                gte_nclip();
                                gte_stopz_t(&opz);
                                gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
                                gte_ldv0_t(v3);
                                gte_rtps();
                                gte_nclip();
                                gte_stopz_t(&opz2);
                                gte_stsxy_t(&poly->x3);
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
                                    delta.vx = v0->vx - center.vx;
                                    delta.vy = v0->vy - center.vy;
                                    delta.vz = v0->vz - center.vz;
                                    Square0(&delta, &delta);
                                    k = SquareRoot0(delta.vx + delta.vy + delta.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        poly->r0 = k * red / range;
                                        poly->g0 = k * green / range;
                                        poly->b0 = k * blue / range;
                                        part = 1;
                                    } else {
                                        poly->r0 = red;
                                        poly->g0 = green;
                                        poly->b0 = blue;
                                    }
                                    delta.vx = v1->vx - center.vx;
                                    delta.vy = v1->vy - center.vy;
                                    delta.vz = v1->vz - center.vz;
                                    Square0(&delta, &delta);
                                    k = SquareRoot0(delta.vx + delta.vy + delta.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        poly->r1 = k * red / range;
                                        poly->g1 = k * green / range;
                                        poly->b1 = k * blue / range;
                                        part = 1;
                                    } else {
                                        poly->r1 = red;
                                        poly->g1 = green;
                                        poly->b1 = blue;
                                    }
                                    delta.vx = v2->vx - center.vx;
                                    delta.vy = v2->vy - center.vy;
                                    delta.vz = v2->vz - center.vz;
                                    Square0(&delta, &delta);
                                    k = SquareRoot0(delta.vx + delta.vy + delta.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        poly->r2 = k * red / range;
                                        poly->g2 = k * green / range;
                                        poly->b2 = k * blue / range;
                                        part = 1;
                                    } else {
                                        poly->r2 = red;
                                        poly->g2 = green;
                                        poly->b2 = blue;
                                    }
                                    delta.vx = v3->vx - center.vx;
                                    delta.vy = v3->vy - center.vy;
                                    delta.vz = v3->vz - center.vz;
                                    Square0(&delta, &delta);
                                    k = SquareRoot0(delta.vx + delta.vy + delta.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        poly->r3 = k * red / range;
                                        poly->g3 = k * green / range;
                                        poly->b3 = k * blue / range;
                                        part = 1;
                                    } else {
                                        poly->r3 = red;
                                        poly->g3 = green;
                                        poly->b3 = blue;
                                    }
                                    poly->u0 = faceT4->u0;
                                    poly->u1 = faceT4->u1;
                                    poly->u2 = faceT4->u2;
                                    poly->u3 = faceT4->u3;
                                    poly->v0 = faceT4->v0;
                                    poly->v1 = faceT4->v1;
                                    poly->v2 = faceT4->v2;
                                    poly->v3 = faceT4->v3;
                                    poly->tpage = tpage;
                                    poly->clut = clut;
                                    if (faceT4->i0 & 1) {
                                        poly->clut = clut + 0x40;
                                    }
                                    if (faceT4->i1 & 1) {
                                        poly->tpage++;
                                    }
                                    poly->tpage = (poly->tpage & 0xFF9F) | 0x20;
                                    if (poly->r0 != 0 || poly->r1 != 0 || poly->r2 != 0 || poly->r3 != 0) {
                                        if (part == 0) {
                                            if (semi != 0) {
                                                SetSemiTrans(poly, 1);
                                            }
                                            AddPrim(&gOt[otz], poly);
                                        } else {
                                            SetSemiTrans(poly, 1);
                                            AddPrim(&gOt[otz], poly);
                                            if (poly->r0 < 0x30) {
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
                                faceT4++;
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
        for (count = 0; count != rate * gFrames; count++) {
            k = rand() % cnt;
            if (cnt != 0) {
                VECTOR *made;
                t = &pts[k];
                made = particleMakeAll((s32)gDissolveGen);
                if (made != 0) {
                    made->vx = t->vx << 16;
                    made->vy = t->vy << 16;
                    made->vz = t->vz << 16;
                }
                if (gDissolveGen2 != 0) {
                    if (rand() % (odds + 1) == 0) {
                        made = particleMakeAll((s32)gDissolveGen2);
                        if (made != 0) {
                            made->vx = t->vx << 16;
                            made->vy = t->vy << 16;
                            made->vz = t->vz << 16;
                        }
                    }
                }
            }
        }
    }
    memFree(pts);
}
