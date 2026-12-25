#include "effect.h"

extern u8 D_801C6184[];

void func_801C5FA8(void);
void func_801C5FD4(void);
void func_801C5FDC(ScaleFade *fade);
void func_801C6090(ScaleFade *fade);
void func_801C6144(void);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;
    EffectMsg *e = a;

    switch (mode) {
    case 0x100: {
        BattleChar *ac;
        ScaleFade *t;
        s32 i = 0;
        Actor *k;

        while ((ac = lookupTarget(i++)) != 0) {
            t = taskAllocMust(sizeof(ScaleFade), func_801C6090);
            t->time = 0;
            t->duration = e->u[2];
            t->target = ac;
            t->from = 0x1000;
            t->to = 0x200;
            k = ac->actor;
            k->flags &= 0xFDFF;
            actorStartMotion(k, 8, 0x20);
            func_801C6090(t);
        }
        break;
    }
    case 0x101: {
        BattleChar *ac;
        ScaleFade *t;
        s32 i = 0;

        while ((ac = lookupTarget(i++)) != 0) {
            t = taskAllocMust(sizeof(ScaleFade), func_801C6090);
            t->time = 0;
            t->duration = e->u[2];
            t->target = ac;
            t->from = 0x200;
            t->to = 0x1000;
            ac->actor->flags |= 0x200;
            func_801C5FDC(t);
        }
        break;
    }
    case 0:
        func_801C5FA8();
        break;
    case 1:
        func_801C5FD4();
        break;
    case 2:
        func_801C6144();
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

void func_801C5FA8(void) {
    func_80029C68(D_801C6184);
    effectScriptStart();
}

void func_801C5FD4(void) {
}

void func_801C5FDC(ScaleFade *fade) {
    s16 dt = D_1F800010;
    Actor *q;
    s16 s;
    if (dt != 0) {
        q = fade->target->actor;
        if (fade->duration != 0) {
            s = fade->from + (fade->to - fade->from) * fade->time / fade->duration;
        }
        fade->time += dt;
        if (fade->duration < fade->time) {
            s = fade->to;
            taskFree(fade);
        }
        q->scale.vy = s;
    }
}

void func_801C6090(ScaleFade *fade) {
    s16 dt = D_1F800010;
    Actor *q;
    s16 s;
    if (dt != 0) {
        q = fade->target->actor;
        if (fade->duration != 0) {
            s = fade->from + (fade->to - fade->from) * fade->time / fade->duration;
        }
        fade->time += dt;
        if (fade->duration < fade->time) {
            s = fade->to;
            taskFree(fade);
        }
        q->scale.vy = s;
    }
}

void func_801C6144(void) {
    func_80029C94(D_801C6184);
}
