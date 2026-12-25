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
    u16 unused4, unused6;
    s32 unused8, unusedC;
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

extern u32 gDecimalPlaces[];                /* 10, 100, 1000, ... */
extern char gHexDigits[];               /* the digits */
extern SchedulerTask *gTimelines;       /* all scripts that run */
extern s16 gBigStackUses;                  /* how many calls use the big stack */
extern u8 gFrameVblanks;                   /* a frame takes at least so many vertical blanks */
extern u8 gAttackLoaded;                   /* the files of an attack are in memory */
extern s32 gDbgColor;                  /* color of the text of dbgPrintf */
extern SchedulerTask *gTimelineLast;       /* the script that was started last */
extern Controller gControllers[];
extern u8 gBigStackTop[];                 /* top of the big stack */
/* Of the developers' tools, not on the disc. */
extern s32 D_80347F34;
extern void *D_803DEFD0;                /* the script in their editor */
void func_80321164(s32 time);

u32 strlen(const char *s);
s32 atoi(char *s);
s32 songChangeInPiecesStep(void);       /* the music is loaded */
void controllerRumble(Controller *, s32 small, s32 big); /* rumble */
DVECTOR dbgGetPos(void);                /* where dbgPrintf writes, ... */
void dbgSetPos(DVECTOR pos);            /* ... set it */
Resource *genCopy(Resource *from, s32 owner);           /* copy a generator */
void shakeStop(void);
SchedulerTask *timelineStart(Script *script, s32 name);
void timelineStartNow(Script *script, s32 name);
void timelineAdd(SchedulerTask *timeline);
void timelineRemove(SchedulerTask *timeline);
void timelineFrame(SchedulerTask *timeline);

/* A number as text: digits[0]: how many characters, then these. max: digits it can have, less 1; zeros: also those in front;
 * base: the character for 0. */
static inline void num2str(s32 val, u8 *digits, s32 max, u8 zeros, s32 base) {
    u32 *tbl;
    u32 *power;
    u8 *dst;
    s32 len;
    u8 digit;

    len = 0;
    dst = digits + 1;
    if (val < 0) {
        len = 1;
        *dst++ = '-';
        val = val - val * 2; /* FAKE: -val; one more use decides the registers */
        max--;
    }
    tbl = gDecimalPlaces;
    power = &tbl[max];
    while (val = (u32)val % *power, max > 0) {
        power--;
        digit = (u32)val / *power;
        max--;
        if (digit) {
            zeros = 1;
        }
        if (zeros) {
            *dst++ = digit + base;
            len++;
        }
    }
    *dst = val + base;
    digits[0] = len + 1;
}
/* sprintf with: %d %x (with a width, and 0 in front), %s, %b (TRUE!, FALSE), %B (ON!, OFF), %c (color of the text). */
void formatText(char *out, ...) {
    char num[0x40];
    char buf[0x40];
    s32 *args = (s32 *)&out + 1;
    char *format, *dst = out;
    u8 zero, kind, width;
    char letter;
    u32 v;
    char *digit;

    args++;
    format = (char *)args[-1];

    while (*format != 0) {
        if (*format == '%') {
            zero = 0;
            format++;
            digit = num;
            if (*format == '0') {
                zero = 1;
                format++;
            }
            letter = *format;
            while ((u32)(letter - '0') < 10) {
                format++;
                *digit = letter;
                letter = *format;
                digit++;
            }
            kind = *format;
            *digit = 0;
            width = atoi(num);
            strcpy(buf, "");
            format++;
            switch (kind) {
            case 'C':
            case 'c':
                args++;
                v = args[-1];
                gDbgColor = v;
                break;
            case 'B':
                args++;
                v = args[-1];
                if (v) {
                    strcpy(buf, "ON!");
                } else {
                    strcpy(buf, "OFF");
                }
                break;
            case 'b':
                args++;
                v = args[-1];
                if (v) {
                    strcpy(buf, "TRUE!");
                } else {
                    strcpy(buf, "FALSE");
                }
                break;
            case 'S':
            case 's':
                args++;
                strcpy(buf, (char *)args[-1]);
                break;
            case 'X':
            case 'x': {
                s32 n, i;
                char *src;
                args++;
                v = args[-1];
                n = 0;
                src = buf;
                for (i = 0; i != 8; i++) {
                    if (v >> 28) {
                        goto nz;
                    }
                    v <<= 4;
                }
                n++;
                src[0] = '0';
                src[1] = 0;
                goto done;
nz:
                for (; i != 8; i++) {
                    n++;
                    *src++ = gHexDigits[v >> 28];
                    v <<= 4;
                }
                *src = 0;
done:
                num[0] = 0;
                src = num;
                for (; n < width; n++) {
                    if (zero) {
                        *src++ = '0';
                    } else {
                        *src++ = ' ';
                    }
                }
                *src = 0;
                strcat(num, buf);
                strcpy(buf, num);
                break;
            }
            case 'D':
            case 'd': {
                s32 i, k;
                char *src, *target;
                args++;
                num2str(args[-1], num, 8, 0, '0');
                src = num + 1;
                target = buf;
                i = num[0];
                for (; i < width; i++) {
                    if (zero) {
                        *target++ = '0';
                    } else {
                        s32 t = ' ';
                        *target++ = t;
                    }
                }
                for (k = 0; k != num[0]; k++) {
                    *target++ = *src++;
                }
                *target = 0;
                break;
            }
            default:
                strcpy(num, buf);
                break;
            }
            *dst = 0;
            strcat(dst, buf);
            dst += strlen(buf);
        } else {
            *dst = *format;
            format++;
            dst++;
        }
    }
    *dst = 0;
}

