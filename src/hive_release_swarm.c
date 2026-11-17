/* hive_release_swarm 0x144e48: UNCHECKED (match_check.py: NO MATCH, 1 word differs, ours 179 words, original 179; the first of the member slot address's two `addu's has its operands the other way round: vermin.h's members field should be an actor pointer array (`Actor *members[16]'), and with it the natural `members[n] = member' matches (the batch's header proposal); against the real header this file reaches the slot through `((Actor **)members)[n]').
 * Releases one swarm member from a hive (verified from the disassembly; roles inferred). It fills a 0x40-byte
 * record (model 712, type 63, the hive, a random orbit angle and +-25 step, a speed of 1/12, and the call's
 * arguments), makes the actor (kind 8, type 63) at the hive's position lifted by `b`, owned by the hive, gives
 * it the swarm_member_update / swarm_message / swarm_member_free hooks and `c` as health, claims a swarm group
 * for the hive if it has none, adds the member to the group (up to 16), starts clip 1 and sets its state to 0. */
#include "vermin.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "attach.h"
#include "rand.h"
#include "system.h"

/* the 0x40-byte data block actor_create copies into the new member's record (+0x168) */
typedef struct SwarmSpawnData {
    int model_swap;              /* +0x00 712 */
    int word_04;                 /* +0x04 -1 */
    char unknown_08[0x04];
    int type;                    /* +0x0c 63 */
    char unknown_10[0x04];
    int word_14;                 /* +0x14 c */
    int max_health;              /* +0x18 c (also the new actor's health) */
    int word_1c;                 /* +0x1c d */
    float timer;                 /* +0x20 0 */
    Actor *owner;                /* +0x24 the hive */
    float orbit_angle;           /* +0x28 random 0 to 360 */
    float orbit_step;            /* +0x2c +-25 */
    float speed;                 /* +0x30 1/12 */
    float scale;                 /* +0x34 b */
    float word_38;               /* +0x38 a */
    int word_3c;                 /* +0x3c e */
} SwarmSpawnData;

void hive_release_swarm(Actor *hive, float a, float b, int c, int d, int e)
{
    SwarmSpawnData rec;
    RwV3d pos;
    float zero;
    RwV3d *p;
    int g;
    Actor *member;
    RwMatrix *matrix;

    memset(&rec, 0, sizeof(rec));
    rec.model_swap = 712;
    rec.type = 63;
    rec.word_04 = -1;
    rec.word_14 = c;
    rec.max_health = c;
    rec.word_1c = d;
    rec.timer = 0.0f;
    rec.owner = hive;
    zero = rec.timer;
    rec.orbit_angle = rand_float_range(zero, 360.0f);
    rec.orbit_step = rand_bell() > zero ? 25.0f : -25.0f;
    rec.speed = 0.083333336f;
    rec.scale = b;
    rec.word_38 = a;
    rec.word_3c = e;
    p = hive->attach ? actor_target_position(hive->attach) : &hive->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    pos.y += b;
    g = swarm_group_find(hive);
    if (g == SWARM_GROUP_COUNT) {
        g = 0;
        while (g < SWARM_GROUP_COUNT && swarm_groups[g].owner != 0)
            g++;
        if (g < SWARM_GROUP_COUNT)
            swarm_groups[g].owner = hive;
    }
    matrix = hive->attach ? path_point_position(hive->attach) : (RwMatrix *)&hive->right;
    member = actor_create(KIND_VERMIN, 63, &pos, matrix, &rec, (int)hive, 0);
    actor_change_model(member, rec.model_swap);
    member->flags |= 2;
    ACTOR_HEALTH(member) = (short)rec.max_health;
    member->update = swarm_member_update;
    member->destroy = swarm_member_free;
    member->message = (int (*)(Actor *, Actor *, int, int, void *))swarm_message;
    member->free_hook = 0;
    if (g < SWARM_GROUP_COUNT) {
        int n = swarm_groups[g].count;

        if (n < 16) {
            swarm_groups[g].count = n + 1;
            /* the slots hold actor pointers (hive_send_attacker and swarm_member_free cast them back), and the
               pointer type is what makes the slot address's first `addu' come out index first, as the original */
            ((Actor **)swarm_groups[g].members)[n] = member;
        }
    }
    actor_start_clip(member, 1, 1);
    ((Vermin *)member)->state = 0;
}
