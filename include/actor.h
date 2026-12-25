/* actor.h: the game's actor record. Only fields some decompiled function
 * uses are named; the offsets are the port's (scripts/rlh_trace.py,
 * docs/research/). */
#ifndef ACTOR_H
#define ACTOR_H
#include "rlh.h"
#include "maths.h"
#include "anim.h"

/* Actor flags (+0x08). */
#define ACTOR_CLIP_ONCE 0x400000  /* a play-once clip is running (set by actor_start_clip mode 2; verified) */
#define ACTOR_MOVED    0x2000000  /* moved this update (actor_integrate; verified) */

/* Actor flags2 (+0x0c), from body_collide_walls (verified; readers open). */
#define ACTOR2_MET_WALL   0x020000
#define ACTOR2_WALL_STUCK 0x100000  /* met a wall and moved under 0.01 */

/* A list head: actor_list_push / actor_list_unlink take its address. */
typedef struct ActorList {
    int count;                   /* +0x00 elements (actor_list_push / actor_list_unlink; verified) */
    struct Actor *first;         /* +0x04 the first actor (actor_release_children; verified) */
    struct Actor *last;          /* +0x08 the last (verified) */
    int link_offset;             /* +0x0c added to an element's address to reach its links: the previous at -1 and the next at +3 from the sum (0x41 for actor children: the next is Actor.next_child at +0x44; 0x31 for a kind's list: the previous is Actor.prev_of_kind at +0x30 and the next Actor.next_of_kind at +0x34; verified) */
} ActorList;

struct ActorKindRecord;

