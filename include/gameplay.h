/* gameplay.h: what the doors, sound actors, props, holo targets, shooting
 * ranges and characters (NPCs) of src/ share: the generic helpers they call
 * and the data blocks that follow the actor record. Offsets are from the
 * disassembly (verified) unless marked. */
#ifndef GAMEPLAY_H
#define GAMEPLAY_H
#include "rlh.h"
#include "actor.h"
#include "trigger.h"

/* Save/load of one field or block: `mode` bit 2 means loading; they return
 * the bytes used (4 for a field; verified: door_serialize). */
int serialize_u32(void *field, char *buffer, int mode);
int serialize_actor_base(Actor *actor, char *buffer, int mode);

/* Plays a sound on an actor and returns its handle (0 if none). The two
 * floats are a volume and a pitch or range (inferred). */
int actor_play_sound(int sound, Actor *actor, int a2, int a3, float f12, float f13);
void actor_sound_stop(int handle, float fade);      /* 0x195138 */

float rand_float_range(float low, float high);      /* 0x1cf700 */
int rand_index(int count);                          /* 0x1cf648: 0 .. count-1 or 0..count (open) */

void actor_delete(Actor *actor);                    /* 0x18bdc8 */

/* The sound actor's data block, which starts at actor +0x168 (the port's
 * notes: sound_actor_init). Offsets here are from that start. */
typedef struct SoundActorData {
    char unknown_00[0x14];
    int near_trigger_a;          /* +0x14 sound_actor_active: a trigger that must be set; 255 none (verified) */
    int near_trigger_b;          /* +0x18 a second one; both count only when neither is 255 (verified) */
    int start_trigger;           /* +0x1c set while it plays (verified) */
    int stop_trigger;            /* +0x20 cleared when it starts (verified) */
    char unknown_24[0x04];
    float play_arg_b;            /* +0x28 passed to actor_play_sound as f13 (verified); also read by sound_actor_active */
    int play_arg;                /* +0x2c passed as a3 (verified) */
    int region;                  /* +0x30 region id the listener must be inside (region_contains_point); 0 none (verified) */
    int range_mode;              /* +0x34 sound_actor_active: 0 judged at the controlled actor, 1 at the camera, else both (verified use; meaning inferred) */
    int range_mode2;             /* +0x38 second selector read with it (verified use; meaning open) */
    int sound;                   /* +0x3c the first sound (verified) */
    float play_arg_a;            /* +0x40 passed as f12 (verified) */
    float fade;                  /* +0x44 stop fade (verified) */
    char unknown_48[0x04];
    int multi;                   /* +0x4c pick among the slots (verified) */
    float gap_min, gap_max;      /* +0x50 +0x54 the repeat delay range, seconds (verified) */
    int stop_on_repeat;          /* +0x58 stop the second handle before a repeat (verified) */
    int slots[9];                /* +0x5c sound ids; 0 unused (verified) */
    int playing;                 /* +0x80 (verified) */
    float timer;                 /* +0x84 seconds to the next repeat (verified) */
    int handle;                  /* +0x88 (verified) */
    int handle2;                 /* +0x8c the repeat's (verified) */
    int slot;                    /* +0x90 last slot used (verified) */
    int repeat;                  /* +0x94 repeat mode: 2 or more picks at random (verified) */
    int was_near_actor;          /* +0x98 sound_actor_active: the last test at the controlled actor (verified) */
    int was_near_camera;         /* +0x9c the last test at the camera (verified) */
    int active_result;           /* +0xa0 the last result (verified) */
} SoundActorData;

int sound_actor_active(Actor *actor);               /* 0x12af58 */

