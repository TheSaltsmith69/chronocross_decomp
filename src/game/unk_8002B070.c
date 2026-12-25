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
typedef struct { s32 w0, w4, w8, wC; } PadRecord;

/* Names of generators and scripts. */
#define NAME_NEAR 0x7261656E
#define NAME_FAR  0x726166
#define NAME_RING 0x676E6972
#define NAME_ROOF 0x666F6F72
#define NAME_OWN  0x6E776F
#define NAME_MAIN 0x6E69616D

/* Types of resources. */

extern u8 D_8006AF2C;                 /* the semaphore has just become free */
extern s32 D_8006AF34;                /* the semaphore: for how many things the battle waits */
extern u8 D_8006AF38;                 /* an action is just starting */
extern void (*D_8006AF3C)(void);      /* called at the end of an action; actionFinish */
extern s32 D_8006AF40;                /* which of D_8007E9E8 gets the second port */
extern u8 D_8006AF44[];               /* which motor gets which byte */
extern void *D_8006AF58;              /* sounds of the effect */
extern u8 D_8006AF5C;
extern void (*D_8006AF60)(s32 command, EffectMsg *msg);   /* for commands nobody knows */
extern SplineWeights *D_8006B1E4;     /* 5 parts of the curve, 8 steps each */
extern u8 D_8006B3F9;
extern u8 D_8006B43D;                 /* controller vibration is on */
extern PadPort D_8007EAA8[2];
extern s32 D_8007EAF0;
extern s32 D_8007EAF4;                /* how often the controllers have been read */
extern s32 D_8007EB00;
extern s16 D_8007EE08[2];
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
void func_80022508(void);
void func_80022510(Controller *);
s32 func_80022474();                  /* no prototype here: the argument is a signed halfword */
void cameraFreePaths(void);
void actorAddShadowCopy(Actor *, s32); /* put another one in its place: it stands still */

void controllerRead(PadData *in, Controller *c, s32 port);
void controllerSetButtons(Controller *c, s32 buttons);
void controllerClear(Controller *c);
void lensFlaresOn(void);
void splinePoint(s32 part, s32 step, SVECTOR *p, VECTOR *out);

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
        v = func_80025044(t / 4);
        break;
    case 2:
        v = 0x1000 - func_80025114(t / 4);
        break;
    case 3:
        if (t > 0x800) {
            v = 0x1000 - (func_80025044(t / 2) >> 1);
        } else {
            v = func_80025044(t / 2) >> 1;
        }
        break;
    case 4:
        v = 0x800 - func_80025114(t / 2) / 2;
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
    Resource *p = func_80029B50(0x20);

    func_8003F884(p, 0x20);
    func_80041F94(p);
    p->flags = (p->flags & ~0x3F) | RES_LIGHT;
    p->name = func_80029D44(RES_LIGHT, 0);
    func_80041EB4(p, D_803DE7B4);
    func_80040DD0(p);
    return p;
}

/* "The semaphore has been lowered too often" */
const char D_80062B04[] = "\x96\xB3\x8C\xF8\x82\xC8\x83\x5A\x83\x7D\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x45\x83\x93\x83\x5E\x8C\xB8\x8E\x5A";

/* Start the action that the battle has planned. */
void actionStart(void) {
    if (D_8006AF34 != 0) {
        /* "ActionStart must not be called during an action" */
        func_80029DD8("Action\x92\x86\x82\xC9" "ActionStart\x82\xA9\x82\xAF\x82\xBF\x82\xE1\x82\xA2\x82\xAF\x82\xDC\x82\xB9\x82\xF1");
        return;
    }
    D_8006AF38 = 1;
    actionBegin();
    Kz_ActionStart();
    D_8006AF38 = 0;
    if (D_8006AF34 == 0 && D_8006AF3C != NULL) {
        D_8006AF3C();
    }
}

/* What is called at the end of an action. */
void actionSetEndFunc(void *func) {
    D_8006AF3C = func;
}

/* Load what the planned action needs. */
void actionRead(void) {
    Kz_ActionRead();
}

/* Nothing to wait for. */
void semaphoreReset(void) {
    D_8006AF2C = 0;
    D_8006AF34 = 0;
    D_8006AF30 = 0;
}

/* The semaphore: one more thing to wait for. */
void semaphoreUp(void) {
    D_8006AF34++;
}

/* One less. */
void semaphoreDown(void) {
    s32 n = D_8006AF34 - 1;

    D_8006AF34 = n;
    if (n == 0) {
        D_8006AF2C = 1;
    } else if (n < 0) {
        func_80029DD8((char *)D_80062B04);
    }
}

/* An action is over. */
void actionFinish(void) {
    if (D_8006B479 == 0) {
        effectEnd();
    } else {
        actionEnd();
        attackClear();
    }
}

/* Every frame: when nothing is left to wait for and nobody runs a command any more, the action is over. */
void actionCheckEnd(void) {
    s32 i;
    BattleChar *p;
    Actor *a;

    if (D_8006AF2C != 0 && D_8006AF34 == 0) {
        i = 0;
        if (getAction()->kind == 1) {
            while ((p = lookupChar(i)) != NULL) {
                a = p->actor;
                if ((p->w14 & 1) && a->args != NULL) {
                    return;
                }
                i++;
            }
        } else {
            while ((p = lookupChar(i)) != NULL) {
                if (p->actor->args != NULL) {
                    return;
                }
                i++;
            }
        }
        if (D_8006AF38 == 0 && D_8006AF3C != NULL) {
            D_8006AF3C();
            D_8006AF2C = 0;
        }
    }
}

