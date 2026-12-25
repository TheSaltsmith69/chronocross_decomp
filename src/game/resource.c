#include "common.h"
#include "battle.h"
#include "game.h"
#include "battle_effect.h"

/* Resources: everything that comes out of the data files, with a type and a name of four letters. */

extern Resource *gResources;          /* all resources */
extern void (*gResourceOtherFunc)(Resource *);    /* gets those with a type that is not known here */
extern u32 gTechNames[6];             /* "tech", "tec1" to "tec5" */
extern u8 gActorsFromTop;                 /* memory for new ones comes from the end */
extern s32 gKeepScripts;                /* the scripts of the characters stay as they are */
extern Resource gNameResources[5];        /* those that are only a name */

/* A file: a resource of type RES_FILE has one inside. */
typedef struct ResourceFile {
    struct ResourceFile *next;
    u32 name;
    u32 id : 6;                       /* what the resources from it have as `owner` */
    u32 count : 8;
    u32 r14 : 18;
    s32 offsets[1];
} ResourceFile;
extern ResourceFile *gResourceFiles;      /* all files */

#define bits(r) (*(ResourceFlags *)&(r)->flags)
#define typeOf(r) ((r)->flags & 0x3F)
#define ownerOf(r) (((r)->flags >> 8) & 0x3F)
#define sizeOf(r) (((r)->flags >> 14 & 0x1FFFF) * 4 + sizeof(Resource))
#define idOf(r) ((r)->flags & 0x3F)   /* the r is a file */
#define NAME_ACT0 0x30746361

typedef struct {
    Resource r;
    ParticleGen gen;
} GenResource;
/* A command of a particle script, see particleMake. */
typedef struct { u32 code : 9, size : 6, jump : 1, r16 : 16; } CommandHead;
typedef struct {
    u32 code : 9, size : 6, jump : 1, r16 : 16;
    u16 v1, v2, v3, v4;
} ParticleCommand;
#define nextCommand(k, head) \
    if (head jump) { \
        k = *(ParticleCommand **)((u8 *)k + ((k->size + 3) & ~3)); \
    } else { \
        k = (ParticleCommand *)((u8 *)k + head size); \
    }

/* A model with a box around it (five points, the sixth is its middle). */
typedef struct {
    Model m;
    SVECTOR middle;
    SVECTOR box[5];
} BoxModel;

typedef struct { s32 magic, flags, size; } TimHeader;    /* size: of the palette or picture that follows */

void resourceMake(Resource *);
void resourceMarkUsed(Resource *);
void fileUseAll(Resource *);
void shapesRelocate(ShapeFile *);
void timelineInit();
void cameraFromFile();
void genFromFile();
void particlesForgetGen(Resource *);
void modelFileToPointers(void *);
Model *modelCreate(void *, s32, s32 top);
void modelFree(Model *);
void scriptClearMore(Actor *);        /* back to its own scripts */
/* Developers' tools, not on the disc. */
void func_8031E298(void *);
void func_803207E8(void *);
void func_8033362C(void *);
void func_80336EEC(void *);
void func_80340544(void *);

/* Read the head of a file. */
static inline void readHead(u16 *dst, u16 *src) {
    *dst = *src;
}

#define forget(code) \
    case code: \
        k->v1 = 0; \
        k->v2 = 0; \
        break;
#define forgetThis(code) \
    case code: \
        if ((Resource *)(k->v1 | (k->v2 << 16)) == r) { \
            k->v1 = 0; \
            k->v2 = 0; \
        } \
        break;
#define forEverybody(what) \
    for (i = 0; (c = lookupCaster(i)) != 0; i++) { \
        what; \
    } \
    for (i = 0; (c = lookupTarget(i)) != 0; i++) { \
        what; \
    }