/* A prop's data block, which starts at actor +0x168. */
typedef struct PropData {
    int model_now;               /* +0x00 the model group last set by prop_update (verified use; role inferred) */
    char unknown_04[0x10];
    float message_74_value;      /* +0x14 answered to message 0x74 (inferred) */
    char unknown_18[0x0c];
    int clear_body_flag;         /* +0x24 zero: prop_update clears the body's +0x10 (verified; meaning open) */
    int alt_clip;                /* +0x28 nonzero: the active clip is clip_b's, else clip_a's (verified use; meaning inferred) */
    char unknown_2c[0x0c];
    int active_trigger;          /* +0x38 the trigger that makes the prop act (verified) */
    int spline;                  /* +0x3c nonzero: a camera-spline index the prop travels along (verified use; inferred) */
    float spline_speed;          /* +0x40 units a second along it (verified use) */
    char unknown_44[0x04];
    int swap_model;              /* +0x48 the model group the swap trigger switches to; 0 none (verified use) */
    int swap_trigger;            /* +0x4c (verified use) */
    int has_sound;               /* +0x50 message 1 toggles only when set (inferred); prop_update runs prop_beam_update when set */
    char unknown_54[0x18];
    int toggle_sound;            /* +0x6c sound id the toggle plays (inferred) */
    char unknown_70[0x10];
    int handle_a;                /* +0x80 sound handle (inferred) */
    int handle_b;                /* +0x84 sound handle of the toggle (inferred) */
    int clip_a;                  /* +0x88 clip set by message 0x8b/0x68 (inferred) */
    int clip_b;                  /* +0x8c clip set by message 0x8b/1 (inferred) */
    float spline_pos;            /* +0x90 where on the spline it is (verified use) */
    int turning;                 /* +0x94 nonzero while turning toward turn_target (verified use) */
    int sound_on;                /* +0x98 toggled by message 1 (inferred) */
    char unknown_9c[0x04];
    float turn_target;           /* +0xa0 degrees (verified use) */
    float turn_rate;             /* +0xa4 degrees a second (verified use) */
    float turn_angle;            /* +0xa8 degrees now (verified use) */
} PropData;

#define ACTOR_BODY(actor) (*(void **)((char *)(actor) + 0x160))   /* body record, open */
#define ACTOR_STATE(actor) (*(int *)((char *)(actor) + 0x270))    /* state of a prop or character */

/* The controlled actor (the player, or a character under remote control;
 * verified: sound-camera-rules.md). */
extern Actor *controlled_actor AT(0x410124);

/* actor_send_message(target, sender, message, data, reply) 0x18fc40: the
 * argument roles are inferred from armor_charger_message. */
int actor_send_message(Actor *target, Actor *sender, int message, int data, void *reply);
void actor_change_model(Actor *actor, int model);   /* 0x190f78 */
int scriptent_use_message(Actor *actor, int a1, int message, void *data, void *data2);   /* 0x102460 */
int collision_box_walls();                          /* 0x1a5d60, used as a body callback */

int actor_clip_done(Actor *actor);                  /* 0x1920e0 */
#define ACTOR_OWNER(actor) (*(Actor **)((char *)(actor) + 0xa0))   /* an actor it reports to (inferred) */

/* The growth effect's table (0x3c1060): textures by index (inferred). */
extern int growth_table[] AT(0x3c1060);
/* model_apply_growth 0x1c2838 hands a clump its growth parameters. */
void model_apply_growth(void *clump, void *parameters, int texture);

/* The shooting range's targets: a list of (actor, open) pairs. */
typedef struct RangeTarget { Actor *actor; int unknown_04; } RangeTarget;
/* The number of targets. A macro on the address, not an extern with AT: the
 * compiler then reloads its high half in the loops, as the original does,
 * which keeps the callers' frames the original's size (verified: the
 * frame sizes of shooting_range_message and range_raise_random). */
#define range_target_count (*(int *)0x4111cc)
extern RangeTarget range_targets[] AT(0x4128c0);
int rand_short(void);                               /* 0x1cf628 */
int range_raise_random(Actor *range);               /* 0x1307b8 */
void range_reward(Actor *range);                    /* 0x1309b8 */

/* The character clip tables at 0x2b80e8: rows of (character type, entries,
 * entry count), ended by a row of type 0 (verified: npc_clip_interruptible).
 * An entry is 16 bytes. */
typedef struct NpcClipEntry {
    int clip;                    /* +0x00 (verified) */
    char unknown_04[0x08];       /* open */
    int flag;                    /* +0x0c nonzero: the clip is not interruptible; zero: an idle variant (verified) */
} NpcClipEntry;
typedef struct NpcClipRow {
    int type;                    /* +0x00 character type; 0 ends the table (verified) */
    NpcClipEntry *entries;       /* +0x04 */
    int count;                   /* +0x08 */
} NpcClipRow;
extern NpcClipRow npc_clip_table[] AT(0x2b80e8);
extern int npc_talk_clips[4] AT(0x2b8278);   /* {1, 160, 161, 163} (verified: prologue-rules.md) */

int anim_clip_lookup(int clip, int group);          /* 0x19de48 */
int rand_int_range(int lo, int hi);                 /* 0x1cf6a0 */
int cinematic_mode_get(void);                       /* 0x1d0960 */
int npc_clip_interruptible(Actor *actor);           /* 0x130bc8 */
NpcClipEntry *npc_pick_idle_variant(Actor *actor, int type, NpcClipRow *table, int group);   /* 0x130c60 */

/* Game messages the generic actor handlers see (open: only those used). */
#endif
