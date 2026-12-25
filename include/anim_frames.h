/* anim_frames.h: the globals the frame-animation helpers share (the end-callback setup, the frame search). */
#ifndef ANIM_FRAMES_H
#define ANIM_FRAMES_H
#include "anim.h"
#include "renderware.h"

/* The frame animation anim_set_end_callback attaches its callbacks to
 * (read as the first argument of rw_frameanim_attach_animation; who sets
 * it is open; inferred role). */
extern void *anim_end_callback_target AT(0x411280);
/* Set to 1 by anim_set_end_callback after each attach (verified store; meaning open). */
extern int anim_end_callback_set AT(0x411284);
/* The frame search's stop flag: set once the wanted frame (or tagged atomic) has been found; every frame callback returns 0 while it is set (verified: anim_find_frame_cb). */
extern int anim_find_done AT(0x411288);
/* The frame the search last visited, so the found one when the flag is set (verified: stored on every visit). */
extern void *anim_find_current AT(0x411290);
/* The frame names ids 0-15 stand for: anchor, pivot, muzzle, ejector, laser, Nickgrip, Droidgrip, Droidback, muzzle2, ejector2, controller, seat1, seat2, muzzle3, ejector3, tail (the port's findings.md; verified). */
extern const char *anim_frame_names[16] AT(0x341bf0);
/* The 4 bytes at 0x410220: the 3-character material tag anim_find_frame_by_id's atomic search (id 0x12) looks for (inferred). */
extern const char anim_atomic_tag[4] AT_ABS(0x410220);
/* RenderWare's string compare, called through a pointer (RwEngineInstance's string functions; inferred). Returns 0 on equal. */
extern int (*rw_string_compare)(const char *a, const char *b) AT_ABS(0x3dd118);
/* "blend": the track name whose end callback is the upper layer's (verified: strcasecmp in anim_set_end_callback). */
extern const char anim_upper_track_name[] AT(0x410218);

/* The lip-sync state anim_lip_sync steps: the speaking line's jaw levels.
 * The game keeps one at 0x2b7978 (npc.h's TalkLine is the same record,
 * with the speaker at +0x10 and a flag at +0x14; verified: the port's
 * findings.md says anim_lip_sync reads only +0, +4, +8, +0xc and +0x18). */
typedef struct LipSync {
    unsigned char *levels;       /* +0x00 4-bit jaw levels, two per byte, high nibble first; 0 when none (verified) */
    unsigned int step;           /* +0x04 the next step; each level lasts two steps, odd ones averaged with the next (verified) */
    unsigned int length;         /* +0x08 the step count (verified) */
    int handle;                  /* +0x0c the voice line's sound handle (verified) */
    struct Actor *speaker;       /* +0x10 = TalkLine.speaker (verified: same record, npc_message) */
    int active;                  /* +0x14 = TalkLine.active (verified: npc_update) */
    float jaw_scale;             /* +0x18 scales the jaw's angle; npc_message stores a talk message's value or 1.0
                                  * (verified) */
} LipSync;

/* The level's lip table (header +0xa8 / +0xac; the port's voice-start.md): 0x3c-byte records. */
typedef struct LipRecord {
    unsigned char *levels;       /* +0x00 the 4-bit levels (verified: copied to LipSync.levels) */
    char unknown_04[0x04];       /* +0x04 nothing reads it (verified: by name) */
    int line;                    /* +0x08 the voice line id (verified) */
    char unknown_0c[0x14];       /* +0x0c nothing reads it (verified: by name) */
    unsigned int length;         /* +0x20 the step count; 0 is taken as 99999 (verified) */
    char unknown_24[0x18];       /* +0x24 nothing reads it (verified: by name) */
} LipRecord;
extern LipRecord *lip_records AT(0x4109a8);    /* lip_record_count of them (verified) */
extern int lip_record_count AT(0x4109e0);
/* 0x1eb518: starts lip sync for a voice line: fills *out from its record, pauses the voice (verified); 1 when the line has a record, else 0 with out->levels cleared. */
int voice_lip_data(int line, int handle, LipSync *out);

/* The frame-search callback's data: the id wanted (verified). */
typedef struct FrameSearch { int id; } FrameSearch;
/* The frame walk's data, built by anim_frames_pose_to_keys (verified from its caller). */
typedef struct PoseKeysInfo {
    const char *from;            /* +0x00 the animation whose key 0 becomes key 1 (anim_clip_special_rate's name) */
    const char *to;              /* +0x04 the animation written ("blend") */
    void *root_frame;            /* +0x08 the root frame, which uses its own pose for both keys */
} PoseKeysInfo;

/* Frame-walk callbacks (RwFrameForAllChildren / rw_frameanim_*; signatures verified from the definitions). */
void *anim_frame_pose_to_keys_cb(void *frame, PoseKeysInfo *info);              /* 0x19c640 */
void *anim_find_frame_cb(void *frame, FrameSearch *info);                      /* 0x19c8e8 */
RpAtomic *anim_find_atomic_by_tag_cb(RpAtomic *atomic, const unsigned char *tag);   /* 0x19c868 */
void *anim_clip_end_cb(void *obj, void *frame, AnimState *anim, float time);   /* 0x19c360 */
void *anim_frame_detach_named_cb(void *frame, void *unused, void *obj);        /* 0x19c820 */
void *anim_set_end_callback(void *obj, AnimState *anim);                       /* 0x19c548 */
void *anim_set_end_callbacks_frame(void *frame, void *anim);                   /* 0x19c5e8 */
/* anim_lip_sync 0x19d4f0: also reads the line (a1) (verified). npc.h's TalkLine
 * is the same record as LipSync; creature_message calls it without a second
 * argument, as the original does (a1 is whatever it holds then; open). */
void anim_lip_sync(AnimState *anim, LipSync *lip);

/* Two routines of the animation code no export entry names (callbacks/helpers
 * the frame-animation code calls): */
/* The frame-animation walk's callback that stops the named animation
 * (animation, flag, clump) on `clump` when both are non-zero (verified: its words; written in
 * anim_frame_pose_to_keys_cb.c). */
void *anim_frame_stop_named_cb(void *animation, void *flag, void *clump) AT_FN(0x19c7c8);
/* Writes the clump's current pose into the first two keys of the "blend"
 * track (to) from the animation `from`: a walk of the clump's frames with
 * anim_frame_pose_to_keys_cb, whose data is {from, to, root_frame}
 * (verified from the call; anim_clip_special_rate returns the animation
 * name pointer that is passed as `from`). */
void anim_frames_pose_to_keys(void *clump, const char *from, const char *to, void *root_frame);   /* 0x19cc30 */
#endif
