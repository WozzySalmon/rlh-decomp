/* scriptent.h: script entities that sit at actor +0x168 and are driven by
 * trigger flags: the "use" entity (scriptent_use_message,
 * scriptent_update_common), one-frame triggers, the actor mover, the movie
 * player, and the spawner (spawn_*) with its slots. Offsets are from the
 * disassembly (verified) unless marked; roles are inferred from the code. */
#ifndef SCRIPTENT_H
#define SCRIPTENT_H
#include "rlh.h"
#include "path.h"
#include "trigger.h"
#include "actor_create.h"   /* actor_create */

/* Actor fields outside the Actor record's named part. */
#define ACTOR_SERIAL(a)  OFS(a, int, 0x28)         /* +0x28 changes when the record is reused; a spawner remembers it per slot (inferred: spawn_copy_dead) */

/* The "use" entity's data block (actor +0x168): fires when its trigger
 * flags allow and the player uses it or comes within range. */
typedef struct ScriptEntData {
    char unknown_00[0x14];       /* +0x00..+0x13 the block's first five words (model, world section, draw flags, type,
                                  * spawner in the kinds that use them); nothing reads them through this view
                                  * (verified) */
    int flag_a;                  /* +0x14 trigger that must be set (verified) */
    int flag_b;                  /* +0x18 second trigger that must be set (verified) */
    int output_set;              /* +0x1c trigger set when it fires (verified) */
    int flag_blocked;            /* +0x20 trigger that must be clear (verified) */
    int output_clear;            /* +0x24 trigger cleared when it fires (verified) */
    float range;                 /* +0x28 reach; 0 none (verified) */
    int needs_use;               /* +0x2c nonzero: only a use message (0x2c) fires it; zero: scriptent_update_common fires it (verified) */
    int user_type;               /* +0x30 actor type that may use it (verified) */
    unsigned int cone;           /* +0x34 view-cone angle passed to actor_in_view_cone (inferred) */
} ScriptEntData;

/* The one-frame trigger's data block (actor +0x168): the same first fields as
 * ScriptEntData, then the watched actor and a mode. */
typedef struct OneFrameTriggerData {
    char unknown_00[0x14];       /* +0x00..+0x13 the block's first five words (model, world section, draw flags, type,
                                  * spawner in the kinds that use them); nothing reads them through this view
                                  * (verified) */
    int flag_a;                  /* +0x14 must be set; cleared on firing (verified) */
    int flag_b;                  /* +0x18 must be set; cleared on firing (verified) */
    int output;                  /* +0x1c set for one update (verified) */
    int flag_blocked;            /* +0x20 must be clear; cleared on firing (verified) */
    int watched_decl;            /* +0x24 declaration index of the watched actor (verified) */
    int mode;                    /* +0x28 0 none, 0xb: watched actor's health, 0x1d/0x1e: the global flag (verified) */
} OneFrameTriggerData;

#define SCRIPTENT(a) ((ScriptEntData *)ACTOR_DATA(a))
#define SCRIPTENT_READY 1        /* actor +0x270 state: armed (verified) */

/* scriptent_use_message 0x102460 is declared in gameplay.h: (actor, sender (a1), message, data, data2 (open)). */
void scriptent_update_common(Actor *actor);   /* 0x102748 */
void scriptent_init_common(Actor *actor);     /* 0x102900: sets the state (+0x270) to SCRIPTENT_READY (verified: disassembly) */
void movie_player_fire(Actor *actor);                /* 0x102280 */
void actor_move_fire(Actor *actor);                  /* 0x102008 */

/* Spawner: data block at actor +0x168 (offsets from there); four slots. The actor-spawn hooks in spawner.h
 * use this same struct. Their former ActorSpawnData view named +0x14, +0x18 and +0x20 trigger_a, trigger_b
 * and trigger_c, values the common update reads as ScriptEntData's flag_a, flag_b and flag_blocked. The other
 * names it used for words below are kept in the field comments. */
typedef struct SpawnSlot {
    Actor *actor;                /* the creature spawned into it; 0 empty (verified) */
    int serial;                  /* its ACTOR_SERIAL when spawned; a different one later means the record was reused (verified: spawn_copy_dead) */
} SpawnSlot;