typedef struct Actor {
    int unknown_00;              /* +0x00 nothing in the game's code reads or writes it beyond actor_init's clear of
                                  * the whole record (verified: no use by name or offset) */
    int turn_mode;               /* +0x04 bit 0: actor_turn_dispatch turns flat (yaw only), else full 3D; actor_turn_at_rate sets 4 if flags & 0x60000, else 1 (verified) */
    unsigned int flags;          /* +0x08 bits 1 and 0xc hide it (verified) */
    unsigned int flags2;         /* +0x0c ACTOR2_* */
    unsigned int tint;           /* +0x10 packed colour: actor_tick_timers writes 0x00ffffff or 0xff0000 + (g << 8) + b during its fade (verified; role inferred) */
    float model_scale;           /* +0x14 set by actor_change_model from the model group's float (+0x64) after message 0x75 may change it; 0 when within 0.0001 of 1.0 (verified; meaning inferred) */
    float tone_a;                /* +0x18 with tone_b: their sum, clamped to 0..1, scales the player's hit colour in player_on_hit (verified use; role open) */
    float tone_b;                /* +0x1c see tone_a (verified use; role open) */
    int kind;                    /* +0x20 the actor's kind: 5 player, 9 door, 0xc weapon (verified: door_someone_near, merge_item_message) */
    int type;                    /* +0x24 the actor's type / item type, e.g. 0x129 (verified: weapon_update, special_item_message) */
    int serial;                  /* +0x28 changes when the record is reused (scriptent.h); actor_clip_events passes it to sound_track_frame (verified use) */
    int decl_index;              /* +0x2c the index of the level declaration the actor was made from; -1 for one made
                                  * at run time, and inventory_take copies only an actor that has one (verified:
                                  * actor_spawn_level_declarations, actor_init) */
    char prev_of_kind[0x04];     /* +0x30 the previous actor of its kind's list: the kind list's link offset (49) puts an actor's previous link at +0x30 and its next at +0x34, next_of_kind (actor_list_push / actor_list_unlink; verified) */
    struct Actor *next_of_kind;  /* +0x34 next actor of the same kind (actor_of_kind_type walks it; verified) */
    char unknown_38[0x08];       /* +0x38..+0x3f nothing reads or writes them by name or offset (verified) */
    /* +0x40 the previous actor in the parent's children list: the children list's link offset (0x41) puts the previous link here and the next at next_child (+0x44); actor_init sets that offset and actor_list_push/unlink walk the pair (verified) */
    struct Actor *prev_child;
    struct Actor *next_child;    /* +0x44 next actor attached to the same parent (actor_release_children; verified) */
    struct Actor *grid_next;  /* +0x48 next actor in the same actor-grid cell (actor_segment_iterate, actor_grid_remove's notes; verified) */
    int grid_cell;               /* +0x4c the grid cell index (the port's notes on actor_grid_link; inferred) */
    float speed;                 /* +0x50 cleared by player_aim_input when there is no lock target (verified use; role inferred) */
    int fx_mode;                 /* +0x54 set to 2 by weapon_projectile_first_update when flag 0x800 gives its model the material effect (verified store; role inferred) */
    char pad_58[0x08];           /* +0x58 alignment before the matrix at +0x60 (inferred) */
    RwV3d right;                 /* +0x60 first matrix row: player_weapon_attach copies a joint's row here (verified) */
    char pad_6c[0x04];           /* +0x6c the vector's unused fourth word */
    RwV3d up;                    /* +0x70 second matrix row, the up axis (verified: actor_turn_flat copies the new facing's three rows into +0x60/0x70/0x80; was named body_pos) */
    char pad_7c[0x04];           /* +0x7c the vector's unused fourth word */
    RwV3d forward;               /* +0x80 forward axis (verified) */
    char pad_8c[0x04];           /* +0x8c the vector's unused fourth word */
    RwV3d pos;                   /* +0x90 position (verified) */
    char pad_9c[0x04];           /* +0x9c the vector's unused fourth word */
    struct Actor *owner;         /* +0xa0 the actor it belongs to / reports to (verified as read by weapon_update; role inferred) */
    void *attach;                /* +0xa4 attachment record; 0 when free (verified: animation-rules.md) */
    int child_count;             /* +0xa8 attached actors: the count word of the ActorList attach_create pushes onto
                                  * (verified: actor_list_push) */
    struct Actor *first_child;   /* +0xac first actor attached to this one (actor_release_children; verified) */
    struct Actor *last_child;    /* +0xb0 the last attached actor: the ActorList's last word, actor_init clears it
                                  * (verified) */
    int child_link_offset;       /* +0xb4 the list's link offset, 0x41 (verified: actor_init) */
    void (*pre_update)(struct Actor *);   /* +0xb8 hook run before update when flags & 0x800000 (actor_tick; verified) */
    void (*update)(struct Actor *);      /* +0xbc the kind's update function; 0 none (actor_tick; verified) */
    int (*message)(struct Actor *, struct Actor *, int, int, void *);   /* +0xc0 the kind's message handler; 0 none (actor_send_message; verified) */
    void *on_contact;            /* +0xc4 the contact callback (a function), copied from the kind record's +0x24 by actor_init (verified; boss58_enter_retreat installs one) */
    void (*free_hook)(struct Actor *);   /* +0xc8 a kind's hook, run by actor_free first; copied from the kind record's +0x28 (verified) */
    void (*destroy)(struct Actor *);     /* +0xcc a kind's teardown hook: npc_init stores npc_delete_with_weapon here for some types (verified store; use inferred) */
    AnimState *anim;             /* +0xd0 animation record (verified) */
    ModelGroupId model;          /* +0xd4 model group, 0 draws nothing (verified) */
    char pad_d8[0x08];           /* +0xd8 alignment before the vector at +0xe0 (inferred) */
    RwV3d last_pos;              /* +0xe0 position a light last moved to / compared against (light_update; verified use, role inferred) */
    char pad_ec[0x04];           /* +0xec the vector's unused fourth word */
    RwV3d velocity;              /* +0xf0 per-update move actor_integrate adds to pos (x 1/30 when flags & 0x40000000); components under 1e-6 are zeroed (verified) */
    char pad_fc[0x04];           /* +0xfc the vector's unused fourth word */
    unsigned int collide_mask;   /* +0x100 the classes it collides with: body_resolve_contact pairs two actors when
                                  * this meets the other's class_flags; bit 0x20 also gives the body the wall callback
                                  * (verified: body_resolve_contact, actor_create_body) */
    unsigned int class_flags;    /* +0x104 class bits: 1 player, 2 NPC, 4 creature, 0x80 vermin (door_someone_near; the port's notes, inferred) */
    char pad_108[0x08];          /* +0x108 alignment before the bounds block at +0x110 (inferred) */
    int body_shape;              /* +0x110 the body's shape: 1 an oriented box, else a cylinder (2); copied from the
                                  * kind record, water_init sets it (verified use: body_resolve_contact,
                                  * actor_segment_test; values named by the port's collision-research.md) */
    char pad_114[0x0c];          /* +0x114 alignment before the box centre at +0x120 (inferred) */
    float box_centre_x;          /* +0x120 the model box's centre x; with box_centre_y (y) and box_centre_z, copied from the model group's record by actor_size_from_model (verified); y is not scaled */
    float box_centre_y;          /* +0x124 the model box's centre y, copied from the model group by
                                  * actor_size_from_model; added to heights in region and segment tests (verified:
                                  * model_instance_bounds, actor_size_from_model) */
    float box_centre_z;          /* +0x128 centre z (verified) */
    char pad_12c[0x04];          /* +0x12c the box centre vector's unused fourth word (inferred) */
    float bounding_radius;       /* +0x130 half the length of the box size (actor_bounding_radius; verified); path.h's ACTOR_REACH reads it */
    char pad_134[0x0c];          /* +0x134 alignment before the box size at +0x140 (inferred) */
    float box_size_x;            /* +0x140 the model box's size x; y is `height` below, z box_size_z (actor_size_from_model; verified) */
    float height;                /* +0x144 its height, doubled for region tests (the port's script-rules.md) */
    float box_size_z;            /* +0x148 box size z (verified) */
    char pad_14c[0x04];          /* +0x14c the box size vector's unused fourth word (inferred) */
    RwV3d wall_point;            /* +0x150 where the wall sweep ended (inferred: body_collide_walls) */
    char pad_15c[0x04];          /* +0x15c the vector's unused fourth word */
    void *body;                  /* +0x160 collision body; 0 none (verified: actor_change_model) */
    struct ActorKindRecord *kind_record;   /* +0x164 the kind's record; its +0x30 is the serialise hook actor_serialize calls (verified; the rest open) */
    /* +0x168 on: each kind's own record (player.h, npc.h, weapon.h, ...),
     * so it ends here; the fields past it that any kind's code reads are
     * the ACTOR_ accessors below. */
} Actor;

