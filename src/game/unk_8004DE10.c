#include "common.h"
#include "akao.h"

/* The sound driver: its commands (enum SoundCommand). Each function with SoundArgs is one of them; func_8005134C calls
 * them through the table D_8006C16C. */

#define NVOICES 24
#define VOICE_VOLUME 3
#define VOICE_PITCH  0x10

#define NSOUNDS 12
#define FIRST_SOUND  0x1000          /* bit of D_80089E40[0] in D_8008BEB0 */
#define SOUND_SYSTEM 0x2000000       /* in SoundTrack.voices: it is one of the menus */
#define STOP_OLDEST  0x40000000

extern s32 D_8008E390;               /* halftones for all songs << 16 */
extern s32 D_80089E3C;
extern s32 D_80089E08[NSOUNDS];      /* volume of each sound before SND_ALL_FADE_OUT */
extern s32 D_8006B4E0;               /* event of the driver's timer */
extern SoundArgs D_8008BDD0;
extern void (*D_8006C16C[256])(SoundArgs *args);

extern int DisableEvent(s32 event);
extern int EnableEvent(s32 event);
extern void SpuSetReverb(s32 on);
extern void SpuSetReverbModeType(s32 mode);

/* Instruments 0x20 to 0x5F are in the memory of the SPU twice. A song with flag 0x20 uses the second ones, ... */
u16 func_8004DE10(s32 flags, SoundTrack *track) {
    if ((flags & 0x20) && (u32)(track->instrument - 0x20) < 0x40) {
        track->voice.start += 0x30000;
        track->voice.loop += 0x30000;
        track->instrument += 0x20;
    }
    return track->instrument;
}

/* ... back to the first ones. */
u16 func_8004DE64(s32 flags, SoundTrack *track) {
    if ((flags & 0x20) && (u32)(track->instrument - 0x20) < 0x40) {
        track->voice.start -= 0x30000;
        track->voice.loop -= 0x30000;
        track->instrument -= 0x20;
    }
    return track->instrument;
}

/* Free the voices with a fixed number that the new song needs. If the old one has the same number fixed it keeps it, except
 * when the track is important in the new song and not in the old one. */
void func_8004DEB8(void) {
    Song *old;
    Song *new;
    u32 m, r, v, x, b, k;
    s32 i, n;
    SoundTrack *e;

    old = D_8008ABF8;
    if (old == 0) {
        return;
    }
    new = D_8008BE50;
    x = new->important;
    v = new->fixed;
    k = x & v;
    b = old->important & old->fixed;
    m = old->fixed;
    i = ~k | b;
    m = ~(m & i);
    m &= v;
    m &= 0xFFFFFF;
    r = 0;
    for (i = 0; m != 0; i++) {
        if (m & (1 << i)) {
            n = 0x20;
            e = D_8008ABF4;
            do {
                if (e->voice.hw == i) {
                    e->voice.hw = NVOICES;
                    r |= 1 << i;
                }
                e++;
            } while (--n != 0);
            m &= ~(1 << i);
        }
    }
    D_8008BEB0.noteOff = r | D_8008BEB0.noteOff;
}

/* How many tracks a song has. Not used. */
s32 func_8004DF98(Song *song) {
    s32 n = 0;
    u32 m = 1;
    if (song->tracks != 0) {
        u32 v = song->tracks;
        do {
            if (v & m) {
                n++;
            }
            m <<= 1;
        } while (m != 0 && m <= v);
    }
    return n;
}

/* A new sound: the state of its track. The song tracks get theirs in func_8004E0D0. */
void func_8004DFDC(SoundTrack *track, u8 *commands) {
    track->level = 0x6E00;
    track->volume.w = 0x32000000;
    track->next = commands;
    track->transpose = 0;
    track->fineTune = 0;
    track->glide = 0;
    track->slide.w = 0;
    track->slideBy = 0;
    track->slideTime = 0;
    track->fixedLength = 0;
    track->oldLength = 0;
    track->volumeTime = 0;
    track->detune = 0;
    track->random = 0;
    track->loop = 0;
    track->flags = 0;
    track->panWobble = 0;
    track->legato = 0;
    track->place = 0xFFFF;
    track->voice.scale = 0;
    track->panDepth = 0;
    track->tremoloDepth = 0;
    track->vibratoDepth = 0;
    track->panDepthTime = 0;
    track->tremoloDepthTime = 0;
    track->vibratoDepthTime = 0;
    track->panRateTime = 0;
    track->tremoloRateTime = 0;
    track->vibratoRateTime = 0;
    track->pitchModTime = 0;
    track->noiseTime = 0;
    func_80053E84(track, 0);
}

/* The voices that these tracks have. */
u32 func_8004E084(SoundTrack *arg0, u32 arg1) {
    u32 i;
    u32 r;
    i = 0;
    r = 0;
    for (; i < 32; i++, arg0++) {
        if (arg1 & (1 << i)) {
            u32 v = arg0->voice.hw;
            if (v < 24) {
                r |= 1 << v;
            }
        }
    }
    return r;
}

