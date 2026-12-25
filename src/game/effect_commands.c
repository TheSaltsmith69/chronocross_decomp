/* Controllers, loading the program of an effect, the commands of effect scripts, paths. */
#include "battle.h"
#include "game.h"
#include "battle_effect.h"

/* What the library writes for each port. */
typedef struct {
    u8 status;        /* 0: there is something, 0xFF: nothing */
    u8 kind;          /* high half: 4: digital, 7: with sticks, 8: multitap */
    u16 buttons;      /* the bytes the other way round, 0: held */
    u8 rightX, rightY, stickX, stickY;
} PadData;
typedef struct {
    u8 status, kind;
    PadData taps[2];  /* the first two of the multitap's four */
    u8 pad12[0x12];
} PadPort;

/* Tasks of the effect commands that change something bit by bit. */
typedef struct {
    s16 time, duration;
    s16 from, to;
} NumberFade;
typedef struct {
    s16 time, duration;
    CVECTOR from, to;
} LightFade;
typedef struct {
    u32 flags;        /* 1: in front of the characters */
    s16 time, duration;
    CVECTOR from, to;
} FlashFade;
typedef struct {
    s16 time, duration;
    CVECTOR from, to;
    s16 nearFrom, nearTo, farFrom, farTo;
} FogFade;
typedef struct {
    s16 time, duration;
    CVECTOR from, to;
    SVECTOR rotFrom, rotTo, moveFrom, moveTo;
    DVECTOR middleFrom, middleTo;
} BlurFade;
/* The value between two others that belongs to the time of the task. */
#define FADE(p, from, to) ((from) + ((to) - (from)) * (p)->time / (p)->duration)

typedef struct { s32 w[4]; } SplineWeights;   /* how much each of four points counts */
typedef struct { s32 unused0, unused4, unused8, unusedC; } PadRecord; /* one for each time the controllers are read; only the developers' tools can read it */

/* Names of generators and scripts. */
#define NAME_NEAR 0x7261656E
#define NAME_FAR  0x726166
#define NAME_RING 0x676E6972
#define NAME_ROOF 0x666F6F72
#define NAME_OWN  0x6E776F
#define NAME_MAIN 0x6E69616D

/* Types of resources. */

extern u8 gSemaphoreFreed;                 /* the semaphore has just become free */
extern s32 gSemaphore;                /* the semaphore: for how many things the battle waits */
extern u8 gActionStarting;                 /* an action is just starting */
extern void (*gActionEndFunc)(void);      /* called at the end of an action; actionFinish */
extern s32 gPort2Controller;                /* which of gControllers gets the second port */
extern u8 gMotorAlign[];               /* which motor gets which byte */
extern void *gEffectSounds;              /* sounds of the effect */
extern u8 gUnusedAF5C; /* only set */
extern void (*gEffectOtherFunc)(s32 command, EffectMsg *msg);   /* for commands nobody knows */
extern SplineWeights *gSplineWeights;     /* 5 parts of the curve, 8 steps each */
extern u8 gNoTestSettings;
extern u8 gVibrationOn;                 /* controller vibration is on */
extern PadPort gPadBuffers[2];
extern s32 gHoldTimeStep;
extern s32 gControllerReads;                /* how often the controllers have been read */
extern s32 gUnusedEB00; /* only cleared */
extern s16 gVblankButtons[2];
/* outside a console's 2 MB: only on a development machine */
extern s32 D_803486F8, D_80350710;
extern u8 D_80350714;
extern s16 D_803D2A58[];
extern s32 D_803D2A5C;
extern PadRecord D_803D2A68[16];
extern Resource *D_803DE7B4;
void func_803153EC(void *, void *);
void func_80338C80(void);

s32 PadSetAct(s32 port, u8 *data, s32 n);
s32 PadSetActAlign(s32 port, u8 *align);
void mainNothing3(void);
void sticksSwap(Controller *);
s32 buttonsToActions();               /* no prototype here: the argument is a signed halfword */
void cameraFreePaths(void);
void actorAddShadowCopy(Actor *, s32); /* put another one in its place: it stands still */

void controllerRead(PadData *pad, Controller *controller, s32 port);
void controllerSetButtons(Controller *controller, s32 buttons);
void controllerClear(Controller *controller);
void lensFlaresOn(void);
void splinePoint(s32 part, s32 step, SVECTOR *points, VECTOR *out);

/* The box around some points, and its middle. */
void pointsBox(SVECTOR *v, s32 n, SVECTOR *center, SVECTOR *max, SVECTOR *min) {
    s32 i;

    max->vx = max->vy = max->vz = -0x7FFF;
    min->vx = min->vy = min->vz = 0x7FFF;
    for (i = 0; i != n; i++) {
        if (max->vx < v[i].vx) {
            max->vx = v[i].vx;
        }
        if (max->vy < v[i].vy) {
            max->vy = v[i].vy;
        }
        if (max->vz < v[i].vz) {
            max->vz = v[i].vz;
        }
        if (min->vx > v[i].vx) {
            min->vx = v[i].vx;
        }
        if (min->vy > v[i].vy) {
            min->vy = v[i].vy;
        }
        if (min->vz > v[i].vz) {
            min->vz = v[i].vz;
        }
    }
    center->vx = (max->vx + min->vx) / 2;
    center->vy = (max->vy + min->vy) / 2;
    center->vz = (max->vz + min->vz) / 2;
}

/* Time from 0 to 0x1000 (then back again) on a curve: 1: sine, 2: 1 - cosine of a quarter turn,
 * 3 and 4: the same with a half turn. */
s32 curveTime(s32 t, s32 curve) {
    s32 v;

    if ((t >> 12) & 1) {
        t = 0x1000 - (t & 0xFFF);
    } else {
        t &= 0xFFF;
    }
    switch (curve) {
    case 1:
        v = rsin(t / 4);
        break;
    case 2:
        v = 0x1000 - rcos(t / 4);
        break;
    case 3:
        if (t > 0x800) {
            v = 0x1000 - (rsin(t / 2) >> 1);
        } else {
            v = rsin(t / 2) >> 1;
        }
        break;
    case 4:
        v = 0x800 - rcos(t / 2) / 2;
        break;
    case 0:
    default:
        v = t;
        break;
    }
    return v;
}

/* Make a light for the effect editor. */
Resource *lightMakeForEditor(void) {
    Resource *res = toolsAlloc(0x20);

    memClear(res, 0x20);
    resourceInit(res);
    res->flags = (res->flags & ~0x3F) | RES_LIGHT;
    res->name = toolsNewName(RES_LIGHT, 0);
    resourceAdd(res, D_803DE7B4);
    resourceUse(res);
    return res;
}

/* "The semaphore has been lowered too often" */
const char gBadSemaphoreText[] = "\x96\xB3\x8C\xF8\x82\xC8\x83\x5A\x83\x7D\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x45\x83\x93\x83\x5E\x8C\xB8\x8E\x5A";

/* Start the action that the battle has planned. */
void actionStart(void) {
    if (gSemaphore != 0) {
        /* "ActionStart must not be called during an action" */
        errorPrint("Action\x92\x86\x82\xC9" "ActionStart\x82\xA9\x82\xAF\x82\xBF\x82\xE1\x82\xA2\x82\xAF\x82\xDC\x82\xB9\x82\xF1");
        return;
    }
    gActionStarting = 1;
    actionBegin();
    Kz_ActionStart();
    gActionStarting = 0;
    if (gSemaphore == 0 && gActionEndFunc != NULL) {
        gActionEndFunc();
    }
}

/* What is called at the end of an action. */
void actionSetEndFunc(void *func) {
    gActionEndFunc = func;
}

/* Load what the planned action needs. */
void actionRead(void) {
    Kz_ActionRead();
}

/* Nothing to wait for. */
void semaphoreReset(void) {
    gSemaphoreFreed = 0;
    gSemaphore = 0;
    gSemaphoreUps = 0;
}

/* The semaphore: one more thing to wait for. */
void semaphoreUp(void) {
    gSemaphore++;
}

/* One less. */
void semaphoreDown(void) {
    s32 n = gSemaphore - 1;

    gSemaphore = n;
    if (n == 0) {
        gSemaphoreFreed = 1;
    } else if (n < 0) {
        errorPrint((char *)gBadSemaphoreText);
    }
}

