#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_UP = 0x180,     /* s velocity, s dummy */
    EFC_DEAD = 0x181,   /* s SX, s SY, s WIDTH, s WaveShift, s WidthVelocity, s DMY */
    EFC_SEQ = 0x182,
};

extern u8 gEffectCommands[];
extern s32 gCommandTime; /* its frames so far */
extern s32 gWaveAngle;
extern s32 gFadeTime;
extern s32 gWaveWidth;
extern s32 gWaveWidthSpeed;
extern s32 gWaveShift;
extern s32 gCommandFrames; /* and how many it takes */
extern s32 gCommandNow; /* the command that is running, 0: none */
extern BattleChar *gWho; /* the character being worked on */
extern s32 gRiseSpeed;
void programFrame(void);

void commandUp(EffectMsg *arg0);
void commandDead(EffectMsg *arg0);
void commandSeq(EffectMsg *arg0);
void programStart(void);
void programEnd(void);
void skinMoveVertex(SVECTOR *a0, SVECTOR *a1);
void actorSkinWeighted(Actor *obj, SVECTOR *out, CVECTOR *outn);
void actorDrawSkinned(Actor *arg0, u32 *arg1);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_UP/EFC_DEAD/EFC_SEQ run the effects, others go to the
 * default handler. Modes 0, EFC_UP, EFC_DEAD, EFC_SEQ, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_UP:
        commandUp(arg1);
        break;
    case EFC_DEAD:
        commandDead(arg1);
        break;
    case EFC_SEQ:
        commandSeq(arg1);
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

void commandUp(EffectMsg *arg0) {
    gCommandNow = EFC_UP;
    gRiseSpeed = (s32) arg0->h[4];
    gCommandFrames = (s32) arg0->h[2];
}

void commandDead(EffectMsg *arg0) {
    gCommandNow = EFC_DEAD;
    gWaveShift = (s32) arg0->h[7];
    gWaveWidth = (s32) arg0->h[6];
    gWaveWidthSpeed = (s32) arg0->h[8];
    gCommandFrames = (s32) arg0->h[2];
}

void commandSeq(EffectMsg *arg0) {
    gCommandNow = EFC_SEQ;
    gCommandFrames = (s32) arg0->h[2];
}