/* Start a song from its file, only these tracks. */
void func_8004E0D0(SongFile *s, u32 msk) {
    SongFile *p = s;
    u32 act, bit, k;
    u8 *t, *y;
    s32 x, w, m;
    u16 *q;
    SoundTrack *v;
    u32 n;

    D_8008BE50->data = s;
    act = s->tracks;
    if (D_8008ABF8) bit = func_8004E084(D_8008ABF4, D_8008ABF8->tracks);
    else bit = 0;
    m = 0xFFFFFF;
    D_8008BEB0.noteOff |= ~bit & (~(D_8008BEB0.playing | D_8008E3A8.hwVoices) & m);
    D_8008BE50->noteOff = 0;
    D_8008BE50->w18 = 0;
    if (D_8008E404 & 1) {
        D_8008BE50->tracks = 0;
        D_8008BE50->paused |= act & msk;
    } else {
        D_8008BE50->paused = 0;
        D_8008BE50->tracks |= act & msk;
    }
    D_8008BE50->important = p->important;
    D_8008BE50->fixed = p->fixed;
    D_8008BE50->flags &= ~0x33;
    x = p->zones;
    t = 0;
    y = (u8 *)p + (x + 0x30);
    if (x) t = y;
    D_8008BE50->zones = t;
    x = p->drums;
    t = 0;
    y = (u8 *)p + (x + 0x34);
    if (x) t = y;
    D_8008BE50->drums = t;
    D_8008BE50->firstVoice = 0;
    bit = D_80089E3C = 1;
    n = 0;
    v = D_80087980;
    q = s->starts;
    for (; n < 0x20; n++) {
        if (act & bit & msk) {
            k = 4;
            v->next = (u8 *)q + *q;
            q++;
            if (D_8008E404 & 0x100) k = 0x1E4;
            v->gate = 2; v->level = 0x7F00; v->volume.w = 0x3FFF0000; v->fade = 0x4000; v->length = k;
            v->fineTune = 0; v->transpose = 0; v->glide = 0; v->slide.w = 0; v->slideBy = 0; v->slideTime = 0;
            v->fixedLength = 0; v->oldLength = 0; v->pan = 0x8000; v->panTime = 0; v->glide = 0; v->fadeTime = 0;
            v->volumeTime = 0; v->detune = 0; v->noteVolumeTime = 0; v->random = 0; v->legato = 0; v->panWobble = 0;
            v->loop = 0; v->flags = ((D_8008BE50->fixed & bit) == 0) << 6; v->panDepth = 0; v->tremoloDepth = 0;
            v->vibratoDepth = 0; v->panDepthTime = 0; v->tremoloDepthTime = 0; v->vibratoDepthTime = 0;
            v->panRateTime = 0; v->tremoloRateTime = 0; v->vibratoRateTime = 0; v->pitchModTime = 0;
            v->noiseTime = 0;
            func_80053E84(v, 0);
        } else {
            if ((act & bit) && !(bit & msk)) q++;
            v->length = 3;
            v->gate = 1;
            v->next = D_8006B5D4;
            v->voice.changed |= 0x4400;
            v->voice.adsr2 = (v->voice.adsr2 & 0xFFE0) | 5;
        }
        v->voice.hw = NVOICES;
        act &= ~bit;
        v++;
        bit <<= 1;
    }
    D_8008BE50->tempo = 0xFFFF0000;
    D_8008BE50->time = 1;
    D_8008BE50->tempoTime = 0;
    D_8008BE50->reverbDepth = 0;
    D_8008BE50->reverbDepthTime = 0;
    D_8008BE50->reverbDepthStep = 0;
    D_8008E398.changed = 0;
    D_8008BE50->h7A = 0;
    D_8008BE50->h78 = 0;
    D_8008BE50->h76 = 0;
    D_8008BE50->h7C = 0;
    D_8008BE50->noise = 0;
    D_8008BE50->reverb = 0;
    D_8008BE50->pitchMod = 0;
    D_8008BE50->value = 0;
    D_8008BE50->notes = 0;
    D_8008BE50->noteOn = 0;
    D_8008E398.changed |= 0x100;
}

/* Stop a song; number: only if it is this one, 0: always. */
void func_8004E464(Song *arg0, SoundTrack *arg1, u32 arg2) {
    if (arg0->tracks != 0 && (arg2 == 0 || arg2 == arg0->number)) {
        u32 i;
        Song **s;
        arg0->noteOff = -1;
        for (i = 32; i != 0; i--) {
            arg1->length = 3;
            arg1->gate = 1;
            arg1->next = D_8006B5D4;
            arg1++;
        }
        arg0->number = 0;
        arg0->notes = 0;
        arg0->noteOn = 0;
        s = D_8008E408;
        for (i = 0; i < 24; i++, s++) {
            if (*s == arg0) {
                *s = NULL;
                func_8004BF5C(i, 5, 3);
            }
        }
    }
}

/* Some sounds play to the end of their loop first. */
#define STOP_SOUND(ch, bit)                 \
    if (ch->flags & TRACK_FINISH) {         \
        ch->flags |= TRACK_STOPPING;        \
    } else {                                \
        D_8008BEB0.noteOff |= bit;          \
        func_80053EBC(ch, bit);             \
        ch->flags = 0;                      \
    }

/* Stop sounds. flags: voices as for SND_PLAY; negative: sound `id` (0 to 11) and the next one; STOP_OLDEST;
 * 0: those with the tag `id`, -1: all with a negative tag (they come from an address). */