/* Take a resource out of the list and stop everything that still uses it. */
void resourceUnuse(Resource *r) {
    Resource *res, *prev, *other;
    BattleChar *c;
    CommandHead commandHead, b;
    s32 i;

    prev = 0;
    for (res = gResources; res != 0; prev = res, res = res->next) {
        if (res == r) {
            switch (typeOf(r)) {
            case RES_SOUNDS:
                soundStop((s32)resourceData(r), 0);
                break;
            case RES_MOTIONS:
                forEverybody(actorClearMoreMotions(c->actor))
                break;
            case RES_ACTOR_SCRIPTS:
                if (gKeepScripts == 0) {
                    forEverybody(scriptClearMore(c->actor))
                }
                break;
            case RES_CAMERA:
                cameraScriptEnd(r);
                break;
            case RES_SCRIPT:
                timelineEnd(r);
                break;
            case RES_PATH:
                pathFree(r);
                break;
            case RES_GENERATOR:
                genKill(r);
                genSetOff(resourceData(r), 1);
                if ((u32)((ParticleGen *)resourceData(r))->script > 0x80200000) {
                    /* made with the tools: the commands are pieces of memory */
                    ParticleCommand *k = (ParticleCommand *)((GenResource *)r)->gen.script;

                    while (k) {
                        func_80336EEC(k);
                        nextCommand(k, k->)
                    }
                } else if (gProgramKind == 0) {
                    /* the field uses the file again: forget the addresses that particleMake has written */
                    ParticleCommand *k = (ParticleCommand *)((ParticleGen *)resourceData(r))->script;

                    while (k) {
                        readHead((u16 *)&commandHead, (u16 *)k);
                        if (commandHead.code == 0) {
                            break;
                        }
                        switch (commandHead.code) {
                        case PTC_LMIME:
                            k->v3 = 0;
                            k->v4 = 0;
                            break;
                        forget(PTC_GRA_RESOURCE)
                        forget(PTC_REF_MATRIX)
                        forget(PTC_REBORN)
                        forget(PTC_MOVE_SYNC)
                        forget(PTC_GPATHLINE)
                        forget(PTC_PPATHLINE)
                        forget(PTC_BORN_SYNC)
                        forget(PTC_EXTEND_DRAW)
                        }
                        nextCommand(k, commandHead.)
                    }
                }
                if (gProgramKind == 0) {
                    /* and the others forget this one */
                    particlesForgetGen(r);
                    other = 0;
                    while ((other = resourceFindNext(other, RES_GENERATOR, 0)) != 0) {
                        ParticleCommand *k;

                        if (ownerOf(other) == ownerOf(r)) {
                            continue;
                        }
                        k = (ParticleCommand *)((ParticleGen *)resourceData(other))->script;
                        while (k) {
                            readHead((u16 *)&b, (u16 *)k);
                            if (b.code == 0) {
                                break;
                            }
                            switch (b.code) {
                            forgetThis(PTC_REBORN)
                            forgetThis(PTC_MOVE_SYNC)
                            forgetThis(PTC_BORN_SYNC)
                            }
                            nextCommand(k, b.)
                        }
                    }
                }
                ((GenResource *)r)->gen.script = 0;
                break;
            }
            if (prev) {
                prev->next = res->next;
            } else {
                gResources = res->next;
            }
            break;
        }
    }
    if (res == 0) {
        errorPrint("unlinkResouce\n");
    } else {
        r->flags &= 0x7FFFFFFF;
        r->flags &= ~0x3F00;
    }
}

/* The type for the tools' copy of a resource. */
static inline s32 copyType(u8 type) {
    switch (type) {
    case RES_SHAPE:
        return 0x23;
    case RES_FILE:
        return 0x22;
    case RES_GROUND_DATA:
        return 0x21;
    case RES_MOTIONS:
        return 0x1B;
    case RES_ACTOR_SCRIPTS:
        return 0x1C;
    case RES_MODEL_DATA:
        return 0x1D;
    case RES_ACTOR_DATA:
        return 0x1E;
    case RES_SOUNDS:
        return 0x1F;
    case RES_WAVE:
        return 0x20;
    default:
        return 0;
    }
}

/* Put a resource in the list; it belongs to file, if it has no owner yet. */
static inline void link(Resource *res, ResourceFile *file) {
    res->next = gResources;
    gResources = res;
    if (ownerOf(res) == 0) {
        if (file) {
            res->flags = (res->flags & ~0x3F00) | (idOf((Resource *)file) << 8);
        } else {
            res->flags = res->flags & ~0x3F00;
        }
    }
}

/* Put a resource in the list with the owner in flags. */
static inline void linkAs(Resource *res, u32 flags) {
    Resource *first = gResources;

    gResources = res;
    res->next = first;
    res->flags = (res->flags & ~0x3F00) | (flags & 0x3F00);
}

