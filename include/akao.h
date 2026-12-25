/* The sound driver: Square's "AKAO". Only for its own files; the others have the prototypes in their headers. */
#ifndef AKAO_H
#define AKAO_H

#include "engine.h"

/* What soundCommand does; the arguments are in gSoundArgs. The numbers without a name do nothing.
 * `song`: its number, 0: the current one. `tag`: what the sound was started with (number or address). `voices`: one bit
 * for each of 24 voices, not those of the hardware: a sound that starts stops the others with one of its bits. */
enum SoundCommand {
    SND_DOUBLE_BAR = 0x01,       /* flip bit 8 of gSoundMode */
    /* songs */
    SND_SONG = 0x10,             /* data */
    SND_SONG_STOP,               /* song */
    SND_SONG_FROM,               /* data, where to start */
    SND_SONG_TRACKS = 0x14,      /* data, tracks that are heard (0: all) */
    SND_SONG_VOLUME = 0x19,      /* data, volume; keeps the old one */
    SND_SONG_CROSSFADE,          /* data, frames, volume */
    SND_SONG_KEEP = 0x40,        /* remember where the song is: it goes on when it is started again */
    /* sounds */
    SND_PLAY = 0x20,             /* number, voices, pan, volume */
    SND_STOP,                    /* tag, voices */
    SND_PLAY_DATA = 0x24,        /* data, voices, pan, volume */
    SND_PLAY_SYSTEM = 0x30,      /* number; those of the menus, with voices of their own */
    SND_PLAY_SYSTEM_DATA = 0x34, /* two addresses */
    /* volume of everything */
    SND_MASTER = 0x70,           /* volume */
    SND_MASTER_FADE,             /* frames, to */
    SND_MASTER_FADE_FROM,        /* frames, from, to */
    SND_STEREO = 0x80,
    SND_MONO,
    SND_MUTE_TRACKS = 0x90,      /* mask */
    SND_SONG_VALUE = 0x92,       /* a value that the song can ask for */
    /* pause and go on. The first two of the interface do all three */
    SND_RESUME = 0x98, SND_PAUSE,
    SND_RESUME_SONG, SND_PAUSE_SONG,
    SND_RESUME_SOUNDS, SND_PAUSE_SOUNDS,     /* not those of SND_PLAY_SYSTEM */
    SND_RESUME_STREAM, SND_PAUSE_STREAM,
    /* change sounds that are playing. FADE: frames before the value */
    SND_VOLUME = 0xA0, SND_VOLUME_FADE,      /* tag, voices, ... */
    SND_PAN, SND_PAN_FADE,
    SND_PITCH, SND_PITCH_FADE,
    SND_ALL_VOLUME = 0xA8, SND_ALL_VOLUME_FADE,
    SND_ALL_PAN, SND_ALL_PAN_FADE,
    SND_ALL_PITCH, SND_ALL_PITCH_FADE,
    SND_ALL_FADE_OUT, SND_ALL_FADE_IN,       /* frames; the second one brings back the old volume */
    /* change the song */
    SND_SONG_SET_VOLUME = 0xC0,  /* song, volume */
    SND_SONG_FADE,               /* song, frames, to */
    SND_SONG_FADE_FROM,          /* song, frames, from, to */
    SND_SONG_PAN = 0xC4, SND_SONG_PAN_FADE,      /* as volume; 0x40: the middle */
    SND_TEMPO = 0xD0, SND_TEMPO_FADE, SND_TEMPO_FADE_FROM,
    SND_TRANSPOSE = 0xD4, SND_TRANSPOSE_FADE, SND_TRANSPOSE_FADE_FROM,    /* halftones */
    SND_SPEED = 0xD8, SND_SPEED_FADE, SND_SPEED_FADE_FROM,                /* both */
    /* the sound that comes from the disc or memory while it is played */
    SND_STREAM_STOP = 0xE2,
    SND_STREAM_VOLUME = 0xE4, SND_STREAM_FADE,
    SND_STREAM_START = 0xE8,     /* buffer, its size */
    SND_ALL_STOP_SONGS = 0xF0, SND_ALL_STOP_SOUNDS
};
s32 soundCommand(u32 command);
extern s32 gSoundArgs[6];
/* The arguments as the functions for the commands get them: what each one is depends on the command. */
typedef struct {
    s32 a0, a1, a2, a3, a4, a5;
} SoundArgs;

