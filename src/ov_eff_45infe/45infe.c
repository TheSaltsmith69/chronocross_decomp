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
void skinMoveVertex(SVECTOR *from, SVECTOR *to);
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
        u32 staysHidden = (who->flags >> 8) & 1;
        Actor *actor = who->actor;

        if (!staysHidden) {
            actorClearFlags(actor, ACTOR_HIDDEN);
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
void skinMoveVertex(SVECTOR *from, SVECTOR *to) {
    VECTOR moved;
    s32 r;

    moved.vx = moved.vy = moved.vz = 0;
    if (gCommandNow == EFC_GO_HELL) {
        if (gCommandTime > -(to->vy >> 3)) {
            r = gCommandTime + (to->vy >> 3);
            if (r > gCommandFrames) {
                r = gCommandFrames;
            }
            moved.vx = (to->vx - gShrinkPoint.vx) * r / gCommandFrames;
            moved.vy = (to->vy + gPointHeight - gShrinkPoint.vy) * r / gCommandFrames;
            moved.vz = (to->vz - gShrinkPoint.vz) * r / gCommandFrames;
        }
    }
    to->vx = from->vx - moved.vx;
    to->vy = gPointHeight + (from->vy - moved.vy);
    to->vz = from->vz - moved.vz;
}

#define gte_rtv0() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")

#define gte_rt() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")

#define gte_stsv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")

#define gte_SetRotMatrix(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")

/* Skin a model's vertices and normals: one-bone runs first, then two-bone weighted runs. */
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *outn) {
    s32 unused[2];
    CVECTOR packed;
    SVECTOR normal, place0, place1;
    s32 unused2[4];
    MATRIX matrix0, matrix1;
    s32 *tbl;
    s32 n, cnt;
    s32 *words, *entry;
    CVECTOR *nrm;
    SVECTOR *v;
    Bone *bones;

    tbl = actor->model->meshes;
    n = *tbl++;
    bones = actor->bones;
    while (--n != -1) {
        entry = (s32 *)*tbl++;
        nrm = (CVECTOR *)entry[2];
        cnt = entry[3];
        v = (SVECTOR *)entry[4];
        words = entry + 5;
        while (--cnt != -1) {
            s32 num, place1;

            num = *words++;
            place1 = num >> 16;
            num &= 0xFFFF;
            SetRotMatrix(&bones[place1].world);
            SetTransMatrix(&bones[place1].world);
            do {
                packed = *nrm;
                normal.vx = (s8)packed.r << 5;
                normal.vy = (s8)packed.g << 5;
                normal.vz = (s8)packed.b << 5;
                gte_ldv0(&normal);
                gte_rtv0();
                gte_stsv(&normal);
                nrm += 1;
                packed.r = (u16)normal.vx >> 5;
                packed.g = (u16)normal.vy >> 5;
                packed.b = (u16)normal.vz >> 5;
                *outn++ = packed;
                gte_ldv0(v);
                gte_rt();
                v++;
                gte_stsv(out);
                skinMoveVertex(out, out);
                out++;
            } while (--num);
        }
        cnt = *words++;
        v = (SVECTOR *)*words++;
        while (--cnt != -1) {
            s32 num, bone1, bone0, weight1, weight0;

            num = *words++;
            bone1 = *words++;
            bone0 = *words++;
            weight1 = bone1 >> 16;
            bone1 &= 0xFFFF;
            weight0 = bone0 >> 16;
            bone0 &= 0xFFFF;
            matrix0 = bones[bone0].world;
            matrix1 = bones[bone1].world;
            do {
                gte_SetRotMatrix(&matrix0);
                gte_SetTransMatrix(&matrix0);
                packed = *nrm;
                normal.vx = (s8)packed.r << 5;
                normal.vy = (s8)packed.g << 5;
                normal.vz = (s8)packed.b << 5;
                gte_ldv0(&normal);
                gte_rtv0();
                gte_stsv(&normal);
                nrm += 2;
                packed.r = (u16)normal.vx >> 5;
                packed.g = (u16)normal.vy >> 5;
                packed.b = (u16)normal.vz >> 5;
                *outn++ = packed;
                gte_ldv0(v);
                gte_rt();
                v++;
                gte_stsv(&place0);
                gte_SetRotMatrix(&matrix1);
                gte_SetTransMatrix(&matrix1);
                gte_ldv0(v);
                gte_rt();
                v++;
                gte_stsv(&place1);
                LoadAverageShort12(&place0, &place1, weight0, weight1, out);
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