/* It is loaded: give it to the part of the program that needs it. */
void resourceUse(Resource *r) {
    if ((s32)r->flags < 0) {
        return;
    }
    resourceMarkUsed(r);
    if (gDevMachine) {
        switch (typeOf(r)) {
        case RES_FILE:
        case RES_MODEL_DATA:
        case RES_SHAPE:
        case RES_WAVE:
        case RES_ACTOR_DATA:
        case RES_GROUND_DATA:
        case RES_SOUNDS:
        case RES_MOTIONS:
        case RES_ACTOR_SCRIPTS:
            if (!((r->flags >> 7) & 1)) {
                Resource *copy;

                copy = toolsAlloc(sizeOf(r));
                memcpy(copy, r, sizeOf(r));
                copy->flags = copyType(r->flags & 0x3F) | (copy->flags & ~0x3F);
                linkAs(copy, r->flags);
            }
            break;
        }
    }
    switch (typeOf(r)) {
    case RES_NULL:
    case RES_SE:
    case RES_CTD:
    case RES_GROUND_DATA:
        break;
    case RES_FILE: {
        s32 i, count;
        s32 *offset;
        ResourceFile *file;
        Resource *res;

        file = resourceData(r);
        offset = file->offsets;
        i = 0;
        ((Resource *)file)->flags = (((Resource *)file)->flags & ~0x3F) | ownerOf(r);
        count = file->count;
        for (; i != count; i++) {
            res = (Resource *)(*offset++ + (s32)file);
            res->flags |= 0x40;
            link(res, file);
        }
        fileUseAll((Resource *)file);
        break;
    }
    case RES_ACTOR_SCRIPTS: {
        s32 i;
        void *scripts;
        BattleChar *c;

        if (gKeepScripts == 0) {
            scripts = resourceData(r);
            forEverybody(scriptSetMore(c->actor, scripts))
        }
        break;
    }
    case RES_MOTIONS: {
        s32 i, k;
        void *motions, *own;
        Actor *actor;
        BattleChar *c;

        motions = resourceData(r);
        if ((r->name & 0xFFFFFF) != 0x636574) {    /* "tec" */
            forEverybody(actorSetMoreMotions(c->actor, motions))
        } else {
            for (k = 0; k < 6; k++) {
                if (r->name == gTechNames[k]) {
                    for (i = 0; (c = lookupCaster(i)) != 0; i++) {
                        if (c->partner == k) {
                            actor = c->actor;
                            own = resourceData(r);
                            actor->motions = own;
                            actorSetMoreMotions(actor, own);
                        }
                    }
                }
            }
        }
        break;
    }
    case RES_PATH:
        if (gDevMachine) {
            func_8031E298(resourceData(r));
        } else {
            pathFromFile(resourceData(r));
        }
        break;
    case RES_SCRIPT:
        if (gDevMachine) {
            func_803207E8(resourceData(r));
        } else {
            timelineInit(resourceData(r));
        }
        break;
    case RES_BACK_COLOR: {
        u8 *color;

        color = resourceData(r);
        backColorSet(color[0], color[1], color[2]);
        break;
    }
    case RES_CAMERA:
        if (gDevMachine) {
            func_80340544(resourceData(r));
        } else {
            cameraFromFile(resourceData(r));
        }
        break;
    case RES_GENERATOR:
        if (gDevMachine) {
            func_8033362C(resourceData(r));
        } else {
            genFromFile(resourceData(r));
        }
        break;
    case RES_SHAPE:
    case 0x15:
        shapesRelocate(resourceData(r));
        break;
    case RES_TIM:
        timLoad(resourceData(r));
        break;
    case RES_WAVE:
        instrumentsLoad(resourceData(r), 1);
        break;
    case RES_LTD:
        imagesLoad(resourceData(r), 0, 0, 0, 0, 0, 0);
        break;
    case RES_MODEL_DATA:
        modelFileToPointers(resourceData(r));
        break;
    case RES_ACTOR_DATA:
        actorFileToPointers(resourceData(r));
        break;
    default:
        if (gResourceOtherFunc) {
            gResourceOtherFunc(r);
        }
        break;
    }
}

/* Make what can be drawn: actors and models from their data. For a file: from everything in it.
 * The name of an actor says where its picture is: two hexadecimal digits for the line of the palettes, then one
 * for the page and one for x (in 64 pixels). */
