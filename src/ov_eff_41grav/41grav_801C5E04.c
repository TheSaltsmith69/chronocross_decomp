#include "effect.h"

extern SVECTOR D_8006B214;
extern u8 D_801C6718[];
extern s32 D_801C6790;
extern s32 D_801C6794;
extern BattleChar *D_801C67A0;
extern VECTOR D_801C67AC;
extern s32 D_801C67BC;
extern VECTOR D_801C67CC;
extern SVECTOR D_801C67DC;

void func_801C5F10(EffectMsg *a0);
void func_801C5FF4(EffectMsg *arg0);
void func_801C6064();
void func_801C60A8();
void func_801C6150(void);
void func_801C61EC(void);
void func_801C6638(void);

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C6150();
        break;
    case 0x180:
        func_801C5F10(arg1);
        break;
    case 0x181:
        func_801C5FF4(arg1);
        break;
    case 0x182:
        func_801C6064(arg1);
        break;
    case 0x183:
        func_801C60A8(arg1);
        break;
    case 1:
        func_801C61EC();
        break;
    case 2:
        func_801C6638();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

void func_801C5F10(EffectMsg *a0) {
    s32 n = a0->h[4];
    BattleChar *p, *p2;
    Actor *q, *r;
    p = func_800309D0(0);
    q = p->actor;
    D_801C67A0 = p;
    p2 = func_8003099C(0);
    r = p2->actor;
    D_801C67A0 = p2;
    D_801C67AC.vx = q->pos.vx - r->pos.vx;
    D_801C67AC.vy = q->pos.vy - r->pos.vy;
    D_801C67AC.vz = q->pos.vz - r->pos.vz;
    D_801C67AC.vx = (D_801C67AC.vx * n) >> 12;
    D_801C67AC.vy = (D_801C67AC.vy * n) >> 12;
    D_801C67AC.vz = (D_801C67AC.vz * n) >> 12;
    D_801C6794 = 0x180;
    actorStartMotion(q, 5, 1);
}

void func_801C5FF4(EffectMsg *arg0) {
    Actor *temp_s0;
    BattleChar *temp_v0;

    temp_v0 = func_800309D0(0);
    temp_s0 = temp_v0->actor;
    D_801C67A0 = temp_v0;
    actorClearFlags(temp_s0, ACTOR_SHADOW);
    D_801C6794 = 0x181;
    D_801C67BC = (s32) arg0->h[4];
    actorStartMotion(temp_s0, 6, 0xA);
}

void func_801C6064() {
    BattleChar *p = func_800309D0(0);
    Actor *q;
    D_801C67A0 = p;
    q = p->actor;
    D_801C6794 = 0x182;
    actorStartMotion(q, 8, 0xA);
}

void func_801C60A8() {
    BattleChar *p = func_800309D0(0);
    Actor *q = p->actor;
    D_801C67A0 = p;
    actorClearFlags(q, ACTOR_HIDDEN);
    actorSetFlags(q, ACTOR_SHADOW);
    q->pos.vy = 0xFF000000;
    q->pos.vx = D_801C67CC.vx;
    D_801C67BC = 0x190;
    D_801C6794 = 0x183;
    q->pos.vz = D_801C67CC.vz;
    q->rot = D_801C67DC;
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66D4);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66DC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66E4);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66E8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66F8);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C66FC);

void func_801C6150(void) {
    BattleChar *p;
    Actor *q;
    D_801C6790 = 0;
    p = func_800309D0(0);
    D_801C67A0 = p;
    q = p->actor;
    D_801C67CC = q->pos;
    D_801C67DC = q->rot;
    func_80029C68(D_801C6718);
    func_8002E5B8();
}

void func_801C61EC(void) {
    BattleChar *p = func_800309D0(0);
    s32 t = D_801C6794;
    Actor *q;
    Resource *n;
    void *d;

    D_801C67A0 = p;
    q = p->actor;
    t -= 0x180;
    switch (t + 0x180) {
    case 0x180:
        q->pos.vx += D_801C67AC.vx * D_1F800010;
        q->pos.vy += D_801C67AC.vy * D_1F800010;
        q->pos.vz += D_801C67AC.vz * D_1F800010;
        break;
    case 0x181:
        D_801C67AC.vx = ((D_8006B214.vx << 12) - q->pos.vx) >> 12;
        D_801C67AC.vy = ((D_8006B214.vy << 12) - q->pos.vy) >> 12;
        D_801C67AC.vz = ((D_8006B214.vz << 12) - q->pos.vz) >> 12;
        VectorNormal(&D_801C67AC, &D_801C67AC);
        D_801C67AC.vx *= D_801C67BC;
        D_801C67AC.vy *= D_801C67BC;
        D_801C67AC.vz *= D_801C67BC;
        q->pos.vx += D_801C67AC.vx * D_1F800010;
        q->pos.vy += D_801C67AC.vy * D_1F800010;
        q->pos.vz += D_801C67AC.vz * D_1F800010;
        q->rot.vx += D_1F800010 * 10;
        q->rot.vy += D_1F800010 * 30;
        q->rot.vz += D_1F800010 * 40;
        break;
    case 0x182:
        D_801C67AC.vx = ((D_8006B214.vx << 12) - q->pos.vx) >> 12;
        D_801C67AC.vy = ((D_8006B214.vy << 12) - q->pos.vy) >> 12;
        D_801C67AC.vz = ((D_8006B214.vz << 12) - q->pos.vz) >> 12;
        VectorNormal(&D_801C67AC, &D_801C67AC);
        D_801C67AC.vx *= D_801C67BC;
        D_801C67AC.vy *= D_801C67BC;
        D_801C67AC.vz *= D_801C67BC;
        q->pos.vx += D_801C67AC.vx * D_1F800010;
        q->pos.vy += D_801C67AC.vy * D_1F800010;
        q->pos.vz += D_801C67AC.vz * D_1F800010;
        q->rot.vx += D_1F800010 * 50;
        q->rot.vy += D_1F800010 * 100;
        q->rot.vz += D_1F800010 * 140;
        if (q->pos.vy < -10000) {
            q->pos.vy = -10000;
        }
        break;
    case 0x183:
        q->pos.vx = D_801C67CC.vx;
        q->pos.vz = D_801C67CC.vz;
        q->pos.vy += (D_801C67BC * D_1F800010) << 12;
        D_801C67BC += 30;
        if (q->pos.vy > 0) {
            q->pos.vy = 0;
            D_801C6794 = 0x184;
            n = 0;
            while ((n = func_8004208C(n, 0x1A, 0x64616564)) != 0) {
                d = func_80041F6C(n);
            }
            scriptSetMore(q, d);
            scriptStart(q, 0x80, 7);
        }
        actorBoneMatrices(q);
        actorWorldMatrices(q);
        actorGetBox(q, &q->min, &q->max);
        break;
    case 0x184:
        break;
    }
}

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6718);

s32 D_801C6790 RODATA = 0;

void func_801C6638(void) { BattleChar *o = func_800309D0(0); Actor *p = o->actor; D_801C67A0 = o; *(VECTOR *)((u8 *)p + 0x84) = D_801C67CC; *(SVECTOR *)((u8 *)p + 0xA4) = D_801C67DC; actorClearFlags(p, ACTOR_HIDDEN); func_80029C94(D_801C6718); }

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C6794);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67A0);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67AC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67BC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67CC);

INCLUDE_RODATA("asm/ov_eff_41grav/nonmatchings/41grav_801C5E04", D_801C67DC);
