/* The developers' printf, camera scripts, pictures and packed files, and everything about particles. */
#include "battle.h"
#include "game.h"
#include "battle_effect.h"

/* Text of dbgPrintf. */
typedef union {
    SPRT_16 s;        /* the font is 8 x 8, but the packet looks the same */
    TILE t;
} TextPrim;
extern char gHexDigits[];             /* the digits */
extern u8 gDbgNoLetters;                 /* don't show letters, only what is behind them */
extern u8 gDbgNarrow;                 /* narrow letters */
extern u8 gDbgLetterWidth;                 /* their width */
extern volatile s32 gDbgPcFile;       /* a file on the PC that gets a copy, 0: none */
extern u8 gDbgBoxes;                 /* gray boxes behind the letters instead of a shadow */
extern DVECTOR gDbgPos;            /* where the next letter goes */
extern DVECTOR gDbgFontPos;            /* where the font is */
extern u8 gDbgFontLine;                 /* its line in the texture page */
extern u16 gDbgFontTPage, gDbgFontClut;    /* its texture page and colors */
extern char gDbgText[];
extern u32 *gDbgOt;
extern CVECTOR gDbgColor;
extern RECT gDbgWindow;
extern u8 *gToolsPacket;                /* next free packet of the developers' own buffer */
extern s16 gFontTim[];              /* the font, a TIM */

char *strcpy(char *dst, const char *src);
u32 strlen(const char *s);
s32 atoi(char *s);
void SetSprt8(void *p);               /* start a SPRT_8 */
void SetTile(void *p);                /* start a TILE */
s32 func_8031BA1C(s32 fd, void *src, s32 size);  /* write to a file on the PC */
void dbgPuts(char *str);

/* A camera script (resource type 0xC): the camera goes along points. */
typedef struct CameraKey {
    struct CameraKey *next;           /* in the editor */
    s16 x, y, z;                      /* where it is */
    s16 lens;                         /* projection distance */
    s16 atX, atY, atZ;                /* what it looks at */
    s16 roll;
} CameraKey;
typedef struct {
    u32 follow : 1;                   /* look for the character again in every frame */
    u32 mode : 3;                     /* the editor: 0 "warikomi" (instead of the others), 1 "atokara" (after them), 2 "yaranai" (not at all if there are others) */
    u32 free : 1;                     /* may go below the ground */
    u32 sized : 1;                    /* larger for large characters */
    u32 near : 1;                     /* not farther than 0x1800 from the middle */
    u32 rest : 25;
    s16 length;                       /* 0x04, frames */
    s16 curve;                        /* how the speed changes, see curveTime */
    s16 timing;                       /* which of the paths decides the speed: 0 eye, 1 at, 2 lens */
    s16 speed;                        /* how fast it takes the place of the camera before */
    u8 who, part, who2, part2;        /* 0x0C, what the points belong to, see charPlaceBetween */
    union {
        s32 count;                    /* in a file: keys follow */
        CameraKey *list;              /* in the editor (an address, so below 0) */
    } u;
    CameraKey keys[1];
} CameraScript;
typedef struct CameraTask {
    struct CameraTask *next;
    CameraScript *script;
    Path *eye, *at, *lens;            /* lens: projection distance and roll */
    s16 time;                         /* 0x14, 0x1000: the end */
    s32 name;
    MATRIX m;                         /* 0x1C */
} CameraTask;
extern char gUnlinkCamText[];             /* "unlink CamTask" */
extern CameraTask *gCameraTasks;        /* the first one moves the camera */
extern SVECTOR gCameraUp;            /* what is up for the camera */
extern u8 gCameraMatrixNew;                 /* gCameraMatrixNext has changed */
extern s32 gCameraMoveSpeed;                /* speed of cameraMoveTo's move, 0: it is over */
extern SVECTOR gCameraMoveEye, gCameraMoveTarget;  /* where it goes */
extern MATRIX gCameraMatrixNext;             /* the next camera matrix */
extern s32 gCameraMoveLens;
extern MATRIX gNoRotation;             /* no rotation */

#define high(v) (((s16 *)&(v))[1])    /* v >> 16 */

Actor *charPlaceBetween(MATRIX *m, s32 who, s32 part, s32 who2, s32 part2, s32);
void cameraMakePaths(CameraKey *keys, Path **eye, Path **at, Path **lens, s32 timing, s32 count, u8 linked);
void cameraScriptUnlink(CameraTask *);
void cameraScriptTask(CameraTask *);
s32 func_803401EC(s32 who);           /* tool for tests: is there one? */

/* printf for the developers. %d %x %s; %b: TRUE! or FALSE, %B: ON! or OFF, %c: color of the text.
 * A width is possible, with a 0 in front of it as well. */
void dbgPrintf(char *fmt, ...) {
    char buf[0x80];
    char out[0x80];
    char *args;
    char *p;
    char *dst;
    char *q;
    char *s;
    char *t;
    u8 zero;
    u8 width;
    u8 c;
    u8 kind;
    s32 n;
    s32 i;
    s32 v;

#define nextArg(T) (args += 4, *(T *)(args - 4))
    zero = 0;
    *(u32 *)&gDbgColor = 0x80808080;
    args = (char *)&fmt + 4;
    p = fmt;
    dst = gDbgText;
    while ((c = *p) != 0) {
        if (c == '%') {
            t = buf;
            p++;
            if (*p == '0') {
                zero = 1;
                p++;
            }
            for (c = *p; (u32)(c - '0') < 10; c = *p, t++) {
                p++;
                *t = c;
            }
            p++;
            p--;
            kind = *p;
            *t = 0;
            width = atoi(buf);
            strcpy(out, "");
            p++;
            switch (kind) {
            case 'C':
                do { /* FAKE: only steers register allocation */
                    v = nextArg(s32);
                } while (0);
                *(u32 *)&gDbgColor = v;
                break;
            case 'c':
                v = nextArg(s32);
                *(u32 *)&gDbgColor = v;
                break;
            case 'B':
                v = nextArg(s32);
                if (v) {
                    strcpy(out, "ON!");
                } else {
                    strcpy(out, "OFF");
                }
                break;
            case 'b':
                v = nextArg(s32);
                if (v) {
                    strcpy(out, "TRUE!");
                } else {
                    strcpy(out, "FALSE");
                }
                break;
            case 'S':
            case 's':
                strcpy(out, nextArg(char *));
                break;
            case 'X':
            case 'x':
                v = nextArg(s32);
                n = 0;
                q = out;
                for (i = 0; i != 8; i++) {
                    if ((u32)v >> 28) goto digits;
                    v <<= 4;
                }
                n++;
                q[0] = '0';
                q[1] = 0;
                goto pad;
            digits:
                for (; i != 8; i++) {
                    n++;
                    *q++ = gHexDigits[(u32)v >> 28];
                    v <<= 4;
                }
                *q = 0;
            pad:
                buf[0] = 0;
                q = buf;
                for (; n < width; n++) {
                    if (zero) *q++ = '0'; else *q++ = ' ';
                }
                *q = 0;
                strcat(buf, out);
                strcpy(out, buf);
                break;
            case 'D':
            case 'd':
                v = nextArg(s32);
                numberToText(v, buf, 8, 0, '0');
                s = buf + 1;
                v = buf[0];
                q = out;
                while (v < width) {
                    *q++ = ' ';
                    v++;
                }
                for (v = 0; v != buf[0]; v++) *q++ = *s++;
                *q = 0;
                break;
            default:
                strcpy(buf, out);
                break;
            }
            *dst = 0;
            strcat(dst, out);
            dst += strlen(out);
        } else {
            *dst = c;
            p++;
            dst++;
        }
    }
    *dst = 0;
    dbgPuts(gDbgText);
}

/* Take a packet for text: with the tools for tests there is another buffer for it. */
#define nextTextPacket(p, size) \
    if (gDevMachine != 0) { \
        p = (TextPrim *)gToolsPacket; \
        gToolsPacket = (u8 *)p + size; \
    } else { \
        p = (TextPrim *)gPacket; \
        gPacket = (u8 *)p + size; \
    }

/* Show a text at the place where the last one ended. */
void dbgPuts(char *str) {
    s32 step, n;
    u32 e;
    u32 ch;
    u32 bt;
    u32 k;
    u32 c;
    TextPrim *p, *q;
    u8 *s;

    if (gDbgPcFile != 0) {
        func_8031BA1C(gDbgPcFile, str, strlen(str));
    }
    step = 8;
    if (gDbgNarrow != 0) {
        step = 6;
    }
    s = str;
    while ((ch = *s) != 0) {
        c = ch;
        s++;
        switch (c & 0xFF) {
        case '\t':
            n = step * 4;
            gDbgPos.vx--;
            e = step * 4;
            gDbgPos.vx = (gDbgPos.vx + e) & ~e;
            break;
        case '\n':
            gDbgPos.vx = gDbgWindow.x;
            gDbgPos.vy += step;
            break;
        default:
            if ((c & 0xFF) == ' ') {
                gDbgPos.vx += step;
            } else if ((c & 0xFF) >= ' ') {
                if (gDbgWindow.x + gDbgWindow.w < gDbgPos.vx) {
                    gDbgPos.vx = gDbgWindow.x;
                    gDbgPos.vy += step;
                }
                if (gDevMachine == 0) {
                    p = (TextPrim *)gPacket;
                    gPacket = (u8 *)(p + 1);
                    if (gPacketEnd < gPacket) {
                        gPacket = (u8 *)p;
                        return;
                    }
                } else {
                    p = (TextPrim *)gToolsPacket;
                    gToolsPacket = (u8 *)(p + 1);
                }
                SetSprt8(p);
                SetSemiTrans(p, 0);
                p->s.r0 = gDbgColor.r;
                p->s.g0 = gDbgColor.g;
                p->s.b0 = gDbgColor.b;
                bt = c & 0x7F;
                c = (s8)bt;
                if (c >= 0x60) {
                    c = bt - 0x20;    /* no small letters */
                }
                e = c;
                k = e - 0x20;
                {
                    s32 a, u, v, clut;

                    a = k >> 5;
                    a &= 1;
                    u = (k & 0x1F) * 8;
                    v = ((k >> 3) & 8) + gDbgFontLine;
                    clut = gDbgFontClut + a + gDbgNarrow * 2;
                    p->s.u0 = u;
                    p->s.clut = clut;
                    p->s.v0 = v;
                }
                p->s.x0 = gDbgPos.vx;
                p->s.y0 = gDbgPos.vy;
                if (p->s.y0 > 0xE0) {
                    if (gDevMachine != 0) {
                        gToolsPacket -= sizeof(TextPrim);
                    } else {
                        gPacket -= sizeof(TextPrim);
                    }
                    break;
                }
                if (p->s.y0 < 0) {
                    if (gDevMachine != 0) {
                        gToolsPacket -= sizeof(TextPrim);
                    } else {
                        gPacket -= sizeof(TextPrim);
                    }
                    break;
                }
                if (gDbgNoLetters == 0) {
                    AddPrim(gDbgOt, p);
                }
                gDbgPos.vx += step;
                if (gDbgBoxes == 0) {
                    nextTextPacket(q, sizeof(TextPrim))
                    *q = *p;
                    SetShadeTex(q, 0);
                    q->s.r0 = 0;
                    q->s.g0 = 0;
                    q->s.b0 = 0;
                    q->s.x0++;
                    q->s.y0++;
                    AddPrim(gDbgOt, q);
                }
                if (gDbgBoxes != 0) {
                    nextTextPacket(q, sizeof(TextPrim))
                    SetTile(q);
                    SetSemiTrans(q, 1);
                    q->t.r0 = 0x60;
                    q->t.g0 = 0x60;
                    q->t.b0 = 0x60;
                    q->t.w = step;
                    q->t.h = step;
                    q->t.x0 = p->s.x0;
                    q->t.y0 = p->s.y0;
                    AddPrim(gDbgOt, q);
                }
                nextTextPacket(q, sizeof(DR_TPAGE))
                SetDrawTPage((DR_TPAGE *)q, 0, 0, gDbgFontTPage);
                AddPrim(gDbgOt, q);
            }
            break;
        }
    }
}

/* Start again at the top of the window. */
void dbgTextReset(void) {
    gDbgPcFile = 0;
    gDbgPos.vx = gDbgWindow.x;
    gDbgPos.vy = gDbgWindow.y;
}

/* Load the font to (x, y), its colors to the lines below. */
void dbgFontLoad(s32 x, s32 y) {
    gDbgFontPos.vx = x;
    gDbgFontPos.vy = y;
    gDbgFontClut = GetClut(x, y + 8);
    gDbgFontTPage = GetTPage(0, 2, x, y);
    gFontTim[0x98 / 2] = x;
    gFontTim[0x9A / 2] = y;
    gFontTim[0xC / 2] = x;
    gFontTim[0xE / 2] = y + 8;
    timLoad((s32 *)gFontTim);
}

/* The window for the text. */
void dbgTextWindow(s32 x, s32 y, s32 w, s32 h, s32 unused1, s32 unused2) {
    *(u32 *)&gDbgColor = 0x80808080;
    gDbgWindow.x = x;
    gDbgWindow.y = y;
    gDbgWindow.w = w;
    gDbgWindow.h = h;
    dbgSetNarrow(0);
}

/* Where the next text goes. */
DVECTOR dbgGetPos(void) {
    return gDbgPos;
}

/* ... and set it. */
void dbgSetPos(DVECTOR pos) {
    gDbgPos.vx = pos.vx;
    gDbgPos.vy = pos.vy;
}

/* Letters 6 pixels wide, not 8. */
void dbgSetNarrow(u8 narrow) {
    gDbgNarrow = narrow;
    if (narrow) {
        gDbgLetterWidth = 6;
    } else {
        gDbgLetterWidth = 8;
    }
}

/* The ordering table the text is drawn into. */
void dbgSetOt(u32 *ot) {
    gDbgOt = ot;
}

/* Are the debug letters narrow? */
u8 dbgIsNarrow(void) {
    return gDbgNarrow;
}

/* Starts every command of a particle script. */
typedef struct {
    u32 code : 9;     /* PTC_*, 0: the end */
    u32 size : 6;
    u32 jump : 1;     /* after it comes the address where the script goes on */
    u32 pad : 16;
} CommandHead;

/* Find a command in a particle script, 0: not there. */
void *particleFindCommand(u8 *script, s32 code) {
    CommandHead head;
    u16 *h;

    if (script != 0) {
        h = (u16 *)&head;
        do {
            *h = *(u16 *)script;
            if (head.code == code) {
                return script;
            }
            if (head.code == 0) {
                break;
            }
            if (head.jump) {
                script = *(u8 **)(script + ((((CommandHead *)script)->size + 3) & ~3));
            } else {
                script += head.size;
            }
        } while (script != 0);
    }
    return 0;
}

/* The program that runs tells how to find characters. */
extern BattleCharFunc gCharFinder;     /* all of them */
extern BattleCharFunc gActionFinder;
extern BattleCharFunc gUnusedFinder;
extern BattleCharFunc gCasterFinder2;
extern BattleCharFunc gNextActionFinder;

/* No program that knows the characters runs. */
void clearFinders(void) {
    gCasterFinder2 = 0;
    gUnusedFinder = 0;
    gCasterFinder = 0;
    gTargetFinder = 0;
    gCharFinder = 0;
    gNextActionFinder = 0;
    gActionFinder = 0;
}

/* How to find any character, ... */
void setCharFinder(BattleCharFunc func) {
    gCharFinder = func;
}

/* ... the action that is under way, ... */
void setActionFinder(void *func) {
    gActionFinder = func;
}

/* ... its targets, ... */
void setTargetFinder(BattleCharFunc func) {
    gTargetFinder = func;
}

/* ... its casters, ... */
void setCasterFinder(BattleCharFunc func) {
    gCasterFinder = func;
}

/* ... the action that comes after it, ... */
void setNextActionFinder(void *func) {
    gNextActionFinder = func;
}

/* ... (nothing sets this one) ... */
void setUnusedFinder(BattleCharFunc func) {
    gUnusedFinder = func;
}

/* ... and the casters again: battle gives the same function for both. */
void setCasterFinder2(BattleCharFunc func) {
    gCasterFinder2 = func;
}

/* Character number index, 0: there is none. The others below ask in the same way. */
BattleChar *lookupChar(s32 index) {
    if (gCharFinder != 0) {
        return gCharFinder(index);
    }
    return 0;
}

/* The characters of the action that runs. */
BattleChar *lookupAction(s32 index) {
    if (gActionFinder != 0) {
        return gActionFinder(index);
    }
    return 0;
}

/* The caster. -1: what stands for it, 1 and on: the others who do it together. */
BattleChar *lookupCaster(s32 index) {
    if (gCasterFinder != 0) {
        return gCasterFinder(index);
    }
    return 0;
}

#define find(func, index) \
    BattleChar *r; \
    if (func == 0) { \
        r = 0; \
    } else { \
        r = func(index); \
    } \
    return r;

/* The target, the same way. */
BattleChar *lookupTarget(s32 index) {
    find(gTargetFinder, index)
}

/* Those of the next action. */
BattleChar *lookupNextAction(s32 index) {
    find(gNextActionFinder, index)
}

/* The casters, with the other function. */
BattleChar *lookupCaster2(s32 index) {
    find(gCasterFinder2, index)
}

/* With the function that nothing sets. */
BattleChar *lookupUnused(s32 index) {
    find(gUnusedFinder, index)
}

