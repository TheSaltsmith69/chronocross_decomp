#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_ERASE = 0x180,   /* s Y_VEL, s RATE */
};

extern s32 gParentMatrix;
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern s32 gCommandTime; /* its frames so far */
extern s32 gCommandFrames; /* and how many it takes */
extern BattleChar *gWho; /* the character being worked on */
extern u16 gPalette[];
extern s32 gSinkSpeed;
extern s32 gEraseRate;

void commandErase(EffectMsg *msg);
void programStart(void);
void programFrame(void);
void programEnd(void);
void skinMoveVertex(SVECTOR *from, SVECTOR *to, CVECTOR *nrm);
void actorSkinWeighted(Actor *actor, SVECTOR *out, CVECTOR *outn);
void colorCopy(s32 unusedArg, u8 *to, u8 *from);
void actorDrawSkinned(Actor *actor, u32 *ot);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_ERASE runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_ERASE return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_ERASE:
        commandErase(msg);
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

/* Start: keep the arguments and make an all-white copy of the palette. */
void commandErase(EffectMsg *msg) {
    RECT rect;
    u16 *palette;
    s32 i;
    u32 clut;

    gCommandNow = 0x180;
    gCommandTime = 0;
    gCommandFrames = msg->h[2];
    gSinkSpeed = msg->h[4];
    gEraseRate = msg->h[5];
    gWho = lookupCaster(0);
    clut = gWho->actor->clut;
    rect.x = (clut & 0x3F) << 4;
    rect.y = clut >> 6;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage(&rect, gPalette);
    DrawSync(0);
    palette = gPalette;
    for (i = 0; i < 0x100; i++) {
        if (*palette != 0) {
            *palette = 0xFFFF;
        }
        palette++;
    }
    rect.x = 0x100;
    rect.y = 0xEC;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, gPalette);
    DrawSync(0);
    rect.y++;
    LoadImage(&rect, gPalette);
    DrawSync(0);
}

/* Start: show the caster, add the commands and start the script. */
void programStart(void) {
    BattleChar *caster = lookupCaster(0);
    Actor *actor = caster->actor;
    gWho = caster;
    actorClearFlags(actor, ACTOR_HIDDEN);
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Every frame: the caster sinks and fades away. */
void programFrame(void) {
    Actor *actor;
    u16 t;
    s32 unused[2];

    gEffectTime += gFrames;
    gWho = lookupCaster(0);
    actor = gWho->actor;
    if (gCommandNow == 0x180) {
        gCommandTime += gFrames;
        if (gCommandTime > gCommandFrames) {
            gCommandNow = 0;
            actorClearFlags(actor, ACTOR_TRANSLUCENT);
            actor->pos.vy = 0;
        } else {
            actor->pos.vy += gSinkSpeed * gFrames << 12;
            actorClearFlags(actor, ACTOR_HIDDEN);
            gParentMatrix = 0;
            gActorCamera = gCameraMatrix;
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
            actorSetFlags(actor, ACTOR_TRANSLUCENT);
            if (gEraseRate == 0) {
                actorSetBlend(actor, 1);
            }
            actorDrawSkinned(actor, gOt);
            if (gEraseRate == 0) {
                actorSetBlend(actor, 2);
                t = actor->clut;
                actor->clut = 0x3B10;
                actorDrawSkinned(actor, gOt);
                actor->clut = t;
            }
            actorSetFlags(actor, ACTOR_HIDDEN);
        }
    }
}

/* End: the caster goes back to motion 1, which loops. */
void programEnd(void) {
    Actor *actor;
    BattleChar *caster;

    caster = lookupCaster(0);
    actor = caster->actor;
    gWho = caster;
    actorStartMotion(actor, 1, 1);
    actor->loop = 1;
    toolsRemoveCommands(gEffectCommands);
}

/* Moves a vertex while the model is skinned. */
void skinMoveVertex(SVECTOR *from, SVECTOR *to, CVECTOR *nrm) {
    s32 startY;
    VECTOR unused;
    s32 height;

    unused.vx = unused.vy = unused.vz = 0;
    if (gCommandNow == 0x180) {
{
        startY = from->vy;
        height = startY;
}
        if (height >= -0xC7) {
            height += 0xC8;
            to->vx = from->vx + (height * (s8)nrm->r >> 8);
            to->vz = from->vz + (height * (s8)nrm->b >> 8);
            to->vy = 0;
        }
    }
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
                *outn = packed;
                gte_ldv0(v);
                gte_rt();
                v++;
                gte_stsv(out);
                skinMoveVertex(out, out, outn);
                out++;
                outn++;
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
                nrm++;
                nrm++;
                packed.r = (u16)normal.vx >> 5;
                packed.g = (u16)normal.vy >> 5;
                packed.b = (u16)normal.vz >> 5;
                *outn = packed;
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
                skinMoveVertex(out, out, outn);
                outn++;
                out++;
            } while (--num);
        }
    }
}

/* Copy a color without its fourth byte. The first argument is not used. */
void colorCopy(s32 unusedArg, u8 *to, u8 *from) {
    u8 unused[4];

    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* Draw an actor with the vertices moved by this effect's own actorSkinWeighted. */
void actorDrawSkinned(Actor *actor, u32 *ot) {
    actorGetBox(actor, &actor->min, &actor->max);
    actorSkinWeighted(actor, gVertBuffer, (CVECTOR *)gDepthBuffer);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    actorDrawMeshes(actor, ot);
}
