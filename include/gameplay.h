/* gameplay.h: what the doors, sound actors, props, holo targets, shooting
 * ranges and characters (NPCs) of src/ share: the generic helpers they call
 * and the data blocks that follow the actor record. Offsets are from the
 * disassembly (verified) unless marked. */
#ifndef GAMEPLAY_H
#define GAMEPLAY_H
#include "rlh.h"
#include "renderware.h"
#include "actor.h"
#include "trigger.h"

/* Save/load of one field or block: `mode` bit 2 means loading; they return
 * the bytes used (4 for a field; verified: door_serialize). */

/* Plays a sound on an actor and returns its handle (0 if none). The two
 * floats are a volume and a pitch or range (inferred). */
int actor_play_sound(int sound, Actor *actor, int a2, float f12, float f13, int a3);   /* 0x195028: the parameters in the original's order (verified 2026-11-09: EABI gives them the same registers in any order, but the order of the argument moves before a call shows it; pass 2, batch 003) */
void actor_sound_move(int handle, RwV3d *to);   /* 0x194f98 (args from prop_beam_update) */
void actor_sound_stop(int handle, float fade);      /* 0x195138 */



/* The sound actor's data block, which starts at actor +0x168 (the port's
 * notes: sound_actor_init). Offsets here are from that start. */