/* An action is over. */
void actionFinish(void) {
    if (gProgramKind == 0) {
        effectEnd();
    } else {
        actionEnd();
        attackClear();
    }
}

/* Every frame: when nothing is left to wait for and nobody runs a command any more, the action is over. */
void actionCheckEnd(void) {
    s32 i;
    BattleChar *who;
    Actor *actor;

    if (gSemaphoreFreed != 0 && gSemaphore == 0) {
        i = 0;
        if (getAction()->kind == 1) {
            while ((who = lookupChar(i)) != NULL) {
                actor = who->actor;
                if ((who->flags & 1) && actor->args != NULL) {
                    return;
                }
                i++;
            }
        } else {
            while ((who = lookupChar(i)) != NULL) {
                if (who->actor->args != NULL) {
                    return;
                }
                i++;
            }
        }
        if (gActionStarting == 0 && gActionEndFunc != NULL) {
            gActionEndFunc();
            gSemaphoreFreed = 0;
        }
    }
}

/* Get the controllers ready. */
void controllersInit(void) {
    s32 i;

    if (gDevMachine != 0) {
        func_803153EC(&gPadBuffers[0], &gPadBuffers[1]);
    } else {
        PadInitDirect((u8 *)&gPadBuffers[0], (u8 *)&gPadBuffers[1]);
    }
    gRepeatMask = 0;
    gPadBuffers[0].status = 0xFF;
    gPadBuffers[1].status = 0xFF;
    gControllers[0].motors = 0;
    gControllers[1].motors = 0;
    PadSetAct(0, gControllers[0].motorNow, 2);
    PadStartCom();
    PadSetActAlign(0, gMotorAlign);
    gVblankButtons[0] = 0;
    gVblankButtons[1] = 0;
    if (gDevMachine != 0) {
        for (i = 0; i < 16; i++) {
            D_803D2A68[i].unused0 = -1;
            D_803D2A68[i].unused4 = 0;
            D_803D2A68[i].unused8 = 0;
        }
        D_803D2A58[1] = 0;
        D_803D2A58[0] = 0;
        D_803D2A5C = 0;
    }
}

/* Read the controllers. */
void controllersRead(void) {
    s32 i, k;
    PadData *tap;

    gHoldTimeStep = 1;
    gControllerReads++;
    if (gNoTestTools == 0) {
        if (D_803486F8 == 0) {
            if (gControllers[gPort2Controller].pressed & 1) {
                D_80350714 = D_80350714 == 0;
            }
        }
        if (D_80350714 != 0 && D_80350710 != 0) {
            func_80338C80();
        }
    }
    for (i = 0; i != 2; i++) {
        k = 0;
        if (i == 1) {
            k = gPort2Controller;
        }
        if (gPadBuffers[i].status == 0 && (gPadBuffers[i].kind >> 4) == 8 && i == 0) {
            tap = gPadBuffers[0].taps;
            for (; i != 2; i++, tap++) {
                k = 0;
                if (i == 1) {
                    k = gPort2Controller;
                }
                controllerRead(tap, &gControllers[k], i);
            }
            break;
        }
        controllerRead((PadData *)&gPadBuffers[i], &gControllers[k], i << 4);
    }
    if (gDevMachine != 0) {
        D_803D2A5C = (D_803D2A5C + 1) & 0xF;
        D_803D2A68[D_803D2A5C].unusedC = 0;
    }
    gPadBuffers[0].status = 0xFF;
    gPadBuffers[1].status = 0xFF;
    gVblankButtons[0] = 0;
    gVblankButtons[1] = 0;
    mainNothing3();
}

/* What one controller says; the left stick counts as the arrow buttons, too. */
void controllerRead(PadData *pad, Controller *controller, s32 port) {
    s32 state;
    u16 r;
    u16 k;
    u32 kind;
    s32 portBits;

    if (pad->status == 0) {
        kind = pad->kind >> 4;
        state = PadGetState(port);
        if (state < 2) {
            controller->motors = 0;
        }
        if (controller->motors == 0) {
            if (PadInfoAct(port, -1, 1) == 0) {
                if (state == 2) {
                    controller->motors = 1;
                }
            } else if (state == 6 && PadSetActAlign(port, gMotorAlign) != 0) {
                controller->motors = 1;
            }
        }
        controller->motorNow[0] = controller->motorNext[0];
        controller->motorNow[1] = controller->motorNext[1];
        controller->motorNext[0] = 0;
        controller->motorNext[1] = 0;
        controller->stickY = 0;
        controller->stickX = 0;
        controller->rightY = 0;
        controller->rightX = 0;
        if (controller->motors != 0) {
            switch (kind) {
            case 7: {
                    u32 h;

                    controller->analog = 1;
                    h = pad->buttons;
                    controller->rightX = pad->rightX;
                    controller->rightY = pad->rightY;
                    controller->stickX = pad->stickX;
                    controller->stickY = pad->stickY;
                    r = ~((h >> 8) | ((h & 0xFF) << 8));
                    sticksSwap(controller);
                    k = r;
                    if (controller->stickX < 0x40) {
                        k = r | PAD_LEFT;
                    }
                    if (controller->stickX > 0xC0) {
                        k |= PAD_RIGHT;
                    }
                    if (controller->stickY < 0x40) {
                        k |= PAD_UP;
                    }
                    if (controller->stickY > 0xC0) {
                        k |= PAD_DOWN;
                    }
                    portBits = k << 16;
                    portBits >>= 16;
                    controller->raw = k;
                    break;
                }
            case 4: {
                    u32 h;

                    controller->analog = 0;
                    h = pad->buttons;
                    k = ~((h >> 8) | ((h & 0xFF) << 8));
                    portBits = k << 16;
                    portBits >>= 16;
                    controller->raw = k;
                    break;
                }
            default:
                return;
            }
            r = buttonsToActions(portBits);
            k = r;
            if (gProgramKind == 0 && gNoTestSettings != 0) {
                if (r & 8) {
                    k = r | buttonsToActions(PAD_CANCEL);
                }
                if (k & 4) {
                    k |= buttonsToActions(PAD_OK);
                }
            }
            controllerSetButtons(controller, k & 0xFFFF);
            return;
        }
    }
    controllerClear(controller);
}

/* Let a controller rumble in the next frame. */
void controllerRumble(Controller *controller, s32 small, s32 big) {
    s32 force = controller->motorNext[0];
    s32 b = controller->motorNext[1];

    if (gVibrationOn != 0 && gFrames != 0) {
        force += small;
        if (force != 0) {
            force = 1;
        }
        b += big;
        controller->motorNext[0] = force;
        if ((u32)b > 0xFF) {
            b = 0xFF;
        }
        controller->motorNext[1] = b;
    }
}

/* Vibration on or off. */
void controllerSetVibration(s32 isOn) {
    gVibrationOn = isOn;
}

/* New buttons: what has been pressed, let go, held for long. */
void controllerSetButtons(Controller *controller, s32 buttons) {
    s32 t = controller->held;
    u16 old = t;

    do { /* FAKE: only steers register allocation */
        t = buttons & ~t;
    } while (0);
    controller->held = buttons;
    controller->pressed = t;
    controller->repeat = t;
    controller->released = old & ~buttons;
    controller->time = gControllerReads;
    if (controller->pressed != 0 || controller->released != 0) {
        controller->holdTime = 0;
    } else {
        controller->holdTime += gHoldTimeStep;
    }
    if (controller->holdTime > gRepeatDelay && !(controller->holdTime & gRepeatMask)) {
        controller->repeat = controller->held;
    }
}

/* Nobody there. */
void controllerClear(Controller *controller) {
    controller->motorNext[0] = 0;
    controller->motorNext[1] = 0;
    controller->motorNow[0] = 0;
    controller->motorNow[1] = 0;
    controller->stickY = 0;
    controller->stickX = 0;
    controller->rightY = 0;
    controller->rightX = 0;
    controller->analog = 0;
    controller->time = 0;
    controller->holdTime = 0;
    controller->held = 0;
    controller->released = 0;
    controller->pressed = 0;
    controller->repeat = 0;
}