void func_8004E538(s32 id, s32 flags) {
    u32 bit = FIRST_SOUND;
    SoundTrack *ch = D_80089E40;
    u32 mask = D_8008BEB0.playing | D_8008BEB0.paused;
    u32 i;
    s32 max;
    if (flags & 0x0FFFFFFF) {
        for (i = 0; i < NSOUNDS; i++, ch++, bit <<= 1) {
            if ((mask & bit) && (ch->voices & flags)) {
                STOP_SOUND(ch, bit)
            }
        }
    } else if (flags < 0) {
        ch = &D_80089E40[id];
        bit <<= id;
        if (mask & bit) {
            func_8004E538(ch->tag, 0);
        }
        bit <<= 1;
        ch++;
        if (mask & bit) {
            func_8004E538(ch->tag, 0);
        }
        return;
    } else if (flags & STOP_OLDEST) {
        for (i = 0; i < NSOUNDS; i++, ch++, bit <<= 1) {
            if (ch->voices != 0) {
                mask &= ~bit;
            }
        }
        ch = D_80089E40;
        bit = FIRST_SOUND;
        max = 0;
        for (i = 0; i < NSOUNDS; i++, ch++, bit <<= 1) {
            if ((mask & bit) && max < ch->age) {
                max = ch->age;
            }
        }
        ch = D_80089E40;
        bit = FIRST_SOUND;
        for (i = 0; i < NSOUNDS; i++, ch++, bit <<= 1) {
            if ((mask & bit) && max == ch->age) {
                STOP_SOUND(ch, bit)
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, ch++, bit <<= 1) {
            if (mask & bit) {
                if (id == -1) {
                    if (ch->tag < 0) {
                        STOP_SOUND(ch, bit)
                    }
                } else if (ch->tag == id) {
                    STOP_SOUND(ch, bit)
                }
            }
        }
    }
    D_8008E398.changed |= 0x110;
}

/* Put a sound in this track. During a pause it has to wait. */
void func_8004E898(SoundTrack *o, SoundArgs *args, u32 m, u8 *commands) {
    u32 i;

    o->tag = args->a0;
    o->voices = args->a1;
    o->panMove = (u8)args->a2 << 8;
    o->pan = 0x8000;
    o->panMoveTime = 0;
    o->panTime = 0;
    o->fade = ((u16)args->a3 & 0x7F) << 8;
    o->fadeTime = 0;
    o->length = 2;
    o->gate = 1;
    o->isSound = 1;
    o->age = -2;
    o->pitchChange = 0;
    o->pitchChangeTime = 0;
    func_8004DFDC(o, commands);
    D_8008E408[o->voice.hw] = 0;
    func_8004BF5C(o->voice.hw, 5, 3);
    D_8008BEB0.playing |= m;
    D_8008BEB0.noteOff |= m;
    m = ~m;
    D_8008BEB0.noteOn &= m;
    D_8008BEB0.notes &= m;
    D_8008BEB0.noise &= m;
    D_8008BEB0.reverb &= m;
    D_8008BEB0.pitchMod &= m;
    if (D_8008E404 & 2) {
        m = FIRST_SOUND;
        o = D_80089E40;
        for (i = NSOUNDS; i != 0; i--, o++, m <<= 1) {
            u32 f = D_8008BEB0.playing;

            if ((f & m) && !(o->voices & SOUND_SYSTEM)) {
                D_8008BEB0.playing = f & ~m;
                D_8008BEB0.paused |= m;
            }
        }
    }
}

/* Take a voice away from the song. */
void func_8004EA34(SoundTrack *arg0, u32 arg1) {
    u32 i;
    Song *cur;
    u32 k;
    if (arg1 < 24) {
        for (i = 0, k = 24, cur = D_8008BE50; i < 32; i++, arg0++) {
            if (arg0->voice.hw == arg1) {
                arg0->voice.hw = k;
                cur->notes &= ~(1 << i);
            }
        }
    }
}

/* Play a sound: it has one or two tracks with these commands (0: none). keep: do not stop others with the same voices. It
 * looks from the last track to the first for a free one, for two they have to be neighbours; if there is none the oldest
 * sound has to stop. */
void func_8004EA90(SoundArgs *args, u8 *first, u8 *second, s32 keep) {
    SoundTrack *p;
    u32 bit, m;
    s32 i;

    if (first == 0 && second == 0) {
        return;
    }
    if (keep == 0 && args->a1 != 0) {
        func_8004E538(0, args->a1);
    }
    do {
        p = &D_80089E40[11];
        bit = 0x800000;
        m = D_8008BEB0.playing | D_8008BEB0.paused | D_8008E3A8.hwVoices;
        if (first != 0 && second != 0) {
            p--;
            bit = 0x400000;
            i = 11;
            while (1) {
                if (!(m & (bit | (bit << 1)))) {
                    break;
                }
                i--;
                p--;
                bit >>= 1;
                if (i == 0) {
                    goto none;
                }
            }
        } else {
            i = 12;
        lp:
            if (m & bit) {
                i--;
                p--;
                bit >>= 1;
                if (i != 0) {
                    goto lp;
                }
            }
        }
        if (i == 0) {
        none:
            func_8004E538(0, STOP_OLDEST);
            if (m == (D_8008BEB0.playing | D_8008BEB0.paused | D_8008E3A8.hwVoices)) {
                return;
            }
        }
    } while (i == 0);
    if (first != 0) {
        func_8004E898(p, args, bit, first);
        func_8004EA34(D_80087980, p->voice.hw);
    }
    if (second != 0) {
        if (first != 0) {
            p++;
            bit <<= 1;
        }
        func_8004E898(p, args, bit, second);
        func_8004EA34(D_80087980, p->voice.hw);
        if (first != 0) {
            p->flags |= TRACK_SECOND;
        }
    }
    D_8008E398.changed |= 0x110;
}

#define OFFSET(i) (D_8008BE1C[i] != 0xFFFF ? D_8008BE28 + D_8008BE1C[i] : 0)
/* The commands of a sound: for its two tracks. */
void func_8004EC88(u8 **first, u8 **second, u32 sound) {
    sound &= 0x3FF;
    sound <<= 1;
    *first = OFFSET(sound);
    sound++;
    *second = OFFSET(sound);
}

/* Everything about the volume of the song has to be calculated again, ... */
void func_8004ED00(Song *song, SoundTrack *ch) {
    u32 mask;
    s32 bit;
    if (song->tracks != 0) {
        mask = song->tracks;
        bit = 1;
        do {
            if (mask & bit) {
                ch->voice.changed |= VOICE_VOLUME;
                mask ^= bit;
            }
            ch++;
            bit <<= 1;
        } while (mask != 0);
    }
}

/* ... of the sounds. */
void func_8004ED48(void) {
    u32 m;
    u32 bit;
    SoundTrack *p;
    if (D_8008BEB0.playing != 0) {
        m = D_8008BEB0.playing;
        bit = FIRST_SOUND;
        p = D_80089E40;
        do {
            if (m & bit) {
                m ^= bit;
                p->voice.changed |= VOICE_VOLUME;
            }
            p++;
            bit <<= 1;
        } while (m != 0);
    }
}

/* Go on with the song that was kept. base: where its file is now, all addresses in it move with it. swap: keep the
 * current one in return. */
void func_8004ED9C(s32 base, s32 restore) {
    SoundTrack *s;
    u8 *dflt;
    s32 i, old, active, k;
    s32 mask;
    Song *p, *r;
    SoundState *q;

    if (restore == 0) {
        func_80051F44(&D_8008AD48, D_8008BE50, sizeof(Song));
        func_80051F44(D_8008BF08, D_80087980, sizeof(D_8008BF08));
    } else {
        func_80051FC4(&D_8008AD48, D_8008BE50, sizeof(Song));
        func_80051FC4(D_8008BF08, D_80087980, sizeof(D_8008BF08));
    }
    s = D_80087980;
    i = 0x20;
    mask = 1;
    do { /* FAKE: only steers the instruction order */
        p = D_8008BE50;
    } while (0);
    dflt = D_8006B5D4;
    do { /* FAKE: only steers the instruction order */
        old = (s32)p->data;
        p->flags &= ~0x30;
        p->data = (void *)base;
        p->noteOn = 0;
        D_8008E398.changed |= 0x90;
        base -= old;
    } while (0);
    active = p->tracks;
    p->zones += base;
    p->drums += base;
    p->noteOn = p->notes;
    do {
        if (active & mask) {
            s->next += base;
            s->zones += base;
            s->loops[0] += base;
            s->loops[1] += base;
            s->loops[2] += base;
            s->loops[3] += base;
            s->length += 2;
            s->gate += 2;
            s->voice.changed |= 0x1FF93;
            func_8004DE10(D_8008BE50->flags, s);
        } else {
            s->length = 4;
            s->gate = 2;
            s->next = dflt;
        }
        s->voice.hw = NVOICES;
        i--;
        s++;
        mask <<= 1;
    } while (i != 0);
    if (D_8008ABF8 != 0) {
        active = func_8004E084(D_8008ABF4, D_8008ABF8->tracks & D_8008ABF8->important);
    } else {
        active = 0;
    }
    k = 0xFFFFFF;
    r = D_8008BE50;
    r->noteOff = 0;
    D_8008AD48.number = 0;
    q = &D_8008BEB0;
    q->noteOff |= ~active & (~(q->playing | D_8008E3A8.hwVoices) & k);
    D_8008E398.changed |= 0x100;
    if (D_8008E404 & 1) {
        r->paused = r->tracks;
        r->tracks = 0;
    }
}

/* SND_SONG */
void func_8004F04C(SoundArgs *args) {
    if (D_8008AD48.number != 0 && D_8008AD48.number == args->a2) {
        func_8004ED9C(args->a0, 0);
    } else {
        func_8004E0D0((SongFile *)args->a0, -1);
        D_8008BE50->number = args->a2;
    }
}

/* SND_SONG_TRACKS */
void func_8004F0C8(SoundArgs *args) {
    if (D_8008AD48.number != 0 && D_8008AD48.number == args->a2) {
        func_8004ED9C(args->a0, 0);
    } else {
        func_8004E0D0((SongFile *)args->a0, args->a3);
        D_8008BE50->number = args->a2;
    }
}

/* SND_SONG_KEEP */
void func_8004F148(void) {
    if (D_8008BE50->tracks != 0) {
        u32 i;
        SoundTrack *c;

        func_80051F44(D_8008BE50, &D_8008AD48, sizeof(Song));
        func_80051F44(D_80087980, D_8008BF08, sizeof(D_8008BF08));
        for (i = 0, c = D_8008BF08; i < 32u; i++, c++) {
            func_8004DE64(D_8008AD48.flags, c);
        }
        D_8008AD48.notes &= ~D_8008AD48.w18;
    }
}

/* SND_SONG_VOLUME */
void func_8004F1F0(SoundArgs *args) {
    Song *b = D_8008BE50;
    s32 v;
    if (b->tracks != 0) {
        if (D_8008ABF8 == NULL || D_8008ABF8->number == 0) {
            D_8008ABF8 = &D_8008AD48;
            D_8008ABF4 = D_8008BF08;
            func_80051F44(b, &D_8008AD48, sizeof(Song));
            func_80051F44(D_80087980, D_8008ABF4, sizeof(D_8008BF08));
        }
    }
    func_8004E0D0((SongFile *)args->a0, -1);
    {
        Song *c = D_8008BE50;
        c->volume.w = (args->a4 & 0x7F) << 16;
        c->volumeTime = 0;
        c->number = args->a2;
    }
    func_8004DEB8();
}

/* SND_SONG_CROSSFADE */
void func_8004F2B8(SoundArgs *args) {
    if (D_8008AD48.number != 0 && D_8008AD48.number == args->a2) {
        func_8004ED9C(args->a0, 1);
        D_8008ABF8 = &D_8008AD48;
        D_8008ABF4 = D_8008BF08;
    } else {
        if (D_8008BE50->tracks != 0 && (D_8008ABF8 == 0 || D_8008ABF8->number == 0)) {
            D_8008ABF8 = &D_8008AD48;
            D_8008ABF4 = D_8008BF08;
            func_80051F44(D_8008BE50, &D_8008AD48, sizeof(Song));
            func_80051F44(D_80087980, D_8008ABF4, sizeof(D_8008BF08));
        }
        func_8004E0D0((SongFile *)args->a0, -1);
        D_8008BE50->number = args->a2;
    }
    if (D_8008ABF8 != 0) {
        s32 n = args->a4;
        s32 t = (s32)0xFF808000 / n;

        D_8008BE58.volume = 0x7F8000;
        D_8008BE58.time = n;
        D_8008BE58.step = t;
        D_8008E398.mode |= 0x100;
    }
    D_8008BE50->volume.w = 0;
    D_8008BE50->volumeTime = args->a4;
    D_8008BE50->volumeStep = (u32)(((args->a5 & 0x7F) | 0x8000) << 16) / (u32)args->a4;
    func_8004DEB8();
}

/* SND_SONG_FROM */
void func_8004F484(SoundArgs *args) {
    s32 r;
    func_8004F04C(args);
    if (args->a3 == 0) {
        r = 0;
    } else {
        r = args->a3 - 1;
    }
    D_8008BE18 = r;
}

/* SND_PLAY_SYSTEM_DATA */
void func_8004F4C4(SoundArgs *args) {
    u8 *a = (u8 *)args->a0;
    u8 *b = (u8 *)args->a1;
    args->a0 = 0x400;
    args->a1 = 0x1000000;
    args->a2 = 0x80;
    args->a3 = 0x7F;
    args->a4 = 0;
    func_8004EA90(args, a, b, 0);
}

/* SND_PLAY_SYSTEM */
void func_8004F510(SoundArgs *args) {
    u8 *a;
    u8 *b;
    u32 n = D_8008E388[args->a0];
    s32 i;
    args->a1 = SOUND_SYSTEM;
    args->a2 = 0x80;
    args->a3 = 0x7F;
    args->a4 = 0;
    func_8004EC88(&a, &b, args->a0);
    func_8004EA90(args, a, b, 0);
    if (n != 0) {
        i = 1;
        do {
            func_8004EC88(&a, &b, args->a0 + i);
            n--;
            func_8004EA90(args, a, b, 1);
            i++;
        } while (n != 0);
    }
}

/* SND_PLAY */
void func_8004F5D8(SoundArgs *args) {
    u8 *a;
    u8 *b;
    u32 n = D_8008E388[args->a0];
    s32 i;
    args->a4 = 0;
    func_8004EC88(&a, &b, args->a0);
    func_8004EA90(args, a, b, 0);
    if (n != 0) {
        i = 1;
        do {
            func_8004EC88(&a, &b, args->a0 + i);
            n--;
            func_8004EA90(args, a, b, 1);
            i++;
        } while (n != 0);
    }
}

/* SND_PLAY_DATA */
void func_8004F688(SoundArgs *args) {
    u8 *h = (u8 *)args->a0;
    s32 *tbl;
    s32 n;
    u8 *base;
    u16 *p;
    u8 *a;
    u8 *b;
    args->a4 = 0;
    tbl = (s32 *)(h + 0x10);
    n = *(s32 *)(h + 4);
    base = (u8 *)tbl + n * 4;
    p = (u16 *)(base + *(s32 *)(h + 0x10));
    if (*p != 0xFFFF) {
        a = (u8 *)(*p + (s32)p) + 4;
    } else {
        a = NULL;
    }
    p++;
    if (*p != 0xFFFF) {
        b = (u8 *)(*p + (s32)p) + 2;
    } else {
        b = NULL;
    }
    func_8004EA90(args, a, b, 0);
    for (n--; n != 0; n--) {
        tbl++;
        p = (u16 *)(base + *tbl);
        if (*p != 0xFFFF) {
            a = (u8 *)(*p + (s32)p) + 4;
        } else {
            a = NULL;
        }
        p++;
        if (*p != 0xFFFF) {
            b = (u8 *)(*p + (s32)p) + 2;
        } else {
            b = NULL;
        }
        func_8004EA90(args, a, b, 1);
    }
}

/* SND_STOP */
void func_8004F7A8(SoundArgs *args) {
    func_8004E538(args->a0, args->a1);
}

/* SND_SONG_SET_VOLUME */
void func_8004F7D4(SoundArgs *args) {
    u32 v = args->a0;
    Song *b;
    if (v == 0 || v == D_8008BE50->number) {
        D_8008BE50->volume.w = (args->a1 & 0x7F) << 16;
        D_8008BE50->volumeTime = 0;
        func_8004ED00(D_8008BE50, D_80087980);
    } else {
        b = D_8008ABF8;
        if (b != NULL && v != 0 && v == b->number) {
            s32 t;
            SoundTrack *c = D_8008ABF4;
            t = (args->a1 & 0x7F) << 16;
            b->volumeTime = 0;
            b->volume.w = t;
            func_8004ED00(b, c);
        }
    }
}

/* SND_SONG_FADE */
void func_8004F888(SoundArgs *args) {
    s32 n = 1;
    Song *ch;
    s32 v;
    s32 cur;
    s32 song;
    if (args->a1 != 0) {
        n = args->a1;
    }
    v = ((args->a2 & 0x7F) << 16) | 0x8000;
    song = args->a0;
    if (song == 0 || song == D_8008BE50->number) {
        cur = D_8008BE50->volume.w;
        cur &= 0xFFFF0000;
        cur |= 0x8000;
        v -= cur;
        v /= n;
        D_8008BE50->volumeTime = n;
        D_8008BE50->volume.w = cur;
        D_8008BE50->volumeStep = v;
        func_8004ED00(D_8008BE50, D_80087980);
    } else {
        ch = D_8008ABF8;
        if (ch != NULL && song != 0 && song == ch->number) {
            cur = ch->volume.w;
            cur &= 0xFFFF0000;
            cur |= 0x8000;
            v -= cur;
            v /= n;
            ch->volumeTime = n;
            ch->volume.w = cur;
            ch->volumeStep = v;
            func_8004ED00(ch, D_8008ABF4);
        }
    }
}

/* SND_SONG_FADE_FROM */
void func_8004F9C4(SoundArgs *args) {
    s32 n = 1;
    Song *ch;
    SoundTrack *tbl;
    s32 v;
    if (args->a1 != 0) {
        n = args->a1;
    }
    if (args->a0 == 0 || args->a0 == D_8008BE50->number) {
        ch = D_8008BE50;
        tbl = D_80087980;
    } else if (D_8008ABF8 != NULL && args->a0 != 0 && args->a0 == D_8008ABF8->number) {
        ch = D_8008ABF8;
        tbl = D_8008ABF4;
    } else {
        return;
    }
    v = ((args->a2 & 0x7F) << 16) | 0x8000;
    ch->volume.w = v;
    ch->volumeStep = ((((args->a3 & 0x7F) << 16) | 0x8000) - v) / n;
    ch->volumeTime = n;
    func_8004ED00(ch, tbl);
}

/* SND_SONG_PAN */
void func_8004FAC4(SoundArgs *args) {
    u32 v = args->a0;
    Song *b;
    if (v == 0 || v == D_8008BE50->number) {
        D_8008BE50->pan.w = (args->a1 & 0x7F) << 16;
        D_8008BE50->panTime = 0;
        func_8004ED00(D_8008BE50, D_80087980);
    } else {
        b = D_8008ABF8;
        if (b != NULL && v != 0 && v == b->number) {
            s32 t;
            SoundTrack *c = D_8008ABF4;
            t = (args->a1 & 0x7F) << 16;
            b->panTime = 0;
            b->pan.w = t;
            func_8004ED00(b, c);
        }
    }
}

/* SND_SONG_PAN_FADE */
void func_8004FB78(SoundArgs *args) {
    s32 t = 1;
    s32 v;
    Song *p;

    if (args->a1 != 0) {
        v = args->a1;
        t = v;
    }
    v = (args->a2 & 0x7F) << 16;
    if (args->a0 == 0 || args->a0 == D_8008BE50->number) {
        p = D_8008BE50;
        v -= p->pan.w;
v /= t;
        p->panStep = v;
p->panTime = t;
        func_8004ED00(p, D_80087980);
    } else {
        p = D_8008ABF8;
        if (p != 0 && args->a0 != 0 && args->a0 == p->number) {
            v -= p->pan.w;
v /= t;
                p->panStep = v;
p->panTime = t;
            func_8004ED00(p, D_8008ABF4);
        }
    }
}

/* SND_MASTER */
void func_8004FC98(SoundArgs *args) {
    D_8008BE6C = 0;
    D_8008BF00.w = (u16)args->a0 << 16;
    func_80051F24();
}

/* SND_MASTER_FADE */
void func_8004FCCC(SoundArgs *args) {
    s32 d = 1;
    s32 q;
    if (args->a0 != 0) {
        d = args->a0;
    }
    q = (((u16)args->a1 << 16) - D_8008BF00.w) / d;
    D_8008BE6C = d;
    D_8008BE68 = q;
}

/* SND_MASTER_FADE_FROM */
void func_8004FD34(SoundArgs *args) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (args->a0 != 0) {
        d = args->a0;
    }
    q = (((u16)args->a2 << 16) - (t = (u16)args->a1 << 16)) / d;
    D_8008BE6C = d;
    D_8008BF00.w = t;
    D_8008BE68 = q;
}

