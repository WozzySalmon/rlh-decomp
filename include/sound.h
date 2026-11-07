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
    char unknown_68[0x04];
    struct SoundVoice *next;     /* +0x6c next voice in use (verified: sound_pause_except_ambience) */
    char unknown_70[0x04];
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

/* ---- active sounds, sound groups, ducking (0x1557xx-0x1565xx) ----------
 * Every playing sound is a node in a doubly linked list of its group
 * (SoundGroup) and in the active list (active_sounds). */
typedef struct ActiveSound {
    int handle;                  /* +0x00 the sound handle (verified: reap, stop_matching) */
    int owner;                   /* +0x04 owner key; a track serial for actor sounds (verified: stop_matching compares it) */
    char unknown_08[0x02];
    unsigned short category;     /* +0x0a what stop_matching/clip_event_sound match (0x265 = any) (verified) */
    int group;                   /* +0x0c the group index into sound_groups (verified: sound_slot_unlink) */
    struct ActiveSound *next;    /* +0x10 next in the group (verified) */
    struct ActiveSound *prev;    /* +0x14 previous in the group (verified) */
    char unknown_18[0x08];
} ActiveSound;

typedef struct SoundGroup {
    ActiveSound *head;           /* +0x00 first sound of the group (verified) */
    int count;                   /* +0x04 sounds in it (verified: sound_slot_count) */
    int duck;                    /* +0x08 the sum of the duck amounts applied to it (verified) */
} SoundGroup;
extern SoundGroup sound_groups[32] AT(0x2db5c0);

/* One row (0x30 bytes) of the bank's group table, indexed by group. */
typedef struct SoundGroupRule {
    unsigned int duck_mask;      /* +0x00 bit n: this group ducks group n while it plays (verified) */
    unsigned short volume_offset;   /* +0x04 added to a descriptor's volume (clamped -46..6) when sound_play_descriptor plays one of this group (verified) */
    short duck_amount;           /* +0x06 added to each ducked group's duck (verified) */
    short duck_limit;            /* +0x08 the lowest duck level this group allows (verified: max with the sum) */
    char unknown_0a;
    unsigned char max_playing;   /* +0x0b sound_play_descriptor refuses to start another when the group already has this many (verified) */
    unsigned char chance;        /* +0x0c percent chance a sound of the group starts; 0 = always (verified) */
    unsigned char duck_ramp;     /* +0x0d ramp when ducking, in 1/30 s (inferred) */
    unsigned char release_ramp;  /* +0x0e ramp when releasing (inferred) */
    char unknown_0f[0x21];
} SoundGroupRule;
typedef struct SoundBank {
    char unknown_00[0x38];
    SoundGroupRule *rules;       /* +0x38 (verified) */
} SoundBank;
extern SoundBank *sound_bank AT(0x4109bc);           /* 0 until sound is set up (verified) */

/* A sound descriptor (0x20 bytes): what sound_play plays. voice_over_play
 * builds one on the stack; the sound's own table has the rest. */
typedef struct SoundDescriptor {
    int unknown_00;
    int key;                     /* +0x04 stored in ActiveSound +8 (its high half is the category); sound_play_descriptor with flag 4 reuses a playing sound with the same owner and key (verified) */
    int unknown_08;
    short sound;                 /* +0x0c the sound (voice_over_play: 6000 + id; verified) */
    short volume;                /* +0x0e signed, clamped to -46..6 after a group's offset is added (verified) */
    int unknown_10;
    unsigned int flags;          /* +0x14 bit 2 reuse a playing one with the same owner and key, bit 3 move an existing one into this group, bit 0 and 1 and 11 set by voice_over_play (open) */
    signed char group;           /* +0x18 the sound group (verified) */
    char unknown_19[7];
} SoundDescriptor;
int sound_play_descriptor(SoundDescriptor *descriptor, int a1, RwV3d *position, int owner);   /* 0x155858: the handle, 0 if refused; a1 goes to sound_play (open) */
void sound_slot_link(ActiveSound *s, int group);     /* 0x1557a8 */
int sound_play(void *descriptor, int a1);            /* 0x15fc50: returns the sound's handle, negative on failure (inferred) */

extern ActiveSound *active_sounds[] AT(0x414688);    /* active_sound_count of them (max 75; verified) */
extern int active_sound_count AT(0x40f9b8);
extern int voice_over_handle AT(0x40f9bc);           /* the current voice-over's sound handle, 0 none (verified: voice-start.md) */
void voice_over_stop(int handle);                    /* 0x155cd8 */
void sound_slot_unlink(ActiveSound *s);              /* 0x1557f0 */
void sound_handle_mute(int handle, int ms);          /* 0x160550: stops with a fade, ms (inferred) */
extern SoundVoice *sound_voice_list AT(0x411438);    /* voices in use, linked by SoundVoice.next (inferred) */
void sound_pause_except_ambience(int wait);          /* 0x1564a8 */
int sound_lip_data(int handle);                      /* 0x155d98 */
int sound_lip_frame(int handle);                     /* 0x155db0 */
int sound_lip_finished(int handle);                  /* 0x155dc8 */
void sound_surround_pan(int flip, float *out_a, float *out_b, float angle);   /* 0x1595b0 */
extern float sound_pan_table[360][2] AT(0x2dc210);   /* per degree (verified: sound_surround_pan) */

/* The sound driver's command buffer (IOP RPC): sndcmd_begin starts a
 * command, sndcmd_arg adds 16-bit arguments, sndcmd_send appends it. */
extern int sndcmd_id AT(0x40fae0);                   /* -1: none open (verified) */
extern int sndcmd_arg_count AT(0x40fadc);
extern int sndcmd_pos AT(0x40fa78);                  /* index of the last used word of the buffer (verified) */
extern unsigned short sndcmd_args[] AT(0x522340);
extern unsigned short sndcmd_buffer[] AT(0x521b40);  /* [0] = command count; then id, argument count, arguments (verified) */
void sndcmd_begin(int id);                           /* 0x15a660 */
void sndcmd_send(void);                              /* 0x15a6c0 */
void sndcmd_arg(int value);                          /* 0x15a7d8 */
void sndcmd_arg_u32(unsigned int value);             /* 0x15a800 */
extern char sound_rpc_client[] AT(0x5212e0);
extern char sound_rpc_receive[] AT(0x521340);
void sound_rpc_done(void *arg) AT(0x15a608);
int sceSifCallRpc(void *client, unsigned int function, unsigned int mode, void *send, int send_size,
                  void *receive, int receive_size, void (*end_func)(void *), void *end_param);
int sound_rpc_call_async(int function, void *send, int mode);   /* 0x15a610 */

#endif
