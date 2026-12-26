/* sound.h: the clip sound tracks anim_tick plays. */
#ifndef SOUND_H
#define SOUND_H
#include "rlh.h"
#include "maths.h"

/* A sound record (the same format as a clip's event track, the port's
 * docs/research/sound-camera-rules.md item 1); only what anim_tick reads. */
typedef struct SoundRecord {
    char unknown_00[0x08];       /* +0x00 the first word is a pointer level_data_load relocates; nothing else reads
                                  * these 8 bytes (verified: level_data_load) */
    int id;                      /* +0x08 the sound id oneshot_prefetch matches (verified) */
    char unknown_0c[0x14];       /* +0x0c nothing in the game's code reads it (verified: actor_play_sound, anim_tick,
                                  * oneshot_prefetch use only id, loop_frame, last_frame, track) */
    unsigned short loop_frame;   /* +0x20 (read as a halfword; verified) */
    char unknown_22[0x12];       /* +0x22 nothing in the game's code reads it (inferred: no use found) */
    unsigned int last_frame;     /* +0x34 the track loops after this frame; 1: plays while the sound does (inferred) */
    void *track;                 /* +0x38 the event track */
} SoundRecord;

/* A playing sound track: 0x40 bytes (verified: anim_tick's stride). */
typedef struct SoundTrack {
    SoundRecord *record;         /* +0x00 */
    void *owner;                 /* +0x04 */
    char unknown_08[0x08];       /* +0x08 nothing reads or writes it; not moved when an entry is removed (verified:
                                  * anim_tick, actor_sound_stop) */
    RwV3d pos;                   /* +0x10 */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    int sound;                   /* +0x20 the sound (clip_event_sound's id) */
    unsigned short slot;         /* +0x24 channel group */
    unsigned short frame;        /* +0x26 */
    float volume_change;         /* +0x28 pending; applied once, then 0 */
    float volume;                /* +0x2c */
    unsigned int flags;          /* +0x30 bit 0 moved with the entry, the rest kept (verified) */
    char unknown_34[0x0c];       /* +0x34 nothing in the game's code touches it; rounds the entry to 0x40 bytes
                                  * (inferred) */
} SoundTrack;
/* SoundTrack.flags seen as bit-fields: a 1-bit field in a long-aligned word, which gives the original's
 * ld/and/lw/andi/or/sd copy of bit 0 when a track entry is moved (verified: actor_sound_stop, anim_tick). */
typedef struct SoundTrackFlagBit {
    unsigned int occludes : 1;   /* bit 0, moved with the entry: the track's sounds are occluded by walls;
                                  * actor_play_sound sets it from its last argument (verified: sound_track_frame) */
    unsigned long flag_rest : 1; /* makes the view long-aligned (the rest of the word is not named) */
} SoundTrackFlagBit;

extern SoundTrack sound_tracks[] AT(0x333230);
extern int sound_track_count AT(0x410114);

/* The one-shot sounds prefetched into 8 slots (oneshot_prefetch;
 * verified), and the record list they are looked up in. */
extern int oneshot_handles[8] AT(0x341840);
void oneshot_prefetch(int id, int volume, int slot);   /* 0x1913e8 (verified: src/oneshot_prefetch.c) */
extern SoundRecord *sound_records AT(0x4109b8);      /* sound_record_count of them, 0x3c bytes each (verified) */
extern int sound_record_count AT(0x4109ec);
int voice_over_is_playing(int handle);   /* 0x155d50: the sound handle's status, nonzero while playing (inferred) */
int sound_handle_status(int handle);   /* 0x160ae0: nonzero while the handle is valid (inferred) */
int sound_handle_stop(int handle);                   /* 0x1604c8 */
int sound_handle_start(int handle);                  /* 0x160428 */
int sound_descriptor_volume(void *descriptor, int user);   /* 0x15fca0: a handle for the track descriptor (inferred) */
void sound_track_frame(void *owner, RwV3d *pos, int sound, void *track, int frame, int flag, float volume);
extern int script_skip_switch AT(0x4102fc);   /* nonzero while a cutscene is being skipped: sound_track_frame plays nothing (verified use) */
int world_surface_under_segment(RwV3d *from, RwV3d *to);  /* 0x1b7180 */   /* looks up the surface under a segment (called by sound_track_frame for footstep sounds; result unused there; role inferred) */
void clip_event_sound(int sound, int id, float volume);   /* volume scaled (f12, verified) */
int sound_slot_count(int slot);
void sound_duck_release(int slot);
int sound_descriptor_priority(void *track);          /* 0x155fe8: the channel group of a track (inferred) */
void sound_duck_apply(int slot);                      /* 0x156008: ducks the group's other sounds from a track's start (inferred) */
/* 0x155e28: stops the sounds of `owner` (a track serial) whose category is
 * `category` (0x265 matches any), fading over `seconds` (x 1000 ms; verified). */
void sound_stop_matching(int owner, int category, float seconds);
void sound_move_actor_voices(int handle, RwV3d *to);   /* 0x156388: moves the voices of the sound `handle` to a position (args from actor_sound_move; role inferred) */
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
RwV3d *camera_eye_position(RwV3d *out, void *camera);                  /* 0x1a0588 */
int sound_owner_present(void *owner);                                /* 0x1adb90 */
int level_sound_occluded(RwV3d *listener, RwV3d *source, float *volume);   /* 0x1ad9b0: the occlusion test game_init registers (src/level_sound_occluded.c) */
struct Actor;
void actor_copy_position(struct Actor *actor, RwV3d *out);          /* 0x1adb20: the listener-position callback game_init registers (src/actor_copy_position.c) */

/* ---- sound handles and voices (0x1604xx-0x1610xx) ------------------
 * A sound handle is (serial << 16) | index into the voice array; the voice
 * array is sound_voice_count entries of 0xb0 bytes (verified). */