void resourceMake(Resource *r) {
    s32 i, n;
    ResourceFile *file;
    Actor *actor;
    s32 *offset;

    switch ((s32)typeOf(r)) {
    case RES_ACTOR_DATA: {
        VECTOR pos;
        Resource *made;
        s32 x, y, clutX, clutY;
        u32 name, digitCode, digit;
        s32 t;

        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        name = r->name;
        if (name == NAME_ACT0) {
            clutY = 0x100;
            y = 0xEE;
            x = 0x1C0;
            clutX = 0x100;
        } else {
            digitCode = name & 0xFF;
            digit = digitCode - '0';
            if (digit < 10) {
                y = digit << 4;
            }
            if (digitCode - 'a' < 6) {
                y = (digitCode - ('a' - 10)) << 4;
            }
            digitCode = (name >> 8) & 0xFF;
            if (digitCode - '0' < 10) {
                t = y - '0';
                y = t + digitCode;
            }
            if (digitCode - 'a' < 6) {
                t = y - ('a' - 10);
                y = t + digitCode;
            }
            digitCode = name >> 24;
            digit = digitCode - '0';
            if (digit < 10) {
                x = digit << 6;
            }
            if (digitCode - 'a' < 6) {
                x = (digitCode - ('a' - 10)) << 6;
            }
            digit = (name >> 16) & 0xFF;
            digitCode = digit - '0';
            if (digitCode < 10) {
                clutX = (digitCode & 1) << 8;
            }
            if (digit - 'a' < 6) {
                clutX = ((digit - ('a' - 10)) & 1) << 8;
            }
            if (digitCode < 10) {
                clutY = (digitCode & 8) << 5;
            }
            if (digit - 'a' < 6) {
                clutY = ((digit - ('a' - 10)) & 8) << 5;
            }
        }
        actor = actorCreate(resourceData(r), gActorsFromTop);
        actorSetPos(actor, &pos);
        actorSetTexture(actor, 1, 0, (s16)x, (s16)clutX);
        actorSetClut(actor, (s16)clutY, (s16)y);
        actorClearFlags(actor, ACTOR_SHADOW);
        actorStartMotion(actor, 0, 0);
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        actorStartMotion(actor, 0, 1);
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        made = resourceWrap(RES_ACTOR, r->name, actor);
        made->flags = (made->flags & ~0x3F00) | (r->flags & 0x3F00);
        if (r->name == NAME_ACT0) {
            gActorMadeLast = actor;
            otherCasterSet(actor, 0);
        }
        break;
    }
    case RES_FILE: {
        Resource *res;

        file = resourceData(r);
        offset = file->offsets;
        i = 0;
        ((Resource *)file)->flags = (((Resource *)file)->flags & ~0x3F) | ownerOf(r);
        n = ((Resource *)file)->flags >> 6;
        n &= 0xFF;
        if (n != 0) {
            while (1) {
                res = (Resource *)(*offset++ + (s32)file);
                switch ((s32)typeOf(res)) {
                case RES_MODEL_DATA:
                case RES_ACTOR_DATA:
                case RES_GROUND_DATA:
                    resourceMake(res);
                    break;
                }
                i++;
                if (i == n) {
                    break;
                }
            }
        }
        break;
    }
    case RES_MODEL_DATA: {
        SVECTOR max, min;
        VECTOR pos;    /* not used */
        Resource *made;
        BoxModel *model, *boxModel;
        SVECTOR *verts;

        boxModel = (BoxModel *)modelCreate(resourceData(r), 0, gActorsFromTop);
        made = resourceWrap(RES_MODEL, r->name, boxModel);
        model = boxModel;
        made->flags = (made->flags & ~0x3F00) | (r->flags & 0x3F00);
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        verts = model->m.verts;
        pointsBox(verts, model->m.nverts, &model->middle, &max, &min);
        model->box[0].vx = max.vx;
        model->box[0].vy = 0;
        model->box[0].vz = 0;
        model->box[1].vx = min.vx;
        model->box[1].vy = 0;
        model->box[1].vz = 0;
        model->box[2].vx = 0;
        model->box[2].vy = 0;
        model->box[2].vz = max.vz;
        model->box[3].vx = 0;
        model->box[3].vy = 0;
        model->box[3].vz = min.vz;
        model->box[4].vx = 0;
        model->box[4].vy = min.vy;
        model->box[4].vz = 0;
        break;
    }
    }
    r->flags |= 0x80000000;
}