/* A file with a song; then the commands. */
typedef struct {
    s32 magic;                   /* "AKAO" */
    u16 number, size;
    u16 reverb, padA;            /* 8, mode as for SpuSetReverbModeType */
    s32 padC;
    s32 unused10;                /* 0 to 127, probably a volume */
    s32 instruments;             /* 0x14, number of the InstrumentFile that goes with it */
    s32 pad18, pad1C;
    u32 tracks;                  /* 0x20, as in Song */
    u32 important, fixed, pad2C;
    s32 zones, drums;            /* 0x30, offsets from these fields, 0: none */
    s32 pad38, pad3C;
    u16 starts[32];              /* 0x40, offsets from each of these (only for the tracks it has) */
} SongFile;

/* A file with instruments: 0x40 bytes, the instruments, then the sounds for the SPU. */
typedef struct {
    s32 start, loop;             /* from the start of the sounds */
    s16 tune, key;               /* it has its own pitch with this key */
    u16 adsr1, adsr2;
} Instrument;
typedef struct {
    s32 magic;                   /* "AKAO" */
    s32 number, pad8, padC;
    s32 spuAddr, size;           /* of the sounds */
    s32 first, count;            /* the instruments get these numbers */
    s32 pad20[8];
} InstrumentFile;
extern Instrument gInstruments[];
extern u8 gSpuSilence[];          /* a short silence */
#define SPU_SILENCE 0x1010

s32 soundFileCheck(void *file);  /* 0: it starts with "AKAO" */
void soundInstrumentsSet(Instrument *src, Instrument *dst, s32 spuAddr, s32 n);
void soundSpuWrite(void *src, s32 size);     /* start to send it to the SPU */
void soundSpuWait(void);                     /* wait for that */
s32 soundInstrumentsLoad(void *file, s32 wait);
void soundDriverStart(void);
void soundDriverStop(void);
void soundCopy(void *src, void *dst, u32 size);      /* copy, ... */
void soundSwap(void *one, void *other, u32 size);          /* ... exchange */
void masterVolumeWrite(void);                /* write the volume of everything to the SPU */
void SpuGetReverbModeType(s32 *mode);        /* of the reverb */
void streamBegin(void);

typedef union {
    s32 w;
    struct { u16 lo; s16 hi; } h;
} Fixed;                         /* as in field.h */

#define NVOICES 24
#define NSOUNDS 12
#define FIRST_SOUND  0x1000      /* bit of gSoundTracks[0] in gSound */
/* Voice.changed */
#define VOICE_VOLUME 3
#define VOICE_PITCH  0x10
/* SoundTrack.voices: a sound of the menus. For soundsEnd: the one that plays longest */
#define SOUND_SYSTEM 0x2000000
#define STOP_OLDEST  0x40000000

/* A voice of the SPU as it should be. */
typedef struct {
    u32 hw;                      /* its number, 24: none */
    u32 changed;                 /* what has to be written, as for SpuSetVoiceAttr: 3: volume, 0x10: pitch, ... */
    u32 start, loop;
    u16 pitch, adsr1, adsr2, scale;      /* scale: for the volume, >> 7, 0: none */
    s16 left, right;
} Voice;

/* The files begin with "AKAO": songs with a list of commands for each track (as in MIDI), banks of instruments, sounds.
 * A track plays an instrument, or drums (each key is another sample with its own pitch, volume and pan), or zones (the
 * sample depends on the range the key is in). */

/* A track of a song, or a sound. `Time` is always the frames until a value stops changing, `Step` the change per frame.
 * The three waves: vibrato (pitch), tremolo (volume) and pan. */