/* Start the effect as soon as it is there. */
void effectStartWhenLoaded(void) {
    if (gEffectRuns == 0) {
        gEffectStartsLoaded = 1;
    }
}

/* Loading an effect, one file after the other: sounds, resources ("prd"), program. */
void effectLoadStep(void) {
    static const char prd[8] = "prd";
    s32 n = gEffectFirstFile;
    s32 size, file;
    void *place;

loop:
    if (gEffectLoadStep != 0 && filesLoading() == 0) {
        fileSetDirectory(0xB);
        switch (gEffectLoadStep) {
        case 1:
            DrawSync(0);
            if (gEffectSounds != NULL) {
                memFree(gEffectSounds);
            }
            gEffectSounds = NULL;
            gEffectLoadStep++;
            goto loop;
        case 2:
            cameraFreePaths();
            file = n + 2;
            size = fileSize(file);
            memNameNext((char *)prd);
            place = memAlloc(size, 0, 1);
            fileLoad(file, place, 0);
            gEffectFile = place;
            gEffectLoadStep++;
            goto loop;
        case 3:
            if (gFromDisc == 0) {
                if (gEffectFile != NULL) {
                    toolsFileLoaded(gEffectFile, 0xB, (s16)(n + 2));
                }
            }
            fileLoad(n + 3, EFFECT_PROGRAM, 0);
            gEffectLoadStep++;
            goto loop;
        case 4:
            gEffectLoadStep = 0;
            break;
        }
    }
}

/* No effect, and none is being loaded. */
void effectClear(void) {
    gEffectLoadStep = 0;
    gEffectFirstFile = 0;
    gEffectStartsLoaded = 0;
    gEffectFile = NULL;
    gEffectRuns = 0;
    gEffectModel = NULL;
}

/* Every frame: the program of the effect. */
void effectFrame(void) {
    if (gEffectRuns) {
        runEffect(EFFECT_FRAME, NULL);
    }
}

/* Turn off the lens flares (0x15) of the place during an effect. */
void lensFlaresOff(void) {
    Resource *res = NULL;

    while ((res = resourceFindNext(res, RES_GENERATOR, 0)) != NULL) {
        ParticleGen *gen = resourceData(res);

        if (((s16 *)particleFindCommand(gen->script, PTC_GRA_RESOURCE))[6] == 0x15) {
            genKill(res);
            genSetOff(gen, 1);
        }
    }
}

/* Let them go on. */
void lensFlaresOn(void) {
    Resource *res = NULL;

    while ((res = resourceFindNext(res, RES_GENERATOR, 0)) != NULL) {
        ParticleGen *gen = resourceData(res);

        if (((s16 *)particleFindCommand(gen->script, PTC_GRA_RESOURCE))[6] == 0x15) {
            genKill(res);
            genSetOff(gen, 0);
        }
    }
}

/* Start the effect that has been loaded. */
void effectStart(void) {
    s32 (*effect)(s32, EffectMsg *) = (s32 (*)(s32, EffectMsg *))0x801C5E04;
    Resource *res = gEffectFile;
    s32 i;
    BattleChar *who;

    soundVolumeFade(0, 0x100, 0x3C, 0);
    fogSetColor(0x80, 0x80, 0x80);
    fogSetNearFar(0x4000, 0x5000, gCameraLens);
    cameraScriptEndByName(0);
    timelineEnd(NULL);
    if (gEffectModel != NULL) {
        cameraScriptEndByName(0);
        fileClose(gEffectModel);
        memFree(gEffectModel);
        cameraFreePaths();
        gEffectModel = NULL;
    }
    if (gEffectFile != NULL) {
        i = 0;
        while ((who = lookupChar(i)) != NULL) {
            if (who->actor->other != NULL) {
                actorFreeShadowCopy(who->actor);
            }
            i++;
        }
        gOtherTarget.actor = NULL;
        gOtherCaster.actor = NULL;
        fileOpen(res);
        fileUseAll(res);
        fileDropAfterDraw(res);
        fileMakeAll(res);
        instructionCacheClear();
        gEffectRuns = 1;
        gAttackLoaded = 1;
        effect(EFFECT_START, NULL);
        lensFlaresOff();
    }
}

/* End the effect and free its memory. */
void effectEnd(void) {
    if (gEffectFile != NULL) {
        effectRunCommand(EFFECT_END, NULL);
        fileClose(gEffectFile);
        memFree(gEffectFile);
        gEffectFile = NULL;
        memFree(EFFECT_PROGRAM);
        gAttackLoaded = 0;
        gGroundDepthNext = 100;
    }
    gEffectRuns = 0;
    lensFlaresOn();
}

/* Who gets the commands that effectCommand does not know, ... */
void effectSetCommandFunc(void *func) {
    gEffectOtherFunc = func;
}

/* ... nobody. */
void effectClearCommandFunc(void) {
    gEffectOtherFunc = NULL;
}

/* Task: the color of a flash over the whole screen. */
void flashTask(FlashFade *t) {
    CVECTOR color;
    s16 frames = gFrames;

    if (frames != 0) {
        if (t->duration != 0) {
            color.r = FADE(t, t->from.r, t->to.r);
            color.g = FADE(t, t->from.g, t->to.g);
            color.b = FADE(t, t->from.b, t->to.b);
        }
        t->time += frames;
        if (t->duration < t->time) {
            color = t->to;
            taskFree(t);
        }
        if (t->flags & 1) {
            gFlashFrontColor = color;
        } else {
            gFlashBackColor = color;
        }
    }
}

/* Task: the light that is everywhere. */
void lightTask(LightFade *t) {
    CVECTOR color;

    if (gFrames != 0) {
        if (t->duration != 0) {
            color.r = FADE(t, t->from.r, t->to.r);
            color.g = FADE(t, t->from.g, t->to.g);
            color.b = FADE(t, t->from.b, t->to.b);
        }
        t->time += gFrames;
        if (t->duration < t->time) {
            color = t->to;
            taskFree(t);
        }
        backColorSet(color.r, color.g, color.b);
    }
}

/* Task: the fog. */
void fogTask(FogFade *fade) {
    CVECTOR color;
    s32 near, far;
    s32 u, t, w, way, nearFrom, farFrom;
    s16 frames = gFrames;

    if (frames != 0) {
        if (fade->duration != 0) {
            u = (fade->to.r - fade->from.r) * fade->time;
            color.r = fade->from.r + u / fade->duration;
            u = (fade->to.g - fade->from.g) * fade->time;
            color.g = fade->from.g + u / fade->duration;
            u = (fade->to.b - fade->from.b) * fade->time;
            color.b = fade->from.b + u / fade->duration;
            nearFrom = fade->nearFrom;
            w = fade->nearTo - nearFrom;
            t = w * fade->time;
            near = nearFrom + t / fade->duration;
            farFrom = fade->farFrom;
            way = fade->farTo - farFrom;
            t = way * fade->time;
            far = farFrom + t / fade->duration;
            do {
                if (way) u = 1; /* FAKE: leaves no code, decides registers */
            } while (0);
        }
        fade->time += frames;
        if (fade->duration < fade->time) {
            color = fade->to;
            near = fade->nearTo;
            far = fade->farTo;
            taskFree(fade);
        }
        fogSetNearFar(near, far, gCameraLens);
        fogSetColor(color.r, color.g, color.b);
    }
}

/* Task: the blur. A mistake: blue takes the values of green until the last frame. */
void blurTask(BlurFade *t) {
    CVECTOR color;
    SVECTOR move, rot;
    DVECTOR middle;
    s16 frames = gFrames;

    if (frames != 0) {
        if (t->duration != 0) {
            color.r = FADE(t, t->from.r, t->to.r);
            color.g = FADE(t, t->from.g, t->to.g);
            color.b = FADE(t, t->from.g, t->to.g);
            rot.vx = FADE(t, t->rotFrom.vx, t->rotTo.vx);
            rot.vy = FADE(t, t->rotFrom.vy, t->rotTo.vy);
            rot.vz = FADE(t, t->rotFrom.vz, t->rotTo.vz);
            move.vx = FADE(t, t->moveFrom.vx, t->moveTo.vx);
            move.vy = FADE(t, t->moveFrom.vy, t->moveTo.vy);
            move.vz = FADE(t, t->moveFrom.vz, t->moveTo.vz);
            middle.vx = FADE(t, t->middleFrom.vx, t->middleTo.vx);
            middle.vy = FADE(t, t->middleFrom.vy, t->middleTo.vy);
        }
        t->time += frames;
        if (t->time > t->duration) {
            color = t->to;
            rot = t->rotTo;
            move = t->moveTo;
            middle = t->middleTo;
            taskFree(t);
        }
        gBlurColor = color;
        gBlurMove = move;
        gBlurRotation = rot;
        gBlurMiddle = middle;
    }
}

