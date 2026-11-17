/* ammo_move_ballistic 0x14c060: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the bounce factor is __builtin_fabsf(rand_bell()) and the reflected x is read into a $f1 local before the z load).
 * Moves a lobbed projectile one update: gravity (y speed falls 9.8/30 each update), the step traced
 * from where it is (or its attachment's target position) against the world and actors, then
 *   - no hit: it moves (flag 0x100 turns it along the step); its child, if any, moves with it;
 *   - flag 0x80000: it settles on the floor 0.05 above what is under it and flag 2 is set;
 *   - hit an actor of kind 0x18 / 7 (or, for a kind 7 owner, 5 / 6): that actor becomes the target and the life ends;
 *   - else, with flag 0x40 or 0x80, it bounces off the surface (a sound if fast, the reflection scaled by a random 0.5 to 1)
 *     and keeps flying from the hit point; without them its life ends there.
 * Verified from the disassembly; roles inferred. */
#include "ammo.h"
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
        "lqc2 $vf5, 0(%0)\n\t" \
        "vmul.xyz $vf4, $vf5, $vf5\n\t" \
        "vaddy.x $vf4, $vf4, $vf4\n\t" \
        "vaddz.x $vf4, $vf4, $vf4\n\t" \
        "vrsqrt Q, $vf0w, $vf4x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf5, $vf5, Q\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, 0(%0)" \
        : : "r"(s) : "memory")