typedef struct SoundTrack {
    u8 *next;                    /* the next command */
    u8 *loops[4];                /* where they begin, ... */
    u8 *back;                    /* 0x14, where a call returns to */
    u8 *zones;                   /* 0x18, an instrument that depends on the key: 8 bytes for each part */
    s16 *vibratoWave, *tremoloWave, *panWave;    /* 0x1C, the next value; 0, 0, n: go n values on */
    s32 voices;                  /* 0x28, 0x2000000: a sound of the menus */
    u32 pitch;                   /* 0x2C, of the note */
    Fixed slide;                 /* 0x30, added to it */
    u32 flags;                   /* 0x34, TRACK_* */
    u32 vibratoRate;             /* 0x38, frames for each value << 10 */
    s32 vibratoRateStep;
    u32 tremoloRate;             /* 0x40 */
    s32 tremoloRateStep;
    u32 panRate;                 /* 0x48 */
    s32 panRateStep;
    s32 tag;                     /* 0x50, what the sound was started with */
    s32 pitchChange;             /* 0x54, for sounds: a signed byte << 8 */
    s32 pitchChangeStep;
    Fixed volume;                /* 0x5C */
    s32 volumeStep;
    s32 slideStep;               /* 0x64 */
    s32 detune;                  /* 0x68, the difference to `pitch` */
    s32 age;                     /* 0x6C */
    s32 noteVolume, noteVolumeStep;      /* 0x70, each note starts to change the volume so */
    u16 isSound;                 /* 0x78, 0: a track of a song */
    u16 length, gate;            /* 0x7A, frames until the next note, until this one ends */
    u16 instrument;              /* 0x7E */
    u16 panMove;                 /* 0x80, for sounds: from outside */
    u16 panMoveTime;
    u16 place;                   /* 0x84, commands so far, ... */
    u16 loopCount[4], loopPlace[4];
    u16 level, levelTime;        /* 0x96, a second volume */
    u16 pitchChangeTime;         /* 0x9A */
    u16 volumeTime, noteVolumeTime;
    u16 fadeTime;                /* 0xA0 */
    u16 pan, panTime;            /* 0xA2, << 8, 0x80: the middle */
    u16 slideTime;               /* 0xA6 */
    u16 octave;
    u16 slideLength;             /* 0xAA */
    u16 lastKey;
    u16 glide;                   /* 0xAE, 0: off, else so many frames from one note to the next */
    u16 legato;                  /* 0xB0 */
    u16 vibratoDelay, vibratoWait;       /* 0xB2, frames before it starts */
    u16 vibratoRateTime;
    u16 vibratoNext;             /* 0xB8, frames until the next value */
    u16 vibratoShape;            /* number in gWaveShapes */
    u16 vibratoSize;             /* 0xBC, from the depth and the pitch */
    u16 vibratoDepth, vibratoDepthTime, vibratoDepthStep;    /* depth: 0x8000: of the pitch, else of 1/17 of it */
    u16 tremoloDelay, tremoloWait;       /* 0xC4 */
    u16 tremoloRateTime, tremoloNext, tremoloShape;
    u16 tremoloDepth, tremoloDepthTime, tremoloDepthStep;    /* 0xCE */
    u16 panRateTime, panNext, panShape;  /* 0xD4 */
    u16 panDepth, panDepthTime, panDepthStep;
    u16 noiseTime, pitchModTime;         /* 0xE0, frames until they are turned off or on */
    u16 loop;                    /* 0xE4, which of the 4 */
    u16 random;                  /* 0xE6, how much the pitch differs each time */
    s16 oldLength;
    s16 fixedLength;             /* 0xEA, of all notes */
    s16 levelStep;
    s16 panMoveStep;             /* 0xEE */
    u16 fade;                    /* 0xF0, for sounds: volume from outside << 8 */
    s16 fadeStep;
    s16 panStep;                 /* 0xF4 */
    s16 transpose;
    s16 fineTune;                /* 0xF8 */
    s16 key;
    s16 slideBy;                 /* 0xFC, halftones */
    s16 lastTranspose;
    s16 vibrato, tremolo, panWobble;     /* 0x100, what the waves add now */
    s16 pad106;
    Voice voice;                 /* 0x108 */
} SoundTrack;
enum {
    TRACK_VIBRATO = 1, TRACK_TREMOLO = 2, TRACK_PAN_WAVE = 4,
    TRACK_DRUMS = 8,             /* each key is a drum, see Song.drums */
    TRACK_PITCH_MOD = 0x10,      /* the track before this one changes the pitch, ... */
    TRACK_VOLUME_MOD = 0x20,     /* ... the volume */
    TRACK_FULL = 0x40,           /* notes last until the next one */
    TRACK_ZONES = 0x1000,
    TRACK_SECOND = 0x10000,      /* the second track of a sound */
    TRACK_FINISH = 0x100000,     /* a sound that stops only at the end of its loop, ... */
    TRACK_STOPPING = 0x200000,   /* ... and it has to now */
    TRACK_OWN_ATTACK = 0x1000000, TRACK_OWN_SUSTAIN = 0x8000000, TRACK_OWN_RELEASE = 0x10000000,
    /* all that say where the instrument and its envelope come from */
    TRACK_INSTRUMENT = TRACK_DRUMS | TRACK_ZONES | TRACK_OWN_ATTACK | TRACK_OWN_SUSTAIN | TRACK_OWN_RELEASE
};

