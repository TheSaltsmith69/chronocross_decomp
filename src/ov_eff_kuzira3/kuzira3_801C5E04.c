#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_GURUGURU = 0x100,          /* s gravirty, s velocity, s end_scale, s rot_x, s rot_y, s rot_z */
    EFC_TARGET_GURUGURU_RETURN = 0x101,
};

typedef struct {
    s16 h0, h2;
    s32 w4, w8, wC, w10;
    SVECTOR s14;
    s16 h1C, h1E, h20, h22, h24, h26;
    BattleChar *w28;
    s16 h2C;
} Ob;
typedef struct {
    u8 pad0[0x1A];
    s16 h1A;
} Gs;

extern Gs *gTimelineNow;
extern u8 gEffectCommands[];
void returnTask(Ob *);

void programStart(void);
void programFrame(void);
void whirlTask(Ob *t);
void programEnd(void);

s32 programMain(s32 msg, EffectMsg *a) {
    EffectMsg *m = a;
    s32 res;
    BattleChar *o;
    Actor *q;
    Ob *t, *t2;
    s32 i, j, ang;
    BattleChar *o2;
    Actor *q2;

    switch (msg) {
    case EFC_TARGET_GURUGURU:
        i = 0;
        while (lookupTarget(i++) != 0) {
        }
        o = lookupTarget(gTimelineNow->h1A);
        if (o != 0) {
            t = taskAllocMust(0x30, whirlTask);
            ang = 0x1000 / i;
            t->h0 = 0;
            t->h2 = m->u[2];
            t->w28 = o;
            q = o->actor;
            t->w4 = m->h[4] << 4;
            t->w8 = m->h[5] << 6;
            t->w10 = rsin(ang * gTimelineNow->h1A) << 4;
            t->wC = rcos(ang * gTimelineNow->h1A) << 4;
            t->s14.vx = m->h[7];
            t->s14.vy = m->h[8];
            t->s14.vz = m->h[9];
            t->h24 = m->h[6];
            q->pos.vz = 0;
            q->pos.vy = 0;
            q->pos.vx = 0;
            actorStartMotion(q, 8, 0x20);
            t->h2C = 0;
            whirlTask(t);
        }
        break;
    case EFC_TARGET_GURUGURU_RETURN:
        taskEndAllOf(whirlTask);
        j = 0;
        while ((o2 = lookupTarget(j++)) != 0) {
            t2 = taskAllocMust(0x30, returnTask);
            t2->h0 = 0;
            t2->h2 = m->u[2];
            t2->w28 = o2;
            q2 = o2->actor;
            t2->h1C = q2->pos.vx >> 12;
            t2->h1E = q2->pos.vy >> 12;
            t2->h20 = q2->pos.vz >> 12;
            t2->s14.vx = q2->rot.vx;
            t2->s14.vy = q2->rot.vy;
            t2->s14.vz = q2->rot.vz;
            t2->h26 = q2->scale.vx;
            returnTask(t2);
        }
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        res = effectCommand(2, a);
        break;
    default:
        res = effectCommand(msg, a);
        break;
    }
    return res;
}

void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

void programFrame(void) {
}

/* Bring a character back to its place in the battle, turning it to where it looked from. */
void returnTask(Ob *o) {
    SVECTOR r, t, u;
    MATRIX m4, m3;
    SVECTOR p, q;
    BattleChar *k;
    Actor *m;
    s16 s;
    SVECTOR *a, *b;

    if (gFrames != 0) {
        k = o->w28;
        m = k->actor;
        charPlace(&m3, 3, 0);
        charPlace(&m4, 4, 0);
        p.vx = m3.t[0];
        p.vy = m3.t[1];
        p.vz = m3.t[2];
        q.vx = m4.t[0];
        q.vy = m4.t[1];
        q.vz = m4.t[2];
        u.vy = -ratan2(p.vz - (m->pos.vz >> 12), p.vx - (m->pos.vx >> 12)) - 0x400;
        u.vx = 0;
        u.vz = 0;
        if (o->h2 != 0) {
            {
                b = &u;
                a = &o->s14;
                r.vx = a->vx + (b->vx - a->vx) * o->h0 / o->h2;
                r.vy = a->vy + (b->vy - a->vy) * o->h0 / o->h2;
                r.vz = a->vz + (b->vz - a->vz) * o->h0 / o->h2;
            }
            r.vx = m->pos.vx >> 12;
            r.vy = m->pos.vy >> 12;
            r.vz = m->pos.vz >> 12;
            {
                b = &k->pos;
                a = &r;
                t.vx = a->vx + (b->vx - a->vx) * o->h0 / o->h2;
                t.vy = a->vy + (b->vy - a->vy) * o->h0 / o->h2;
                t.vz = a->vz + (b->vz - a->vz) * o->h0 / o->h2;
            }
            s = o->h26 + (0x1000 - o->h26) * o->h0 / o->h2;
        }
        o->h0 += gFrames;
        if (o->h2 < o->h0) {
            s = 0x1000;
            r = u;
            t = k->pos;
            taskFree(o);
        }
        m->pos.vx = t.vx << 12;
        m->pos.vy = t.vy << 12;
        m->pos.vz = t.vz << 12;
        m->rot.vx = r.vx;
        m->rot.vy = r.vy;
        m->rot.vz = r.vz;
        m->scale.vx = m->scale.vy = m->scale.vz = s;
    }
}

/* Whirl a character through the air: move and turn it each frame. */
void whirlTask(Ob *t) {
    Actor *k;
    s32 s, i;

    if (gFrames != 0) {
        k = t->w28->actor;
        if (t->h2C != 0) {
            actorUpdateMotion(k);
            actorBoneMatrices(k);
            actorWorldMatrices(k);
            actorClearFlags(k, ACTOR_HIDDEN);
        }
        t->h2C++;
        if (t->h2 != 0) {
            s = (t->h24 - 0x400) * t->h0 / t->h2 + 0x400;
        }
        t->h0 += gFrames;
        if (t->h2 < t->h0) {
            s = 0x1000;
            taskFree(t);
        }
        k->scale.vx = k->scale.vy = k->scale.vz = s;
        for (i = 0; i != gFrames; i++) {
            k->pos.vy -= t->w8;
            t->w8 += t->w4;
            k->pos.vx += t->wC;
            k->pos.vz += t->w10;
            k->rot.vx += t->s14.vx;
            k->rot.vy += t->s14.vy;
            k->rot.vz += t->s14.vz;
        }
    }
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}
