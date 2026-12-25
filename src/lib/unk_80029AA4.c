/* The developers' sprintf, and the scripts of the effects ("SchedulerTask"): each is a list of commands with times. */
#include "common.h"
#include "game.h"
#include "battle_effect.h"

#define NAME_LOOP 0x706F6F6C            /* a script with this name begins again at its end */
#define NAME_SADO 0x6F646173            /* a copy of a script */
#define COMMAND_LAST 0x21

/* A command; what it needs comes after it (EffectMsg). */
typedef struct {
    u32 code : 9;                       /* battle_effect.h */
    u32 size : 6;
    u32 jump : 1;                       /* after it is the address of the next one */
    s32 wait : 16;                      /* frames until the next one */
} ScriptCommand;
/* The same with halfwords. */
typedef struct {
    u16 code : 9;
    u16 size : 6;
    u16 jump : 1;
    u16 wait;
} ScriptHead;
/* RES_SCRIPT */
typedef struct {
    s32 flags;                          /* 1: once more for each target */
    u16 h4, h6;
    s32 w8, wC;
    ScriptHead *commands;               /* 0 in a file: they are here: */
    ScriptHead list[1];
} Script;
typedef struct {
    Resource *next;
    u32 name;
    ResourceFlags flags;
    Script *data;
    Script script;
} ScriptResource;

extern u32 D_8006AEB0[];                /* 10, 100, 1000, ... */
extern char D_8006AED4[];               /* the digits */
extern SchedulerTask *D_8006AEE4;       /* all scripts that run */
extern s16 D_8006B476;                  /* how many calls use the big stack */
extern u8 D_8006B47C;                   /* a frame takes at least so many vertical blanks */
extern u8 D_8006B238;                   /* the files of an attack are in memory */
extern s32 D_8007EC1C;                  /* color of the text of func_8002FE30 */
extern SchedulerTask *D_8007E9E0;       /* the script that was started last */
extern Controller D_8007E9E8[];
extern u8 D_80043A20[];                 /* top of the big stack */
/* Of the developers' tools, not on the disc. */
extern s32 D_80347F34;
extern void *D_803DEFD0;                /* the script in their editor */
void func_80321164(s32 time);

u32 strlen(const char *s);
s32 atoi(char *s);
s32 func_8001AAB8(void);                /* the music is loaded */
void func_8002BB1C(Controller *, s32 small, s32 big);   /* rumble */
DVECTOR func_80030784(void);            /* where func_8002FE30 writes, ... */
void func_800307AC(DVECTOR pos);        /* ... set it */
Resource *func_8003A1F8(Resource *gen, s32 owner);     /* copy a generator */
void func_8003F9AC(void);
SchedulerTask *func_8002A13C(Script *script, s32 name);
void func_8002A200(Script *script, s32 name);
void func_8002A270(SchedulerTask *t);
void func_8002A284(SchedulerTask *t);
void func_8002A300(SchedulerTask *t);

/* A number as text: digits[0]: how many characters, then these. max: digits it can have, less 1; zeros: also those in front;
 * base: the character for 0. */