/* A song that is playing. The masks have one bit for each of the 32 tracks. */
typedef struct {
    u32 flags;                   /* 1: a note had no voice, 2: one was taken from another note */
    u32 tracks;
    u32 important;               /* these get their voices first, ... */
    u32 fixed;                   /* ... these the one with their own number */
    u32 noteOn, notes, cut, noteOff;     /* 0x10, starts now, plays, is not kept by SND_SONG_KEEP, ends now */
    u32 paused;                  /* 0x20, the tracks during a pause */
    s32 tempo, tempoStep, time;
    void *data;                  /* 0x30 */
    u8 *zones;                   /* offsets, then the parts for SoundTrack.zones */
    u8 *drums;                   /* 0x38, 8 bytes each: instrument, key, attack, sustain, release, volume, pan */
    s32 firstVoice;              /* 0x3C, voices before this one are only for `important` */
    u32 noise, reverb, pitchMod; /* 0x40, tracks with it */
    s32 reverbDepth, reverbDepthStep;    /* 0x4C, << 12 */
    Fixed volume;                /* 0x54 */
    s32 volumeStep;
    s16 volumeTime, pad5E;
    Fixed pan;                   /* 0x60, 0x40: the middle */
    s32 panStep;
    s16 panTime, reverbDepthTime;
    u16 tempoTime;
    u16 number;                  /* 0x6E, 0: none */
    u16 value;                   /* for the jumps that depend on it, see songSetValue */
    u16 noiseClock;              /* 0x72 */
    u16 beats, beat;             /* 0x74, beats of a bar, the current one */
    u16 ticks, tick;             /* 0x78, of a beat; 0: do not count */
    u16 bar, pad7E;               /* 0x7C */
} Song;
extern Song *gSong;                     /* the one that is being worked on, */
extern Song gSongMain;                      /* the new one, */
extern Song *gOldSong;                     /* the old one while both are playing, ... */
extern Song gSongKept;                      /* ... or one that songKeep has kept */
extern SoundTrack gSongTracks[32];            /* tracks of the new one, */
extern SoundTrack *gOldSongTracks;               /* of the old one */
typedef struct { s32 volume, step, time, saved; } SongFade;
extern SongFade gOldSongFade;     /* the old one fades out */
extern SoundTrack gSongKeptTracks[32];            /* tracks for gSongKept */
extern s32 gTransposeStep, gTempoStep;           /* steps for gTranspose and gTempoChange, ... */
extern s16 gTransposeTime, gTempoTime;           /* ... frames until they stop changing */
extern s32 gTempoChange;                       /* change of the tempo << 16 */
extern u32 gMutedTracks;                       /* tracks without sound */
extern s32 gSoundMode;                       /* 1: songs pause, 2: sounds do, 4: every frame counts, 0x100: see SND_DOUBLE_BAR */
extern s32 gSongSkips;                       /* so far the song is skipped (songPlayFrom) */
extern Fixed gMasterVolume;                     /* volume of everything */
extern s32 gMasterStep; /* change of the volume of everything */
extern s16 gMasterTime; /* and its frames */
/* The file with the sounds: two offsets for each one (0xFFFF: none), ... */
extern u16 *gSoundOffsets; /* places of the sounds' commands, two each */
extern u8 *gUnusedSoundTable; /* 0x200 bytes between offsets and commands of the sound file; nothing reads it */
extern u16 *gSoundFollows;                      /* ... how many follow that belong to it, ... */
extern u8 *gSoundData;                       /* ... the commands */
extern u8 gTrackDoesNothing[];                      /* the commands of a track that does nothing */

