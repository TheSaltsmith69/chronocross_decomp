#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_SET_POS = 0x180,   /* s POS, s DMY */
    EFC_GO_HELL = 0x181,   /* s velocity, s dmy */
    EFC_DEAD = 0x182,
};

extern s32 gParentMatrix;
extern u8 gEffectCommands[];
extern s32 gUnused6A14;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern s32 gPointHeight;
extern VECTOR gShrinkPoint;
extern BattleChar *gWho; /* the character being worked on */
extern s32 gSinkSpeed;
extern s32 gCommandFrames; /* and how many it takes */
extern s32 gCommandTime; /* its frames so far */

void commandSetPos(EffectMsg *msg);
void commandGoHell(EffectMsg *msg);
void commandDead();
void programStart(void);
void programFrame(void);
void programEnd(void);
void skinMoveVertex(SVECTOR *a, SVECTOR *b);
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *outn);
void actorDrawSkinned(Actor *actor, u32 *ot);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_SET_POS/EFC_GO_HELL/EFC_DEAD run the effects,
 * others go to the default handler. Modes 0, EFC_SET_POS, EFC_GO_HELL, EFC_DEAD, 1 return `ret` unset (the original
 * returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_SET_POS:
        commandSetPos(msg);
        break;
    case EFC_GO_HELL:
        commandGoHell(msg);
        break;
    case EFC_DEAD:
        commandDead(msg);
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

/* Command SET_POS: set the height of the point. */
void commandSetPos(EffectMsg *msg) {
    gWho = lookupTarget(0);
    gCommandNow = EFC_SET_POS;
    gCommandTime = 0;
    gPointHeight = msg->h[4];
    gCommandFrames = msg->h[2];
}

/* Command GO_HELL: hide everybody but the target, which is pulled into a point. */
void commandGoHell(EffectMsg *msg) {
    s32 i = 0;
    Actor *actor;
    while ((gWho = lookupChar(i)) != 0) {
        actor = gWho->actor;
        if (gWho != lookupTarget(0)) {
            actorSetFlags(actor, ACTOR_HIDDEN);
        }
        i++;
    }
    gCommandNow = EFC_GO_HELL;
    gCommandTime = 0;
    gSinkSpeed = -msg->h[4];
    gCommandFrames = msg->h[2];
}

/* Command DEAD: show everybody again; the target stands on the ground and plays the script "dead". */
void commandDead() {
    Resource *res = 0;
    s32 i = 0;
    void *x;
    Actor *k;

    while ((gWho = lookupChar(i)) != 0) {
        BattleChar *who = gWho;
        u32 f = (who->flags >> 8) & 1;
        Actor *m = who->actor;

        if (!f) {
            actorClearFlags(m, ACTOR_HIDDEN);
        }
        i++;
    }
    gWho = lookupTarget(0);
    k = gWho->actor;
    actorClearFlags(k, ACTOR_HIDDEN);
    k->pos.vy = 0;
    while ((res = resourceFindNext(res, 0x1A, 0x64616564)) != 0) {
        x = resourceData(res);
    }
    scriptSetMore(k, x);
    scriptStart(k, 0x80, 7);
    gCommandNow = EFC_DEAD;
}

/* Start: the target is pulled into the point where it stands; add the commands and start the script. */
void programStart(void) {
    BattleChar *target = lookupTarget(0);
    gWho = target;
    gShrinkPoint = target->actor->pos;
    gUnused6A14 = 0;
    gShrinkPoint.vx >>= 12;
    gShrinkPoint.vy >>= 12;
    gShrinkPoint.vz >>= 12;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Every frame: draw the target, pulled into the point, in place of the usual drawing. */
void programFrame(void) {
    BattleChar *target = lookupTarget(0);
    Actor *actor = target->actor;
    s32 t;
    gWho = target;
    actorClearFlags(actor, ACTOR_HIDDEN);
    switch (gCommandNow) {
    case EFC_GO_HELL:
        t = 0;
    case EFC_SET_POS:
        gCommandTime += gFrames;
        actorClearFlags(actor, ACTOR_HIDDEN);
        gActorCamera = gCameraMatrix;
        t = gFrames;
        actorSetMotionSpeed(actor, (s16)(t * 64));
        actorUpdateMotion(actor);
        gParentMatrix = 0;
        actorDrawSkinned(actor, gOt);
        actorSetFlags(actor, ACTOR_HIDDEN);
        break;
    case EFC_DEAD:
        break;
    }
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}

/* Moves a vertex while the model is skinned. */
void skinMoveVertex(SVECTOR *a, SVECTOR *b) {
    VECTOR d;
    s32 r;

    d.vx = d.vy = d.vz = 0;
    if (gCommandNow == EFC_GO_HELL) {
        if (gCommandTime > -(b->vy >> 3)) {
            r = gCommandTime + (b->vy >> 3);
            if (r > gCommandFrames) {
                r = gCommandFrames;
            }
            d.vx = (b->vx - gShrinkPoint.vx) * r / gCommandFrames;
            d.vy = (b->vy + gPointHeight - gShrinkPoint.vy) * r / gCommandFrames;
            d.vz = (b->vz - gShrinkPoint.vz) * r / gCommandFrames;
        }
    }
    b->vx = a->vx - d.vx;
    b->vy = gPointHeight + (a->vy - d.vy);
    b->vz = a->vz - d.vz;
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
