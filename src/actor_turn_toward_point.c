/* actor_turn_toward_point 0x198fe8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the VU0
 * normalize is inlined with the offset computed inside it (block filled through a laundered pointer), the three
 * left values are negated in float registers pinned in place with the y store shared by both arms, the three
 * offsets are loaded into pinned float registers, and the answer read goes through a v0 pin with a goto to the
 * shared return 0).
 * Turns the actor toward a point (at the actor's own height) at its stats' turn rate; 1 when the turn reaches it.
 * Otherwise, if message 0x6e (the "may play turn clips" query, inferred; the generic answer is 1) is answered
 * non-zero, plays the left (0x11) or right (0x12) turn-in-place clip by the side the point is on (the dot of the
 * negated right axis with the direction), and returns 0. */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"

#define MSG_ASK_TURN_CLIPS 0x6e

/* dir = the unit vector of to - pos on VU0, as camera_vu0_normalize does, but taking the offset itself, filling the 16-byte block through a pointer register (the empty asm hides that it is the block's address, so two of the words are stored off that register as in the original) and leaving its fourth word unwritten (as the original does). */
static __inline__ void turn_direction(RwV3d *dir, RwV3d *to, RwV3d *pos)
{
    float t[4] __attribute__((aligned(16)));
    float *pa;
    float dx, dy, dz;

    __asm__("" : "=r"(pa) : "0"(t)); /* nudge: GCC must not fold the block's address; the original fills it through a pointer register */
    dx = to->x - pos->x; dy = to->y - pos->y; dz = to->z - pos->z;
    dir->z = dz;
    dir->x = dx;
    dir->y = dy;
    t[0] = dir->x;
    pa[1] = dir->y;
    pa[2] = dir->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%1)\n\t"
        : "+m"(t) : "r"(pa));
    dir->x = t[0]; dir->y = pa[1]; dir->z = pa[2];
}

int actor_turn_toward_point(Actor *actor, RwV3d *point, int a2)
{
    RwV3d to, dir;
    RwV3d *pos, *pos0, *axis;
    register RwV3d *tp asm("$16"); /* nudge: the original keeps &to in s0, shared with a2's register */
    int answer, clip;
    register int ans asm("$2"); /* nudge: the original reads the answer into v0 */
    register float ty asm("$f1"); /* nudge: the original loads y into f1, z into f2 and x into f0 (no call between the loads and the stores) */
    register float tz asm("$f2");
    register float tx asm("$f0");
    register RwV3d *pt asm("$18"); /* nudge: the original keeps the point in s2 */

    pt = point;
    pos0 = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    ty = pos0->y;
    tx = pt->x;
    tz = pt->z;
    to.y = ty;
    to.x = tx;
    to.z = tz;
    if (actor_turn_at_rate(actor, &to, a2, ((Npc *)actor)->stats->turn_rate))
        return 1;
    actor_send_message(actor, 0, MSG_ASK_TURN_CLIPS, (int)&answer, 0);
    ans = answer;
    if (!ans)
        goto done;
    tp = &to;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    turn_direction(&dir, tp, pos);
    {
        RwV3d left;
        register float nz asm("$f0"); /* nudge: the original negates each in place: z in f0, x in f1, y in f2 */
        register float nx asm("$f1");
        register float ny asm("$f2");
        register float ex asm("$f0"); /* nudge: the else arm has x in f0, z in f1 */
        register float ez asm("$f1");

        if (actor->attach) {
            axis = path_point_position(actor->attach);
            nx = -axis->x;
            ny = -axis->y;
            nz = -axis->z;
            left.z = nz;
            left.x = nx;
            left.y = ny;
        } else {
            axis = &actor->right;
            ex = -actor->right.x;
            ny = -axis->y;
            ez = -axis->z;
            left.x = ex;
            left.z = ez;
            left.y = ny;
        }
        clip = (0.0f <= left.x * dir.x + left.y * dir.y + left.z * dir.z) ? 17 : 18;
    }
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 1);
done:
    return 0;
}