/* The size of a TIM picture, with its palette if it has one. */
static inline s32 timSize(TimHeader *tim) {
    if (tim->flags & 8) {    /* with a palette */
        return ((TimHeader *)((s32)tim + tim->size))->size + tim->size + 8;
    }
    return tim->size + 8;
}

/* What is at the end of a file and has gone to the video or sound memory is not needed any more: give its memory
 * back. A ground is made from its data first. */
void fileDropUsedData(ResourceFile *file) {
    Resource *first = 0;
    Resource *ground = 0;
    Resource *res, *copy, *old;
    TimHeader *tim;
    u8 type;
    s32 i, n, size;
    Resource *made;
    Model *model;
    s32 *offset;

    n = file->count;
    offset = &file->offsets[n - 1];
    for (i = n; i != 0; i--) {
        res = (Resource *)(*offset-- + (s32)file);
        if (bits(res).type == RES_GROUND_DATA) {
            ground = memAlloc(bits(res).size * 4 + sizeof(Resource), 1, 1);
            memcpy(ground, res, bits(res).size * 4 + sizeof(Resource));
        }
        if (bits(res).type == RES_TIM || bits(res).type == RES_GROUND_DATA || bits(res).type == RES_WAVE) {
            resourceUnuse(res);
            first = res;
            if (gDevMachine != 0 && (type = bits(first).type) == RES_TIM) {
                tim = resourceData(first);
                size = timSize(tim) + sizeof(Resource);
                copy = toolsAlloc(size);
                memcpy(copy, res, size);
                old = gResources;
                gResources = copy;
                copy->next = old;
                if (bits(copy).owner == 0) {
                    if (file != 0) {
                        bits(copy).owner = file->id;
                    } else {
                        bits(copy).owner = 0;
                    }
                }
            }
        } else {
            n = i;
            break;
        }
    }
    file->count = n;
    if (first != 0) {
        memShrink(file, (s32)first - (s32)file);
    }
    if (ground != 0) {
        modelFileToPointers(resourceData(ground));
        model = modelCreate(resourceData(ground), 0, 1);
        made = resourceWrap(RES_GROUND, ground->name, groundMake(model, 0));
        bits(made).owner = file->id;
        modelFree(model);
        memFree(ground);
    }
}

/* Put a file into the list, give it the first free number, and put what is in it into the list of resources. */
void fileOpen(Resource *r) {
#define file ((ResourceFile *)r)
    ResourceFile *each;
    Resource *res;
    s32 i, n;
    s32 *offset;
    s32 id = 1;

    file->next = gResourceFiles;
    gResourceFiles = file;
    if (file->id == 0) {
    again:
        for (each = gResourceFiles; each != 0; each = each->next) {
            if (id == each->id) {
                id++;
                goto again;
            }
        }
        file->id = id;
    }
    offset = file->offsets;
    n = file->count;
    for (i = 0; i != n; i++) {
        res = (Resource *)(*offset++ + (s32)file);
        bits(res).ready = 0;
        res->next = gResources;
        gResources = res;
        if (bits(res).owner == 0) {
            if (file != 0) {
                bits(res).owner = file->id;
            } else {
                bits(res).owner = 0;
            }
        }
    }
#undef file
}

/* Close a file and drop everything that was loaded or made from it. */
void fileClose(Resource *r) {
#define file ((ResourceFile *)r)
    ResourceFile *each, *prev;
    Resource *res;
    s32 *offset;
    s32 i, n;

    prev = 0;
    each = gResourceFiles;
    while (each != 0) {
        if (each == file) {
            if (prev != 0) {
                prev->next = file->next;
            } else {
                gResourceFiles = file->next;
            }
            break;
        }
        prev = each;
        each = prev->next;
    }
    if (each == 0) {
        errorPrint("closeresource\n");
        return;
    }
    n = file->count;
    offset = file->offsets;
    for (i = 0; i != n; i++) {
        resourceUnuse((Resource *)(*offset++ + (s32)file));
    }
again:
    for (res = gResources; res != 0; res = res->next) {
        if (bits(res).owner == file->id) {
            if (bits(res).pointer) {
                switch (bits(res).type) {
                case RES_MODEL:
                    modelFree(resourceData(res));
                    break;
                case RES_GROUND:
                    groundFree(resourceData(res));
                    break;
                case RES_ACTOR:
                    actorFree(resourceData(res));
                    if (res->name == NAME_ACT0) {
                        gActorMadeLast = 0;
                    }
                    break;
                }
                resourceUnwrap(res);
            } else {
                resourceUnuse(res);
                if (!bits(res).inFile) {
                    if ((u32)res > 0x80200000) {
                        func_80336EEC(res);
                    } else {
                        memFree(res);
                    }
                }
            }
            goto again;
        }
    }
    file->id = 0;
#undef file
}