static inline void num2str(s32 val, u8 *digits, s32 max, u8 zeros, s32 base) {
    u32 *tbl;
    u32 *q;
    u8 *p;
    s32 len;
    u8 d;

    len = 0;
    p = digits + 1;
    if (val < 0) {
        len = 1;
        *p++ = '-';
        val = val - val * 2; /* FAKE: -val; one more use decides the registers */
        max--;
    }
    tbl = D_8006AEB0;
    q = &tbl[max];
    while (val = (u32)val % *q, max > 0) {
        q--;
        d = (u32)val / *q;
        max--;
        if (d) {
            zeros = 1;
        }
        if (zeros) {
            *p++ = d + base;
            len++;
        }
    }
    *p = val + base;
    digits[0] = len + 1;
}
/* sprintf with: %d %x (with a width, and 0 in front), %s, %b (TRUE!, FALSE), %B (ON!, OFF), %c (color of the text). */
void func_80029684(char *out, ...) {
    char num[0x40];
    char buf[0x40];
    s32 *ap = (s32 *)&out + 1;
    char *f, *o = out;
    u8 zero, c, width;
    char ch;
    u32 v;
    char *q;

    ap++;
    f = (char *)ap[-1];

    while (*f != 0) {
        if (*f == '%') {
            zero = 0;
            f++;
            q = num;
            if (*f == '0') {
                zero = 1;
                f++;
            }
            ch = *f;
            while ((u32)(ch - '0') < 10) {
                f++;
                *q = ch;
                ch = *f;
                q++;
            }
            c = *f;
            *q = 0;
            width = atoi(num);
            strcpy(buf, "");
            f++;
            switch (c) {
            case 'C':
            case 'c':
                ap++;
                v = ap[-1];
                D_8007EC1C = v;
                break;
            case 'B':
                ap++;
                v = ap[-1];
                if (v) {
                    strcpy(buf, "ON!");
                } else {
                    strcpy(buf, "OFF");
                }
                break;
            case 'b':
                ap++;
                v = ap[-1];
                if (v) {
                    strcpy(buf, "TRUE!");
                } else {
                    strcpy(buf, "FALSE");
                }
                break;
            case 'S':
            case 's':
                ap++;
                strcpy(buf, (char *)ap[-1]);
                break;
            case 'X':
            case 'x': {
                s32 n, i;
                char *p;
                ap++;
                v = ap[-1];
                n = 0;
                p = buf;
                for (i = 0; i != 8; i++) {
                    if (v >> 28) {
                        goto nz;
                    }
                    v <<= 4;
                }
                n++;
                p[0] = '0';
                p[1] = 0;
                goto done;
nz:
                for (; i != 8; i++) {
                    n++;
                    *p++ = D_8006AED4[v >> 28];
                    v <<= 4;
                }
                *p = 0;
done:
                num[0] = 0;
                p = num;
                for (; n < width; n++) {
                    if (zero) {
                        *p++ = '0';
                    } else {
                        *p++ = ' ';
                    }
                }
                *p = 0;
                strcat(num, buf);
                strcpy(buf, num);
                break;
            }
            case 'D':
            case 'd': {
                s32 i, k;
                char *p, *w;
                ap++;
                num2str(ap[-1], num, 8, 0, '0');
                p = num + 1;
                w = buf;
                i = num[0];
                for (; i < width; i++) {
                    if (zero) {
                        *w++ = '0';
                    } else {
                        s32 t = ' ';
                        *w++ = t;
                    }
                }
                for (k = 0; k != num[0]; k++) {
                    *w++ = *p++;
                }
                *w = 0;
                break;
            }
            default:
                strcpy(num, buf);
                break;
            }
            *o = 0;
            strcat(o, buf);
            o += strlen(buf);
        } else {
            *o = *f;
            f++;
            o++;
        }
    }
    *o = 0;
}

/* The same for the rest of the game. */
void func_80029AA4(s32 val, u8 *digits, s32 max, u8 zeros, s32 base) {
    u32 *tbl;
    u32 *q;
    u8 *p;
    s32 len;
    u8 d;

    len = 0;
    p = digits + 1;
    if (val < 0) {
        len = 1;
        digits[1] = '-';
        p = digits + 2;
        val = -val;
        max--;
    }
    tbl = D_8006AEB0;
    q = &tbl[max];
    while (val = (u32)val % *q, max > 0) {
        q--;
        d = (u32)val / *q;
        max--;
        if (d) {
            zeros = 1;
        }
        if (zeros) {
            *p++ = d + base;
            len++;
        }
    }
    *p = val + base;
    digits[0] = len + 1;
}

/* Was a sprintf; only itoa calls it, which does nothing because of that. */
void func_80029B48(void) {
}

/* The next four and those that begin inside them (func_80029C68, func_80029D44, ...) are gates to the developers' tools: with
 * D_8006B3F4 set they jump to 0x8031A7C8 and above, which only a development machine with more memory has. In the game they
 * return at once, or (func_80029B50, func_80029D9C, func_80029DD8) stop with an error. */
INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_80029B50);

INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_80029C3C);

/* Stop with an error. */
INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_80029D9C);

/* Print an error, stop. */
INCLUDE_ASM("asm/nonmatchings/lib/unk_80029AA4", func_80029DD8);

/* End all scripts. */
void func_80029F04(void) {
    SchedulerTask *t = D_8006AEE4;

    while (t != NULL) {
        func_8002A284(t);
        func_80033F20(t);
        t = D_8006AEE4;
    }
}