/* The same for the rest of the game. */
void numberToText(s32 val, u8 *digits, s32 max, u8 zeros, s32 base) {
    u32 *tbl;
    u32 *power;
    u8 *dst;
    s32 len;
    u8 digit;

    len = 0;
    dst = digits + 1;
    if (val < 0) {
        len = 1;
        digits[1] = '-';
        dst = digits + 2;
        val = -val;
        max--;
    }
    tbl = gDecimalPlaces;
    power = &tbl[max];
    while (val = (u32)val % *power, max > 0) {
        power--;
        digit = (u32)val / *power;
        max--;
        if (digit) {
            zeros = 1;
        }
        if (zeros) {
            *dst++ = digit + base;
            len++;
        }
    }
    *dst = val + base;
    digits[0] = len + 1;
}

/* Was a sprintf; only itoa calls it, which does nothing because of that. */
void sprintfStub(void) {
}

/* Gates to the developers' tools: with gDevMachine set they jump to 0x8031A7C8 and above, which only a development machine
 * with more memory has. In the game they return at once; toolsAlloc, errorStop and errorPrint start the game again. Each
 * file holds the gates up to the next one that the game calls. */
/* Memory for the tools. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsAlloc);

/* A mouse in the second port, at every vertical blank. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsMouse);

INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsSetPoint);

/* The part of the screen that they use? */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsSetArea);

/* The commands of an effect with their names and parameters ("NEGAPOSI", "TARGET_CRASH", ...), for the effect editor. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsAddCommands);

/* The effect ends. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsRemoveCommands);

/* This file has been loaded: its directory and number. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsFileLoaded);

/* The same with the name of a file on the PC. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsFileLoadedAs);

/* A new name for a resource of this type. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsNewName);

/* 1 to 3: what the program does now? */
INCLUDE_ASM("asm/nonmatchings/game/timeline", toolsNotify);

/* Stop with an error. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", errorStop);

/* Print an error, stop. */
INCLUDE_ASM("asm/nonmatchings/game/timeline", errorPrint);

/* End all scripts. */
void timelinesEndAll(void) {
    SchedulerTask *timeline = gTimelines;

    while (timeline != NULL) {
        timelineRemove(timeline);
        taskFree(timeline);
        timeline = gTimelines;
    }
}

/* End this script (with its copies), or all but those with the name "loop", and what they do to the picture. */
void timelineEnd(Resource *script) {
    SchedulerTask *timeline;

    if (script == NULL) {
        shakeStop();
        gBlurOn = 0;
        gSlowMotion = 0;
        gFrameVblanks = 0;
        gAttackLoaded = 0;
    }
restart:
    for (timeline = gTimelines; timeline != NULL; timeline = timeline->next) {
        if (script == NULL) {
            if (script->name == NAME_LOOP) { /* bug: timeline->name is meant; this reads from address 4, so "loop" ends as well */
                continue;
            }
        } else if (resourceData(script) != timeline->data && script->name != timeline->name) {
            continue;
        }
        timelineRemove(timeline);
        taskFree(timeline);
        goto restart;
    }
}

