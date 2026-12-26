/* vermin.h: the vermin (the small flying swarm creatures, kind 0x80 in
 * class_flags). Offsets from the disassembly (verified) unless marked. */
#ifndef VERMIN_H
#define VERMIN_H
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"
#include "renderware.h"

/* A vermin: an Actor, then its data block from +0x168. Other fields are
 * open until a function names them. */
typedef struct Vermin {
    Actor actor;
    int model_swap;              /* +0x168 a model group vermin_update switches to on the first update; 0 none (verified use) */
    int section;                 /* +0x16c the world section it is in; -1 none (vermin_spawn stores -1) */
    char unknown_170[0x04];      /* +0x170 open */
    int template_type;           /* +0x174 the type word: 0x3b, or 63 for a swarm member (verified: vermin_spawn,
                                  * hive_release_swarm) */
    char unknown_178[0x04];      /* +0x178 open */
    int start_health;            /* +0x17c data word 5: 2 from vermin_spawn (inferred: the slot of
                                  * Creature.spawn_health) */
    unsigned int max_health;     /* +0x180 the health it grows to; vermin_spawn stores 25; also the size argument vermin_explode gets (verified use) */
    int armour;                  /* +0x184 damage taken off each hit: passed as actor_take_damage's fifth
                                  * argument when the vermin has no armour record (verified use; role inferred) */
    float timer;                 /* +0x188 seconds: counts up while orbiting or growing (grown at 5), down while diving; the group release picks the oldest by it (verified use) */
    Actor *owner_creature;       /* +0x18c the creature whose swarm it is (verified) */
    float orbit_angle;           /* +0x190 degrees, 0 to 360 (vermin_spawn: random; vermin_orbit_offset steps it; verified) */
    float orbit_step;            /* +0x194 the last step of the angle, 25 or -25 (verified) */
    float speed;                 /* +0x198 units a update it flies when diving (vermin_group_start_dive sets it; verified use) */
    float scale;                 /* +0x19c the creature's model scale or 1; multiplies the offsets from the creature (verified) */
    float orbit_radius;          /* +0x1a0 a swarm member's orbit radius round its hive (verified: swarm_orbit,
                                  * swarm_return) */
    int blast_damage;            /* +0x1a4 the damage of a swarm member's explosion (verified: swarm_attack) */
    char unknown_1a8[0xc0];      /* +0x1a8 open */
    ActorArmor *armor;           /* +0x268 the armour record, 0 none (verified: ACTOR_ARMOR) */
    short health;                /* +0x26c hit points (verified: ACTOR_HEALTH) */
    char unknown_26e[0x02];      /* +0x26e open */
    int state;                   /* +0x270 a swarm member: 0 orbit, 1 launch, 2 attack, 3 return (swarm_member_update); hive_send_attacker sets 1 on a member that is at 0 (verified) */
    char unknown_274[0x08];      /* +0x274 no vermin function reads or writes it (verified: no use found) */
    Actor *attack_target;        /* +0x27c a swarm member: the actor hive_send_attacker sends it at (verified store, role inferred) */
} Vermin;

/* A swarm of two vermin owned by a creature: four groups from 0x412cf0, 0x1c bytes each (verified). */
typedef struct VerminGroup {
    Actor *owner;                /* +0x00 the creature, 0 the group is free (verified) */
    float spawn_time;            /* +0x04 seconds (update count / 30) when the last vermin was made; 0 none yet (verified) */
    int count;                   /* +0x08 vermin made and not yet dead (verified) */
    struct {
        Actor *actor;            /* +0x0c, +0x14 the two vermin, 0 empty (verified) */
        int extra;               /* +0x10, +0x18 open */
    } slots[2];                  /* an array (verified: vermin_groups_clear indexes it as one) */
} VerminGroup;
#define VERMIN_GROUP_COUNT 4
extern VerminGroup vermin_groups[VERMIN_GROUP_COUNT] AT(0x412cf0);

int vermin_group_find(Actor *creature);                          /* 0x1425f0: the index of the group the creature owns, 4 for none (verified) */
void vermin_state_orbit(Actor *vermin);                          /* 0x142800 */
void vermin_state_grow(Actor *vermin);                           /* 0x142c78: its health and size grow over 5 s while it flies to a spot ahead of its creature; tells the creature (0x4f) on arrival */
void vermin_state_dive(Actor *vermin);                           /* 0x143018: flies at the player at `speed` while in sight; gone when its timer runs out */
void vermin_state_dying(Actor *vermin);                          /* 0x1432b8: explodes (unless it is a harmless young orbiter) and leaves its group */
int vermin_orbit_message(Actor *vermin, Actor *sender, int message, void *data, void *reply);   /* 0x143420 */
void vermin_spawn(Actor *creature);                              /* 0x1435a8: makes one more vermin of the creature's swarm (at most 2 per group, 10 s apart) */
void vermin_release_one(Actor *creature);                        /* 0x143998: sets the oldest orbiting vermin (over 5 s) of the creature's group growing, red; nothing if one is growing already */
void vermin_explode(float scale, Actor *vermin, int damage);     /* 0x141f08 (args from vermin_state_dying) */

void vermin_init(Actor *vermin);                                 /* 0x1424c0: empty */
int vermin_message(Actor *vermin, Actor *sender, int message, void *data, void *reply);   /* 0x1424f0 */
void vermin_update(Actor *vermin);                               /* 0x1425a0 */
void vermin_group_start_dive(Actor *creature);                   /* 0x143a70: puts the swarm group into the dive state; reads the calling creature's +0x234 and armour record (called by creature_release_vermin) */

