/* sound.h: the clip sound tracks anim_tick plays. */
#ifndef SOUND_H
#define SOUND_H
#include "rlh.h"
#include "maths.h"

/* A sound record (the same format as a clip's event track, the port's
 * docs/research/sound-camera-rules.md item 1); only what anim_tick reads. */
typedef struct SoundRecord {
    char unknown_00[0x08];
    int id;                      /* +0x08 the sound id oneshot_prefetch matches (verified) */
    char unknown_0c[0x14];
    unsigned short loop_frame;   /* +0x20 (read as a halfword; verified) */
    char unknown_22[0x12];
    unsigned int last_frame;     /* +0x34 the track loops after this frame; 1: plays while the sound does (inferred) */
    void *track;                 /* +0x38 the event track */
} SoundRecord;

/* A playing sound track: 0x40 bytes (verified: anim_tick's stride). */
typedef struct SoundTrack {
    SoundRecord *record;         /* +0x00 */
    void *owner;                 /* +0x04 */
    char unknown_08[0x08];       /* not moved when an entry is removed (verified) */
    RwV3d pos;                   /* +0x10 */
    char unknown_1c[0x04];       /* not moved (verified) */
    int sound;                   /* +0x20 the sound (clip_event_sound's id) */
    unsigned short slot;         /* +0x24 channel group */
    unsigned short frame;        /* +0x26 */
    float volume_change;         /* +0x28 pending; applied once, then 0 */
    float volume;                /* +0x2c */
    unsigned int flags;          /* +0x30 bit 0 moved with the entry, the rest kept (verified) */
    char unknown_34[0x0c];
} SoundTrack;

extern SoundTrack sound_tracks[] AT(0x333230);
extern int sound_track_count AT(0x410114);

/* The one-shot sounds prefetched into 8 slots (oneshot_prefetch;
 * verified), and the record list they are looked up in. */
extern int oneshot_handles[8] AT(0x341840);
extern SoundRecord *sound_records AT(0x4109b8);      /* sound_record_count of them, 0x3c bytes each (verified) */
extern int sound_record_count AT(0x4109ec);
int sound_handle_status(int handle);                 /* 0x160ae0: nonzero while the handle is valid (inferred) */
void sound_handle_stop(int handle);                  /* 0x1604c8 */
void sound_handle_start(int handle);                 /* 0x160428 */
int sound_descriptor_volume(void *descriptor, int volume);   /* 0x15fca0: a handle for the track descriptor (inferred) */
void sound_track_frame(void *owner, RwV3d *pos, int sound, void *track, int frame, int flag, float volume);
void clip_event_sound(int sound, int id, float volume);   /* volume scaled (f12, verified) */
int sound_slot_count(int slot);
void sound_duck_release(int slot);
/* The next serial of a queued track; actor_play_sound stamps SoundTrack.sound with it (verified). */
extern int sound_serial AT(0x410108);
int sound_descriptor_priority(void *track);          /* 0x155fe8: the channel group of a track (inferred) */
void sound_duck_apply(int slot);                      /* 0x156008: ducks the group's other sounds from a track's start (inferred) */
/* 0x155e28: stops the sounds of `owner` (a track serial) whose category is
 * `category` (0x265 matches any), fading over `seconds` (x 1000 ms; verified). */
void sound_stop_matching(int owner, int category, float seconds);
int sound_actor_playing(int sound);
void voice_over_tick(void);
void sound_reap_finished(void);

/* The sound listener's matrix, built by sound_listener_from_camera from
 * the camera: the eye, then the camera matrix's first two rows, then the
 * third negated (verified: 0x1adb98). The fourth word of each row is
 * copied as it stands, whatever camera_rotation left there. */
typedef struct SoundListener {
    RwV3d eye; float eye_w;          /* +0x00 the camera's eye, w = 1.0 */
    RwV3d row0; unsigned int row0_w; /* +0x10 camera_rotation's row 0 */
    RwV3d row1; unsigned int row1_w; /* +0x20 its row 1 */
    RwV3d row2_negated; unsigned int row2_w;   /* +0x30 its row 2 negated; w as it stands */
} SoundListener;

void sound_listener_from_camera(void *camera, SoundListener *out);   /* 0x1adb98: nothing when camera is 0 */
void camera_rotation(void *camera, RwMatrix *out);                   /* 0x1a0538: writes the camera's three rows, leaving the fourth words of rows 0 to 2 unwritten (verified) */
void camera_eye_position(RwV3d *out, void *camera);                  /* 0x1a0588 */
int sound_owner_present(void *owner);                                /* 0x1adb90 */

/* ---- sound handles and voices (0x1604xx-0x1610xx) ------------------
 * A sound handle is (serial << 16) | index into the voice array; the voice
 * array is sound_voice_count entries of 0xb0 bytes (verified). */