/* SND_VOLUME */
void func_8004FDA4(SoundArgs *args) {
    SoundTrack *p = D_80089E40;
    u32 m = D_8008BEB0.playing;
    u32 bit = FIRST_SOUND;
    u32 i;
    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->voices & args->a1)) {
                s32 v = (u16)args->a2;
                u32 w = p->voice.changed;
                p->fadeTime = 0;
                p->fade = (v & 0x7F) << 8;
                p->voice.changed = w | VOICE_VOLUME;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && p->tag == args->a0) {
                s32 v = (u16)args->a2;
                u32 w = p->voice.changed;
                p->fadeTime = 0;
                p->fade = (v & 0x7F) << 8;
                p->voice.changed = w | VOICE_VOLUME;
            }
        }
    }
}

/* SND_VOLUME_FADE */
void func_8004FE8C(SoundArgs *args) {
    SoundTrack *p = D_80089E40;
    u32 bit = FIRST_SOUND;
    u32 m = D_8008BEB0.playing;
    u32 i;
    s16 t;

    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->voices & args->a1)) {
                t = 1;
                if (args->a2 != 0) {
                    t = args->a2;
                }
                p->fadeStep = (s16)(((args->a3 & 0x7F) << 8) - p->fade) / t;
                p->fadeTime = t;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && p->tag == args->a0) {
                t = 1;
                if (args->a2 != 0) {
                    t = args->a2;
                }
                p->fadeStep = (s16)(((args->a3 & 0x7F) << 8) - p->fade) / t;
                p->fadeTime = t;
            }
        }
    }
}

