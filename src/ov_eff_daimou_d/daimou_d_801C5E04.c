#include "effect.h"

extern s32 D_800A1258;
extern u8 D_801C686C[];
extern s32 D_801C689C;
extern s32 D_801C68A0;
extern s32 D_801C68A4;
extern s32 D_801C68A8;
extern BattleChar *D_801C68B4;
extern u16 D_801C68C0[];
extern s32 D_801C6ACC;
extern s32 D_801C6AD4;

void func_801C5EB4(EffectMsg *e);
void func_801C5FE8(void);
void func_801C6030(void);
void func_801C61B0(void);
void func_801C6204(SVECTOR *in, SVECTOR *out, CVECTOR *nrm);
void func_801C6288(Actor *obj, SVECTOR *out, CVECTOR *outn);
void func_801C67A4(s32 arg0, u8 *arg1, u8 *arg2);
void func_801C67D0(Actor *arg0, u32 *arg1);

/* Effect entry: mode 0/1/2 run hooks, 0x180 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x180 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C5FE8();
        break;
    case 0x180:
        func_801C5EB4(arg1);
        break;
    case 1:
        func_801C6030();
        break;
    case 2:
        func_801C61B0();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

/* Start: keep the arguments and make an all-white copy of the palette. */
void func_801C5EB4(EffectMsg *e) {
    RECT r;
    u16 *p;
    s32 i;
    u32 c;

    D_801C68A0 = 0x180;
    D_801C68A4 = 0;
    D_801C68A8 = e->h[2];
    D_801C6ACC = e->h[4];
    D_801C6AD4 = e->h[5];
    D_801C68B4 = func_8003099C(0);
    c = D_801C68B4->actor->clut;
    r.x = (c & 0x3F) << 4;
    r.y = c >> 6;
    r.w = 0x100;
    r.h = 1;
    StoreImage(&r, D_801C68C0);
    DrawSync(0);
    p = D_801C68C0;
    for (i = 0; i < 0x100; i++) {
        if (*p != 0) {
            *p = 0xFFFF;
        }
        p++;
    }
    r.x = 0x100;
    r.y = 0xEC;
    r.w = 0x100;
    r.h = 1;
    LoadImage(&r, D_801C68C0);
    DrawSync(0);
    r.y++;
    LoadImage(&r, D_801C68C0);
    DrawSync(0);
}

void func_801C5FE8(void) {
    BattleChar *p = func_8003099C(0);
    Actor *q = p->actor;
    D_801C68B4 = p;
    actorClearFlags(q, ACTOR_HIDDEN);
    func_80029C68(D_801C686C);
    func_8002E5B8();
}

void func_801C6030(void) {
    Actor *k;
    u16 t;
    s32 unused[2];

    D_801C689C += D_1F800010;
    D_801C68B4 = func_8003099C(0);
    k = D_801C68B4->actor;
    if (D_801C68A0 == 0x180) {
        D_801C68A4 += D_1F800010;
        if (D_801C68A4 > D_801C68A8) {
            D_801C68A0 = 0;
            actorClearFlags(k, ACTOR_TRANSLUCENT);
            k->pos.vy = 0;
        } else {
            k->pos.vy += D_801C6ACC * D_1F800010 << 12;
            actorClearFlags(k, ACTOR_HIDDEN);
            D_800A1258 = 0;
            D_800A1274 = D_8007ED6C;
            actorUpdateMotion(k);
            actorBoneMatrices(k);
            actorWorldMatrices(k);
            actorSetFlags(k, ACTOR_TRANSLUCENT);
            if (D_801C6AD4 == 0) {
                actorSetBlend(k, 1);
            }
            func_801C67D0(k, D_8007EE0C);
            if (D_801C6AD4 == 0) {
                actorSetBlend(k, 2);
                t = k->clut;
                k->clut = 0x3B10;
                func_801C67D0(k, D_8007EE0C);
                k->clut = t;
            }
            actorSetFlags(k, ACTOR_HIDDEN);
        }
    }
}

void func_801C61B0(void) {
    Actor *temp_s0;
    BattleChar *temp_v0;

    temp_v0 = func_8003099C(0);
    temp_s0 = temp_v0->actor;
    D_801C68B4 = temp_v0;
    actorStartMotion(temp_s0, 1, 1);
    temp_s0->loop = 1;
    func_80029C94(D_801C686C);
}

void func_801C6204(SVECTOR *in, SVECTOR *out, CVECTOR *nrm) {
    s32 nw;
    VECTOR unused;
    s32 d;

    unused.vx = unused.vy = unused.vz = 0;
    if (D_801C68A0 == 0x180) {
{
        nw = in->vy;
        d = nw;
}
        if (d >= -0xC7) {
            d += 0xC8;
            out->vx = in->vx + (d * (s8)nrm->r >> 8);
            out->vz = in->vz + (d * (s8)nrm->b >> 8);
            out->vy = 0;
        }
    }
}

#define gte_rtv0() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")

#define gte_rt() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")

#define gte_stsv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")

#define gte_SetRotMatrix(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")

/* Skin a model's vertices and normals: one-bone runs first, then two-bone weighted runs. */
void func_801C6288(Actor *obj, SVECTOR *out, CVECTOR *outn) {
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
                *outn = cv;
                gte_ldv0(v);
                gte_rt();
                v++;
                gte_stsv(out);
                func_801C6204(out, out, outn);
                out++;
                outn++;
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
                nrm++;
                nrm++;
                cv.r = (u16)sv.vx >> 5;
                cv.g = (u16)sv.vy >> 5;
                cv.b = (u16)sv.vz >> 5;
                *outn = cv;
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
                func_801C6204(out, out, outn);
                outn++;
                out++;
            } while (--num);
        }
    }
}

void func_801C67A4(s32 arg0, u8 *arg1, u8 *arg2) {
    u8 unused[4];

    arg1[0] = arg2[0];
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
}

void func_801C67D0(Actor *arg0, u32 *arg1) {
    actorGetBox(arg0, (SVECTOR *)((s32)arg0 + 0x1E4), (SVECTOR *)((s32)arg0 + 0x1EC));
    func_801C6288(arg0, D_800A123C, (CVECTOR *)D_800A1240);
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    actorDrawMeshes(arg0, arg1);
}
