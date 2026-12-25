#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_GURUGURU = 0x100,          /* s kaiten_vec, s kaiten_gra, s gravity, s velocity, s rot_x, s rot_y, s
                                             rot_z, s motion_speed, s kaiten_vec_zurasi */
    EFC_TARGET_GURUGURU_RETURN = 0x101,
};

typedef struct {
    s16 h0, h2, h4, h6, h8, hA, hC, hE;
    s32 w10, w14, w18;
    s16 h1C, h1E, h20, h22;
    SVECTOR rot;
    BattleChar *w2C;
} Wk;

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void returnTask(Wk *wk);
void whirlTask(Wk *o);
void programEnd(void);

#define SQ_h5E04(x) x * x

s32 programMain(s32 msg, EffectMsg *a) {
    EffectMsg *m = a;
    s32 res;
    MATRIX e;
    SVECTOR p;
    BattleChar *o, *o2;
    Actor *q, *q2;
    Wk *t, *t2;
    s32 i, j;

    switch (msg) {
    case EFC_TARGET_GURUGURU:
        charPlace(&e, 0x1A, 0);
        p.vx = e.t[0];
        p.vy = e.t[1];
        p.vz = e.t[2];
        i = 0;
        while ((o = lookupTarget(i++)) != 0) {
            t = taskAllocMust(0x30, whirlTask);
            t->h0 = 0;
            t->h2 = m->u[2];
            t->h4 = 0x1000;
            t->w2C = o;
            t->h6 = 0x200;
            q = o->actor;
            t->h1C = p.vx;
            t->h1E = p.vy;
            t->h20 = p.vz;
            t->h8 = ratan2((q->pos.vz >> 12) - p.vz, (q->pos.vx >> 12) - p.vx);
            t->w18 = SquareRoot0((q->pos.vz >> 12) * (q->pos.vz >> 12) + (q->pos.vx >> 12) * (q->pos.vx >> 12));
            t->hA = -m->h[4];
            t->hA = -m->h[12] * i;
            t->hC = -m->h[5];
            t->w10 = m->h[6];
            t->w14 = m->h[7];
            t->rot.vx = m->h[8];
            t->rot.vy = m->h[9];
            t->rot.vz = m->h[10];
            actorStartMotion(q, 8, m->h[11]);
            whirlTask(t);
        }
        break;
    case EFC_TARGET_GURUGURU_RETURN:
        j = 0;
        while ((o2 = lookupTarget(j++)) != 0) {
            t2 = taskAllocMust(0x30, returnTask);
            t2->h0 = 0;
            t2->h2 = m->u[2];
            t2->h4 = 0x200;
            t2->w2C = o2;
            t2->h6 = 0x1000;
            q2 = o2->actor;
            t2->h1C = q2->pos.vx >> 12;
            t2->h1E = q2->pos.vy >> 12;
            t2->h20 = q2->pos.vz >> 12;
            t2->rot.vx = q2->rot.vx;
            t2->rot.vy = q2->rot.vy;
            t2->rot.vz = q2->rot.vz;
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
    BattleChar *c;
    s32 i;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (resourceFind(0x1A, 0x6E69616D) != 0) { /* "main" */
        i = 0;
        while ((c = lookupCaster(i)) != 0) {
            c->motion = 0x80;
            scriptStart(c->actor, 0x80, c->partner);
            i++;
        }
    }
}

void programFrame(void) {
}

/* Bring a character back to its place in the battle, turning it to where it looked from. */
void returnTask(Wk *wk) {
    SVECTOR cur, pos, rot;
    MATRIX m1, m0;
    SVECTOR a, b;
    Actor *obj;
    BattleChar *lk;
    SVECTOR *q, *r;

    if (gFrames != 0) {
        lk = wk->w2C;
        obj = lk->actor;
        charPlace(&m0, 3, 0);
        charPlace(&m1, 4, 0);
        a.vx = m0.t[0];
        a.vy = m0.t[1];
        a.vz = m0.t[2];
        b.vx = m1.t[0];
        b.vy = m1.t[1];
        b.vz = m1.t[2];
        rot.vy = -ratan2(a.vz - (obj->pos.vz >> 12), a.vx - (obj->pos.vx >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (wk->h2 != 0) {
        q = &wk->rot;
        r = &rot;
        cur.vx = q->vx + (r->vx - q->vx) * wk->h0 / wk->h2;
        cur.vy = q->vy + (r->vy - q->vy) * wk->h0 / wk->h2;
        cur.vz = q->vz + (r->vz - q->vz) * wk->h0 / wk->h2;
        cur.vx = obj->pos.vx >> 12;
        cur.vy = obj->pos.vy >> 12;
        cur.vz = obj->pos.vz >> 12;
        q = &cur;
        r = &lk->pos;
        pos.vx = q->vx + (r->vx - q->vx) * wk->h0 / wk->h2;
        pos.vy = q->vy + (r->vy - q->vy) * wk->h0 / wk->h2;
        pos.vz = q->vz + (r->vz - q->vz) * wk->h0 / wk->h2;
        }
        wk->h0 += gFrames;
        if (wk->h0 > wk->h2) {
            cur = rot;
            pos = lk->pos;
            taskFree(wk);
        }
        obj->pos.vx = pos.vx << 12;
        obj->pos.vy = pos.vy << 12;
        obj->pos.vz = pos.vz << 12;
        obj->rot.vy = cur.vy;
        obj->rot.vx = obj->rot.vz = 0;
    }
}

/* Orbit task: shrink the radius over the task's lifetime, spin and sink the model for
 * each elapsed tick, then place it on the circle around (cx, cz).
 * Note: with dur == 0 and the task still alive, the original uses r unset (stale $s2). */
void whirlTask(Wk *o) {
    Actor *m;
    s32 r;
    s32 i;
    s16 n;

    if (gFrames != 0) {
        m = o->w2C->actor;
        if (o->h2 != 0) {
            r = o->w18 - o->w18 * o->h0 / o->h2;
        }
        o->h0 += gFrames;
        if (o->h2 < o->h0) {
            r = 0;
            taskFree(o);
        }
        n = gFrames;
        for (i = 0; i != n; i++) {
            o->h8 += o->hA >> 4;
            o->hA += o->hC;
            m->pos.vy -= o->w14 << 6;
            o->w14 += o->w10;
            m->rot.vx += o->rot.vx;
            m->rot.vy += o->rot.vy;
            m->rot.vz += o->rot.vz;
        }
        m->pos.vx = r * rcos(o->h8);
        m->pos.vx += o->h1C << 12;
        m->pos.vz = r * rsin(o->h8);
        m->pos.vz += o->h20 << 12;
    }
}

void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