/* End this script (with its copies), or all but those with the name "loop", and what they do to the picture. */
void func_80029F58(Resource *script) {
    SchedulerTask *t;

    if (script == NULL) {
        func_8003F9AC();
        D_8006B454 = 0;
        D_8006B47B = 0;
        D_8006B47C = 0;
        D_8006B238 = 0;
    }
restart:
    for (t = D_8006AEE4; t != NULL; t = t->next) {
        if (script == NULL) {
            if (script->name == NAME_LOOP) { /* bug: t->name is meant; this reads from address 4, so "loop" ends as well */
                continue;
            }
        } else if (func_80041F6C(script) != t->data && script->name != t->name) {
            continue;
        }
        func_8002A284(t);
        func_80033F20(t);
        goto restart;
    }
}

/* Does a script with this name run? 0: any but "loop". */
s32 func_8002A040(s32 name) {
    SchedulerTask *t = D_8006AEE4;

    if (t == NULL) {
        return 0;
    }
    do {
        if (name != 0) {
            if (t->name == name) {
                return 1;
            }
        } else {
            if (t->name != NAME_LOOP) {
                return 1;
            }
        }
        t = t->next;
    } while (t != NULL);
    return 0;
}

#define pushStack(top) __asm__ volatile ("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(top) : "$2", "$3", "$4", "t0", "memory")
#define popStack() __asm__ volatile ("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory")

/* Run the script that was started last, on the big stack. */
void func_8002A0A8(void) {
    if (D_8006B476 == 0) {
        pushStack(D_80043A20);
    }
    D_8006B476++;
    func_8002A300(D_8007E9E0);
    D_8006B476--;
    if (D_8006B476 == 0) {
        popStack();
    }
    if (D_8006B476 < 0) {
        D_8006B476 = 0;
    }
}

/* Start a script, ... */
SchedulerTask *func_8002A13C(Script *script, s32 name) {
    SchedulerTask *t;
    void *commands;

    t = func_8003C630(sizeof(SchedulerTask), func_8002A300);
    if (t == NULL) {
        func_80029D9C();
    }
    t->data = script;
    t->time = 0;
    t->wait = 0;
    t->name = name;
    commands = script->commands;
    t->rumbleSpeed = 0;
    t->rumble = 0;
    t->rumbleTime = 0;
    t->smallMotor = 0;
    t->target = 0;
    t->parentTarget = 0;
    t->command = commands;
    t->first = commands;
    func_8002A270(t);
    D_8007E9E0 = t;
    return t;
}

/* ... the same, ... */
SchedulerTask *func_8002A1DC(void *script, s32 name) {
    return D_8007E9E0 = func_8002A13C(script, name);
}

/* ... and do its first commands at once, ... */
void func_8002A200(Script *script, s32 name) {
    func_8002A300(func_8002A13C(script, name));
}

/* ... find it by its name. */
void func_8002A228(s32 name) {
    Resource *r = func_80041F0C(RES_SCRIPT, name);

    if (r != NULL) {
        func_8002A200(func_80041F6C(r), name);
    }
}

/* Put it in the list of those that run, ... */
void func_8002A270(SchedulerTask *t) {
    SchedulerTask *old = D_8006AEE4;

    D_8006AEE4 = t;
    t->next = old;
}