/* The record Actor.kind_record points at (only the hook is named). */
typedef struct ActorKindRecord {
    char name[0x14];             /* +0x00 the kind's name, 20 bytes (verified: the port's function-map.md, read from
                                  * the ELF; no code reads it) */
    int model;                   /* +0x14 copied to Actor.model by actor_init (verified) */
    void (*init)(struct Actor *actor);   /* +0x18 run by actor_init (verified) */
    void (*update)(struct Actor *);   /* +0x1c copied to Actor.update (verified: actor_init) */
    int (*message)(struct Actor *, struct Actor *, int, int, void *);   /* +0x20 becomes Actor.message; actor_create_body calls it with message 0x74 (verified) */
    void *on_contact;            /* +0x24 copied to Actor.on_contact (verified) */
    void (*free_hook)(struct Actor *);   /* +0x28 copied to Actor.free_hook (verified) */
    void (*destroy)(struct Actor *);     /* +0x2c copied to Actor.destroy (verified) */
    int (*serialize)(struct Actor *actor, int mode, char *buffer);   /* +0x30 saves / loads the kind's own data; returns bytes used, 0 none (verified: actor_serialize) */
    unsigned int flags;          /* +0x34 or 2 into Actor.flags; bits 0xf0000000 any: actor_init gives an animated actor a body (verified) */
    unsigned int collide_mask;   /* +0x38 copied to Actor.collide_mask (verified: actor_init) */
    unsigned int class_flags;    /* +0x3c copied to Actor.class_flags (verified) */
    int body_shape;              /* +0x40 copied to Actor.body_shape (verified: actor_create_body) */
    char unknown_44[0x04];       /* +0x44 nothing in the game's code reads it (verified: no use by name or offset) */
    struct ActorArmor *armor;    /* +0x48 the armour template actor_init copies; 0 none (verified) */
} ActorKindRecord;