typedef struct SoundVoice {
    char unknown_00[0x10];
    short param_10;              /* +0x10 passed to sndcmd_voice_play (open) */
    short param_12;              /* +0x12 likewise (open) */
    char unknown_14[0x04];
    float volume;                /* +0x18 0..1, set by sound_handle_set_param case 1 (verified) */
    char unknown_1c[0x20];
    short pitch;                 /* +0x3c the pitch sent to the SPU (verified: sound_voice_set_pitch) */
    char unknown_3e[0x0a];
    signed char voice;           /* +0x48 SPU voice (verified) */
    signed char voice2;          /* +0x49 second SPU voice of a stereo sound (verified) */
    char unknown_4a[0x06];
    RwV3d position;              /* +0x50 set by sound_handle_set_param case 3 (verified) */
    float position_w;            /* +0x5c 1.0 (verified) */
    int user;                    /* +0x60 set by sound_handle_set_param case 4 (verified; meaning open) */
    unsigned short state;        /* +0x64 6 = a lip-sync voice (inferred) */
    unsigned short flags;        /* +0x66 0x80 lip data, 0x100 lip frame, 0x200 ignore volume changes (inferred) */
    char unknown_68[0x0c];
    int active;                  /* +0x74 nonzero while the voice is in use (verified: the handle check) */
    int stream;                  /* +0x78 index into the streams (56 bytes each, at sound_streams) (verified) */
    char unknown_7c[0x04];
    unsigned int bits_80;        /* +0x80 (open) */
    unsigned int bits_84;        /* +0x84 bit 27 stream-backed, bits 28-29 kind (== 2: pitch args differ); low half read as a short (verified) */
    unsigned int bits_88;        /* +0x88 bit 1 stereo: voice2 is used too (verified) */
    float pan;                   /* +0x8c -0.5..0.5, set by sound_handle_set_param case 0 (verified) */
    char unknown_90[0x08];
    int serial;                  /* +0x98 the handle's high half (verified) */
    char unknown_9c[0x14];
} SoundVoice;

/* The sound system's state: bit 0 of flags is set once it is initialised. */
typedef struct SoundSystem {
    unsigned int flags;          /* +0x00 (verified) */
    char unknown_04[0x48];
    unsigned int voice_count;    /* +0x4c (verified) */
} SoundSystem;
extern SoundSystem sound_system AT(0x521198);
extern SoundVoice *sound_voices AT(0x40fb28);        /* sound_voice_count of them (verified) */

/* A stream (0x38 bytes); only the channel ids sound_voice_play uses. */
typedef struct SoundStream {
    char unknown_00[0x24];
    int channel;                 /* +0x24 first stream channel (verified) */
    int channel2;                /* +0x28 second channel of a stereo stream (verified) */
    char unknown_2c[0x0c];
} SoundStream;
extern SoundStream *sound_streams AT(0x411454);

/* The voice of a handle, or 0: the original's check, exactly (the index
 * is compared with count * 176, not count: kept, verified). */
static __inline__ SoundVoice *sound_voice_of_handle(int handle)
{
    unsigned int index = handle & 0xffff;
    SoundVoice *v;

    if (sound_system.voice_count * 176 < index)
        return 0;
    v = sound_voices + index;
    if (v == 0)
        return 0;
    if (v->serial != (int)((unsigned int)handle >> 16))
        return 0;
    return v->active ? v : 0;
}

int sound_handle_lip_data(int handle);                /* 0x1605e0 */
int sound_handle_lip_frame(int handle);               /* 0x160678 */
int sound_handle_set_volume(int handle, int db, int ramp);   /* ramp: stored as a halfword in the voice (+0x38, +0x3a); 0 = fail with -2 (verified) */   /* 0x160710 */
int sound_handle_set_param(int handle, int param, void *value);   /* 0x160800 */
int sound_handle_state(int handle);                   /* 0x160a60 */
int voice_fx_off(int handle);                         /* 0x160c08 */
void sound_voice_set_pitch(SoundVoice *v);            /* 0x160ec8 */
void sound_voice_play(SoundVoice *v);                 /* 0x160ee8 */
void sound_voice_stop(SoundVoice *v);                 /* 0x160fc8 */
void sound_voice_mute(SoundVoice *v);                 /* 0x161010 */
void sound_voice_restore_pitch(SoundVoice *v);        /* 0x161070 */

float sound_gain(int db, int column);                 /* 0x15e8f0: gain for a decibel step */
void soft_voice_set_volume(SoundVoice *v, int ramp, float gain);   /* 0x15d900 */
void sound_fx_off(int voice);                         /* 0x15f678 */
void sound_fx_on(int voice);                          /* 0x15f6b0 */
void sndcmd_voice_play(int a, int voice, int b, int c, int pitch, int d, int e);   /* 0x15ab40 */
void sndcmd_voice_stop(int channel);                  /* 0x15ad08 */
void sndcmd_voice_key_off(int voice);                 /* 0x15adb8 */
void sndcmd_voice_set_pitch(int voice, int pitch);    /* 0x15aca0 */
void sndcmd_stream_key_on(int channel);               /* 0x15bd30 */

#endif