void ammo_move_ballistic(Actor *a)
{
    AmmoRecord *r = &((Ammo *)a)->r;
    /* the original's 160-byte block: S[0] the step then its direction, S[1] from, S[2] to, S[3] the hit point, S[4] the hit normal, S[5..8] scratch, S[9] the hit actor */
    Slot S[10] __attribute__((aligned(16)));
    RwV3d *p, *cp;
    float vy;
    /* nudge: the reflected x stays in $f1 */
    register float bx asm("$f1");
    /* nudge: the reflected z stays in $f3 */
    register float bz asm("$f3");
    /* nudge: the bounce factor stays in $f0, as in the original */
    register float f asm("$f0");
    /* nudge: the original keeps 1/30 in $f4 (caller-saved; the value does not live across a call) */
    register float tick asm("$f4");
    /* nudge: the step's three components keep the registers the original gives them */
    register float sx asm("$f4"), sy asm("$f5"), sz asm("$f2");
    register float px asm("$f1"), py asm("$f0"), pz asm("$f3");
    /* nudge: the bounce sums keep the registers the original gives them */
    register float s3x asm("$f7"), s3y asm("$f6");
    /* nudge: the attach point's x keeps the register the original gives it */
    register float qx asm("$f1");
    Slot *q;
    int owner_is_kind7, flag;
    Actor *hit;

    vy = r->velocity.y - 0.32666668f;
    tick = TICK;
    S[0].v.x = r->velocity.x * tick;
    S[0].v.z = r->velocity.z * tick;
    r->velocity.y = vy;
    S[0].v.y = vy * tick - 0.005444445f;
    p = a->attach ? actor_target_position(a->attach) : &a->pos;
    sx = S[0].v.x;
    sy = S[0].v.y;
    px = p->x;
    S[1].v.x = px;
    py = p->y;
    S[1].v.y = py;
    pz = p->z;
    px = px + sx;
    S[2].v.x = px;
    py = py + sy;
    S[2].v.y = py;
    q = &S[5];
    S[1].v.z = pz;
    sz = S[0].v.z;
    sz = pz + sz;
    S[2].v.z = sz;
    S[5].v.x = sx;
    q->v.y = sy;
    q->v.z = S[0].v.z;
    NORMALISE(q);
    S[0].v.x = q->v.x;
    S[0].v.y = q->v.y;
    S[0].v.z = q->v.z;
    if (!(r->flags & 0x100))
        actor_spin_x(a, (int)(AMMO_SPIN(r) * 2048.0f / 360.0f));
    owner_is_kind7 = a->owner && a->owner->kind == 7;
    flag = owner_is_kind7 || !scope_view_active;
    if (weapon_trace(a, &S[1].v, &S[2].v, (int *)&S[9], &S[3].v, &S[4].v, 0, flag)) {
        if (r->flags & 0x80000) {
            S[1].v.y += 1.0f;
            AMMO_SPIN(r) = 0.0f;
            S[5].v.x = S[1].v.x;
            S[5].v.y = S[1].v.y;
            S[5].v.z = S[1].v.z;
            S[1].v.y = collision_floor_height_below(&q->v, 0, 10.0f) + 0.05f;
            actor_set_body_position(a, &S[1].v);
            r->flags |= 2;
            return;
        }
        hit = *(Actor **)&S[9];
        if (hit) {
            int kind = hit->kind;

            if (kind == 0x18 || kind == 7 || (owner_is_kind7 && (kind == 5 || kind == 6))) {
                AMMO_TARGET(a) = hit;
                r->life_frames = 0;
                return;
            }
            if (a->attach) {
                p = (RwV3d *)((char *)path_point_position(a->attach) + 0x20);
                qx = p->x;
            } else {
                p = &a->forward;
                qx = p->x;
            }
            S[5].v.x = qx;
            S[5].v.y = p->y;
            S[5].v.z = p->z;
            /* nudge: the original reloads the normal it has just stored; without this cse keeps the
             * stored values in registers and the three loads go away. */
            __asm__ __volatile__("" : "+m"(S[5].v));
            S[4].v.x = S[5].v.x;
            S[4].v.y = S[5].v.y;
            S[4].v.z = S[5].v.z;
        } else {
            AMMO_TARGET(a) = 0;
        }
        if (!(r->flags & 0xc0)) {
            r->life_frames = 0;
        } else {
            S[5].v.x = r->velocity.x;
            S[5].v.y = r->velocity.y;
            S[5].v.z = r->velocity.z;
            if (6.0f < S[5].v.x * S[5].v.x + S[5].v.y * S[5].v.y + S[5].v.z * S[5].v.z)
                actor_play_sound(0x191, a, 0, 0.0f, 0.0f, 0);
            S[7].v.x = S[4].v.x;
            S[7].v.y = S[4].v.y;
            S[7].v.z = S[4].v.z;
            S[8].v.x = S[5].v.x;
            S[8].v.y = S[5].v.y;
            S[8].v.z = S[5].v.z;
            vec3_reflect(&S[6].v, &S[7].v, &S[8].v);
            f = __builtin_fabsf(rand_bell());
            bx = S[6].v.x;
            bz = S[6].v.z;
            f = f * 0.5f + 0.5f;
            S[6].v.x = bx * f;
            S[6].v.y = S[6].v.y * f;
            S[6].v.z = bz * f;
            r->velocity.x = S[6].v.x;
            r->velocity.y = S[6].v.y;
            r->velocity.z = S[6].v.z;
            S[7].v.x = S[6].v.x * TICK;
            S[7].v.y = S[6].v.y * TICK;
            S[7].v.z = S[6].v.z * TICK;
            s3x = S[3].v.x + S[7].v.x;
            S[3].v.x = s3x;
            s3y = S[3].v.y + S[7].v.y;
            S[3].v.y = s3y;
            S[3].v.z += S[7].v.z;
            if (r->flags & 0x100)
                weapon_orient_to_direction(a, &S[4].v);
        }
        actor_set_body_position(a, &S[3].v);
    } else {
        Actor *child;

        actor_set_body_position(a, &S[2].v);
        if (r->flags & 0x100)
            weapon_orient_to_direction(a, &S[0].v);
        child = (Actor *)r->word6c;
        if (child) {
            cp = &child->pos;
            cp->x = S[2].v.x;
            cp->y = S[2].v.y;
            cp->z = S[2].v.z;
            child->flags |= ACTOR_MOVED;
        }
    }
}