/* SND_ALL_VOLUME */
void func_8005000C(SoundArgs *args) {
    u32 bit = FIRST_SOUND;
    u32 m = D_8008BEB0.playing;
    u32 i;
    SoundTrack *p = D_80089E40;
    for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
        if ((m & bit) && !(p->voices & SOUND_SYSTEM)) {
            p->fade = ((u16)args->a0 & 0x7F) << 8;
            p->fadeTime = 0;
            p->voice.changed |= VOICE_VOLUME;
        }
    }
}

/* SND_ALL_VOLUME_FADE */
void func_80050088(SoundArgs *args) {
    u32 mask = FIRST_SOUND;
    s32 active = D_8008BEB0.playing;
    u32 i;
    SoundTrack *ch = D_80089E40;
    s16 n;
    for (i = 0; i < NSOUNDS; i++, ch++, mask <<= 1) {
        if ((active & mask) && !(ch->voices & SOUND_SYSTEM)) {
            n = 1;
            if (args->a0 != 0) {
                n = args->a0;
            }
            ch->fadeStep = (s16)((((u16)args->a1 & 0x7F) << 8) - ch->fade) / n;
            ch->fadeTime = n;
        }
    }
}

/* SND_PAN */
void func_80050150(SoundArgs *args) {
    SoundTrack *p = D_80089E40;
    u32 m = D_8008BEB0.playing;
    u32 bit = FIRST_SOUND;
    u32 i;
    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->voices & args->a1)) {
                s32 v = (u8)args->a2;
                u32 w = p->voice.changed;
                p->panMoveTime = 0;
                p->panMove = v << 8;
                p->voice.changed = w | VOICE_VOLUME;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && p->tag == args->a0) {
                s32 v = (u8)args->a2;
                u32 w = p->voice.changed;
                p->panMoveTime = 0;
                p->panMove = v << 8;
                p->voice.changed = w | VOICE_VOLUME;
            }
        }
    }
}

