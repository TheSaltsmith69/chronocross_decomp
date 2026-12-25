#include "common.h"
#include "akao.h"

/* The sound driver: its commands (enum SoundCommand). Each function with SoundArgs is one of them; soundCommand calls
 * them through the table gSoundCommands. */

extern s32 gTranspose;               /* halftones for all songs << 16 */
extern s32 gSeqSoundVoices; /* 1 and 2 in turns */
extern s32 gSoundVolumesBefore[NSOUNDS];      /* volume of each sound before SND_ALL_FADE_OUT */
extern s32 gSoundEvent;               /* event of the driver's timer */
extern SoundArgs gSoundCommandArgs;
extern void (*gSoundCommands[256])(SoundArgs *args);

extern int DisableEvent(s32 event);
extern int EnableEvent(s32 event);
extern void SpuSetReverb(s32 on);
extern void SpuSetReverbModeType(s32 mode);

/* Instruments 0x20 to 0x5F are in the memory of the SPU twice. A song with flag 0x20 uses the second ones, ... */
u16 instrumentUseSecond(s32 flags, SoundTrack *track) {
    if ((flags & 0x20) && (u32)(track->instrument - 0x20) < 0x40) {
        track->voice.start += 0x30000;
        track->voice.loop += 0x30000;
        track->instrument += 0x20;
    }
    return track->instrument;
}

/* ... back to the first ones. */
u16 instrumentUseFirst(s32 flags, SoundTrack *track) {
    if ((flags & 0x20) && (u32)(track->instrument - 0x20) < 0x40) {
        track->voice.start -= 0x30000;
        track->voice.loop -= 0x30000;
        track->instrument -= 0x20;
    }
    return track->instrument;
}

/* Free the voices with a fixed number that the new song needs. If the old one has the same number fixed it keeps it, except
 * when the track is important in the new song and not in the old one. */
void voicesFreeFixed(void) {
    Song *old;
    Song *new;
    u32 m, r, v, x, b, k;
    s32 i, n;
    SoundTrack *e;

    old = gOldSong;
    if (old == 0) {
        return;
    }
    new = gSong;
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
            e = gOldSongTracks;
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
    gSound.noteOff = r | gSound.noteOff;
}