/* ... take it out. */
void func_8002A284(SchedulerTask *t) {
    SchedulerTask *prev = NULL;
    SchedulerTask *cur = D_8006AEE4;

    while (cur != NULL) {
        if (cur == t) {
            if (prev != NULL) {
                prev->next = cur->next;
            } else {
                D_8006AEE4 = cur->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        func_80029DD8("SchedulerTask unlink\n");
    }
}

static inline ScriptCommand *nextCommand(ScriptCommand *c) {
    if (c->jump) {
        return *(ScriptCommand **)((s32)c + ((c->size + 3) & ~3));
    }
    return (ScriptCommand *)((s32)c + c->size);
}
/* Try this command again in the next frame. */
#define TRY_AGAIN(t)            \
    t->wait = 1;                \
    t->time -= D_1F800010;      \
    goto out

/* A frame of a script: the commands that are due. */
void func_8002A300(SchedulerTask *t) {
    Script *script;
    s32 over = 0;
    ScriptCommand *q;
    ScriptCommand *c = t->command;

    D_8006AEE8 = t;
    t->wait -= D_1F800010;
    script = t->data;
    t->time += D_1F800010;
    if (D_8006B3F4 != 0 && t->data == D_803DEFD0) {
        DVECTOR old, pos;

        old = func_80030784();
        func_80321164(t->time);
        D_80347F34 = t->time;
        pos.vx = 8;
        pos.vy = 0;
        func_800307AC(pos);
        func_8002FE30("vib_l:%x\n", t->rumble >> 7);
        func_800307AC(old);
    }
    do {
        if (t->wait < 0) {
            over = -t->wait;
            t->wait = 0;
        }
        if (c == NULL && t->wait == 0) {
            Script *s = t->data;

            if (t->name == NAME_LOOP) {
                if (D_8006B3F4 != 0 && s == D_803DEFD0) {
                    goto end;
                }
                t->command = t->first;
                t->time = 0;
                t->wait = 0;
                c = t->command;
            } else {
                if (s->flags & 1) {
                    t->target++;
                    if (func_800309D0(t->target)) {
                        t->command = t->first;
                        t->time = 0;
                        t->wait = 0;
                        t->rumbleSpeed = 0;
                        t->rumble = 0;
                        t->rumbleTime = 0;
                        t->smallMotor = 0;
                        return;
                    }
                }
end:
                func_8002A284(t);
                func_80033F20(t);
                return;
            }
        }
        func_8002BB1C(D_8007E9E8, 0, t->rumble >> 7);
        if (t->rumbleTime != 0) {
            t->rumble += t->rumbleSpeed * D_1F800010;
            t->rumbleTime -= D_1F800010;
            if (t->rumbleTime < 0) {
                t->rumble += t->rumbleSpeed * t->rumbleTime;
                t->rumbleTime = 0;
                t->rumbleSpeed = 0;
            }
            if (t->rumble < 0) {
                t->rumble = 0;
            }
        }
        if (t->smallMotor != 0) {
            func_8002BB1C(D_8007E9E8, 1, 0);
            t->smallMotor -= D_1F800010;
            if (t->smallMotor < 0) {
                t->smallMotor = 0;
            }
        }
        D_8006AEE8 = t;
        if (t->wait == 0) {
            while (c != NULL) {
                t->wait += c->wait;
                switch (c->code) {
                default:
                    D_8006AEE8 = t;
                    func_8002E238(c->code, (EffectMsg *)c);
                    break;
                case EFC_FRAME_BLOCK:
                    c = nextCommand(c);
                    TRY_AGAIN(t);
                case EFC_CDWAIT:
                    if (func_80044DD4() != 0) {
                        TRY_AGAIN(t);
                    }
                    break;
                case EFC_WAIT_MUSIC_LOAD:
                    if (func_8001AAB8() == 0) {
                        TRY_AGAIN(t);
                    }
                    break;
                case EFC_WAIT_CASTER_SEQ: {
                    BattleChar *caster = func_8003099C(0);

                    if (caster != NULL && caster->actor->args != NULL) {
                        TRY_AGAIN(t);
                    }
                    break;
                }
                case EFC_LOOP_TARGET:   /* from here again for each target */
                    if (c->jump) {
                        t->first = *(ScriptCommand **)((s32)c + ((c->size + 3) & ~3));
                    } else {
                        t->first = (ScriptCommand *)((s32)c + c->size);
                    }
                    t->target = 0;
                    t->h16 = t->time;
                    break;
                case EFC_NEXT_TARGET:
                    if ((script->flags & 1) && func_800309D0(t->target + 1) && (script->flags & 1)) {
                        t->target++;
                        if (func_800309D0(t->target)) {
                            t->time = t->h16;
                            t->wait = 0;
                            t->command = t->first;
                            return;
                        }
                    }
                    break;
                case COMMAND_LAST:
                    t->command = NULL;
                    return;
                case EFC_GEN: {         /* when there are more at the same time: one of them, at random */
                    s32 n = 0, i;
                    ScriptCommand *last;

                    q = c;
                    while (1) {
                        s32 code = q->code;

                        if (code == EFC_GEN) {
                            last = q;
                            n++;
                        } else {
                            last = q;
                            D_8006AEE8 = t;
                            func_8002E238(q->code, (EffectMsg *)q);
                        }
                        if (last->wait != 0) {
                            break;
                        }
                        q = nextCommand(q);
                    }
                    i = rand() % n;
                    q = c;
                    while (1) {
                        if (q->code == EFC_GEN) {
                            if (i == 0) {
                                D_8006AEE8 = t;
                                func_8002E238(q->code, (EffectMsg *)q);
                                break;
                            }
                            i--;
                        }
                        q = nextCommand(q);
                    }
                    if (c != last) {
                        t->wait += last->wait;
                    }
                    do { do { do { do { c = last; } while (0); } while (0); } while (0); } while (0); /* FAKE: the loops only give last its register first */
                    break;
                }
                }
                q = c; /* FAKE: q must live longer than last */
                c = nextCommand(q);
                if (t->wait != 0) {
                    t->wait -= over;
                    break;
                }
            }
        }
out:
        t->command = c;
    } while (t->wait < 0);
}

/* A script from a file: its commands are behind it. */
void func_8002AA00(Script *script) {
    if (script->commands == NULL) {
        script->commands = script->list;
    }
}

static inline ScriptHead *nextHead(ScriptHead *c) {
    if (c->jump) {
        return *(ScriptHead **)((s32)c + (((*(u32 *)c >> 9 & 0x3F) + 3) & ~3));
    }
    return (ScriptHead *)((s32)c + c->size);
}

/* Size of a script. */
s32 func_8002AA1C(Script *script) {
    ScriptHead *c = script->commands;
    s32 size = 0x14;                    /* of its head */

    if (c != NULL) {
        do {
            size += c->size;
            c = nextHead(c);
            if (c->code == COMMAND_LAST) {
                size += c->size;
                break;
            }
        } while (c != NULL);
    }
    return size;
}

/* Copy a script, all in one piece. */
Resource *func_8002AAAC(Resource *from, s32 arg1) {
    Script *old = func_80041F6C(from);
    Script *new;
    ScriptHead *c, *d;
    ScriptResource *r;

    r = func_8003D8F4(func_8002AA1C(old) + 0x18, arg1, 1);
    func_80041F94((Resource *)r);
    new = &r->script;
    r->data = new;
    r->flags.owner = ((ResourceFlags *)&from->flags)->owner;
    r->flags.type = ((ResourceFlags *)&from->flags)->type;
    r->flags.pointer = 1;
    r->name = NAME_SADO;
    r->flags.ready = 0;
    func_80041EB4((Resource *)r, NULL);
    r->script.flags = old->flags;
    new->h4 = old->h4;
    new->h6 = old->h6;
    new->w8 = old->w8;
    new->wC = old->wC;
    new->commands = new->list;
    d = new->list;
    c = old->commands;
    if (c != NULL) {
        do {
            memcpy(d, c, c->size);
            d->jump = 0;
            c = nextHead(c);
            if (d->code == COMMAND_LAST) {
                break;
            }
            d = (ScriptHead *)((s32)d + d->size);
        } while (c != NULL);
    }
    func_80040DD0((Resource *)r);
    return (Resource *)r;
}

/* Copy a generator; what goes to "a caster" (1) or "a target" (2) goes to these. */
Resource *func_8002AC64(Resource *gen, s32 caster, s32 target) {
    Resource *r;
    u8 *p;

    r = func_8003A1F8(gen, 0);
    p = func_80030814(((ParticleGen *)func_80041F6C(r))->script, PTC_HARITUKE);
    if (p != NULL) {
        if (p[2] == 1) {
            p[2] = caster + 9;
        }
        if (p[4] == 1) {
            p[4] = caster + 9;
        }
        if (p[2] == 2) {
            p[2] = target + 0xD;
        }
        if (p[4] == 2) {
            p[4] = target + 0xD;
        }
    }
    return r;
}

/* All commands of a script for this caster and target. */
#define msg ((EffectMsg *)c)
void func_8002AD1C(void *script, s32 caster, s32 target) {
    ScriptCommand *c = (ScriptCommand *)((Script *)script)->commands;

    while (c != NULL) {
        switch (c->code) {
        case COMMAND_LAST:
            return;
        case EFC_TARGET_COLOR:
            msg->b[11] = target;
            break;
        case EFC_DAM_VALUE:
        case EFC_TARGET_FREEZE:
        case EFC_TARGET_UNFREEZE:
            msg->h[4] = target;
            break;
        case EFC_CASTER_SEQ:
            msg->h[5] = caster;
            break;
        case EFC_TARGET_SEQ:
        case EFC_TARGET_SYS_SEQ:
        case EFC_TARGET_MOTION:
            msg->h[5] = target;
            break;
        case EFC_SCH_END:               /* starts a generator, a copy from now on */
            if (msg->w[2] == 0) {
                msg->w[2] = (s32)func_80041F0C(RES_GENERATOR, msg->w[3]);
                if (msg->w[2] == 0) {
                    break;
                }
            }
            msg->w[2] = (s32)func_8002AC64((Resource *)msg->w[2], caster, target);
            break;
        }
        c = nextCommand(c);
    }
}
#undef msg