typedef struct SpawnerData {
    char unknown_00[0x14];       /* +0x00..+0x13 the block's first five words (model, world section, draw flags, type,
                                  * spawner in the kinds that use them); nothing reads them through this view
                                  * (verified) */
    int trigger_a;               /* +0x14 must be set (verified: the actor-spawn view) */
    int trigger_b;               /* +0x18 must be set (verified: the actor-spawn view) */
    int output_set;              /* +0x1c trigger set when the common update fires (verified: ScriptEntData.output_set) */
    int trigger_c;               /* +0x20 must be clear (verified: = ScriptEntData.flag_blocked) */
    int output_clear;            /* +0x24 trigger cleared when it fires (verified: ScriptEntData.output_clear) */
    float range;                 /* +0x28 reach; 0 none (verified: ScriptEntData.range) */
    int needs_use;               /* +0x2c nonzero: only a use message fires it (verified: ScriptEntData.needs_use) */
    int user_type;               /* +0x30 actor type that may use it (verified: ScriptEntData.user_type) */
    unsigned int cone;           /* +0x34 use view cone, degrees (verified: ScriptEntData.cone) */
    int clip_pending;            /* +0x38 nonzero: the next spawn plays clip 0x68 on the spawner once (verified) */
    int template_decl[4];        /* +0x3c declaration index of the actor copied into each slot; -1 none (verified). The actor-spawn view calls these pending: actors kept hidden until used (verified) */
    float delay;                 /* +0x4c respawn delay in seconds; 0: no delay mode (verified). The actor-spawn view calls it limit: unknown */
    int max_total;               /* +0x50 stop after this many spawns; 0 or less unlimited (verified). The actor-spawn view calls it limit_count: 0 none (inferred) */
    int messages[4];             /* +0x54 value sent (message 0x2b) to the copy of slot i; -1 none (verified) */
    int mode;                    /* +0x64 spawn_tick mode 0..4 (verified) */
    int at_template;             /* +0x68 nonzero: spawn at the template's position, else at the spawner's (verified) */
    int keep_corpses;            /* +0x6c zero: a slot also counts as gone when its creature's health is 0 or less (inferred) */
    int allowed_decl;            /* +0x70 declaration index of the actor asked (message 0x77) whether spawning is allowed (verified). The actor-spawn view calls it target_decl: an actor told 0x79 when a spawn is sent 0x12 (inferred) */
    char unknown_74[0x04];       /* +0x74 word 29: nothing reads it (verified: no use) */
    int initialised;             /* +0x78 the first update hid the pending actors (verified: actor_spawn_update) */
    Actor *last_spawn;           /* +0x7c the controlled actor it last spawned; 0 none (inferred: actor_spawn_message reads it and clears it) */
    float countdown;             /* +0x80 seconds to the next respawn; falls by 1/30 per tick (verified) */
    int total;                   /* +0x84 spawns so far (verified: serialized) */
    SpawnSlot *slots;            /* +0x88 the four slots (verified) */
    char unknown_8c[0x04];       /* +0x8c word 35: nothing reads it through this type (verified: no use by name) */
    int busy;                    /* +0x90 nonzero: not idle (inferred); the spawn_tick view calls it a second spawn counter (open) */
} SpawnerData;

#define SPAWNER(a) ((SpawnerData *)ACTOR_DATA(a))

int spawn_copy_dead(SpawnSlot *slot, int health_counts);   /* 0x103218 */
Actor *spawn_copy(Actor *spawner, int slot);               /* 0x103268 */
int spawn_allowed(Actor *spawner);                         /* 0x1034a0 */
Actor *spawn_mode3(Actor *spawner);                        /* 0x1034f0 */
Actor *spawn_mode1(Actor *spawner);                        /* 0x1036f8 */
Actor *spawn_mode2(Actor *spawner);                        /* 0x1038d0 */
Actor *spawn_mode0(Actor *spawner);                        /* 0x103ad8 */
Actor *spawn_tick(Actor *spawner);                         /* 0x103b98 */
int scriptent_make_room_under_cap(void);                   /* 0x1030a8 */
void journal_entry_init(Actor *actor);                     /* 0x102be8 (a tail call of scriptent_init_common) */
void scriptent_free_children(Actor *actor);                /* 0x102c38 */
void scriptent_far_list_reset(void *scratch);              /* 0x102cb0 (the argument is ignored: the caller passes the address of a stack local) */
void scriptent_far_list_insert(void *scratch, Actor *actor);   /* 0x102cd0 (first argument ignored, as for reset) */
void scriptent_free_farthest(void *scratch);               /* 0x102fe0 (argument ignored) */
void body_sync_to_actor(Actor *actor);                     /* 0x1a9468 */