typedef struct SoundVoice {
    short pan_target[4];         /* +0x00 where the pan (left, right, then a second pair) is heading (verified: sound_pan_step) */
    char unknown_08[0x08];       /* +0x08 four halfwords soft_voice_init clears; nothing else touches them (verified:
                                  * soft_voice_init) */
    short pan_left;              /* +0x10 the first pair's current pan, left: stepped toward pan_target[0] and sent as
                                  * the voice's left volume (verified: sound_pan_step, sound_voice_play) */
    short pan_right;             /* +0x12 the first pair's current pan, right (verified: sound_pan_step,
                                  * sound_voice_play) */
    short second_pan_left;       /* +0x14 the second pair's current pan, left (verified: sound_pan_step copies
                                  * pan_target[2] to it) */
    short second_pan_right;      /* +0x16 the second pair's current pan, right (verified: sound_pan_step copies
                                  * pan_target[3] to it) */
    float volume;                /* +0x18 0..1, set by sound_handle_set_param case 1 (verified) */
    float ramp_value;            /* +0x1c the volume now, between ramp_from and ramp_to (verified: soft_voice_volume_ramp_step) */
    float ramp_to;               /* +0x20 the volume the ramp ends at (verified) */
    float ramp_from;             /* +0x24 the volume it started at (verified) */
    float occlusion_gain;        /* +0x28 the occlusion gain now (verified: sound_occlusion_update) */
    float occlusion_to;          /* +0x2c the gain the occlusion fade ends at: the tester's result, or 1.0 (verified) */
    float occlusion_from;        /* +0x30 the gain it started at (verified) */
    unsigned short occlusion_total;   /* +0x34 the fade's length in ticks (verified) */
    short occlusion_left;        /* +0x36 ticks left (verified) */
    short ramp_total;            /* +0x38 the volume ramp's length in ticks (verified) */
    short ramp_left;             /* +0x3a ticks left (verified) */
    short pitch;                 /* +0x3c the pitch sent to the SPU (verified: sound_voice_set_pitch) */
    short pitch_base;            /* +0x3e the pitch before the doppler shift (verified: sound_update scales it) */
    float doppler_prev;          /* +0x40 the distance before the last update's (verified: sound_positional_falloff copies +0x44 here) */
    float doppler_distance;      /* +0x44 the distance from the listener now (verified) */
    signed char voice;           /* +0x48 SPU voice (verified) */
    signed char voice2;          /* +0x49 second SPU voice of a stereo sound (verified) */
    char pad_4a[0x06];           /* +0x4a alignment before the position, which lies on 16 bytes (inferred) */
    RwV3d position;              /* +0x50 set by sound_handle_set_param case 3 (verified) */
    float position_w;            /* +0x5c 1.0 (verified) */
    int user;                    /* +0x60 set by sound_handle_set_param case 4 (verified; meaning open) */
    unsigned short state;        /* +0x64 6 = a lip-sync voice (inferred) */
    unsigned short flags;        /* +0x66 0x80 lip data, 0x100 lip frame, 0x200 ignore volume changes (inferred) */
    int saved_state;             /* +0x68 the state a lip-sync voice (state 6) returns to (verified: sound_update) */
    struct SoundVoice *next;     /* +0x6c next voice in use (verified: sound_pause_except_ambience) */
    struct SoundVoice *prev;     /* +0x70 previous voice in the in-use list (verified: soft_voice_alloc) */
    int active;                  /* +0x74 nonzero while the voice is in use (verified: the handle check) */
    int stream;                  /* +0x78 index into the streams (56 bytes each, at sound_streams) (verified) */
    int key;                     /* +0x7c the key of the descriptor it was started from; a descriptor with flag 8 reuses a state-4 voice with the same key and sound (verified: sound_descriptor_volume) */
    unsigned int bits_80;        /* +0x80 (open) */
    unsigned int bits_84;        /* +0x84 bit 27 stream-backed, bits 28-29 kind (== 2: pitch args differ); low half read as a short (verified) */
    unsigned int bits_88;        /* +0x88 bit 1 stereo: voice2 is used too; bit 5 effects send on; bit 9 occluded; bits 24-31 the audible range (verified) */
    float pan;                   /* +0x8c -0.5..0.5, set by sound_handle_set_param case 0 (verified) */
    float pan_spread;            /* +0x90 read when bits_88 bit 3 is set (verified: sound_positional_falloff; meaning open) */
    float attenuation;           /* +0x94 0..1 from the distance, 1.0 for a sound without a position (verified) */
    int serial;                  /* +0x98 the handle's high half (verified) */
    unsigned int update_count;   /* +0x9c voice updates so far; occlusion is tested when it divides by the interval (verified) */
    int surround_side;           /* +0xa0 0, 1 or 2: the side the surround pan last chose (verified: sound_positional_falloff) */
    float surround_angle;        /* +0xa4 the angle behind the listener last time, -1.0 none yet (verified) */
    char pad_a8[0x08];           /* +0xa8 rounds the record to 0xb0 bytes (inferred) */
} SoundVoice;
/* The voice's words +0x80 to +0x8c as the original declares them: bit-fields of 64-bit words behind plain halfwords
 * and bytes (verified: sound_descriptor_volume writes them with ld, and, or, sd; the names are inferred from
 * sound_update). VOICE_FLAG(v, word, bit) reads one bit the way every reader does. */
typedef struct SoundVoiceFlags {
    unsigned short word_08;                  /* +0x80 copied from the descriptor's +0x08; nothing reads the copy
                                              * (verified: every read of the 64-bit word uses bits 56 and up) */
    unsigned short word_0a;                  /* +0x82 copied from the descriptor's +0x0a; nothing reads the copy
                                              * (verified, as +0x80) */
    short sound;                             /* +0x84 the sound's id */
    unsigned char group;                     /* +0x86 the sound group */
    unsigned long starts_out_of_range : 1;   /* bit 56: not dropped when it is out of range at the start */
    unsigned long positional : 1;            /* bit 57: it has a place in the world */
    unsigned long bit_58 : 1;                /* bit 58: (open) sound_voice_start's mode is its opposite */
    unsigned long streamed : 1;              /* bit 59: the sample is played off the disc */
    unsigned long falloff : 2;               /* bits 60 and 61: 1 a straight line, 0 by powers of two, else turned round */
    unsigned long own_range : 1;             /* bit 62: the range at +0x8b counts */
    unsigned long waits_out_of_range : 1;    /* bit 63: goes back to waiting while nobody can hear it */
    unsigned long panned : 1;                /* +0x88 bit 0: pan and pan_spread count */
    unsigned long stereo : 1;                /* bit 1: voice2 is used too */
    unsigned long reused : 1;                /* bit 2: a playing voice was taken over, so it keeps its serial */
    unsigned long spread : 1;                /* bit 3: a second pair of pans */
    unsigned long doppler : 1;               /* bit 4 */
    unsigned long effects : 1;               /* bit 5: the effects send is on */
    unsigned long waits_for_voice : 1;       /* bit 6: waits when no stream or SPU voice is free, instead of ending */
    unsigned long occludes : 1;              /* bit 7: walls dampen it */
    unsigned long directional : 1;           /* bit 8: panned by the way it lies */
    unsigned long occluded : 1;              /* bit 9 */
    unsigned long unknown_10 : 6;            /* +0x88 bits 10 to 15: nothing reads or writes them (verified:
                                              * soft_voice_init clears bits 0 to 9 only) */
    unsigned char delay;                     /* +0x8a updates left before it starts */
    unsigned char range;                     /* +0x8b */
    float pan;                               /* +0x8c */
} SoundVoiceFlags;
#define VOICE_FLAGS(v) ((SoundVoiceFlags *)&(v)->bits_80)
#define VOICE_FLAG(v, word, bit) ((unsigned int)(*(unsigned long *)&(v)->word >> (bit)) & 1)