/* How many tracks a song has. Not used. */
s32 songCountTracks(Song *song) {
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

/* A new sound: the state of its track. The song tracks get theirs in songStart. */
void soundTrackInit(SoundTrack *track, u8 *commands) {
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
    trackSetInstrument(track, 0);
}

/* The voices that these tracks have. */
u32 voicesOfMask(SoundTrack *track, u32 mask) {
    u32 i;
    u32 r;
    i = 0;
    r = 0;
    for (; i < 32; i++, track++) {
        if (mask & (1 << i)) {
            u32 v = track->voice.hw;
            if (v < 24) {
                r |= 1 << v;
            }
        }
    }
    return r;
}

/* Start a song from its file, only these tracks. */
void songStart(SongFile *s, u32 msk) {
    SongFile *p = s;
    u32 act, bit, k;
    u8 *t, *y;
    s32 x, w, m;
    u16 *q;
    SoundTrack *v;
    u32 n;

    gSong->data = s;
    act = s->tracks;
    if (gOldSong) bit = voicesOfMask(gOldSongTracks, gOldSong->tracks);
    else bit = 0;
    m = 0xFFFFFF;
    gSound.noteOff |= ~bit & (~(gSound.playing | gSoundStream.hwVoices) & m);
    gSong->noteOff = 0;
    gSong->cut = 0;
    if (gSoundMode & 1) {
        gSong->tracks = 0;
        gSong->paused |= act & msk;
    } else {
        gSong->paused = 0;
        gSong->tracks |= act & msk;
    }
    gSong->important = p->important;
    gSong->fixed = p->fixed;
    gSong->flags &= ~0x33;
    x = p->zones;
    t = 0;
    y = (u8 *)p + (x + 0x30);
    if (x) t = y;
    gSong->zones = t;
    x = p->drums;
    t = 0;
    y = (u8 *)p + (x + 0x34);
    if (x) t = y;
    gSong->drums = t;
    gSong->firstVoice = 0;
    bit = gSeqSoundVoices = 1;
    n = 0;
    v = gSongTracks;
    q = s->starts;
    for (; n < 0x20; n++) {
        if (act & bit & msk) {
            k = 4;
            v->next = (u8 *)q + *q;
            q++;
            if (gSoundMode & 0x100) k = 0x1E4;
            v->gate = 2; v->level = 0x7F00; v->volume.w = 0x3FFF0000; v->fade = 0x4000; v->length = k;
            v->fineTune = 0; v->transpose = 0; v->glide = 0; v->slide.w = 0; v->slideBy = 0; v->slideTime = 0;
            v->fixedLength = 0; v->oldLength = 0; v->pan = 0x8000; v->panTime = 0; v->glide = 0; v->fadeTime = 0;
            v->volumeTime = 0; v->detune = 0; v->noteVolumeTime = 0; v->random = 0; v->legato = 0; v->panWobble = 0;
            v->loop = 0; v->flags = ((gSong->fixed & bit) == 0) << 6; v->panDepth = 0; v->tremoloDepth = 0;
            v->vibratoDepth = 0; v->panDepthTime = 0; v->tremoloDepthTime = 0; v->vibratoDepthTime = 0;
            v->panRateTime = 0; v->tremoloRateTime = 0; v->vibratoRateTime = 0; v->pitchModTime = 0;
            v->noiseTime = 0;
            trackSetInstrument(v, 0);
        } else {
            if ((act & bit) && !(bit & msk)) q++;
            v->length = 3;
            v->gate = 1;
            v->next = gTrackDoesNothing;
            v->voice.changed |= 0x4400;
            v->voice.adsr2 = (v->voice.adsr2 & 0xFFE0) | 5;
        }
        v->voice.hw = NVOICES;
        act &= ~bit;
        v++;
        bit <<= 1;
    }
    gSong->tempo = 0xFFFF0000;
    gSong->time = 1;
    gSong->tempoTime = 0;
    gSong->reverbDepth = 0;
    gSong->reverbDepthTime = 0;
    gSong->reverbDepthStep = 0;
    gSoundState.changed = 0;
    gSong->tick = 0;
    gSong->ticks = 0;
    gSong->beat = 0;
    gSong->bar = 0;
    gSong->noise = 0;
    gSong->reverb = 0;
    gSong->pitchMod = 0;
    gSong->value = 0;
    gSong->notes = 0;
    gSong->noteOn = 0;
    gSoundState.changed |= 0x100;
}

/* Stop a song; number: only if it is this one, 0: always. */
void songEnd(Song *song, SoundTrack *track, u32 number) {
    if (song->tracks != 0 && (number == 0 || number == song->number)) {
        u32 i;
        Song **s;
        song->noteOff = -1;
        for (i = 32; i != 0; i--) {
            track->length = 3;
            track->gate = 1;
            track->next = gTrackDoesNothing;
            track++;
        }
        song->number = 0;
        song->notes = 0;
        song->noteOn = 0;
        s = gVoiceSongs;
        for (i = 0; i < 24; i++, s++) {
            if (*s == song) {
                *s = NULL;
                voiceSetRelease(i, 5, 3);
            }
        }
    }
}

/* Some sounds play to the end of their loop first. */
#define STOP_SOUND(ch, bit)                 \
    if (ch->flags & TRACK_FINISH) {         \
        ch->flags |= TRACK_STOPPING;        \
    } else {                                \
        gSound.noteOff |= bit;          \
        soundTrackEnd(ch, bit);             \
        ch->flags = 0;                      \
    }

/* Stop sounds. flags: voices as for SND_PLAY; negative: sound `id` (0 to 11) and the next one; STOP_OLDEST;
 * 0: those with the tag `id`, -1: all with a negative tag (they come from an address). */
void soundsEnd(s32 id, s32 flags) {
    u32 bit = FIRST_SOUND;
    SoundTrack *ch = gSoundTracks;
    u32 mask = gSound.playing | gSound.paused;
    u32 i;
    s32 max;
    if (flags & 0x0FFFFFFF) {
        for (i = 0; i < NSOUNDS; i++, ch++, bit <<= 1) {
            if ((mask & bit) && (ch->voices & flags)) {
                STOP_SOUND(ch, bit)
            }
        }
    } else if (flags < 0) {
        ch = &gSoundTracks[id];
        bit <<= id;
        if (mask & bit) {
            soundsEnd(ch->tag, 0);
        }
        bit <<= 1;
        ch++;
        if (mask & bit) {
            soundsEnd(ch->tag, 0);
        }
        return;
    } else if (flags & STOP_OLDEST) {
        for (i = 0; i < NSOUNDS; i++, ch++, bit <<= 1) {
            if (ch->voices != 0) {
                mask &= ~bit;
            }
        }
        ch = gSoundTracks;
        bit = FIRST_SOUND;
        max = 0;
        for (i = 0; i < NSOUNDS; i++, ch++, bit <<= 1) {
            if ((mask & bit) && max < ch->age) {
                max = ch->age;
            }
        }
        ch = gSoundTracks;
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
    gSoundState.changed |= 0x110;
}

/* Put a sound in this track. During a pause it has to wait. */
void soundTrackStart(SoundTrack *o, SoundArgs *args, u32 m, u8 *commands) {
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
    soundTrackInit(o, commands);
    gVoiceSongs[o->voice.hw] = 0;
    voiceSetRelease(o->voice.hw, 5, 3);
    gSound.playing |= m;
    gSound.noteOff |= m;
    m = ~m;
    gSound.noteOn &= m;
    gSound.notes &= m;
    gSound.noise &= m;
    gSound.reverb &= m;
    gSound.pitchMod &= m;
    if (gSoundMode & 2) {
        m = FIRST_SOUND;
        o = gSoundTracks;
        for (i = NSOUNDS; i != 0; i--, o++, m <<= 1) {
            u32 f = gSound.playing;

            if ((f & m) && !(o->voices & SOUND_SYSTEM)) {
                gSound.playing = f & ~m;
                gSound.paused |= m;
            }
        }
    }
}

/* Take a voice away from the song. */
void voiceTakeFromSong(SoundTrack *track, u32 voice) {
    u32 i;
    Song *cur;
    u32 k;
    if (voice < 24) {
        for (i = 0, k = 24, cur = gSong; i < 32; i++, track++) {
            if (track->voice.hw == voice) {
                track->voice.hw = k;
                cur->notes &= ~(1 << i);
            }
        }
    }
}

/* Play a sound: it has one or two tracks with these commands (0: none). keep: do not stop others with the same voices. It
 * looks from the last track to the first for a free one, for two they have to be neighbours; if there is none the oldest
 * sound has to stop. */
void soundStart(SoundArgs *args, u8 *first, u8 *second, s32 keep) {
    SoundTrack *p;
    u32 bit, m;
    s32 i;

    if (first == 0 && second == 0) {
        return;
    }
    if (keep == 0 && args->a1 != 0) {
        soundsEnd(0, args->a1);
    }
    do {
        p = &gSoundTracks[11];
        bit = 0x800000;
        m = gSound.playing | gSound.paused | gSoundStream.hwVoices;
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
            soundsEnd(0, STOP_OLDEST);
            if (m == (gSound.playing | gSound.paused | gSoundStream.hwVoices)) {
                return;
            }
        }
    } while (i == 0);
    if (first != 0) {
        soundTrackStart(p, args, bit, first);
        voiceTakeFromSong(gSongTracks, p->voice.hw);
    }
    if (second != 0) {
        if (first != 0) {
            p++;
            bit <<= 1;
        }
        soundTrackStart(p, args, bit, second);
        voiceTakeFromSong(gSongTracks, p->voice.hw);
        if (first != 0) {
            p->flags |= TRACK_SECOND;
        }
    }
    gSoundState.changed |= 0x110;
}

#define OFFSET(i) (gSoundOffsets[i] != 0xFFFF ? gSoundData + gSoundOffsets[i] : 0)
/* The commands of a sound: for its two tracks. */
void soundGetCommands(u8 **first, u8 **second, u32 sound) {
    sound &= 0x3FF;
    sound <<= 1;
    *first = OFFSET(sound);
    sound++;
    *second = OFFSET(sound);
}

/* Everything about the volume of the song has to be calculated again, ... */
void songVolumeChanged(Song *song, SoundTrack *ch) {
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
void soundsVolumeChanged(void) {
    u32 m;
    u32 bit;
    SoundTrack *p;
    if (gSound.playing != 0) {
        m = gSound.playing;
        bit = FIRST_SOUND;
        p = gSoundTracks;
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
void songContinueKept(s32 base, s32 restore) {
    SoundTrack *s;
    u8 *dflt;
    s32 i, old, active, k;
    s32 mask;
    Song *p, *r;
    SoundState *q;

    if (restore == 0) {
        soundCopy(&gSongKept, gSong, sizeof(Song));
        soundCopy(gSongKeptTracks, gSongTracks, sizeof(gSongKeptTracks));
    } else {
        soundSwap(&gSongKept, gSong, sizeof(Song));
        soundSwap(gSongKeptTracks, gSongTracks, sizeof(gSongKeptTracks));
    }
    s = gSongTracks;
    i = 0x20;
    mask = 1;
    do { /* FAKE: only steers the instruction order */
        p = gSong;
    } while (0);
    dflt = gTrackDoesNothing;
    do { /* FAKE: only steers the instruction order */
        old = (s32)p->data;
        p->flags &= ~0x30;
        p->data = (void *)base;
        p->noteOn = 0;
        gSoundState.changed |= 0x90;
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
            instrumentUseSecond(gSong->flags, s);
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
    if (gOldSong != 0) {
        active = voicesOfMask(gOldSongTracks, gOldSong->tracks & gOldSong->important);
    } else {
        active = 0;
    }
    k = 0xFFFFFF;
    r = gSong;
    r->noteOff = 0;
    gSongKept.number = 0;
    q = &gSound;
    q->noteOff |= ~active & (~(q->playing | gSoundStream.hwVoices) & k);
    gSoundState.changed |= 0x100;
    if (gSoundMode & 1) {
        r->paused = r->tracks;
        r->tracks = 0;
    }
}

/* SND_SONG */
void cmdSong(SoundArgs *args) {
    if (gSongKept.number != 0 && gSongKept.number == args->a2) {
        songContinueKept(args->a0, 0);
    } else {
        songStart((SongFile *)args->a0, -1);
        gSong->number = args->a2;
    }
}

/* SND_SONG_TRACKS */
void cmdSongTracks(SoundArgs *args) {
    if (gSongKept.number != 0 && gSongKept.number == args->a2) {
        songContinueKept(args->a0, 0);
    } else {
        songStart((SongFile *)args->a0, args->a3);
        gSong->number = args->a2;
    }
}

/* SND_SONG_KEEP */
void cmdSongKeep(void) {
    if (gSong->tracks != 0) {
        u32 i;
        SoundTrack *c;

        soundCopy(gSong, &gSongKept, sizeof(Song));
        soundCopy(gSongTracks, gSongKeptTracks, sizeof(gSongKeptTracks));
        for (i = 0, c = gSongKeptTracks; i < 32u; i++, c++) {
            instrumentUseFirst(gSongKept.flags, c);
        }
        gSongKept.notes &= ~gSongKept.cut;
    }
}

/* SND_SONG_VOLUME */
void cmdSongVolume(SoundArgs *args) {
    Song *b = gSong;
    s32 v;
    if (b->tracks != 0) {
        if (gOldSong == NULL || gOldSong->number == 0) {
            gOldSong = &gSongKept;
            gOldSongTracks = gSongKeptTracks;
            soundCopy(b, &gSongKept, sizeof(Song));
            soundCopy(gSongTracks, gOldSongTracks, sizeof(gSongKeptTracks));
        }
    }
    songStart((SongFile *)args->a0, -1);
    {
        Song *c = gSong;
        c->volume.w = (args->a4 & 0x7F) << 16;
        c->volumeTime = 0;
        c->number = args->a2;
    }
    voicesFreeFixed();
}

/* SND_SONG_CROSSFADE */
void cmdSongCrossfade(SoundArgs *args) {
    if (gSongKept.number != 0 && gSongKept.number == args->a2) {
        songContinueKept(args->a0, 1);
        gOldSong = &gSongKept;
        gOldSongTracks = gSongKeptTracks;
    } else {
        if (gSong->tracks != 0 && (gOldSong == 0 || gOldSong->number == 0)) {
            gOldSong = &gSongKept;
            gOldSongTracks = gSongKeptTracks;
            soundCopy(gSong, &gSongKept, sizeof(Song));
            soundCopy(gSongTracks, gOldSongTracks, sizeof(gSongKeptTracks));
        }
        songStart((SongFile *)args->a0, -1);
        gSong->number = args->a2;
    }
    if (gOldSong != 0) {
        s32 n = args->a4;
        s32 t = (s32)0xFF808000 / n;

        gOldSongFade.volume = 0x7F8000;
        gOldSongFade.time = n;
        gOldSongFade.step = t;
        gSoundState.mode |= 0x100;
    }
    gSong->volume.w = 0;
    gSong->volumeTime = args->a4;
    gSong->volumeStep = (u32)(((args->a5 & 0x7F) | 0x8000) << 16) / (u32)args->a4;
    voicesFreeFixed();
}

/* SND_SONG_FROM */
void cmdSongFrom(SoundArgs *args) {
    s32 r;
    cmdSong(args);
    if (args->a3 == 0) {
        r = 0;
    } else {
        r = args->a3 - 1;
    }
    gSongSkips = r;
}

/* SND_PLAY_SYSTEM_DATA */
void cmdPlaySystemData(SoundArgs *args) {
    u8 *a = (u8 *)args->a0;
    u8 *b = (u8 *)args->a1;
    args->a0 = 0x400;
    args->a1 = 0x1000000;
    args->a2 = 0x80;
    args->a3 = 0x7F;
    args->a4 = 0;
    soundStart(args, a, b, 0);
}

/* SND_PLAY_SYSTEM */
void cmdPlaySystem(SoundArgs *args) {
    u8 *a;
    u8 *b;
    u32 n = gSoundFollows[args->a0];
    s32 i;
    args->a1 = SOUND_SYSTEM;
    args->a2 = 0x80;
    args->a3 = 0x7F;
    args->a4 = 0;
    soundGetCommands(&a, &b, args->a0);
    soundStart(args, a, b, 0);
    if (n != 0) {
        i = 1;
        do {
            soundGetCommands(&a, &b, args->a0 + i);
            n--;
            soundStart(args, a, b, 1);
            i++;
        } while (n != 0);
    }
}

/* SND_PLAY */
void cmdPlay(SoundArgs *args) {
    u8 *a;
    u8 *b;
    u32 n = gSoundFollows[args->a0];
    s32 i;
    args->a4 = 0;
    soundGetCommands(&a, &b, args->a0);
    soundStart(args, a, b, 0);
    if (n != 0) {
        i = 1;
        do {
            soundGetCommands(&a, &b, args->a0 + i);
            n--;
            soundStart(args, a, b, 1);
            i++;
        } while (n != 0);
    }
}

/* SND_PLAY_DATA */
void cmdPlayData(SoundArgs *args) {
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
    soundStart(args, a, b, 0);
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
        soundStart(args, a, b, 1);
    }
}

/* SND_STOP */
void cmdStop(SoundArgs *args) {
    soundsEnd(args->a0, args->a1);
}

/* SND_SONG_SET_VOLUME */
void cmdSongSetVolume(SoundArgs *args) {
    u32 v = args->a0;
    Song *b;
    if (v == 0 || v == gSong->number) {
        gSong->volume.w = (args->a1 & 0x7F) << 16;
        gSong->volumeTime = 0;
        songVolumeChanged(gSong, gSongTracks);
    } else {
        b = gOldSong;
        if (b != NULL && v != 0 && v == b->number) {
            s32 t;
            SoundTrack *c = gOldSongTracks;
            t = (args->a1 & 0x7F) << 16;
            b->volumeTime = 0;
            b->volume.w = t;
            songVolumeChanged(b, c);
        }
    }
}

/* SND_SONG_FADE */
void cmdSongFade(SoundArgs *args) {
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
    if (song == 0 || song == gSong->number) {
        cur = gSong->volume.w;
        cur &= 0xFFFF0000;
        cur |= 0x8000;
        v -= cur;
        v /= n;
        gSong->volumeTime = n;
        gSong->volume.w = cur;
        gSong->volumeStep = v;
        songVolumeChanged(gSong, gSongTracks);
    } else {
        ch = gOldSong;
        if (ch != NULL && song != 0 && song == ch->number) {
            cur = ch->volume.w;
            cur &= 0xFFFF0000;
            cur |= 0x8000;
            v -= cur;
            v /= n;
            ch->volumeTime = n;
            ch->volume.w = cur;
            ch->volumeStep = v;
            songVolumeChanged(ch, gOldSongTracks);
        }
    }
}

/* SND_SONG_FADE_FROM */
void cmdSongFadeFrom(SoundArgs *args) {
    s32 n = 1;
    Song *ch;
    SoundTrack *tbl;
    s32 v;
    if (args->a1 != 0) {
        n = args->a1;
    }
    if (args->a0 == 0 || args->a0 == gSong->number) {
        ch = gSong;
        tbl = gSongTracks;
    } else if (gOldSong != NULL && args->a0 != 0 && args->a0 == gOldSong->number) {
        ch = gOldSong;
        tbl = gOldSongTracks;
    } else {
        return;
    }
    v = ((args->a2 & 0x7F) << 16) | 0x8000;
    ch->volume.w = v;
    ch->volumeStep = ((((args->a3 & 0x7F) << 16) | 0x8000) - v) / n;
    ch->volumeTime = n;
    songVolumeChanged(ch, tbl);
}

/* SND_SONG_PAN */
void cmdSongPan(SoundArgs *args) {
    u32 v = args->a0;
    Song *b;
    if (v == 0 || v == gSong->number) {
        gSong->pan.w = (args->a1 & 0x7F) << 16;
        gSong->panTime = 0;
        songVolumeChanged(gSong, gSongTracks);
    } else {
        b = gOldSong;
        if (b != NULL && v != 0 && v == b->number) {
            s32 t;
            SoundTrack *c = gOldSongTracks;
            t = (args->a1 & 0x7F) << 16;
            b->panTime = 0;
            b->pan.w = t;
            songVolumeChanged(b, c);
        }
    }
}

/* SND_SONG_PAN_FADE */
void cmdSongPanFade(SoundArgs *args) {
    s32 t = 1;
    s32 v;
    Song *p;

    if (args->a1 != 0) {
        v = args->a1;
        t = v;
    }
    v = (args->a2 & 0x7F) << 16;
    if (args->a0 == 0 || args->a0 == gSong->number) {
        p = gSong;
        v -= p->pan.w;
v /= t;
        p->panStep = v;
p->panTime = t;
        songVolumeChanged(p, gSongTracks);
    } else {
        p = gOldSong;
        if (p != 0 && args->a0 != 0 && args->a0 == p->number) {
            v -= p->pan.w;
v /= t;
                p->panStep = v;
p->panTime = t;
            songVolumeChanged(p, gOldSongTracks);
        }
    }
}

/* SND_MASTER */
void cmdMaster(SoundArgs *args) {
    gMasterTime = 0;
    gMasterVolume.w = (u16)args->a0 << 16;
    masterVolumeWrite();
}

/* SND_MASTER_FADE */
void cmdMasterFade(SoundArgs *args) {
    s32 d = 1;
    s32 q;
    if (args->a0 != 0) {
        d = args->a0;
    }
    q = (((u16)args->a1 << 16) - gMasterVolume.w) / d;
    gMasterTime = d;
    gMasterStep = q;
}

/* SND_MASTER_FADE_FROM */
void cmdMasterFadeFrom(SoundArgs *args) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (args->a0 != 0) {
        d = args->a0;
    }
    q = (((u16)args->a2 << 16) - (t = (u16)args->a1 << 16)) / d;
    gMasterTime = d;
    gMasterVolume.w = t;
    gMasterStep = q;
}

/* SND_VOLUME */
void cmdVolume(SoundArgs *args) {
    SoundTrack *p = gSoundTracks;
    u32 m = gSound.playing;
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
void cmdVolumeFade(SoundArgs *args) {
    SoundTrack *p = gSoundTracks;
    u32 bit = FIRST_SOUND;
    u32 m = gSound.playing;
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
void cmdAllVolume(SoundArgs *args) {
    u32 bit = FIRST_SOUND;
    u32 m = gSound.playing;
    u32 i;
    SoundTrack *p = gSoundTracks;
    for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
        if ((m & bit) && !(p->voices & SOUND_SYSTEM)) {
            p->fade = ((u16)args->a0 & 0x7F) << 8;
            p->fadeTime = 0;
            p->voice.changed |= VOICE_VOLUME;
        }
    }
}

/* SND_ALL_VOLUME_FADE */
void cmdAllVolumeFade(SoundArgs *args) {
    u32 mask = FIRST_SOUND;
    s32 active = gSound.playing;
    u32 i;
    SoundTrack *ch = gSoundTracks;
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
void cmdPan(SoundArgs *args) {
    SoundTrack *p = gSoundTracks;
    u32 m = gSound.playing;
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
void cmdPanFade(SoundArgs *args) {
    SoundTrack *p = gSoundTracks;
    u32 bit = FIRST_SOUND;
    u32 m = gSound.playing;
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
void cmdAllPan(SoundArgs *args) {
    u32 bit = FIRST_SOUND;
    u32 m = gSound.playing;
    u32 i;
    SoundTrack *p = gSoundTracks;
    for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
        if ((m & bit) && !(p->voices & SOUND_SYSTEM)) {
            p->panMove = (u8)args->a0 << 8;
            p->panMoveTime = 0;
            p->voice.changed |= VOICE_VOLUME;
        }
    }
}

/* SND_ALL_PAN_FADE */
void cmdAllPanFade(SoundArgs *args) {
    s32 bit = FIRST_SOUND;
    s32 on = gSound.playing;
    u32 i;
    SoundTrack *c;

    for (i = 0, c = gSoundTracks; i < NSOUNDS; i++, c++, bit <<= 1) {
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
void cmdPitch(SoundArgs *args) {
    SoundTrack *p = gSoundTracks;
    u32 m = gSound.playing;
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
void cmdPitchFade(SoundArgs *args) {
    SoundTrack *t = gSoundTracks;
    u32 f = gSound.playing;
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
void cmdAllPitch(SoundArgs *args) {
    s32 i;
    SoundTrack *p = gSoundTracks;
    for (i = NSOUNDS; i != 0; i--, p++) {
        if (!(p->voices & SOUND_SYSTEM)) {
            p->pitchChange = (u8)args->a0 << 8;
            p->pitchChangeTime = 0;
            p->voice.changed |= VOICE_PITCH;
        }
    }
}

/* SND_ALL_PITCH_FADE */
void cmdAllPitchFade(SoundArgs *args) {
    s32 bit = FIRST_SOUND;
    s32 on = gSound.playing;
    u32 i;
    SoundTrack *c = gSoundTracks;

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
void cmdTempo(SoundArgs *args) {
    s32 v = (s8)args->a0;
    gTempoTime = 0;
    gTempoChange = v << 16;
}

/* SND_TEMPO_FADE */
void cmdTempoFade(SoundArgs *args) {
    s32 d = 1;
    s32 q;
    if (args->a0 != 0) {
        d = args->a0;
    }
    q = (((s8)args->a1 << 16) - gTempoChange) / d;
    gTempoTime = d;
    gTempoStep = q;
}

/* SND_TEMPO_FADE_FROM. Bug: it tests the wrong argument: a time of 0 frames divides by 0, and from 0 it takes 1 frame. */
void cmdTempoFadeFrom(SoundArgs *args) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (args->a1 != 0) {
        d = args->a0;
    }
    t = (s8)args->a1 << 16;
    gTempoChange = t;
    q = (((s8)args->a2 << 16) - t) / d;
    gTempoTime = d;
    gTempoStep = q;
}

/* SND_TRANSPOSE */
void cmdTranspose(SoundArgs *args) {
    s32 v = (s8)args->a0;
    gTransposeTime = 0;
    gTranspose = v << 16;
}

/* SND_TRANSPOSE_FADE */
void cmdTransposeFade(SoundArgs *args) {
    s32 d = 1;
    s32 q;
    if (args->a0 != 0) {
        d = args->a0;
    }
    q = (((s8)args->a1 << 16) - gTranspose) / d;
    gTransposeTime = d;
    gTransposeStep = q;
}

/* SND_TRANSPOSE_FADE_FROM. The same bug. */
void cmdTransposeFadeFrom(SoundArgs *args) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (args->a1 != 0) {
        d = args->a0;
    }
    t = (s8)args->a1 << 16;
    gTranspose = t;
    q = (((s8)args->a2 << 16) - t) / d;
    gTransposeTime = d;
    gTransposeStep = q;
}

/* SND_ALL_STOP_SONGS */
void cmdAllStopSongs(void) {
    songEnd(gSong, gSongTracks, 0);
    if (gOldSong != NULL) {
        songEnd(gOldSong, gOldSongTracks, 0);
    }
}

/* SND_SONG_STOP */
void cmdSongStop(SoundArgs *args) {
    songEnd(gSong, gSongTracks, args->a0);
    if (gOldSong != NULL && args->a0 != 0) {
        songEnd(gOldSong, gOldSongTracks, args->a0);
    }
}

/* SND_ALL_STOP_SOUNDS */
void cmdAllStopSounds(void) {
    SoundTrack *p = gSoundTracks;
    u32 bit = FIRST_SOUND;
    u32 i;
    for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
        if ((gSound.playing & bit) && !(p->voices & SOUND_SYSTEM)) {
            gSound.noteOff |= bit;
            soundTrackEnd(p, bit);
            p->flags = 0;
        }
    }
    gSoundState.changed |= 0x110;
}

/* SND_STEREO */
void cmdStereo(void) {
    gSoundState.mode = 1;
    songVolumeChanged(gSong, gSongTracks);
    if (gOldSong != NULL) {
        songVolumeChanged(gOldSong, gOldSongTracks);
    }
    soundsVolumeChanged();
}

/* SND_MONO */
void cmdMono(void) {
    gSoundState.mode = 2;
    songVolumeChanged(gSong, gSongTracks);
    if (gOldSong != NULL) {
        songVolumeChanged(gOldSong, gOldSongTracks);
    }
    soundsVolumeChanged();
}

/* SND_MUTE_TRACKS */
void cmdMuteTracks(SoundArgs *args) {
    u32 i;
    SoundTrack *p;
    gMutedTracks = args->a0;
    for (i = 0, p = gSongTracks; i < 32; i++, p++) {
        p->voice.changed |= VOICE_VOLUME;
    }
}

/* SND_SONG_VALUE */
void cmdSongValue(SoundArgs *args) {
    gSong->value = (u16)args->a0;
}

/* SND_PAUSE_SONG */
void cmdPauseSong(void) {
    if (gSong->tracks != 0) {
        u32 m = ~(gSound.playing | gSoundStream.hwVoices) & 0xFFFFFF;
        if (m != 0) {
            u32 bit = 1;
            s32 i = 0;
            do {
                if (m & bit) {
                    voiceSetVolume(i, 0, 0, 0);
                    voiceSetPitch(i, 0);
                    voiceSetAttack(i, 0x7F, 1);
                    voiceSetSustainRate(i, 0x7F, 3);
                    m &= ~bit;
                }
                bit <<= 1;
                i++;
            } while (m != 0);
        }
        {
            Song *b = gSong;
            u32 t = b->tracks;
            b->tracks = 0;
            b->paused = t;
        }
    }
    gSoundMode |= 1;
}

/* SND_RESUME_SONG */
void cmdResumeSong(void) {
    u32 m;
    u32 bit;
    SoundTrack *p;
    if (gSong->paused != 0) {
        m = gSong->paused;
        bit = 1;
        p = gSongTracks;
        do {
            if (m & bit) {
                m &= ~bit;
                p->voice.changed |= 0x2B13;
            }
            bit <<= 1;
            p++;
        } while (m != 0);
        {
            Song *b = gSong;
            u32 t = b->paused;
            b->paused = 0;
            b->tracks = t;
        }
        gSoundState.changed |= 0x100;
    }
    gSoundMode &= ~1;
}

/* SND_PAUSE_SOUNDS */
void cmdPauseSounds(void) {
    u32 m;
    if (gSound.playing != 0) {
        u32 bit;
        u32 i;
        SoundTrack *p;
        s32 ch;
        m = gSound.playing;
        p = gSoundTracks;
        bit = FIRST_SOUND;
        for (i = 0; i < NSOUNDS; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->voices & SOUND_SYSTEM)) {
                m &= ~bit;
            }
        }
        bit = FIRST_SOUND;
        ch = 12;
        gSound.paused = m;
        gSound.playing &= ~m;
        while (m != 0) {
            if (m & bit) {
                voiceSetVolume(ch, 0, 0, 0);
                voiceSetPitch(ch, 0);
                voiceSetAttack(ch, 0x7F, 1);
                voiceSetSustainRate(ch, 0x7F, 3);
                m &= ~bit;
            }
            bit <<= 1;
            ch++;
        }
    }
    gSoundMode |= 2;
}

/* SND_RESUME_SOUNDS */
void cmdResumeSounds(void *unused) {
    u32 m;
    u32 bit;
    SoundTrack *p;
    if (gSound.paused != 0) {
        m = gSound.paused;
        bit = FIRST_SOUND;
        p = gSoundTracks;
        do {
            if (m & bit) {
                m &= ~bit;
                p->voice.changed |= 0x2B13;
            }
            bit <<= 1;
            p++;
        } while (m != 0);
        m = gSound.paused;
        gSound.paused = 0;
        gSound.playing |= m;
        gSoundState.changed |= 0x100;
    }
    gSoundMode &= ~2;
}

/* SND_PAUSE_STREAM */
void cmdPauseStream(void) {
    SoundStream *s = &gSoundStream;
    if (s->hwVoices != 0) {
        voiceSetPitch(s->hwVoice, 0);
        voiceSetPitch(s->hwVoice + 1, 0);
        voiceSetVolume(s->hwVoice, 0, 0, 0);
        voiceSetVolume(s->hwVoice + 1, 0, 0, 0);
    }
}

/* SND_RESUME_STREAM */
void cmdResumeStream(void) {
    SoundStream *s = &gSoundStream;
    if (s->hwVoices != 0) {
        s32 v;
        voiceSetPitch(s->hwVoice, s->pitch);
        voiceSetPitch(s->hwVoice + 1, s->pitch);
        v = (s->volume << 15) >> 16;
        voiceSetVolume(s->hwVoice, v, 0, 0);
        voiceSetVolume(s->hwVoice + 1, 0, v, 0);
    }
}

/* SND_ALL_FADE_OUT */
void cmdAllFadeOut(SoundArgs *args) {
    u32 i;
    for (i = 0; i < NSOUNDS; i++) {
        gSoundVolumesBefore[i] = (s16)gSoundTracks[i].fade >> 8;
    }
    args->a1 = 0;
    cmdAllVolumeFade(args);
    if (gSound.playing != 0) {
        gSoundState.flags |= 0x10000;
    }
}

/* SND_ALL_FADE_IN */
void cmdAllFadeIn(SoundArgs *args) {
    u32 mask;
    s32 active;
    u32 i;
    SoundTrack *ch;
    s32 *p;
    s16 n;
    gSoundState.flags &= ~0x10000;
    if (gSound.paused != 0) {
        gSoundState.flags &= ~0x10000;
        cmdResumeSounds(args);
        mask = FIRST_SOUND;
        ch = gSoundTracks;
        n = 1;
        active = gSound.playing;
        if (args->a0 != 0) {
            n = args->a0;
        }
        for (i = 0; i < NSOUNDS; i++, ch++, mask <<= 1) {
            if ((active & mask) && !(ch->voices & SOUND_SYSTEM)) {
                ch->fadeStep = (s16)((gSoundVolumesBefore[i] << 8) + 0x80) / n;
                ch->fade = 0;
                ch->fadeTime = n;
            }
        }
    }
}

/* All numbers without a command. */
void cmdNothing(void) {
}

/* Change the kind of reverb. */
void reverbSetMode(s32 wanted) {
    s32 mode;
    SpuGetReverbModeType(&mode);
    if (mode != wanted) {
        SpuSetReverb(0);
        SpuSetReverbModeType(wanted | 0x100);
        SpuSetReverb(1);
    }
}

/* Do a command; the interrupt of the driver has to wait. Returns the number of the song that starts, else see songPlay. */
s32 soundCommand(u32 command) {
    s32 ret = 0;
    SoundArgs *a;
    s32 *q;
    DisableEvent(gSoundEvent);
    command &= 0xFF;
    a = &gSoundCommandArgs;
    switch (command) {
    case SND_DOUBLE_BAR:
        gSoundMode ^= 0x100;
        break;
    case SND_SONG:
    case SND_SONG_FROM:
    case SND_SONG_TRACKS:
    case SND_SONG_VOLUME:
    case SND_SONG_CROSSFADE:
        q = gSoundArgs;
        if (soundFileCheck((void *)q[0]) == 0) {
            ret = q[0];
            if (gSong->number != ((SongFile *)ret)->number || (gOldSong != NULL && gOldSong->number != gSong->number)) {
                if (command != SND_SONG_VOLUME) {
                    reverbSetMode(((SongFile *)ret)->reverb);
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
        a->a0 = gSoundArgs[0];
        gSoundCommands[SND_TEMPO](a);
        command = SND_TRANSPOSE;
        break;
    case SND_SPEED_FADE:
        a->a0 = gSoundArgs[0];
        a->a1 = gSoundArgs[1];
        gSoundCommands[SND_TEMPO_FADE](a);
        command = SND_TRANSPOSE_FADE;
        break;
    case SND_SPEED_FADE_FROM:
        a->a0 = gSoundArgs[0];
        a->a1 = gSoundArgs[1];
        a->a2 = gSoundArgs[2];
        gSoundCommands[SND_TEMPO_FADE_FROM](a);
        command = SND_TRANSPOSE_FADE_FROM;
        break;
    case SND_PAUSE:
        gSoundCommands[SND_PAUSE_SONG](a);
        gSoundCommands[SND_PAUSE_SOUNDS](a);
        command = SND_PAUSE_STREAM;
        break;
    case SND_RESUME:
        gSoundCommands[SND_RESUME_SONG](a);
        gSoundCommands[SND_RESUME_SOUNDS](a);
        command = SND_RESUME_STREAM;
        break;
    default:
        a->a0 = gSoundArgs[0];
        a->a1 = gSoundArgs[1];
        a->a2 = gSoundArgs[2];
        a->a3 = gSoundArgs[3];
        a->a4 = gSoundArgs[4];
        a->a5 = gSoundArgs[5];
        break;
    }
    gSoundCommands[command](a);
    EnableEvent(gSoundEvent);
    return ret;
}
