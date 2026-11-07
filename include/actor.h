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

typedef struct Actor {
    char unknown_00[0x08];
    unsigned int flags;          /* +0x08 bits 1 and 0xc hide it (verified) */
    unsigned int flags2;         /* +0x0c ACTOR2_* */
    char unknown_10[0x10];
    int kind;                    /* +0x20 the actor's kind: 5 player, 9 door, 0xc weapon (verified: door_someone_near, merge_item_message) */
    int type;                    /* +0x24 the actor's type / item type, e.g. 0x129 (verified: weapon_update, special_item_message) */
    char unknown_28[0x38];
    RwV3d right;                 /* +0x60 first matrix row: player_weapon_attach copies a joint's row here (verified) */
    char unknown_6c[0x04];
    RwV3d body_pos;              /* +0x70 a position body_collide_walls sweeps to (inferred) */
    char unknown_7c[0x04];
    RwV3d forward;               /* +0x80 forward axis (verified) */
    char unknown_8c[0x04];
    RwV3d pos;                   /* +0x90 position (verified) */
    char unknown_9c[0x04];
    struct Actor *owner;         /* +0xa0 the actor it belongs to / reports to (verified as read by weapon_update; role inferred) */
    void *attach;                /* +0xa4 attachment record; 0 when free (verified: animation-rules.md) */
    char unknown_a8[0x28];
    AnimState *anim;             /* +0xd0 animation record (verified) */
    int model;                   /* +0xd4 model group, 0 draws nothing (verified) */
    char unknown_d8[0x08];
    RwV3d last_pos;              /* +0xe0 position a light last moved to / compared against (light_update; verified use, role inferred) */
    char unknown_ec[0x18];
    unsigned int class_flags;    /* +0x104 class bits: 1 player, 2 NPC, 4 creature, 0x80 vermin (door_someone_near; the port's notes, inferred) */
    char unknown_108[0x3c];
    float height;                /* +0x144 its height, doubled for region tests (the port's script-rules.md) */
    char unknown_148[0x08];
    RwV3d wall_point;            /* +0x150 where the wall sweep ended (inferred: body_collide_walls) */
} Actor;

/* An actor search (actor_query_*): 0x60 bytes on the caller's stack
 * (inferred from trigger_update's frame); its fields are open but
 * +0x28 (actor_query_set_field_28: a type) and +0x30 (the filter). */
typedef struct ActorQuery { char unknown_00[0x60]; } ActorQuery;

ActorQuery *actor_query_init_ret(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone);
void actor_query_set_field_28(ActorQuery *query, int type);
void actor_query_set_filter(ActorQuery *query, int filter);
Actor *actor_query_iterate(ActorQuery *query);
Actor *actor_by_decl_index(int index);

void actor_start_clip(Actor *actor, int clip, int mode);   /* 0x192070 */

#define QUERY_CHARACTERS 0x87   /* players, NPCs, creatures and vermin (the port's script-rules.md) */

#endif