/* Get the controllers ready. */
void controllersInit(void) {
    s32 i;

    if (D_8006B3F4 != 0) {
        func_803153EC(&D_8007EAA8[0], &D_8007EAA8[1]);
    } else {
        PadInitDirect((u8 *)&D_8007EAA8[0], (u8 *)&D_8007EAA8[1]);
    }
    D_8006B3E8 = 0;
    D_8007EAA8[0].status = 0xFF;
    D_8007EAA8[1].status = 0xFF;
    D_8007E9E8[0].motors = 0;
    D_8007E9E8[1].motors = 0;
    PadSetAct(0, D_8007E9E8[0].motorNow, 2);
    PadStartCom();
    PadSetActAlign(0, D_8006AF44);
    D_8007EE08[0] = 0;
    D_8007EE08[1] = 0;
    if (D_8006B3F4 != 0) {
        for (i = 0; i < 16; i++) {
            D_803D2A68[i].w0 = -1;
            D_803D2A68[i].w4 = 0;
            D_803D2A68[i].w8 = 0;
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

    D_8007EAF0 = 1;
    D_8007EAF4++;
    if (D_8006B3F7 == 0) {
        if (D_803486F8 == 0) {
            if (D_8007E9E8[D_8006AF40].pressed & 1) {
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
            k = D_8006AF40;
        }
        if (D_8007EAA8[i].status == 0 && (D_8007EAA8[i].kind >> 4) == 8 && i == 0) {
            tap = D_8007EAA8[0].taps;
            for (; i != 2; i++, tap++) {
                k = 0;
                if (i == 1) {
                    k = D_8006AF40;
                }
                controllerRead(tap, &D_8007E9E8[k], i);
            }
            break;
        }
        controllerRead((PadData *)&D_8007EAA8[i], &D_8007E9E8[k], i << 4);
    }
    if (D_8006B3F4 != 0) {
        D_803D2A5C = (D_803D2A5C + 1) & 0xF;
        D_803D2A68[D_803D2A5C].wC = 0;
    }
    D_8007EAA8[0].status = 0xFF;
    D_8007EAA8[1].status = 0xFF;
    D_8007EE08[0] = 0;
    D_8007EE08[1] = 0;
    func_80022508();
}

/* What one controller says; the left stick counts as the arrow buttons, too. */
void controllerRead(PadData *in, Controller *c, s32 port) {
    s32 state;
    u16 r;
    u16 k;
    u32 kind;
    s32 a;

    if (in->status == 0) {
        kind = in->kind >> 4;
        state = PadGetState(port);
        if (state < 2) {
            c->motors = 0;
        }
        if (c->motors == 0) {
            if (PadInfoAct(port, -1, 1) == 0) {
                if (state == 2) {
                    c->motors = 1;
                }
            } else if (state == 6 && PadSetActAlign(port, D_8006AF44) != 0) {
                c->motors = 1;
            }
        }
        c->motorNow[0] = c->motorNext[0];
        c->motorNow[1] = c->motorNext[1];
        c->motorNext[0] = 0;
        c->motorNext[1] = 0;
        c->stickY = 0;
        c->stickX = 0;
        c->rightY = 0;
        c->rightX = 0;
        if (c->motors != 0) {
            switch (kind) {
            case 7: {
                    u32 h;

                    c->analog = 1;
                    h = in->buttons;
                    c->rightX = in->rightX;
                    c->rightY = in->rightY;
                    c->stickX = in->stickX;
                    c->stickY = in->stickY;
                    r = ~((h >> 8) | ((h & 0xFF) << 8));
                    func_80022510(c);
                    k = r;
                    if (c->stickX < 0x40) {
                        k = r | PAD_LEFT;
                    }
                    if (c->stickX > 0xC0) {
                        k |= PAD_RIGHT;
                    }
                    if (c->stickY < 0x40) {
                        k |= PAD_UP;
                    }
                    if (c->stickY > 0xC0) {
                        k |= PAD_DOWN;
                    }
                    a = k << 16;
                    a >>= 16;
                    c->raw = k;
                    break;
                }
            case 4: {
                    u32 h;

                    c->analog = 0;
                    h = in->buttons;
                    k = ~((h >> 8) | ((h & 0xFF) << 8));
                    a = k << 16;
                    a >>= 16;
                    c->raw = k;
                    break;
                }
            default:
                return;
            }
            r = func_80022474(a);
            k = r;
            if (D_8006B479 == 0 && D_8006B3F9 != 0) {
                if (r & 8) {
                    k = r | func_80022474(PAD_CANCEL);
                }
                if (k & 4) {
                    k |= func_80022474(PAD_OK);
                }
            }
            controllerSetButtons(c, k & 0xFFFF);
            return;
        }
    }
    controllerClear(c);
}

/* Let a controller rumble in the next frame. */
void controllerRumble(Controller *c, s32 small, s32 big) {
    s32 a = c->motorNext[0];
    s32 b = c->motorNext[1];

    if (D_8006B43D != 0 && D_1F800010 != 0) {
        a += small;
        if (a != 0) {
            a = 1;
        }
        b += big;
        c->motorNext[0] = a;
        if ((u32)b > 0xFF) {
            b = 0xFF;
        }
        c->motorNext[1] = b;
    }
}

/* Vibration on or off. */
void controllerSetVibration(s32 on) {
    D_8006B43D = on;
}

/* New buttons: what has been pressed, let go, held for long. */
void controllerSetButtons(Controller *c, s32 buttons) {
    s32 t = c->held;
    u16 old = t;

    do { /* FAKE: only steers register allocation */
        t = buttons & ~t;
    } while (0);
    c->held = buttons;
    c->pressed = t;
    c->repeat = t;
    c->released = old & ~buttons;
    c->time = D_8007EAF4;
    if (c->pressed != 0 || c->released != 0) {
        c->holdTime = 0;
    } else {
        c->holdTime += D_8007EAF0;
    }
    if (c->holdTime > D_8006B3E4 && !(c->holdTime & D_8006B3E8)) {
        c->repeat = c->held;
    }
}

/* Nobody there. */
void controllerClear(Controller *c) {
    c->motorNext[0] = 0;
    c->motorNext[1] = 0;
    c->motorNow[0] = 0;
    c->motorNow[1] = 0;
    c->stickY = 0;
    c->stickX = 0;
    c->rightY = 0;
    c->rightX = 0;
    c->analog = 0;
    c->time = 0;
    c->holdTime = 0;
    c->held = 0;
    c->released = 0;
    c->pressed = 0;
    c->repeat = 0;
}

/* Start the effect as soon as it is there. */
void effectStartWhenLoaded(void) {
    if (D_8007EAF8 == 0) {
        D_8006AF50 = 1;
    }
}

/* Loading an effect, one file after the other: sounds, resources ("prd"), program. */
void effectLoadStep(void) {
    static const char prd[8] = "prd";
    s32 n = D_8007EE80;
    s32 size, file;
    void *p;

loop:
    if (D_8006B474 != 0 && func_80044DD4() == 0) {
        func_8004582C(0xB);
        switch (D_8006B474) {
        case 1:
            DrawSync(0);
            if (D_8006AF58 != NULL) {
                func_8003D504(D_8006AF58);
            }
            D_8006AF58 = NULL;
            D_8006B474++;
            goto loop;
        case 2:
            cameraFreePaths();
            file = n + 2;
            size = func_80044924(file);
            func_8003DB78((char *)prd);
            p = func_8003D8F4(size, 0, 1);
            func_80045F14(file, p, 0);
            D_8006AF4C = p;
            D_8006B474++;
            goto loop;
        case 3:
            if (D_8006B3F5 == 0) {
                if (D_8006AF4C != NULL) {
                    func_80029CEC(D_8006AF4C, 0xB, (s16)(n + 2));
                }
            }
            func_80045F14(n + 3, EFFECT_PROGRAM, 0);
            D_8006B474++;
            goto loop;
        case 4:
            D_8006B474 = 0;
            break;
        }
    }
}

/* No effect, and none is being loaded. */
void effectClear(void) {
    D_8006B474 = 0;
    D_8007EE80 = 0;
    D_8006AF50 = 0;
    D_8006AF4C = NULL;
    D_8007EAF8 = 0;
    D_8006AF54 = NULL;
}

/* Every frame: the program of the effect. */
void effectFrame(void) {
    if (D_8007EAF8) {
        runEffect(EFFECT_FRAME, NULL);
    }
}

/* Turn off the lens flares (0x15) of the place during an effect. */
void lensFlaresOff(void) {
    Resource *p = NULL;

    while ((p = func_8004208C(p, RES_GENERATOR, 0)) != NULL) {
        ParticleGen *gen = func_80041F6C(p);

        if (((s16 *)particleFindCommand(gen->script, PTC_GRA_RESOURCE))[6] == 0x15) {
            genKill(p);
            genSetOff(gen, 1);
        }
    }
}

/* Let them go on. */
void lensFlaresOn(void) {
    Resource *p = NULL;

    while ((p = func_8004208C(p, RES_GENERATOR, 0)) != NULL) {
        ParticleGen *gen = func_80041F6C(p);

        if (((s16 *)particleFindCommand(gen->script, PTC_GRA_RESOURCE))[6] == 0x15) {
            genKill(p);
            genSetOff(gen, 0);
        }
    }
}

/* Start the effect that has been loaded. */
void effectStart(void) {
    s32 (*effect)(s32, EffectMsg *) = (s32 (*)(s32, EffectMsg *))0x801C5E04;
    Resource *res = D_8006AF4C;
    s32 i;
    BattleChar *c;

    func_8004A628(0, 0x100, 0x3C, 0);
    fogSetColor(0x80, 0x80, 0x80);
    fogSetNearFar(0x4000, 0x5000, D_8006B230);
    cameraScriptEndByName(0);
    func_80029F58(NULL);
    if (D_8006AF54 != NULL) {
        cameraScriptEndByName(0);
        func_80041C0C(D_8006AF54);
        func_8003D504(D_8006AF54);
        cameraFreePaths();
        D_8006AF54 = NULL;
    }
    if (D_8006AF4C != NULL) {
        i = 0;
        while ((c = lookupChar(i)) != NULL) {
            if (c->actor->other != NULL) {
                actorFreeShadowCopy(c->actor);
            }
            i++;
        }
        D_800D9AE8.actor = NULL;
        D_800D9AB8.actor = NULL;
        func_80041AEC(res);
        func_80042004(res);
        func_80041FD4(res);
        func_80042214(res);
        func_8003FA64();
        D_8007EAF8 = 1;
        D_8006B238 = 1;
        effect(EFFECT_START, NULL);
        lensFlaresOff();
    }
}

/* End the effect and free its memory. */
void effectEnd(void) {
    if (D_8006AF4C != NULL) {
        effectRunCommand(EFFECT_END, NULL);
        func_80041C0C(D_8006AF4C);
        func_8003D504(D_8006AF4C);
        D_8006AF4C = NULL;
        func_8003D504(EFFECT_PROGRAM);
        D_8006B238 = 0;
        D_800D8688 = 100;
    }
    D_8007EAF8 = 0;
    lensFlaresOn();
}

/* Who gets the commands that effectCommand does not know, ... */
void effectSetCommandFunc(void *func) {
    D_8006AF60 = func;
}

/* ... nobody. */
void effectClearCommandFunc(void) {
    D_8006AF60 = NULL;
}

/* Task: the color of a flash over the whole screen. */
void flashTask(FlashFade *t) {
    CVECTOR c;
    s16 dt = D_1F800010;

    if (dt != 0) {
        if (t->duration != 0) {
            c.r = FADE(t, t->from.r, t->to.r);
            c.g = FADE(t, t->from.g, t->to.g);
            c.b = FADE(t, t->from.b, t->to.b);
        }
        t->time += dt;
        if (t->duration < t->time) {
            c = t->to;
            taskFree(t);
        }
        if (t->flags & 1) {
            D_8007EDF0 = c;
        } else {
            D_8007EDEC = c;
        }
    }
}

/* Task: the light that is everywhere. */
void lightTask(LightFade *t) {
    CVECTOR c;

    if (D_1F800010 != 0) {
        if (t->duration != 0) {
            c.r = FADE(t, t->from.r, t->to.r);
            c.g = FADE(t, t->from.g, t->to.g);
            c.b = FADE(t, t->from.b, t->to.b);
        }
        t->time += D_1F800010;
        if (t->duration < t->time) {
            c = t->to;
            taskFree(t);
        }
        backColorSet(c.r, c.g, c.b);
    }
}

/* Task: the fog. */
void fogTask(FogFade *f) {
    CVECTOR c;
    s32 near, far;
    s32 u, t, w, w2, p, q;
    s16 d = D_1F800010;

    if (d != 0) {
        if (f->duration != 0) {
            u = (f->to.r - f->from.r) * f->time;
            c.r = f->from.r + u / f->duration;
            u = (f->to.g - f->from.g) * f->time;
            c.g = f->from.g + u / f->duration;
            u = (f->to.b - f->from.b) * f->time;
            c.b = f->from.b + u / f->duration;
            p = f->nearFrom;
            w = f->nearTo - p;
            t = w * f->time;
            near = p + t / f->duration;
            q = f->farFrom;
            w2 = f->farTo - q;
            t = w2 * f->time;
            far = q + t / f->duration;
            do {
                if (w2) u = 1; /* FAKE: leaves no code, decides registers */
            } while (0);
        }
        f->time += d;
        if (f->duration < f->time) {
            c = f->to;
            near = f->nearTo;
            far = f->farTo;
            taskFree(f);
        }
        fogSetNearFar(near, far, D_8006B230);
        fogSetColor(c.r, c.g, c.b);
    }
}

/* Task: the blur. A mistake: blue takes the values of green until the last frame. */
void blurTask(BlurFade *t) {
    CVECTOR c;
    SVECTOR move, rot;
    DVECTOR middle;
    s16 dt = D_1F800010;

    if (dt != 0) {
        if (t->duration != 0) {
            c.r = FADE(t, t->from.r, t->to.r);
            c.g = FADE(t, t->from.g, t->to.g);
            c.b = FADE(t, t->from.g, t->to.g);
            rot.vx = FADE(t, t->rotFrom.vx, t->rotTo.vx);
            rot.vy = FADE(t, t->rotFrom.vy, t->rotTo.vy);
            rot.vz = FADE(t, t->rotFrom.vz, t->rotTo.vz);
            move.vx = FADE(t, t->moveFrom.vx, t->moveTo.vx);
            move.vy = FADE(t, t->moveFrom.vy, t->moveTo.vy);
            move.vz = FADE(t, t->moveFrom.vz, t->moveTo.vz);
            middle.vx = FADE(t, t->middleFrom.vx, t->middleTo.vx);
            middle.vy = FADE(t, t->middleFrom.vy, t->middleTo.vy);
        }
        t->time += dt;
        if (t->time > t->duration) {
            c = t->to;
            rot = t->rotTo;
            move = t->moveTo;
            middle = t->middleTo;
            taskFree(t);
        }
        D_8006B46C = c;
        D_8006B464 = move;
        D_8006B45C = rot;
        D_8006B470 = middle;
    }
}

/* End all tasks with this function. */
void taskEndAllOf(void *func) {
    void *p = NULL;

    while ((p = taskFindNext(p, func)) != NULL) {
        taskFree(p);
    }
}

/* Stop the generators with this name, ... */
void genOffByName(s32 name) {
    Resource *p = NULL;

    while ((p = func_8004208C(p, RES_GENERATOR, name)) != NULL) {
        genKill(p);
        genSetOff(func_80041F6C(p), 1);
    }
}

/* ... let them go on. */
void genOnByName(s32 name) {
    Resource *p = NULL;

    while ((p = func_8004208C(p, RES_GENERATOR, name)) != NULL) {
        s16 *gen = func_80041F6C(p);

        if (gen[3] == 0) {
            genSetOff(gen, 0);
        }
    }
}

/* The four parts of the place: off ... */
void bgNearOff(void) {
    genOffByName(NAME_NEAR);
}

void bgFarOff(void) {
    genOffByName(NAME_FAR);
}

void bgRingOff(void) {
    genOffByName(NAME_RING);
}

void bgRoofOff(void) {
    genOffByName(NAME_ROOF);
}

/* ... and on. */
void bgRingOn(void) {
    genOnByName(NAME_RING);
}

void bgNearOn(void) {
    genOnByName(NAME_NEAR);
}

void bgFarOn(void) {
    genOnByName(NAME_FAR);
}

void bgRoofOn(void) {
    genOnByName(NAME_ROOF);
}

/* Task: how far the ground goes back. */
void groundDepthTask(NumberFade *t) {
    s16 v;

    if (D_1F800010 != 0) {
        if (t->duration != 0) {
            v = FADE(t, t->from, t->to);
        }
        t->time += D_1F800010;
        if (t->duration < t->time) {
            v = t->to;
            taskFree(t);
        }
        D_800D8688 = v;
    }
}

/* Free the file that effectImagesTask has used. */
void effectImagesFree(void *task) {
    if (D_8006AF58 != NULL) {
        func_8003D504(D_8006AF58);
    }
    D_8006AF58 = NULL;
    taskFree(task);
    semaphoreDown();
}

/* Task: use a file as soon as it has been loaded. */
void effectImagesTask(void *task) {
    if (func_80044DD4() == 0) {
        imagesLoad(D_8006AF58, 0, 0, 0, 0, 0, 0);
        taskSetFunc(task, effectImagesFree);
    }
}

/* Task: the color of a character. */
void charColorTask(ColorFade *t) {
    CVECTOR c;
    Actor *a;

    if (D_1F800010 != 0) {
        a = t->target->actor;
        if (t->duration != 0) {
            c.r = FADE(t, t->from.r, t->to.r);
            c.g = FADE(t, t->from.g, t->to.g);
            c.b = FADE(t, t->from.b, t->to.b);
        }
        t->time += D_1F800010;
        if (t->duration < t->time) {
            c = t->to;
            taskFree(t);
        }
        a->color.r = c.r;
        a->color.g = c.g;
        a->color.b = c.b;
    }
}

/* Run one command of an effect script; docs/effect_commands.md has more about them. */
s32 effectCommand(s32 cmd, EffectMsg *msg) {
    EffectMsg *c = msg;
    s16 *arg = msg->h;
    SchedulerTask *t = D_8006AEE8;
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
        if (t->target != 0) {
            Resource *p = func_8002AAAC(func_80041F0C(RES_SCRIPT, c->w[3]), 1);

            func_8002AD1C(func_80041F6C(p), 0, t->target);
            func_8002A1DC(func_80041F6C(p), p->name)->parentTarget = t->target;
            func_8002A0A8();
        } else if (t->parentTarget != 0) {
            Resource *p = func_8002AAAC(func_80041F0C(RES_SCRIPT, c->w[3]), 1);

            func_8002AD1C(func_80041F6C(p), 0, t->parentTarget);
            func_8002A1DC(func_80041F6C(p), c->w[3])->parentTarget = t->parentTarget;
            func_8002A0A8();
        } else {
            func_8002A1DC(func_80041F6C(func_80041F0C(RES_SCRIPT, c->w[3])), c->w[3])->parentTarget = t->target;
            func_8002A0A8();
        }
        break;
    case EFC_SCH_END:
        if (t->target != 0) {
            if (c->w[2] == 0) {
                c->w[2] = (s32)func_80041F0C(RES_GENERATOR, c->w[3]);
                if (c->w[2] == 0) {
                    break;
                }
            }
            genStart(func_8002AC64((Resource *)c->w[2], 0, t->target));
        } else {
            if (c->w[2] == 0) {
                c->w[2] = (s32)func_80041F0C(RES_GENERATOR, c->w[3]);
                if (c->w[2] == 0) {
                    break;
                }
            }
            genStart((Resource *)c->w[2]);
        }
        break;
    case EFC_BOSS_MODE:
        D_8006B455 = 1;
        break;
    case EFC_TARGET_SEQ:
        w = lookupTarget(c->h[5] + t->target);
        if (w != NULL) {
            w->hC = c->h[4] + 0x80;
            scriptStart(w->actor, c->h[4] + 0x80, 7);
        }
        break;
    case EFC_RING_OT: {
            NumberFade *p;

            taskEndAllOf(groundDepthTask);
            p = taskAllocMust(8, groundDepthTask);
            p->time = 0;
            p->duration = c->h[2];
            p->to = c->h[4];
            p->from = D_800D8688;
            groundDepthTask(p);
            break;
        }
    case EFC_RING_OT_DEFAULT: {
            NumberFade *p;

            taskEndAllOf(groundDepthTask);
            p = taskAllocMust(8, groundDepthTask);
            p->time = 0;
            p->duration = c->h[2];
            p->from = D_800D8688;
            p->to = 100;
            groundDepthTask(p);
            break;
        }
    case EFC_VIB_L:
        if (t->rumbleTime != 0) {
            t->rumble += t->rumbleSpeed * t->rumbleTime;
            if (t->rumble < 0) {
                t->rumble = 0;
            }
        }
        if (arg[2] != 0) {
            t->rumbleSpeed = ((c->h[4] << 7) - t->rumble) / arg[2];
            t->rumbleTime = arg[2];
        } else {
            t->rumbleSpeed = c->h[4] << 7;
            t->rumbleTime = 0;
        }
        break;
    case EFC_VIB_R:
        t->smallMotor = arg[2];
        break;
    case EFC_JOUTYU_RELOAD:
        taskEndAllOf(effectImagesTask);
        taskAllocMust(0, effectImagesTask);
        func_8004582C(0xB);
        D_8006AF58 = func_8003D8F4(func_80044924(3), 1, 1);
        func_80045F14(3, D_8006AF58, 0);
        semaphoreUp();
        D_8006AF5C = 1;
        break;
    case EFC_AMBIENT_LIGHT: {
            LightFade *p;

            taskEndAllOf(lightTask);
            p = taskAllocMust(0xC, lightTask);
            p->time = 0;
            p->duration = c->h[2];
            p->to.r = c->b[8];
            p->to.g = c->b[9];
            p->to.b = c->b[10];
            p->from = D_8006B308;
            lightTask(p);
            break;
        }
    case EFC_LIGHT_CLEAR:
        func_80021C0C(0);
        func_80021C0C(1);
        func_80021C0C(2);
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
        if (c->h[5] == 0) {
            D_8006B47C = c->b[8];
            break;
        }
        /* fall through */
    case EFC_NEW_SLOW:
        D_8006B47B = c->b[8];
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
        w = lookupTarget(c->h[4]);
        if (w != NULL) {
            actorAddShadowCopy(w->actor, 1);
        }
        break;
    case EFC_CASTER_FREEZE:
        w = lookupCaster(c->h[4]);
        if (w != NULL) {
            actorAddShadowCopy(w->actor, 1);
        }
        break;
    case EFC_CASTER_UNFREEZE:
        w = lookupCaster(c->h[4]);
        if (w != NULL) {
            actorFreeShadowCopy(w->actor);
        }
        break;
    case EFC_TARGET_UNFREEZE:
        w = lookupTarget(c->h[4]);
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
        w = lookupTarget(c->h[4]);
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
            w->hC = c->h[4] + 0x80;
            scriptStart(w->actor, c->h[4] + 0x80, w->b1A);
            i++;
        }
        break;
    case EFC_TARGET_ALL_SEQ:
        i = 0;
        while ((w = lookupTarget(i)) != NULL) {
            w->hC = c->h[4] + 0x80;
            scriptStart(w->actor, c->h[4] + 0x80, 7);
            i++;
        }
        break;
    case EFC_CASTER_SEQ:
        w = lookupCaster(c->h[5]);
        if (w != NULL) {
            w->hC = c->h[4] + 0x80;
            scriptStart(w->actor, c->h[4] + 0x80, w->b1A);
        }
        break;
    case EFC_CASTER_SYS_SEQ:
        w = lookupCaster(c->h[5]);
        if (w != NULL) {
            w->hC = c->h[4];
            scriptStart(w->actor, c->h[4], w->b1A);
        }
        break;
    case EFC_TARGET_SYS_SEQ:
        w = lookupTarget(c->h[5]);
        if (w != NULL) {
            w->hC = c->h[4];
            scriptStart(w->actor, c->h[4], 0);
        }
        break;
    case EFC_TARGET_MOTION:
        w = lookupTarget(c->h[5]);
        if (w != NULL) {
            w->actor->loop = c->h[6];
            actorStartMotion(w->actor, c->h[4], 0x20);
        }
        break;
    case EFC_MUSIC_VOL:
        func_8004A87C(0, c->h[2], c->h[4]);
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
        func_8003F9D8(c->b[8], c->b[9], c->h[2]);
        break;
    case EFC_FOG_ON:
        charsSetFog(1);
        break;
    case EFC_MAJI_FOG_OFF:
        charsSetFog(0);
        break;
    case EFC_BLUR_ON:
        D_8006B454 = 1;
        D_8006B45C.vx = 0;
        D_8006B45C.vy = 0;
        D_8006B45C.vz = 0;
        D_8006B464.vx = 0;
        D_8006B464.vy = 0;
        D_8006B464.vz = 0;
        D_8006B46C.r = 0x80;
        D_8006B46C.g = 0x80;
        D_8006B46C.b = 0x80;
        D_8006B478 = 0;
        D_8006B470.vx = 0;
        D_8006B470.vy = 0;
        break;
    case EFC_BG_DECORE_ON:
        if (D_800D8698 != 0) {
            bgDecoreOn();
        }
        break;
    case EFC_BG_DECORE_OFF:
        if (D_800D8698 != 0) {
            bgDecoreOff();
        }
        break;
    case EFC_BLUR_OFF:
        D_8006B454 = 0;
        break;
    case EFC_FOG: {
            FogFade *p;

            taskEndAllOf(fogTask);
            p = taskAllocMust(0x14, fogTask);
            p->time = 0;
            p->duration = c->h[2];
            p->from = D_8007EDE4;
            p->nearFrom = D_8007EDE8;
            p->nearTo = c->h[4];
            p->farFrom = D_8007EDE2;
            p->farTo = c->h[5];
            p->to.r = c->b[12];
            p->to.g = c->b[13];
            p->to.b = c->b[14];
            fogTask(p);
            break;
        }
    case EFC_BLUR: {
            BlurFade *p;

            taskEndAllOf(blurTask);
            p = taskAllocMust(0x34, blurTask);
            p->time = 0;
            p->duration = c->h[2];
            p->from = D_8006B46C;
            p->to = *(CVECTOR *)&c->b[0x18];
            p->rotFrom.vx = D_8006B45C.vx;
            p->rotFrom.vy = D_8006B45C.vy;
            p->rotFrom.vz = D_8006B45C.vz;
            p->rotTo.vx = c->h[4];
            p->rotTo.vy = c->h[5];
            p->rotTo.vz = c->h[6];
            p->moveFrom.vx = D_8006B464.vx;
            p->moveFrom.vy = D_8006B464.vy;
            p->moveFrom.vz = D_8006B464.vz;
            p->moveTo.vx = c->h[7];
            p->moveTo.vy = c->h[8];
            p->moveTo.vz = c->h[9];
            p->middleTo.vx = c->h[10];
            p->middleTo.vy = c->h[11];
            p->middleFrom.vx = D_8006B470.vx;
            p->middleFrom.vy = D_8006B470.vy;
            D_8006B478 = c->b[0x1B];
            blurTask(p);
            break;
        }
    case EFC_DONT_VOLUME_RESET:
        D_800D8698 = 1;
        break;
    case EFC_FLASH_MASK0:
    case EFC_FLASH_MASK1:
        if (cmd == EFC_FLASH_MASK1) {
            flashMask1(c->b[9], c->b[10], c->b[11], c->b[8], c->h[2]);
        } else {
            flashMask0(c->b[9], c->b[10], c->b[11], c->b[8], c->h[2]);
        }
        break;
    case EFC_SUB_SEMA:
        D_8006AF30++;
        break;
    case EFC_ADD_SEMA:
        semaphoreUp();
        break;
    case EFC_SEP:
        c->w[2] = (s32)func_80041F0C(RES_SOUNDS, c->w[3]);
        if (c->w[2] != 0) {
            func_8004A1DC(func_80041F6C((Resource *)c->w[2]), c->w[5], c->h[9], c->h[8]);
        }
        break;
    case EFC_SYS_SE:
        /* its prototype has u16 */ ((void (*)(s32, s32, s32, s32))func_8004A18C)(c->h[4], c->w[3], c->b[11], c->b[10]);
        break;
    case EFC_ACTOR_OFF: {
            BattleChar *a;
            Actor *m;

            i = 0;
            while ((a = lookupChar(i++)) != NULL) {
                m = a->actor;
                if (!((a->w14 >> 8) & 1)) {
                    actorSetFlags(m, ACTOR_HIDDEN);
                }
            }
            break;
        }
    case EFC_ACTOR_ON: {
            BattleChar *a;
            Actor *m;

            i = 0;
            while ((a = lookupChar(i++)) != NULL) {
                m = a->actor;
                if (!((a->w14 >> 8) & 1)) {
                    actorClearFlags(m, ACTOR_HIDDEN);
                }
            }
            break;
        }
    case EFC_ENEMY_OFF: {
            s32 k;
            BattleChar *a;
            Actor *m;

            k = 0;
            while ((a = lookupChar(k++)) != NULL) {
                m = a->actor;
                if (!((a->w14 >> 8) & 1)) {
                    if (lookupCaster(0)->h18 & 0x8000) {
                        if (!(a->h18 & 0x8000)) {
                            actorSetFlags(m, ACTOR_HIDDEN);
                        }
                    } else {
                        if (a->h18 & 0x8000) {
                            actorSetFlags(m, ACTOR_HIDDEN);
                        }
                    }
                }
            }
            break;
        }
    case EFC_ENEMY_ON: {
            s32 k;
            BattleChar *a;
            Actor *m;

            k = 0;
            while ((a = lookupChar(k++)) != NULL) {
                m = a->actor;
                if (!((a->w14 >> 8) & 1)) {
                    if (lookupCaster(0)->h18 & 0x8000) {
                        if (!(a->h18 & 0x8000)) {
                            actorClearFlags(m, ACTOR_HIDDEN);
                        }
                    } else {
                        if (a->h18 & 0x8000) {
                            actorClearFlags(m, ACTOR_HIDDEN);
                        }
                    }
                }
            }
            break;
        }
    case EFC_TARGET_COLOR: {
            ColorFade *p;
            Actor *m;

            p = taskAllocMust(0x10, charColorTask);
            p->time = 0;
            p->duration = c->h[2];
            p->to.r = c->b[8];
            p->to.g = c->b[9];
            p->to.b = c->b[10];
            p->target = lookupTarget(c->b[11] + t->target);
            m = p->target->actor;
            p->from.r = m->color.r;
            p->from.g = m->color.g;
            p->from.b = m->color.b;
            charColorTask(p);
            break;
        }
    case EFC_KILL_GENERATER:
        if (c->w[2] != 0) {
            genEndByName(c->w[2]);
        }
        break;
    case EFC_DELETE_GENERATER:
        if (c->w[2] != 0) {
            Resource *p = func_80041F0C(RES_GENERATOR, c->w[2]);

            if (p != NULL) {
                genKill(p);
            }
        }
        break;
    case EFC_TARGET_OFF: {
            BattleChar *a;

            i = 0;
            while ((a = lookupTarget(i++)) != NULL) {
                actorSetFlags(a->actor, ACTOR_HIDDEN);
            }
            break;
        }
    case EFC_CASTER_VALUE:
        numberShowCaster(lookupCaster(0));
        break;
    case EFC_TARGET_ON: {
            BattleChar *a;

            i = 0;
            while ((a = lookupTarget(i++)) != NULL) {
                actorClearFlags(a->actor, ACTOR_HIDDEN);
            }
            break;
        }
    case EFC_CASTER_OFF: {
            BattleChar *a;

            i = 0;
            while ((a = lookupCaster(i++)) != NULL) {
                actorSetFlags(a->actor, ACTOR_HIDDEN);
            }
            break;
        }
    case EFC_CASTER_ON: {
            BattleChar *a;

            i = 0;
            while ((a = lookupCaster(i++)) != NULL) {
                actorClearFlags(a->actor, ACTOR_HIDDEN);
            }
            break;
        }
    case EFC_TEAMMAIT_OFF: {
            s32 k;
            BattleChar *a;
            Actor *m;

            k = 0;
            while ((a = lookupChar(k++)) != NULL) {
                m = a->actor;
                if (!((a->w14 >> 8) & 1)) {
                    if (lookupCaster(0)->h18 & 0x8000) {
                        if (a->h18 & 0x8000) {
                            actorSetFlags(m, ACTOR_HIDDEN);
                        }
                    } else {
                        if (!(a->h18 & 0x8000)) {
                            actorSetFlags(m, ACTOR_HIDDEN);
                        }
                    }
                }
            }
            break;
        }
    case EFC_TEAMMAIT_ON: {
            s32 k;
            BattleChar *a;
            Actor *m;

            k = 0;
            while ((a = lookupChar(k++)) != NULL) {
                m = a->actor;
                if (!((a->w14 >> 8) & 1)) {
                    if (lookupCaster(0)->h18 & 0x8000) {
                        if (a->h18 & 0x8000) {
                            actorClearFlags(m, ACTOR_HIDDEN);
                        }
                    } else {
                        if (!(a->h18 & 0x8000)) {
                            actorClearFlags(m, ACTOR_HIDDEN);
                        }
                    }
                }
            }
            break;
        }
    case 0x2A: { /* move the light for particles to this one */
            Resource *p = func_80041F0C(RES_LIGHT, c->w[3]);

            if (p != NULL) {
                s16 *q = func_80041F6C(p);

                D_8006AF0C.m[0][0] = q[0];
                D_8006AF0C.m[0][1] = q[1];
                D_8006AF0C.m[0][2] = q[2];
                D_8006AEEC.m[0][0] = q[3];
                D_8006AEEC.m[1][0] = q[4];
                D_8006AEEC.m[2][0] = q[5];
                SetColorMatrix(&D_8006AEEC);
            }
            break;
        }
    case EFC_GEN:
        cameraScriptStartByName(c->w[3]);
        break;
    case EFC_FOG_OFF:
        break;
    default:
        if (D_8006AF60 != NULL) {
            D_8006AF60(cmd, msg);
        }
        break;
    }
}

/* A command for the effect: its program takes it, or else the code above. */
s32 effectRunCommand(s32 command, EffectMsg *msg) {
    s32 (*effect)(s32, EffectMsg *) = (s32 (*)(s32, EffectMsg *))0x801C5E04;
    s32 r;

    if (D_8007EAF8) {
        r = effect(command, msg);
        D_8006AEE8 = NULL;
        return r;
    }
    r = effectCommand(command, msg);
    D_8006AEE8 = NULL;
    return r;
}

/* The task for a flash; blend is not used. */
FlashFade *flashMake(s32 r, s32 g, s32 b, s32 blend, s32 frames) {
    FlashFade *p = taskAllocMust(0x10, flashTask);

    p->time = 0;
    p->to.r = r;
    p->to.g = g;
    p->to.b = b;
    p->duration = frames;
    return p;
}

/* The color over the whole screen goes to r, g, b; blend -1: as before. There are two layers, this one is drawn first. */
void flashMask1(s32 r, s32 g, s32 b, s32 blend, s32 frames) {
    FlashFade *p = NULL;

again:
    while ((p = taskFindNext(p, flashTask)) != NULL) {
        if (p->flags & 1) {
            taskFree(p);
            goto again;
        }
    }
    if (D_8007EDF0.r == r && D_8007EDF0.g == g && D_8007EDF0.b == b && (D_8007EDE1 == blend || blend == -1)) {
        return;
    }
    p = flashMake(r, g, b, blend, frames);
    p->flags |= 1;
    p->from = D_8007EDF0;
    if (blend != -1) {
        D_8007EDE1 = blend;
    }
    flashTask(p);
}

/* The same for the other layer. */
void flashMask0(s32 r, s32 g, s32 b, s32 blend, s32 frames) {
    FlashFade *p = NULL;

again:
    while ((p = taskFindNext(p, flashTask)) != NULL) {
        if (!(p->flags & 1)) {
            taskFree(p);
            goto again;
        }
    }
    if (D_8007EDEC.r == r && D_8007EDEC.g == g && D_8007EDEC.b == b && (D_8007EDE0 == blend || blend == -1)) {
        return;
    }
    p = flashMake(r, g, b, blend, frames);
    p->flags &= ~1;
    p->from = D_8007EDEC;
    if (blend != -1) {
        D_8007EDE0 = blend;
    }
    flashTask(p);
}

/* Task: when no script runs any more there is one thing less to wait for. */
void effectScriptTask(void *task) {
    if (func_8002A040(0) == 0) {
        semaphoreDown();
        taskFree(task);
    }
}

/* Start the script of the effect: "own" if the caster is the target and there is one, or "main". */
void effectScriptStart(void) {
    BattleChar *caster = lookupCaster(0);
    BattleChar *target = lookupTarget(0);
    s32 name;

    if (caster->actor == target->actor && func_80041F0C(RES_SCRIPT, NAME_OWN) != NULL) {
        name = NAME_OWN;
    } else if (func_80041F0C(RES_SCRIPT, NAME_MAIN) != NULL) {
        name = NAME_MAIN;
    } else {
        return;
    }
    func_8002A228(name);
    semaphoreUp();
    effectScriptTask(taskAllocMust(8, effectScriptTask));
}

/* Load the files of effect n, three each; an effect that has no program gets those of effect 0. */
static const char prog[8] = "prog";
void effectLoad(s32 n) {
    s32 k, file, first;
    SectorBuffer *p;

    effectEnd();
    D_8006AF50 = 0;
    func_8004582C(0xB);
    first = n * 3;
    k = first + 1;
    D_8007EE80 = k;
    if (func_80044924(first + 3) < 0x40 || func_80044924(first + 4) == 0) {
        k = 1;
    }
    func_8003DB78((char *)prog);
    func_8003D070(func_80044924(k + 3), EFFECT_PROGRAM);
    D_8006B474 = 2;
    file = k + 1;
    if (func_80044924(file) > 0x100) {
        p = func_80048B44(0x20, 0);
        D_8006AF58 = p;
        func_80048E6C(file, p, 0, 0, 0, 0, 0, 0, 0);
        D_8006B474 = 1;
    }
}

/* Measure a path, and how much of it is behind each point. */
void pathMeasure(Path *l) {
    VECTOR a, b, c, d;
    s32 m = l->count - 1;
    s32 total = 0;
    s32 sum, i;
    s32 t;
    PathPoint *p, *q;

    if (m <= 0) {
        if (m == 0) {
            l->points[0].t = 0;
            l->end = l->points[1];
        }
    } else {
        p = &l->points[0];
        p->t = 0;
        q = &l->points[1];
        for (i = 0; i != m; i++) {
            a.vx = q->x - p->x;
            a.vy = q->y - p->y;
            a.vz = q->z - p->z;
            Square0(&a, &b);
            t = SquareRoot0(b.vx + b.vy + b.vz);
            total += t;
            p = q;
            q = p + 1;
        }
    }
    if (m > 0) {
        do { /* FAKE: only steers register allocation */
            do {
                sum = 0;
            } while (0);
        } while (0);
        p = &l->points[0];
        q = &l->points[1];
        for (i = 0; i != m; i++) {
            if (total == 0) {
                q->t = 0;
                if (i + 1 == m) {
                    q->t = 0x1000;
                }
            } else {
                c.vx = q->x - p->x;
                c.vy = q->y - p->y;
                c.vz = q->z - p->z;
                Square0(&c, &d);
                sum += SquareRoot0(d.vx + d.vy + d.vz);
                t = (sum << 12) / total;
                q->t = t;
            }
            p = q;
            q = p + 1;
        }
        l->end = *p;
    }
    l->length = total;
}

/* The place on a path at t. */
void pathAt(Path *l, u16 t, SVECTOR *o) {
    VECTOR v;
    s32 m = l->count - 1;
    u32 k = t;
    s32 i;
    PathPoint *p, *q;

    if (m <= 0) {
        o->vx = l->points[0].x;
        o->vy = l->points[0].y;
        o->vz = l->points[0].z;
        return;
    }
    p = &l->points[0];
    q = &l->points[1];
    for (i = 0; i != m; i++) {
        if (k < q->t) {
            if (q->t != p->t) {
                v.vx = q->x - p->x;
                v.vy = q->y - p->y;
                v.vz = q->z - p->z;
                v.vx *= k - p->t;
                v.vy *= k - p->t;
                v.vz *= k - p->t;
                v.vx /= q->t - p->t;
                v.vy /= q->t - p->t;
                v.vz /= q->t - p->t;
                v.vx += p->x;
                v.vy += p->y;
                v.vz += p->z;
                o->vx = v.vx;
                o->vy = v.vy;
                o->vz = v.vz;
                return;
            }
            o->vx = p->x;
            o->vy = p->y;
            o->vz = p->z;
            return;
        }
        p = q;
        q = p + 1;
    }
    o->vx = p->x;
    o->vy = p->y;
    o->vz = p->z;
}

/* Leave out points of a path that are there twice; the new count if something has changed. */
s32 pathRemoveDoubles(Path *l) {
    PathPoint *buf, *d, *s, *q;
    s32 i, m, count;

    m = l->count - 1;
    if (m > 0) {
        buf = func_8003D8F4(l->count * sizeof(PathPoint), 1, 1);
        d = buf;
        s = &l->points[0];
        q = &l->points[1];
        *d = *s;
        count = 1;
        for (i = 0; i != m; i++) {
            if (q->x != d->x || q->y != d->y || q->z != d->z) {
                if (s->x != d->x || s->y != d->y || s->z != d->z || s->t != d->t) {
                    d++;
                    *d = *s;
                    count++;
                }
                d++;
                *d = *q;
                count++;
            }
            s = q;
            q++;
        }
        if (l->count < count) {
            func_80029D9C();
        }
        memcpy(l->points, buf, count * sizeof(PathPoint));
        func_8003D504(buf);
        if (l->count != count) {
            l->count = count;
            return count;
        }
    }
    return 0;
}

static inline s32 countNodes(PathData *o) {
    PathNode *p = o->u.nodes;
    s32 n = 0;

    while (p != NULL) {
        p = p->next;
        n++;
    }
    return n;
}

/* Make a smooth path through a list of points. */
Path *pathMake(PathData *o) {
    Path *path;
    SVECTOR *points;
    PathNode *p;
    s32 n, k, i;
    SVECTOR *d;

    k = countNodes(o);
    if (k < 5) {
        k = 5;
    }
    path = func_8003D8F4(k * 16 * sizeof(PathPoint) + sizeof(Path), 0, 1);
    path->count = 0;
    n = countNodes(o);
    k = n;
    if (k < 5) {
        k = 5;
    }
    points = func_8003D8F4(k * 0x10, 0, 1);
    d = points;
    p = o->u.nodes;
    for (i = 0; i != n; i++, d++) {
        d->vx = p->x;
        d->vy = p->y;
        d->vz = p->z;
        p = p->next;
    }
    splineLines(n, points, pathAddLine, path);
    path->count++;
    pathMeasure(path);
    func_8003D504(points);
    return path;
}

/* Free what a resource of type 0x18 has besides itself. */
void pathFree(Resource *res) {
    PathData *p = func_80041F6C(res);

    if ((p->flags >> 5) & 1) {
        if (p->path != NULL) {
            func_8003D504(p->path);
        }
    }
}

/* The same as pathMake with a path that is there already. */
void pathRemake(PathData *o, Path *path) {
    PathNode *p;
    SVECTOR *points, *d;
    s32 n;
    s32 i, m;

    n = countNodes(o);
    m = n;
    if (m < 5) {
        n = 5;
    }
    points = func_8003D8F4(n * 16, 0, 1);
    d = points;
    p = o->u.nodes;
    for (i = 0; i != m; i++) {
        d->vx = p->x;
        d->vy = p->y;
        d->vz = p->z;
        d++;
        p = p->next;
    }
    splineLines(m, points, pathAddLine, path);
    path->count++;
    pathMeasure(path);
    func_8003D504(points);
}

/* Add a line to a path (count is one too low until the end). */
void pathAddLine(VECTOR *a, VECTOR *b, Path *path) {
    PathPoint *d = &path->points[path->count];
    s32 i;

    if (path->count == 0) {
        d->x = a->vx;
        d->y = a->vy;
        d->z = a->vz;
        d++;
        d->x = b->vx;
        d->y = b->vy;
        d->z = b->vz;
        path->count++;
    } else {
        for (i = 0; i != 2; i++) {
            path->count++;
            d++;
            d->x = a->vx;
            d->y = a->vy;
            d->z = a->vz;
            a = b;
        }
    }
}

/* A resource of type 0x18 that has been loaded: find its path. */
void pathFromFile(PathData *p) {
    p->path = (Path *)((u8 *)p + p->u.count * sizeof(SVECTOR) + 0x34);
}

/* A smooth curve (a B-spline) near some points, eight lines for each; needs room for five points. */
#define LINE(part, step, from, to) { splinePoint(part, step, &p[k], &to); line(&from, &to, path); }
#define SEVEN_LINES(part) for (i = 1; i != 8; i++) { if (i & 1) LINE(part, i, a, b) else LINE(part, i, b, a) }
void splineLines(s32 n, SVECTOR *p, void (*line)(VECTOR *a, VECTOR *b, Path *), Path *path) {
    VECTOR a;
    VECTOR b;
    s32 pad[2];
    s32 i;
    s32 k;

    D_8007EB00 = 0;
    if (n < 5) {
        if (n < 3) {
            if (n < 2) {
                return;
            }
            a.vx = p[0].vx;
            a.vy = p[0].vy;
            a.vz = p[0].vz;
            b.vx = p[1].vx;
            b.vy = p[1].vy;
            b.vz = p[1].vz;
            line(&a, &b, path);
            return;
        }
        switch (n) {
        case 3:
            p[3].vx = p[2].vx;
            p[3].vy = p[2].vy;
            p[3].vz = p[2].vz;
            p[4].vx = p[2].vx;
            p[4].vy = p[2].vy;
            p[4].vz = p[2].vz;
            break;
        case 4:
            p[4].vx = p[3].vx;
            p[4].vy = p[3].vy;
            p[4].vz = p[3].vz;
            break;
        }
        n = 5;
    }
    k = 0;
    splinePoint(0, 0, &p[k], &a);
    SEVEN_LINES(0)
    if (n >= 6) {
        k = 1;
        LINE(1, 0, b, a)
        SEVEN_LINES(1)
    }
    for (k = 2; k < n - 5; k++) {
        LINE(2, 0, b, a)
        SEVEN_LINES(2)
    }
    if (n >= 7) {
        k = n - 5;
        LINE(3, 0, b, a)
        SEVEN_LINES(3)
    }
    k = n - 4;
    LINE(4, 0, b, a)
    SEVEN_LINES(4)
    if (n >= 5) {
        a.vx = p[n - 1].vx;
        a.vy = p[n - 1].vy;
        a.vz = p[n - 1].vz;
        line(&b, &a, path);
    }
}

/* GTE code from another version of the library: every address goes through $12. */
#define gte_lddp(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mtc2 $12, $8" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldlvl12(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl12(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

/* v = half of point n, times its weight. */
#define WEIGH(n, to) { \
    gte_lddp(D_8006B1E4[part * 8 + step].w[n]); \
    v.vx = p[n].vx; \
    v.vy = p[n].vy; \
    v.vz = p[n].vz; \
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
void splinePoint(s32 part, s32 step, SVECTOR *p, VECTOR *out) {
    VECTOR v;

    WEIGH(0, out)
    ADD_POINT(1)
    ADD_POINT(2)
    ADD_POINT(3)
    out->vx >>= 1;
    out->vy >>= 1;
    out->vz >>= 1;
}
