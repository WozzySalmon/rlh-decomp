/* actor_anim_tick 0x191b90: byte for byte the original's (match_check.py: MATCH).
 * Runs the actor's animation one update (anim_update) and turns the root motion it reports into the actor's
 * velocity (+0xf0): scaled by the actor's speed (+0x50); with flags2 0x40000000 (a circling move around the
 * follow target or point at +0x280) as the new offset round that point; with 0x400000 as a length multiplying
 * the velocity; else rotated by the actor's matrix (its attachment's, if attached) and, with flags2 0x800000,
 * added to the velocity instead of replacing it. Then plays the lower and upper clips' sound events. */
#include "actor.h"
#include "actor_update.h"
#include "maths.h"
#include "player.h"
#include "anim.h"

#define FOLLOW_TARGET(a) ACTOR_FIELD(a, Actor *, 0x27c)   /* actor it follows/circles (inferred from use here) */
#define FOLLOW_POINT(a)  ACTOR_FIELD(a, RwV3d, 0x280)     /* the point it circles when no target (inferred) */
#define ACTOR2_CIRCLE    0x40000000   /* root motion is a move round the follow point (inferred) */
#define ACTOR2_MOVE_LEN  0x00400000   /* root motion is a length that scales the velocity (inferred) */
#define ACTOR2_ADD_MOVE  0x00800000   /* add root motion to velocity instead of setting it (verified use) */

static __inline__ void v3_zero(RwV3d *o)
{
    o->x = 0.0f;
    o->y = 0.0f;
    o->z = 0.0f;
}

/* length on VU0 (vmul, vaddy, vaddz, vsqrt) of a 16-byte aligned vector (verified) */
static __inline__ float vu0_length(RwV3d *v)
{
    int bits;
    float r;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %0, $vi22\n\t"
        "mtc1 %0, %1"
        : "=r"(bits), "=f"(r) : "r"(v), "m"(*v));
    return r;
}

void actor_anim_tick(Actor *actor)
{
    RwV3d moved;
    unsigned char report;
    AnimState *anim = actor->anim;

    if (anim == 0)
        return;
    anim_update(anim, &moved, &report);
    if (report & 1) {
        RwV3d a;
        float speed = actor->speed;

        if (speed != 0.0f) {
            moved.x = moved.x * speed;
            moved.y = moved.y * speed;
            moved.z = moved.z * speed;
        }
        if (actor->flags2 & ACTOR2_CIRCLE) {
            RwV3d b, d, np, v;
            RwV3d *p;
            float r, ang, dist;
            int idx;

            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            copy_vec3(&a, p);
            if (FOLLOW_TARGET(actor) != 0) {
                Actor *t = FOLLOW_TARGET(actor);

                p = t->attach ? actor_target_position(t->attach) : &t->pos;
                copy_vec3(&b, p);
            } else {
                copy_vec3(&b, &FOLLOW_POINT(actor));
            }
            sub_vec3_each(&d, &a, &b);
            r = vu0_sqrt(d.x * d.x + d.z * d.z);
            ang = atan2f(d.z, d.x);
            ang = ang + moved.x / r;
            dist = r - moved.z;
            d.y = d.y + moved.y;
            actor->flags2 &= ~ACTOR2_CIRCLE;
            idx = (int)(ang * 2048.0f / 6.2831855f) & TURN_MASK;
            d.x = dist * cos_table[idx];
            d.z = dist * sin_table[idx];
            add_vec3_each(&np, &b, &d);
            sub_vec3_each(&v, &np, &a);
            copy_vec3(&actor->velocity, &v);
        } else if (actor->flags2 & ACTOR2_MOVE_LEN) {
            float len;

            {
                RwV3d *t = &a;

                copy_vec3(t, &moved);
                len = vu0_length(t);
            }
            actor->flags2 &= ~ACTOR2_MOVE_LEN;
            scale_vec3_each(&actor->velocity, &actor->velocity, len);
        } else {
            RwV3d sum2, sum1, px, py, pz;
            RwMatrix *m = actor->attach
                ? (RwMatrix *)path_point_position(actor->attach)
                : (RwMatrix *)&actor->right;

            times_vec3(&px, &m->right, moved.x);
            times_vec3(&py, &m->up, moved.y);
            add_vec3_each(&sum1, &px, &py);
            times_vec3(&pz, &m->at, moved.z);
            add_vec3_each(&sum2, &sum1, &pz);
            copy_vec3(&a, &sum2);
            if (actor->flags2 & ACTOR2_ADD_MOVE) {
                actor->flags2 &= ~ACTOR2_ADD_MOVE;
                add_vec3_each(&actor->velocity, &actor->velocity, &a);
            } else {
                copy_vec3(&actor->velocity, &a);
            }
        }
    } else if (report & 2) {
        if (!(actor->flags2 & ACTOR2_ADD_MOVE))
            v3_zero(&actor->velocity);
    }
    if (report & 4)
        actor->flags &= ~ACTOR_CLIP_ONCE;
    anim = actor->anim;
    if (anim->playing != 0 && anim->record->track != 0)
        actor_clip_events(actor, 0);
    anim = actor->anim;
    if (anim->upper_playing != 0 && ((ClipRecord *)anim->upper_record)->track != 0)
        actor_clip_events(actor, 1);
}