/* SND_PAN_FADE */
void func_80050230(SoundArgs *args) {
    SoundTrack *p = D_80089E40;
    u32 bit = FIRST_SOUND;
    u32 m = D_8008BEB0.playing;
    u32 i;
    s16 t;

    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->voices & args->a1)) {
                t = 1;
                if (args->a2 != 0) {
                    t = args->a2;
                }
                p->panMoveStep = (s16)(((u8)args->a3 << 8) - p->panMove) / t;
                p->panMoveTime = t;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && p->tag == args->a0) {
                t = 1;
                if (args->a2 != 0) {
                    t = args->a2;
                }
                p->panMoveStep = (s16)(((u8)args->a3 << 8) - p->panMove) / t;
                p->panMoveTime = t;
            }
        }
    }
}

/* SND_ALL_PAN */
void func_800503A8(SoundArgs *args) {
    u32 bit = FIRST_SOUND;
    u32 m = D_8008BEB0.playing;
    u32 i;
    SoundTrack *p = D_80089E40;
    for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
        if ((m & bit) && !(p->voices & SOUND_SYSTEM)) {
            p->panMove = (u8)args->a0 << 8;
            p->panMoveTime = 0;
            p->voice.changed |= VOICE_VOLUME;
        }
    }
}

/* SND_ALL_PAN_FADE */
void func_80050420(SoundArgs *args) {
    s32 bit = FIRST_SOUND;
    s32 on = D_8008BEB0.playing;
    u32 i;
    SoundTrack *c;

    for (i = 0, c = D_80089E40; i < NSOUNDS; i++, c++, bit <<= 1) {
        if ((on & bit) && !(c->voices & SOUND_SYSTEM)) {
            s16 k = args->a0 != 0 ? args->a0 : 1;
            s16 t = ((u8)args->a1 << 8) - c->panMove;

            t /= k;
            c->panMoveStep = t;
            c->panMoveTime = k;
        }
    }
}

/* SND_PITCH */
void func_800504E4(SoundArgs *args) {
    SoundTrack *p = D_80089E40;
    u32 m = D_8008BEB0.playing;
    u32 bit = FIRST_SOUND;
    u32 i;
    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->voices & args->a1)) {
                s32 v = (u8)args->a2;
                u32 w = p->voice.changed;
                p->pitchChangeTime = 0;
                p->pitchChange = v << 8;
                p->voice.changed = w | VOICE_PITCH;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && p->tag == args->a0) {
                s32 v = (u8)args->a2;
                u32 w = p->voice.changed;
                p->pitchChangeTime = 0;
                p->pitchChange = v << 8;
                p->voice.changed = w | VOICE_PITCH;
            }
        }
    }
}

/* SND_PITCH_FADE */
void func_800505C4(SoundArgs *args) {
    SoundTrack *t = D_80089E40;
    u32 f = D_8008BEB0.playing;
    u32 m = FIRST_SOUND;
    u32 i;
    s16 n, q;

    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, t++, m <<= 1) {
            if (f & m) {
                if (t->voices & args->a1) {
                    n = 1;
                    if (args->a2 != 0) {
                        n = args->a2;
                    }
                    t->pitchChangeStep = (s16)((s16)(((u8)args->a3 << 8) - t->pitchChange) / n);
                    t->pitchChangeTime = n;
                }
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, t++, m <<= 1) {
            if (f & m) {
                if (t->tag == args->a0) {
                    n = 1;
                    if (args->a2 != 0) {
                        n = args->a2;
                    }
                    t->pitchChangeStep = (s16)((s16)(((u8)args->a3 << 8) - t->pitchChange) / n);
                    t->pitchChangeTime = n;
                }
            }
        }
    }
}

/* SND_ALL_PITCH */
void func_8005074C(SoundArgs *args) {
    s32 i;
    SoundTrack *p = D_80089E40;
    for (i = NSOUNDS; i != 0; i--, p++) {
        if (!(p->voices & SOUND_SYSTEM)) {
            p->pitchChange = (u8)args->a0 << 8;
            p->pitchChangeTime = 0;
            p->voice.changed |= VOICE_PITCH;
        }
    }
}

/* SND_ALL_PITCH_FADE */
void func_800507A4(SoundArgs *args) {
    s32 bit = FIRST_SOUND;
    s32 on = D_8008BEB0.playing;
    u32 i;
    SoundTrack *c = D_80089E40;

    for (i = 0; i < NSOUNDS; i++, c++, bit <<= 1) {
        if ((on & bit) && !(c->voices & SOUND_SYSTEM)) {
            s16 k = args->a0 != 0 ? args->a0 : 1;
            s16 t = ((u8)args->a1 << 8) - c->pitchChange;

            c->pitchChangeStep = (s16)(t / k);
            c->pitchChangeTime = k;
        }
    }
}