/* The sound system's state: bit 0 of flags is set once it is initialised. */
typedef struct SoundSystem {
    unsigned int flags;          /* +0x00 (verified) */
    int soft_voices_free;        /* +0x04 copy of the free soft voice count (verified: soft_voice_alloc stores it) */
    int soft_voices_active;      /* +0x08 copy of the in-use soft voice count (verified) */
    unsigned int master_fade_total;   /* +0x0c the master fade's length in ticks (verified: sound_master_fade_step) */
    int master_fade_left;        /* +0x10 ticks left; the fade ends when it reaches 0 (verified) */
    float master_fade_from;      /* +0x14 master volume at the start (verified) */
    float master_volume;         /* +0x18 the current master volume 0..1, sent x 16383 (verified) */
    float master_fade_to;        /* +0x1c master volume at the end (verified) */
    float volume_limit;          /* +0x20 the largest volume a pan value can reach, and the master factor on every voice's volume (verified: sound_positional_falloff) */
    unsigned int spu_memory_left;   /* +0x24 SPU RAM left after the stream buffers: 0x1fafef (0x1fffff - 0x5010) minus
                                     * their bytes (verified: sound_init) */
    unsigned int iop_free_memory;   /* +0x28 IOP memory the driver reported at start-up (verified: sound_init; meaning
                                     * from sound-driver.md) */
    unsigned int stream_count;   /* +0x2c number of streams in sound_streams (verified: stream_channel_alloc) */
    unsigned int occlusion_interval;   /* +0x30 voice updates between occlusion tests (15; verified: sound_occlusion_update divides by it) */
    int occlusion_fade;          /* +0x34 length of an occlusion fade, in ticks (verified: sound_update passes it as an int) */
    unsigned int tick;           /* +0x38 ticks taken off every ramp each update (verified: the ramp steps) */
    int output_mode;             /* +0x3c 1 and 2 pan by the listener's direction (1 with the full surround table, 2 by a dot product); other values pan flat (verified: sound_positional_falloff) */
    int media_mode;              /* +0x40 passed to sndcmd_set_media_mode when not 0 (verified: sound_init) */
    float doppler_scale;         /* +0x44 times 340 the speed of sound for the doppler pitch (verified: sound_update) */
    unsigned int default_range;  /* +0x48 a voice's audible range when it has none of its own (verified: sound_out_of_range) */
    unsigned int voice_count;    /* +0x4c (verified) */
    unsigned short half_50;      /* +0x50 copied from the setup; nothing reads it (verified: sound_init) */
    unsigned short half_52;      /* +0x52 likewise */
    unsigned int group_a_count;  /* +0x54 streams of the first group, two channels each (verified: sound_init) */
    unsigned int stream_buffer_size;   /* +0x58 bytes of a stream channel's buffer (verified: sound_voice_start) */
    unsigned int group_b_count;  /* +0x5c streams of the second group (verified: sound_init) */
    unsigned int group_b_buffer; /* +0x60 buffer bytes in the second group (verified) */
    unsigned int group_c_count;  /* +0x64 streams of the third group (verified) */
    unsigned int group_c_buffer; /* +0x68 the value passed with the third group's channel (verified) */
    int iop_status;              /* +0x6c sound_check_iop_error_state's last result (verified: sound_iop_sync_step) */
} SoundSystem;
extern SoundSystem sound_system AT_ABS(0x521198);
extern SoundVoice *sound_voices AT(0x40fb28);        /* sound_voice_count of them (verified) */

/* A stream (0x38 bytes). Its first 0x20 bytes are the channel status record that
 * sound_voice_query_status fills in (SoundChannelStatus below is the same record). */