extern SoundTrack gSoundTracks[12];            /* the sounds */
/* Their state; the masks begin with bit 12 as the voices of the SPU that they use. */
typedef struct {
    u32 playing, noteOn, notes, noteOff;
    u32 paused;                  /* 0x10 */
    u32 tempo, time;
    u32 noise, reverb, pitchMod; /* 0x1C */
    u16 noiseClock;              /* 0x28 */
    u32 speed;                   /* 0x2C, see soundSetSpeed */
} SoundState;
extern SoundState gSound;

extern struct {
    s32 flags;                   /* 1: instruments are loading */
    s32 mode;                    /* 1: stereo, 2: mono, 0x100: the old song fades out */
    s32 changed;                 /* 0x10: noise clock, 0x80: depth of the reverb, 0x100: which voices have noise, ... */
} gSoundState;
extern struct { u32 reverb, noise, pitchMod; } gVoiceEffects;   /* the voices with it */
typedef struct { s32 unused0; s16 envelope, pad6; } VoiceState;
extern VoiceState gVoices[24];            /* the voices of the SPU: how loud they are now, 0x7FFF: do not take it */
extern Song *gVoiceSongs[24];                 /* the song that uses them */
extern s16 gPanTable[256];                  /* volume of one side for each pan */

void spuKeyOn(u32 voices);                   /* key on */
void spuKeyOff(u32 voices);                  /* key off */
void spuSetReverbVoices(u32 voices);         /* these have reverb */
void spuSetNoiseVoices(u32 voices);          /* noise */
void spuSetPitchModVoices(u32 voices);       /* pitch modulation */
void SpuSetReverbModeDepth(s16 left, s16 right); /* depth of the reverb */
/* Values of one voice, see sound_voices.c */
void voiceSetVolume(s32 voice, u32 left, u32 right, u32 scale);
void voiceSetPitch(s32 voice, u32 pitch);
void voiceSetStart(s32 voice, u32 start);
void voiceSetLoop(s32 voice, u32 loop);
void voiceSetAttack(s32 voice, s32 rate, u32 mode);
void voiceSetDecay(s32 voice, s32 rate);
void voiceSetSustainLevel(s32 voice, s32 level);
void voiceSetSustainRate(s32 voice, s32 rate, u32 mode);
void voiceSetRelease(s32 voice, s32 rate, u32 mode);

void trackSetInstrument(SoundTrack *track, s32 instrument);
void soundTrackEnd(SoundTrack *sound, u32 bit);      /* it is over */

/* The sound that is played while it is being loaded. */
typedef struct {
    u8 *read;                    /* the next piece */
    s32 unused4, flags;             /* 0x1000000: it has not started yet */
    s32 hwVoices, hwVoice;       /* it needs two */
    u32 total;                   /* 0x14, bytes of all, ... */
    s32 done, unused1C;          /* ... up to here */
    s32 frame, loaded, played;   /* 0x20 */
    u8 *buffer;
    s32 size, readPart;          /* 0x30, a part has 0x1000 bytes */
    u32 part, nparts;            /* the next one that is loaded; how many there are */
    s32 volume;                  /* 0x40, 0x7FFF: all */
    s32 volumeStep, volumeTime;
    u8 unused4C, pan;
    s32 unused50, unused54;
    s32 pitch;                   /* 0x58 */
} SoundStream;
extern SoundStream gSoundStream;
extern s32 gStreamPart;           /* gSoundStream.readPart */

s32 SpuSetTransferMode(s32);
s32 SpuSetTransferStartAddr(s32);
s32 CdMix(void *);

#endif