/* Does a script with this name run? 0: any but "loop". */
s32 timelineIsRunning(s32 name) {
    SchedulerTask *timeline = gTimelines;

    if (timeline == NULL) {
        return 0;
    }
    do {
        if (name != 0) {
            if (timeline->name == name) {
                return 1;
            }
        } else {
            if (timeline->name != NAME_LOOP) {
                return 1;
            }
        }
        timeline = timeline->next;
    } while (timeline != NULL);
    return 0;
}

#define pushStack(top) __asm__ volatile ("move $t0, %0\nsw $sp, 0($t0)\naddiu $t0, $t0, -4\nmove $sp, $t0" : : "r"(top) : "$2", "$3", "$4", "t0", "memory")
#define popStack() __asm__ volatile ("addiu $sp, $sp, 4\nlw $sp, 0($sp)" : : : "memory")

/* Run the script that was started last, on the big stack. */
void timelineRunLast(void) {
    if (gBigStackUses == 0) {
        pushStack(gBigStackTop);
    }
    gBigStackUses++;
    timelineFrame(gTimelineLast);
    gBigStackUses--;
    if (gBigStackUses == 0) {
        popStack();
    }
    if (gBigStackUses < 0) {
        gBigStackUses = 0;
    }
}

/* Start a script, ... */
SchedulerTask *timelineStart(Script *script, s32 name) {
    SchedulerTask *t;
    void *commands;

    t = taskAllocMust(sizeof(SchedulerTask), timelineFrame);
    if (t == NULL) {
        errorStop();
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
    timelineAdd(t);
    gTimelineLast = t;
    return t;
}

/* ... the same, ... */
SchedulerTask *timelineStart2(void *script, s32 name) {
    return gTimelineLast = timelineStart(script, name);
}

/* ... and do its first commands at once, ... */
void timelineStartNow(Script *script, s32 name) {
    timelineFrame(timelineStart(script, name));
}

/* ... find it by its name. */
void timelineStartByName(s32 name) {
    Resource *res = resourceFind(RES_SCRIPT, name);

    if (res != NULL) {
        timelineStartNow(resourceData(res), name);
    }
}

/* Put it in the list of those that run, ... */
void timelineAdd(SchedulerTask *timeline) {
    SchedulerTask *old = gTimelines;

    gTimelines = timeline;
    timeline->next = old;
}

/* ... take it out. */
void timelineRemove(SchedulerTask *timeline) {
    SchedulerTask *prev = NULL;
    SchedulerTask *cur = gTimelines;

    while (cur != NULL) {
        if (cur == timeline) {
            if (prev != NULL) {
                prev->next = cur->next;
            } else {
                gTimelines = cur->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        errorPrint("SchedulerTask unlink\n");
    }
}

/* The next command; some have a jump to it. */
static inline ScriptCommand *nextCommand(ScriptCommand *command) {
    if (command->jump) {
        return *(ScriptCommand **)((s32)command + ((command->size + 3) & ~3));
    }
    return (ScriptCommand *)((s32)command + command->size);
}
/* Try this command again in the next frame. */
#define TRY_AGAIN(t)            \
    t->wait = 1;                \
    t->time -= gFrames;      \
    goto out

/* A frame of a script: the commands that are due. */
void timelineFrame(SchedulerTask *timeline) {
    Script *script;
    s32 over = 0;
    ScriptCommand *current;
    ScriptCommand *command = timeline->command;

    gTimelineNow = timeline;
    timeline->wait -= gFrames;
    script = timeline->data;
    timeline->time += gFrames;
    if (gDevMachine != 0 && timeline->data == D_803DEFD0) {
        DVECTOR old, pos;

        old = dbgGetPos();
        func_80321164(timeline->time);
        D_80347F34 = timeline->time;
        pos.vx = 8;
        pos.vy = 0;
        dbgSetPos(pos);
        dbgPrintf("vib_l:%x\n", timeline->rumble >> 7);
        dbgSetPos(old);
    }
    do {
        if (timeline->wait < 0) {
            over = -timeline->wait;
            timeline->wait = 0;
        }
        if (command == NULL && timeline->wait == 0) {
            Script *testScript = timeline->data;

            if (timeline->name == NAME_LOOP) {
                if (gDevMachine != 0 && testScript == D_803DEFD0) {
                    timelineRemove(timeline);
                    taskFree(timeline);
                    return;
                }
                timeline->command = timeline->first;
                timeline->time = 0;
                timeline->wait = 0;
                command = timeline->command;
            } else {
                if (testScript->flags & 1) {
                    timeline->target++;
                    if (lookupTarget(timeline->target)) {
                        timeline->command = timeline->first;
                        timeline->time = 0;
                        timeline->wait = 0;
                        timeline->rumbleSpeed = 0;
                        timeline->rumble = 0;
                        timeline->rumbleTime = 0;
                        timeline->smallMotor = 0;
                        return;
                    }
                }
                timelineRemove(timeline);
                taskFree(timeline);
                return;
            }
        }
        controllerRumble(gControllers, 0, timeline->rumble >> 7);
        if (timeline->rumbleTime != 0) {
            timeline->rumble += timeline->rumbleSpeed * gFrames;
            timeline->rumbleTime -= gFrames;
            if (timeline->rumbleTime < 0) {
                timeline->rumble += timeline->rumbleSpeed * timeline->rumbleTime;
                timeline->rumbleTime = 0;
                timeline->rumbleSpeed = 0;
            }
            if (timeline->rumble < 0) {
                timeline->rumble = 0;
            }
        }
        if (timeline->smallMotor != 0) {
            controllerRumble(gControllers, 1, 0);
            timeline->smallMotor -= gFrames;
            if (timeline->smallMotor < 0) {
                timeline->smallMotor = 0;
            }
        }
        gTimelineNow = timeline;
        if (timeline->wait == 0) {
            while (command != NULL) {
                timeline->wait += command->wait;
                switch (command->code) {
                default:
                    gTimelineNow = timeline;
                    effectRunCommand(command->code, (EffectMsg *)command);
                    break;
                case EFC_FRAME_BLOCK:
                    command = nextCommand(command);
                    TRY_AGAIN(timeline);
                case EFC_CDWAIT:
                    if (filesLoading() != 0) {
                        TRY_AGAIN(timeline);
                    }
                    break;
                case EFC_WAIT_MUSIC_LOAD:
                    if (songChangeInPiecesStep() == 0) {
                        TRY_AGAIN(timeline);
                    }
                    break;
                case EFC_WAIT_CASTER_SEQ: {
                    BattleChar *caster = lookupCaster(0);

                    if (caster != NULL && caster->actor->args != NULL) {
                        TRY_AGAIN(timeline);
                    }
                    break;
                }
                case EFC_LOOP_TARGET:   /* from here again for each target */
                    if (command->jump) {
                        timeline->first = *(ScriptCommand **)((s32)command + ((command->size + 3) & ~3));
                    } else {
                        timeline->first = (ScriptCommand *)((s32)command + command->size);
                    }
                    timeline->target = 0;
                    timeline->timeKept = timeline->time;
                    break;
                case EFC_NEXT_TARGET:
                    if ((script->flags & 1) && lookupTarget(timeline->target + 1) && (script->flags & 1)) {
                        timeline->target++;
                        if (lookupTarget(timeline->target)) {
                            timeline->time = timeline->timeKept;
                            timeline->wait = 0;
                            timeline->command = timeline->first;
                            return;
                        }
                    }
                    break;
                case COMMAND_LAST:
                    timeline->command = NULL;
                    return;
                case EFC_GEN: {         /* when there are more at the same time: one of them, at random */
                    s32 n = 0, i;
                    ScriptCommand *last;

                    current = command;
                    while (1) {
                        s32 code = current->code;

                        if (code == EFC_GEN) {
                            last = current;
                            n++;
                        } else {
                            last = current;
                            gTimelineNow = timeline;
                            effectRunCommand(current->code, (EffectMsg *)current);
                        }
                        if (last->wait != 0) {
                            break;
                        }
                        current = nextCommand(current);
                    }
                    i = rand() % n;
                    current = command;
                    while (1) {
                        if (current->code == EFC_GEN) {
                            if (i == 0) {
                                gTimelineNow = timeline;
                                effectRunCommand(current->code, (EffectMsg *)current);
                                break;
                            }
                            i--;
                        }
                        current = nextCommand(current);
                    }
                    if (command != last) {
                        timeline->wait += last->wait;
                    }
                    do { do { do { do { command = last; } while (0); } while (0); } while (0); } while (0); /* FAKE: the loops only give last its register first */
                    break;
                }
                }
                current = command; /* FAKE: current must live longer than last */
                command = nextCommand(current);
                if (timeline->wait != 0) {
                    timeline->wait -= over;
                    break;
                }
            }
        }
out:
        timeline->command = command;
    } while (timeline->wait < 0);
}

/* A script from a file: its commands are behind it. */
void timelineInit(Script *script) {
    if (script->commands == NULL) {
        script->commands = script->list;
    }
}

/* The same with only the head of a command. */
static inline ScriptHead *nextHead(ScriptHead *head) {
    if (head->jump) {
        return *(ScriptHead **)((s32)head + (((*(u32 *)head >> 9 & 0x3F) + 3) & ~3));
    }
    return (ScriptHead *)((s32)head + head->size);
}

/* Size of a script. */
s32 timelineSize(Script *script) {
    ScriptHead *head = script->commands;
    s32 size = 0x14;                    /* of its head */

    if (head != NULL) {
        do {
            size += head->size;
            head = nextHead(head);
            if (head->code == COMMAND_LAST) {
                size += head->size;
                break;
            }
        } while (head != NULL);
    }
    return size;
}

/* Copy a script, all in one piece. */
Resource *timelineCopy(Resource *from, s32 top) {
    Script *old = resourceData(from);
    Script *new;
    ScriptHead *commands, *dst;
    ScriptResource *r;

    r = memAlloc(timelineSize(old) + 0x18, top, 1);
    resourceInit((Resource *)r);
    new = &r->script;
    r->data = new;
    r->flags.owner = ((ResourceFlags *)&from->flags)->owner;
    r->flags.type = ((ResourceFlags *)&from->flags)->type;
    r->flags.pointer = 1;
    r->name = NAME_SADO;
    r->flags.ready = 0;
    resourceAdd((Resource *)r, NULL);
    r->script.flags = old->flags;
    new->unused4 = old->unused4;
    new->unused6 = old->unused6;
    new->unused8 = old->unused8;
    new->unusedC = old->unusedC;
    new->commands = new->list;
    dst = new->list;
    commands = old->commands;
    if (commands != NULL) {
        do {
            memcpy(dst, commands, commands->size);
            dst->jump = 0;
            commands = nextHead(commands);
            if (dst->code == COMMAND_LAST) {
                break;
            }
            dst = (ScriptHead *)((s32)dst + dst->size);
        } while (commands != NULL);
    }
    resourceUse((Resource *)r);
    return (Resource *)r;
}

/* Copy a generator; what goes to "a caster" (1) or "a target" (2) goes to these. */
Resource *effectGenCopyFor(Resource *gen, s32 caster, s32 target) {
    Resource *r;
    u8 *command;

    r = genCopy(gen, 0);
    command = particleFindCommand(((ParticleGen *)resourceData(r))->script, PTC_HARITUKE);
    if (command != NULL) {
        if (command[2] == 1) {
            command[2] = caster + 9;
        }
        if (command[4] == 1) {
            command[4] = caster + 9;
        }
        if (command[2] == 2) {
            command[2] = target + 0xD;
        }
        if (command[4] == 2) {
            command[4] = target + 0xD;
        }
    }
    return r;
}

/* All commands of a script for this caster and target. */
#define msg ((EffectMsg *)command)

/* Put the caster and the target into all commands of a script that need them. */
void timelineSetTargets(void *script, s32 caster, s32 target) {
    ScriptCommand *command = (ScriptCommand *)((Script *)script)->commands;

    while (command != NULL) {
        switch (command->code) {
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
                msg->w[2] = (s32)resourceFind(RES_GENERATOR, msg->w[3]);
                if (msg->w[2] == 0) {
                    break;
                }
            }
            msg->w[2] = (s32)effectGenCopyFor((Resource *)msg->w[2], caster, target);
            break;
        }
        command = nextCommand(command);
    }
}
#undef msg