/* End all tasks with this function. */
void taskEndAllOf(void *func) {
    void *found = NULL;

    while ((found = taskFindNext(found, func)) != NULL) {
        taskFree(found);
    }
}

/* Stop the generators with this name, ... */
void genOffByName(s32 name) {
    Resource *res = NULL;

    while ((res = resourceFindNext(res, RES_GENERATOR, name)) != NULL) {
        genKill(res);
        genSetOff(resourceData(res), 1);
    }
}

/* ... let them go on. */
void genOnByName(s32 name) {
    Resource *res = NULL;

    while ((res = resourceFindNext(res, RES_GENERATOR, name)) != NULL) {
        s16 *gen = resourceData(res);

        if (gen[3] == 0) {
            genSetOff(gen, 0);
        }
    }
}

/* The four parts of the place: off ... */
void bgNearOff(void) {
    genOffByName(NAME_NEAR);
}

/* The far part off. */
void bgFarOff(void) {
    genOffByName(NAME_FAR);
}

/* The ring off. */
void bgRingOff(void) {
    genOffByName(NAME_RING);
}

/* The roof off. */
void bgRoofOff(void) {
    genOffByName(NAME_ROOF);
}

/* ... and on. */
void bgRingOn(void) {
    genOnByName(NAME_RING);
}

/* The near part on ... */
void bgNearOn(void) {
    genOnByName(NAME_NEAR);
}

/* The far part on. */
void bgFarOn(void) {
    genOnByName(NAME_FAR);
}

/* The roof on. */
void bgRoofOn(void) {
    genOnByName(NAME_ROOF);
}

/* Task: how far the ground goes back. */
void groundDepthTask(NumberFade *t) {
    s16 v;

    if (gFrames != 0) {
        if (t->duration != 0) {
            v = FADE(t, t->from, t->to);
        }
        t->time += gFrames;
        if (t->duration < t->time) {
            v = t->to;
            taskFree(t);
        }
        gGroundDepthNext = v;
    }
}

/* Free the file that effectImagesTask has used. */
void effectImagesFree(void *task) {
    if (gEffectSounds != NULL) {
        memFree(gEffectSounds);
    }
    gEffectSounds = NULL;
    taskFree(task);
    semaphoreDown();
}

/* Task: use a file as soon as it has been loaded. */
void effectImagesTask(void *task) {
    if (filesLoading() == 0) {
        imagesLoad(gEffectSounds, 0, 0, 0, 0, 0, 0);
        taskSetFunc(task, effectImagesFree);
    }
}

/* Task: the color of a character. */
void charColorTask(ColorFade *t) {
    CVECTOR color;
    Actor *actor;

    if (gFrames != 0) {
        actor = t->target->actor;
        if (t->duration != 0) {
            color.r = FADE(t, t->from.r, t->to.r);
            color.g = FADE(t, t->from.g, t->to.g);
            color.b = FADE(t, t->from.b, t->to.b);
        }
        t->time += gFrames;
        if (t->duration < t->time) {
            color = t->to;
            taskFree(t);
        }
        actor->color.r = color.r;
        actor->color.g = color.g;
        actor->color.b = color.b;
    }
}