void programStart(void) {
    gCommandTime = 0;
    gWaveAngle = 0;
    gFadeTime = 0;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

void programFrame(void) {
    VECTOR t;
    CVECTOR c;
    CVECTOR k;
    Actor *m;
    BattleChar *q;
    s32 dt, n, r;

    q = lookupTarget(0);
    m = q->actor;
    gWho = q;
    actorClearFlags(m, ACTOR_HIDDEN);
    switch (gCommandNow) {
    case EFC_UP:
        t = m->pos;
        if (gCommandTime < gCommandFrames) gCommandTime += gFrames;
        m->scriptSpeed = 0;
        m->pos.vy += (gRiseSpeed * gCommandTime) << 7;
        actorUpdateMotion(m);
        actorBoneMatrices(m);
        actorWorldMatrices(m);
        actorSetFlags(m, ACTOR_TRANSLUCENT);
        actorSetBlend(m, 1);
        actorDraw(m, gOt);
        actorClearFlags(m, ACTOR_TRANSLUCENT);
        m->pos = t;
        actorUpdateMotion(m);
        actorBoneMatrices(m);
        actorWorldMatrices(m);
        break;
    case EFC_DEAD:
        t = m->pos;
        c = m->color;
        n = gFadeTime + (dt = gFrames);
        if (n >= gCommandFrames) {
            m->scriptSpeed = 0x40;
            actorSetMotionSpeed(m, dt << 6);
            gCommandNow = 0;
            k.r = 0;
            k.g = 0;
            k.b = 0;
        } else {
            r = gCommandFrames - n;
            k.r = ((c.r * r) << 7) / gCommandFrames >> 7;
            k.g = ((c.g * r) << 7) / gCommandFrames >> 7;
            k.b = ((c.b * r) << 7) / gCommandFrames >> 7;
            gFadeTime = n;
            gWaveAngle += dt << 7;
            gWaveWidth += gWaveWidthSpeed * dt;
            m->scriptSpeed = 0;
            m->pos.vy = m->pos.vy + ((gRiseSpeed * gCommandTime) << 7) - n * 0x5000;
            actorUpdateMotion(m);
            actorBoneMatrices(m);
            actorWorldMatrices(m);
            actorSetColor(m, *(s32 *)&k);
            actorSetFlags(m, ACTOR_TRANSLUCENT);
            actorSetBlend(m, 1);
            actorDrawSkinned(m, gOt);
            actorClearFlags(m, ACTOR_TRANSLUCENT);
            actorSetColor(m, *(s32 *)&c);
            m->pos = t;
            actorUpdateMotion(m);
            actorBoneMatrices(m);
            actorWorldMatrices(m);
        }
        break;
    case EFC_SEQ:
        break;
    }
}

void programEnd(void) {
    BattleChar *p = lookupTarget(0);
    Actor *q = p->actor;
    s32 t;
    gWho = p;
    t = gFrames;
    q->scriptSpeed = 0x40;
    actorSetMotionSpeed(q, (s16)(t * 64));
    toolsRemoveCommands(gEffectCommands);
}

/* Moves a vertex while the model is skinned. */
void skinMoveVertex(SVECTOR *a0, SVECTOR *a1) {
    s32 s = gWaveShift;
    s32 *q = &gWaveAngle;
    s32 *r = &gWaveWidth;
    a1->vx = a0->vx + ((rsin(*q + (a0->vy << s)) * *r) >> 12);
    a1->vy = a0->vy;
    a1->vz = a0->vz;
}

#define gte_rtv0() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")

#define gte_rt() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")

#define gte_stsv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")

#define gte_SetRotMatrix(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")

/* Skin a model's vertices and normals: one-bone runs first, then two-bone weighted runs. */
void actorSkinWeighted(Actor *obj, SVECTOR *out, CVECTOR *outn) {
    s32 unused[2];
    CVECTOR cv;
    SVECTOR sv, va, vb;
    s32 unused2[4];
    MATRIX m0, m1;
    s32 *tbl;
    s32 n, cnt;
    s32 *w, *e;
    CVECTOR *nrm;
    SVECTOR *v;
    Bone *bones;

    tbl = obj->model->meshes;
    n = *tbl++;
    bones = obj->bones;
    while (--n != -1) {
        e = (s32 *)*tbl++;
        nrm = (CVECTOR *)e[2];
        cnt = e[3];
        v = (SVECTOR *)e[4];
        w = e + 5;
        while (--cnt != -1) {
            s32 num, b;

            num = *w++;
            b = num >> 16;
            num &= 0xFFFF;
            SetRotMatrix(&bones[b].world);
            SetTransMatrix(&bones[b].world);
            do {
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0(&sv);
                gte_rtv0();
                gte_stsv(&sv);
                nrm += 1;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn++ = cv;
                gte_ldv0(v);
                gte_rt();
                v++;
                gte_stsv(out);
                skinMoveVertex(out, out);
                out++;
            } while (--num);
        }
        cnt = *w++;
        v = (SVECTOR *)*w++;
        while (--cnt != -1) {
            s32 num, b1, b0, w1, w0;

            num = *w++;
            b1 = *w++;
            b0 = *w++;
            w1 = b1 >> 16;
            b1 &= 0xFFFF;
            w0 = b0 >> 16;
            b0 &= 0xFFFF;
            m0 = bones[b0].world;
            m1 = bones[b1].world;
            do {
                gte_SetRotMatrix(&m0);
                gte_SetTransMatrix(&m0);
                cv = *nrm;
                sv.vx = (s8)cv.r << 5;
                sv.vy = (s8)cv.g << 5;
                sv.vz = (s8)cv.b << 5;
                gte_ldv0(&sv);
                gte_rtv0();
                gte_stsv(&sv);
                nrm += 2;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn++ = cv;
                gte_ldv0(v);
                gte_rt();
                v++;
                gte_stsv(&va);
                gte_SetRotMatrix(&m1);
                gte_SetTransMatrix(&m1);
                gte_ldv0(v);
                gte_rt();
                v++;
                gte_stsv(&vb);
                LoadAverageShort12(&va, &vb, w0, w1, out);
                skinMoveVertex(out, out);
                out++;
            } while (--num);
        }
    }
}

void actorDrawSkinned(Actor *arg0, u32 *arg1) {
    SVECTOR *temp_s0;
    s32 temp_s2;

    temp_s0 = gVertBuffer;
    temp_s2 = (s32)gDepthBuffer;
    actorBoneMatrices(arg0);
    actorWorldMatrices(arg0);
    actorSkinWeighted(arg0, temp_s0, (CVECTOR *)temp_s2);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    actorDrawMeshes(arg0, arg1);
}