/* Fields past +0x168, where each kind's record goes on (`Player`, `Npc`,
 * `Weapon`... embed an Actor, then their own words), read by code for
 * any actor. */
#define ACTOR_FIELD(a, type, offset) (*(type *)((char *)(a) + (offset)))
#define ACTOR_DATA(a) ((char *)(a) + 0x168)   /* the kind's own record (its data block): the original builds this base and reads the fields off it (verified: addiu sN,actor,360 in many kinds' code) */
#define DATA_OWNER(T, d) ((T *)((char *)(d) - 0x168))   /* the actor (as kind type T) that owns data block d: the inverse of ACTOR_DATA */
#define ACTOR_WORLD_SECTION(a)  ACTOR_FIELD(a, int, 0x16c)    /* the world section it is in; -1 none (actor_integrate; verified) */
#define ACTOR_DOOR_STATE(a)     ACTOR_FIELD(a, int, 0x1a0)    /* kinds 9 and 0x36: -1 when no section lookup is held back (actor_integrate; verified use, role open) */
#define ACTOR_ARMOR(a)          ACTOR_FIELD(a, struct ActorArmor *, 0x268)   /* armour record, may be 0 (verified: actor_take_damage) */
#define ACTOR_HEALTH(a)         ACTOR_FIELD(a, short, 0x26c)  /* hit points of a character; alive while above 0 (verified: actor_take_damage, actor_alive) */
#define ACTOR_ATTACHED_CHILD(a) ACTOR_FIELD(a, struct Actor *, 0x278)   /* the actor attached by attach_to_joint; cleared by actor_detach_from_parent (verified; role inferred) */
#define ACTOR_TINT_RISING(a)    ACTOR_FIELD(a, int, 0x2a4)    /* nonzero: the tint amount rises by its rate each update, else falls (actor_tick; verified use, role inferred) */
#define ACTOR_TINT_AMOUNT(a)    ACTOR_FIELD(a, float, 0x2b0)  /* 0..1 (actor_tick; verified use, role inferred) */
#define ACTOR_TINT_RATE(a)      ACTOR_FIELD(a, float, 0x2b4)  /* (actor_tick; verified) */
#define ACTOR_SPEED_RAMP(a)     ACTOR_FIELD(a, float, 0x2a0)  /* 0..1 speed ramp: actor_speed_scale_add raises it, path_step_walk / path_step_run scale their turn rate by it (verified use; role inferred) */
#define ACTOR_WET_FEET(a)       ACTOR_FIELD(a, int, 0x1e0)    /* kinds 5, 6, 7: nonzero while its feet are wet; footprint_puddle_delete clears it (verified use, role inferred) */

/* The actors of each kind: 16 bytes a kind, the first actor at +4 and the
 * rest through Actor.next_of_kind (verified: actor_of_kind_type). */
typedef struct KindList {
    int count;                   /* +0x00 actors of the kind (verified: actor_create) */
    struct Actor *first;
    struct Actor *last;          /* +0x08 the oldest (actor_create frees it when the kind is full in mode 2; verified) */
    char link_offset[0x04];      /* +0x0c the list's link offset, 49 (0x31): an actor's previous link is at +0x30 and its next at +0x34, next_of_kind; persist_slots_clear stores it and actor_list_push reads it (verified) */
} KindList;
extern KindList kind_lists[] AT(0x33d9e0);