/* Run one command of an effect script; docs/effect_commands.md has more about them. */
s32 effectCommand(s32 cmd, EffectMsg *msg) {
    EffectMsg *args = msg;
    s16 *arg = msg->h;
    SchedulerTask *timeline = gTimelineNow;
    BattleChar *w;
    s32 i;

    switch (cmd) {
    case EFFECT_END:
        break;
    case EFC_FACE_DIRECTION_RESET:
        i = 0;
        while ((w = lookupTarget(i)) != NULL) {
            if (w->actor->pos.vx > 0) {
                w->actor->rot.vy = 0x400;
            } else {
                w->actor->rot.vy = -0x400;
            }
            i++;
        }
        i = 0;
        while ((w = lookupCaster(i)) != NULL) {
            if (w->actor->pos.vx > 0) {
                w->actor->rot.vy = 0x400;
            } else {
                w->actor->rot.vy = -0x400;
            }
            i++;
        }
        break;
    case EFC_SCHEDULER:
        if (timeline->target != 0) {
            Resource *res = timelineCopy(resourceFind(RES_SCRIPT, args->w[3]), 1);

            timelineSetTargets(resourceData(res), 0, timeline->target);
            timelineStart2(resourceData(res), res->name)->parentTarget = timeline->target;
            timelineRunLast();
        } else if (timeline->parentTarget != 0) {
            Resource *res = timelineCopy(resourceFind(RES_SCRIPT, args->w[3]), 1);

            timelineSetTargets(resourceData(res), 0, timeline->parentTarget);
            timelineStart2(resourceData(res), args->w[3])->parentTarget = timeline->parentTarget;
            timelineRunLast();
        } else {
            timelineStart2(resourceData(resourceFind(RES_SCRIPT, args->w[3])), args->w[3])->parentTarget = timeline->target;
            timelineRunLast();
        }
        break;
    case EFC_SCH_END:
        if (timeline->target != 0) {
            if (args->w[2] == 0) {
                args->w[2] = (s32)resourceFind(RES_GENERATOR, args->w[3]);
                if (args->w[2] == 0) {
                    break;
                }
            }
            genStart(effectGenCopyFor((Resource *)args->w[2], 0, timeline->target));
        } else {
            if (args->w[2] == 0) {
                args->w[2] = (s32)resourceFind(RES_GENERATOR, args->w[3]);
                if (args->w[2] == 0) {
                    break;
                }
            }
            genStart((Resource *)args->w[2]);
        }
        break;
    case EFC_BOSS_MODE:
        gBossFight = 1;
        break;
    case EFC_TARGET_SEQ:
        w = lookupTarget(args->h[5] + timeline->target);
        if (w != NULL) {
            w->motion = args->h[4] + 0x80;
            scriptStart(w->actor, args->h[4] + 0x80, 7);
        }
        break;
    case EFC_RING_OT: {
            NumberFade *fade;

            taskEndAllOf(groundDepthTask);
            fade = taskAllocMust(8, groundDepthTask);
            fade->time = 0;
            fade->duration = args->h[2];
            fade->to = args->h[4];
            fade->from = gGroundDepthNext;
            groundDepthTask(fade);
            break;
        }
    case EFC_RING_OT_DEFAULT: {
            NumberFade *fade;

            taskEndAllOf(groundDepthTask);
            fade = taskAllocMust(8, groundDepthTask);
            fade->time = 0;
            fade->duration = args->h[2];
            fade->from = gGroundDepthNext;
            fade->to = 100;
            groundDepthTask(fade);
            break;
        }
    case EFC_VIB_L:
        if (timeline->rumbleTime != 0) {
            timeline->rumble += timeline->rumbleSpeed * timeline->rumbleTime;
            if (timeline->rumble < 0) {
                timeline->rumble = 0;
            }
        }
        if (arg[2] != 0) {
            timeline->rumbleSpeed = ((args->h[4] << 7) - timeline->rumble) / arg[2];
            timeline->rumbleTime = arg[2];
        } else {
            timeline->rumbleSpeed = args->h[4] << 7;
            timeline->rumbleTime = 0;
        }
        break;
    case EFC_VIB_R:
        timeline->smallMotor = arg[2];
        break;
    case EFC_JOUTYU_RELOAD:
        taskEndAllOf(effectImagesTask);
        taskAllocMust(0, effectImagesTask);
        fileSetDirectory(0xB);
        gEffectSounds = memAlloc(fileSize(3), 1, 1);
        fileLoad(3, gEffectSounds, 0);
        semaphoreUp();
        gUnusedAF5C = 1;
        break;
    case EFC_AMBIENT_LIGHT: {
            LightFade *fade;

            taskEndAllOf(lightTask);
            fade = taskAllocMust(0xC, lightTask);
            fade->time = 0;
            fade->duration = args->h[2];
            fade->to.r = args->b[8];
            fade->to.g = args->b[9];
            fade->to.b = args->b[10];
            fade->from = gBackColor;
            lightTask(fade);
            break;
        }
    case EFC_LIGHT_CLEAR:
        lightOff(0);
        lightOff(1);
        lightOff(2);
        break;
    case EFC_ACTOR_LIGHT_ON:
        i = 0;
        while ((w = lookupChar(i)) != NULL) {
            actorSetFlags(w->actor, 0x100);
            i++;
        }
        break;
    case EFC_ACTOR_LIGHT_OFF:
        i = 0;
        while ((w = lookupChar(i)) != NULL) {
            actorClearFlags(w->actor, 0x100);
            i++;
        }
        break;
    case EFC_TARGET_LIGHT_ON:
        i = 0;
        while ((w = lookupTarget(i)) != NULL) {
            actorSetFlags(w->actor, 0x100);
            i++;
        }
        break;
    case EFC_TARGET_LIGHT_OFF:
        i = 0;
        while ((w = lookupTarget(i)) != NULL) {
            actorClearFlags(w->actor, 0x100);
            i++;
        }
        break;
    case EFC_CASTER_LIGHT_ON:
        i = 0;
        while ((w = lookupCaster(i)) != NULL) {
            actorSetFlags(w->actor, 0x100);
            i++;
        }
        break;
    case EFC_CASTER_LIGHT_OFF:
        i = 0;
        while ((w = lookupCaster(i)) != NULL) {
            actorClearFlags(w->actor, 0x100);
            i++;
        }
        break;
    case EFC_OLD_SLOW:
        if (args->h[5] == 0) {
            gFrameVblanks = args->b[8];
            break;
        }
        /* fall through */
    case EFC_NEW_SLOW:
        gSlowMotion = args->b[8];
        break;
    case EFC_ACTOR_FOG_OFF:
        i = 0;
        while ((w = lookupChar(i)) != NULL) {
            actorResetDraw(w->actor);
            i++;
        }
        break;
    case EFC_CASTER_FOG_OFF:
        i = 0;
        while ((w = lookupCaster(i)) != NULL) {
            actorResetDraw(w->actor);
            i++;
        }
        break;
    case EFC_TARGET_FOG_OFF:
        i = 0;
        while ((w = lookupTarget(i)) != NULL) {
            actorResetDraw(w->actor);
            i++;
        }
        break;
    case EFC_TARGET_FREEZE:
        w = lookupTarget(args->h[4]);
        if (w != NULL) {
            actorAddShadowCopy(w->actor, 1);
        }
        break;
    case EFC_CASTER_FREEZE:
        w = lookupCaster(args->h[4]);
        if (w != NULL) {
            actorAddShadowCopy(w->actor, 1);
        }
        break;
    case EFC_CASTER_UNFREEZE:
        w = lookupCaster(args->h[4]);
        if (w != NULL) {
            actorFreeShadowCopy(w->actor);
        }
        break;
    case EFC_TARGET_UNFREEZE:
        w = lookupTarget(args->h[4]);
        if (w != NULL) {
            actorFreeShadowCopy(w->actor);
        }
        break;
    case EFC_ALL_TARGET_FREEZE:
        i = 0;
        while ((w = lookupTarget(i++)) != NULL) {
            actorAddShadowCopy(w->actor, 1);
        }
        break;
    case EFC_ALL_TARGET_SHADOW_OFF:
        i = 0;
        while ((w = lookupTarget(i++)) != NULL) {
            w->actor->flags &= ~0x200;
        }
        break;
    case EFC_ALL_TARGET_SHADOW_ON:
        i = 0;
        while ((w = lookupTarget(i++)) != NULL) {
            w->actor->flags |= 0x200;
        }
        break;
    case EFC_ALL_TARGET_UNFREEZE:
        i = 0;
        while ((w = lookupTarget(i++)) != NULL) {
            actorFreeShadowCopy(w->actor);
        }
        break;
    case EFC_DAM_VALUE:
        w = lookupTarget(args->h[4]);
        if (w != NULL) {
            numberShowTarget(w);
        }
        break;
    case EFC_DAM_VALUE_ALL:
        i = 0;
        while ((w = lookupTarget(i)) != NULL) {
            numberShowTarget(w);
            i++;
        }
        break;
    case EFC_CASTER_ALL_SEQ:
        i = 0;
        while ((w = lookupCaster(i)) != NULL) {
            w->motion = args->h[4] + 0x80;
            scriptStart(w->actor, args->h[4] + 0x80, w->partner);
            i++;
        }
        break;
    case EFC_TARGET_ALL_SEQ:
        i = 0;
        while ((w = lookupTarget(i)) != NULL) {
            w->motion = args->h[4] + 0x80;
            scriptStart(w->actor, args->h[4] + 0x80, 7);
            i++;
        }
        break;
    case EFC_CASTER_SEQ:
        w = lookupCaster(args->h[5]);
        if (w != NULL) {
            w->motion = args->h[4] + 0x80;
            scriptStart(w->actor, args->h[4] + 0x80, w->partner);
        }
        break;
    case EFC_CASTER_SYS_SEQ:
        w = lookupCaster(args->h[5]);
        if (w != NULL) {
            w->motion = args->h[4];
            scriptStart(w->actor, args->h[4], w->partner);
        }
        break;
    case EFC_TARGET_SYS_SEQ:
        w = lookupTarget(args->h[5]);
        if (w != NULL) {
            w->motion = args->h[4];
            scriptStart(w->actor, args->h[4], 0);
        }
        break;
    case EFC_TARGET_MOTION:
        w = lookupTarget(args->h[5]);
        if (w != NULL) {
            w->actor->loop = args->h[6];
            actorStartMotion(w->actor, args->h[4], 0x20);
        }
        break;
    case EFC_MUSIC_VOL:
        songFade(0, args->h[2], args->h[4]);
        break;
    case EFC_BG_ON:
        bgNearOn();
        bgFarOn();
        bgRoofOn();
        /* fall through */
    case EFC_BG_RING_ON:
        bgRingOn();
        break;
    case EFC_BG_OFF:
        bgNearOff();
        bgFarOff();
        bgRoofOff();
        /* fall through */
    case EFC_BG_RING_OFF:
        bgRingOff();
        break;
    case EFC_BG_FAR_ON:
        bgFarOn();
        break;
    case EFC_BG_FAR_OFF:
        bgFarOff();
        break;
    case EFC_BG_NEAR_ON:
        bgNearOn();
        break;
    case EFC_BG_NEAR_OFF:
        bgNearOff();
        break;
    case EFC_BG_ROOF_ON:
        bgRoofOn();
        break;
    case EFC_BG_ROOF_OFF:
        bgRoofOff();
        break;
    case EFC_FIRE_MAGIC:
        effectStartWhenLoaded();
        break;
    case EFC_SHAKE:
        shakeStart(args->b[8], args->b[9], args->h[2]);
        break;
    case EFC_FOG_ON:
        charsSetFog(1);
        break;
    case EFC_MAJI_FOG_OFF:
        charsSetFog(0);
        break;
    case EFC_BLUR_ON:
        gBlurOn = 1;
        gBlurRotation.vx = 0;
        gBlurRotation.vy = 0;
        gBlurRotation.vz = 0;
        gBlurMove.vx = 0;
        gBlurMove.vy = 0;
        gBlurMove.vz = 0;
        gBlurColor.r = 0x80;
        gBlurColor.g = 0x80;
        gBlurColor.b = 0x80;
        gBlurBlend = 0;
        gBlurMiddle.vx = 0;
        gBlurMiddle.vy = 0;
        break;
    case EFC_BG_DECORE_ON:
        if (gBgDecoreOn != 0) {
            bgDecoreOn();
        }
        break;
    case EFC_BG_DECORE_OFF:
        if (gBgDecoreOn != 0) {
            bgDecoreOff();
        }
        break;
    case EFC_BLUR_OFF:
        gBlurOn = 0;
        break;
    case EFC_FOG: {
            FogFade *fade;

            taskEndAllOf(fogTask);
            fade = taskAllocMust(0x14, fogTask);
            fade->time = 0;
            fade->duration = args->h[2];
            fade->from = gFogColor;
            fade->nearFrom = gFogNear;
            fade->nearTo = args->h[4];
            fade->farFrom = gFogFar;
            fade->farTo = args->h[5];
            fade->to.r = args->b[12];
            fade->to.g = args->b[13];
            fade->to.b = args->b[14];
            fogTask(fade);
            break;
        }
    case EFC_BLUR: {
            BlurFade *fade;

            taskEndAllOf(blurTask);
            fade = taskAllocMust(0x34, blurTask);
            fade->time = 0;
            fade->duration = args->h[2];
            fade->from = gBlurColor;
            fade->to = *(CVECTOR *)&args->b[0x18];
            fade->rotFrom.vx = gBlurRotation.vx;
            fade->rotFrom.vy = gBlurRotation.vy;
            fade->rotFrom.vz = gBlurRotation.vz;
            fade->rotTo.vx = args->h[4];
            fade->rotTo.vy = args->h[5];
            fade->rotTo.vz = args->h[6];
            fade->moveFrom.vx = gBlurMove.vx;
            fade->moveFrom.vy = gBlurMove.vy;
            fade->moveFrom.vz = gBlurMove.vz;
            fade->moveTo.vx = args->h[7];
            fade->moveTo.vy = args->h[8];
            fade->moveTo.vz = args->h[9];
            fade->middleTo.vx = args->h[10];
            fade->middleTo.vy = args->h[11];
            fade->middleFrom.vx = gBlurMiddle.vx;
            fade->middleFrom.vy = gBlurMiddle.vy;
            gBlurBlend = args->b[0x1B];
            blurTask(fade);
            break;
        }
    case EFC_DONT_VOLUME_RESET:
        gBgDecoreOn = 1;
        break;
    case EFC_FLASH_MASK0:
    case EFC_FLASH_MASK1:
        if (cmd == EFC_FLASH_MASK1) {
            flashMask1(args->b[9], args->b[10], args->b[11], args->b[8], args->h[2]);
        } else {
            flashMask0(args->b[9], args->b[10], args->b[11], args->b[8], args->h[2]);
        }
        break;
    case EFC_SUB_SEMA:
        gSemaphoreUps++;
        break;
    case EFC_ADD_SEMA:
        semaphoreUp();
        break;
    case EFC_SEP:
        args->w[2] = (s32)resourceFind(RES_SOUNDS, args->w[3]);
        if (args->w[2] != 0) {
            soundPlayData(resourceData((Resource *)args->w[2]), args->w[5], args->h[9], args->h[8]);
        }
        break;
    case EFC_SYS_SE:
        /* its prototype has u16 */ ((void (*)(s32, s32, s32, s32))soundPlay)(args->h[4], args->w[3], args->b[11], args->b[10]);
        break;
    case EFC_ACTOR_OFF: {
            BattleChar *who;
            Actor *actor;

            i = 0;
            while ((who = lookupChar(i++)) != NULL) {
                actor = who->actor;
                if (!((who->flags >> 8) & 1)) {
                    actorSetFlags(actor, ACTOR_HIDDEN);
                }
            }
            break;
        }
    case EFC_ACTOR_ON: {
            BattleChar *who;
            Actor *actor;

            i = 0;
            while ((who = lookupChar(i++)) != NULL) {
                actor = who->actor;
                if (!((who->flags >> 8) & 1)) {
                    actorClearFlags(actor, ACTOR_HIDDEN);
                }
            }
            break;
        }
    case EFC_ENEMY_OFF: {
            s32 k;
            BattleChar *who;
            Actor *actor;

            k = 0;
            while ((who = lookupChar(k++)) != NULL) {
                actor = who->actor;
                if (!((who->flags >> 8) & 1)) {
                    if (lookupCaster(0)->model & 0x8000) {
                        if (!(who->model & 0x8000)) {
                            actorSetFlags(actor, ACTOR_HIDDEN);
                        }
                    } else {
                        if (who->model & 0x8000) {
                            actorSetFlags(actor, ACTOR_HIDDEN);
                        }
                    }
                }
            }
            break;
        }
    case EFC_ENEMY_ON: {
            s32 k;
            BattleChar *who;
            Actor *actor;

            k = 0;
            while ((who = lookupChar(k++)) != NULL) {
                actor = who->actor;
                if (!((who->flags >> 8) & 1)) {
                    if (lookupCaster(0)->model & 0x8000) {
                        if (!(who->model & 0x8000)) {
                            actorClearFlags(actor, ACTOR_HIDDEN);
                        }
                    } else {
                        if (who->model & 0x8000) {
                            actorClearFlags(actor, ACTOR_HIDDEN);
                        }
                    }
                }
            }
            break;
        }
    case EFC_TARGET_COLOR: {
            ColorFade *fade;
            Actor *actor;

            fade = taskAllocMust(0x10, charColorTask);
            fade->time = 0;
            fade->duration = args->h[2];
            fade->to.r = args->b[8];
            fade->to.g = args->b[9];
            fade->to.b = args->b[10];
            fade->target = lookupTarget(args->b[11] + timeline->target);
            actor = fade->target->actor;
            fade->from.r = actor->color.r;
            fade->from.g = actor->color.g;
            fade->from.b = actor->color.b;
            charColorTask(fade);
            break;
        }
    case EFC_KILL_GENERATER:
        if (args->w[2] != 0) {
            genEndByName(args->w[2]);
        }
        break;
    case EFC_DELETE_GENERATER:
        if (args->w[2] != 0) {
            Resource *res = resourceFind(RES_GENERATOR, args->w[2]);

            if (res != NULL) {
                genKill(res);
            }
        }
        break;
    case EFC_TARGET_OFF: {
            BattleChar *who;

            i = 0;
            while ((who = lookupTarget(i++)) != NULL) {
                actorSetFlags(who->actor, ACTOR_HIDDEN);
            }
            break;
        }
    case EFC_CASTER_VALUE:
        numberShowCaster(lookupCaster(0));
        break;
    case EFC_TARGET_ON: {
            BattleChar *who;

            i = 0;
            while ((who = lookupTarget(i++)) != NULL) {
                actorClearFlags(who->actor, ACTOR_HIDDEN);
            }
            break;
        }
    case EFC_CASTER_OFF: {
            BattleChar *who;

            i = 0;
            while ((who = lookupCaster(i++)) != NULL) {
                actorSetFlags(who->actor, ACTOR_HIDDEN);
            }
            break;
        }
    case EFC_CASTER_ON: {
            BattleChar *who;

            i = 0;
            while ((who = lookupCaster(i++)) != NULL) {
                actorClearFlags(who->actor, ACTOR_HIDDEN);
            }
            break;
        }
    case EFC_TEAMMAIT_OFF: {
            s32 k;
            BattleChar *who;
            Actor *actor;

            k = 0;
            while ((who = lookupChar(k++)) != NULL) {
                actor = who->actor;
                if (!((who->flags >> 8) & 1)) {
                    if (lookupCaster(0)->model & 0x8000) {
                        if (who->model & 0x8000) {
                            actorSetFlags(actor, ACTOR_HIDDEN);
                        }
                    } else {
                        if (!(who->model & 0x8000)) {
                            actorSetFlags(actor, ACTOR_HIDDEN);
                        }
                    }
                }
            }
            break;
        }
    case EFC_TEAMMAIT_ON: {
            s32 k;
            BattleChar *who;
            Actor *actor;

            k = 0;
            while ((who = lookupChar(k++)) != NULL) {
                actor = who->actor;
                if (!((who->flags >> 8) & 1)) {
                    if (lookupCaster(0)->model & 0x8000) {
                        if (who->model & 0x8000) {
                            actorClearFlags(actor, ACTOR_HIDDEN);
                        }
                    } else {
                        if (!(who->model & 0x8000)) {
                            actorClearFlags(actor, ACTOR_HIDDEN);
                        }
                    }
                }
            }
            break;
        }
    case 0x2A: { /* move the light for particles to this one */
            Resource *res = resourceFind(RES_LIGHT, args->w[3]);

            if (res != NULL) {
                s16 *lightMatrix = resourceData(res);

                gParticleLight.m[0][0] = lightMatrix[0];
                gParticleLight.m[0][1] = lightMatrix[1];
                gParticleLight.m[0][2] = lightMatrix[2];
                gParticleLightColor.m[0][0] = lightMatrix[3];
                gParticleLightColor.m[1][0] = lightMatrix[4];
                gParticleLightColor.m[2][0] = lightMatrix[5];
                SetColorMatrix(&gParticleLightColor);
            }
            break;
        }
    case EFC_GEN:
        cameraScriptStartByName(args->w[3]);
        break;
    case EFC_FOG_OFF:
        break;
    default:
        if (gEffectOtherFunc != NULL) {
            gEffectOtherFunc(cmd, msg);
        }
        break;
    }
}

