/* The controller library (libpad): what its files share. */
#ifndef PAD_H
#define PAD_H

#include "common.h"

/* What a controller has to give feedback: a motor. */
typedef struct {
    u8 func;            /* 1: rumbles */
    u8 sub;             /* 1: slow, 2: fast */
    u8 size;            /* bytes that set it, 0: one bit */
    u8 current;         /* how much current it needs */
    u8 isMore;          /* top bit of the byte that holds sub */
} PadAct;

/* Motors that can run together. */
typedef struct {
    u8 n;
    u8 *acts;
} PadComb;

/* A controller, or a multitap with up to four of them. The library asks a new controller step by step what it can do. */
typedef struct PadPort {
    u16 *modes;             /* 0x00, id of each mode; this and the next two are in info */
    PadAct *acts;           /* 0x04 */
    PadComb *combs;         /* 0x08 */
    struct PadPort *slots;  /* 0x0C, the four of the multitap */
    struct PadPort *plug;   /* 0x10, the port that it is plugged in, or itself */
    void (*send)();         /* 0x14, what is going on: sends its commands, ... */
    s32 (*receive)();       /* 0x18, ... reads the answers; 0: finding out about a new controller */
    u8 p1C[4];
    u8 *newAlign;           /* 0x20 */
    u8 param;               /* 0x24, for a command with one byte */
    u8 p25[3];
    u8 *actData;            /* 0x28, what the game wants from the motors */
    u8 *data;               /* 0x2C, goes with the command */
    u8 *buffer;             /* 0x30, of the game: [0]: 0: works, 0xFF: nothing there, [1]: type and size, then buttons and sticks */
    u8 nactData;            /* 0x34 */
    u8 nbuffer;             /* 0x35 */
    u8 ndata;               /* 0x36 */
    u8 command;             /* 0x37, PAD_...; 0: just read the buttons */
    u8 lastCommand;         /* 0x38, multitap: has been sent, the answer comes the next time */
    u8 lastCommand2;        /* 0x39 */
    u8 p3A[2];
    u8 *received;           /* 0x3C */
    u8 *sent;               /* 0x40 */
    u8 nreceived;           /* 0x44 */
    u8 nsent;               /* 0x45 */
    u8 step;                /* 0x46, 0: nothing there, 1: goes to config mode, 2 and up: commands, 0xFE: leaves it, 0xFF: done */
    u8 number;              /* 0x47, which mode, motor or combination is asked for */
    u8 nleft;               /* 0x48, bytes of a combination that are still to come */
    u8 state;               /* 0x49, see PadGetState: 0: nothing, 1: looks, 2: simple controller, 4: reads about the motors, 6: ready */
    u8 tries;               /* 0x4A, has not answered so often */
    s32 nfails;             /* 0x4C */
    u8 neverSet;            /* 0x50, 1: it may answer 0 and is not read while a command waits */
    u8 mainMode;            /* 0x51, digital or analog, ... */
    u8 lock;                /* 0x52, ... and what the button for it may do */
    u8 sameMode;            /* 0x53, it was already in that mode */
    u8 p54[3];
    u8 actAllowed[6];       /* 0x57, there is enough current for this byte of actData */
    u8 actAlign[6];         /* 0x5D, motor that each byte of actData is for, 0xFF: none */
    u8 info[0x80];          /* 0x63, modes, acts and combs */
    u8 nmodes;              /* 0xE3 */
    u8 mode;                /* 0xE4 */
    u8 pE5;
    u16 modeId;             /* 0xE6 */
    u8 type;                /* 0xE8, 3: gun, 4: digital, 5: two sticks, 7: analog, 8: multitap */
    u8 nacts;               /* 0xE9 */
    u8 ncombs;              /* 0xEA */
    u8 unusedEB;
    u16 combsSize;          /* 0xEC */
    u16 check;              /* 0xEE, last answer: all is read until it comes twice */
} PadPort;

enum {   /* commands */
    PAD_READ = 0x42,
    PAD_CONFIG = 0x43,          /* go to the config mode or leave it */
    PAD_SET_MAIN_MODE = 0x44,
    PAD_STATUS = 0x45,
    PAD_ACT_INFO = 0x46,
    PAD_COMB_INFO = 0x47,
    PAD_COMB_MORE = 0x4B,
    PAD_MODE_ID = 0x4C,
    PAD_SET_ALIGN = 0x4D,
};

/* The serial port of the controllers, 0x1F801040. */
typedef struct {
    volatile u8 data, data1, data2, data3; /* the next bytes that have come */
    volatile u16 status;        /* 1: can send, 2: a byte has come, 0x80: acknowledged, 0x200: interrupt */
    volatile u16 statusHigh;    /* counts down for the baud rate */
    volatile u16 mode;
    volatile u16 control;       /* 0x10: clear the interrupt, 0x2000: port 2 */
    volatile u16 pC;
    volatile u16 baud;          /* 0x88: 250 kHz, 0x22: 1 MHz */
} SioRegs;

/* Interrupts, 0x1F801070. */
typedef struct { volatile s32 status, mask; } IrqRegs;

typedef struct {
    s32 next;
    void (*func)();
    void (*check)();
    s32 pad;
} IntrHandler;