extern RwRGBA vermin_blast_colour_a AT_ABS(0x40f840);       /* the colours of vermin_explode's blast (verified use) */
extern RwRGBA vermin_blast_colour_b AT_ABS(0x40f848);
extern RwRGBA vermin_big_blast_colour_a AT_ABS(0x40f830);   /* the colours of a type 0x3d actor's blast (verified use) */
extern RwRGBA vermin_big_blast_colour_b AT_ABS(0x40f838);

extern int vermin_texture_shared AT(0x40f84c);   /* gp-0x7724: set once the first vermin has shared its creature's texture (verified: vermin_state_orbit) */

RwV3d *vermin_orbit_offset(RwV3d *out, RwV3d *main_axis, RwV3d *side_axis, float *angle, float *step, float *scale);   /* 0x142628 (verified) */

void vermin_delete(Actor *vermin);                               /* 0x1424c8: a type 0x3d vermin explodes on deletion (verified) */
void vermin_groups_clear(void);                                  /* 0x1433a0: clears the four vermin groups and vermin_texture_shared (verified) */

/* A swarm group (0x48 bytes), four from 0x412d60 (the hive code's; layout from swarm_group_find and swarm_groups_clear, roles open). */
typedef struct SwarmGroup {
    Actor *owner;                /* +0x00 the hive actor, 0 the group is free (verified: swarm_group_find) */
    int count;                   /* +0x04 cleared with the group (role open) */
    Actor *members[16];          /* +0x08 sixteen member slots, cleared with the group (role open) */
} SwarmGroup;
#define SWARM_GROUP_COUNT 4
extern SwarmGroup swarm_groups[SWARM_GROUP_COUNT] AT(0x412d60);
void swarm_groups_clear(void);                                   /* 0x143ba8: clears the four swarm groups (verified) */
int swarm_group_find(Actor *hive);                               /* 0x143c28: the index of the group the hive owns, 4 for none (verified) */
void swarm_orbit(Actor *member);                                 /* 0x143e50: state 0, flies around the hive within a height band (inferred from swarm_member_update) */
int swarm_launch(Actor *member);                                 /* 0x144238: state 1, nonzero when the launch is done (verified: swarm_member_update) */
int swarm_attack(Actor *member);                                 /* 0x144570: state 2, nonzero when the attack is done (verified) */
int swarm_return(Actor *member);                                 /* 0x1448a0: state 3, nonzero when back in orbit (verified) */
void swarm_member_update(Actor *member);                         /* 0x144b90: the swarm member's update: runs its state (0 orbit, 1 launch, 2 attack, 3 return), then vermin_update (verified) */
void swarm_member_free(Actor *member);                           /* 0x144ca8: tells its owner (0x62), then leaves its swarm group (verified) */
int swarm_message(Actor *vermin, Actor *sender, int message, void *data, void *reply);   /* 0x144e28: forwards to vermin_message (verified) */
RwV3d *swarm_orbit_offset(RwV3d *out, RwV3d *main_axis, RwV3d *side_axis, float *angle, float *step, float *scale);   /* 0x143c60: the swarm member's orbit offset (verified) */

/* A vermin's data block at actor +0x168, for the states that reach it through a pointer to it (verified offsets). */
typedef struct VerminData {
    int model_swap;              /* +0x00 (+0x168) Vermin.model_swap */
    int section;                 /* +0x04 (+0x16c) Vermin.section */
    char unknown_08[0x04];       /* +0x08 not read here */
    int template_type;           /* +0x0c (+0x174) Vermin.template_type */
    char unknown_10[0x04];       /* +0x10 not read here */
    int start_health;            /* +0x14 (+0x17c) Vermin.start_health */
    unsigned int max_health;     /* +0x18 */
    int armour;                  /* +0x1c (+0x184) Vermin.armour; not read (verified layout) */
    float timer;                 /* +0x20 */
    Actor *owner_creature;       /* +0x24 */
    float orbit_angle;           /* +0x28 (+0x190) Vermin.orbit_angle */
    float orbit_step;            /* +0x2c (+0x194) Vermin.orbit_step */
    float speed;                 /* +0x30 (+0x198) Vermin.speed */
    float scale;                 /* +0x34 */
} VerminData;

/* The length of a on VU0, through the caller's 16-byte aligned block v. */
static __inline__ float vermin_length(float *v, RwV3d *a)
{
    float *pa;   /* the caller's pointer local reaches the block through v0 */
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa) : "memory");
    return r;
}

/* out = b + a x s, through a 16-byte slot. */
static __inline__ void swarm_point(RwV3d *out, RwV3d *a, float s, RwV3d *b)
{
    RwV3d prod __attribute__((aligned(16)));

    prod.x = a->x * s;
    prod.y = a->y * s;
    prod.z = a->z * s;
    out->x = prod.x + b->x;
    out->y = prod.y + b->y;
    out->z = prod.z + b->z;
}

/* pos moves by speed along ax, through a 16-byte slot. */
static __inline__ void swarm_step(RwV3d *pos, RwV3d *ax, float speed)
{
    RwV3d prod __attribute__((aligned(16)));

    prod.x = speed * ax->x;
    prod.y = speed * ax->y;
    prod.z = speed * ax->z;
    pos->x = pos->x + prod.x;
    pos->y = pos->y + prod.y;
    pos->z = pos->z + prod.z;
}

#endif