typedef struct SoundActorData {
    char unknown_00[0x14];       /* words 0-4: nothing in the game's code reads them (verified: by name) */
    int near_trigger_a;          /* +0x14 sound_actor_active: a trigger that must be set; 255 none (verified) */
    int near_trigger_b;          /* +0x18 a second one; both count only when neither is 255 (verified) */
    int start_trigger;           /* +0x1c set while it plays (verified) */
    int stop_trigger;            /* +0x20 cleared when it starts (verified) */
    char unknown_24[0x04];       /* word 9: nothing in the game's code reads them (verified: by name) */
    float play_arg_b;            /* +0x28 passed to actor_play_sound as f13 (verified); also read by sound_actor_active */
    int play_arg;                /* +0x2c passed as a3 (verified) */
    int region;                  /* +0x30 region id the listener must be inside (region_contains_point); 0 none (verified) */
    int range_mode;              /* +0x34 sound_actor_active: 0 judged at the controlled actor, 1 at the camera, else both (verified use; meaning inferred) */
    int range_mode2;             /* +0x38 second selector read with it (verified use; meaning open) */
    int sound;                   /* +0x3c the first sound (verified) */
    float play_arg_a;            /* +0x40 passed as f12 (verified) */
    float fade;                  /* +0x44 stop fade (verified) */
    char unknown_48[0x04];       /* word 18: nothing in the game's code reads them (verified: by name) */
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
    char unknown_04[0x10];       /* words 1-4: nothing in the game's code reads them (verified: by name) */
    float message_74_value;      /* +0x14 answered to message 0x74 (inferred) */
    char unknown_18[0x0c];       /* words 6-8: nothing in the game's code reads them (verified: by name) */
    int solid;                   /* +0x24 word 9: zero and the prop never collides: prop_init clears its flags,
                                  * prop_update its body's +0x10 (verified) */
    int alt_clip;                /* +0x28 nonzero: the active clip is clip_b's, else clip_a's (verified use; meaning inferred) */
    int sway;                    /* +0x2c word 11 nonzero: prop_init registers the prop for vertex sway (verified use) */
    char unknown_30[0x04];       /* word 12: nothing in the game's code reads them (verified: by name) */
    float sway_amplitude;        /* +0x34 word 13 the amplitude world_add_sway gives the sway record (verified use) */
    int active_trigger;          /* +0x38 the trigger that makes the prop act (verified) */
    int spline;                  /* +0x3c nonzero: a camera-spline index the prop travels along (verified use; inferred) */
    float spline_speed;          /* +0x40 units a second along it (verified use) */
    int keep_blend;              /* +0x44 word 17 nonzero: prop_init sets class flag 0x40, which keeps the normal blend
                                  * when drawn (verified: actor_draw_pass) */
    int swap_model;              /* +0x48 the model group the swap trigger switches to; 0 none (verified use) */
    int swap_trigger;            /* +0x4c (verified use) */
    int is_beam;                 /* +0x50 word 20 nonzero: the prop is a beam; message 1 toggles it and prop_update
                                  * runs prop_beam_update (verified: prop_message, prop_update) */
    float beam_width;            /* +0x54 prop_beam_update: the beam's width, halved (verified use) */
    unsigned char beam_colour[4];   /* +0x58 prop_beam_update: blue, green, red bytes of the beam colour (alpha is 0x80); byte 3 unused (verified use) */
    int beam_sparks;             /* +0x5c nonzero: sparks and decals where the beam ends (verified use; role inferred) */
    int beam_damage;             /* +0x60 damage a creature or character hit by the beam takes each update; 0 none (verified use) */
    int beam_second_hit;         /* +0x64 nonzero: a second hit record is sent after the damage (verified use; role open) */
    int beam_second_amount;      /* +0x68 its amount (verified use) */
    int toggle_sound;            /* +0x6c sound id the toggle plays (inferred) */
    char unknown_70[0x08];       /* words 28-29: nothing in the game's code reads them (verified: by name) */
    int beam_end_sound;          /* +0x78 sound played where the beam ends (verified use) */
    int beam_hit_sound;          /* +0x7c first of the two sounds a hit actor is given (verified use) */
    int handle_a;                /* +0x80 sound handle (inferred) */
    int handle_b;                /* +0x84 sound handle of the toggle (inferred) */
    int clip_a;                  /* +0x88 clip set by message 0x8b/0x68 (inferred) */
    int clip_b;                  /* +0x8c clip set by message 0x8b/1 (inferred) */
    float spline_pos;            /* +0x90 where on the spline it is (verified use) */
    int turning;                 /* +0x94 nonzero while turning toward turn_target (verified use) */
    int sound_on;                /* +0x98 toggled by message 1 (inferred) */
    int beam_handle;             /* +0x9c the beam (beam_create's result) prop_beam_update keeps (verified use) */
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
void actor_change_model(Actor *actor, int model);   /* 0x190f78 */
int scriptent_use_message(Actor *actor, int a1, int message, void *data, void *data2);   /* 0x102460 */
int armor_charger_serialize(Actor *actor, int mode, char *buffer);   /* 0x12fa98 */

#define ACTOR_OWNER(actor) (*(Actor **)((char *)(actor) + 0xa0))   /* an actor it reports to (inferred) */

/* model_apply_growth 0x1c2838 hands a clump its growth parameters. */
void model_apply_growth(void *clump, void *parameters);   /* two parameters: its words read only a0 and a1, and its one caller, biogrowth_update, sets no third (verified 2026-11-21) */

/* The shooting range's targets: a list of (actor, open) pairs. */
typedef struct RangeTarget { Actor *actor; int unknown_04; } RangeTarget;
/* The number of targets. A macro on the address, not an extern with AT: the
 * compiler then reloads its high half in the loops, as the original does,
 * which keeps the callers' frames the original's size (verified: the
 * frame sizes of shooting_range_message and range_raise_random). */
extern int range_target_count AT(0x4111cc);
extern RangeTarget range_targets[] AT(0x4128c0);
int range_raise_random(Actor *range);               /* 0x1307b8 */
void range_reward(Actor *range);                    /* 0x1309b8 */
extern struct ContainerItem range_receipt[6] AT(0x412610);   /* the receipt range_reward shows: item type and count in the first entry (verified; the name is inferred) */

/* The character clip tables at 0x2b80e8: rows of (character type, entries,
 * entry count), ended by a row of type 0 (verified: npc_clip_interruptible).
 * An entry is 16 bytes. */
typedef struct NpcClipEntry {
    int clip;                    /* +0x00 (verified) */
    char unknown_04[0x08];       /* +0x04 nothing reads it (verified: by name) */
    int flag;                    /* +0x0c nonzero: the clip is not interruptible; zero: an idle variant (verified) */
} NpcClipEntry;
typedef struct NpcClipRow {
    int type;                    /* +0x00 character type; 0 ends the table (verified) */
    NpcClipEntry *entries;       /* +0x04 */
    int count;                   /* +0x08 */
} NpcClipRow;
extern NpcClipRow npc_clip_table[] AT(0x2b80e8);
extern int npc_talk_clips[4] AT(0x2b8278);   /* {1, 160, 161, 163} (verified: prologue-rules.md) */

NpcClipEntry *npc_pick_idle_variant(Actor *actor, int type, NpcClipRow *table, int group);   /* 0x130c60 */

/* Game messages the generic actor handlers see (open: only those used). */

/* 0x12c4c8: a prop's message-driven state change (message 1 data; role inferred from prop_message). */
void prop_change_state(Actor *actor, void *data);   /* 0x12c4c8 */
int serialize_actor_base(Actor *actor, char *buffer, int mode);
int serialize_u32(void *field, char *buffer, int mode);   /* 0x1cc170: one aligned word; returns bytes used (verified) */
void holo_target_lower(Actor *actor, int hit);
void prop_start_turn(Actor *actor, float a, float b);   /* 0x12d2b8 */
void prop_beam_update(Actor *actor);   /* 0x12c6a8 */
float beam_segment_param(RwV3d *a, RwV3d *b, RwV3d *p);   /* 0x12c5e0: where p falls along a -> b in x and z, 0 when it is shorter than 1e-3 */
extern int prop_beam_ready AT(0x40f6c0);                  /* gp-0x78b0: set once prop_beam_update has cleared the last decal spot (verified) */
extern RwRGBA prop_beam_decal_colour AT_ABS(0x40f6c8);   /* the first colour of the beam's decals (verified use) */
extern RwV3d prop_beam_last_decal AT(0x412600);           /* where the last beam decal went (verified use) */
void prop_release(Actor *actor);   /* 0x12d270: empty */
void prop_init(Actor *actor);   /* 0x12c518 */
void gizmo_update(Actor *actor);   /* 0x12c478: spins the gizmo prop; the float at its data block's start is its scale (verified store; role inferred) */
void world_add_sway(Actor *actor);   /* 0x19f5f8: adds the actor to the vertex-sway table (arguments inferred from prop_init's call) */
int beam_trace_hit(Actor *ignore, RwV3d *from, RwV3d *to, Actor **hit_actor, RwV3d *hit_point, RwV3d *hit_normal);   /* 0x12a048: 0 nothing, 1 an actor, 2 to 4 a wall by surface type (see the file) */

/* The shooting range's data block (actor +0x168; shooting_range_update, shooting_range_message). */
typedef struct ShootingRangeData {
    char unknown_00[0x14];       /* words 0-4: nothing in the game's code reads them (verified: by name) */
    float duration;              /* +0x14 total seconds (inferred) */
    float delay_start_min;       /* +0x18 raise delay range at the start (inferred) */
    float delay_start_max;       /* +0x1c (inferred) */
    float delay_end_min;         /* +0x20 ... and at the end (inferred) */
    float delay_end_max;         /* +0x24 (inferred) */
    float pass_ratio;            /* +0x28 hit ratio that earns the reward (inferred) */
    int item_type;               /* +0x2c the item range_reward gives (verified use; ContainerItem.type) */
    int item_count;              /* +0x30 how many (verified use; ContainerItem.count) */
    char unknown_34[0x04];       /* word 13: nothing in the game's code reads them (verified: by name) */
    float time_left;             /* +0x38 (inferred) */
    float raise_timer;           /* +0x3c (inferred) */
    int raised;                  /* +0x40 targets raised (inferred) */
    int hits;                    /* +0x44 targets hit (inferred) */
} ShootingRangeData;
#define SHOOTING_RANGE_DATA(actor) ((ShootingRangeData *)((char *)(actor) + 0x168))

/* The holo target's data block (actor +0x168; holo_target_update, holo_target_message). */
typedef struct HoloTargetData {
    int model;                   /* +0x00 the model group holo_target_init gives actor_change_model (verified) */
    char unknown_04[0x10];       /* words 1-4: nothing in the game's code reads them (verified: by name) */
    int hits;                    /* +0x14 hits to lower it (inferred) */
    float time;                  /* +0x18 seconds it stays up (inferred) */
    char unknown_1c[0x10];       /* words 7-10: nothing in the game's code reads them (verified: by name) */
    int hits_left;               /* +0x2c (inferred) */
    float timer;                 /* +0x30 (inferred) */
} HoloTargetData;
#define HOLO_TARGET_DATA(actor) ((HoloTargetData *)((char *)(actor) + 0x168))

void automap_marker_init(Actor *actor);               /* 0x12dd08 */
void automap_marker_fire(Actor *actor);               /* 0x12dd10 */
void automap_marker_update(Actor *actor);             /* 0x12dd28 */
int automap_marker_message(Actor *actor, Actor *sender, int message, void *data, void *reply);   /* 0x12dd88 */
int automap_marker_serialize(Actor *actor, int mode, char *buffer);   /* 0x12ddb8 */
void particle_container_init(Actor *actor);           /* 0x12de28 */

/* The hive (hive_update): releases swarms and sends attackers (args inferred from hive_update's calls). */
void hive_release_swarm(Actor *hive, float a, float b, int c, int d, int e);   /* 0x144e48: the floats are hive data +0x18 and +0x14, the words +0x1c, +0x20 and +0x24 */
int hive_send_attacker(Actor *hive, Actor *target);   /* 0x145118: nonzero when an attacker was sent */
void hive_init(Actor *actor);                         /* 0x12fb28 */
void hive_update(Actor *actor);                       /* 0x12fb40 */
int hive_message(Actor *actor, Actor *sender, int message, void *data, void *reply);   /* 0x12fd10 */
void holo_target_init(Actor *actor);                  /* 0x1304a0 */
void shooting_range_init(Actor *actor);              /* 0x130750 */
int shield_type_counts(int type);                    /* 0x12fd60 */
int shield_recharge_serialize(Actor *actor, int mode, char *buffer);   /* 0x12fd78 */
void shield_recharge_init(Actor *actor);             /* 0x12fe08 */
void shield_recharge_update(Actor *actor);           /* 0x12fe48 */
int shield_recharge_message(Actor *actor, Actor *sender, int message, void *data, void *reply);   /* 0x12ffb0 */
void shield_init(Actor *actor);                      /* 0x130080 */
void shield_update(Actor *actor);                    /* 0x130098 */
int shield_message(Actor *actor, Actor *sender, int message, void *data, void *reply);   /* 0x130180 */
void biogrowth_init(Actor *actor);                    /* 0x12f840 */
void biogrowth_release(Actor *actor);                 /* 0x12f9c8 */
void armor_charger_init(Actor *actor);                /* 0x12f9d0 */

#endif