typedef struct ActorListNode { char unknown_00[0x34];          /* +0x00..+0x33 an Actor's first words, up to next_of_kind (verified) */struct ActorListNode *next; } ActorListNode;
extern ActorListNode *actor_spawn_list AT_ABS(0x33da64);       /* a linked list (+0x34) spawn_copy counts into spawn_list_length (open) */
extern int spawn_list_length AT(0x40f540);                 /* scratch: its length (inferred) */
extern int creature_cap AT(0x40f548);   /* the export names it; was a bare section attribute: AT is the same in the normal build, the assembler macro in the match build */
#define ACTOR_SPAWN_OWNER(a) ACTOR_FIELD(a, Actor *, 0x18c)   /* the spawner an actor was made by (inferred: scriptent_free_children matches it against the freed actor) */
typedef struct FarEntry {
    Actor *actor;                /* +0x00 a candidate for freeing (verified) */
    float distance_sq;           /* +0x04 its squared distance to the controlled actor (inferred) */
} FarEntry;
#define FAR_LIST_MAX 18
extern FarEntry far_list[FAR_LIST_MAX] AT_ABS(0x2b35a0);   /* the far-actor candidate list, farthest first (inferred) */
extern int far_list_count AT(0x40f544);                    /* its used entries, at most 18 (verified) */
extern int one_frame_flag AT(0x40f538);                    /* set by a one-frame trigger of mode 0x1e, cleared by 0x1d (open) */


/* The actor-delete entity's data block (actor +0x168). */
typedef struct ActorDeleteData {
    char unknown_00[0x38];       /* +0x00..+0x37 the block's common words and ScriptEntData's flag_a..cone, read
                                  * through that type by the shared script-entity code (verified) */
    int target_decl;             /* +0x38 declaration index of the actor to delete (verified: actor_delete_fire) */
} ActorDeleteData;

void actor_delete_fire(Actor *actor);                                                                    /* 0x1004a0 */
int actor_delete_ent_message(Actor *actor, int a1, int message, void *data, void *data2);                /* 0x100500 */
void actor_delete_ent_update(Actor *actor);                                                              /* 0x100538 */
void actor_delete_ent_init(Actor *actor);                                                                /* 0x100540 */

/* The assign-voice-over entity's data block (actor +0x168). */
typedef struct AssignVoData {
    char unknown_00[0x38];       /* +0x00..+0x37 the block's common words and ScriptEntData's flag_a..cone, read
                                  * through that type by the shared script-entity code (verified) */
    int target_decl;             /* +0x38 declaration index of the actor sent message 0x50 (verified: assign_vo_fire) */
    int values[3];               /* +0x3c three values sent with it; message 0x88 asks whether one equals its query (verified) */
} AssignVoData;

void assign_vo_fire(Actor *actor);                                                                       /* 0x100548 */
int assign_vo_message(Actor *actor, int a1, int message, int *data, int *reply);                          /* 0x1005d0 */
void assign_vo_update(Actor *actor);                                                                     /* 0x100648 */
void assign_vo_init(Actor *actor);                                                                       /* 0x100650 */

/* The door-spawn entity's data block (actor kind 62; actor +0x168). It makes an item-0x2a actor (the "door
 * spawn") and keeps the type-1 actors that answer to it. */
typedef struct DoorSpawnData {
    char unknown_00[0x14];       /* +0x00..+0x13 the block's first five words (model, world section, draw flags, type,
                                  * spawner in the kinds that use them); nothing reads them through this view
                                  * (verified) */
    int flag_a;                  /* +0x14 trigger: the spawn shows while it and flag_b are set, else it is hidden
                                  * (verified) */
    int flag_b;                  /* +0x18 second trigger (verified) */
    int output_set;              /* +0x1c trigger set when the common update fires (verified: ScriptEntData.output_set) */
    int flag_blocked;            /* +0x20 trigger that must be clear for message 0x77 to count a use (verified) */
    int output_clear;            /* +0x24 trigger cleared when it fires (verified: ScriptEntData.output_clear) */
    float range;                 /* +0x28 reach; 0 none (verified: ScriptEntData.range) */
    int needs_use;               /* +0x2c nonzero: only a use message fires it (verified: ScriptEntData.needs_use) */
    int user_type;               /* +0x30 actor type that may use it (verified: ScriptEntData.user_type) */
    unsigned int cone;           /* +0x34 use view cone, degrees (verified: ScriptEntData.cone) */
    int period;                  /* +0x38 seconds (as an int) the timer is set to (verified) */
    int spawn_value;             /* +0x3c sent as the reply argument of message 0x7d to the spawn actor (verified use; role open) */
    int max_count;               /* +0x40 uses allowed before the timer starts (verified) */
    int output_trigger;          /* +0x44 trigger set to 1 when the spawn actor reaches state 0x4000007 (verified) */
    int count;                   /* +0x48 uses so far (verified) */
    float timer;                 /* +0x4c seconds left; 0 none (verified) */
    Actor *spawn;                /* +0x50 the item-0x2a actor made by door_spawn_setup (verified) */
    Actor **list;                /* +0x54 the actors that answer message 0x78/0x72, made by door_spawn_setup (verified) */
    int list_count;              /* +0x58 how many of them (verified) */
} DoorSpawnData;

#define DOOR_SPAWN(a) ((DoorSpawnData *)ACTOR_DATA(a))