/* SND_TEMPO */
void func_80050870(SoundArgs *args) {
    s32 v = (s8)args->a0;
    D_8008ADCA = 0;
    D_8008E394 = v << 16;
}

/* SND_TEMPO_FADE */
void func_8005088C(SoundArgs *args) {
    s32 d = 1;
    s32 q;
    if (args->a0 != 0) {
        d = args->a0;
    }
    q = (((s8)args->a1 << 16) - D_8008E394) / d;
    D_8008ADCA = d;
    D_8008AD44 = q;
}

/* SND_TEMPO_FADE_FROM. Bug: it tests the wrong argument: a time of 0 frames divides by 0, and from 0 it takes 1 frame. */
void func_800508F4(SoundArgs *args) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (args->a1 != 0) {
        d = args->a0;
    }
    t = (s8)args->a1 << 16;
    D_8008E394 = t;
    q = (((s8)args->a2 << 16) - t) / d;
    D_8008ADCA = d;
    D_8008AD44 = q;
}

/* SND_TRANSPOSE */
void func_80050968(SoundArgs *args) {
    s32 v = (s8)args->a0;
    D_8008ADC8 = 0;
    D_8008E390 = v << 16;
}

/* SND_TRANSPOSE_FADE */
void func_80050984(SoundArgs *args) {
    s32 d = 1;
    s32 q;
    if (args->a0 != 0) {
        d = args->a0;
    }
    q = (((s8)args->a1 << 16) - D_8008E390) / d;
    D_8008ADC8 = d;
    D_8008AD40 = q;
}

/* SND_TRANSPOSE_FADE_FROM. The same bug. */
void func_800509EC(SoundArgs *args) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (args->a1 != 0) {
        d = args->a0;
    }
    t = (s8)args->a1 << 16;
    D_8008E390 = t;
    q = (((s8)args->a2 << 16) - t) / d;
    D_8008ADC8 = d;
    D_8008AD40 = q;
}

/* SND_ALL_STOP_SONGS */
void func_80050A60(void) {
    func_8004E464(D_8008BE50, D_80087980, 0);
    if (D_8008ABF8 != NULL) {
        func_8004E464(D_8008ABF8, D_8008ABF4, 0);
    }
}

/* SND_SONG_STOP */
void func_80050AB0(SoundArgs *args) {
    func_8004E464(D_8008BE50, D_80087980, args->a0);
    if (D_8008ABF8 != NULL && args->a0 != 0) {
        func_8004E464(D_8008ABF8, D_8008ABF4, args->a0);
    }
}

/* SND_ALL_STOP_SOUNDS */
void func_80050B18(void) {
    SoundTrack *p = D_80089E40;
    u32 bit = FIRST_SOUND;
    u32 i;
    for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
        if ((D_8008BEB0.playing & bit) && !(p->voices & SOUND_SYSTEM)) {
            D_8008BEB0.noteOff |= bit;
            func_80053EBC(p, bit);
            p->flags = 0;
        }
    }
    D_8008E398.changed |= 0x110;
}

/* SND_STEREO */
void func_80050BF4(void) {
    D_8008E398.mode = 1;
    func_8004ED00(D_8008BE50, D_80087980);
    if (D_8008ABF8 != NULL) {
        func_8004ED00(D_8008ABF8, D_8008ABF4);
    }
    func_8004ED48();
}

/* SND_MONO */
void func_80050C54(void) {
    D_8008E398.mode = 2;
    func_8004ED00(D_8008BE50, D_80087980);
    if (D_8008ABF8 != NULL) {
        func_8004ED00(D_8008ABF8, D_8008ABF4);
    }
    func_8004ED48();
}

/* SND_MUTE_TRACKS */
void func_80050CB4(SoundArgs *args) {
    u32 i;
    SoundTrack *p;
    D_8008BF04 = args->a0;
    for (i = 0, p = D_80087980; i < 32; i++, p++) {
        p->voice.changed |= VOICE_VOLUME;
    }
}

/* SND_SONG_VALUE */
void func_80050CF4(SoundArgs *args) {
    D_8008BE50->value = (u16)args->a0;
}

/* SND_PAUSE_SONG */
void func_80050D08(void) {
    if (D_8008BE50->tracks != 0) {
        u32 m = ~(D_8008BEB0.playing | D_8008E3A8.hwVoices) & 0xFFFFFF;
        if (m != 0) {
            u32 bit = 1;
            s32 i = 0;
            do {
                if (m & bit) {
                    func_8004BDE0(i, 0, 0, 0);
                    func_8004BE28(i, 0);
                    func_8004BEA8(i, 0x7F, 1);
                    func_8004BF28(i, 0x7F, 3);
                    m &= ~bit;
                }
                bit <<= 1;
                i++;
            } while (m != 0);
        }
        {
            Song *b = D_8008BE50;
            u32 t = b->tracks;
            b->tracks = 0;
            b->paused = t;
        }
    }
    D_8008E404 |= 1;
}

/* SND_RESUME_SONG */
void func_80050DF8(void) {
    u32 m;
    u32 bit;
    SoundTrack *p;
    if (D_8008BE50->paused != 0) {
        m = D_8008BE50->paused;
        bit = 1;
        p = D_80087980;
        do {
            if (m & bit) {
                m &= ~bit;
                p->voice.changed |= 0x2B13;
            }
            bit <<= 1;
            p++;
        } while (m != 0);
        {
            Song *b = D_8008BE50;
            u32 t = b->paused;
            b->paused = 0;
            b->tracks = t;
        }
        D_8008E398.changed |= 0x100;
    }
    D_8008E404 &= ~1;
}

/* SND_PAUSE_SOUNDS */
void func_80050E94(void) {
    u32 m;
    if (D_8008BEB0.playing != 0) {
        u32 bit;
        u32 i;
        SoundTrack *p;
        s32 ch;
        m = D_8008BEB0.playing;
        p = D_80089E40;
        bit = FIRST_SOUND;
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->voices & SOUND_SYSTEM)) {
                m &= ~bit;
            }
        }
        bit = FIRST_SOUND;
        ch = 12;
        D_8008BEB0.paused = m;
        D_8008BEB0.playing &= ~m;
        while (m != 0) {
            if (m & bit) {
                func_8004BDE0(ch, 0, 0, 0);
                func_8004BE28(ch, 0);
                func_8004BEA8(ch, 0x7F, 1);
                func_8004BF28(ch, 0x7F, 3);
                m &= ~bit;
            }
            bit <<= 1;
            ch++;
        }
    }
    D_8008E404 |= 2;
}