typedef struct ActorArmor {
    short max_health;            /* +0x00 the health the percentage of message 0x81 is taken of (actor_send_message; verified use, role inferred) */
    short armor;                 /* +0x02 damage taken off each hit (verified: actor_take_damage) */
    float walk_speed;            /* +0x04 the walking step speed, from the type record's +0x04 (verified use:
                                  * creature_update, actor_move_direct) */
    float run_speed;             /* +0x08 the running speed, from the record's +0x08 (verified use: creature_update,
                                  * actor_keep_away) */
    float back_speed;            /* +0x0c the backstep speed (verified use: actor_back_away_step) */
    float turn_rate;             /* +0x10 the turn rate, from the record's +0x10 (verified use: actor_turn_at_rate
                                  * calls) */
    unsigned int near_range;     /* +0x14 the near range: a target this close is noticed; from the spawn's data
                                  * (verified use: actor_find_target, creature_serialize) */
    int alarm_radius;            /* +0x18 the radius creature_alert sends message 20 to its own kind in; from the
                                  * record's +0x18 (verified: creature_alert) */
    unsigned int far_range;      /* +0x1c the sight range, scaled by the target's move speed; from the spawn's data
                                  * (verified use: actor_find_target, creature_serialize) */
    float view_angle;            /* +0x20 the view cone in degrees actor_find_target searches, from the spawn's +0x188
                                  * (verified: creature_look_around, creature_sight) */
    unsigned short reaction_rate_frames;   /* +0x24 past this animation frame a hit reaction plays at rate 1.0 again;
                                            * from the record's +0x24 (verified: creature_reaction_update) */
    char pad_26[0x02];           /* +0x26 alignment */
    float reaction_rate;         /* +0x28 the playback rate of the knock-down hit clip; from the record's +0x28
                                  * (verified: creature_on_hit) */
    unsigned short reaction_slide_frames;   /* +0x2c a knock-down slides the creature while the animation frame is
                                             * below this; from the record's +0x2c (verified: creature_reaction_update) */
    char pad_2e[0x02];           /* +0x2e alignment */
    float knockback_scale;       /* +0x30 scales the push a hit gives; from the record's +0x30 (verified:
                                  * creature_on_hit, creature_message) */
} ActorArmor;

/* An actor search (actor_query_init ... actor_query_iterate): 0x60 bytes
 * on the caller's stack (inferred from trigger_update's frame). Fields
 * read from actor_query_init, the setters and actor_query_iterate. */
typedef struct ActorQuery {
    Actor *viewer;               /* +0x00 the actor searching: skipped itself; its forward axis is the cone's axis (verified: iterate) */
    Actor *current;              /* +0x04 the actor last returned; 0 before the first (verified) */
    char pad_08[0x08];           /* +0x08 alignment before the centre vector; init does not write it (inferred) */
    RwV3d centre;                /* +0x10 search centre (verified) */
    float pad_1c;                /* +0x1c the centre vector's unused fourth word (inferred) */
    int kind;                    /* +0x20 only actors of this kind, 0 any (actor_query_set_kind; verified) */
    int kind_excluded;           /* +0x24 skip actors of this kind (actor_query_set_field_24; verified) */
    int type;                    /* +0x28 only actors of this type, 0 any (actor_query_set_field_28; verified) */
    int type_excluded;           /* +0x2c skip actors of this type (verified use in iterate) */
    unsigned int class_any;      /* +0x30 the actor's class_flags must share a bit (actor_query_set_filter; verified) */
    unsigned int class_none;     /* +0x34 skip actors sharing a class bit (verified use in iterate) */
    float radius;                /* +0x38 (verified) */
    float cone;                  /* +0x3c cone angle in degrees, init wraps it into 0..360 (verified) */
    unsigned int options;        /* +0x40 actor_query_set_options; bit 0 flattens the height, bit 2 keeps only actors with no world section (verified use in iterate) */
    Actor *skip;                 /* +0x44 one more actor to skip (actor_query_set_field_44; verified use) */
    char grid_state[0x18];       /* +0x48 the actor-grid walk's state (actor_grid_query_box / actor_grid_next; inferred) */
} ActorQuery;