/* As copyType. */
s32 resourceCopyType(u8 type) {
    switch (type) {
    case RES_SHAPE:
        return 0x23;
    case RES_FILE:
        return 0x22;
    case RES_GROUND_DATA:
        return 0x21;
    case RES_MOTIONS:
        return 0x1B;
    case RES_ACTOR_SCRIPTS:
        return 0x1C;
    case RES_MODEL_DATA:
        return 0x1D;
    case RES_ACTOR_DATA:
        return 0x1E;
    case RES_SOUNDS:
        return 0x1F;
    case RES_WAVE:
        return 0x20;
    }
    return 0;
}

/* Give it another name. */
void resourceSetName(Resource *res, u32 name) {
    res->name = name;
}

/* Put it into the list, as one of the file. */
void resourceAdd(Resource *res, Resource *file) {
    Resource *first = gResources;
    u32 flags = res->flags;

    gResources = res;
    res->next = first;
    if (((flags >> 8) & 0x3F) == 0) {
        if (file != 0) {
            res->flags = (flags & ~0x3F00) | (idOf(file) << 8);
        } else {
            res->flags = flags & ~0x3F00;
        }
    }
}

/* Find a resource by type and name; name 0: any. */
Resource *resourceFind(u32 type, u32 name) {
    Resource *r;

    for (r = gResources; r != 0; r = r->next) {
        if (typeOf(r) == type && (name == 0 || r->name == name)) {
            return r;
        }
    }
    return 0;
}

/* Its data. */
void *resourceData(Resource *res) {
    if (!(*(u8 *)&res->flags >> 7)) {
        return res + 1;
    }
    return *(void **)(res + 1);
}

/* Start values for a new one. */
void resourceInit(Resource *res) {
    res->name = '0';
    bits(res).size = 3;
    bits(res).type = RES_BIN;
    bits(res).inFile = 0;
    bits(res).pointer = 0;
}

/* As soon as nothing is being sent to the video memory. */
void fileDropAfterDraw(Resource *file) {
    DrawSync(0);
    fileDropUsedData((ResourceFile *)file);
}

/* Give everything from the file to the parts of the program that need it. */
void fileUseAll(Resource *file) {
    Resource *res;

    for (res = gResources; res != 0; res = res->next) {
        if (ownerOf(res) == idOf(file)) {
            resourceUse(res);
        }
    }
}

/* The part of the program that needs it has it now: not a second time. */
void resourceMarkUsed(Resource *res) {
    res->flags |= 0x80000000;
}

/* Who gets the resources with a type that is not known here. */
void resourceSetOtherFunc(void (*func)(Resource *)) {
    gResourceOtherFunc = func;
}

/* The next one after prev; 0: the first. */
Resource *resourceFindNext(Resource *prev, u32 type, u32 name) {
    if (prev != 0) {
        prev = prev->next;
    } else {
        prev = gResources;
    }
    for (; prev != 0; prev = prev->next) {
        if (typeOf(prev) == type && (name == 0 || prev->name == name)) {
            return prev;
        }
    }
    return 0;
}

typedef struct {
    Resource r;
    void *data;
} PointerResource;

/* Make a resource for something that is in the memory already. */
Resource *resourceWrap(u32 type, u32 name, void *data) {
    PointerResource *resource = memAlloc(sizeof(PointerResource), gActorsFromTop, 1);
    u32 flags;

    memClear(resource, sizeof(PointerResource));
    resource->r.name = '0';
    bits(&resource->r).size = 3;
    bits(&resource->r).type = RES_BIN;
    bits(&resource->r).inFile = 0;
    bits(&resource->r).pointer = 0;
    resource->r.name = name;
    resource->data = data;
    bits(&resource->r).type = type;
    bits(&resource->r).pointer = 1;
    resource->r.next = gResources;
    gResources = &resource->r;
    flags = resource->r.flags;
    if (bits(&resource->r).owner == 0) {
        resource->r.flags = flags & ~0x3F00;
    }
    return &resource->r;
}

/* Free one that resourceWrap has made. */
void resourceUnwrap(Resource *res) {
    resourceUnuse(res);
    memFree(res);
}

