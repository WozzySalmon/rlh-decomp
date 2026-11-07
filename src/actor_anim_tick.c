/* actor_anim_tick 0x191b90: runs the actor's animation one update
 * (anim_update) and turns the root motion it reports into the actor's
 * velocity (+0xf0): scaled by the actor's speed (+0x50); with flags2
 * 0x40000000 (a circling move around the follow target or point at +0x280)
 * as the new offset round that point; with 0x400000 as a length multiplying
 * the velocity; else rotated by the actor's matrix (its attachment's, if
 * attached) and, with flags2 0x800000, added to the velocity instead of
 * replacing it. Then plays the lower and upper clips' sound events. */
#include "actor.h"
#include "actor_update.h"
#include "maths.h"

void anim_update(AnimState *anim, RwV3d *moved, unsigned char *report);   /* 0x1c0ad8 */
void actor_clip_events(Actor *actor, int upper);   /* 0x191b58 */
float atan2f(float y, float x);   /* libm 0x282820 */

#define FOLLOW_TARGET(a) ACTOR_FIELD(a, Actor *, 0x27c)   /* the actor it follows / circles (inferred from its use here) */
#define FOLLOW_POINT(a)  ACTOR_FIELD(a, RwV3d, 0x280)     /* the point it circles when no target (inferred) */
#define ACTOR2_CIRCLE    0x40000000   /* root motion is a move round the follow point (inferred) */
#define ACTOR2_MOVE_LEN  0x00400000   /* root motion is a length that scales the velocity (inferred) */
#define ACTOR2_ADD_MOVE  0x00800000   /* add the root motion to the velocity instead of setting it (verified use) */

/* length on VU0 (vmul, vaddy, vaddz, vsqrt) (verified) */
static float vu0_length(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %1\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r), "+m"(t) : : "$8");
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
        float speed = actor->speed;

        if (speed != 0.0f) {
            moved.x = moved.x * speed;
            moved.y = moved.y * speed;
            moved.z = moved.z * speed;
        }
        if (actor->flags2 & ACTOR2_CIRCLE) {
            RwV3d a, b, *p;
            float dx, dy, dz, r, ang, dist, cx, sz;
            int idx;

            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            a.x = p->x; a.y = p->y; a.z = p->z;
            if (FOLLOW_TARGET(actor) != 0) {
                Actor *t = FOLLOW_TARGET(actor);

                p = t->attach ? actor_target_position(t->attach) : &t->pos;
                b.x = p->x; b.y = p->y; b.z = p->z;
            } else {
                b = FOLLOW_POINT(actor);
            }
            dx = a.x - b.x;
            dz = a.z - b.z;
            dy = a.y - b.y;
            r = vu0_sqrt(dx * dx + dz * dz);
            ang = atan2f(dz, dx);
            ang = ang + moved.x / r;
            dist = r - moved.z;
            dy = dy + moved.y;
            actor->flags2 &= ~ACTOR2_CIRCLE;
            idx = (int)(ang * 2048.0f / 6.2831855f) & TURN_MASK;
            cx = dist * cos_table[idx];
            sz = dist * sin_table[idx];
            actor->velocity.x = (b.x + cx) - a.x;
            actor->velocity.y = (b.y + dy) - a.y;
            actor->velocity.z = (b.z + sz) - a.z;
        } else if (actor->flags2 & ACTOR2_MOVE_LEN) {
            float len = vu0_length(&moved);

            actor->flags2 &= ~ACTOR2_MOVE_LEN;
            actor->velocity.x = actor->velocity.x * len;
            actor->velocity.y = actor->velocity.y * len;
            actor->velocity.z = actor->velocity.z * len;
        } else {
            RwMatrix *m = actor->attach ? (RwMatrix *)path_point_position(actor->attach) : (RwMatrix *)&actor->right;
            float x, y, z;

            x = (moved.x * m->right.x + moved.y * m->up.x) + moved.z * m->at.x;
            y = (moved.x * m->right.y + moved.y * m->up.y) + moved.z * m->at.y;
            z = (moved.x * m->right.z + moved.y * m->up.z) + moved.z * m->at.z;
            if (actor->flags2 & ACTOR2_ADD_MOVE) {
                actor->flags2 &= ~ACTOR2_ADD_MOVE;
                actor->velocity.x = actor->velocity.x + x;
                actor->velocity.y = actor->velocity.y + y;
                actor->velocity.z = actor->velocity.z + z;
            } else {
                actor->velocity.x = x;
                actor->velocity.y = y;
                actor->velocity.z = z;
            }
        }
    } else if (report & 2) {
        if (!(actor->flags2 & ACTOR2_ADD_MOVE)) {
            actor->velocity.x = 0.0f;
            actor->velocity.z = 0.0f;
            actor->velocity.y = 0.0f;
        }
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