void actor_query_init(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone);   /* 0x196e90 */
void actor_query_set_options(ActorQuery *query, unsigned int options);   /* 0x197438 */
ActorQuery *actor_query_init_ret(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone);
void actor_query_set_field_28(ActorQuery *query, int type);
void actor_query_set_field_44(ActorQuery *query, Actor *skip);   /* 0x196f80 */
void actor_query_set_filter(ActorQuery *query, int filter);
Actor *actor_query_iterate(ActorQuery *query);
Actor *actor_by_decl_index(int index);   /* 0x18df48 */

void actor_free(Actor *actor);   /* 0x18bc10 */
int actor_target_index(Actor *actor);   /* 0x18c428 */
void actor_size_from_model(Actor *actor);   /* 0x18cb40 */
void actor_bounding_radius(Actor *actor);   /* 0x18ccb8 */
void actor_body_shape(Actor *actor);        /* 0x18cd10 */
void actor_start_clip(Actor *actor, int clip, int mode);   /* 0x192070 */

#define QUERY_CHARACTERS 0x87   /* players, NPCs, creatures and vermin (the port's script-rules.md) */
void actor_clip_events(Actor *actor, int upper);   /* 0x191b58 */
int actor_damage_share_per_update(int amount);   /* 0x192df0 */
float actor_distance(Actor *a, Actor *b);   /* 0x1921e0 (the name is the export's) */
void actor_place_in_region(Actor *actor, int region, float height);   /* args inferred */
void actor_set_controlled(Actor *actor);         /* 0x192390 */
void actor_set_owner(Actor *actor, Actor *owner);                    /* 0x192cb8 */
Actor *actor_spawn_attached(Actor *parent, void *record);            /* 0x1933d8: returns the new actor */
void actor_spawn_gib_burst(float scale, Actor *actor, RwV3d *position, int count);   /* 0x18d850 */
void actor_spin_x(Actor *actor, int angle);         /* 0x107440 */
/* `armour` is the value the original reads from t0 when the actor has no armour record (0x192eec-0x192ef0: the
 * load of the record's +2 happens in a branch-likely's delay slot, which is annulled when it is 0, so t0 keeps
 * the caller's value); everyone but vermin_message passes 0 (verified: the jal delay slots of creature_on_hit,
 * player_on_hit, npc_message). */
