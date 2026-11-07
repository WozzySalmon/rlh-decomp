/* creature.h: the creature (an actor with an AI) and its attack, clip and
 * AI tables. Offsets are from the disassembly (verified) unless marked. */
#ifndef CREATURE_H
#define CREATURE_H
#include "rlh.h"
#include "actor.h"

/* The creature record. It starts as an Actor (same offsets: use
 * `(Actor *)creature` to call actor functions); only the fields some
 * decompiled function uses are named. */
typedef struct Creature {
    char unknown_00[0x08];
    unsigned int flags;          /* +0x08 actor flags (verified) */
    unsigned int flags2;         /* +0x0c actor flags2; CREATURE2_SHAKE_QUEUED (verified) */
    char unknown_10[0x14];
    int type;                    /* +0x24 creature type; keys every table below (verified) */
    char unknown_28[0x38];
    RwV3d back_axis;             /* +0x60 an axis creature_dodge_space steps along, negated (verified use; meaning open) */
    char unknown_6c[0x24];
    RwV3d pos;                   /* +0x90 (verified) */
    char unknown_9c[0x08];
    void *attach;                /* +0xa4 (verified: creature_side_hit_clip) */
    char unknown_a8[0x28];
    AnimState *anim;             /* +0xd0 (verified) */
    char unknown_d4[0x8c];
    int *held;                   /* +0x160 a record whose word +0x14 death clears (verified); meaning open */
    char unknown_164[0x14];
    void *spawner;               /* +0x178 the spawn that made it; 0 none (verified: ch1-rules.md) */
    char unknown_17c[0x48];
    int attack_cache;            /* +0x1c4 cleared by creature_start_death_clip (verified); meaning open */
    char unknown_1c8[0xa8];
    int state;                   /* +0x270 AI state (verified: creature_is_down) */
} Creature;

#define CREATURE2_NOT_COUNTED 0x10000000   /* flags2: not in the live-creature count (inferred) */
#define CREATURE2_SHAKE_QUEUED 0x1000000   /* a queued camera shake waits (verified) */

/* A table row, 16 bytes, in the tables of creature type and model group
 * (group 0 matches any). Rows end with type 0. */
typedef struct AttackRow {
    int type;                    /* +0x00 creature type; 0 ends the table */
    int group;                   /* +0x04 model group; 0 any */
    struct AttackRecord *records;/* +0x08 */
    unsigned int count;          /* +0x0c records in the row */
} AttackRow;

/* An attack (or clip) record, 28 bytes; the first word is its clip. The
 * rest is open here. */
typedef struct AttackRecord {
    int clip;                    /* +0x00 (verified) */
    char unknown_04[0x18];
} AttackRecord;

/* The AI table's 16-byte rows (0x2b3a40): type, group, then open. */
typedef struct AiRecord {
    int type;                    /* +0x00; 0 ends the table */
    int group;                   /* +0x04 */
    char unknown_08[0x08];
} AiRecord;

/* Type-keyed 8-byte tables (type, value); a type of 0 ends it and its
 * value is the default. */
typedef struct TypeEntry {
    int type;
    int value;
} TypeEntry;

/* A damage-factor row (0x2b55f8): declaration word 0 and a factor; the
 * terminator (0) holds 1.0. */
typedef struct DamageFactor {
    int key;
    float factor;
} DamageFactor;

/* Shake slot, 20 bytes x 4 at 0x412310 (verified: creature_shake_slot_add). */
typedef struct ShakeSlot {
    Creature *creature;          /* 0 when free */
    float a, b, c, d;            /* camera_shake's four arguments, in order */
} ShakeSlot;

extern AiRecord creature_ai_table[] AT(0x2b3a40);
extern DamageFactor creature_damage_factors[] AT(0x2b55f8);
extern ShakeSlot creature_shake_slots[4] AT(0x412310);
extern AttackRow creature_death_clips[] AT(0x2b4f70);      /* death clips */
extern AttackRow creature_light_hit_clips[] AT(0x2b5230);  /* light-hit reactions */
extern AttackRow creature_side_hit_clips[] AT(0x2b54a0);   /* hit reactions by side */
extern AttackRow creature_get_up_clips[] AT(0x2b5510);

extern int creature_spawned_count AT(0x40f53c);   /* live spawned creatures (inferred; readers not traced) */

#define CLIP_DIE 108   /* default death clip (verified: ch1-rules.md) */

AttackRecord *creature_pick_attack(int type, AttackRow *table, int group);
AttackRecord *creature_attack_by_index(int type, AttackRow *table, int group, unsigned int index);
int creature_table_clip_or_default(Creature *creature, AttackRow *table, int default_clip);
int creature_start_death_clip(Creature *creature);
int anim_clip_lookup(int clip, int group);
int rand_short(void);   /* rand() & 0xffff (the port's notes) */
int cinematic_mode_get(void);
int actor_hit_side(Actor *actor, RwV3d *from, int two_way);
RwV3d *actor_target_position(void *target);
RwV3d *path_point_position(void *attach);          /* 0x192970 */

/* A segment search (segment_query_init ... actor_segment_iterate): at least
 * 0x70 bytes (inferred from the offsets those use). */
typedef struct SegmentQuery {
    Actor *current;              /* +0x00 the actor under test (verified: 0x1975c8) */
    char unknown_04[0x0c];
    RwV3d from;                  /* +0x10 (verified: segment_query_init) */
    char unknown_1c[0x04];
    RwV3d to;                    /* +0x20 (verified) */
    char unknown_2c[0x04];
    char unknown_30[0x10];       /* +0x30 four type/class filters (inferred: 0x1975c8) */
    unsigned int categories;     /* +0x40 actor categories (+0x104) it must share (verified) */
    unsigned int excluded;       /* +0x44 categories it must not share (verified; segment_query_set_field_44) */
    float fraction;              /* +0x48 where along the segment the hit is, 0..1 (inferred) */
    char unknown_4c[0x04];
    RwV3d hit;                   /* +0x50 the hit point (verified) */
    char unknown_5c[0x04];       /* +0x5c open */
    int field_60;                /* +0x60 segment_query_set_field_60 (verified store; meaning open) */
    Actor *ignore;               /* +0x64 (verified: segment_query_set_ignore) */
    unsigned int mode;           /* +0x68 bit 1: skip an actor whose body +0x154 is negative; bit 3: the first hit ends the walk (inferred) */
    int done;                    /* +0x6c (verified) */
    char unknown_70[0x10];       /* +0x70 the grid walk's state (inferred) */
} SegmentQuery;
void segment_query_init(SegmentQuery *query, RwV3d *from, RwV3d *to);
void segment_query_set_categories(SegmentQuery *query, int categories);
void segment_query_set_ignore(SegmentQuery *query, void *actor);
void *actor_segment_iterate(SegmentQuery *query);
void segment_query_reset(SegmentQuery *query);   /* 0x1974a8: clears the filters, mode and result */
void segment_query_set_field_60(SegmentQuery *query, int value);   /* 0x1974f8 */
float segment_closest_param_xz(RwV3d *a, RwV3d *b, RwV3d *p);   /* 0x197500: where p projects onto a -> b in x and z, 0 when a and b coincide */
int actor_segment_test(SegmentQuery *query);   /* 0x1975c8: whether the current actor meets the segment */
int collision_line_clear(RwV3d *from, RwV3d *to);  /* 0x1a7a30 */
void actor_start_clip(Actor *actor, int clip, int mode);
int rand_int_range(int lo, int hi);

#endif
