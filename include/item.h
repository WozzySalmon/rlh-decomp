/* item.h: the special items (types 0x111-0x11c), picked up or used by the
 * player. Offsets are from the disassembly (verified) unless marked. */
#ifndef ITEM_H
#define ITEM_H
#include "rlh.h"
#include "gameplay.h"
#include "inventory.h"
#include "actor_update.h"
#include "timer.h"
#include "effect_start.h"

/* The data block of a special item, from actor +0x168. Only type 0x117 uses
 * the sound and effect fields (verified: special_item_message). */
typedef struct SpecialItemData {
    int model;                   /* +0x00 the item's model group (verified: Weapon.model, item_init) */
    char unknown_04[0x08];       /* +0x04 words 1 and 2: not read through this type */
    int template_type;           /* +0x0c (actor +0x174) the item template's type: special_item_update tests it for 0x117 (verified use); the same word Weapon.kind holds (weapon.h) */
    char unknown_10[0x04];       /* +0x10 word 4: not read through this type */
    int stack_count;             /* +0x14 (actor +0x17c) the same word as Weapon.stack_count (verified: item_message) */
    float pickup_size;           /* +0x18 (actor +0x180) the same word as Weapon.pickup_size (verified: item_init) */
    int amount;                  /* +0x1c (actor +0x184) sent to the player with message 0x26 when picked up (verified; role inferred) */
    int start_sound;             /* +0x20 played when switched on, message 0x8f (verified) */
    int stop_sound;              /* +0x24 played when switched off, message 0x90 (verified) */
    int sound_handle;            /* +0x28 the running sound (verified) */
    int on;                      /* +0x2c switched on (verified) */
    int effect_handle;           /* +0x30 the running effect (verified) */
} SpecialItemData;

/* The global effect actor (the Particle Container; the port's weapon-rules-2.md): an overlay of the
 * whole actor, whose data block from +0x168 holds effect ids by word (word 8 at +0x188).
 * The words with a use of their own are named; the projectile effect ids between them are
 * read through raw offsets and stay unnamed. */
typedef struct EffectContainer {
    char unknown_00[0x17c];      /* +0x00 the actor and the block's words 0 to 4 */
    int effect_123_trail;        /* +0x17c word 5: ammo type 123's launch effect (verified: ammo_message) */
    int effect_123_end;          /* +0x180 word 6: ammo type 123's end effect (verified: ammo_release) */
    char unknown_184[0x04];      /* +0x184 word 7: not read through this type (the port: a boss behaviour) */
    int effect;                  /* +0x188 word 8: the effect special_item_message starts for a type 0x117 item (verified use) */
    int effect_131_trail;        /* +0x18c word 9: ammo type 131's launch effect (verified: ammo_message) */
    int effect_131_end;          /* +0x190 word 10: its end effect (verified: ammo_release) */
    int light_on_effect;         /* +0x194 word 11: the effect a Light starts each time it comes on (verified use: light_animate reads it; C0D04A's word 11 is RLH_SPARKS) */
    int effect_131_muzzle;       /* +0x198 word 12: the effect type 131 starts on its sender (verified: ammo_message) */
    char unknown_19c[0x04];      /* +0x19c word 13: nothing reads it */
    int bfg_glow_effect;         /* +0x1a0 word 14: the effect the BFG's glow and overcharge glow start (verified use: bfg_glow reads it) */
    int effect_125_end;          /* +0x1a4 word 15: ammo type 125's end effect (verified: ammo_release) */
    int effect_126_trail;        /* +0x1a8 word 16: type 126's launch effect (verified: ammo_message) */
    int effect_126_end;          /* +0x1ac word 17: its end effect (verified: ammo_release) */
    int breath_effect;           /* +0x1b0 word 18: the effect player_state_machine starts at joint 3000 for Nick's breath (verified use; role inferred) */
    int hit_effect;              /* +0x1b4 word 19: the effect npc_message starts on a wounded character (verified use; role inferred) */
    int blood_effect;            /* +0x1b8 word 20: the effect creature_on_hit starts on a wounded creature (verified use; role inferred) */
} EffectContainer;
extern EffectContainer *effect_container AT(0x40f6fc);
extern void *effect_container_data AT(0x40f6cc);   /* the container actor's data block (actor +0x168; particle_container_init; verified store, readers open) */

/* The text screen special_item_message pushes (screen 0x2a), chosen by the
 * item: a record at 0x2b8b50 + 0x18 * (type - 0x111) (verified addresses;
 * layout open). */
extern int *item_screen_record AT(0x40f820);   /* gp-0x7750: the item screen's voice-over ids to play, a zero-ended list in one of the item_screen_records (special_item_message sets it, screen42_input plays and steps it; verified uses), 0 none */
extern char item_screen_records[] AT(0x2b8b50);

int item_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x127180 */
void item_init(Actor *actor);                                     /* 0x127508 */
int item_use(Actor *item);                                        /* 0x127068: 1 when the item was given to a droid or used in the world */
void attach_to_actor(Actor *item, Actor *parent);                  /* 0x192c68: attaches the item to the parent (verified: the first is the attached actor, the second the one it hangs on) */
void item_highlight(Actor *item);                                 /* 0x127158: state 1 */
void item_unhighlight(Actor *item);                               /* 0x127168: state 2 */
void item_draw_viewer(float scale, Actor *item, RwV3d *position, int a3);   /* 0x126c48: message 0x24's viewer display (verified: the first is the attached actor, the second the one it hangs on) */
int item_serialize(Actor *actor, int mode, char *buffer);         /* 0x1275f8 */
int health_item_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x126bd0 */
void health_item_update(Actor *actor);                            /* 0x126bc8 */
void health_item_init(Actor *actor);                              /* 0x126c40 */
Actor *item_template_find(int type);   /* 0x1b3f90 */

/* The merge items (the port's weapon-merge pickups). */
typedef struct MergeItemData {
    int model;                   /* +0x00 the item's model group (verified: Weapon.model, item_init) */
    char unknown_04[0x08];       /* +0x04 words 1 and 2: not read through this type */
    int identity;                /* +0x0c (actor +0x174) which merge item this is; the other item's is compared with partner_a and partner_b (merge_items; verified use, role inferred) */
    char unknown_10[0x04];       /* +0x10 word 4: not read through this type */
    int stack_count;             /* +0x14 (actor +0x17c) the same word as Weapon.stack_count (verified: item_message) */
    float pickup_size;           /* +0x18 (actor +0x180) the same word as Weapon.pickup_size (verified: item_init) */
    int partner_a;               /* +0x1c the item identity it merges with first (verified) */
    int result_a;                /* +0x20 what merging with partner_a makes (verified) */
    int partner_b;               /* +0x24 the second partner (verified) */
    int result_b;                /* +0x28 what merging with partner_b makes (verified) */
    int weapon_type;             /* +0x2c the weapon type a chip upgrades; 0x11f any (merge_upgrade_weapon; verified use, role inferred) */
    int upgrade_value;           /* +0x30 the value merge_upgrade_weapon sends the weapon with message 0x7d (verified use, role inferred) */
} MergeItemData;
#define MERGE_ITEM_DATA(actor) ((MergeItemData *)((char *)(actor) + 0x168))
void item_update(Actor *actor);                                   /* 0x127178: the items' empty update */
int merge_items(Actor *actor, Actor *sender);          /* 0x129c50 */
int merge_upgrade_weapon(Actor *actor, Actor *sender); /* 0x129ea0 */

#endif