/* A command for the effect: its program takes it, or else the code above. */
s32 effectRunCommand(s32 command, EffectMsg *msg) {
    s32 (*effect)(s32, EffectMsg *) = (s32 (*)(s32, EffectMsg *))0x801C5E04;
    s32 r;

    if (gEffectRuns) {
        r = effect(command, msg);
        gTimelineNow = NULL;
        return r;
    }
    r = effectCommand(command, msg);
    gTimelineNow = NULL;
    return r;
}

/* The task for a flash; blend is not used. */
FlashFade *flashMake(s32 r, s32 g, s32 b, s32 blend, s32 frames) {
    FlashFade *fade = taskAllocMust(0x10, flashTask);

    fade->time = 0;
    fade->to.r = r;
    fade->to.g = g;
    fade->to.b = b;
    fade->duration = frames;
    return fade;
}

/* The color over the whole screen goes to r, g, b; blend -1: as before. There are two layers, this one is drawn first. */
void flashMask1(s32 r, s32 g, s32 b, s32 blend, s32 frames) {
    FlashFade *fade = NULL;

again:
    while ((fade = taskFindNext(fade, flashTask)) != NULL) {
        if (fade->flags & 1) {
            taskFree(fade);
            goto again;
        }
    }
    if (gFlashFrontColor.r == r && gFlashFrontColor.g == g && gFlashFrontColor.b == b && (gFlashFrontBlend == blend || blend == -1)) {
        return;
    }
    fade = flashMake(r, g, b, blend, frames);
    fade->flags |= 1;
    fade->from = gFlashFrontColor;
    if (blend != -1) {
        gFlashFrontBlend = blend;
    }
    flashTask(fade);
}