/* Go on with cameraMoveTo's move until both points are nearly there. */
void cameraMoveStep(void) {
    s32 t;
    s32 a, b;

    if (gCameraMoveSpeed != 0) {
        t = gCameraMoveSpeed;
        gCameraLensNew = gCameraLens + (gCameraMoveLens - gCameraLens) * t / 256;
        a = cameraMovePoint(&gCameraPos, &gCameraMoveEye, t);
        b = cameraMovePoint(&gCameraLookAt, &gCameraMoveTarget, gCameraMoveSpeed);
        a *= gCameraMoveSpeed;
        b *= gCameraMoveSpeed;
        if (a < 256 && b < 256) {
            cameraLook();
            gCameraMoveSpeed = 0;
        } else {
            cameraLook();
            gCameraMoveSpeed = t;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_8002FE30", gFontTim);

/* How many keys a camera script has: the number in it, or count the list. */
static inline s32 countKeys(CameraScript *s) {
    CameraKey *k;
    s32 n;

    if (s->u.count > 0) {
        return s->u.count;
    }
    k = s->u.list;
    n = 0;
    while (k != 0) {
        k = k->next;
        n++;
    }
    return n;
}

/* Give back the paths of a camera task. */
static inline void freePaths(CameraTask *o) {
    if (o->eye != 0) {
        memFree(o->eye);
        o->eye = 0;
    }
    if (o->at != 0) {
        memFree(o->at);
        o->at = 0;
    }
    if (o->lens != 0) {
        memFree(o->lens);
        o->lens = 0;
    }
}

/* Those of all camera tasks from this one on. */
static inline void freeAllPaths(CameraTask *o) {
    for (; o != 0; o = o->next) {
        freePaths(o);
    }
}

/* One step of a camera script. */
void cameraScriptStep(CameraTask *o) {
    CameraScript *s;
    s32 at;
    s32 t;
    Actor *actor;
    SVECTOR v;
    VECTOR v2;
    VECTOR sq;
    SVECTOR eye;
    char name[8];

    s = o->script;
    if (o->eye == 0) {
        if (s->u.count < 0) {
            cameraMakePaths(s->u.list, &o->eye, &o->at, &o->lens, s->timing, countKeys(s), 1);
        } else {
            cameraMakePaths(s->keys, &o->eye, &o->at, &o->lens, s->timing, countKeys(s), 0);
        }
    }
    if (s->follow) {
        actor = charPlaceBetween(&o->m, s->who, s->part, s->who2, s->part2, 0);
        if (s->sized && actor != 0) {
            v2.vx = actor->effectSize;
            v2.vy = actor->effectSize;
            v2.vz = actor->effectSize;
            ScaleMatrix(&o->m, &v2);
        }
    }
    t = curveTime(o->time, s->curve);
    pathAt(o->eye, t, &v);
    ApplyMatrixSV(&o->m, &v, &v);
    v.vx += o->m.t[0];
    v.vy += o->m.t[1];
    v.vz += o->m.t[2];
    cameraMovePoint(&gCameraPos, &v, s->speed);
    if (s->near) {
        v2.vx = gCameraPos.vx;
        v2.vy = 0;
        v2.vz = gCameraPos.vz;
        Square0(&v2, &sq);
        if (SquareRoot0(sq.vx + sq.vz) > 0x1800) {
            at = ratan2(gCameraPos.vz, gCameraPos.vx);
            gCameraPos.vx = (rcos(at) * 0x1800) / 4096;
            gCameraPos.vz = (rsin(at) * 0x1800) / 4096;
        }
    }
    pathAt(o->at, t, &v);
    ApplyMatrixSV(&o->m, &v, &v);
    v.vx += o->m.t[0];
    v.vy += o->m.t[1];
    v.vz += o->m.t[2];
    cameraMovePoint(&gCameraLookAt, &v, s->speed);
    pathAt(o->lens, t, &v);
    gCameraLensNew = v.vx;
    gCameraRoll = v.vy;
    if (!s->free && s->who != 0 && gCameraPos.vy > 0) {
        gCameraPos.vy = 0;
    }
    cameraLook();
    if (!s->free && s->who != 0) {
        /* the ground below the camera must not be higher than 0x100 on the screen */
        eye.vx = gCameraPos.vx;
        eye.vy = gCameraPos.vy;
        eye.vz = gCameraPos.vz;
        eye.vy = 0;
        ApplyMatrixSV(&gCameraMatrixNext, &eye, &eye);
        eye.vx += gCameraMatrixNext.t[0];
        eye.vy += gCameraMatrixNext.t[1];
        eye.vz += gCameraMatrixNext.t[2];
        if (eye.vy < 0x100) {
            gCameraMatrixNext.t[1] += 0x100 - eye.vy;
        }
    }
    if (gDevKeysShown != 0 && gDevMachine != 0) {
        memClear(name, 8);
        *(s32 *)name = o->name;
        dbgPrintf("                       %s\n", name);
    }
    if (gAttackLoaded == 0) {
        freePaths(o);
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_8002FE30", gUnlinkCamText);

/* The last camera task of the list. */
static inline CameraTask *lastTask(void) {
    CameraTask *o = gCameraTasks;
    CameraTask *last = 0;

    while (o != 0) {
        last = o;
        o = o->next;
    }
    return last;
}

/* Start a camera script; with only one point there is no task, the camera just goes there. */
CameraTask *cameraScriptStart(CameraScript *s, s32 name) {
    MATRIX m;
    VECTOR scale;
    SVECTOR v;
    CameraTask *o, *next, *last;
    CameraKey *k;
    Actor *actor;

    if (gProgramKind == 0) {
        gAttackLoaded = 1;
    }
    if (gCameraTasks != 0) {
        switch (s->mode) {
        case 0:
        case 1:
            break;
        case 2:
            return 0;
        }
    }
    if (gDevMachine != 0 && !(func_803401EC(s->who) && func_803401EC(s->who2))) {
        /* "Ain't got the target or caster this position is relative to" */
        errorPrint("\221\212\221\316\222l\202\360\216w\222\350\202\265\202\304\202\242\202\351\ntarget\ncaster\n\202\252\202\313\202\245");
        return 0;
    }
    actor = charPlaceBetween(&m, s->who, s->part, s->who2, s->part2, 0);
    if (s->sized && actor != 0) {
        scale.vx = actor->effectSize;
        scale.vy = actor->effectSize;
        scale.vz = actor->effectSize;
        ScaleMatrix(&m, &scale);
    }
    if (s->mode != 1) {
        k = s->u.list;
        if ((s32)k >= 0) {
            k = s->keys;
        }
        v.vx = k->x;
        v.vy = k->y;
        v.vz = k->z;
        ApplyMatrixSV(&m, &v, &v);
        v.vx += m.t[0];
        v.vy += m.t[1];
        v.vz += m.t[2];
        gCameraPos.vx = v.vx;
        gCameraPos.vy = v.vy;
        gCameraPos.vz = v.vz;
        v.vx = k->atX;
        v.vy = k->atY;
        v.vz = k->atZ;
        ApplyMatrixSV(&m, &v, &v);
        v.vx += m.t[0];
        v.vy += m.t[1];
        v.vz += m.t[2];
        gCameraLookAt.vx = v.vx;
        gCameraLookAt.vy = v.vy;
        gCameraLookAt.vz = v.vz;
        gCameraLensNew = k->lens;
        gCameraRoll = k->roll;
        cameraLook();
        if (0) {    /* never runs, but its text is in the program */
            dbgPrintf("              set camera by %x\n", 0, 0, 0);
            dbgPrintf("              Projection:   %x\n", 0, 0, 0);
            dbgPrintf("         eye:          %4x,%4x,%4x\n", 0, 0, 0);
            dbgPrintf("         at:           %4x,%4x,%4x\n", 0, 0, 0);
        }
    }
    gCameraScriptName = name;
    if (countKeys(s) < 2) {
        return 0;
    }
    o = taskAllocMust(sizeof(CameraTask), cameraScriptTask);
    o->script = s;
    o->time = 0;
    o->name = name;
    o->m = m;
    o->at = 0;
    o->eye = 0;
    o->lens = 0;
    if (s->mode == 1) {
        last = lastTask();
        if (last != 0) {
            last->next = o;
        } else {
            freeAllPaths(gCameraTasks);
            gCameraTasks = o;
        }
        o->next = 0;
    } else {
        next = gCameraTasks;
        o->next = next;
        freeAllPaths(next);
        gCameraTasks = o;
    }
    return o;
}

/* Make the paths of a camera script. */
#define collect(X, Y, Z) \
    if (linked) { \
        for (p = buf, i = 0, k = keys; i != cnt; i++, p++) { \
            p->vx = k->X; \
            p->vy = k->Y; \
            p->vz = Z; \
            k = k->next; \
        } \
    } else { \
        for (p = buf, i = 0, k = keys; i != cnt; i++, p++) { \
            p->vx = k->X; \
            p->vy = k->Y; \
            p->vz = Z; \
            k++; \
        } \
    }
/* Make the three paths of a camera script: eye, point it looks at, lens and roll. */
void cameraMakePaths(CameraKey *keys, Path **eyeOut, Path **atOut, Path **lensOut, s32 timing, s32 count, u8 linked) {
    s32 cnt = count;
    SVECTOR *buf;
    SVECTOR *p;
    Path *eye;
    Path *at;
    Path *lens;
    CameraKey *k;
    PathPoint *src;
    PathPoint *d1;
    PathPoint *d2;
    s32 n;
    s32 i;

    if (cnt < 5) {
        n = 5;
    } else {
        n = cnt;
    }
    buf = memAlloc(n << 4, 0, 1);
    n <<= 7;
    n += sizeof(Path);
    eye = memAlloc(n, 1, 1);
    at = memAlloc(n, 1, 1);
    lens = memAlloc(n, 1, 1);
    eye->count = 0;
    at->count = 0;
    lens->count = 0;
    collect(atX, atY, k->atZ)
    splineLines(cnt, buf, pathAddLine, at);
    at->count++;
    pathMeasure(at);
    collect(x, y, k->z)
    splineLines(cnt, buf, pathAddLine, eye);
    eye->count++;
    pathMeasure(eye);
    collect(lens, roll, 0)
    splineLines(cnt, buf, pathAddLine, lens);
    lens->count++;
    pathMeasure(lens);
    n = eye->count - 1;
    if (eye->count == at->count && lens->count != eye->count) {
        errorStop();
    }
    switch (timing) {
    case 1:
        d1 = eye->points;
        src = at->points;
        d2 = lens->points;
        break;
    case 2:
        d2 = eye->points;
        d1 = at->points;
        src = lens->points;
        break;
    default:
        src = eye->points;
        d1 = at->points;
        d2 = lens->points;
        break;
    }
    if (n > 0) {
        i = 0;
        do {
            d1->t = src->t;
            d2->t = src->t;
            src++;
            d1++;
            d2++;
        } while (++i != n);
    }
    memFree(buf);
    *eyeOut = eye;
    *atOut = at;
    *lensOut = lens;
}

/* The camera's matrix: from eye to at. */
static inline void lookAt(SVECTOR *eye, SVECTOR *at, SVECTOR *up, MATRIX *m) {
    VECTOR a, z, x, y;
    s32 e;

    a.vx = at->vx - eye->vx;
    a.vy = at->vy - eye->vy;
    a.vz = at->vz - eye->vz;
    e = up->vx;
    y.vx = e;
    y.vy = up->vy;
    y.vz = up->vz;
    VectorNormal(&a, &z);
    OuterProduct12(&y, &z, &a);
    VectorNormal(&a, &x);
    OuterProduct12(&z, &x, &a);
    VectorNormal(&a, &y);
    if (m) e = 1; /* FAKE: leaves no code, decides registers */
    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;
    ApplyMatrix(m, eye, &a);
    gCameraMatrixNew = 1;
    gCameraMoveSpeed = 0;
    m->t[0] = -a.vx;
    m->t[1] = -a.vy;
    m->t[2] = -a.vz;
}

/* The camera matrix for the eye and the point it looks at. */
void cameraLook(void) {
    s32 x;
    SVECTOR up;
    SVECTOR rot;
    VECTOR d;
    MATRIX m;

    d.vx = gCameraLookAt.vx - gCameraPos.vx;
    d.vy = gCameraLookAt.vy - gCameraPos.vy;
    d.vz = gCameraLookAt.vz - gCameraPos.vz;
    x = -d.vx;
    rot.vy = ratan2(x, -d.vz);
    rot.vx = 0;
    rot.vz = gCameraRoll * 4;
    RotMatrix(&rot, &m);
    up.vx = 0;
    up.vy = 0x1000;
    up.vz = 0;
    ApplyMatrixSV(&m, &up, &gCameraUp);
    if (up.vy) x = 1; /* FAKE: leaves no code, decides registers */
    lookAt(&gCameraPos, &gCameraLookAt, &gCameraUp, &gCameraMatrixNext);
}

#define rotate(r, m, x, y, z) { \
    SVECTOR *r_ = r; \
    MATRIX *m_ = m; \
    (r)->vx = x; \
    (r)->vy = y; \
    (r)->vz = z; \
    RotMatrix(r_, m_); \
}
#define moveTo(m, x, y, z) \
    v.vx = x; \
    v.vy = y; \
    v.vz = z; \
    TransMatrix(m, &v);

extern MATRIX gCharPlaceMatrix;             /* not used afterwards */
extern SVECTOR gCharPlaces[];

/* Place and direction of a character, for cameras and effects. who is a "target point" of the effect editor
 * (docs/effect_commands.md): 1: caster, 2: target, 3: all casters, 4: all targets, 5: everybody, 7: the
 * middle of the arena, 8: what stands for the caster, 9 to 11: one caster, 12: what stands for the target,
 * 13 to 21: one target, 22: as 4, but on the ground, 23: the places of the targets, 24: the middle again
 * ("heso", the navel), 25 and 26: the side where the caster or the target is.
 * part: see actorAttachPoint. */
Actor *charPlace(MATRIX *m, s32 who, s32 part) {
    VECTOR v;
    SVECTOR r, c;
    Actor *ret = 0;
    Actor *o;
    BattleChar *q;
    s32 i, sum;

    c.vx = 0;
    c.vy = 0;
    c.vz = 0;
    switch (who) {
    case 7:
    case 0x18:
    zero:
        moveTo(m, 0, 0, 0)
        rotate(&r, m, 0, 0, 0)
        break;
    case 0x19:
        o = lookupCaster(0)->actor;
        goto side;
    case 0x1A:
        o = lookupTarget(0)->actor;
    side:
        if (o->pos.vx > 0) {
            moveTo(m, 0x800, 0, 0)
            rotate(&r, m, 0, 0, 0)
        } else {
            moveTo(m, -0x800, 0, 0)
            rotate(&r, m, 0, 0x800, 0)
        }
        break;
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        q = lookupTarget(who - 0xD);
        if (q == 0) {
            goto zero;
        }
        o = q->actor;
        actorAttachPoint(o, part, &c, m);
        rotate(&r, m, 0, o->rot.vy, 0)
        ret = o;
        break;
    case 0xA:
    case 0xB:
        q = lookupCaster(who - 9);
        if (q == 0) {
            goto zero;
        }
        o = q->actor;
        actorAttachPoint(o, part, &c, m);
        rotate(&r, m, 0, o->rot.vy, 0)
        ret = o;
        break;
    case 1:
    case 9:
        q = lookupCaster(0);
        if (q == 0) {
            goto zero;
        }
        o = q->actor;
        actorAttachPoint(o, part, &c, m);
        rotate(&r, m, 0, o->rot.vy, 0)
        ret = o;
        break;
    case 2:
    case 0xD:
        q = lookupTarget(0);
        if (q == 0) {
            goto zero;
        }
        o = q->actor;
        actorAttachPoint(o, part, &c, m);
        rotate(&r, m, 0, o->rot.vy, 0)
        ret = o;
        break;
    case 8:
        q = lookupCaster(-1);
    other:
        if (q == 0) {
            goto zero;
        }
        if (!(*(u8 *)&q->flags >> 7)) {
            o = q->actor;
            if (o != 0) {
                actorAttachPoint(o, part, &c, m);
                rotate(&r, m, 0, o->rot.vy, 0)
                ret = o;
            }
        } else {
            Particle *e = (Particle *)q->actor;    /* a particle stands for it */

            if ((e->res->flags & 0x3F) == 0x14) {
                actorAttachPoint(resourceData(e->res), part, &c, m);
                rotate(&r, m, 0, o->rot.vy, 0)     /* bug: nothing has set o */
                ret = o;
            } else {
                rotate(&r, m, 0, -ratan2(e->vz >> 4, e->vx >> 4), 0)
                m->t[0] = high(e->x);
                m->t[1] = high(e->y);
                m->t[2] = high(e->z);
            }
        }
        break;
    case 0xC:
        q = lookupTarget(-1);
        goto other;
    case 5: {
        SVECTOR max, min;

        i = 0;
        while ((q = lookupChar(i)) != 0) {
            actorAttachPoint(q->actor, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        pointsBox(gCharPlaces, i, &c, &max, &min);
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, 0, 0)
        break;
    }
    case 3: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((q = lookupCaster(i)) != 0) {
            o = q->actor;
            sum += o->rot.vy & 0xFFF;
            actorAttachPoint(o, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &c, &max, &min);
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, sum, 0)
        break;
    }
    case 4: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((q = lookupTarget(i)) != 0) {
            o = q->actor;
            sum += o->rot.vy & 0xFFF;
            actorAttachPoint(o, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &c, &max, &min);
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, sum, 0)
        break;
    }
    case 0x16: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((q = lookupTarget(i)) != 0) {
            o = q->actor;
            sum += o->rot.vy & 0xFFF;
            actorAttachPoint(o, part, &gCharPlaces[i], &gCharPlaceMatrix);
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &c, &max, &min);
        c.vy = 0;
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, sum, 0)
        break;
    }
    case 0x17: {
        SVECTOR max, min;

        sum = 0;
        i = 0;
        while ((q = lookupTarget(i)) != 0) {
            o = q->actor;
            sum += o->rot.vy & 0xFFF;
            gCharPlaces[i].vx = q->pos.vx;
            gCharPlaces[i].vy = q->pos.vy;
            gCharPlaces[i].vz = q->pos.vz;
            i++;
        }
        if (i == 0) {
            goto zero;
        }
        sum /= i;
        pointsBox(gCharPlaces, i, &c, &max, &min);
        c.vy = 0;
        moveTo(m, c.vx, c.vy, c.vz)
        rotate(gCharPlaces, m, 0, sum, 0)
        break;
    }
    }
    return ret;
}

/* Two functions here need much stack. With the stack in the scratchpad they go on with the big one:
 * they keep their arguments in memory, change the stack and call themselves. */
#define pushStack(top) __asm__ volatile ("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(top) : "$8", "memory")
#define popStack() __asm__ volatile ("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
extern MATRIX *gBetweenMatrix;
extern s8 gBetweenWho, gBetweenPart, gBetweenWho2, gBetweenPart2, gBetweenArg;
extern Actor *gBetweenResult;

/* The matrix of a character, or (who2 is not 0) one that reaches from the first to the second:
 * what is in it goes from one to the other, 0x1000 in it is the whole way. */
Actor *charPlaceBetween(MATRIX *m, s32 who, s32 part, s32 who2, s32 part2, s32 arg) {
    register u32 sp asm("$29");
    SVECTOR a;
    SVECTOR b;
    SVECTOR rot;
    MATRIX m2;
    VECTOR d;
    VECTOR sq;
    VECTOR scale;
    s32 len;
    s32 s;

    if (sp <= 0x1F80017F) {
        gBetweenMatrix = m;
        gBetweenWho = who;
        gBetweenPart = part;
        gBetweenWho2 = who2;
        gBetweenPart2 = part2;
        gBetweenArg = arg;
        if (gBigStackUses == 0) {
            pushStack(gBigStackTop);
        }
        gBigStackUses++;
        gBetweenResult = charPlaceBetween(gBetweenMatrix, gBetweenWho, gBetweenPart, gBetweenWho2, gBetweenPart2, gBetweenArg);
        gBigStackUses--;
        if (gBigStackUses == 0) {
            popStack();
        }
        if (gBigStackUses < 0) {
            gBigStackUses = 0;
        }
        return gBetweenResult;
    }
    if (who == 0) {
        *m = gNoRotation;
        m->t[2] = 0;
        m->t[1] = 0;
        m->t[0] = 0;
        return;    /* bug: whatever is in the register */
    }
    charPlace(m, who, part);
    if (who2 == 0) {
        return;    /* the result of charPlace is still there */
    }
    charPlace(&m2, who2, part2);
    a.vx = m->t[0];
    a.vy = m->t[1];
    a.vz = m->t[2];
    b.vx = m2.t[0];
    b.vy = m2.t[1];
    b.vz = m2.t[2];
    d.vy = b.vy - a.vy;
    d.vx = b.vx - a.vx;
    d.vz = b.vz - a.vz;
    Square0(&d, &sq);
    len = SquareRoot0(sq.vx + sq.vz);
    rot.vx = 0;
    rot.vy = -ratan2(d.vz, d.vx);
    rot.vz = ratan2(d.vy, (len << 1) >> 1);
    RotMatrix(&rot, m);
    if (rot.vz & 0x3FF) {
        rot.vz++;
    }
    s = (len << 13) / rcos(rot.vz);
    scale.vy = 0x1000;
    a.vx += b.vx;
    a.vy += b.vy;
    a.vz += b.vz;
    a.vx /= 2;
    a.vy /= 2;
    a.vz /= 2;
    scale.vx = s;
    scale.vz = s;
    m->t[0] = a.vx;
    m->t[1] = a.vy;
    m->t[2] = a.vz;
    ScaleMatrix(m, &scale);
}

/* n, an "attach point" of the editor: 0: where it stands, 1: its top, 2 to 0x21: bone n - 2, 0x22: the ground
 * below it, 0x23: its middle (not in the editor's list). */
void actorAttachPoint(Actor *actor, s32 n, SVECTOR *pos, MATRIX *m) {
    Actor *a = actor;
    VECTOR v;
    SVECTOR rot;
    s32 unused[2];
    s32 at;
    MATRIX *bone;

    memset(&rot, 0, sizeof(rot));
    if (a->other != 0) {
        a = a->other;
    }
    switch (n) {
    case 0:
        pos->vx = a->pos.vx >> 12;
        pos->vy = a->pos.vy >> 12;
        pos->vz = a->pos.vz >> 12;
        rot.vy = a->rot.vy;
        RotMatrix(&rot, m);
        break;
    case 1:
        pos->vx = a->pos.vx >> 12;
        pos->vy = (a->pos.vy >> 12) + a->top;
        pos->vz = a->pos.vz >> 12;
        rot.vy = a->rot.vy;
        RotMatrix(&rot, m);
        break;
    case 0x22:
        pos->vx = a->pos.vx >> 12;
        pos->vy = 0;
        pos->vz = a->pos.vz >> 12;
        rot.vy = a->rot.vy;
        RotMatrix(&rot, m);
        break;
    case 0x23:
        pos->vx = a->pos.vx >> 12;
        pos->vy = (a->pos.vy >> 12) + a->top / 2;
        pos->vz = a->pos.vz >> 12;
        rot.vy = a->rot.vy;
        RotMatrix(&rot, m);
        break;
    default:
        actorGetPoint(a, n - 2, &at, &bone);
        ApplyMatrixSV(bone, (SVECTOR *)at, pos);
        pos->vx += bone->t[0];
        pos->vy += bone->t[1];
        pos->vz += bone->t[2];
        *m = *bone;
        break;
    }
    v.vx = pos->vx;
    v.vy = pos->vy;
    v.vz = pos->vz;
    TransMatrix(m, &v);
}

/* Build a look-at matrix from eye, target and up vectors. */
void lookAtMatrix(MATRIX *m, SVECTOR *eye, SVECTOR *at, SVECTOR *up) {
    VECTOR d, z, x, y;

    d.vx = at->vx - eye->vx;
    d.vy = at->vy - eye->vy;
    d.vz = at->vz - eye->vz;
    y.vx = up->vx;
    y.vy = up->vy;
    y.vz = up->vz;
    VectorNormal(&d, &z);
    OuterProduct12(&y, &z, &d);
    VectorNormal(&d, &x);
    OuterProduct12(&z, &x, &d);
    VectorNormal(&d, &y);
    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;
    ApplyMatrix(m, eye, &d);
    m->t[0] = -d.vx;
    m->t[1] = -d.vy;
    m->t[2] = -d.vz;
}

/* End all camera scripts. */
void cameraScriptEndAll(void) {
    CameraTask *o;

    while ((o = gCameraTasks) != 0) {
        freePaths(o);
        cameraScriptUnlink(o);
        taskFree(o);
    }
    gCameraMoveSpeed = 0;
    gCameraMatrixNew = 0;
    gCameraScriptName = 0;
    gAttackLoaded = 0;
}

/* Start the camera script with this name, if there is one. */
void cameraScriptStartByName(s32 name) {
    Resource *r = resourceFind(0xC, name);

    if (r != 0) {
        cameraScriptStart(resourceData(r), name);
        gCameraMoveSpeed = 0;
    }
}

/* Is a camera script running? name 0: any. */
u8 cameraScriptRunning(s32 name) {
    CameraTask *o = gCameraTasks;

    if (o == 0) {
        return 0;
    }
    do {
        if (name == 0 || o->name == name) {
            return 1;
        }
        o = o->next;
    } while (o != 0);
    return 0;
}

/* Set the camera matrix. */
void cameraSetMatrix(MATRIX *m) {
    gCameraMatrixNext = *m;
    gCameraMatrixNew = 1;
}

/* This one takes over the camera; it comes back to the others later. */
void cameraScriptPush(CameraTask *o) {
    freeAllPaths(o->next = gCameraTasks);
    gCameraTasks = o;
}

/* Take it out of the list. */
void cameraScriptUnlink(CameraTask *o) {
    CameraTask *p = gCameraTasks;
    CameraTask *prev = 0;
    CameraTask *next;

    while (p != 0) {
        if (p == o) {
            if (prev != 0) {
                prev->next = p->next;
            } else {
                next = p->next;
                freeAllPaths(gCameraTasks);
                gCameraTasks = next;
            }
            break;
        }
        prev = p;
        p = p->next;
    }
    if (p == 0) {
        errorPrint(gUnlinkCamText);
    }
}

/* End all with this script. */
void cameraScriptEnd(Resource *r) {
    CameraTask *o;

restart:
    o = gCameraTasks;
    while (o != 0) {
        if (o->name == r->name || o->script == resourceData(r)) {
            freePaths(o);
            cameraScriptUnlink(o);
            taskFree(o);
            goto restart;
        }
        o = o->next;
    }
}

/* Start this camera script. */
void cameraScriptStartRes(Resource *r) {
    cameraScriptStart(resourceData(r), r->name);
    gCameraMoveSpeed = 0;
}

/* End those that belong to `name`. */
void cameraScriptEndByName(s32 name) {
    Resource *r = 0;

    while ((r = resourceFindNext(r, 0xC, name)) != 0) {
        cameraScriptEnd(r);
    }
}

/* Give back the paths of all camera tasks. */
void cameraFreePaths(void) {
    freeAllPaths(gCameraTasks);
}

/* Let the camera glide to another place; speed: 256 is at once. */
void cameraMoveTo(SVECTOR *eye, SVECTOR *at, s32 lens, s32 speed) {
    gCameraMoveEye.vx = eye->vx;
    gCameraMoveEye.vy = eye->vy;
    gCameraMoveEye.vz = eye->vz;
    gCameraMoveLens = lens;
    gCameraMoveTarget.vx = at->vx;
    gCameraMoveTarget.vy = at->vy;
    gCameraMoveTarget.vz = at->vz;
    gCameraMoveSpeed = speed;
}

/* Move a by speed / 256 of the way to b; returns how far that was. */
s32 cameraMovePoint(SVECTOR *a, SVECTOR *b, s32 speed) {
    VECTOR d;
    VECTOR sq;

    d.vx = (b->vx - a->vx) * speed / 256;
    d.vy = (b->vy - a->vy) * speed / 256;
    d.vz = (b->vz - a->vz) * speed / 256;
    a->vx += d.vx;
    a->vy += d.vy;
    a->vz += d.vz;
    Square0(&d, &sq);
    return SquareRoot0(sq.vx + sq.vy + sq.vz);
}

/* m is the camera matrix from now on; what the scripts have changed gets into it. */
void cameraUse(void *m) {
    u8 unused[0x60];

    if (gCameraMatrixNew != 0) {
        *(MATRIX *)m = gCameraMatrixNext;
    }
    gCameraMatrixNew = 0;
    gCameraMatrix = m;
    if (gCameraLensNew != 0) {
        gCameraLens = gCameraLensNew;
        fogSetNearFar(gFogNear, gFogFar, gCameraLens);
        SetGeomScreen(gCameraLens);
        gCameraLensNew = 0;
    }
}

/* Projection distance, from the next frame on. */
void cameraSetLens(s32 h) {
    gCameraLensNew = h;
}

/* The task of a camera script. */
void cameraScriptTask(CameraTask *o) {
    s32 speed;
    s32 unused[2];
    s16 length = o->script->length;

    if (length != 0) {
        speed = 0x40000 / length;
        speed >>= 6;
    } else {
        speed = 0;
    }
    o->time += speed * gFrames;
    if (o->time >= 0x1000) {
        if (gCameraTasks == o) {
            o->time = 0xFFF;
            cameraScriptStep(o);
        }
        freePaths(o);
        cameraScriptUnlink(o);
        taskFree(o);
    }
    if (gCameraTasks == o && gFrames != 0) {
        cameraScriptStep(o);
    }
}

/* This one takes over the camera; the others are forgotten. */
void cameraScriptReplace(CameraTask *o) {
    freeAllPaths(gCameraTasks);
    gCameraTasks = o;
}

/* Put it at the end of the list. */
void cameraScriptAppend(CameraTask *o) {
    CameraTask *last = lastTask();

    if (last != 0) {
        last->next = o;
    } else {
        freeAllPaths(gCameraTasks);
        gCameraTasks = o;
    }
    o->next = 0;
}

/* A camera script from a file is ready as it is. */
void cameraFromFile(void) {
}

/* Load the pictures of a file. Type 0x1100: picture, 0x1101: colors, each with its own way to place it:
 * 1: at (x, y) with the offset from the file, 2: the place from the file moved by (x, y), others: as the file says. */
s32 imagesLoad(void *file, s16 how, s16 x, s16 y, s16 clutHow, s16 clutX, s16 clutY) {
    RECT r;
    s32 i, n, type;
    u16 *p;

    if (file == 0) {
        return 1;
    }
    n = *(s32 *)file;
    p = (u16 *)((u8 *)file + (n * 4 + 4));
    for (i = 0; i < n; i++) {
        type = *(s32 *)p;
        p += 2;
#define load(how, x0, y0) \
            switch ((s16)how) { \
            case 1: \
                r.x = x0 + p[2]; \
                r.y = y0 + p[3]; \
                break; \
            case 2: \
                r.x = x0 + p[0] + p[2]; \
                r.y = y0 + p[1] + p[3]; \
                break; \
            default: \
                r.x = p[0] + p[2]; \
                r.y = p[1] + p[3]; \
                break; \
            } \
            p += 4; \
            r.w = *p++; \
            r.h = *p++; \
            LoadImage(&r, p); \
            p += r.w * r.h;
        if (type == 0x1100) {
            load(how, x, y)
        } else if (type == 0x1101) {
            load(clutHow, clutX, clutY)
        } else {
            return 1;
        }
    }
    return 0;
}

/* Load a picture (TIM) to where the file says. */
void timLoad(s32 *tim) {
    RECT unused;
    s32 *p = tim + 2;

    if (tim[1] & 8) {
        p = (s32 *)((u8 *)p + tim[2]);
        LoadImage((RECT *)(tim + 3), tim + 5);
    }
    tim = p;
    LoadImage((RECT *)(tim + 1), tim + 3);
}

/* The same to another place; 0, 0: where the file says. */
void timLoadAt(void *file, s32 clutX, s32 clutY, s32 x, s32 y) {
    RECT r;
    Tim *tim = file;
    TimBlock *block = &tim->first;

    if (tim->flags & 8) {
        block = (TimBlock *)((u8 *)block + block->size);
        r = tim->first.place;
        if (clutX | clutY) {
            r.x = clutX;
            r.y = clutY;
        }
        LoadImage(&r, tim->first.data);
    }
    clutX = (s32)block; /* FAKE: decides registers */
    r = ((TimBlock *)clutX)->place;
    if (x | y) {
        r.x = x;
        r.y = y;
    }
    LoadImage(&r, ((TimBlock *)clutX)->data);
}

/* Reads a packed file bit by bit. */
typedef struct {
    u8 *src;
    u8 mask;          /* the next bit */
    s32 byte;
    s32 count;        /* bytes so far */
} BitReader;
extern u8 instructionCacheFill[];     /* code that is not needed any more: the window */
extern char gInputBitText[];             /* "Fatal error in InputBit!" */
extern char gTaskMemoryName[];             /* "ym effect work" */

/* The test for the end is from a program that reads with getc: a byte is never -1. */
#define nextByte(b) \
    if (b->mask == 0x80) { \
        b->byte = *b->src++; \
        if (b->byte == -1) { \
            errorPrint(gInputBitText); \
        } \
        b->count++; \
    }

/* The next bit; not 0 if it is set. */
static inline s32 readBit(BitReader *b) {
    s32 r;

    nextByte(b)
    r = b->byte & b->mask;
    b->mask >>= 1;
    if (b->mask == 0) {
        b->mask = 0x80;
    }
    return r;
}

/* The next n bits, the highest one first. */
static inline u32 readBits(BitReader *b, s32 n) {
    u32 bit = 1 << (n - 1);
    u32 r = 0;

    while (bit != 0) {
        nextByte(b)
        if (b->byte & b->mask) {
            r |= bit;
        }
        bit >>= 1;
        b->mask >>= 1;
        if (b->mask == 0) {
            b->mask = 0x80;
        }
    }
    return r;
}

/* Unpack (LZSS). Bit 1: a byte follows; 0: 12 bits for the place in the window, 4 for the length. */
void lzssUnpack(BitReader *b, u8 *dst) {
    u8 *out = dst;
    s32 at;
    u8 *window = instructionCacheFill;
    s32 c, from, n, i;

    b->src += 0xC;
    at = 1;
    while (1) {
        if (readBit(b) != 0) {
            c = readBits(b, 8);
            *out++ = c;
            window[at] = c;
            at = (at + 1) & 0xFFF;
        } else {
            from = readBits(b, 12);
            if (from == 0) {
                break;
            }
            n = readBits(b, 4) + 1;
            for (i = 0; i <= n; i++) {
                c = window[(from + i) & 0xFFF];
                *out++ = c;
                window[at] = c;
                at = (at + 1) & 0xFFF;
            }
        }
    }
}

/* Begin to read bits at src. */
static inline void startReader(void *src, BitReader *b) {
    b->src = src;
    b->byte = 0;
    b->mask = 0x80;
    b->count = 0;
}

/* Unpack to memory that is there already. */
void unpackTo(void *src, u8 *dst) {
    BitReader b;

    startReader(src, &b);
    lzssUnpack(&b, dst);
}

/* Unpack to new memory. */
Resource *unpackNew(void *src, s32 owner) {
    BitReader b;
    void *dst = memAlloc(unpackedSize(src), owner, 1);

    startReader(src, &b);
    lzssUnpack(&b, dst);
    return dst;
}

/* Size when it is unpacked. */
u32 unpackedSize(void *file) {
    return ((u32 *)file)[1];
}

/* Always 0. */
s32 unpackNothing(void) {
    return 0;
}

/* The next bit. */
s32 bitReaderBit(BitReader *b) {
    return readBit(b) != 0;
}

/* The next n bits. */
u32 bitReaderBits(BitReader *b, s32 n) {
    return readBits(b, n);
}

/* Start to read. */
void bitReaderStart(void *src, BitReader *b) {
    startReader(src, b);
}

/* How loud and from where a sound of a particle comes: 0 to 0x7F, 0x40 to 0xC0 for left to right. */
void particleSoundPlace(Particle *o, s32 *pan, s32 *volume) {
    SVECTOR v;
    VECTOR sq, t;
    s32 dist, h, vol, x;

    v.vx = o->x >> 16;
    v.vy = o->y >> 16;
    v.vz = o->z >> 16;
    ApplyMatrix(gCameraMatrix, &v, &t);
    t.vx += gCameraMatrix->t[0];
    t.vy += gCameraMatrix->t[1];
    t.vz += gCameraMatrix->t[2];
    Square0(&t, &sq);
    dist = SquareRoot0(sq.vx + sq.vy + sq.vz);
    if (dist > 0x4000) {
        vol = 0;
    } else {
        vol = (0x4000 - dist) * 127 / 0x4000;
    }
    if (__builtin_abs(t.vz) < (h = gCameraLens) >> 2) {
        t.vz = h >> 2;
    }
    x = t.vx * h / __builtin_abs(t.vz);
    if (x < 0) {
        if (x < -320) {
            x = 0x40;
        } else {
            x += 320;
            x = x * 127 / 320;
            x >>= 1;
            x += 0x40;
        }
    } else if (x > 320) {
        x = 0xC0;
    } else {
        x = x * 127 / 320;
        x >>= 1;
        x += 0x80;
    }
    *pan = x;
    if (flag(o, PF_FAR)) {
        vol = 0x7F;
    }
    *volume = vol;
}

void taskDrawNothing(void);
extern Task *gTaskLastBeforeFree;              /* the last one with free memory before it, 0: not known */
extern Task *gTaskMemoryEnd;              /* the end of the task memory */
extern s32 gTaskCount;                /* how many tasks there are */
#define taskAt(n) ((Task *)((n) * 4 + (u32)gTaskMemory))
#define taskIndex(p) (((u32)(p) - (u32)gTaskMemory) >> 2)
#define TASK_HEAD 0xC

/* Bytes from a to b. */
static inline s32 distance(u32 a, u32 b) { return b - a; }

/* Memory comes from the end of a free piece, looking from the back to the front. */
void *taskAlloc(s32 size, void *func) {
    Task *p, *next, *r;
    s32 i;

    if (size & 3) {
        size &= ~3;
        size += 4;
    }
    if (gTaskLastBeforeFree != 0) {
        p = taskAt(gTaskLastBeforeFree->next);
    } else {
        gTaskLastBeforeFree = (Task *)(gTaskMemory + 1);
        p = taskAt(gTaskLastBeforeFree->next);
    }
again:
    for (;;) {
        i = p->prev;
        if (i == 0) {
            if (gTaskLastBeforeFree != 0) {
                p = gTaskMemoryEnd;
                gTaskLastBeforeFree = 0;
                goto again;
            }
            return 0;
        }
        p = taskAt(i);
        if (p->used) {
            continue;
        }
        next = taskAt(p->next);
        if (distance((u32)p->data, (u32)next) < size) {
            continue;
        }
        gTaskCount++;
        r = (Task *)((u8 *)taskAt(p->next) - (size + TASK_HEAD));
        if (r != p) {
            if ((u32)r - (u32)p >= TASK_HEAD) {
                r->next = taskIndex(next);
                gTaskLastBeforeFree = p;
                r->prev = taskIndex(p);
                next->prev = taskIndex(r);
                p->next = taskIndex(r);
                p = r;
            } else {
                gTaskLastBeforeFree = 0;
            }
        } else {
            gTaskLastBeforeFree = 0;
        }
        p->func = func;
        p->draw = taskDrawNothing;
        p->used = 1;
        return p->data;
    }
}

/* Its memory joins the free pieces next to it. */
void taskFree(void *task) {
    Task *o = (Task *)((u8 *)task - TASK_HEAD);
    Task *p, *next;

    gTaskLastBeforeFree = o;
    o->used = 0;
    gTaskCount--;
    if (o->prev != 0) {
        u32 base = (u32)gTaskMemory;

        p = (Task *)(o->prev * 4 + base);
        if (!p->used) {
            p->next = o->next;
            next = (Task *)(o->next * 4 + base);
            next->prev = ((u32)p - base) >> 2;
            o = p;
        }
    }
    {
        u32 base = (u32)gTaskMemory;

        next = (Task *)(o->next * 4 + base);
        if (!next->used) {
            o->next = next->next;
            next = (Task *)(next->next * 4 + base);
            next->prev = ((u32)o - base) >> 2;
        }
    }
}

extern MATRIX *gParticleStartMatrix;            /* for what is made now: the matrix its script starts with */
extern Resource *gParticleSyncGen;          /* PTC_BORN_SYNC: a generator that starts together with the particle */
extern MATRIX gParticleMadeMatrix;
Particle *particleMake(ParticleGen *);

/* PTC_HARITUKE ("stick it on"): the script starts at a character, see charPlaceBetween. */
typedef struct {
    u16 head;
    u8 who, part, who2, part2;
    s16 how;          /* 2: PTC_SCALE_* are for size 0x1000, 4: everything is */
} AttachCommand;
void particleFirstFrame(void *);

/* Make a particle, and those its script says come with it. */
Particle *particleMakeAll(ParticleGen *gen) {
    SVECTOR rot;
    Particle *o;
    AttachCommand *k;

    gParticleSyncGen = 0;
    o = particleMake(gen);
    if (gParticleSyncGen != 0) {
        k = particleFindCommand(gen->script, PTC_HARITUKE);
        if (k != 0) {
            charPlaceBetween(&gParticleMadeMatrix, k->who, k->part, k->who2, k->part2, 0);
        } else {
            rot.vx = 0;
            rot.vy = -ratan2(o->vz >> 4, o->vx >> 4);
            rot.vz = 0;
            RotMatrix(&rot, &gParticleMadeMatrix);
        }
        gParticleMadeMatrix.t[0] = high(o->x);
        gParticleMadeMatrix.t[1] = high(o->y);
        gParticleMadeMatrix.t[2] = high(o->z);
        gParticleStartMatrix = &gParticleMadeMatrix;
        while (gParticleSyncGen != 0) {
            s32 i = 0;

            gen = resourceData(gParticleSyncGen);
            gParticleSyncGen = 0;
            for (; i <= gen->more; i++) {
                Particle *n = particleMake(gen);

                if (n == 0) {
                    break;
                }
                taskSetFunc(n, particleFirstFrame);
                if (n->life == 0) {
                    particleEnd(n);
                } else {
                    if (flag(o, PF_GIVE_ROT)) {
                        n->rotX = o->rotX;
                        n->rotY = o->rotY;
                        n->rotZ = o->rotZ;
                    }
                    if (flag(o, PF_GIVE_SPEED)) {
                        n->vx = o->vx;
                        n->vy = o->vy;
                        n->vz = o->vz;
                    }
                    if (flag(o, PF_GIVE_SCALE)) {
                        n->scaleX = o->scaleX;
                        n->scaleY = o->scaleY;
                        n->scaleZ = o->scaleZ;
                    }
                    if (flag(o, PF_GIVE_COLOR)) {
                        n->fineColor.v[0] = o->fineColor.v[0];
                        n->fineColor.v[1] = o->fineColor.v[1];
                        n->fineColor.v[2] = o->fineColor.v[2];
                    }
                    particleTask(n);
                }
            }
            gParticleStartMatrix = 0;
        }
    }
    return o;
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_8002FE30", gInputBitText);

INCLUDE_RODATA("asm/nonmatchings/game/unk_8002FE30", gTaskMemoryName);

/* A sine wave over the time of the generator. */
typedef struct {
    s16 size, speed, phase, pad;
} Wave;
/* A command of a particle script. */
typedef struct {
    s16 head;         /* CommandHead */
    s16 v[9];         /* or up to three Wave */
} ParticleCommand;

/* A larger particle, for flags 2 and 0x200 of the generator; without the latter it ends before pathMatrix. */
typedef struct {
    Particle p;
    union {
        u32 w;        /* 0x94, DRAW_* for modelDrawFlags */
        s16 h[2];
        struct {
            u32 scroll : 1, mix : 1, r2 : 11;
            u32 curve : 3;       /* for mixTime, see curveTime */
            u32 upright : 1;     /* the camera only turns it around the vertical axis */
            u32 facing : 1;      /* that axis, too, does not turn: it always shows its front */
            u32 r18 : 1;
            u32 grow : 1;        /* growMore is used */
            u32 turn : 1;        /* turnMore is used */
            u32 move : 1;        /* draw the character that goes with it */
            u32 r22 : 10;
        } b;
    } draw;
    Resource *mixWith;            /* 0x98, PTC_LMIME: the other model */
    u16 mixTime, mixSpeed;
    RECT window;                  /* 0xA0, PTC_LUV_SCROLL */
    s32 scrollX, scrollY;         /* << 8 */
    s32 scrollSpeedX, scrollSpeedY;
    u16 growPart[3];              /* 0xB8, PTC_SCALE_GRA: more bits for scaleStepX, Y, Z */
    s16 growMore[3];              /* what is added to them */
    u16 turnPart[3];              /* 0xC4, PTC_ROT_GRA: the same for turnX, Y, Z */
    s16 turnMore[3];
    PathData *path;               /* 0xD0, PTC_PPATHLINE */
    s16 motionSpeed;              /* 0xD4 */
    s16 padD6;
    MATRIX pathMatrix;            /* 0xD8 */
    s16 pathCurve, pathLife;
} ParticleEx;
typedef struct { HeldItem h[2]; } HeldItems;

/* GTE code in the form of the library's own header: the address goes to $12 first. */
#define ASM(code) __asm__ volatile (code : : : "$12", "$13", "$14", "$15")
#define ASM_M(code) __asm__ volatile (code : : : "$12", "$13", "$14", "$15", "memory")
#define ASM_REG(reg, r) __asm__ volatile ("addu $" #reg ", %0, $0" : : "r"(r) : "$12", "$13", "$14", "$15")
#define gteLddp(r0) { ASM_REG(12, r0); ASM("mtc2 $12, $8"); }
#define gteLdsv(r0) { ASM_REG(12, r0); ASM("lhu $13, 0($12); lhu $14, 2($12); lhu $15, 4($12); mtc2 $13, $9; mtc2 $14, $10; mtc2 $15, $11"); }
#define gteStsv(r0) { ASM_REG(12, r0); ASM_M("mfc2 $13, $9; mfc2 $14, $10; mfc2 $15, $11; sh $13, 0($12); sh $14, 2($12); sh $15, 4($12)"); }
#define gteLdlvl(r0) { ASM_REG(12, r0); ASM("lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)"); }
#define gteStlvl(r0) { ASM_REG(12, r0); ASM_M("swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)"); }
#define gteGpf12() __asm__ volatile ("nop; nop; gpf 1")
#define gteGpf0() __asm__ volatile ("nop; nop; gpf 0")

extern void *gParticleDrawFuncs[];            /* what draws a particle: by the type of the resource */
extern s16 gParticleVoice;                /* the voice for the last sound, a bit */
extern VECTOR gParticleStart;             /* where the last one started */
void ScaleMatrixL(MATRIX *m, VECTOR *v);
void genUnlink(ParticleGen *);
s32 waveValue(Wave *, ParticleGen *);
void particleDrawModelTwice(ParticleEx *);
void particleDrawPicturesTwice(Particle *);

/* Address in two halves. When there is none yet, the name comes after it. */
#define pointerArg(n) ((void *)((u16)k->v[n] | ((u16)k->v[(n) + 1] << 16)))
#define setPointerArg(n, type, name) { u32 p_ = (u32)resourceFind(type, name); k->v[n] = p_; k->v[(n) + 1] = p_ >> 16; }
#define findNamed(type) if (pointerArg(1) == 0) { if (pointerArg(3) != 0) setPointerArg(1, type, (u32)pointerArg(3)) }
#define byteArg(n) (((u8 *)k)[(n) + 2])
#define wave(n) waveValue((Wave *)&k->v[n], a)
#define addRandom(d, max, shift) t = d; if (max) t += ((rand() & 0xFFFF) * max) >> shift; d = t;
#define random(max) ((max) ? ((rand() & 0xFFFF) * (max)) >> 16 : 0)
#define resize(v) { gteLddp(size); gteLdsv(v); gteGpf12(); gteStsv(&s); }

/* Make a particle: run the script of the generator (docs/effect_commands.md, "particle codes"). */
Particle *particleMake(ParticleGen *a) {
    MATRIX m, m2;
    SVECTOR s, rt;
    VECTOR v;
    SVECTOR p, ac;
    CommandHead head;
    s32 pan, volume;
    Particle *o;
    ParticleEx *x;
#define large ((ParticleEx *)o)
    MATRIX *mt;
    ParticleCommand *k;
    PathData *path;
    Resource *r;
    s32 t, n;
    s32 z;
    u16 *hp;
    s32 cnt;
    u8 ex;            /* there is room for the fields of ParticleEx */
    u8 turns = 0;
    u8 grows = 0;
    u16 size = 0;

    mt = gParticleStartMatrix;
    if ((a->flags >> 10) & 1) {
        gTaskLastBeforeFree = taskAt(gTaskMemoryEnd->prev);
    }
    ex = (a->flags >> 9) & 1;
    if (ex) {
        o = taskAlloc(sizeof(ParticleEx), particleTask);
        x = large;
        x->path = 0;
    } else {
        ex = (a->flags >> 1) & 1;
        if (ex) {
            o = taskAlloc(0xD8, particleTask);
            x = large;
            x->path = 0;
        } else {
            o = taskAlloc(sizeof(Particle), particleTask);
        }
    }
    if (o == 0) {
        return 0;
    }
    o->gen = a;
    o->drag = 0;
    o->after = 0;
    o->trail = 0;
    k = (ParticleCommand *)a->script;
    while (k != 0) {
        hp = (u16 *)&head;
        *hp = k->head;
        if (head.code == 0) {
            break;
        }
        switch (head.code) {
        case PTC_VECTOL:
            s.vx = k->v[0];
            s.vy = k->v[1];
            s.vz = k->v[2];
            s.vx += rand() % (k->v[3] + 1) - k->v[3] / 2;
            s.vy += rand() % (k->v[4] + 1) - k->v[4] / 2;
            s.vz += rand() % (k->v[5] + 1) - k->v[5] / 2;
            RotMatrix(&s, &m);
            v.vx = o->vx >> 12;
            v.vy = o->vy >> 12;
            v.vz = o->vz >> 12;
            Square0(&v, &v);
            v.vx = SquareRoot0(v.vx + v.vz + v.vy);
            v.vy = 0;
            v.vz = 0;
            ApplyMatrixLV(&m, &v, &v);
            if (mt != 0) ApplyMatrixLV(mt, &v, &v);
            o->vx = v.vx << 12;
            o->vy = v.vy << 12;
            o->vz = v.vz << 12;
            break;
        case PTC_EXTEND_CASTER:
            if (o->res == 0) {
                break;
            }
            if ((o->res->flags & 0x3F) == 0x14) {
                otherCasterSet(resourceData(o->res), 0);
            } else {
                otherCasterSet((Actor *)o, 1);
            }
            o->flags |= 1 << PF_CLEAN_UP;
            break;
        case PTC_EXTEND_TARGET:
            if (o->res == 0) {
                break;
            }
            if ((o->res->flags & 0x3F) == 0x14) {
                otherTargetSet(resourceData(o->res), 0);
            } else {
                otherTargetSet((Actor *)o, 1);
            }
            o->flags |= 1 << PF_CLEAN_UP;
            break;
        case PTC_PPATHLINE:
            if (ex == 0) break;
            findNamed(0x18)
            if (pointerArg(1) == 0) {
                break;
            }
            path = resourceData(pointerArg(1));
            if (mt != 0) {
                large->pathMatrix = *mt;
            } else {
                charPlaceBetween(&large->pathMatrix, path->who, path->part, path->who2, path->part2, 0);
            }
            x->path = path;
            large->pathCurve = k->v[0];
            large->pathLife = o->life;
            pathAt(path->path, 0, &s);
            ApplyMatrixSV(&large->pathMatrix, &s, &s);
            s.vx += large->pathMatrix.t[0];
            s.vy += large->pathMatrix.t[1];
            s.vz += large->pathMatrix.t[2];
            o->x = s.vx << 16;
            o->y = s.vy << 16;
            o->z = s.vz << 16;
            break;
        case PTC_GPATHLINE:
            findNamed(0x18)
            if (pointerArg(1) == 0) break;
            path = resourceData(pointerArg(1));
            if (mt == 0) {
                charPlaceBetween(&path->m, path->who, path->part, path->who2, path->part2, 0);
            }
            if (a->length != 0) {
                pathAt(path->path, curveTime(((a->time - a->start) << 12) / a->length, k->v[0] & 7), &s);
                if (mt == 0) {
                    ApplyMatrixSV(&path->m, &s, &s);
                    s.vx += path->m.t[0];
                    s.vy += path->m.t[1];
                    s.vz += path->m.t[2];
                } else {
                    ApplyMatrixSV(mt, &s, &s);
                    s.vx += mt->t[0];
                    s.vy += mt->t[1];
                    s.vz += mt->t[2];
                }
                o->x = s.vx << 16;
                o->y = s.vy << 16;
                o->z = s.vz << 16;
            }
            break;
        case PTC_ACCELE:
            o->drag = k->v[0];
            if (k->v[1] != 0) {
                o->drag += rand() % k->v[1];
            }
            break;
        case PTC_EXPLODE:
            v.vx = o->x - gParticleStart.vx;
            v.vy = o->y - gParticleStart.vy;
            v.vz = o->z - gParticleStart.vz;
            v.vx >>= 16;
            v.vy >>= 16;
            v.vz >>= 16;
            VectorNormal(&v, &v);
            gteLddp((u16)k->v[0]);
            gteLdlvl(&v);
            gteGpf12();
            gteStlvl(&v);
            v.vx <<= 3;
            v.vy <<= 3;
            v.vz <<= 3;
            o->vx += v.vx;
            o->vy += v.vy;
            o->vz += v.vz;
            break;
        case PTC_BOUND_RATE:
            o->bounce = byteArg(0);
            break;
        case PTC_BOUND_OFFSET:
            o->ground = k->v[0];
            break;
        case PTC_REBORN:
            findNamed(0xA)
            o->after = pointerArg(1);
            break;
        case PTC_BORN_SYNC:
            findNamed(0xA)
            gParticleSyncGen = pointerArg(1);
            break;
        case PTC_MOVE_SYNC:
            findNamed(0xA)
            o->trail = pointerArg(1);
            break;
        case PTC_REF_MATRIX:
            if (pointerArg(1) != 0) {
                mt = pointerArg(1);
            }
            break;
        case PTC_HARITUKE: {
            Actor *actor;

            z = (s32)&m2;    /* FAKE: decides registers */
            mt = (MATRIX *)z;
            actor = charPlaceBetween((MATRIX *)z, byteArg(0), byteArg(1), byteArg(2), byteArg(3), 0);
            if (actor != 0) {
                z = (u16)k->v[2];
                if (z & 2) {
                    size = actor->effectSize;
                }
                if (z & 4) {
                    v.vx = actor->effectSize;
                    v.vy = actor->effectSize;
                    v.vz = actor->effectSize;
                    ScaleMatrix(mt, &v);
                }
            }
            break;
        }
        case PTC_LENGE:
            t = k->v[0];
            n = k->v[1];
            if (k->v[5] != 0) n += a->time * k->v[5] / 2048;
            if (k->v[6] != 0) {
                t += a->time * k->v[6] / 2048;
            }
            {
                s32 r = (rand() & 0x7FFF) * t;

                r >>= 15;
                s.vx = (n + r) << gGteShift;
            }
            s.vy = 0;
            s.vz = 0;
            rt.vx = rand();
            rt.vy = rand();
            rt.vz = 0;
            RotMatrix_gte(&rt, &m);
            v.vx = k->v[2];
            v.vy = k->v[3];
            v.vz = k->v[4];
            ScaleMatrixL(&m, &v);
            ApplyMatrix(&m, &s, &v);
            if (mt != 0) {
                s.vx = v.vx;
                s.vy = v.vy;
                s.vz = v.vz;
                ApplyMatrix(mt, &s, &v);
            }
            o->x += v.vx << 16;
            o->y += v.vy << 16;
            o->z += v.vz << 16;
            break;
        case PTC_LSTATUS:
            if (ex == 0) break;
            x->draw.h[0] = k->v[1];
            x->draw.h[1] = k->v[2];
            x->draw.b.mix = 0;
            x->draw.b.scroll = 0;
            o->flags |= 1 << PF_DRAW;
            break;
        case PTC_LMIME:
            if (ex == 0) {
                break;
            }
            if (pointerArg(3) == 0) { if (pointerArg(5) != 0) setPointerArg(3, 0xE, (u32)pointerArg(5)) }
            x->mixWith = pointerArg(3);
            x->mixTime = 0;
            x->mixSpeed = k->v[1];
            x->draw.b.curve = (u16)k->v[0];
            if (x->mixWith != 0) {
                x->draw.b.mix = 1;
            }
            break;
        case PTC_MOTION_STATUS: {
            Actor *actor;

            if (o->res == 0) break;
            if ((o->res->flags & 0x3F) != 0x14) {
                break;
            }
            cnt = k->v[3];
            r = o->res;
            if (((r->flags >> 8) & 0x3F) == 0) {
                n = r->name;
                while ((r = resourceFindNext(r, 0x14, n)) != 0) {
                    if (((r->flags >> 8) & 0x3F) != 0) {
                        break;
                    }
                }
                if (r != 0) {
                    o->res = r;
                    ((u16 *)particleFindCommand(a->script, PTC_GRA_RESOURCE))[2] = (u32)r;
                    ((u16 *)particleFindCommand(a->script, PTC_GRA_RESOURCE))[3] = (u32)r >> 16;
                }
            }
            actor = resourceData(o->res);
            if (byteArg(3) != 0) {
                Actor *q = actorCreate(actor->model, 0);

                q->tpage = actor->tpage;
                q->clut = actor->clut;
                actorStartMotion(q, 0, 0);
                actorUpdateMotion(q);
                actorBoneMatrices(q);
                actorWorldMatrices(q);
                *(HeldItems *)q->held = *(HeldItems *)actor->held;
                o->res = resourceWrap(0x14, o->res->name, q);
                actor = q;
                o->flags |= 1 << PF_OWN_ACTOR;
                o->flags |= 1 << PF_CLEAN_UP;
            }
            if (byteArg(2) != 0) {
                actorSetFlags(actor, 0x100);
            } else {
                actorClearFlags(actor, 0x100);
            }
            if (byteArg(1) != 0) {
                actorSetFlags(actor, ACTOR_SHADOW);
            } else {
                actorClearFlags(actor, ACTOR_SHADOW);
            }
            if (byteArg(0) != 0) {
                actor->loop = 1;
            } else {
                actor->loop = 0;
            }
            actor->flags &= 0xFFFE;
            x->motionSpeed = k->v[2];
            if (cnt == 0) {
                cnt = 1;
            }
            actorStartMotion(actor, o->pictureTime, cnt);
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
            break;
        }
        case PTC_LUV_SCROLL:
            if (ex == 0) {
                break;
            }
            x->scrollX = 0;
            x->scrollY = 0;
            x->scrollSpeedX = k->v[4];
            x->scrollSpeedY = k->v[5];
            x->window = *(RECT *)&k->v[0];
            x->draw.b.scroll = 1;
            break;
        case PTC_STATUS:
            ((s16 *)&o->flags)[0] = k->v[1];
            ((s16 *)&o->flags)[1] = k->v[2];
            if (flag(o, PF_BOUNCE)) {
                o->bounce = 0xFF;
                o->ground = 0;
            }
            break;
        case PTC_PTN_CHANGE_INTERVAL:
            o->pictureTime = o->pictureLeft = byteArg(0);
            break;
        case PTC_GRA_RESOURCE:
            if (pointerArg(1) == 0) setPointerArg(1, k->v[5], (u32)pointerArg(3))
            o->number = k->v[0];
            if ((o->res = pointerArg(1)) == 0) break;
            taskSetDraw(o, gParticleDrawFuncs[k->v[5]]);
            if ((s32)(o->flags & 7) < 5) {
                break;
            }
            switch (k->v[5]) {
            case 0x11: {
                s32 i, j;
                Particle *q;
                u8 c;

                j = 0;
                o->flags |= 1 << PF_CLEAN_UP;
                for (i = 0; i != 3; i++, j++) {
                    if (gLights[i].brightness == 0) {
                        break;
                    }
                }
                c = 2;
                if (i != 3) {
                    c = j;
                }
            again:
                q = 0;
                while ((q = taskFindNext(q, particleTask)) != 0) {
                    if (q != o && q->res == o->res && q->number == c) {
                        particleEnd(q);
                        goto again;
                    }
                }
                o->number = c;
                break;
            }
            case 0x16:
                gParticleVoice <<= 1;
                if (gParticleVoice > 0x100) {
                    gParticleVoice = 1;
                }
                o->number = gParticleVoice;
                particleSoundPlace(o, &pan, &volume);
                soundPlayData(resourceData(o->res), gParticleVoice, pan, volume);
                break;
            case 0xE:
                taskSetDraw(o, particleDrawModelTwice);
                break;
            case 3:
                taskSetDraw(o, particleDrawPicturesTwice);
                break;
            }
            break;
        case PTC_EXTEND_DRAW:
            if (pointerArg(1) != 0) {
                taskSetDraw(o, pointerArg(1));
            }
            break;
        case PTC_VELOCITY:
            if (mt != 0) {
                s.vx = k->v[0];
                s.vy = k->v[1];
                s.vz = k->v[2];
                ApplyMatrix(mt, &s, &v);
            } else {
                v.vx = k->v[0];
                v.vy = k->v[1];
                v.vz = k->v[2];
            }
            v.vx <<= 6;
            v.vy <<= 6;
            v.vz <<= 6;
            o->vx = v.vx;
            o->vy = v.vy;
            o->vz = v.vz;
            break;
        case PTC_SCALE_GRA:
            x->growPart[0] = 0;
            x->growPart[1] = 0;
            x->growPart[2] = 0;
            if (size != 0) {
                resize(k->v)
                x->growMore[0] = s.vx;
                x->growMore[1] = s.vy;
                x->growMore[2] = s.vz;
            } else {
                x->growMore[0] = k->v[0];
                x->growMore[1] = k->v[1];
                x->growMore[2] = k->v[2];
            }
            grows = 1;
            break;
        case PTC_ROT_GRA:
            x->turnPart[0] = 0;
            x->turnPart[1] = 0;
            x->turnPart[2] = 0;
            x->turnMore[0] = k->v[0];
            x->turnMore[1] = k->v[1];
            x->turnMore[2] = k->v[2];
            turns = 1;
            break;
        case PTC_VELOCITY_RAND:
            if (mt != 0) {
                s.vx = k->v[0];
                s.vy = k->v[1];
                s.vz = k->v[2];
                ApplyMatrix(mt, &s, &v);
            } else {
                v.vx = k->v[0];
                v.vy = k->v[1];
                v.vz = k->v[2];
            }
            addRandom(o->vx, v.vx, 10)
            addRandom(o->vy, v.vy, 10)
            addRandom(o->vz, v.vz, 10)
            break;
        case PTC_VELOCITY_SIN:
            v.vx = wave(0) >> 10;
            v.vy = wave(4) >> 10;
            v.vz = wave(8) >> 10;
            if (mt != 0) {
                ApplyMatrixLV(mt, &v, &v);
            }
            o->vx += v.vx;
            o->vy += v.vy;
            o->vz += v.vz;
            break;
        case PTC_POS:
            if (mt != 0) {
                p.vx = k->v[0];
                p.vy = k->v[1];
                p.vz = k->v[2];
                if (!flag(o, PF_ATTACHED)) {
                    ApplyMatrixSV(mt, &p, &p);
                    p.vx += mt->t[0];
                    p.vy += mt->t[1];
                    p.vz += mt->t[2];
                }
                o->x = p.vx << 16;
                o->y = p.vy << 16;
                o->z = p.vz << 16;
            } else {
                o->x = k->v[0] << 16;
                o->y = k->v[1] << 16;
                o->z = k->v[2] << 16;
            }
            gParticleStart.vx = o->x;
            gParticleStart.vy = o->y;
            gParticleStart.vz = o->z;
            break;
        case PTC_GRA:
            if (mt != 0) {
                ac.vx = k->v[0];
                ac.vy = k->v[1];
                ac.vz = k->v[2];
                ac.vx <<= 3;
                ac.vy <<= 3;
                ac.vz <<= 3;
                ApplyMatrixSV(mt, &ac, &ac);
                o->ax = ac.vx;
                o->az = ac.vz;
                o->ay = ac.vy;
            } else {
                o->ay = k->v[1] << 3;
                o->ax = k->v[0] << 3;
                o->az = k->v[2] << 3;
            }
            break;
        case PTC_LIFE:
            o->life = k->v[0];
            break;
        case PTC_SCALE:
            if (size != 0) {
                resize(k->v)
                o->scaleX = s.vx;
                o->scaleY = s.vy;
                o->scaleZ = s.vz;
            } else {
                o->scaleX = k->v[0];
                o->scaleY = k->v[1];
                o->scaleZ = k->v[2];
            }
            break;
        case PTC_ROT:
            o->rotX = k->v[0];
            o->rotY = k->v[1];
            o->rotZ = k->v[2];
            break;
        case PTC_SOUTAI_ROT:
            if (mt == 0) {
                break;
            }
            MatrixNormal(mt, &m);
            o->rotY += ratan2(m.m[2][2], m.m[2][0]);
            break;
        case PTC_SOUTAI_ROT2:
            if (mt != 0) {
                u8 *q = particleFindCommand(a->script, PTC_HARITUKE);

                if (q == 0) {
                    goto turn;
                }
                charPlace(&m, q[2], q[3]);
                if (q[4] == 0) {
                    o->rotY += ratan2(m.m[2][2], m.m[2][0]);
                } else {
                    s.vx = m.t[0];
                    s.vy = m.t[1];
                    s.vz = m.t[2];
                    charPlace(&m, q[4], q[5]);
                    v.vx = m.t[0] - s.vx;
                    v.vy = m.t[1] - s.vy;
                    v.vz = m.t[2] - s.vz;
                    o->rotY -= ratan2(v.vz, v.vx);
                    Square0(&v, &v);
                    o->rotZ += ratan2(m.t[1] - s.vy, SquareRoot0(v.vx + v.vz));
                }
                break;
            }
            /* fall through */
        case PTC_SOUTAI_ROT3:
            if (mt == 0) break;
        turn:
            MatrixNormal(mt, &m);
            o->rotY += ratan2(m.m[2][2], m.m[2][0]);
            o->rotZ -= ratan2(m.m[1][0], m.m[1][1]);
            break;
        case PTC_RGB:
            o->fineColor.v[0] = k->v[0];
            o->fineColor.v[1] = k->v[1];
            o->fineColor.v[2] = k->v[2];
            break;
        case PTC_OT_OFS:
            o->depth = k->v[0];
            break;
        case PTC_POS_SIN:
            v.vx = wave(0);
            v.vy = wave(4);
            v.vz = wave(8);
            if (mt != 0) {
                ApplyMatrixLV(mt, &v, &v);
            }
            o->x += v.vx;
            o->y += v.vy;
            o->z += v.vz;
            break;
        case PTC_GRA_SIN:
            o->ax += wave(0) >> 13;
            o->ay += wave(4) >> 13;
            o->az += wave(8) >> 13;
            break;
        case PTC_GRA_RAND:
            addRandom(o->ax, k->v[0], 13)
            addRandom(o->ay, k->v[1], 13)
            addRandom(o->az, k->v[2], 13)
            break;
        case PTC_LIFE_RAND:
            o->life += k->v[0];
            break;
        case PTC_LIFE_SIN:
            if (o->life != 0) {
                o->life += wave(0) >> 16;
                if (o->life <= 0) {
                    o->life = -1;
                }
            }
            break;
        case PTC_SCALE_SIN:
            s.vx = wave(0) >> 16;
            s.vy = wave(4) >> 16;
            s.vz = wave(8) >> 16;
            if (size != 0) resize((s16 *)&s)
            o->scaleX += s.vx;
            o->scaleY += s.vy;
            o->scaleZ += s.vz;
            break;
        case PTC_SCALE_RAND:
            s.vx = random(k->v[0]);
            s.vy = random(k->v[1]);
            s.vz = random(k->v[2]);
            if (size != 0) {
                resize((s16 *)&s)
            }
            o->scaleX += s.vx;
            o->scaleY += s.vy;
            o->scaleZ += s.vz;
            break;
        case PTC_SCALE_VEC:
            if (size != 0) {
                resize(k->v)
                o->scaleStepX = s.vx;
                o->scaleStepY = s.vy;
                o->scaleStepZ = s.vz;
            } else {
                o->scaleStepX = k->v[0];
                o->scaleStepY = k->v[1];
                o->scaleStepZ = k->v[2];
            }
            break;
        case PTC_SCALE_VEC_SIN:
            s.vx = wave(0) >> 16;
            s.vy = wave(4) >> 16;
            s.vz = wave(8) >> 16;
            if (size != 0) resize((s16 *)&s)
            o->scaleStepX += s.vx;
            o->scaleStepY += s.vy;
            o->scaleStepZ += s.vz;
            break;
        case PTC_SCALE_VEC_RAND:
            s.vx = random(k->v[0]);
            s.vy = random(k->v[1]);
            s.vz = random(k->v[2]);
            if (size != 0) {
                resize((s16 *)&s)
            }
            o->scaleStepX += s.vx;
            o->scaleStepY += s.vy;
            o->scaleStepZ += s.vz;
            break;
        case PTC_ROT_RAND:
            addRandom(o->rotX, k->v[0], 16)
            addRandom(o->rotY, k->v[1], 16)
            addRandom(o->rotZ, k->v[2], 16)
            break;
        case PTC_ROT_VEC:
            o->turnX = k->v[0];
            o->turnY = k->v[1];
            o->turnZ = k->v[2];
            break;
        case PTC_ROT_SIN:
            o->rotX += wave(0) >> 16;
            o->rotY += wave(4) >> 16;
            o->rotZ += wave(8) >> 16;
            break;
        case PTC_ROT_VEC_RAND:
            addRandom(o->turnX, k->v[0], 16)
            addRandom(o->turnY, k->v[1], 16)
            addRandom(o->turnZ, k->v[2], 16)
            break;
        case PTC_ROT_VEC_SIN:
            o->turnX += wave(0) >> 16;
            o->turnY += wave(4) >> 16;
            o->turnZ += wave(8) >> 16;
            break;
        case PTC_RGB_SIN:
            o->fineColor.v[0] += wave(0) >> 16;
            o->fineColor.v[1] += wave(4) >> 16;
            o->fineColor.v[2] += wave(8) >> 16;
            break;
        case PTC_RGB_VEC_SIN:
            o->colorStepR += wave(0) >> 16;
            o->colorStepG += wave(4) >> 16;
            o->colorStepB += wave(8) >> 16;
            break;
        case PTC_RGB_VEC:
            o->colorStepR = k->v[0];
            o->colorStepG = k->v[1];
            o->colorStepB = k->v[2];
            break;
        case PTC_RGB_RAND:
            addRandom(o->fineColor.v[0], k->v[0], 16)
            addRandom(o->fineColor.v[1], k->v[1], 16)
            addRandom(o->fineColor.v[2], k->v[2], 16)
            break;
        case PTC_RGB_VEC_RAND:
            addRandom(o->colorStepR, k->v[0], 16)
            addRandom(o->colorStepG, k->v[1], 16)
            addRandom(o->colorStepB, k->v[2], 16)
            break;
        case PTC_REVERSE_MOVE:
            {
                s32 i;

                for (i = 0; i != o->life; i++) {
                    o->x += o->vx << gGteShift;
                    o->y += o->vy << gGteShift;
                    o->z += o->vz << gGteShift;
                    o->vx += o->ax;
                    o->vy += o->ay;
                    o->vz += o->az;
                    if (o->drag != 0) {
                        o->vx = ((o->vx >> 6) * o->drag) >> 6;
                        o->vy = ((o->vy >> 6) * o->drag) >> 6;
                        o->vz = ((o->vz >> 6) * o->drag) >> 6;
                    }
                    if (flag(o, PF_BOUNCE)) {
                        if (o->y > ((u16)o->ground << gGteShift) << 16) {
                            o->vy = -o->vy * o->bounce / 256;
                            o->y = ((u16)o->ground << gGteShift) << 16;
                        }
                    }
                }
                if (o->drag != 0) {
                    o->drag = 0x1000000 / o->drag;
                }
                o->vx = -o->vx;
                o->vy = -o->vy;
                o->vz = -o->vz;
            }
            break;
        }
        if (head.jump) {
            k = *(ParticleCommand **)((u8 *)k + ((((*(u32 *)k >> 9) & 0x3F) + 3) & 0x7C));
        } else {
            k = (ParticleCommand *)((u8 *)k + head.size);
        }
    }
    if (o->rotX != 0 || o->rotY != 0 || o->rotZ != 0) {
        if (flag(o, PF_ZYX)) {
            RotMatrixZYX_gte((SVECTOR *)&o->rotX, &o->m);
        } else {
            RotMatrix_gte((SVECTOR *)&o->rotX, &o->m);
        }
    } else {
        o->m = gNoRotation;
    }
    if (o->scaleX != 0 || o->scaleY != 0 || o->scaleZ != 0) {
        v.vx = o->scaleX;
        v.vy = o->scaleY;
        v.vz = o->scaleZ;
        ScaleMatrix(&o->m, &v);
    }
    if (o->turnX != 0 || o->turnY != 0 || o->turnZ != 0) turns = 1;
    o->flags = (o->flags & 0xFFDFFFFF) | (turns << 21);
    if (o->scaleX != 0x1000 || o->scaleY != 0x1000 || o->scaleZ != 0x1000 || o->scaleStepX != 0 || o->scaleStepY != 0 || o->scaleStepZ != 0) {
        grows = 1;
    }
    o->flags = (o->flags & 0xFFBFFFFF) | (grows << 22);
    if (o->life == 0) {
        Task *b;

    restart:
        b = (Task *)(gTaskMemory + 1);
        while (b->next != 0) {
            if (b->used && b->func == (void *)particleTask) {
                z = (s32)b->data;

                if (((Particle *)z)->gen == a && (Particle *)z != o) {
                    particleEnd((Particle *)z);
                    goto restart;
                }
            }
            b = taskAt(b->next);
        }
        if (!(a->flags & 1)) {
            genUnlink(a);
        }
        a->flags |= 1;
        o->after = (Resource *)a;
    }
    o->color.r = o->fineColor.v[0] >> 4;
    o->color.g = o->fineColor.v[1] >> 4;
    o->color.b = o->fineColor.v[2] >> 4;
    return o;
}

extern s32 gTasksPutAway;                /* > 0: another task memory is in use, see tasksPutAway */
extern s32 gParticleFrames;                /* frames since the task memory was cleared */
extern ParticleGen *gParticleGens;       /* all generators that are on */
extern SVECTOR *gUnusedVertBuffer;
extern u16 gParticleLines;                /* how many lines of the screen the generators took */
extern DR_TPAGE *gBlendTPages[];        /* one for each way to blend */
extern ParticleGen *D_803DEFCC;       /* tool for tests: the generator that is in its editor */
void packetAddCopy(void *ot, DR_TPAGE *);     /* add a copy of the packet */
void tasksRun(void);             /* run the tasks */

/* Cover the screen with a color. */
static inline void coverScreen(u32 *ot, CVECTOR *c, s32 blend) {
    POLY_F4 *p = (POLY_F4 *)gPacket;

    gPacket = (u8 *)(p + 1);
    SetPolyF4(p);
    if (blend != 0) {
        SetSemiTrans(p, 1);
        blend--;
    }
    p->r0 = c->r;
    p->g0 = c->g;
    p->b0 = c->b;
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0x160;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0x110;
    p->x3 = 0x160;
    p->y3 = 0x110;
    AddPrim(ot, p);
    packetAddCopy(ot, gBlendTPages[blend]);
}

/* Make as many particles as the generator does at once. */
static inline void makeParticles(ParticleGen *g) {
    s32 i;

    for (i = 0; i <= g->more; i++) {
        particleMakeAll(g);
    }
}

#define maxDelay(g) ((s32)(((g)->flags >> 3) & 0x3F))

/* Take the generator out of the list. */
static inline void turnOff(ParticleGen *g) {
    if (!(g->flags & 1)) {
        genUnlink(g);
    }
    g->flags |= 1;
}

/* Once per frame: the flash, new particles, then every task. */
void updateParticles(void) {
    CVECTOR *c;
    u32 *ot;
    ParticleGen *g;
    s32 i, w;
    Task *t, *next;

    if (gTasksPutAway == 0) {
        ot = gOtFront + 5;
        c = &gFlashBackColor;
        w = *(s32 *)c;
        if (w & 0xFFFFFF) {
            coverScreen(ot, c, gFlashBackBlend);
        }
        c = &gFlashFrontColor;
        w = *(s32 *)c;
        if (w & 0xFFFFFF) {
            coverScreen(ot + 1, c, gFlashFrontBlend);
        }
    }
    gParticleLines = VSync(1);
    for (g = gParticleGens; g != 0; g = g->next) {
        for (i = 0; i != gFrames; i++) {
            g->time++;
            if (g->time & 0x8000) {
                g->time = g->start + 1;
            }
            if (gDevMachine != 0 && g == D_803DEFCC && ((s16 *)particleFindCommand(g->script, PTC_LIFE))[1] != 0) {
                /* the editor shows it all the time */
                if (--g->wait != -1) {
                    continue;
                }
                makeParticles(g);
            } else if (*(s32 *)&g->start != 0) {
                if (g->start >= g->time) {
                    continue;
                }
                if (g->length != 0) {
                    if (g->time < g->length + g->start) {
                        if (--g->wait != -1) {
                            continue;
                        }
                        makeParticles(g);
                    } else {
                        turnOff(g);
                        continue;
                    }
                } else {
                    if (--g->wait != -1) {
                        continue;
                    }
                    makeParticles(g);
                }
            } else {
                if (--g->wait != -1) {
                    continue;
                }
                makeParticles(g);
            }
            g->wait = g->interval;
            if (maxDelay(g)) {
                g->wait += rand() % maxDelay(g) * 2;
            }
        }
    }
    gParticleLines = VSync(1) - gParticleLines;
    gUnusedVertBuffer = gVertBuffer;
    if (gTaskMemory != 0) {
        tasksRun();
        for (t = (Task *)(gTaskMemory + 1); t->next != 0; t = next) {
            next = taskAt(t->next);
            if (t->used) {
                ((void (*)(s32 *))t->draw)(t->data);
            }
        }
    }
    gUnusedVertBuffer = 0;
    gParticleFrames += gFrames;
}

/* What only large particles do in every frame. */
void particleExUpdate(ParticleEx *o) {
    ParticleEx *e = o; /* FAKE: the copy only steers register allocation */
    VECTOR v;
    SVECTOR pos;
    MATRIX m;
    s32 unused[2];
    MATRIX *mp;
    PathData *path;
    s32 i;
    s32 shift;

    if ((o->draw.w >> 19) & 1) {
        v.vx = o->p.scaleStepX << 16;
        v.vy = o->p.scaleStepY << 16;
        v.vz = o->p.scaleStepZ << 16;
        v.vx |= o->growPart[0];
        v.vy |= o->growPart[1];
        v.vz |= o->growPart[2];
        for (i = 0; i != gFrames; i++) {
            v.vx += e->growMore[0] << 5;
            v.vy += e->growMore[1] << 5;
            v.vz += e->growMore[2] << 5;
        }
        o->p.scaleStepX = v.vx >> 16;
        o->p.scaleStepY = v.vy >> 16;
        o->p.scaleStepZ = v.vz >> 16;
        e->growPart[0] = v.vx;
        e->growPart[1] = v.vy;
        e->growPart[2] = v.vz;
    }
    if ((e->draw.w >> 20) & 1) {
        v.vx = (o->p.turnX << 16) | e->turnPart[0];
        v.vy = (o->p.turnY << 16) | e->turnPart[1];
        v.vz = (o->p.turnZ << 16) | e->turnPart[2];
        for (i = 0; i != gFrames; i++) {
            v.vx += e->turnMore[0] << 5;
            v.vy += e->turnMore[1] << 5;
            v.vz += e->turnMore[2] << 5;
        }
        o->p.turnX = v.vx >> 16;
        o->p.turnY = v.vy >> 16;
        o->p.turnZ = v.vz >> 16;
        e->turnPart[0] = v.vx;
        e->turnPart[1] = v.vy;
        e->turnPart[2] = v.vz;
    }
    if (e->draw.w & 1) {
        e->scrollX += e->scrollSpeedX * gFrames;
        e->scrollY += e->scrollSpeedY * gFrames;
    }
    path = e->path;
    if (path != 0 && o->pathLife != o->p.life) {
        pathAt(path->path, curveTime(((o->pathLife - o->p.life) << 12) / o->pathLife, o->pathCurve), &pos);
        if (path->flags & 1) {
            charPlaceBetween(&m, path->who, path->part, path->who2, path->part2, 0);
            mp = &m;
        } else {
            mp = &o->pathMatrix;
        }
        ApplyMatrixSV(mp, &pos, &pos);
        pos.vx += mp->t[0];
        pos.vy += mp->t[1];
        pos.vz += mp->t[2];
        v.vx = pos.vx << 16;
        v.vy = pos.vy << 16;
        v.vz = pos.vz << 16;
        if (gFrames != 0) {
            /* so fast that it is there now */
            shift = gGteShift;
            o->p.vx = ((v.vx - o->p.x) >> shift) / gFrames;
            o->p.vy = ((v.vy - o->p.y) >> shift) / gFrames;
            o->p.vz = ((v.vz - o->p.z) >> shift) / gFrames;
        }
    }
}

extern Particle *gParticleRebornArg;

/* PTC_REBORN: its life is over, others start where it is. */
void particleReborn(Particle *o) {
    register u32 sp asm("$29");
    MATRIX m;
    SVECTOR s;
    VECTOR v;
    s32 unused[18];
    ParticleGen *gen;
    AttachCommand *k;
    s32 i;
    u8 attached = 0;

    if (sp <= 0x1F8001FF) {
        gParticleRebornArg = o;
        if (gBigStackUses == 0) {
            pushStack(gBigStackTop);
        }
        gBigStackUses++;
        particleReborn(gParticleRebornArg);
        gBigStackUses--;
        if (gBigStackUses == 0) {
            popStack();
        }
        if (gBigStackUses < 0) {
            gBigStackUses = 0;
        }
        return;
    }
    gen = o->gen;
    if (o->life <= 0) {
        s32 frames = gFrames;

        /* the frames that were left of its life */
        gFrames = o->life + gFrames;
        if (gFrames > 0) {
            gteLddp(gFrames);
            gteLdsv(&o->colorStepR);
            gteGpf0();
            gteStsv(&s);
            o->fineColor.v[0] += s.vx;
            o->fineColor.v[1] += s.vy;
            o->fineColor.v[2] += s.vz;
            o->color.b = (o->fineColor.v[2] & 0xFF0) >> 4;
            o->color.r = (o->fineColor.v[0] & 0xFF0) >> 4;
            o->color.g = (o->fineColor.v[1] & 0xFF0) >> 4;
            gteLdsv(&o->turnX);
            gteGpf0();
            gteStsv(&s);
            o->rotX += s.vx;
            o->rotY += s.vy;
            o->rotZ += s.vz;
            gteLdsv(&o->scaleStepX);
            gteGpf0();
            gteStsv(&s);
            o->scaleX += s.vx;
            o->scaleY += s.vy;
            o->scaleZ += s.vz;
            for (i = gFrames; i != 0; i--) {
                o->x += o->vx << gGteShift;
                o->y += o->vy << gGteShift;
                o->z += o->vz << gGteShift;
                o->vx += o->ax;
                o->vy += o->ay;
                o->vz += o->az;
                if (o->drag != 0) {
                    o->vx = ((o->vx >> 6) * o->drag) >> 6;
                    o->vy = ((o->vy >> 6) * o->drag) >> 6;
                    o->vz = ((o->vz >> 6) * o->drag) >> 6;
                }
            }
        }
        gFrames = frames;
    }
    k = particleFindCommand(gen->script, PTC_HARITUKE);
    if (k != 0) {
        charPlaceBetween(&m, k->who, k->part, k->who2, k->part2, 0);
        attached = 1;
        if (!flag(o, PF_CHILD_ADD)) {
            m.t[0] = m.t[1] = m.t[2] = 0;
        } else {
            m.t[0] = high(o->x);
            m.t[1] = high(o->y);
            m.t[2] = high(o->z);
        }
        gParticleStartMatrix = &m;
    }
    gen = resourceData(o->after);
    for (i = 0; i <= gen->more; i++) {
        Particle *n = particleMakeAll(gen);

        if (n == 0) {
            break;
        }
        if (n->life == 0) {
            particleEnd(n);
        } else {
            s32 frames;

            if (!flag(o, PF_CHILD_FREE)) {
                if (!flag(o, PF_CHILD_ADD)) {
                    if (attached && !flag(n, PF_ATTACHED) && flag(o, PF_ATTACHED)) {
                        v.vx = high(o->x);
                        v.vy = high(o->y);
                        v.vz = high(o->z);
                        ApplyMatrixLV(&m, &v, &v);
                        v.vx += m.t[0];
                        v.vy += m.t[1];
                        v.vz += m.t[2];
                        o->x = v.vx << 16;
                        o->y = v.vy << 16;
                        o->z = v.vz << 16;
                    }
                    n->x = o->x;
                    n->y = o->y;
                    n->z = o->z;
                } else if (!attached) {
                    n->x += o->x;
                    n->y += o->y;
                    n->z += o->z;
                }
            }
            if (flag(o, PF_GIVE_ROT)) {
                n->rotX = o->rotX;
                n->rotY = o->rotY;
                n->rotZ = o->rotZ;
                if (*(s32 *)&n->rotX != 0 || n->rotZ != 0) {
                    if (((u16 *)&n->flags)[1] & 1) {    /* PF_ZYX */
                        RotMatrixZYX_gte((SVECTOR *)&n->rotX, &n->m);
                    } else {
                        RotMatrix_gte((SVECTOR *)&n->rotX, &n->m);
                    }
                } else {
                    n->m = gNoRotation;
                }
            }
            if (flag(o, PF_GIVE_SPEED)) {
                n->vx = o->vx;
                n->vy = o->vy;
                n->vz = o->vz;
            }
            if (flag(o, PF_GIVE_SCALE)) {
                n->scaleX = o->scaleX;
                n->scaleY = o->scaleY;
                n->scaleZ = o->scaleZ;
            }
            if (*(s32 *)&o->scaleX != 0x10001000 || *(s32 *)&o->scaleZ != 0x1000 || *(s32 *)&o->scaleStepY != 0) {
                o->flags |= 1 << PF_GROWS;
            }
            if (flag(o, PF_GIVE_COLOR)) {
                n->fineColor.v[0] = o->fineColor.v[0];
                n->fineColor.v[1] = o->fineColor.v[1];
                n->fineColor.v[2] = o->fineColor.v[2];
            }
            if (flag(o, PF_GIVE_SCROLL) && flag(o, PF_DRAW) && flag(n, PF_DRAW)) {
                ((ParticleEx *)n)->scrollX = ((ParticleEx *)o)->scrollX;
                ((ParticleEx *)n)->scrollY = ((ParticleEx *)o)->scrollY;
            }
            frames = gFrames;
            gFrames = 0;
            particleTask(n);
            gFrames = frames;
            if (o < n) {
                taskSetFunc(n, particleFirstFrame); /* its turn comes in this frame, too: skip that */
            }
        }
    }
    gParticleStartMatrix = 0;
}

/* PTC_MOVE_SYNC: make the particles of its trail. */
void particleMoveSync(Particle *o) {
    MATRIX m;
    SVECTOR rot;
    ParticleGen *gen;
    s32 i, j;
    Particle *n;

    rot.vx = 0;
    rot.vy = -ratan2(o->vz >> 4, o->vx >> 4);
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = o->x >> 16;
    m.t[1] = o->y >> 16;
    m.t[2] = o->z >> 16;
    gParticleStartMatrix = &m;
    gen = resourceData(o->trail);
    for (j = 0; j != gFrames; j++) {
        gen->wait--;
        if (gen->wait == -1) {
            for (i = 0; i <= gen->more; i++) {
                n = particleMakeAll(gen);
                if (n != 0) {
                    particleTask(n);
                }
            }
            gen->wait = gen->interval;
            if (maxDelay(gen)) {
                gen->wait += rand() % maxDelay(gen) * 2;
            }
        }
    }
    gParticleStartMatrix = 0;
}

void func_8033398C(ParticleGen *, Particle *);   /* the editor's particleUpdateFromScript */
void particleUpdateFromScript(ParticleGen *, Particle *);

#define keep(to, from) \
    (to)[0] = (from)[0]; \
    (to)[1] = (from)[1]; \
    (to)[2] = (from)[2];

/* A particle without a limit: waves go on, so run its script again, but keep what came from another particle. */
void particleRunAgain(Particle *o) {
    SVECTOR rot;
    SVECTOR color;
    SVECTOR scale;
    s32 unused[4];
    ParticleGen *gen = (ParticleGen *)o->after;
    u32 f;

    *(u16 *)&gen->time += gFrames;
    f = o->flags;
    if ((f >> PF_GIVE_ROT) & 1) {
        rot.vx = o->rotX;
        rot.vy = o->rotY;
        rot.vz = o->rotZ;
    }
    if ((f >> PF_GIVE_SCALE) & 1) {
        scale.vx = o->scaleX;
        scale.vy = o->scaleY;
        scale.vz = o->scaleZ;
    }
    if ((f >> PF_GIVE_COLOR) & 1) {
        color.vx = o->fineColor.v[0];
        color.vy = o->fineColor.v[1];
        color.vz = o->fineColor.v[2];
    }
    if (gDevMachine != 0 && gen == D_803DEFCC) {
        func_8033398C(gen, o);
    } else {
        particleUpdateFromScript(gen, o);
    }
    if ((f >> PF_GIVE_ROT) & 1) {
        o->rotX = rot.vx;
        o->rotY = rot.vy;
        o->rotZ = rot.vz;
    }
    if ((f >> PF_GIVE_SCALE) & 1) {
        o->scaleX = scale.vx;
        o->scaleY = scale.vy;
        o->scaleZ = scale.vz;
    }
    if ((f >> PF_GIVE_COLOR) & 1) {
        o->fineColor.v[0] = color.vx;
        o->fineColor.v[1] = color.vy;
        o->fineColor.v[2] = color.vz;
    }
}

extern SVECTOR gParticleOrigin;            /* 0, 0, 0 */
void MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void SetMulMatrix(MATRIX *m0, MATRIX *m1);
s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
/* The same in one piece. */
#define gte1SetRotMatrix(r0) __asm__ volatile ("addu $12, %0, $0; lw $13, 0($12); lw $14, 4($12); ctc2 $13, $0; ctc2 $14, $1; lw $13, 8($12); lw $14, 12($12); lw $15, 16($12); ctc2 $13, $2; ctc2 $14, $3; ctc2 $15, $4" : : "r"(r0) : "$12", "$13", "$14", "$15")
#define gte1SetTransMatrix(r0) __asm__ volatile ("addu $12, %0, $0; lw $13, 20($12); lw $14, 24($12); ctc2 $13, $5; lw $15, 28($12); ctc2 $14, $6; ctc2 $15, $7" : : "r"(r0) : "$12", "$13", "$14", "$15")
#define gte1Ldv0(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $0, 0($12); lwc2 $1, 4($12)" : : "r"(r0) : "$12")
#define gte1Stlvnl(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $25, 0($12); swc2 $26, 4($12); swc2 $27, 8($12)" : : "r"(r0) : "$12", "memory")
#define gte1Ldv3(r0, r1, r2) __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$13"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$14"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)")
#define gte1Stsxy3(r0, r1, r2) __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$13"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$14"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "memory")
#define gte1Stflg(r0) __asm__ volatile ("addu $12, %0, $0; cfc2 $13, $31; nop; sw $13, 0($12)" : : "r"(r0) : "$12", "$13", "memory")
#define gte1Stszotz(r0) __asm__ volatile ("addu $12, %0, $0; mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : "r"(r0) : "$12", "$13", "memory")

#define setPlace(v, o) \
    v.vx = high((o)->x); \
    v.vy = high((o)->y); \
    v.vz = high((o)->z);
#define apply(m, v) \
    ApplyMatrixLV(m, &v, &v); \
    v.vx += (m)->t[0]; \
    v.vy += (m)->t[1]; \
    v.vz += (m)->t[2];

/* Get the GTE ready to draw a particle. 1: it is off the screen (only for those with PF_CULL). */
s32 particleSetGte(Particle *arg) {
    Particle *o = arg;
    VECTOR v;
    SVECTOR sv;
    MATRIX t;
    union { MATRIX m; s32 s[8]; } u;
    MATRIX m2;
    s32 at;
    MATRIX *bone;
    u32 flg;
    s32 otz;
    s32 ip;
    ParticleGen *gen;
    MATRIX *mp;
    u8 *k;
    Actor *actor;
    SVECTOR *corner;
    u16 *q;
    s32 i;
    s32 out;
    s32 n;
    s32 x;

    if (!flag(o, PF_NO_CAMERA)) {
        x = high(o->x);
        sv.vx = x;
        x = high(o->y);
        sv.vy = x;
        x = high(o->z);
        sv.vz = x;
        gte1SetRotMatrix(gCameraMatrix);
        gte1Ldv0(&sv);
        gte_rtv0();
        gte1Stlvnl(&v);
    } else {
        setPlace(v, o)
    }
    if (flag(o, PF_ATTACHED)) {
        gen = o->gen;
        k = particleFindCommand(gen->script, PTC_REF_MATRIX);
        if (k != 0) {
            mp = (MATRIX *)(((u16 *)k)[2] | (((u16 *)k)[3] << 16));
            setPlace(v, o)
            apply(mp, v)
            ApplyMatrixLV(gCameraMatrix, &v, &v);
        } else {
            k = particleFindCommand(gen->script, PTC_HARITUKE);
            if (k != 0) {
                actor = charPlaceBetween(&u.m, k[2], k[3], k[4], k[5], 0);
                mp = &u.m;
                setPlace(v, o)
                apply(mp, v)
                ApplyMatrixLV(gCameraMatrix, &v, &v);
                if (*(u8 *)&o->flags >> PF_TURN_WITH) {
                    if (actor != 0) {
                        if (k[3] >= 2) {
                            actorGetPoint(actor, k[3] - 2, &at, &bone);
                            MulMatrix0(bone, &o->m, &o->m);
                        } else {
                            RotMatrix(&actor->rot, &m2);
                            MulMatrix0(&m2, &o->m, &o->m);
                        }
                    }
                }
            }
        }
    }
    if (flag(o, PF_SOLID)) {
        if (!flag(o, PF_ON_SCREEN)) {
            SetMulMatrix(gCameraMatrix, &o->m);
            t.t[0] = gCameraMatrix->t[0] + v.vx;
            t.t[1] = gCameraMatrix->t[1] + v.vy;
            t.t[2] = gCameraMatrix->t[2] + v.vz;
            gte1SetTransMatrix(&t);
        } else {
            SetMulMatrix(gCameraMatrix, &o->m);
            t.t[0] = v.vx;
            t.t[1] = v.vy;
            t.t[2] = v.vz + (gCameraLens << gGteShift);
            gte1SetTransMatrix(&t);
        }
    } else {
        if (!flag(o, PF_ON_SCREEN)) {
            t.t[0] = gCameraMatrix->t[0] + v.vx;
            t.t[1] = gCameraMatrix->t[1] + v.vy;
            t.t[2] = gCameraMatrix->t[2] + v.vz;
            gte1SetTransMatrix(&t);
            gte1SetRotMatrix(&o->m);
        } else {
            t.t[0] = v.vx;
            t.t[1] = v.vy;
            t.t[2] = v.vz + (gCameraLens << gGteShift);
            gte1SetTransMatrix(&t);
            gte1SetRotMatrix(&o->m);
        }
    }
    out = 0;
    if (flag(o, PF_CULL)) {
        if ((o->res->flags & 0x3F) == 0xE) {
            /* six corners of the box around the model */
            corner = resourceData(o->res);
            out = 1;
            gte1Ldv3(&corner[5], &corner[6], &corner[7]);
            gte_rtpt();
            gte1Stsxy3(&u.s[2], &u.s[3], &u.s[4]);
            gte1Ldv3(&corner[8], &corner[9], &corner[10]);
            gte_rtpt();
            gte1Stsxy3(&u.s[5], &u.s[6], &u.s[7]);
            gte1Stflg(&flg);
            gte1Stszotz(&otz);
            if (!(flg & 0x40000000)) {
                i = 0;
                n = 6;
                q = (u16 *)&u.s[2];
                do {
                    if ((u32)(q[0] - 1) < 0x15F) goto in;
                    if ((u16)(q[1] + 0x1F) < 0xFF) goto in;
                    i++;
                    q += 2;
                } while (i != n);
                goto done;
            in:
                out = 0;
            done:;
            }
        } else {
            otz = RotTransPers(&gParticleOrigin, &u.s[0], &ip, &flg);
            out = flg >> 31;
        }
        if (flag(o, PF_FAR)) {
            if (gCameraLens * 2 < otz) {
                o->number = 1;
            } else {
                o->number = 2;
            }
        }
    }
    return out;
}

typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;
extern SVECTOR *gSquareCorners[];         /* corners of a square */
void SetLineG2(void *p);              /* start a LINE_G2 */
s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);

/* Queue a copy inside the video memory. */
static inline void moveImage(DR_MOVE *p, RECT *r, s16 x, s16 y) {
    SetDrawMove(p, r, x, y);
    AddPrim(gOt, p);
}
#define nextMove(p) \
    p = (DR_MOVE *)gPacket; \
    gPacket += sizeof(DR_MOVE);
#define tpageFor(o) gBlendTPages[((o)->flags & 7) - 1]
#define addFlat(o, p) \
    z += (o)->depth; \
    if (z > 0xFFF) { \
        z = 0xFFF; \
    } \
    if (z < 0) { \
        z = 0; \
    } \
    if (flag(o, PF_FIXED_DEPTH)) { \
        AddPrim(gOt + (o)->depth, p); \
        if ((o)->flags & 7) { \
            packetAddCopy(gOt + (o)->depth, tpageFor(o)); \
        } \
    } else { \
        AddPrim(gOt + z, p); \
        if ((o)->flags & 7) { \
            packetAddCopy(gOt + z, tpageFor(o)); \
        } \
    }

/* Draw something that has no data: its name says what it is. */
void particleDrawByName(Particle *o) {
    SVECTOR sun;
    SVECTOR zero;
    union { RECT r; SVECTOR v; } u;
    RECT rest;
    s32 flg, p2, dp, flg2;
    union { POLY_F4 f; LINE_G2 l; } *p;
    DR_MOVE *mv, *mv2;
    s32 z, depth, out;
    s32 x, y, w;
    RECT *r;

    out = particleSetGte(o);
    switch (o->res->name) {
    case 0x6F726373: /* "scro": scroll a 64x128 texture up by one line, wrapping around */
        r = &u.r;
        u.r.x = 0;
        u.r.y = 0xEE;
        u.r.h = 1;
        u.r.w = 0x40;
        nextMove(mv)
        moveImage(mv, r, 0x140, 0x1FF);
        rest.x = 0x140;
        rest.y = 0x180;
        rest.h = 0x80;
        rest.w = 0x40;
        rest.h--;
        rest.y++;
        nextMove(mv2)
        moveImage(mv2, &rest, 0x140, 0x180);
        u.r.x = 0x140;
        u.r.y = 0x180;
        u.r.h = 1;
        u.r.w = 0x40;
        nextMove(mv)
        moveImage(mv, r, 0, 0xEE);
        break;
    case 0x306E7573: /* "sun0": keep the position of the sun */
        x = high(o->x);
        sun.vx = x;
        y = high(o->y);
        sun.vy = y;
        w = high(o->z);
        gShadowLight.vx = x;
        gShadowLight.vy = y;
        sun.vz = w;
        gShadowLight.vz = w;
        break;
    case 0x74616C66: /* "flat": a square of one color */
        if ((u8)out == 0) {
            p = (void *)gPacket;
            gPacket += sizeof(POLY_F4);
            SetPolyF4(p);
            if (o->flags & 7) {
                SetSemiTrans(p, 1);
            }
            p->f.r0 = o->color.r;
            p->f.g0 = o->color.g;
            p->f.b0 = o->color.b;
            z = RotTransPers4(gSquareCorners[0], gSquareCorners[1], gSquareCorners[2], gSquareCorners[3], (s32 *)&p->f.x0, (s32 *)&p->f.x1, (s32 *)&p->f.x3, (s32 *)&p->f.x2, &depth, &flg) >> gOtShift;
            if (!(flg & 0x4000)) {
                if (flag(o, PF_FOG) && gFogOn) {
                    DpqColor((CVECTOR *)&p->f.r0, depth, (CVECTOR *)&p->f.r0);
                }
                addFlat(o, p)
            }
        }
        break;
    case 0x656E696C: /* "line": from here to where it was, getting darker */
        if ((u8)out == 0) {
            p = (void *)gPacket;
            gPacket += sizeof(LINE_G2);
            SetLineG2(p);
            if (o->flags & 7) {
                SetSemiTrans(p, 1);
            }
            p->l.r0 = o->color.r;
            p->l.g0 = o->color.g;
            p->l.b0 = o->color.b;
            p->l.r1 = 0;
            p->l.g1 = 0;
            p->l.b1 = 0;
            zero.vx = 0;
            zero.vy = 0;
            zero.vz = 0;
            u.v.vx = -o->vx >> (12 - gGteShift);
            u.v.vy = -o->vy >> (12 - gGteShift);
            u.v.vz = -o->vz >> (12 - gGteShift);
            z = RotTransPers3(&zero, &u.v, &zero, (s32 *)&p->l.x0, (s32 *)&p->l.x1, &p2, &dp, &flg2) >> gOtShift;
            if (!(flg2 & 0x4000)) {
                if (flag(o, PF_FOG) && gFogOn) {
                    DpqColor((CVECTOR *)&p->l.r0, dp, (CVECTOR *)&p->l.r0);
                }
                addFlat(o, p)
            }
        }
    }
}

extern MATRIX *gReflectMatrix;            /* for DRAW_REFLECT */
void actorCountMotions(Actor *, s32 *n);      /* how many motions it has */
void modelDrawFog();                  /* add a model to the ordering table, with fog */
void modelClearFlags(Model *, s32);
void modelSetDraw(Model *, void *add);
void modelResetDraw(Model *);         /* the usual one */
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
s32 pictureDraw(u32 *ot, void *file, s32 n, s32 blend, u32 color, s32 depth, u8 fixed, u8 fog);

#define forward(o) (((o)->p.flags >> PF_FORWARD) & 3)

/* A character as a particle (resource type 0x14). */
void particleDrawActor(ParticleEx *arg) {
    ParticleEx *o = arg; /* FAKE: the copy only steers register allocation */
    s32 unused[8];
    VECTOR v, sq;
    SVECTOR rot;
    MATRIX m;
    s32 count[2];
    s32 flat;
    Actor *a = resourceData(o->p.res);

    if (flag(&o->p, PF_DRAW)) {
        *(s32 *)&a->color = *(s32 *)&o->p.color;
        a->pos.vx = o->p.x >> 4;
        a->pos.vy = o->p.y >> 4;
        a->pos.vz = o->p.z >> 4;
        a->rot.vx = o->p.rotX;
        a->rot.vy = o->p.rotY;
        a->rot.vz = o->p.rotZ;
        a->scale.vx = o->p.scaleX;
        a->scale.vy = o->p.scaleY;
        a->scale.vz = o->p.scaleZ;
        if (o->draw.b.move) {
            actorCountMotions(a, count);
            if (o->p.number < count[0]) {
                if (forward(o)) {
                    v.vx = o->p.vx >> 8;
                    v.vy = o->p.vy >> 8;
                    v.vz = o->p.vz >> 8;
                    Square0(&v, &sq);
                    flat = SquareRoot0(sq.vx + sq.vz);
                    rot.vx = 0;
                    rot.vy = -ratan2(v.vz, v.vx);
                    if (forward(o) & 2) {
                        rot.vz = 0;
                    } else {
                        rot.vz = ratan2(v.vy, flat);
                    }
                    RotMatrix(&rot, &m);
                    gParentMatrix = &m;
                }
                actorSetMotionSpeed(a, gFrames * o->motionSpeed);
                actorUpdateMotion(a);
                actorBoneMatrices(a);
                actorWorldMatrices(a);
                gParentMatrix = 0;
            }
            actorDraw(a, gOt);
            if (a->held[0].file != NULL || a->held[1].file != NULL) {
                actorDrawWeapons(a, gOt);
            }
        }
    }
}

#define setPlace16(v, o) \
    v.vx = (o)->x >> 16; \
    v.vy = (o)->y >> 16; \
    v.vz = (o)->z >> 16;
#define apply16(m, v) \
    ApplyMatrixSV(m, &v, &v); \
    v.vx += (m)->t[0]; \
    v.vy += (m)->t[1]; \
    v.vz += (m)->t[2];

void lensFlareDraw(void *images, SVECTOR *pos, u32 *ot, u32 color);

/* A lens flare (0x15). */
void particleDrawLensFlare(Particle *o) {
    SVECTOR v;
    MATRIX m;
    MATRIX *mp;
    u8 *k;
    ParticleGen *gen;
    u32 *color = (u32 *)&o->color;

    if (flag(o, PF_ATTACHED)) {
        gen = o->gen;
        k = particleFindCommand(gen->script, PTC_REF_MATRIX);
        if (k != 0) {
            mp = (MATRIX *)(((u16 *)k)[2] | (((u16 *)k)[3] << 16));
            setPlace16(v, o)
            apply16(mp, v)
        } else {
            k = particleFindCommand(gen->script, PTC_HARITUKE);
            if (k != 0) {
                charPlaceBetween(&m, k[2], k[3], k[4], k[5], 0);
                mp = &m;
                setPlace16(v, o)
                apply16(mp, v)
            }
        }
    } else {
        setPlace16(v, o)
    }
    lensFlareDraw(resourceData(o->res), &v, gOt, *color);
}

void lightSet(s32 light, VECTOR *pos, CVECTOR *color, s32, s32);
void func_8033D084(SVECTOR *);        /* tool for tests: show where the light is */

/* A light (0x11): scaleX is how bright it is, rotX how much less with the distance. */
void particleDrawLight(Particle *o) {
    SVECTOR unused;
    VECTOR v;
    MATRIX unused2;
    union { MATRIX m; SVECTOR v; } u;
    CVECTOR *color = &o->color;
    AttachCommand *k;

    if (flag(o, PF_ATTACHED) && (k = particleFindCommand(o->gen->script, PTC_HARITUKE)) != 0) {
        charPlaceBetween(&u.m, k->who, k->part, k->who2, k->part2, 0);
        setPlace(v, o)
        apply(&u.m, v)
    } else {
        setPlace(v, o)
    }
    lightSet(o->number, &v, color, o->scaleX, o->rotX);
    if (gDevMachine != 0 && D_803DEFCC == o->gen) {
        u.v.vx = v.vx;
        u.v.vy = v.vy;
        u.v.vz = v.vz;
        func_8033D084(&u.v);
    }
}

/* Light for a model that is drawn by modelDrawFlags. */
#define setLight(m) \
    PushMatrix(); \
    MulMatrix0(&gParticleLight, gReflectMatrix, m); \
    SetLightMatrix(m); \
    SetColorMatrix(&gParticleLightColor); \
    backColorSet(0x20, 0x20, 0x20); \
    PopMatrix();
#define drawModel(e, flags, model, with, t, blend) \
    how = flags; \
    modelDrawFlags(how, model, with, t, gOt, (s16)((e)->scrollX >> 8), (s16)((e)->scrollY >> 8), (s32)&(e)->window, blend, *(s32 *)&o->p.color);

/* A model (0xE). */
void particleDrawModel(Particle *arg) {
    ParticleEx *o;
    MATRIX camera;
    SVECTOR rot;
    MATRIX turn;
    MATRIX light;
    s32 flags[2];
    s32 w, how;
    u8 out;
    Model *model, *with;
    s32 t;
    u16 old;

    out = particleSetGte(arg);
    o = (ParticleEx *)arg;
    model = resourceData(o->p.res);
    model->depth = o->p.depth;
    *(s32 *)&model->color = *(s32 *)&o->p.color;
    if (flag(&o->p, PF_FIXED_DEPTH)) {
        old = gDepthShift;
        gDepthShift = 0xE;
    }
    if (flag(&o->p, PF_DRAW)) {
        ParticleEx *e;

        with = 0;
        e = o;
        if (o->draw.w & 0x70000) {
            camera = *gCameraMatrix;
            if (e->draw.b.facing) {
                rot.vx = 0;
                rot.vy = ratan2(camera.m[2][0], camera.m[2][2]) & 0xFFF;
                rot.vz = 0;
                RotMatrix(&rot, &turn);
                MulMatrix(&camera, &turn);
            }
            if (e->draw.b.upright) {
                camera.m[1][0] = 0;
                camera.m[1][1] = 0x1000;
                camera.m[1][2] = 0;
                camera.m[0][1] = 0;
                camera.m[2][1] = 0;
            }
            SetMulMatrix(&camera, &o->p.m);
        }
        w = e->draw.w;
        flags[0] = w & 0x1FF;
        if (w & DRAW_MIX) {
            with = resourceData(e->mixWith);
            if (e->mixWith == 0) {
                flags[0] ^= DRAW_MIX;
            }
            e->mixTime += e->mixSpeed * (u16)gFrames;
            t = curveTime((s16)e->mixTime, e->draw.b.curve);
        }
        if (out != 0) {
            return;    /* bug: with PF_FIXED_DEPTH gDepthShift stays 0xE */
        }
        gReflectMatrix = &o->p.m;
        if (flags[0] & DRAW_LIGHT) {
            setLight(&light)
        }
        if (flag(&o->p, PF_FOG) && gFogOn != 0) {
            flags[0] |= DRAW_FOG;
        }
        drawModel(e, flags[0], model, with, t, o->p.flags & 7)
    } else {
        if (out != 0) {
            return;
        }
        if (o->p.flags & 7) {
            modelSetFlags(model, 2);
            modelSetBlend(model, (o->p.flags & 7) - 1);
        } else {
            modelClearFlags(model, 2);
        }
        if (flag(&o->p, PF_FOG) && gFogOn != 0) {
            modelSetDraw(resourceData(o->p.res), modelDrawFog);
        } else {
            modelResetDraw(resourceData(o->p.res));
        }
        modelDraw(model, gOt);
    }
    if (flag(&o->p, PF_FIXED_DEPTH)) {
        gDepthShift = (s16)old;
    }
}

#define useFog(o) (flag(o, PF_FOG) && gFogOn)

/* Pictures (3), one after the other. */
void particleDrawPictures(Particle *o) {
    u8 out = particleSetGte(o);
    s32 n;

    if (o->pictureTime != 0) {
        for (n = gFrames; n != 0; n--) {
            if (--o->pictureLeft == 0) {
                o->pictureLeft = o->pictureTime;
                o->number++;
            }
        }
    }
    if (!out) {
        if (!(u8)pictureDraw(gOt, resourceData(o->res), o->number, o->flags & 7, *(u32 *)&o->color, o->depth, flag(o, PF_FIXED_DEPTH), useFog(o))) {
            o->number = 1;
            pictureDraw(gOt, resourceData(o->res), o->number, o->flags & 7, *(u32 *)&o->color, o->depth, flag(o, PF_FIXED_DEPTH), useFog(o));
        }
    }
}

/* The same as particleDrawModel for blend modes 5 and 6: drawn twice, once it adds, once it subtracts. */
void particleDrawModelTwice(ParticleEx *arg) {
    ParticleEx *o;
    MATRIX light;
    s32 flags[2];
    s32 w, how;
    u8 out;
    Model *model, *with;
    s32 t;

    out = particleSetGte(&arg->p);
    o = arg;
    model = resourceData(o->p.res);
    model->depth = o->p.depth;
    *(s32 *)&model->color = *(s32 *)&o->p.color;
    if (flag(&o->p, PF_DRAW)) {
        ParticleEx *e;

        with = 0;
        w = o->draw.w;
        e = o;
        flags[0] = w & 0x1FF;
        if (w & DRAW_MIX) {
            with = resourceData(o->mixWith);
            if (with == 0) {
                flags[0] ^= DRAW_MIX;
            }
            o->mixTime += o->mixSpeed * (u16)gFrames;
            t = curveTime((s16)o->mixTime, o->draw.b.curve);
        }
        if (out != 0) {
            return;
        }
        gReflectMatrix = &o->p.m;
        if (flags[0] & DRAW_LIGHT) {
            setLight(&light)
        }
        if (flag(&o->p, PF_FOG) && gFogOn != 0) {
            flags[0] |= DRAW_FOG;
        }
        if ((o->p.flags & 7) == 5) {
            drawModel(e, flags[0], model, with, t, 2)
            drawModel(e, flags[0], model, with, t, 3)
        } else {
            drawModel(e, flags[0], model, with, t, 3)
            drawModel(e, flags[0], model, with, t, 2)
        }
        e->scrollX += e->scrollSpeedX * gFrames;
        e->scrollY += e->scrollSpeedY * gFrames;
    } else {
        if (out != 0) {
            return;
        }
        if (flag(&o->p, PF_FOG) && gFogOn != 0) {
            modelSetDraw(resourceData(o->p.res), modelDrawFog);
        } else {
            modelResetDraw(resourceData(o->p.res));
        }
        modelSetFlags(model, 2);
        if ((o->p.flags & 7) == 5) {
            modelSetBlend(model, 1);
            modelDraw(model, gOt);
            modelSetBlend(model, 2);
            modelDraw(model, gOt);
        } else {
            modelSetBlend(model, 2);
            modelDraw(model, gOt);
            modelSetBlend(model, 1);
            modelDraw(model, gOt);
        }
    }
}

/* The same for pictures; they stand still. */
void particleDrawPicturesTwice(Particle *o) {
#define drawPicture(blend, fog) pictureDraw(gOt, resourceData(o->res), o->number, blend, *(u32 *)&o->color, o->depth, flag(o, PF_FIXED_DEPTH), fog)
    if ((u8)particleSetGte(o) == 0) {
        if ((o->flags & 7) == 5) {
            if ((u8)drawPicture(2, useFog(o)) == 0) {
                o->number = 1;
                drawPicture(2, flag(o, PF_FOG));
            }
            drawPicture(3, flag(o, PF_FOG));
        } else {
            if ((u8)drawPicture(3, useFog(o)) == 0) {
                o->number = 1;
                drawPicture(3, flag(o, PF_FOG));
            }
            drawPicture(2, flag(o, PF_FOG));
        }
    }
}

#define gteLdv3(r0, r1, r2) { ASM_REG(12, r0); ASM_REG(13, r1); ASM_REG(14, r2); ASM("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)"); }
#define gteStsxy3(r0, r1, r2) { ASM_REG(12, r0); ASM_REG(13, r1); ASM_REG(14, r2); ASM_M("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)"); }
#define gteLdv0(r0) { ASM_REG(12, r0); ASM("lwc2 $0, 0($12); lwc2 $1, 4($12)"); }
#define gteStsxy(r0) { ASM_REG(12, r0); ASM_M("swc2 $14, 0($12)"); }
#define gteStflg(r0) { ASM_REG(12, r0); ASM_M("cfc2 $13, $31; nop; sw $13, 0($12)"); }
#define gteStszotz(r0) { ASM_REG(12, r0); ASM_M("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)"); }
#define gteStdp(r0) { ASM_REG(12, r0); ASM_M("swc2 $8, 0($12)"); }
#define gteLdrgb(r0) { ASM_REG(12, r0); ASM("lwc2 $6, 0($12)"); }
#define gteDpcs() __asm__ volatile ("nop; nop; dpcs")
#define gteStrgb(r0) { ASM_REG(12, r0); ASM_M("swc2 $22, 0($12)"); }

extern SVECTOR gPictureCorners[4];

/* Draw picture n, from 1 on. 0: there is none with that number. */
s32 pictureDraw(u32 *ot, void *file, s32 n, s32 blend, u32 color, s32 depth, u8 fixed, u8 fog) {
    ShapeFile *shapes = file;
    s32 flg, otz, dp;
    s32 abr = (blend - 1) & 3;
    Shape *shape;
    ShapePart *part;
    s32 i, count;
    POLY_FT4 *p;
    SVECTOR *a, *b, *c, *d;
    u32 uv;

    if (shapes->count < n) {
        return 0;
    }
    if (--n == -1) {
        return 1;
    }
    shape = (Shape *)(shapes->offsets[n] + (u32)shapes);
    count = shape->count;
    part = shape->parts;
    for (i = 0; i != count; i++, part++) {
        p = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        if (gPacket > gPacketEnd) {
            gPacket = (u8 *)p;
            return;
        }
        gPictureCorners[0].vx = part->x << gGteShift;
        gPictureCorners[0].vy = part->y << gGteShift;
        gPictureCorners[1].vx = (part->x + part->w) << gGteShift;
        gPictureCorners[1].vy = part->y << gGteShift;
        gPictureCorners[2].vx = part->x << gGteShift;
        gPictureCorners[2].vy = (part->y + part->h) << gGteShift;
        gPictureCorners[3].vx = (part->x + part->w) << gGteShift;
        gPictureCorners[3].vy = (part->y + part->h) << gGteShift;
        switch ((part->tpage >> 9) & 3) {
        case 0:
            a = &gPictureCorners[0];
            b = &gPictureCorners[1];
            c = &gPictureCorners[2];
            d = &gPictureCorners[3];
            break;
        case 1:
            a = &gPictureCorners[1];
            b = &gPictureCorners[0];
            c = &gPictureCorners[3];
            d = &gPictureCorners[2];
            break;
        case 2:
            a = &gPictureCorners[2];
            b = &gPictureCorners[3];
            c = &gPictureCorners[0];
            d = &gPictureCorners[1];
            break;
        case 3:
            a = &gPictureCorners[3];
            b = &gPictureCorners[2];
            c = &gPictureCorners[1];
            d = &gPictureCorners[0];
            break;
        }
        gteLdv3(a, b, c);
        __asm__ volatile ("nop; nop");
        __asm__ volatile ("rtpt");
        gteStsxy3(&p->x0, &p->x1, &p->x2);
        gteLdv0(d);
        __asm__ volatile ("nop; nop");
        __asm__ volatile ("rtps");
        gteStsxy(&p->x3);
        gteStflg(&flg);
        if (i == 0) {
            if (fixed) {
                otz = depth;
            } else {
                gteStszotz(&otz);
                otz = (otz >> gOtShift) + depth;
                if (otz >= 0x1000) {
                    otz = 0xFFF;
                }
                if (otz < 0) {
                    otz = 0;
                }
            }
        }
        if (flg < 0) {
            gPacket -= sizeof(POLY_FT4);
            break;
        }
        ((OT_TAG *)p)->addr = ((OT_TAG *)&ot[otz])->addr;
        ot[otz] = (ot[otz] & 0xFF000000) | ((u32)p & 0xFFFFFF);
        *(s32 *)&p->r0 = color;
        *(s32 *)&p->u0 = *(s32 *)&part->u;
        uv = *(u16 *)&part->u;
        uv += ((*(u32 *)&part->w & 0xFFFF00FF) | (abr << 21));
        *(s32 *)&p->u1 = uv - 1;
        p->u2 = part->u;
        p->v2 = part->v + part->h - 1;
        p->u3 = part->u + part->w - 1;
        p->v3 = part->v + part->h - 1;
        p->tag.len = 9;
        p->code = 0x2C;
        if (blend) {
            p->code = 0x2E;
        }
        if (fog) {
            gteStdp(&dp);
            gteLdrgb(&p->r0);
            gteLddp(dp);
            gteDpcs();
            gteStrgb(&p->r0);
        }
    }
    return 1;
}

void timelinesEndAll(void);
void genResetAll(void);

/* Everything about effects as at the start of a battle. */
void effectsReset(void) {
    u32 *memory;

    cameraFreePaths();
    memory = gTaskMemory;
    if (memory != 0) {
        Task *first = (Task *)(memory + 1);
        Task *end = gTaskMemoryEnd;

        first->prev = 0;
        first->next = ((u32)end - (u32)memory) >> 2;
        first->used = 0;
        end->prev = 1;
        end->next = 0;
        end->used = 1;
    }
    genResetAll();
    cameraScriptEndAll();
    timelinesEndAll();
    gFlashBackColor.r = 0;
    gFlashBackColor.g = 0;
    gFlashBackColor.b = 0;
    gFlashFrontColor.r = 0;
    gFlashFrontColor.g = 0;
    gFlashFrontColor.b = 0;
    gBlurOn = 0;
    gFogOn = 0;
}

/* Generator that is made while the game runs, with its script behind it. */
typedef struct {
    ParticleGen g;
    u8 script[4];
} NewGen;
typedef struct {
    Resource *next;
    u32 name;
    ResourceFlags flags;
    ParticleGen *data;
    NewGen gen;
} GenResource;
typedef struct { u16 code : 9, size : 6, jump : 1; } CommandHead16;

void genLink(ParticleGen *);

/* The next command of the script of a generator; some have a jump to it. */
static inline CommandHead16 *nextCommand(CommandHead16 *k) {
    if (k->jump) {
        return *(CommandHead16 **)((s32)k + (((*(u32 *)k >> 9 & 0x3F) + 3) & ~3));
    }
    return (CommandHead16 *)((s32)k + k->size);
}

/* Turn a generator on; with this flag its time starts anew. */
static inline void turnOn(ParticleGen *g) {
    genLink(g);
    if ((g->flags >> 10) & 1) {
        g->time = 0;
        g->wait = 1;
    }
}

/* Turn a generator on or off (off: 1). */
static inline void turn(ParticleGen *g, u32 off) {
    u32 flags = g->flags;

    if (off) {
        if (!(flags & 1)) {
            genUnlink(g);
        }
    } else if (flags & 1) {
        turnOn(g);
    }
    g->flags = (g->flags & ~1) | off;
}

/* Copy a generator with its script, which is in one piece then. */
GenResource *genCopy(Resource *from, s32 owner) {
    ParticleGen *g = resourceData(from);
    ParticleGen *n;
    CommandHead16 *k, *k2, *dst;
    GenResource *r;
    s32 size = sizeof(ParticleGen);

    k = (CommandHead16 *)g->script;
    if (k != 0) {
        do {
            size += k->size;
            k = nextCommand(k);
            if (k->code == 0) {
                size += k->size;
                break;
            }
        } while (k != 0);
    }
    size += sizeof(ParticleGen);
    r = memAlloc(size, owner, 1);
    resourceInit((Resource *)r);
    r->data = &r->gen.g;
    n = r->data;
    r->flags.type = ((ResourceFlags *)&from->flags)->type;
    r->flags.owner = ((ResourceFlags *)&from->flags)->owner;
    r->flags.pointer = 1;
    r->name = 0x6F646173; /* "sado" */
    r->flags.ready = 0;
    resourceAdd((Resource *)r, 0);
    n->start = g->start;
    n->length = g->length;
    n->time = g->time;
    n->interval = g->interval;
    n->wait = g->wait;
    n->more = g->more;
    n->flags = g->flags | 1;
    n->script = ((NewGen *)n)->script;
    dst = (CommandHead16 *)((NewGen *)n)->script;
    k2 = (CommandHead16 *)g->script;
    if (k2 != 0) {
        do {
            memcpy(dst, k2, k2->size);
            dst->jump = 0;
            k2 = nextCommand(k2);
            if (dst->code == 0) {
                break;
            }
            dst = (CommandHead16 *)((s32)dst + dst->size);
        } while (k2 != 0);
    }
    turn(n, (n->flags >> 2) & 1);
    resourceUse((Resource *)r);
    return r;
}

/* Where a wave is now. */
static inline s32 waveNow(ParticleGen *g, Wave *w) {
    s32 v;

    if (w->speed != 0) {
        v = rsin(((u16)g->time & 0xFFF) * w->speed + w->phase) * w->size * 16;
    } else {
        v = 0;
    }
    return v;
}

/* Run a script again for a particle that is there already: only what has no part of chance in it. */
void particleUpdateFromScript(ParticleGen *g, Particle *o) {
    ParticleCommand *k;
    VECTOR unused;
    VECTOR d;
    VECTOR scale;
    u16 head[2];

    for (k = (ParticleCommand *)g->script; k != 0;) {
        *(u16 *)head = k->head;
        if (((CommandHead *)head)->code == 0) {
            break;
        }
#define now(n) waveNow(g, (Wave *)&k->v[(n) * 4])
        switch (((CommandHead *)head)->code) {
        case PTC_POS:
            o->x = k->v[0] << 16;
            o->y = k->v[1] << 16;
            o->z = k->v[2] << 16;
            break;
        case PTC_SCALE:
            o->scaleX = k->v[0];
            o->scaleY = k->v[1];
            o->scaleZ = k->v[2];
            break;
        case PTC_ROT:
            o->rotX = k->v[0];
            o->rotY = k->v[1];
            o->rotZ = k->v[2];
            break;
        case PTC_RGB:
            o->fineColor.v[0] = k->v[0];
            o->fineColor.v[1] = k->v[1];
            o->fineColor.v[2] = k->v[2];
            break;
        case PTC_POS_SIN:
            d.vx = now(0);
            d.vy = now(1);
            d.vz = now(2);
            o->x += d.vx;
            o->y += d.vy;
            o->z += d.vz;
            break;
        case PTC_SCALE_SIN:
            o->scaleX += now(0) >> 16;
            o->scaleY += now(1) >> 16;
            o->scaleZ += now(2) >> 16;
            break;
        case PTC_SCALE_VEC_SIN:
            o->scaleStepX += now(0) >> 16;
            o->scaleStepY += now(1) >> 16;
            o->scaleStepZ += now(2) >> 16;
            break;
        case PTC_ROT_VEC:
            o->turnX = k->v[0];
            o->turnY = k->v[1];
            o->turnZ = k->v[2];
            break;
        case PTC_ROT_SIN:
            o->rotX += now(0) >> 16;
            o->rotY += now(1) >> 16;
            o->rotZ += now(2) >> 16;
            break;
        case PTC_ROT_VEC_SIN:
            o->turnX += now(0) >> 16;
            o->turnY += now(1) >> 16;
            o->turnZ += now(2) >> 16;
            break;
        case PTC_RGB_SIN:
            o->fineColor.v[0] += now(0) >> 16;
            o->fineColor.v[1] += now(1) >> 16;
            o->fineColor.v[2] += now(2) >> 16;
            break;
        case PTC_RGB_VEC_SIN:
            o->colorStepR += now(0) >> 16;
            o->colorStepG += now(1) >> 16;
            o->colorStepB += now(2) >> 16;
            break;
        case PTC_RGB_VEC:
            o->colorStepR = k->v[0];
            o->colorStepG = k->v[1];
            o->colorStepB = k->v[2];
            break;
        }
        if (((CommandHead *)head)->jump) {
            k = *(ParticleCommand **)((u8 *)k + ((((CommandHead *)k)->size + 3) & 0x7C));
        } else {
            k = (ParticleCommand *)((u8 *)k + ((CommandHead *)head)->size);
        }
    }
    if (*(s32 *)&o->rotX != 0 || o->rotZ != 0) {
        if (((u16 *)&o->flags)[1] & 1) {    /* PF_ZYX */
            RotMatrixZYX_gte((SVECTOR *)&o->rotX, &o->m);
        } else {
            RotMatrix_gte((SVECTOR *)&o->rotX, &o->m);
        }
    } else {
        o->m = gNoRotation;
    }
    if (*(s32 *)&o->scaleX != 0 || o->scaleZ != 0) {
        scale.vx = o->scaleX;
        scale.vy = o->scaleY;
        scale.vz = o->scaleZ;
        ScaleMatrix(&o->m, &scale);
    }
    if (o->turnX != 0 || *(s32 *)&o->turnY != 0) {
        o->flags |= 1 << PF_TURNS;
    }
    if (*(s32 *)&o->scaleX != 0x10001000 || *(s32 *)&o->scaleZ != 0x1000 || *(s32 *)&o->scaleStepY != 0) {
        o->flags |= 1 << PF_GROWS;
    }
}

/* Turn off the generators that belong to `name`; their particles without a limit end. */
void genEndByName(s32 name) {
    Resource *r = 0;
    ParticleGen *g;
    Task *t;

    while ((r = resourceFindNext(r, 10, name)) != 0) {
        g = resourceData(r);
        turnOff(g);
        if (gTaskMemory != 0) {
        restart:
            t = (Task *)(gTaskMemory + 1);
            if (t->next != 0) {
                do {
                    if (t->used && t->func == particleTask) {
                        Particle *o = (Particle *)t->data;

                        if (o->gen == g) {
                            if (o->life == 0) {
                                particleEnd(o);
                                goto restart;
                            }
                            o->life = 1;
                        }
                    }
                    t = taskAt(t->next);
                } while (t->next != 0);
            }
        }
    }
}

/* What a task does after the others have run. */
void taskSetDraw(void *task, void *draw) {
    ((void **)task)[-1] = draw;
}

/* What a task does in each frame. */
void taskSetFunc(void *task, void *func) {
    ((void **)task)[-2] = func;
}

/* Make the task memory. */
void taskMemoryMake(s32 size, s32 owner) {
    u32 *memory;
    Task *first;
    Task *end;

    memNameNext(gTaskMemoryName);
    memory = memAlloc(size, owner, 1);
    gTaskMemory = memory;
    gTaskMemoryEnd = end = (Task *)((u8 *)memory + size - TASK_HEAD);
    gTaskLastBeforeFree = 0;
    gTaskCount = 0;
    gFogOn = 0;
    first = (Task *)(memory + 1);
    first->prev = 0;
    first->next = ((u32)end - (u32)memory) >> 2;
    first->used = 0;
    end->prev = 1;
    end->next = 0;
    end->used = 1;
}

/* Do what a task does after the others. */
void taskDraw(void *task) {
    ((void (**)(void *))task)[-1](task);
}

/* Put a generator into the list. */
void genLink(ParticleGen *g) {
    g->next = gParticleGens;
    gParticleGens = g;
    g->time = 0;
    g->wait = g->interval;
}

/* Take it out of the list. */
void genUnlink(ParticleGen *g) {
    ParticleGen *prev = 0;
    ParticleGen *p;

    for (p = gParticleGens; p != 0; p = p->next) {
        if (p == g) {
            if (prev != 0) {
                prev->next = p->next;
            } else {
                gParticleGens = p->next;
            }
            return;
        }
        prev = p;
    }
}

/* Make a particle; it is an error if there is no memory. */
void *genMakeParticle(ParticleGen *g) {
    Particle *o = particleMakeAll(g);

    if (o == 0) {
        errorStop();
    }
    return o;
}

/* Give the task memory back. */
void taskMemoryFree(void) {
    memFree(gTaskMemory);
    gTaskMemory = 0;
    gTaskLastBeforeFree = 0;
    gTaskMemoryEnd = 0;
    gFogOn = 0;
}

/* All generators as at the start. */
void genResetAll(void) {
    Resource *r = 0;

    gParticleFrames = 0;
    while ((r = resourceFindNext(r, 10, 0)) != 0) {
        ParticleGen *g = resourceData(r);
        u32 flags = g->flags;
        u32 off = (flags >> 2) & 1;

        g->time = 0;
        if (off) {
            if (!(flags & 1)) {
                genUnlink(g);
            }
        } else if (flags & 1) {
            turnOn(g);
        }
        g->wait = 1;
        g->flags = (g->flags & ~1) | off;
    }
}

/* No generators, no flash, no fog. */
void particlesClear(void) {
    gParticleGens = 0;
    gTasksPutAway = 0;
    gTaskCount = 0;
    gFlashBackColor.r = 0;
    gFlashBackColor.g = 0;
    gFlashBackColor.b = 0;
    gFlashFrontColor.r = 0;
    gFlashFrontColor.g = 0;
    gFlashFrontColor.b = 0;
    gBlurOn = 0;
    gFogOn = 0;
    charsSetFog(0);
}

#define scriptOf(r) (((ParticleGen *)resourceData(r))->script)

/* Set the place in the script of a generator. */
void genSetPos(Resource *r, SVECTOR *pos) {
    ParticleCommand *k = particleFindCommand(scriptOf(r), PTC_POS);

    if (k != 0) {
        k->v[0] = pos->vx;
        k->v[1] = pos->vy;
        k->v[2] = pos->vz;
    }
}

/* Get it. */
void genGetPos(Resource *r, SVECTOR *pos) {
    ParticleCommand *k = particleFindCommand(scriptOf(r), PTC_POS);

    if (k != 0) {
        pos->vx = k->v[0];
        pos->vy = k->v[1];
        pos->vz = k->v[2];
    }
}

/* Set the matrix it starts with. */
void genSetMatrix(Resource *r, MATRIX *m) {
    ParticleCommand *k = particleFindCommand(scriptOf(r), PTC_REF_MATRIX);

    if (k != 0) {
        k->v[1] = (u32)m;
        k->v[2] = (u32)m >> 16;
    }
}

/* Start a generator, from the beginning. */
void genStart(Resource *r) {
    ParticleGen *g = resourceData(r);

    if (g->flags & 1) {
        turnOn(g);
    }
    g->wait = 1;
    g->time = 0;
    g->flags &= ~1;
}

/* Stop a generator; its particles live on. */
void genStop(Resource *r) {
    ParticleGen *g = resourceData(r);

    if (!(g->flags & 1)) {
        genUnlink(g);
    }
    g->flags |= 1;
}

/* Start all with this name. */
void genStartByName(s32 name) {
    Resource *r = 0;

    while ((r = resourceFindNext(r, 10, name)) != 0) {
        ParticleGen *g = resourceData(r);

        if (g->flags & 1) {
            turnOn(g);
        }
        g->time = 0;
        g->wait = 1;
        g->flags &= ~1;
    }
}

/* Stop all with this name. */
void genStopByName(s32 name) {
    Resource *r = 0;

    while ((r = resourceFindNext(r, 10, name)) != 0) {
        ParticleGen *g = resourceData(r);

        if (!(g->flags & 1)) {
            genUnlink(g);
        }
        g->flags = (g->flags & ~1) | 1;
    }
}

void L8003F63C(void) asm(".L8003F63C");   /* an endless loop inside another function: stop */

/* Memory for a task that must exist: when there is none left, the particles that have a limit go, one by one. */
static inline void *needTask(s32 size, void *func) {
    void *r;
    Task *t;
    Particle *o;

outer:
    for (;;) {
        r = taskAlloc(size, func);
        if (r != 0) {
            return r;
        }
        t = (Task *)(gTaskMemory + 1);
        while (t->next != 0) {
            if (t->used) {
                o = (Particle *)t->data;
                if (t->func == (void *)particleTask && o->life != 0) {
                    particleEnd(o);
                    goto outer;
                }
            }
            t = taskAt(t->next);
        }
        L8003F63C();
    }
}

/* Call something later. */
typedef struct {
    s32 time;
    s32 arg;
    void (*func)(s32);
} DelayedCall;
void callLaterTask(DelayedCall *);

/* Call func(arg) after this many frames. */
void callLater(s32 frames, void (*func)(s32), s32 arg) {
    DelayedCall *o = needTask(sizeof(DelayedCall), callLaterTask);

    o->time = frames;
    o->func = func;
    o->arg = arg;
}

/* Every particle of the generator g: `found` runs for it, and can start again from `again` when the list has changed. */
#define eachParticle(g, found) \
    if (gTaskMemory == 0) { \
        return; \
    } \
again: \
    t = (Task *)(gTaskMemory + 1); \
    if (t->next == 0) { \
        return; \
    } \
    do { \
        if (t->used && t->func == particleTask) { \
            Particle *o = (Particle *)t->data; \
            if (o->gen == g) { \
                found \
            } \
        } \
        t = taskAt(t->next); \
    } while (t->next != 0);
#define endNow \
    particleEnd(o); \
    goto again;
#define endSoon \
    if (o->life == 0) { \
        particleEnd(o); \
        goto again; \
    } \
    o->life = 1;

/* Turn a generator off, with all its particles. */
void genKill(Resource *r) {
    ParticleGen *g = resourceData(r);
    Task *t;

    turnOff(g);
    eachParticle(g, endNow)
}

/* Is this the last frame of a particle? It is when its life is over or it goes below its ground. */
s32 particleIsLastFrame(Particle *o) {
    s32 life = o->life;
    s32 y;
    s32 speed;
    s32 n;
    s32 a;

    if (life != 0 && life - gFrames <= 0) {
        return 1;
    }
    y = o->y;
    speed = o->vy;
    a = o->ay;
    for (n = gFrames; n != 0; n--) {
        y += speed << gGteShift;
        speed += a;
        if (o->drag != 0) {
            speed = ((speed >> 6) * o->drag) >> 6;
        }
    }
    if (flag(o, PF_BOUNCE) && (((u16)o->ground << gGteShift) << 16) < y) {
        return 1;
    }
    return 0;
}

/* How much memory a copy of the generator takes. */
s32 genCopySize(ParticleGen *g) {
    u16 *k = (u16 *)g->script;
    s32 size = sizeof(ParticleGen);

    if (k != 0) {
        do {
            u32 head = *k;

            size += (head >> 9) & 0x3F;
            if (head & 0x8000) {
                k = *(u16 **)((u8 *)k + ((((*(u32 *)k >> 9) & 0x3F) + 3) & ~3));
            } else {
                k = (u16 *)((u8 *)k + ((head >> 9) & 0x3F));
            }
            if (!(*k & 0x1FF)) {
                size += (*k >> 9) & 0x3F;
                break;
            }
        } while (k != 0);
    }
    return size;
}

/* Put the tasks and generators away; tasksBringBack brings them back. */
s32 *tasksPutAway(s32 owner) {
    s32 *save = memAlloc(12, owner, 1);
    s32 a, b, c, n;

    memClear(save, 12);
    a = (s32)gTaskMemory;
    b = (s32)gTaskMemoryEnd;
    c = (s32)gParticleGens;
    n = gTasksPutAway;
    gTaskLastBeforeFree = 0;
    gTaskMemory = 0;
    gTaskMemoryEnd = 0;
    gParticleGens = 0;
    save[0] = a;
    save[1] = b;
    save[2] = c;
    gTasksPutAway = n + 1;
    return save;
}

/* ... bring them back. */
void tasksBringBack(s32 *save) {
    gTaskMemory = (u32 *)save[0];
    gTaskMemoryEnd = (Task *)save[1];
    gParticleGens = (ParticleGen *)save[2];
    gTasksPutAway--;
    memFree(save);
}

/* A generator from a file: its script comes right after it. */
void genFromFile(NewGen *n) {
    if (n->g.script == 0) {
        n->g.script = n->script;
        n->g.flags |= 1;
        turn(&n->g, (n->g.flags >> 2) & 1);
    }
}


/* Fog for the characters, too. */
void charsSetFog(s32 on) {
    s32 i;
    BattleChar *c;

    gFogOn = on;
    if ((u8)on != 0) {
        i = 0;
        while ((c = lookupChar(i++)) != 0) {
            actorSetDraw(c->actor, (void *)fighterDraw);
        }
    } else {
        i = 0;
        while ((c = lookupChar(i++)) != 0) {
            if ((void *)c->actor->draw == (void *)fighterDraw) {
                actorResetDraw(c->actor);
            }
        }
    }
}

/* For tasks that draw nothing. */
void taskDrawNothing(void) {
}

/* The next particle of a generator after prev; 0: the first one. */
Particle *genNextParticle(Particle *prev, Resource *r) {
    Task *t;
    Particle *o;
    s32 next;
    ParticleGen *g = resourceData(r);

    if (gTaskMemory == 0) {
        goto none;
    }
    if (prev == 0) {
        t = (Task *)(gTaskMemory + 1);
    } else {
        next = ((Task *)((u8 *)prev - TASK_HEAD))->next;
        if (next == 0) {
            goto none;
        }
        t = taskAt(next);
    }
    while (t->next != 0) {
        if (t->used && t->func == (void *)particleTask) {
            o = (Particle *)t->data;
            if (o->gen == g) {
                return o;
            }
        }
        t = taskAt(t->next);
    }
none:
    return 0;
}

/* The next task after prev that runs func; prev = 0: the first one. */
void *taskFindNext(void *prev, void *func) {
    Task *t;

    if (gTaskMemory == 0) {
        return 0;
    }
    if (prev == 0) {
        t = (Task *)(gTaskMemory + 1);
    } else {
        t = taskAt(((Task *)((u8 *)prev - TASK_HEAD))->next);
    }
    while (t->next != 0) {
        if (t->used && t->func == func) {
            return t->data;
        }
        t = taskAt(t->next);
    }
    return 0;
}

/* How long a generator runs. */
s16 genLength(Resource *r) {
    return ((ParticleGen *)resourceData(r))->length;
}

/* Turn a generator off or on; its particles stay. */
void genSetOff(void *gen, s32 off) {
#define g ((ParticleGen *)gen)
    if (off != 0) {
        if (!(g->flags & 1)) {
            genUnlink(g);
        }
    } else if (g->flags & 1) {
        turnOn(g);
    }
    g->flags = (g->flags & ~1) | (off & 1);
#undef g
}

/* As genKill. */
void genKillNow(ParticleGen *g) {
    Task *t;

    turnOff(g);
    eachParticle(g, endNow)
}

/* Turn it off; its particles with a limit end in the next frame, so what follows them still comes. */
void genEnd(ParticleGen *g) {
    Task *t;

    turnOff(g);
    eachParticle(g, endSoon)
}

/* The same for a resource. */
void genEndRes(Resource *r) {
    ParticleGen *g = resourceData(r);
    Task *t;

    turnOff(g);
    eachParticle(g, endSoon)
}

/* End a particle. */
void particleEnd(void *task) {
    Particle *o = task;

    if ((s32)o->flags < 0) {    /* PF_CLEAN_UP */
        if (o->res != 0) {
            if (flag(o, PF_OWN_ACTOR)) {
                actorFree(resourceData(o->res));
                resourceUnwrap(o->res);
            } else if ((o->res->flags & 0x3F) == 0x11) {
                lightOff(o->number);
            }
        }
        if (gProgramKind == 1) {
            if (gOtherTarget.actor == (Actor *)o) {
                gOtherTarget.actor = 0;
            }
            if (gOtherCaster.actor == (Actor *)o) {
                gOtherCaster.actor = 0;
            }
        }
    }
    taskFree(o);
}

/* The color of the light that is everywhere (GTE back color). */
void backColorSet(s32 r, s32 g, s32 b) {
    SetBackColor(r, g, b);
    gBackColor.r = r;
    gBackColor.g = g;
    gBackColor.b = b;
}

/* Cover the screen with a color. */
void screenCover(CVECTOR *color, s32 blend, u32 *ot) {
    coverScreen(ot, color, blend);
}

/* Particles must not go on to a generator that is no longer there. */
void particlesForgetGen(Resource *r) {
    u32 *memory = gTaskMemory;
    Task *t;

    if (memory != 0) {
        for (t = (Task *)(memory + 1); t->next != 0; t = taskAt(t->next)) {
            if (t->used && t->func == (void *)particleTask) {
                Particle *o = (Particle *)t->data;

                if (o->after == r) {
                    o->after = 0;
                }
            }
        }
    }
}

/* A sound (0x16): it follows the particle and stops with it. */
void particleSoundTask(Particle *arg) {
    s32 pan;
    s32 volume;
    Particle *o = arg;

    if (particleIsLastFrame(arg) & 0xFF) {
        ((s32 (*)(s32))soundStop)(arg->number); /* FAKE: the second argument is missing */
    }
    particleSoundPlace(o, &pan, &volume);
    soundVolume(0, o->number, volume);
    soundPan(0, o->number, pan);
}

/* The ground (0x13) as a particle. */
void particleDrawGround(Particle *arg) {
    u8 out;
    Particle *o;
    Ground *g;

    out = particleSetGte(arg);
    o = arg;
    g = resourceData(o->res);
    if (out == 0) {
#define half(offset) (*(u16 *)((u8 *)g + (offset)))
        half(0x1C) = o->depth;
        if (o->flags & 7) {
            half(0x12) |= 2;
            half(0x18) |= 0x62;
            half(0x18) |= ((*(u8 *)&o->flags & 7) - 1) << 5;
        } else {
            half(0x12) &= ~2;
            half(0x18) &= ~2;
        }
        if (flag(o, PF_FAR)) {
            half(0x12) |= 0x8000;
        } else {
            half(0x12) &= 0x7FFF;
        }
        *(s32 *)((u8 *)g + 0x14) = *(s32 *)&o->color;
        groundDraw(g, gOt);
    }
}

/* Memory for a task that must exist: particles make room for it. */
void *taskAllocMust(s32 size, void *func) {
    return needTask(size, func);
}

/* A generator's turn, for a task of its own. */
void genTask(ParticleGen *g) {
    if (--g->wait == -1) {
        makeParticles(g);
        g->wait = g->interval;
        if (maxDelay(g)) {
            g->wait += (rand() % maxDelay(g)) * 2;
        }
    }
}

/* Let a new particle pass one frame. */
void particleFirstFrame(void *task) {
    taskSetFunc(task, particleTask);
}

/* PF_FORWARD: turn it to where it flies. */
void particleTurnForward(Particle *o) {
    VECTOR v;
    VECTOR sq;
    SVECTOR rot;
    MATRIX m;
    s32 flat;

    v.vx = o->vx >> 8;
    v.vy = o->vy >> 8;
    v.vz = o->vz >> 8;
    Square0(&v, &sq);
    flat = SquareRoot0(sq.vx + sq.vz);
    rot.vx = 0;
    rot.vy = -ratan2(v.vz, v.vx);
    if ((o->flags >> PF_FORWARD) & 2) {
        rot.vz = 0;
    } else {
        rot.vz = ratan2(v.vy, flat);
    }
    RotMatrix(&rot, &m);
    MulMatrix0(&m, &o->m, &o->m);
}

/* Where a wave is now. */
s32 waveValue(Wave *w, ParticleGen *g) {
    s32 r = 0;

    if (w->speed != 0) {
        r = rsin(((u16)g->time & 0xFFF) * w->speed + w->phase) * w->size * 16;
    }
    return r;
}

/* The task of callLater. */
void callLaterTask(DelayedCall *o) {
    o->time -= gFrames;
    if (o->time < 0) {
        o->func(o->arg);
        taskFree(o);
    }
}

void SetFogNearFar(s32 near, s32 far, s32 h);

/* Where the fog begins and where it is thickest. */
void fogSetNearFar(s32 near, s32 far, s32 h) {
    SetFogNearFar(near, far, h);
    gFogNear = near;
    gFogFar = far;
}

/* The color of the fog. */
void fogSetColor(s32 r, s32 g, s32 b) {
    SetFarColor(r, g, b);
    gFogColor.r = r;
    gFogColor.g = g;
    gFogColor.b = b;
}