/* resourceMake for everything from the file. */
void fileMakeAll(Resource *file) {
    Resource *res;

    for (res = gResources; res != 0; res = res->next) {
        if (ownerOf(res) == idOf(file)) {
            resourceMake(res);
        }
    }
}

/* Find one of a file. */
Resource *fileFindResource(u32 type, u32 name, u32 owner) {
    Resource *r;

    for (r = gResources; r != 0; r = r->next) {
        u32 flags = r->flags;

        /* bug: without a name the owner is not looked at */
        if ((flags & 0x3F) == type && (name == 0 || (r->name == name && ((flags >> 8) & 0x3F) == owner))) {
            return r;
        }
    }
    return 0;
}

/* The next one of a file after prev; 0: the first. */
Resource *fileFindNextResource(Resource *prev, u32 type, u32 name, u32 owner) {
    Resource *r;

    if (prev != 0) {
        r = prev->next;
    } else {
        r = gResources;
    }
    for (; r != 0; r = r->next) {
        u32 flags = r->flags;

        if (((flags >> 8) & 0x3F) == owner && (flags & 0x3F) == type && (name == 0 || r->name == name)) {
            return r;
        }
    }
    return 0;
}

/* Start with empty lists and the resources that are only a name. */
void resourcesInit(void) {
    s32 i;
    Resource *res = gNameResources;

    gResources = 0;
    gResourceFiles = 0;
    for (i = 0; i != 5; i++, res++) {
        memClear(res, sizeof(Resource));
        res->flags = (res->flags & ~0x3F) | RES_BUILTIN;
        switch (i) {
        case 0:
            res->name = 0x656E696C; /* "line" */
            break;
        case 1:
            res->name = 0x74616C66; /* "flat" */
            break;
        case 2:
            res->name = 0x306E7573; /* "sun0" */
            break;
        case 3:
            res->name = 0x7467696C; /* "ligt" */
            res->flags = (res->flags & ~0x3F) | RES_LIGHT;
            break;
        case 4:
            res->name = 0x6F726373; /* "scro" */
            break;
        }
        resourceAdd(res, 0);
    }
}

/* Put it into the list, as one of the file with this number. */
void resourceAddOwned(Resource *res, s32 owner) {
    Resource *first = gResources;

    gResources = res;
    res->next = first;
    bits(res).owner = owner;
}

/* As resourceWrap, in memory that is there already. */
void resourceWrapIn(Resource *res, u32 type, u32 name, void *data) {
    memClear(res, sizeof(PointerResource));
    ((PointerResource *)res)->data = data;
    bits(res).size = 3;
    bits(res).type = RES_BIN;
    bits(res).inFile = 0;
    bits(res).pointer = 0;
    res->name = '0';
    bits(res).type = type;
    bits(res).pointer = 1;
    res->name = name;
    res->next = gResources;
    gResources = res;
    if (bits(res).owner == 0) {
        bits(res).owner = 0;
    }
}