/* The same for the other layer. */
void flashMask0(s32 r, s32 g, s32 b, s32 blend, s32 frames) {
    FlashFade *fade = NULL;

again:
    while ((fade = taskFindNext(fade, flashTask)) != NULL) {
        if (!(fade->flags & 1)) {
            taskFree(fade);
            goto again;
        }
    }
    if (gFlashBackColor.r == r && gFlashBackColor.g == g && gFlashBackColor.b == b && (gFlashBackBlend == blend || blend == -1)) {
        return;
    }
    fade = flashMake(r, g, b, blend, frames);
    fade->flags &= ~1;
    fade->from = gFlashBackColor;
    if (blend != -1) {
        gFlashBackBlend = blend;
    }
    flashTask(fade);
}

/* Task: when no script runs any more there is one thing less to wait for. */
void effectScriptTask(void *task) {
    if (timelineIsRunning(0) == 0) {
        semaphoreDown();
        taskFree(task);
    }
}

/* Start the script of the effect: "own" if the caster is the target and there is one, or "main". */
void effectScriptStart(void) {
    BattleChar *caster = lookupCaster(0);
    BattleChar *target = lookupTarget(0);
    s32 name;

    if (caster->actor == target->actor && resourceFind(RES_SCRIPT, NAME_OWN) != NULL) {
        name = NAME_OWN;
    } else if (resourceFind(RES_SCRIPT, NAME_MAIN) != NULL) {
        name = NAME_MAIN;
    } else {
        return;
    }
    timelineStartByName(name);
    semaphoreUp();
    effectScriptTask(taskAllocMust(8, effectScriptTask));
}

/* Load the files of effect n, three each; an effect that has no program gets those of effect 0. */
static const char prog[8] = "prog";

/* Begin to load effect n: end the one before, get the memory for its program and load its pictures, if it has any. */
void effectLoad(s32 n) {
    s32 k, file, first;
    SectorBuffer *buffer;

    effectEnd();
    gEffectStartsLoaded = 0;
    fileSetDirectory(0xB);
    first = n * 3;
    k = first + 1;
    gEffectFirstFile = k;
    if (fileSize(first + 3) < 0x40 || fileSize(first + 4) == 0) {
        k = 1;
    }
    memNameNext((char *)prog);
    memAllocAt(fileSize(k + 3), EFFECT_PROGRAM);
    gEffectLoadStep = 2;
    file = k + 1;
    if (fileSize(file) > 0x100) {
        buffer = sectorBufferAlloc(0x20, 0);
        gEffectSounds = buffer;
        imagesLoadFile(file, buffer, 0, 0, 0, 0, 0, 0, 0);
        gEffectLoadStep = 1;
    }
}

/* Measure a path, and how much of it is behind each point. */
void pathMeasure(Path *path) {
    VECTOR delta, squares, delta2, squares2;
    s32 last = path->count - 1;
    s32 total = 0;
    s32 sum, i;
    s32 t;
    PathPoint *point, *nextPoint;

    if (last <= 0) {
        if (last == 0) {
            path->points[0].t = 0;
            path->end = path->points[1];
        }
    } else {
        point = &path->points[0];
        point->t = 0;
        nextPoint = &path->points[1];
        for (i = 0; i != last; i++) {
            delta.vx = nextPoint->x - point->x;
            delta.vy = nextPoint->y - point->y;
            delta.vz = nextPoint->z - point->z;
            Square0(&delta, &squares);
            t = SquareRoot0(squares.vx + squares.vy + squares.vz);
            total += t;
            point = nextPoint;
            nextPoint = point + 1;
        }
    }
    if (last > 0) {
        do { /* FAKE: only steers register allocation */
            sum = 0;
        } while (0);
        point = &path->points[0];
        nextPoint = &path->points[1];
        for (i = 0; i != last; i++) {
            if (total == 0) {
                nextPoint->t = 0;
                if (i + 1 == last) {
                    nextPoint->t = 0x1000;
                }
            } else {
                delta2.vx = nextPoint->x - point->x;
                delta2.vy = nextPoint->y - point->y;
                delta2.vz = nextPoint->z - point->z;
                Square0(&delta2, &squares2);
                sum += SquareRoot0(squares2.vx + squares2.vy + squares2.vz);
                t = (sum << 12) / total;
                nextPoint->t = t;
            }
            point = nextPoint;
            nextPoint = point + 1;
        }
        path->end = *point;
    }
    path->length = total;
}

/* The place on a path at t. */
void pathAt(Path *path, u16 t, SVECTOR *out) {
    VECTOR v;
    s32 last = path->count - 1;
    u32 k = t;
    s32 i;
    PathPoint *point, *nextPoint;

    if (last <= 0) {
        out->vx = path->points[0].x;
        out->vy = path->points[0].y;
        out->vz = path->points[0].z;
        return;
    }
    point = &path->points[0];
    nextPoint = &path->points[1];
    for (i = 0; i != last; i++) {
        if (k < nextPoint->t) {
            if (nextPoint->t != point->t) {
                v.vx = nextPoint->x - point->x;
                v.vy = nextPoint->y - point->y;
                v.vz = nextPoint->z - point->z;
                v.vx *= k - point->t;
                v.vy *= k - point->t;
                v.vz *= k - point->t;
                v.vx /= nextPoint->t - point->t;
                v.vy /= nextPoint->t - point->t;
                v.vz /= nextPoint->t - point->t;
                v.vx += point->x;
                v.vy += point->y;
                v.vz += point->z;
                out->vx = v.vx;
                out->vy = v.vy;
                out->vz = v.vz;
                return;
            }
            out->vx = point->x;
            out->vy = point->y;
            out->vz = point->z;
            return;
        }
        point = nextPoint;
        nextPoint = point + 1;
    }
    out->vx = point->x;
    out->vy = point->y;
    out->vz = point->z;
}