extern SioRegs *padSioRegs, *gPadSioRegs, *gPadSioRegs2;   /* the same three times */
extern IrqRegs *gPadIrqRegs;
extern IntrHandler gPadIntrHandler;
extern PadPort gPadPorts[], *_padInfoDir;
extern u8 gPadReceived[], gPadSent[];
extern s32 gPadIsOn, gPadFirstPort, gPadLastPort;
extern s32 gPadVblanks[], gPadVblanks2;     /* since a port was last read */
extern s32 gPadVsyncSeen;
extern s32 _padSioChan;                     /* port that is being read */
extern s32 gPadStep;
extern s32 gPadBytesLeft;
extern s32 gPadRetries[];
extern s32 gPadActsAllowed;                 /* there may be a multitap */
extern s32 gPadSendsActs;
extern s32 gPadCurrentUsed;                 /* by all motors; at most 60 */
extern s32 gPadHooksOn;
extern s32 gPadSelectResult;
extern u8 *gPadActPointer;
extern u32 gPadTimerStart, gPadTimerWait;
extern s32 D_80344520[];

extern s32 (*gPadSteps[])();
extern void (*gPadStepFail)();
extern void (*gPadCommandHook1)(void), (*gPadCommandHook2)(void), (*gPadVblankHook)(void);
extern s32 (*_padFuncSendAuto)();
extern s32 (*_padFuncIsBusy)();
extern void (*_padFuncRecvAuto)();
extern void (*_padFuncClrInfo)();
extern void (*_padFuncClrCmd)();
extern s32 (*_padFuncGetTxd)();
extern void (*_padFuncCurrLimit)();
extern s32 (*_padFuncPort2Info)();
extern PadPort *(*_padFuncInfoOfPort)();

void setRC2wait(s32);
s32 chkRC2wait(void);

/* padcmd.c */
void _padSetAct(PadPort *p, u8 *act, s32 len);
void _padSetCmd(PadPort *p, s32 cmd, u8 *buf, s32 len);
void _padSendAtLoadInfo(PadPort *p);
s32 _padRecvAtLoadInfo(PadPort *p);
s32 _padGetActSize(PadPort *p);
s32 _padLoadActInfo(PadPort *p, s32 n);
void _padSendActInfo(PadPort *p);
s32 _padRecvActInfo(PadPort *p);
s32 _padSetActAlign(PadPort *p, void *data);
void _padSendActAlign(PadPort *p);
s32 _padRecvActAlign(PadPort *p);
void _padSendMainMode(PadPort *arg0);
s32 _padRecvMainMode(PadPort *p);
void _padCmdParaMode(PadPort *p, s32 mode);
void _padCmdStatus(PadPort *p);
void _padCmdMode(PadPort *p, s32 mode);
void _padCmdAct(PadPort *p, s32 mode);
void _padCmdComb(PadPort *p, s32 mode);
void _padCmdCombMore(PadPort *p);

/* padif.c */
void _padStepSelect(PadPort *p);
s32 _padStepCommand(PadPort *p);
s32 _padStepId(PadPort *p);
s32 _padStepReady(PadPort *p);
s32 _padStepData(PadPort *p);

/* padmain.c */
s32 PadEnableCom(s32 m);
void _padSetVsyncParam(void);
s32 _padVblankCheck(void);
s32 _padVblank(void);
s32 _padChkVsync(void);
void _padStartCom(void);
void _padStopCom(void);
s32 _padInitSioMode(PadPort *p);
void _padRunStep(PadPort *p);
s32 _padExchangeData(PadPort *p, s32 c);
s32 _padExchangeHead(PadPort *p, s32 c);
s32 _padWaitAck(void);
void _padWaitRXready(void);

/* padportd.c */
void PadInitDirect(u8 *a, u8 *b);
void _padClearInfoDir(PadPort *arg0);
void _padNextPortDir(s32 r);
void _padClearCmdDir(PadPort *p);
s32 _padGetTxdDir(PadPort *p);
void _padCurrLimitDir(PadPort *p);
s32 _padInfoToPortDir(PadPort *p);
PadPort *_padPortToInfoDir(s32 port);

/* padseqd.c */
void _padInitDirSeq(void);
s32 _padSendSeqDir(PadPort *p);
void _padRecvSeqDir(PadPort *p);
void _padFailDir();
s32 _padIsBusyDir(PadPort *p);

/* padseqm.c */
void _padInitMtapSeq(void);
s32 _padSendSeqMtap(PadPort *p);
void _padRecvSeqMtap(PadPort *p);
void _padFailMtap(PadPort *p, s32 m);
s32 _padIsBusyMtap(PadPort *p);

static __inline__ s32 low7(s32 x) { return x & 0x7F; }
static __inline__ s32 bit7(s32 x) { return x >> 7; }
static __inline__ s32 high4(s32 x) { return x >> 4; }

/* setRC2wait and chkRC2wait in place: timer 2 counts, bad is done when the time is over. */
static __inline__ void timerSet(s32 wait) {
    gPadTimerWait = wait;
    gPadTimerStart = *(volatile u16 *)0x1F801120;
}
#define TIMER_CHECK(bad) { \
    u32 v = *(volatile u16 *)0x1F801120; \
    if (v < gPadTimerStart) { \
        if (*(volatile u16 *)0x1F801128 != 0) { \
            v += *(volatile u16 *)0x1F801128; \
        } else { \
            v += 0x10000; \
        } \
    } \
    if (*(volatile u16 *)0x1F801124 & 0x200) { \
        if (!((v - gPadTimerStart) < gPadTimerWait)) bad; \
    } else { \
        if (!(((v - gPadTimerStart) >> 3) < gPadTimerWait)) bad; \
    } \
}

#endif