/* Draw picture n, from 1 on, of a shape file. blend: 0: none, else 1 + the way to do it. */
void shapeDraw(s16 x, s16 y, void *file, s32 n, void *ot, s32 blend, s32 color) {
#define shapes ((ShapeFile *)file)
    s32 i, count, abr;
    u32 size, uv;
    Shape *shape;
    ShapePart *part;

    abr = (blend - 1) & 3;
    if (shapes->count >= n) {
        n--;
        if (n != -1) {
            i = 0;
            shape = (Shape *)(shapes->offsets[n] + (s32)shapes);
            count = shape->count;
            part = shape->parts;
            if (1) { /* FAKE */
                for (; i != count; i++, part++) {
                    if ((part->tpage >> 11) & 1) {
                        SPRT *sprite = (SPRT *)gPacket;

                        gPacket += sizeof(SPRT);
                        *(s32 *)&sprite->r0 = color;
                        setlen(sprite, 4);
                        sprite->code = 0x64;
                        if (blend) {
                            sprite->code = 0x66;
                        }
                        sprite->x0 = x + part->x;
                        sprite->y0 = y + part->y;
                        sprite->w = part->w;
                        sprite->h = part->h;
                        sprite->u0 = part->u;
                        sprite->v0 = part->v;
                        sprite->clut = part->clut;
                        AddPrim(ot, sprite);
                        if ((part->tpage >> 11) & 1) {
                            DR_TPAGE *tpage = (DR_TPAGE *)gPacket;

                            gPacket += sizeof(DR_TPAGE);
                            SetDrawTPage(tpage, 0, 0, (part->tpage & 0xFF) | (abr << 5));
                            AddPrim(ot, tpage);
                        }
                    } else {
                        POLY_FT4 *poly = (POLY_FT4 *)gPacket;

                        gPacket += sizeof(POLY_FT4);
                        *(s32 *)&poly->r0 = color;
                        *(u32 *)&poly->u0 = *(u32 *)&part->u;
                        size = *(u32 *)&part->w;
                        uv = *(u16 *)&part->u;
                        size &= 0xFFFF00FF;
                        size |= abr << 21;
                        uv += size;
                        *(u32 *)&poly->u1 = uv;
                        poly->u2 = part->u;
                        poly->v2 = part->v + part->h;
                        poly->u3 = part->u + part->w;
                        poly->v3 = part->v + part->h;
                        setlen(poly, 9);
                        poly->code = 0x2C;
                        if (blend) {
                            poly->code = 0x2E;
                        }
                        if ((part->tpage >> 9) & 1) {
                            poly->x1 = poly->x3 = x + part->x;
                            poly->x0 = poly->x2 = x + part->x + part->w;
                            poly->u1--;
                            poly->u3--;
                            poly->u0--;
                            poly->u2--;
                        } else {
                            poly->x0 = poly->x2 = x + part->x;
                            poly->x1 = poly->x3 = x + part->x + part->w;
                        }
                        if ((part->tpage >> 10) & 1) {
                            poly->y2 = poly->y3 = y + part->y;
                            poly->y0 = poly->y1 = y + part->y + part->h;
                            poly->v2--;
                            poly->v3--;
                            poly->v0--;
                            poly->v1--;
                        } else {
                            poly->y0 = poly->y1 = y + part->y;
                            poly->y2 = poly->y3 = y + part->y + part->h;
                        }
                        AddPrim(ot, poly);
                    }
                }
            }
        }
    }
#undef shapes
}

/* The same for a resource. */
void shapeDrawResource(s16 x, s16 y, Resource *font, s32 n, void *ot, s32 blend, s32 color) {
    shapeDraw(x, y, resourceData(font), n, ot, blend, color);
}

/* Address of picture n. */
s32 shapeGet(Resource *font, s32 n) {
    ShapeFile *shapes = resourceData(font);

    if (n <= shapes->count) {
        n--;
        if (n != -1) {
            return shapes->offsets[n] + (s32)shapes;
        }
    }
}

/* FAKE: a ShapePart from its third field to the second of the next one; only this gives the right code. */
typedef struct {
    u8 u, v;
    u16 clut;
    u8 w, h;
    u16 tpage;
    s16 nextX, nextY;
} MovedPart;

/* Move the parts of all pictures to where the texture is, once. */
void shapesRelocate(ShapeFile *shapes) {
    s32 i;
    s32 j;
    s32 x;
    Shape *shape;
    MovedPart *part;

    if (shapes->count & 0x8000) {
        shapes->count &= 0x7FFF;
        for (i = 0; i != shapes->count; i++) {
            shape = (Shape *)(shapes->offsets[i] + (s32)shapes);
            for (j = 0; j != shape->count; j++) {
                part = (MovedPart *)&shape->parts[0].u;
                if ((part[j].tpage >> 7) & 3) {
                    x = (shapes->x & 0x3F) * 2;
                } else {
                    x = (shapes->x & 0x3F) * 4;
                }
                part[j].v += shapes->y;
                part[j].u += x;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game/resource", programPlace);

INCLUDE_ASM("asm/nonmatchings/game/resource", programRestart);

/* Use another stack. */
void stackSet(void *stack) {
    __asm__ volatile("addu $sp, %0, $zero\n\taddu $fp, $sp, $zero" : : "r"(stack));
}

/* Empties the instruction cache: it is as large as that, see instructionCacheClear. timLoadAt uses it as memory. */
void instructionCacheFill(void) {
    __asm__ volatile ("nop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop\nnop");
}

/* The library's printf: the game has emptied it, so that its messages go nowhere. */
void printfStub(void) {
}

INCLUDE_ASM("asm/nonmatchings/game/resource", particleTask);

INCLUDE_ASM("asm/nonmatchings/game/resource", tasksRun);