/* Leave out points of a path that are there twice; the new count if something has changed. */
s32 pathRemoveDoubles(Path *path) {
    PathPoint *buf, *dst, *src, *nextPoint;
    s32 i, last, count;

    last = path->count - 1;
    if (last > 0) {
        buf = memAlloc(path->count * sizeof(PathPoint), 1, 1);
        dst = buf;
        src = &path->points[0];
        nextPoint = &path->points[1];
        *dst = *src;
        count = 1;
        for (i = 0; i != last; i++) {
            if (nextPoint->x != dst->x || nextPoint->y != dst->y || nextPoint->z != dst->z) {
                if (src->x != dst->x || src->y != dst->y || src->z != dst->z || src->t != dst->t) {
                    dst++;
                    *dst = *src;
                    count++;
                }
                dst++;
                *dst = *nextPoint;
                count++;
            }
            src = nextPoint;
            nextPoint++;
        }
        if (path->count < count) {
            errorStop();
        }
        memcpy(path->points, buf, count * sizeof(PathPoint));
        memFree(buf);
        if (path->count != count) {
            path->count = count;
            return count;
        }
    }
    return 0;
}

/* How many points a path has. */
static inline s32 countNodes(PathData *path) {
    PathNode *node = path->u.nodes;
    s32 n = 0;

    while (node != NULL) {
        node = node->next;
        n++;
    }
    return n;
}

/* Make a smooth path through a list of points. */
Path *pathMake(PathData *data) {
    Path *path;
    SVECTOR *points;
    PathNode *node;
    s32 n, k, i;
    SVECTOR *dst;

    k = countNodes(data);
    if (k < 5) {
        k = 5;
    }
    path = memAlloc(k * 16 * sizeof(PathPoint) + sizeof(Path), 0, 1);
    path->count = 0;
    n = countNodes(data);
    k = n;
    if (k < 5) {
        k = 5;
    }
    points = memAlloc(k * 0x10, 0, 1);
    dst = points;
    node = data->u.nodes;
    for (i = 0; i != n; i++, dst++) {
        dst->vx = node->x;
        dst->vy = node->y;
        dst->vz = node->z;
        node = node->next;
    }
    splineLines(n, points, pathAddLine, path);
    path->count++;
    pathMeasure(path);
    memFree(points);
    return path;
}

/* Free what a resource of type 0x18 has besides itself. */
void pathFree(Resource *res) {
    PathData *path = resourceData(res);

    if ((path->flags >> 5) & 1) {
        if (path->path != NULL) {
            memFree(path->path);
        }
    }
}

/* The same as pathMake with a path that is there already. */
void pathRemake(PathData *data, Path *path) {
    PathNode *node;
    SVECTOR *points, *dst;
    s32 n;
    s32 i, count;

    n = countNodes(data);
    count = n;
    if (count < 5) {
        n = 5;
    }
    points = memAlloc(n * 16, 0, 1);
    dst = points;
    node = data->u.nodes;
    for (i = 0; i != count; i++) {
        dst->vx = node->x;
        dst->vy = node->y;
        dst->vz = node->z;
        dst++;
        node = node->next;
    }
    splineLines(count, points, pathAddLine, path);
    path->count++;
    pathMeasure(path);
    memFree(points);
}

/* Add a line to a path (count is one too low until the end). */
void pathAddLine(VECTOR *from, VECTOR *to, Path *path) {
    PathPoint *point = &path->points[path->count];
    s32 i;

    if (path->count == 0) {
        point->x = from->vx;
        point->y = from->vy;
        point->z = from->vz;
        point++;
        point->x = to->vx;
        point->y = to->vy;
        point->z = to->vz;
        path->count++;
    } else {
        for (i = 0; i != 2; i++) {
            path->count++;
            point++;
            point->x = from->vx;
            point->y = from->vy;
            point->z = from->vz;
            from = to;
        }
    }
}

/* A resource of type 0x18 that has been loaded: find its path. */
void pathFromFile(PathData *path) {
    path->path = (Path *)((u8 *)path + path->u.count * sizeof(SVECTOR) + 0x34);
}

/* A smooth curve (a B-spline) near some points, eight lines for each; needs room for five points. */
#define LINE(part, step, from, to) { splinePoint(part, step, &points[k], &to); line(&from, &to, path); }
#define SEVEN_LINES(part) for (i = 1; i != 8; i++) { if (i & 1) LINE(part, i, pointA, pointB) else LINE(part, i, pointB, pointA) }

/* Draw a smooth curve through n points as short lines, eight for each piece; line is called for each. With 3 or 4
 * points the last one is repeated, 2 give one line. */
void splineLines(s32 n, SVECTOR *points, void (*line)(VECTOR *from, VECTOR *to, Path *), Path *path) {
    VECTOR pointA;
    VECTOR pointB;
    s32 pad[2];
    s32 i;
    s32 k;

    gUnusedEB00 = 0;
    if (n < 5) {
        if (n < 3) {
            if (n < 2) {
                return;
            }
            pointA.vx = points[0].vx;
            pointA.vy = points[0].vy;
            pointA.vz = points[0].vz;
            pointB.vx = points[1].vx;
            pointB.vy = points[1].vy;
            pointB.vz = points[1].vz;
            line(&pointA, &pointB, path);
            return;
        }
        switch (n) {
        case 3:
            points[3].vx = points[2].vx;
            points[3].vy = points[2].vy;
            points[3].vz = points[2].vz;
            points[4].vx = points[2].vx;
            points[4].vy = points[2].vy;
            points[4].vz = points[2].vz;
            break;
        case 4:
            points[4].vx = points[3].vx;
            points[4].vy = points[3].vy;
            points[4].vz = points[3].vz;
            break;
        }
        n = 5;
    }
    k = 0;
    splinePoint(0, 0, &points[k], &pointA);
    SEVEN_LINES(0)
    if (n >= 6) {
        k = 1;
        LINE(1, 0, pointB, pointA)
        SEVEN_LINES(1)
    }
    for (k = 2; k < n - 5; k++) {
        LINE(2, 0, pointB, pointA)
        SEVEN_LINES(2)
    }
    if (n >= 7) {
        k = n - 5;
        LINE(3, 0, pointB, pointA)
        SEVEN_LINES(3)
    }
    k = n - 4;
    LINE(4, 0, pointB, pointA)
    SEVEN_LINES(4)
    if (n >= 5) {
        pointA.vx = points[n - 1].vx;
        pointA.vy = points[n - 1].vy;
        pointA.vz = points[n - 1].vz;
        line(&pointB, &pointA, path);
    }
}

/* GTE code from another version of the library: every address goes through $12. */
#define gte_lddp(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mtc2 $12, $8" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldlvl12(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl12(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

/* v = half of point n, times its weight. */
#define WEIGH(n, to) { \
    gte_lddp(gSplineWeights[part * 8 + step].w[n]); \
    v.vx = points[n].vx; \
    v.vy = points[n].vy; \
    v.vz = points[n].vz; \
    v.vx >>= 1; \
    v.vy >>= 1; \
    v.vz >>= 1; \
    gte_ldlvl12(&v); \
    gte_gpf12(); \
    gte_stlvl12(to); \
}
#define ADD_POINT(n) { \
    WEIGH(n, &v) \
    out->vx += v.vx; \
    out->vy += v.vy; \
    out->vz += v.vz; \
}

/* A point of the curve, from the four points around it. */
void splinePoint(s32 part, s32 step, SVECTOR *points, VECTOR *out) {
    VECTOR v;

    WEIGH(0, out)
    ADD_POINT(1)
    ADD_POINT(2)
    ADD_POINT(3)
    out->vx >>= 1;
    out->vy >>= 1;
    out->vz >>= 1;
}