/* SND_RESUME_SOUNDS */
void func_80050FB0(void *arg0) {
    u32 m;
    u32 bit;
    SoundTrack *p;
    if (D_8008BEB0.paused != 0) {
        m = D_8008BEB0.paused;
        bit = FIRST_SOUND;
        p = D_80089E40;
        do {
            if (m & bit) {
                m &= ~bit;
                p->voice.changed |= 0x2B13;
            }
            bit <<= 1;
            p++;
        } while (m != 0);
        m = D_8008BEB0.paused;
        D_8008BEB0.paused = 0;
        D_8008BEB0.playing |= m;
        D_8008E398.changed |= 0x100;
    }
    D_8008E404 &= ~2;
}

/* SND_PAUSE_STREAM */
void func_80051044(void) {
    SoundStream *s = &D_8008E3A8;
    if (s->hwVoices != 0) {
        func_8004BE28(s->hwVoice, 0);
        func_8004BE28(s->hwVoice + 1, 0);
        func_8004BDE0(s->hwVoice, 0, 0, 0);
        func_8004BDE0(s->hwVoice + 1, 0, 0, 0);
    }
}

/* SND_RESUME_STREAM */
void func_800510C0(void) {
    SoundStream *s = &D_8008E3A8;
    if (s->hwVoices != 0) {
        s32 v;
        func_8004BE28(s->hwVoice, s->pitch);
        func_8004BE28(s->hwVoice + 1, s->pitch);
        v = (s->volume << 15) >> 16;
        func_8004BDE0(s->hwVoice, v, 0, 0);
        func_8004BDE0(s->hwVoice + 1, 0, v, 0);
    }
}

/* SND_ALL_FADE_OUT */
void func_80051154(SoundArgs *args) {
    u32 i;
    for (i = 0; i < NSOUNDS; i++) {
        D_80089E08[i] = (s16)D_80089E40[i].fade >> 8;
    }
    args->a1 = 0;
    func_80050088(args);
    if (D_8008BEB0.playing != 0) {
        D_8008E398.flags |= 0x10000;
    }
}

/* SND_ALL_FADE_IN */
void func_800511D0(SoundArgs *args) {
    u32 mask;
    s32 active;
    u32 i;
    SoundTrack *ch;
    s32 *p;
    s16 n;
    D_8008E398.flags &= ~0x10000;
    if (D_8008BEB0.paused != 0) {
        D_8008E398.flags &= ~0x10000;
        func_80050FB0(args);
        mask = FIRST_SOUND;
        ch = D_80089E40;
        n = 1;
        active = D_8008BEB0.playing;
        if (args->a0 != 0) {
            n = args->a0;
        }
        for (i = 0; i < NSOUNDS; i++, ch++, mask <<= 1) {
            if ((active & mask) && !(ch->voices & SOUND_SYSTEM)) {
                ch->fadeStep = (s16)((D_80089E08[i] << 8) + 0x80) / n;
                ch->fade = 0;
                ch->fadeTime = n;
            }
        }
    }
}

/* All numbers without a command. */
void func_800512F4(void) {
}

/* Change the kind of reverb. */
void func_800512FC(s32 arg0) {
    s32 mode;
    func_80051F14(&mode);
    if (mode != arg0) {
        SpuSetReverb(0);
        SpuSetReverbModeType(arg0 | 0x100);
        SpuSetReverb(1);
    }
}

/* Do a command; the interrupt of the driver has to wait. Returns the number of the song that starts, else see func_8004A030. */
s32 func_8005134C(u32 command) {
    s32 ret = 0;
    SoundArgs *a;
    s32 *q;
    DisableEvent(D_8006B4E0);
    command &= 0xFF;
    a = &D_8008BDD0;
    switch (command) {
    case SND_DOUBLE_BAR:
        D_8008E404 ^= 0x100;
        break;
    case SND_SONG:
    case SND_SONG_FROM:
    case SND_SONG_TRACKS:
    case SND_SONG_VOLUME:
    case SND_SONG_CROSSFADE:
        q = D_8008BEE0;
        if (func_8004B280((void *)q[0]) == 0) {
            ret = q[0];
            if (D_8008BE50->number != ((SongFile *)ret)->number || (D_8008ABF8 != NULL && D_8008ABF8->number != D_8008BE50->number)) {
                if (command != SND_SONG_VOLUME) {
                    func_800512FC(((SongFile *)ret)->reverb);
                }
                a->a0 = ret;
                a->a2 = ((SongFile *)ret)->number;
                switch (command) {
                case SND_SONG_TRACKS:
                    a->a3 = q[1] != 0 ? q[1] | 1 : -1;
                    break;
                case SND_SONG_FROM:
                    a->a3 = q[1];
                    break;
                case SND_SONG_VOLUME:
                    a->a4 = q[1];
                    break;
                case SND_SONG_CROSSFADE:
                    a->a4 = q[1];
                    a->a5 = q[2];
                    break;
                }
                ret = ((SongFile *)ret)->number;
            } else {
                command = 0;
                ret = 0;
            }
        } else {
            command = 0;
            ret = -1;
        }
        break;
    case SND_SPEED:
        a->a0 = D_8008BEE0[0];
        D_8006C16C[SND_TEMPO](a);
        command = SND_TRANSPOSE;
        break;
    case SND_SPEED_FADE:
        a->a0 = D_8008BEE0[0];
        a->a1 = D_8008BEE0[1];
        D_8006C16C[SND_TEMPO_FADE](a);
        command = SND_TRANSPOSE_FADE;
        break;
    case SND_SPEED_FADE_FROM:
        a->a0 = D_8008BEE0[0];
        a->a1 = D_8008BEE0[1];
        a->a2 = D_8008BEE0[2];
        D_8006C16C[SND_TEMPO_FADE_FROM](a);
        command = SND_TRANSPOSE_FADE_FROM;
        break;
    case SND_PAUSE:
        D_8006C16C[SND_PAUSE_SONG](a);
        D_8006C16C[SND_PAUSE_SOUNDS](a);
        command = SND_PAUSE_STREAM;
        break;
    case SND_RESUME:
        D_8006C16C[SND_RESUME_SONG](a);
        D_8006C16C[SND_RESUME_SOUNDS](a);
        command = SND_RESUME_STREAM;
        break;
    default:
        a->a0 = D_8008BEE0[0];
        a->a1 = D_8008BEE0[1];
        a->a2 = D_8008BEE0[2];
        a->a3 = D_8008BEE0[3];
        a->a4 = D_8008BEE0[4];
        a->a5 = D_8008BEE0[5];
        break;
    }
    D_8006C16C[command](a);
    EnableEvent(D_8006B4E0);
    return ret;
}