int actor_take_damage(Actor *actor, Actor *source, int amount, int type, int armour);   /* 0x192eb0 */
int actor_clip_done(Actor *actor);   /* 0x1920e0 */
int actor_close_in_on_target(Actor *actor, Actor *target, float radius, int mode, float reach);   /* 0x199b58 */
int actor_joint_world_position(Actor *actor, int joint, RwV3d *out);   /* 0x1908b8: args inferred from camera_look_point's tail call; returns 1 when the joint was found, else 0 (verified: actor_send_message tests it) */
int actor_keep_away(Actor *actor, RwV3d *point, float distance);   /* 0x199408 */
int actor_route_to_node(Actor *actor, int index);   /* 0x194000 */
void actor_rotate_z(Actor *actor, int angle);   /* 0x125f40: rotates its matrix (+0x60) in place about Z; the angle in table steps, 2048 to a turn (the port's notes) */
void actor_start_idle(Actor *actor);   /* 0x198f00 */
void actor_step_run_clip(Actor *actor, float speed, int clip);   /* 0x1989c8 */
int actor_turn_toward_point(Actor *actor, RwV3d *point, int a2);   /* 0x198fe8 */
int actor_upper_done(Actor *actor);   /* 0x192130 */
int actor_walk_until_distance(Actor *actor, RwV3d *point, float distance);   /* 0x199710 */
int actor_turn_at_rate(Actor *actor, RwV3d *point, int away, float degrees);   /* 0x198d88: 1 when the turn reaches the point (actor_turn_flat's result; args verified from the callee) */
RwV3d *actor_target_position(void *target);   /* 0x1929b8 */
void actor_delete(Actor *actor);   /* 0x18bdc8 */
Actor *actor_spawn_item_at(Actor *item);   /* 0x18bb80: a copy of the item (inferred; used by item_use) */
int actor_play_and_turn_in_place(Actor *actor, float rate, int clip);   /* 0x198c50 */
int actor_play_and_turn_in_place_reverse(Actor *actor, float rate, int clip);   /* 0x198cb8 */
void actor_step_walk_clip(Actor *actor, float speed, int clip);   /* 0x1988d8 (void: it ends in a tail call to move_forward_step) */
void actor_step_toward_point(Actor *actor, RwV3d *point, float speed);   /* 0x198b50: sets the velocity (+0xf0) to speed along the unit direction to the point (inferred) */
/* The actor messages: the `message` of actor_send_message (the number the kind's
 * handler at Actor.message, +0xc0, receives). A number means the same thing to
 * every kind: actor_send_message itself answers the generic ones (voice, sound,
 * health, point, view) when the handler returns 0. The note beside each one says
 * what the receiver does with it; verified means a handler body or the port's
 * notes show it, inferred that only the use shows the role. */