void door_spawn_setup(Actor *actor);                                                                     /* 0x101338 */
void door_spawn_update(Actor *actor);                                                                    /* 0x101550 */
int door_spawn_message(Actor *actor, Actor *sender, int message, int *data, int *reply);                  /* 0x101788 */
/* Batch 23 of the matching run: the small scripted entities (fire / message / update / init). Their data blocks sit at
 * actor +0x168; offsets are from there (verified: disassembly) unless marked. */
typedef struct GoalData {
    char unknown_00[0x38];       /* +0x00..+0x37 the block's common words and ScriptEntData's flag_a..cone, read
                                  * through that type by the shared script-entity code (verified) */
    int number;                  /* +0x38 goal number n: its two bits are n*2 and n*2+1 of journal_goals (verified: goal_fire) */
    int completed;               /* +0x3c zero: set the first bit (assigned); nonzero: the second (completed) (verified use; roles inferred) */
} GoalData;

typedef struct ResetPatrolidData {
    char unknown_00[0x38];       /* +0x00..+0x37 the block's common words and ScriptEntData's flag_a..cone, read
                                  * through that type by the shared script-entity code (verified) */
    int target_decl;             /* +0x38 declaration index of the actor sent message 0x2b (verified) */
    int patrol_id;               /* +0x3c the value it is sent (verified; role inferred) */
} ResetPatrolidData;

typedef struct JournalEmailData {
    char unknown_00[0x38];       /* +0x00..+0x37 the block's common words and ScriptEntData's flag_a..cone, read
                                  * through that type by the shared script-entity code (verified) */
    int id;                      /* +0x38 the record's title string id, journal_add_email's 2nd argument (verified:
                                  * journal_add_record) */
    int value;                   /* +0x3c journal_add_email's 1st argument: the record's picture number less 44
                                  * (verified: journal_add_record) */
    int kind0_extra;             /* +0x40 journal_add_email's 3rd argument, the e-mail record's extra word (verified:
                                  * journal_add_record) */
} JournalEmailData;

typedef struct JournalEntryData {
    char unknown_00[0x38];       /* +0x00..+0x37 the block's common words and ScriptEntData's flag_a..cone, read
                                  * through that type by the shared script-entity code (verified) */
    int kind;                    /* +0x38 journal_add_entry's 1st argument (verified) */
    int id;                      /* +0x3c its 3rd (verified) */
    int value;                   /* +0x40 its 2nd (verified) */
    int kind2_extra;             /* +0x44 its 5th; message 0x88 compares the queried id with it (verified) */
    int kind1_extra;             /* +0x48 its 4th (verified) */
    int kind0_extra;             /* +0x4c its 6th (verified) */
} JournalEntryData;

typedef struct MessageBoxEntData {
    char unknown_00[0x38];       /* +0x00..+0x37 the block's common words and ScriptEntData's flag_a..cone, read
                                  * through that type by the shared script-entity code (verified) */
    int text_id;                 /* +0x38 the string_lookup id of the text shown (verified) */
} MessageBoxEntData;

void door_spawn_free(Actor *actor);                                                                      /* 0x101948 */
void goal_fire(Actor *actor);                                                                            /* 0x101ee8 */
int goal_message(Actor *actor, Actor *sender, int message, int *data, int *reply);                       /* 0x101fc0 */
void goal_update(Actor *actor);                                                                          /* 0x101ff8 */
void goal_init(Actor *actor);                                                                            /* 0x102000 */
void actor_move_init(Actor *actor);                                                                      /* 0x102278 */
void movie_player_init(Actor *actor);                                                                    /* 0x1023a8 */
int message_box_message(Actor *actor, Actor *sender, int message, int *data, int *reply);                /* 0x1023f8 */
void message_box_update(Actor *actor);                                                                   /* 0x102450 */
void message_box_init(Actor *actor);                                                                     /* 0x102458 */
void oneframetrigger_init(Actor *actor);                                                                 /* 0x102a40 */
void reset_patrolid_fire(Actor *actor);                                                                  /* 0x102a48 */
int reset_patrolid_message(Actor *actor, Actor *sender, int message, int *data, int *reply);             /* 0x102ab8 */
void reset_patrolid_update(Actor *actor);                                                                /* 0x102af0 */
void reset_patrolid_init(Actor *actor);                                                                  /* 0x102af8 */
void journal_email_fire(Actor *actor);                                                                   /* 0x102b00 */
int journal_email_message(Actor *actor, Actor *sender, int message, int *data, int *reply);              /* 0x102b18 */
void journal_email_update(Actor *actor);                                                                 /* 0x102b50 */
void journal_email_init(Actor *actor);                                                                   /* 0x102b58 */
void journal_entry_fire(Actor *actor);                                                                   /* 0x102b60 */
int journal_entry_message(Actor *actor, Actor *sender, int message, int *data, int *reply);              /* 0x102b80 */
void journal_entry_update(Actor *actor);                                                                 /* 0x102be0 */
#endif