typedef struct SoundStream {
    int iop_free_memory;         /* +0x00 the driver's free IOP memory budget (verified: sound_iop_report_handler;
                                  * meaning from sound-driver.md) */
    unsigned char cd_error;      /* +0x04 */
    unsigned char cd_valid;      /* +0x05 */
    unsigned char stream_stall;  /* +0x06 */
    unsigned char event;         /* +0x07 the driver's 2-bit event of this report (inferred) */
    unsigned char ack_pending;   /* +0x08 */
    unsigned char event_channel; /* +0x09 the channel the event came with (verified: sound_iop_report_handler) */
    char unknown_0a[2];          /* +0x0a nothing uses it by name; its meaning is open */
    int spu_position;            /* +0x0c the channel's SPU address in the driver (inferred: SOUND89.IRX) */
    unsigned char load_mode;     /* +0x10 0 normal, 125 to 127 a load to SPU RAM (inferred: SOUND89.IRX) */
    unsigned char busy;          /* +0x11 1 unless the channel's state is 0 or 3 (SoundChannelStatus.busy); sound_stream_open wants it 0 (verified) */
    unsigned char ready;         /* +0x12 the driver's ready report: cleared when the stream is claimed, and a starting
                                  * voice waits for it (verified: stream_channel_alloc; the wait from voice-start.md) */
    unsigned char voice;         /* +0x13 the SPU voice playing the channel, 80 for a load (verified:
                                  * sound_iop_report_handler) */
    unsigned char byte_14;       /* +0x14 a 2-bit code the driver keeps per channel; meaning open */
    char pad_15;                 /* +0x15 */
    unsigned short envelope;     /* +0x16 the voice's envelope level, ENVX (inferred: SOUND89.IRX) */
    int file_id;                 /* +0x18 the channel's file (inferred: sound-driver.md) */
    int play_address;            /* +0x1c the voice's play address, NAX (inferred: SOUND89.IRX) */
    unsigned int flags;          /* +0x20 bit 0 claimed; (flags & 7) == 0 free, (flags & 3) == 2 the kind stream_channel_alloc prefers (verified) */
    int channel;                 /* +0x24 first stream channel (verified) */
    int channel2;                /* +0x28 second channel of a stereo stream (verified) */
    unsigned int buffer_base;    /* +0x2c where the second channel's data starts in the channel's buffer (inferred: sound_voice_start) */
    char spu_address[0x04];      /* +0x30 the address sound_stream_open stores as a word and gives sndcmd_set_stream_spu_address (verified) */
    char length[0x04];           /* +0x34 the stream's length in bytes, sectors << 11; also the size registered for the file (verified: sound_stream_open) */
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

/* The same check for the files that own sound_voices themselves (OWN), so it is written out after that: VOICE_LOOKUP
 * defines NAME(handle). The result has a variable of its own, as the original's words show (verified). */
#define VOICE_LOOKUP(NAME) \
static __inline__ SoundVoice *NAME(int handle) \
{ \
    unsigned int index = handle & 0xffff; \
    int serial = (int)((unsigned int)handle >> 16); \
    SoundVoice *found; \
    SoundVoice *v; \
 \
    if (sound_system.voice_count * 176 < index) { \
        found = 0; \
    } else { \
        v = sound_voices + index; \
        found = 0; \
        if (v != 0 && v->serial == serial) \
            found = v->active ? v : 0; \
    } \
    return found; \
}

int sound_handle_lip_data(int handle);                /* 0x1605e0 */
int sound_handle_lip_frame(int handle);               /* 0x160678 */
int sound_handle_set_volume(int handle, int db, int ramp);   /* ramp: stored as a halfword in the voice (+0x38, +0x3a); 0 = fail with -2 (verified) */   /* 0x160710 */
int sound_handle_set_param(int handle, int param, void *value);   /* 0x160800 */
int sound_handle_get_param(int handle, int param, void *value) AT_FN(0x160968);   /* the setter's twin: reads one parameter (no export entry, no caller; written in sound_handle_set_param.c) */
int sound_handle_state(int handle);                   /* 0x160a60 */
int voice_fx_on(int handle);                          /* 0x160b50: returns 0, -4 when the sound system is off, -3 for a bad handle (verified: disassembly, the same shape as voice_fx_off) */
int voice_fx_off(int handle);                         /* 0x160c08 */
void sound_voice_set_pitch(SoundVoice *v);            /* 0x160ec8 */
void sound_voice_play(SoundVoice *v);                 /* 0x160ee8 */
void sound_voice_stop(SoundVoice *v);                 /* 0x160fc8 */
void sound_voice_mute(SoundVoice *v);                 /* 0x161010 */
void sound_voice_restore_pitch(SoundVoice *v);        /* 0x161070 */

float sound_gain(int db, int column);                 /* 0x15e8f0: gain for a decibel step */
void soft_voice_set_volume(SoundVoice *v, float gain, int ramp);   /* 0x15d900 */
int sound_fx_off(int voice);                          /* 0x15f678 */
int sound_fx_on(int voice);                           /* 0x15f6b0: 0, or -4 when sound is off (was declared void; no caller in src/) */
int sndcmd_voice_play(int a, int voice, int b, int c, int pitch, int d, int e);   /* 0x15ab40: -1 when voice > 48, else 0 */
int sndcmd_voice_stop(int channel);                  /* 0x15ad08 */
int sndcmd_voice_key_off(int voice);                 /* 0x15adb8 */
int sndcmd_voice_set_pitch(int voice, int pitch);    /* 0x15aca0 */
void sndcmd_set_bank_spu_address(unsigned int address);   /* 0x15b000: sound command 14 */
int sndcmd_stream_key_on(int channel);               /* 0x15bd30 */

/* ---- active sounds, sound groups, ducking (0x1557xx-0x1565xx) ----------
 * Every playing sound is a node in a doubly linked list of its group
 * (SoundGroup) and in the active list (active_sounds). */
typedef struct ActiveSound {
    int handle;                  /* +0x00 the sound handle (verified: reap, stop_matching) */
    int owner;                   /* +0x04 owner key; a track serial for actor sounds (verified: stop_matching compares it) */
    char key_low[0x02];          /* +0x08 the low half of the descriptor's key word; the high half is category (verified: sound_play_descriptor compares the word with the descriptor's key) */
    unsigned short category;     /* +0x0a what stop_matching/clip_event_sound match (0x265 = any); the key word's high half (verified) */
    int group;                   /* +0x0c the group index into sound_groups (verified: sound_slot_unlink) */
    struct ActiveSound *next;    /* +0x10 next in the group (verified) */
    struct ActiveSound *prev;    /* +0x14 previous in the group (verified) */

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
    char unknown_0a;             /* +0x0a nothing in the game's code reads it (verified: sound_play_descriptor,
                                  * sound_duck_apply and sound_duck_release use the other fields) */
    unsigned char max_playing;   /* +0x0b sound_play_descriptor refuses to start another when the group already has this many (verified) */
    unsigned char chance;        /* +0x0c percent chance a sound of the group starts; 0 = always (verified) */
    unsigned char duck_ramp;     /* +0x0d ramp when ducking, in 1/30 s (inferred) */
    unsigned char release_ramp;  /* +0x0e ramp when releasing (inferred) */
    char name[0x21];             /* +0x0f the group's name in the bank file; no code reads it (inferred: port
                                  * sound-camera-rules.md) */
} SoundGroupRule;
typedef struct SoundBank {
    char unknown_00[0x38];       /* +0x00 the level's sound-bank record; only rules (+0x38) is read (verified) */
    SoundGroupRule *rules;       /* +0x38 (verified) */
} SoundBank;
extern unsigned short sound_pitch_table[] AT(0x41d030);   /* pitch factors, indexed 360 + a descriptor's pitch (verified: sound_descriptor_volume) */
extern unsigned short sound_voice_serial AT(0x40fb18);    /* counts up; the voice's serial is this masked to 15 bits (verified) */
extern SoundBank *sound_bank AT(0x4109bc);           /* 0 until sound is set up (verified) */

/* A sound descriptor (0x20 bytes): what sound_play plays. voice_over_play
 * builds one on the stack; the sound's own table has the rest. */
typedef struct SoundDescriptor {
    int unknown_00;              /* +0x00 nothing in the game's code reads it (verified: sound_descriptor_volume,
                                  * sound_play_descriptor, sound_track_frame) */
    int key;                     /* +0x04 stored in ActiveSound +8 (its high half is the category); sound_play_descriptor with flag 4 reuses a playing sound with the same owner and key (verified) */
    unsigned short word_08;      /* +0x08 copied to the voice's +0x80, where nothing reads it (verified:
                                  * sound_descriptor_volume) */
    unsigned short word_0a;      /* +0x0a copied to the voice's +0x82, where nothing reads it (verified:
                                  * sound_descriptor_volume) */
    short sound;                 /* +0x0c the sound (voice_over_play: 6000 + id; verified) */
    short volume;                /* +0x0e signed, clamped to -46..6 after a group's offset is added (verified) */
    short pitch_index;           /* +0x10 added to 360 and the random pitch to index sound_pitch_table (verified: sound_descriptor_volume) */
    short pitch_random;          /* +0x12 the pitch varies by up to this much each way (verified) */
    unsigned int flags;          /* +0x14 bits 16-23 (a signed byte): how much the volume varies, in tenths of a step (verified: sound_descriptor_volume);  bit 2 reuse a playing one with the same owner and key, bit 3 move an existing one into this group, bit 0 and 1 and 11 set by voice_over_play (open) */
    signed char group;           /* +0x18 the sound group (verified) */
    unsigned char delay_random;  /* +0x19 the voice waits a random 0..this-1 updates before starting (verified) */
    unsigned char range;         /* +0x1a the voice's audible range, when its flag says so (verified) */
    signed char pan;             /* +0x1b the pan, -64..64 in 128ths of the way (verified) */
    signed char pan_spread;      /* +0x1c subtracted from the random pan to give the second pan (verified) */
    signed char pan_random;      /* +0x1d the pan varies by up to this much each way (verified) */
    unsigned char footstep_code; /* +0x1e footstep code: the frame's codes are ORed and sent to the owner as message 0x33 (verified: sound_track_frame) */
    char pad_1f;                 /* +0x1f rounds the record to 0x20 bytes (inferred) */
} SoundDescriptor;
/* SoundDescriptor.flags bit by bit (verified: what sound_descriptor_volume copies where; names as in SoundVoiceFlags) */
typedef struct SoundDescriptorFlags {
    unsigned int starts_out_of_range : 1;
    unsigned int positional : 1;
    unsigned int bit_2 : 1;                  /* to bit_58 */
    unsigned int reuse : 1;                  /* a playing voice of the same key and sound is taken over */
    unsigned int bit_4 : 1;
    unsigned int own_range : 1;
    unsigned int waits_out_of_range : 1;
    unsigned int panned : 1;
    unsigned int bit_8 : 1;
    unsigned int doppler : 1;
    unsigned int footstep : 1;               /* the entry of a clip's track is a footstep (sound_track_frame) */
    unsigned int falloff : 2;
    unsigned int effects : 1;
    unsigned int waits_for_voice : 1;
    unsigned int occludes : 1;
    int volume_random : 8;                   /* the volume varies by up to this many tenths of a step */
    unsigned int alternative : 8;            /* +0x17: one of the track's entries with this number is picked at random; 0 always plays */
} SoundDescriptorFlags;
#define DESCRIPTOR_FLAGS(d) ((SoundDescriptorFlags *)&(d)->flags)
int sound_play_descriptor(SoundDescriptor *descriptor, int a1, RwV3d *position, int owner);   /* 0x155858: the handle, 0 if refused; a1 goes to sound_play (open) */
void sound_slot_link(ActiveSound *s, int group);     /* 0x1557a8 */
int sound_play(void *descriptor, int a1);   /* 0x15fc50: returns the sound's handle, negative on failure (inferred) */

extern ActiveSound *active_sounds[] AT(0x414688);    /* active_sound_count of them (max 75; verified) */
extern int active_sound_count AT(0x40f9b8);
extern int voice_over_handle AT(0x40f9bc);           /* the current voice-over's sound handle, 0 none (verified: voice-start.md) */
void voice_over_stop(int handle);                    /* 0x155cd8 */
int voice_over_play(int id, RwV3d *position, struct Actor *actor);   /* 0x155b70: returns the sound handle; callers pass 0 and 0, or 0 and the actor to play on (verified: src/voice_over_play.c) */
void sound_slot_unlink(ActiveSound *s);              /* 0x1557f0 */
int sound_handle_mute(int handle, int ms);          /* 0x160550: stops with a fade, ms (inferred) */
extern SoundVoice *sound_voice_list AT(0x411438);    /* voices in use, linked by SoundVoice.next (inferred) */
void sound_pause_except_ambience(int wait);          /* 0x1564a8 */
int sound_lip_data(int handle);                      /* 0x155d98 */
int sound_lip_frame(int handle);                     /* 0x155db0 */
int sound_lip_finished(int handle);                  /* 0x155dc8 */
void sound_surround_pan(int flip, float angle, float *out_a, float *out_b);   /* 0x1595b0 */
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
void sndcmd_arg(short value);                        /* 0x15a7d8 */
void sndcmd_arg_u32(unsigned int value);             /* 0x15a800 */
void sndcmd_arg_string(const char *text);              /* 0x15a838: copies the string into the argument buffer at the current word and advances the word count past it and its terminator (verified) */
extern int sound_rpc_client[] AT(0x5212e0);   /* Sony's RPC client data; word 9 (+36) is its server pointer, 0 until bound (verified 2026-11-09: sound_rpc_init's wait loop reads lw 36; char[] made it read byte 9) */
extern char sound_rpc_receive[] AT(0x521340);
void sound_rpc_done(void *arg) AT_FN(0x15a608);   /* the sound RPC's completion callback: a jump to sound_iop_report_handler (written in sound_rpc_init.c) */
void sceSifInitRpc(int mode);                          /* 0x297f30: Sony's; named in the export */
int sceSifBindRpc(void *client, int rpc_number, int mode);   /* 0x298408: Sony's; named in the export (negative on failure; client->server, +0x24, is set once the IOP side answers) */
extern int sound_rpc_pending AT_ABS(0x521240);           /* a word sound_rpc_init clears; no other direct user found (role open) */
int sceSifCallRpc(void *client, unsigned int function, unsigned int mode, void *send, int send_size,
                  void *receive, int receive_size, void (*end_func)(void *), void *end_param);
int sound_rpc_call_async(int function, void *send, int mode);   /* 0x15a610 */

/* ---- sound-driver commands for voices and streams (0x15a8b0-0x15c1b0) ----
 * The driver's own tables: one byte per SPU voice (48; indexes up to 48
 * pass the range checks, verified) and per stream channel. */
extern unsigned char sndcmd_voice_state[] AT(0x2ddaa8);    /* 3 = a start/stop was sent, 0 = free (spu_voice_alloc_range; verified) */
extern unsigned char sndcmd_voice_stream[] AT(0x2ddad8);   /* the stream channel playing on the voice, 0xff none (verified) */
extern unsigned char sndcmd_channel_state[] AT(0x521250);  /* per stream channel: 2 when started, 3 when stopped (verified; roles inferred) */
extern unsigned char sndcmd_channel_flags[] AT(0x521280);  /* per stream channel: cleared when started (verified; role open) */
extern int sndcmd_stream_limit AT(0x40facc);               /* how many stream channels exist (inferred) */
extern signed char sndcmd_ack_sent AT(0x40fad0);           /* nonzero once stream_ack went out this frame (inferred) */
extern int sndcmd_ack_channel AT(0x40fa9c);                /* set to -1 by stream_ack for a real channel (open) */
extern int sndcmd_ack_pending AT(0x40fa84);                /* set to 1 likewise (open) */
extern unsigned char iop_cd_error AT(0x40fab0);            /* the IOP reported a CD error (inferred) */
extern unsigned char iop_stream_stall AT(0x40fab1);        /* the IOP reported the stream stalled (inferred) */
extern unsigned char iop_cd_valid AT(0x40fab2);            /* the CD is valid again (inferred) */
extern int iop_cd_error_seen AT(0x40faf0);                 /* the CD error was already reported (inferred) */
extern int iop_stall_seen AT(0x40faec);                    /* the stall was already reported (inferred) */

int sound_stream_channel_find_free(void);                  /* 0x15aac8 */
int sound_voice_get_channel(int stream);                   /* 0x15ba70 */
int sndcmd_check_disc_ready(void);                         /* 0x15c008 */
void sndcmd_cd_error_retry(void);                          /* 0x15bfe8 */
int sceSifCheckStatRpc(void *client);                      /* library 0x2987c8 */

int sound_stream_channel_start(int a0, int channel, int voice, int voice2, int a4, int a5, int a6, int a7,
                               unsigned int mode, int a9, int a10, unsigned int a11);   /* 0x15a8b0: the channel (128 = any free one) or -1 */
int sndcmd_voice_set_pan(int voice, int left, int right);  /* 0x15ac20: command 2 */
void sndcmd_stream_ack(int channel, int value);            /* 0x15ae08: command 9; leaves 1 in v0 */
void sndcmd_freeze_all_voices(void);                       /* 0x15ae78: command 10 */
void sndcmd_restore_all_voice_pitches(void);               /* 0x15ae98: command 11 */
int spu_voice_alloc_range(unsigned int first, unsigned int last);   /* 0x15b5f0: marks and returns a free SPU voice; -1 none, -2/-3 bad range */
int sound_rpc_flush_commands(int mode);                    /* 0x15b698: -1 while the previous call is in flight, else the old buffer position */
void sndcmd_fx_off(int a);                                 /* 0x15b760: command 0x19 */
void sndcmd_set_file_window(int file, unsigned int offset, unsigned int length);   /* 0x15b9d8: command 41 */
void sndcmd_cmd43_send(int channel, int a, unsigned int b);  /* 0x15baa8: command 43 (stream parent; checks the channel) */
void sndcmd_cmd44_send(unsigned int channel, unsigned int parent, unsigned int spu, int a, int b, int c, unsigned int d);   /* 0x15bb58: command 44 */
int sndcmd_stream_request_start(unsigned int channel);     /* 0x15bd88: command 47 */
int sound_check_iop_error_state(void);                     /* 0x15c038: -1 CD error, -2 stalled, 0 fine */
void sndcmd_stream_set_volumes(int channel, int left, int right, int third);   /* 0x15c128: command 58 */
void sndcmd_set_master(int a, int b);                      /* 0x15c1b0: command 61 */
int stream_channel_alloc(int prefer_kind2);                /* 0x15c328: a stream index claimed, -1 none, -4 sound off */
int spu_voice_alloc();                                     /* 0x15c418: no parameter list, since sound_update passes a -1 that nothing reads (verified) */

/* The sound-effect sample table (0x20-byte records). */
typedef struct SfxSample {
    char unknown_00[0x10];       /* +0x00 nothing in the game's code reads it (verified: sound_load_bank,
                                  * sound_voice_start, sound_descriptor_volume use +0x10 on) */
    short id;                    /* +0x10 (verified) */
    unsigned short pitch_rate;   /* +0x12 times the pitch table's value over 48000 is a voice's pitch (verified: sound_descriptor_volume) */
    unsigned int length;         /* +0x14 bytes, the length of the file window (verified: sound_voice_start) */
    unsigned int position;       /* +0x18 bit 25 a two-channel stream sample; shifted left 11 it is the offset of its data (verified) */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
} SfxSample;
typedef struct SfxBank {
    unsigned int magic;          /* +0x00 "SFX0" (verified: sound_load_bank) */
    unsigned int version;        /* +0x04 0x10008, version 1.8 (verified: sound_load_bank) */
    unsigned int data_length;    /* +0x08 bytes of the bank's data loaded to SPU RAM, the file window's length
                                  * (verified: sound_load_bank) */
    char unknown_0c[0x04];       /* +0x0c nothing uses it by name; its meaning is open */
    unsigned int data_offset;    /* +0x10 where that data starts in the file (verified: sound_load_bank) */
    unsigned int data_base;      /* +0x14 added to a sample's offset for the file window (verified: sound_voice_start) */
    unsigned int count;          /* +0x18 samples (verified) */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    SfxSample *samples;          /* +0x20 (verified) */
} SfxBank;
extern SfxBank sfx_bank AT(0x41cfc0);
SfxSample *sfx_sample_by_id(int id);                       /* 0x15c438: the sample whose id matches, or 0 */

/* The soft voice free list (linked through SoundVoice.next) and counts. */
extern SoundVoice *soft_voice_free_list AT(0x40fb2c);
extern int soft_voice_free_count AT(0x40fb30);
extern int soft_voice_active_count AT(0x40fb34);
/* ---- soft voices, ramps, occlusion, pause and stop (0x15c840-0x160600) ---- */
int soft_voice_release(SoundVoice *v);                    /* 0x15c840: back to the free list; 1, or 0 for a null voice */
void sound_master_fade_step(void);                        /* 0x15c948 */
void sound_pan_step(SoundVoice *v);                       /* 0x15ca88 */
void sound_voice_start(SoundVoice *v);                    /* 0x15ccb0 */
void soft_voice_mute(SoundVoice *v, int ramp);            /* 0x15d950: ramp is the caller's a1, passed on to soft_voice_set_volume (verified) */
void soft_voice_update_effects(SoundVoice *v);            /* 0x15d978 */
int sound_out_of_range(SoundVoice *v);                    /* 0x15da18: 1 when the voice is too far to hear */
void soft_voice_volume_ramp_step(SoundVoice *v);          /* 0x15dd98 */
void sound_occlusion_update(SoundVoice *v);               /* 0x15de38 */
int sound_occluded(SoundVoice *v);                        /* 0x15e008 */
void sound_iop_sync_step(void);                           /* 0x15e628 */
/* sound_stop_all, sound_pause_all, sound_resume_all, sound_frame_update and sound_sync are declared in screen.h (they return 0, -4 or -5). */
void sound_positional_falloff(SoundVoice *v);             /* 0x15ce90: the voice's loudness per side (pan_target) from its volume, distance and direction */
void sound_update(void);                    /* the per-frame update of every voice */
void sound_wait_for_sync_flag(void);                      /* 0x15e838 */
void sndcmd_fx_on(int voice);                             /* 0x15b728: effects on for a voice */
/* The occlusion tester sound_register_occlusion_test stored (level_sound_occluded): listener, source, result gain. */
extern int (*sound_occlusion_test)(RwV3d *listener, RwV3d *source, float *gain) AT(0x40fb04);
extern SoundListener sound_listener AT(0x41cff0);        /* the listener: its eye is the point sounds are heard from (verified: sound_positional_falloff, sound_out_of_range) */
/* The game's listener hooks (gp-relative; sound_register_listener_callbacks and sound_set_listener_camera store them): */
extern void (*sound_user_position_cb)(int user, RwV3d *out) AT(0x40fafc);   /* the position of a voice's user object (inferred) */
extern long (*sound_user_present_cb)(int user) AT(0x40fb00);                  /* nonzero while the user object exists (inferred) */
extern void *sound_stream_source AT(0x40fb08);                                 /* set by sound_set_stream_source (role open) */
extern void (*sound_free_hook)(void *memory) AT(0x40fb10);                    /* inferred: the free hook (sound_register_allocator) */
extern void (*sound_error_callback)(void) AT(0x40fb14);                       /* sound_register_error_callback (role open) */
extern void (*sound_listener_cb)(int arg, RwV3d *listener) AT(0x40fb20);    /* called each update with the listener's eye (inferred) */
extern int sound_listener_cb_arg AT(0x40fb24);       /* the point sounds are heard from (inferred) */
extern unsigned short sound_pan_speed AT(0x40fb44);       /* the most a voice's pan moves in one update (verified: sound_pan_step) */
extern unsigned int sound_frame_serial AT(0x40faa4);      /* sound_iop_sync_step acks when it differs from the last sent (inferred) */
extern unsigned int sound_frame_serial_sent AT(0x40faf8);
extern volatile int sound_sync_pending AT(0x40fb3c);      /* set by sound_reap_finished_voices, cleared by sound_iop_sync_step; sound_wait_for_sync_flag
                                                          * waits on it in an empty loop, so it is volatile (verified: that loop loads it each time) */
extern int sound_stop_wait_frames AT(0x40fb4c);           /* how many updates sound_stop_all may pump while voices remain (inferred) */
extern float sound_gain_table[][10] AT(0x522ee0);         /* 47 rows, decibel -40..6, by column (verified: sound_gain) */
void soft_voice_init(SoundVoice *v);                       /* 0x15c4a0 */
SoundVoice *soft_voice_alloc(void);                        /* 0x15c798 */

/* ---- sound startup callees; signatures inferred from the call sites ---- */
void soft_voice_pool_destroy(void);                        /* 0x15c8f0 */
void soft_voice_pool_create(int count);                    /* 0x15c6d0 */
void sound_volume_table_init(void);                        /* 0x15e860 */
void sound_pitch_table_init(void);                         /* 0x15e918 */
int sound_reset(void);                                     /* 0x15ee78: 0, or -4 when sound is off */
int sound_master_fade(int ticks, float target);            /* 0x15f238: 0, or -4 when sound is off */
int sound_set_master_db(int db);                           /* 0x15f2b8: 0, or -4 when sound is off */
int sound_set_master(float volume);                        /* 0x15f3d8: 0 */
int sound_register_listener_callbacks(void (*position)(int user, RwV3d *out), long (*present)(int user));   /* 0x15f4d8: 0, -4 sound off, -2 a null pointer */
int sound_register_allocator(void *(*allocate)(unsigned int size), void (*release)(void *memory));   /* 0x15f538: 0, or -2 for a null pointer */
int sound_register_occlusion_test(int (*test)(RwV3d *listener, RwV3d *source, float *gain), unsigned int interval, int fade);   /* 0x15f560: 0, -4 sound off, -2 null test, -5 already registered */
int sound_register_error_callback(void (*callback)(void));   /* 0x15f5c8: 0, or -2 for null */
int sound_enable_error_trap(void);                         /* 0x15f5e0: 0, -4 sound off, -5 already on */
int sound_get_error_class(void);                           /* 0x15f620: 2 after a CD error or stall, else 1 */
int sound_load_bank(const char *name, SfxBank *bank);      /* 0x15f6e8: 0 on failure (inferred from sound_load_level_bank) */
int sound_load_level_bank(const char *name);               /* 0x15fb18: 0, -2 null name, -6 load failed */
int sound_unload_level_bank(void);                         /* 0x15fb90: 0 */
int sound_set_listener_camera(int arg, void (*callback)(int arg, RwV3d *listener));   /* 0x15fbf0: 0, -4 sound off, -2 null arg */
int sound_set_stream_source(void *source);                 /* 0x160cc0: 0, or -2 for null */
void sound_free(void *memory);                             /* 0x15c2f8 */

/* What sound_voice_query_status fills in (0x20 bytes at most; only the fields the callers read). */
typedef struct SoundVoiceStatus {
    int first_word;              /* +0x00 sound_init copies it to sound_system +0x28 (inferred: a count or an address) */
    unsigned char cd_error;      /* +0x04 */
    unsigned char cd_valid;      /* +0x05 */
    unsigned char stream_stall;  /* +0x06 */
    unsigned char event;         /* +0x07 the driver's 2-bit event of this report (inferred) */
    unsigned char ack_pending;   /* +0x08 */
    unsigned char event_channel; /* +0x09 the channel the event came with (verified: sound_iop_report_handler) */
    char unknown_0a[2];          /* +0x0a nothing uses it by name; its meaning is open */
    int spu_position;            /* +0x0c the channel's SPU address in the driver (inferred: SOUND89.IRX) */
    unsigned char load_mode;     /* +0x10 0 normal, 125 to 127 a load to SPU RAM (inferred: SOUND89.IRX) */
    unsigned char busy;          /* +0x11 nonzero while the voice or stream is still playing (verified: sound_stream_wait loops on it) */
    unsigned char ready;         /* +0x12 the driver's ready report (verified: sound_voice_query_status) */
    unsigned char voice;         /* +0x13 the SPU voice playing the channel, 80 for a load (verified:
                                  * sound_iop_report_handler) */
    unsigned char byte_14;       /* +0x14 a 2-bit code the driver keeps per channel; meaning open */
    char pad_15;                 /* +0x15 */
    unsigned short envelope;     /* +0x16 the voice's envelope level, ENVX (inferred: SOUND89.IRX) */
    int file_id;                 /* +0x18 the channel's file (inferred: sound-driver.md) */
    int play_address;            /* +0x1c the voice's play address, NAX (inferred: SOUND89.IRX) */
} SoundVoiceStatus;
extern SoundVoiceStatus sound_voice_status AT_ABS(0x41d5d0);   /* the buffer sound_stream_wait polls into (verified: 0x160e20) */
int sound_voice_query_status(int channel, SoundVoiceStatus *out);   /* 0x15bde8: inferred from the call sites */
void sndcmd_set_stream_spu_address(unsigned int spu_address, int sectors);   /* 0x15bfa0: arguments inferred (only a0 and a1 are set at the call) */
void sndcmd_unregister_file(int file);                     /* 0x15b8d8 */
void sndcmd_register_file_by_sector(int file, unsigned int sector, unsigned int bytes, int a3, int a4);   /* 0x15b7f0: inferred from sound_stream_open */
int sound_stream_open(unsigned int sector, int sectors, unsigned int spu_address);   /* 0x160cd8: the stream index, -1 none free, -2 no SPU address */
int sound_stream_wait(int stream);                         /* 0x160e20: 0 */

/* The sound system's block (sound_system, 0x70 bytes) seen field for field as sound_init copies it from its
 * configuration argument, which has the same layout (verified: sound_init copies these words offset for offset).
 * Only the fields sound_init touches; the names of the unnamed ones are inferred. */
typedef struct SoundSetup {
    unsigned int flags;          /* +0x00 */
    int soft_voices_free;        /* +0x04 as SoundSystem */
    int soft_voices_active;      /* +0x08 */
    unsigned int master_fade_total;   /* +0x0c */
    int master_fade_left;        /* +0x10 */
    float master_fade_from;      /* +0x14 */
    float master_volume;         /* +0x18 */
    float master_fade_to;        /* +0x1c */
    float volume_limit;          /* +0x20 */
    unsigned int spu_memory_left;   /* +0x24 SPU RAM left after the stream buffers: 0x1fafef (0x1fffff - 0x5010) minus
                                     * their bytes (verified: sound_init) */
    unsigned int iop_free_memory;   /* +0x28 the driver's free IOP memory budget, the status record's first word
                                     * (verified: sound_init, sound_iop_report_handler; meaning from sound-driver.md) */
    unsigned int stream_count;   /* +0x2c the sum of the three groups below (verified) */
    unsigned int occlusion_interval;   /* +0x30 as SoundSystem; sound_init does not copy it */
    int occlusion_fade;          /* +0x34 likewise */
    unsigned int tick;           /* +0x38 */
    unsigned int output_mode;    /* +0x3c */
    int media_mode;              /* +0x40 passed to sndcmd_set_media_mode when not 0 (verified) */
    float doppler_scale;         /* +0x44 1.0 when the configuration's is 0 or less (verified) */
    unsigned int default_range;  /* +0x48 */
    unsigned int voice_count;    /* +0x4c */
    unsigned short half_50;      /* +0x50 game_init sets 5887, sound_init copies it; nothing reads it (verified) */
    unsigned short half_52;      /* +0x52 game_init sets 4038, sound_init copies it; nothing reads it (verified) */
    unsigned int group_a_count;  /* +0x54 streams of the first group: two channels each, stereo (inferred) */
    unsigned int group_a_buffer; /* +0x58 bytes of each channel's buffer in the first group (verified) */
    unsigned int group_b_count;  /* +0x5c streams of the second group: one channel each (inferred) */
    unsigned int group_b_buffer; /* +0x60 buffer bytes in the second group (verified) */
    unsigned int group_c_count;  /* +0x64 streams of the third group: one channel, no buffer (inferred) */
    unsigned int group_c_buffer; /* +0x68 value passed with the third group's channel (verified) */
} SoundSetup;

int sound_rpc_init(void);                                  /* 0x15a4e0: negative on failure */
void sndcmd_spu_reset(void);                               /* 0x15aeb8 */
void sndcmd_set_media_mode(int mode);                      /* 0x15ba38 */
void sndcmd_streamer_init(int a0, unsigned int stream_count, int a2);   /* 0x15aed8: arguments inferred from sound_init */
void *sound_malloc(unsigned int size);                     /* 0x15c2c0 */
void sndcmd_stream_channel_buffers(int channel, unsigned int address, unsigned int size);   /* 0x15afa0: inferred from sound_init */
int sound_set_max_stream_limit(unsigned int limit);        /* 0x15af48: -1 when the limit is over 48, else 0 (verified) */
void sndcmd_query_iop_free_memory(void);                   /* 0x15bd08 */
int sound_init(SoundSetup *config);                        /* 0x15ead0: 0, -5 already initialised, -2 the IOP did not start; a null config only resets */

/* What sound_get_last_file_info fills in: the last file the IOP registered (four words; roles open). */
typedef struct SoundFileInfo {
    int word[4];
} SoundFileInfo;
void sound_get_last_file_info(SoundFileInfo *out);         /* 0x15bf78 */
void sound_status_error_callback(const char *message);     /* 0x15c270: calls the registered error callback (or prints) when the error trap is on */
void sndcmd_free_sound_table(void);                        /* 0x15b9a8 */
void sndcmd_alloc_sound_table(unsigned int count);         /* 0x15b970 */
void sndcmd_free_file_table(void);                         /* 0x15b950 */
void sndcmd_alloc_file_table(unsigned int count);          /* 0x15b918 */
void sndcmd_register_file_by_path(int file, const char *path, int a2);   /* 0x15b878: inferred from sound_load_bank */
void sndcmd_register_sound_spu_address(int sound, unsigned int address);   /* 0x15b7a8: inferred from sound_load_bank */

/* ---- the stream channel status record ----
 * What sound_voice_query_status fills in for a stream channel, 0x20 bytes, field by field (verified: its
 * disassembly; the roles are open). SoundVoiceStatus above is the same record seen by the callers. */
typedef struct SoundChannelStatus {
    int iop_free_memory;         /* +0x00 the driver's free IOP memory budget (verified: sound_iop_report_handler word
                                  * M+2; meaning from sound-driver.md) */
    unsigned char cd_error;      /* +0x04 iop_cd_error */
    unsigned char cd_valid;      /* +0x05 iop_cd_valid */
    unsigned char stream_stall;  /* +0x06 iop_stream_stall */
    unsigned char event;         /* +0x07 the 2-bit event a channel report carried, 0 none (inferred:
                                  * sound_iop_report_handler) */
    unsigned char ack_pending;   /* +0x08 the low byte of sndcmd_ack_pending */
    unsigned char event_channel; /* +0x09 the channel that event came with (verified: sound_iop_report_handler) */
    char pad_0a[2];              /* +0x0a alignment */
    int spu_position;            /* +0x0c the channel's SPU address in the driver, record +0xc490 (+0xc4a4 in load mode
                                  * 125) (inferred: SOUND89.IRX) */
    unsigned char load_mode;     /* +0x10 0 normal, 125 to 127 a load to SPU RAM; 0 links the voice to the channel
                                  * (verified: sound_iop_report_handler; meaning from SOUND89.IRX) */
    unsigned char busy;          /* +0x11 1 unless the channel's state (sndcmd_channel_state) is 0 or 3 */
    unsigned char ready;         /* +0x12 the driver's ready report, sndcmd_channel_flags[channel] (verified:
                                  * sound_voice_query_status, voice_stream_ready in sound_update) */
    unsigned char voice;         /* +0x13 the SPU voice playing the channel, 80 when the load mode is not 0 (verified:
                                  * sound_iop_report_handler) */
    unsigned char byte_14;       /* +0x14 a 2-bit code the driver keeps per channel (record +0xc4bb: 0, 1 or 3); no EE
                                  * code reads it (inferred: SOUND89.IRX) */
    char pad_15;                 /* +0x15 alignment before the halfword (verified: nothing stores it) */
    unsigned short envelope;     /* +0x16 the voice's envelope level, ENVX, sampled by the driver (inferred:
                                  * SOUND89.IRX) */
    int file_id;                 /* +0x18 the channel's file id, record +0xc4c8 (inferred: SOUND89.IRX,
                                  * sound-driver.md) */
    int play_address;            /* +0x1c the voice's current play address, NAX (inferred: SOUND89.IRX) */
} SoundChannelStatus;
extern int sndcmd_status_word AT(0x40fac4);      /* written by the IOP report handler; copied to the status record's first word (open) */
extern int sndcmd_status_b7 AT(0x40fa94);        /* read as a byte, record +7 (open) */
extern int sndcmd_status_b9 AT(0x40fa98);        /* read as a byte, record +9 (open) */
extern int sndcmd_channel_w0[] AT(0x522d50);     /* per channel, words (open) */
extern unsigned char sndcmd_channel_b0[] AT(0x5212b0);   /* per channel (open) */
extern unsigned char sndcmd_channel_b2[] AT(0x522d20);   /* per channel (open) */
extern unsigned char sndcmd_channel_b3[] AT(0x522e10);   /* per channel (open) */
extern unsigned short sndcmd_channel_h0[] AT(0x522b40);  /* per channel, halfwords (open) */
extern int sndcmd_channel_w1[] AT(0x522c60);     /* per channel, words (open) */
extern int sndcmd_channel_w2[] AT(0x522ba0);     /* per channel, words (open) */

int sound_voice_get_state(int voice);                     /* 0x15b660: sndcmd_voice_state[voice], or -1 when voice > 48 (verified: disassembly) */

/* four floats, moved as two doublewords */
typedef struct SoundVec { float x, y, z, w; } __attribute__((aligned(8))) SoundVec;

/* The four floats as a SoundVec, by value. */
static __inline__ SoundVec sound_vec(float x, float y, float z, float w)
{
    SoundVec v = { x, y, z, w };

    return v;
}

#endif

extern char sound_slot_pool[75][24] AT(0x413f80);   /* the 75 sound records active_sounds points into: 24 bytes each, sizeof(ActiveSound) (verified: sound_slots_reset's stride) */
void sound_slots_reset(void);   /* 0x155708: links active_sounds[i] to the pool, clears the groups and counts (verified) */
int voice_line_alive(int handle);   /* 0x155d78: sound_handle_status of the handle (verified); cutscene_draw_subtitle passes it cutscene_current_actor, which is then a voice handle more than an actor (open) */
void sound_init_hook(void);   /* 0x155e00: empty (verified) */

/* ---- sound_iop_report_handler ----
 * The IOP's report buffer sound_rpc_receive is read as words: [0] the number of channel reports, then 5 words each,
 * then a serial, three words of voice states (16 voices of 2 bits each), and the status block (verified: disassembly). */
void sound_iop_report_handler(void);   /* 0x15b038: reads the IOP's report buffer into the channel and voice tables and the status words (verified) */
void sound_reap_finished_voices(void);   /* 0x15e680 */
extern int sndcmd_status_d AT(0x41143c);   /* report word, role open */
extern int sndcmd_status_e AT(0x411440);   /* report status word 0, role open */
extern int sndcmd_status_f AT(0x411444);   /* report status word 1, role open */
extern int sndcmd_status_k AT(0x411448);   /* report status word 6, role open */
extern int sndcmd_status_l AT(0x41144c);   /* report status word 7, role open */
extern int sndcmd_report_array_a[10] AT(0x522e40);   /* nine words copied from the report; role open */
extern int sndcmd_report_array_b[10] AT(0x522e68);   /* the next nine; role open */
extern int sndcmd_report_array_c[10] AT(0x522e90);   /* the next nine; role open */
extern int sndcmd_report_array_d[10] AT(0x522eb8);   /* the next nine; role open */
