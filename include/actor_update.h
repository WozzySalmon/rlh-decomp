/* actor_update.h: the per-update actor loop (src/actor_tick.c ...), the
 * actors' message senders and the lists they walk. Offsets are from the
 * disassembly (verified) unless marked. */
#ifndef ACTOR_UPDATE_H
#define ACTOR_UPDATE_H
#include "attach.h"   /* path_point_position */
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"

/* Every actor of a kind is on a list (kind_lists in actor.h; the kinds run 0 to 0x50). */
/* The actor made for each declaration of the level (verified: actor_by_decl_index). */
extern Actor *decl_actors[] AT(0x41eb60);

#define KIND_ALL 0x51   /* send_to_kind: every kind, the triggers and the node lines (verified) */
#define KIND_TRIGGER_LIST 10   /* send_to_kind sends to the triggers after the actors of this kind (verified) */

/* The fade data of kinds 5 to 7 (player, NPC, creature), from actor +0x168. */
typedef struct ActorFadeData {
    char unknown_00[0x60];       /* +0x00..+0x5f open: the part of the kinds' data block before the two floats below; no src file reaches it
                                    through this view (player.h, npc.h and creature.h name their own fields there) */
    float fade_in;               /* +0x60 0..1: rises 1/600 per update, hides the actor at 0 (actor_tick_timers; verified use, role inferred) */
    float cooldown;              /* +0x64 falls 1/600 per update to 0 (verified use, role inferred) */
} ActorFadeData;
#define ACTOR_FADE(actor) ((ActorFadeData *)((char *)(actor) + 0x168))

void actor_integrate(Actor *actor);                  /* 0x18d2a0 */
void actor_tick_timers(Actor *actor);                /* 0x18df70 */
void actor_tick(Actor *actor);                       /* 0x18e0f0 */
void actors_update_kind(int kind);                   /* 0x18e2a0 */
void actors_update_all(void);                        /* 0x18e338 */
void actor_anim_tick(Actor *actor);                  /* 0x191b90 */
void anim_tick(void);                                /* 0x195230 */
void actor_query_state(Actor *actor, int *question); /* 0x18fa28: the question number in, the answer out */
int actor_attacked_by_type(Actor *actor, int type);  /* 0x18f8c0 */
int persist_slot_query(Actor *actor, int kind);      /* 0x18f9a8: the export's name; it is not a persistence query: it sends message 0x5b to each actor of `kind` in turn (sender `actor`, data a pointer to a word set to 0) until one leaves the word nonzero, and returns it (verified: disassembly) */



/* 0x196de8: a query around an actor's position; f12 radius, f13 cone angle. */
ActorQuery *actor_query_around(ActorQuery *query, Actor *actor, float radius, float cone);
void actor_query_set_kind(ActorQuery *query, int kind);          /* 0x196f68 */
void actor_query_set_field_24(ActorQuery *query, int value);     /* 0x196f88 */
void triggers_send(Actor *sender, int message, int data, void *reply);       /* 0x19ebd0 */
void nodes_mention_line(Actor *sender, int message, int data, void *reply);  /* 0x1cbee8: returns nothing (verified: void it matches, int doesn't) */

/* The senders. `reply` is the message's answer slot (open). */
int send_in_radius(Actor *source, int message, int data, int cone_units, void *reply, float radius);   /* 0x18feb8 */
int actor_send_in_radius(Actor *source, int message, int data, void *reply, float radius);              /* 0x18ff98 */
int use_broadcast(Actor *source, int message);                                                          /* 0x18ffb8 */
int send_to_kind(Actor *source, int message, int data, int kind, void *reply);                          /* 0x1901b8 */
int send_to_kind_in_radius(Actor *source, int message, int data, int kind, void *reply, float radius); /* 0x190308 */
int actor_send_to_nearby(Actor *source, int message, int data, int type, void *reply, float radius);   /* 0x1903b8 */

#endif
