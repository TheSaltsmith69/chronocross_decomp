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

void commandUp(EffectMsg *msg);
void commandDead(EffectMsg *msg);
void commandSeq(EffectMsg *msg);
void programStart(void);
void programEnd(void);
void skinMoveVertex(SVECTOR *from, SVECTOR *to);
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *outn);
void actorDrawSkinned(Actor *actor, u32 *ot);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_UP/EFC_DEAD/EFC_SEQ run the effects, others go to the
 * default handler. Modes 0, EFC_UP, EFC_DEAD, EFC_SEQ, 1 return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_UP:
        commandUp(msg);
        break;
    case EFC_DEAD:
        commandDead(msg);
        break;
    case EFC_SEQ:
        commandSeq(msg);
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Command UP: a second picture of the target rises out of it. */
void commandUp(EffectMsg *msg) {
    gCommandNow = EFC_UP;
    gRiseSpeed = (s32) msg->h[4];
    gCommandFrames = (s32) msg->h[2];
}

/* Command DEAD: the target fades away; the wave that bends it grows. */
void commandDead(EffectMsg *msg) {
    gCommandNow = EFC_DEAD;
    gWaveShift = (s32) msg->h[7];
    gWaveWidth = (s32) msg->h[6];
    gWaveWidthSpeed = (s32) msg->h[8];
    gCommandFrames = (s32) msg->h[2];
}

/* Command SEQ: only sets the time; nothing happens in it. */
void commandSeq(EffectMsg *msg) {
    gCommandNow = EFC_SEQ;
    gCommandFrames = (s32) msg->h[2];
}

/* Start: add the commands and start the script. */
void programStart(void) {
    gCommandTime = 0;
    gWaveAngle = 0;
    gFadeTime = 0;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Every frame: draw the target a second time as a rising, half transparent picture, which fades away in the end. */
void programFrame(void) {
    VECTOR t;
    CVECTOR c;
    CVECTOR k;
    Actor *actor;
    BattleChar *target;
    s32 dt, n, r;

    target = lookupTarget(0);
    actor = target->actor;
    gWho = target;
    actorClearFlags(actor, ACTOR_HIDDEN);
    switch (gCommandNow) {
    case EFC_UP:
        t = actor->pos;
        if (gCommandTime < gCommandFrames) gCommandTime += gFrames;
        actor->scriptSpeed = 0;
        actor->pos.vy += (gRiseSpeed * gCommandTime) << 7;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        actorSetFlags(actor, ACTOR_TRANSLUCENT);
        actorSetBlend(actor, 1);
        actorDraw(actor, gOt);
        actorClearFlags(actor, ACTOR_TRANSLUCENT);
        actor->pos = t;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        break;
    case EFC_DEAD:
        t = actor->pos;
        c = actor->color;
        n = gFadeTime + (dt = gFrames);
        if (n >= gCommandFrames) {
            actor->scriptSpeed = 0x40;
            actorSetMotionSpeed(actor, dt << 6);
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
            actor->scriptSpeed = 0;
            actor->pos.vy = actor->pos.vy + ((gRiseSpeed * gCommandTime) << 7) - n * 0x5000;
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
            actorSetColor(actor, *(s32 *)&k);
            actorSetFlags(actor, ACTOR_TRANSLUCENT);
            actorSetBlend(actor, 1);
            actorDrawSkinned(actor, gOt);
            actorClearFlags(actor, ACTOR_TRANSLUCENT);
            actorSetColor(actor, *(s32 *)&c);
            actor->pos = t;
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
        }
        break;
    case EFC_SEQ:
        break;
    }
}

/* End: the motion of the target runs at its usual speed again. */
void programEnd(void) {
    BattleChar *target = lookupTarget(0);
    Actor *actor = target->actor;
    s32 t;
    gWho = target;
    t = gFrames;
    actor->scriptSpeed = 0x40;
    actorSetMotionSpeed(actor, (s16)(t * 64));
    toolsRemoveCommands(gEffectCommands);
}

/* Moves a vertex while the model is skinned. */
void skinMoveVertex(SVECTOR *from, SVECTOR *to) {
    s32 s = gWaveShift;
    s32 *q = &gWaveAngle;
    s32 *r = &gWaveWidth;
    to->vx = from->vx + ((rsin(*q + (from->vy << s)) * *r) >> 12);
    to->vy = from->vy;
    to->vz = from->vz;
}

#define gte_rtv0() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")

#define gte_rt() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")

#define gte_stsv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")

#define gte_SetRotMatrix(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")

/* Skin a model's vertices and normals: one-bone runs first, then two-bone weighted runs. */
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *outn) {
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

    tbl = actor->model->meshes;
    n = *tbl++;
    bones = actor->bones;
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

/* Draw an actor with the vertices moved by this effect's own actorSkinWeighted. */
void actorDrawSkinned(Actor *actor, u32 *ot) {
    SVECTOR *verts;
    s32 normals;

    verts = gVertBuffer;
    normals = (s32)gDepthBuffer;
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorSkinWeighted(actor, verts, (CVECTOR *)normals);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    actorDrawMeshes(actor, ot);
}
