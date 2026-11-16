/* ammo_move_ballistic 0x14c060: moves a lobbed projectile one update: gravity (y speed falls 9.8/30 each update),
 * the step traced
 * from where it is (or its attachment's target position) against the world and actors, then
 *   - no hit: it moves (flag 0x100 turns it along the step); its child, if any, moves with it;
 *   - flag 0x80000: it settles on the floor 0.05 above what is under it and flag 2 is set;
 *   - hit an actor of kind 0x18 / 7 (or, for a kind 7 owner, 5 / 6): that actor becomes the target and the life ends;
 *   - else, with flag 0x40 or 0x80, it bounces off the surface (a sound if fast, the reflection scaled by a random 0.5 to 1)
 *     and keeps flying from the hit point; without them its life ends there.
 * Verified from the disassembly; roles inferred. */
#include "ammo.h"
#include "actor_kind.h"
#include "attach.h"
#include "collision.h"
#include "gameplay.h"
#include "player.h"
#include "rand.h"
#include "spline.h"
#include "weapon.h"

/* Stays here: only lays out this function's 16-byte stack slots (a vector and a word each). */
typedef struct Slot { RwV3d v; float pad; } Slot;

#define TICK 0.03333333507180214f   /* 1/30 */
#define AMMO_SPIN(r) (*(float *)&(r)->w7c)   /* +0x7c degrees of spin per update about X, 2048 steps to a turn (verified use; role inferred) */

/* normalise a slot in place on VU0 (as ammo_init does) */
#define NORMALISE(s) \
    __asm__ __volatile__( \
        "lqc2 $vf5, %0\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vrsqrt Q, $vf0w, $vf4x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf5, $vf5, Q\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, %0" \
        : "+m"(s))

void ammo_move_ballistic(Actor *a)
{
    AmmoRecord *r = &((Ammo *)a)->r;
    /* the original's 160-byte block: S[0] the step then its direction, S[1] from, S[2] to, S[3] the hit point, S[4] the hit normal, S[5..8] scratch, S[9] the hit actor */
    Slot S[10] __attribute__((aligned(16)));
    RwV3d *p;
    float vy, f;
    int owner_is_kind7, flag;
    unsigned int flags;
    Actor *hit;

    vy = r->velocity.y - 0.32666668f;
    S[0].v.x = r->velocity.x * TICK;
    S[0].v.z = r->velocity.z * TICK;
    r->velocity.y = vy;
    S[0].v.y = vy * TICK - 0.005444445f;
    p = a->attach ? actor_target_position(a->attach) : &a->pos;
    S[1].v = *p;
    S[2].v.x = p->x + S[0].v.x;
    S[2].v.y = p->y + S[0].v.y;
    S[2].v.z = p->z + S[0].v.z;
    S[5].v = S[0].v;
    NORMALISE(S[5]);
    S[0].v = S[5].v;
    if (!(r->flags & 0x100))
        actor_spin_x(a, (int)(AMMO_SPIN(r) * 2048.0f / 360.0f));
    owner_is_kind7 = a->owner && a->owner->kind == KIND_CREATURE;
    flag = owner_is_kind7 || !scope_view_active;
    if (!weapon_trace(a, &S[1].v, &S[2].v, (int *)&S[9], &S[3].v, &S[4].v, 0, flag)) {
        Actor *child;

        actor_set_body_position(a, &S[2].v);
        if (r->flags & 0x100)
            weapon_orient_to_direction(a, &S[0].v);
        child = (Actor *)r->word6c;
        if (child) {
            child->pos = S[2].v;
            child->flags |= ACTOR_MOVED;
        }
        return;
    }
    flags = r->flags;
    if (flags & 0x80000) {
        S[1].v.y += 1.0f;
        AMMO_SPIN(r) = 0.0f;
        S[5].v = S[1].v;
        S[1].v.y = collision_floor_height_below(&S[5].v, 0, 10.0f) + 0.05f;
        actor_set_body_position(a, &S[1].v);
        r->flags |= 2;
        return;
    }
    hit = *(Actor **)&S[9];
    if (!hit) {
        AMMO_TARGET(a) = 0;
    } else {
        int kind = hit->kind;

        if (kind == KIND_WATER || kind == KIND_CREATURE || (owner_is_kind7 && (kind == KIND_PLAYER || kind == KIND_NPC))) {
            AMMO_TARGET(a) = hit;
            r->life_frames = 0;
            return;
        }
        if (a->attach)
            p = (RwV3d *)((char *)path_point_position(a->attach) + 0x20);
        else
            p = &a->forward;
        S[5].v = *p;
        S[4].v = S[5].v;
    }
    if (!(flags & 0xc0)) {
        r->life_frames = 0;
    } else {
        S[5].v = r->velocity;
        if (6.0f < S[5].v.x * S[5].v.x + S[5].v.y * S[5].v.y + S[5].v.z * S[5].v.z)
            actor_play_sound(0x191, a, 0, 0.0f, 0.0f, 0);
        S[7].v = S[4].v;
        S[8].v = S[5].v;
        vec3_reflect(&S[6].v, &S[7].v, &S[8].v);
        f = rand_bell();
        f = fpu_abs(f) * 0.5f + 0.5f;
        S[6].v.x = S[6].v.x * f;
        S[6].v.y = S[6].v.y * f;
        S[6].v.z = S[6].v.z * f;
        S[7].v.x = S[6].v.x * TICK;
        S[7].v.y = S[6].v.y * TICK;
        S[7].v.z = S[6].v.z * TICK;
        S[3].v.x = S[3].v.x + S[7].v.x;
        S[3].v.y = S[3].v.y + S[7].v.y;
        S[3].v.z = S[3].v.z + S[7].v.z;
        r->velocity = S[6].v;
        if (r->flags & 0x100)
            weapon_orient_to_direction(a, &S[4].v);
    }
    actor_set_body_position(a, &S[3].v);
}
