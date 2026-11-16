/* creature_leap_attack 0x116e90: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the velocity
 * vector is filled through a pinned pointer (so delta's copies are read back for the VU0 length), the kind data
 * base is built once (ACTOR_DATA) and the record's address stored through it, the record's velocity is written
 * through a pointer to it, the jump counter is gp-relative (OWN), and vel.y is assigned last).
 * A creature leaps at the point `to`. The flat distance d to it sets a
 * vertical speed sqrt(d * 19.6132) / 30 and a horizontal one half of that
 * scaled to the direction (VU0 roots); gravity
 * and collision are turned off, the next jump record is taken (landing its
 * old holder) and filled like creature_jump_start's, with the clip of the
 * type's pod attack record (creature_pod_attacks) played in mode 6 with
 * root scale 0 when anim_clip_lookup finds it; state 0x3800000c
 * (verified). */
#include "creature.h"
#include "collision.h"
#include "script_actions.h"
#include "creature_update.h"

OWN(0x40f660, int creature_jump_next);

/* The VU0 length of the vector `pa` points at, which must be 16-byte aligned (lqc2, vmul.xyz, vaddy.x,
 * vaddz.x, vsqrt): the root's bits come back through the pointer's own register, as the original's do. */
static __inline__ float vu0_aligned_length(float *pa)
{
    float r;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(pa) : "1"(pa) : "memory");
    return r;
}

void creature_leap_attack(Actor *actor, RwV3d *to)
{
    Creature *creature = (Creature *)actor;
    JumpRecord *rec = &creature_jumps[creature_jump_next];
    AttackRecord *attack;
    RwV3d pos, delta;
    RwV3d vel __attribute__((aligned(16)));
    RwV3d probe, *p, *v;
    register float *pa asm("$2");   /* nudge: the original fills the velocity vector through v0 */
    char *d = ACTOR_DATA(actor);   /* the kind's record: the original builds this base first and stores the record's address at +212 */
    float length, vy;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.x = p->x; pos.y = p->y; pos.z = p->z;
    delta.x = to->x - pos.x;
    delta.y = 0.0f;
    delta.z = to->z - pos.z;
    pa = (float *)&vel;
    pa[0] = delta.x;
    pa[1] = delta.y;
    pa[2] = delta.z;
    length = vu0_aligned_length(pa);
    vy = vu0_sqrt(length * 19.6132f);
    vy = vy * (1.0f / 30.0f);
    vel.x = delta.x * vy / length * 0.5f;
    vel.z = delta.z * vy / length * 0.5f;
    vel.y = vy;
    actor_disable_gravity(actor);
    body_set_collision_param(actor, 0);
    *(JumpRecord **)(d + 212) = rec;
    if (rec->creature)
        creature_jump_land(rec->creature);
    attack = creature_attack_by_index(actor->type, creature_pod_attacks, actor->anim->group, 0);
    rec->clip = anim_clip_lookup(attack->clip, actor->anim->group);
    probe.x = pos.x; probe.y = pos.y; probe.z = pos.z;
    rec->roll = 0.0f;
    rec->floor_y = collision_floor_height_below(&probe, 0, 10.0f);
    rec->start_y = pos.y;
    v = &rec->velocity;
    v->x = vel.x;
    v->y = vel.y;
    v->z = vel.z;
    rec->gravity = 19.6132f;
    rec->creature = creature;
    if (rec->clip) {
        actor_start_clip(actor, attack->clip, 6);
        actor->anim->root_scale = 0.0f;
    }
    creature->state = 0x3800000c;
    creature_jump_next = (creature_jump_next + 1) % 32;
}
