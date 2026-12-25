/* trigger.h: the level's trigger flags. */
#ifndef TRIGGER_H
#define TRIGGER_H
#include "rlh.h"
#include "actor.h"

/* One byte per trigger number, 0 or 1 (verified: trigger_set). Number 0
 * always reads set and 255 always clear; neither can be written. */
extern unsigned char trigger_flags[256] AT(0x341860);

#define TRIGGER_ALWAYS 0
#define TRIGGER_NEVER  255

struct Actor;

/* A level trigger: 0xa4 bytes and more, the layout as the port's
 * docs/research/script-rules.md ("Fields"; known unless marked). */
typedef struct Trigger {
    RwV3d pos;                   /* +0x00 */
    char pad_0c[0x04];           /* +0x0c the vector's unused fourth word */
    RwV3d search_centre;         /* +0x10 runtime: centre of the actor search */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    float search_radius;         /* +0x20 runtime */
    char pad_24[0x0c];           /* +0x24 alignment after the search sphere; unused (verified: no use; the port's
                                  * script-rules.md) */
    int type;                    /* +0x30 0x4c volume, 0x4d level exit / use-teleport, 0x4e and 0x4f use-only, 0x50 waits for an item (the port's script-rules.md; verified: trigger_tick) */
    char unknown_34[0x04];       /* +0x34 unused: no trigger function, serializer or loader reads it (verified: the
                                  * port's script-rules.md) */
    int flag_set;                /* +0x38 a flag that must be set (255: none) */
    int flag_set2;               /* +0x3c a second one (255: none) */
    int output;                  /* +0x40 output flag */
    int entry_clear;             /* +0x44 flag cleared on entering */
    int flag_clear;              /* +0x48 a flag that must be clear */
    int mode;                    /* +0x4c 0, 1 or 2 */
    float radius;                /* +0x50 sphere radius; 0 none */
    int path_point;              /* +0x54 path point for the tests' position (-1: its own) */
    float facing;                /* +0x58 the watched actor's view cone, degrees; 0 none */
    int dest_state;              /* +0x5c */
    int fresh_start;             /* +0x60 */
    int region;                  /* +0x64 region index; 0 none (verified: trigger_test) */
    float teleport_height;       /* +0x68 */
    int actor_type;              /* +0x6c watch every actor of this type; 0 none */
    int actor;                   /* +0x70 the watched actor (declaration index; -1 the player) */
    int each_actor;              /* +0x74 nonzero: test every nearby actor separately */
    int message_actor;           /* +0x78 actor (declaration index; -1 none) sent `message` on entering (verified: trigger_fire) */
    int message;                 /* +0x7c (verified) */
    char message_data[4];        /* +0x80 the message's data: its address is passed (verified: trigger_fire) */
    float delay;                 /* +0x84 seconds to wait after entering; 0 none (verified: trigger_tick) */
    int zone_actor;              /* +0x88 declaration index; while inside, trigger_zone_actor is it (verified: trigger_tick) */
    int item;                    /* +0x8c type 0x50: the item type it waits for (verified: item_use_on_world) */
    int rearm;                   /* +0x90 restore re-arms it (the port's notes; inferred) */
    int fire_request;            /* +0x94 type 0x50: the item type used, set by item_use_on_world; taken by trigger_tick (verified) */
    int inside;                  /* +0x98 */
    int delay_counter;           /* +0x9c updates left of the delay (verified: trigger_tick) */
    int pulse;                   /* +0xa0 mode 1: 1 after entering, -1 spent (verified: trigger_tick, triggers_update_all) */
    int action_count;            /* +0xa4 (verified: trigger_fire) */
    char actions[1];             /* +0xa8 the script actions (script_run_actions' list; verified) */
} Trigger;

/* The level's triggers: a count, then that many pointers (verified:
 * triggers_update_all). */
typedef struct TriggerList {
    unsigned int count;
    Trigger *items[1];
} TriggerList;
extern TriggerList *trigger_list AT(0x410238);

/* The actor of the trigger +0x88 whose zone the watched actor is inside;
 * 0 none (the port's script-rules.md; verified: trigger_tick). */
extern struct Actor *trigger_zone_actor AT(0x41023c);

int trigger_get(int n);   /* 0x192fd0 */
void trigger_set(int n, int value);   /* 0x193000 */
void trigger_update(Trigger *trigger);
void trigger_init(Trigger *trigger);   /* 0x19df10: prepares a loaded trigger: clears inside, sets its output flag clear, and builds the search sphere and region box (verified from the words) */
int trigger_test(Trigger *trigger, struct Actor *actor, RwV3d *at);
int trigger_tick(Trigger *trigger, struct Actor *actor);
void trigger_fire(Trigger *trigger, struct Actor *actor);
void trigger_actor_edge(Trigger *trigger, struct Actor *actor);
void trigger_use(Trigger *trigger, struct Actor *sender, int message, int data, void *reply);
void triggers_update_all(void);
int item_use_on_world(struct Actor *item);
void actions_mention_line(void *actions, int count, Actor *sender, int message, int data, int *reply);   /* six arguments, reply in t1 (verified: nodes_mention_line passes it); the roles of sender and message inferred */

#endif