#define MSG_START           0x01   /* begin its primary action: fire the weapon, open the door, start the platform, spawn a copy, switch a light or a prop on (verified in the handlers; the meaning inferred) */
#define MSG_STOP            0x02   /* stop it: close the door, clear the camera, stop the sound or light, lower a target, end the session (verified in the handlers) */
#define MSG_TAKE_ITEM       0x06   /* data = an item actor: attach it to the sender and hold it (item_message, weapon_message, npc_message, ammo_message; verified) */
#define MSG_PICK_UP         0x07   /* the sender is an item within reach: go and pick it up (player state 0x24, creature state 0x18000020; verified) */
#define MSG_HIT             0x0a   /* a hit: data = the hit record (damage, type, joint or effect) (player_on_hit, creature_on_hit, boss_hit_message; verified: the port's notes) */
#define MSG_DELETE          0x12   /* delete yourself; a pickup item consumes one instead (all of them when data is set) (verified in every handler) */
#define MSG_AMMO            0x13   /* how many rounds are loaded: *data = the loaded rounds, *reply = the reserve (weapon_message; verified) */
#define MSG_SET_AMMO        0x19   /* the reload finished: the loaded rounds are *data (weapon_message; verified) */
#define MSG_USE             0x20   /* use the item: a health item heals its holder, an ammo item fires, a text item opens its screen (item_message, ammo_message, health_item_message, special_item_message; verified) */
#define MSG_HEAL            0x21   /* add *data hit points, up to the maximum; a shield adds to its strength (player, creature, shield; verified) */
#define MSG_SHOW            0x24   /* draw the item at the position and scale in data: the viewer (item_message; verified) */
#define MSG_SET_ARMOR       0x26   /* set the armour (the damage taken off each hit) to data; the player keeps the value for his hit points (verified) */
#define MSG_UNHIGHLIGHT     0x27   /* the menu left it: drop its highlight (item_message; verified) */
#define MSG_HIGHLIGHT       0x28   /* the menu selected it: raise its highlight (item_message; verified) */
#define MSG_VOICE_OVER      0x30   /* data = a voice-over id; actor_send_message plays it (verified) */
#define MSG_PLAY_SOUND      0x31   /* *data = a sound id; actor_send_message plays it at the actor (verified) */
#define MSG_SET_LISTENER    0x32   /* data = an actor that gets this actor's footstep events from now on (the player stores it, the puddle sends it; verified use, role inferred) */
#define MSG_FOOTSTEP        0x33   /* a footstep event: data = the OR of the clip's footstep codes, forwarded to the listener (sound_track_frame; verified use) */
#define MSG_MOVE_SPEED      0x39   /* how fast it moves, as a float: 0 still, 1 walking, 2 running (player_move_speed, the npc and creature states; verified) */
#define MSG_LOOK_AT         0x42   /* data = an actor to watch and aim at, 0 to stop (player, npc, creature; verified) */
#define MSG_CHARACTER_TICK  0x43   /* a character's follow-up after its update: aim at what it watches, run the lip sync (the three character kinds; verified) */
#define MSG_CHANGE_STATE    0x47   /* data = a state command block: change to the state it names (player_change_state, npc_change_state, cts_change_actor_state; verified) */
#define MSG_CANCEL_ACTIONS  0x48   /* drop the script and go back to idle (player, npc, creature; verified) */
#define MSG_IS_FIRING       0x5a   /* is it firing an attack right now: *data = 1 or 0 (player, npc, creature; verified) */
#define MSG_HEALTH_ATTACKED 0x5c   /* *reply = actor_attacked_by_type(actor, *data) (actor_send_message; verified) */
#define MSG_PUSHED          0x65   /* a body contact pushed it back (body_resolve_contact; verified use) */
#define MSG_CAN_TURN        0x6e   /* may it play its turn-in-place clips now: *data = 1 or 0, and 1 from actor_send_message's default (actor_turn_toward_point asks; verified) */
#define MSG_SHIELD          0x6f   /* *data = the actor whose health a boss bar's second row shows (the boss hook stores its shield); 0 when it has none, actor_send_message's default (verified use, role inferred) */
#define MSG_IS_DOWN         0x71   /* is it down or stunned: *data = creature_is_down or the kind's state test, 0 by default (verified) */
#define MSG_QUERY_STATE     0x72   /* data = a question word (0 alive, 1-3 gait, 4 and 7 firing, 5 attacked by a kind, 6 flags, 8 clip): actor_query_state writes the answer over it (verified) */
#define MSG_MODEL_SCALE     0x75   /* the actor may change the model scale it is about to take: *data = a float factor (actor_change_model; verified use, role inferred) */
#define MSG_KNOCKBACK       0x7a   /* the scale of the push a hit gives it: *data = a float (player 0.1, npc 0.15, a weapon its own; verified use) */
#define MSG_TICK_VETO       0x7b   /* may this update be skipped: a nonzero reply skips it, and a creature answers 1 while its world section is not the camera's (actor_tick, creature_message; verified) */
#define MSG_AIM_POINT       0x7e   /* data = an RwV3d the receiver fills with the point others aim at: a weapon muzzle, a down body, else the body centre (verified) */
#define MSG_LOOK_POINT      0x7f   /* data = an RwV3d the receiver fills with the point its own line of sight starts from: joint 1001, else the body centre (verified) */
#define MSG_HEALTH_BELOW    0x81   /* *reply = its health percentage is below *data (actor_send_message; verified) */
#define MSG_NOT_FLAG        0x84   /* *data = 1 when actor flag 8 is clear (actor_send_message; verified) */
#define MSG_PLAYER_CONTACT  0x85   /* a body contact with the player: *data = 1 when the contact may push him (player_message; verified) */
#define MSG_IN_VIEW         0x91   /* data = a cone angle; *reply = the sender is in the actor's view cone (actor_send_message; verified) */

/* 0x18fc40: returns nothing (verified: no path sets v0, and no caller reads it). One file was built seeing an int
 * result: src/creature_update.c defines ACTOR_SEND_MESSAGE_SEEN_INT (see there). */
#ifdef ACTOR_SEND_MESSAGE_SEEN_INT
#define ACTOR_SEND_MESSAGE_RESULT int
#else
#define ACTOR_SEND_MESSAGE_RESULT void
#endif
ACTOR_SEND_MESSAGE_RESULT actor_send_message(Actor *target, Actor *sender, int message, int data, void *reply);

#endif
