/* actor_turn_toward_point 0x198fe8: UNCHECKED (match_check.py: NO MATCH, 80 words differ, ours 130 words, original
 * 131; the answer is read into v1 where the original uses v0, and the target point's x and y swap $f0 and $f1 (one
 * word shorter); 2026-11-20: was a forced match, its register pin and empty asm dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the VU0 normalize is inlined with the offset computed inside it (block
 * filled through a laundered pointer), the three left values are negated in place with the y store shared by both
 * arms, the answer read goes through a v0 pin, and the clip work sits inside if (ans) so the shared return 0 stays
 * at the tail.
 * Turns the actor toward a point (at the actor's own height) at its stats' turn rate; 1 when the turn reaches it.
 * Otherwise, if message 0x6e (the "may play turn clips" query, inferred; the generic answer is 1) is answered
 * non-zero, plays the left (0x11) or right (0x12) turn-in-place clip by the side the point is on (the dot of the
 * negated right axis with the direction), and returns 0. */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"

/* dir = the unit vector of to - pos on VU0, as camera_vu0_normalize does, but taking the offset itself: it fills
 * the 16-byte block through a pointer register (the empty asm hides that it is the block's address, so two of the
 * words are stored off that register as in the original) and leaves its fourth word unwritten (as the original
 * does). */
static __inline__ void turn_direction(RwV3d *dir, RwV3d *to, RwV3d *pos)
{
    float t[4] __attribute__((aligned(16)));
    float *pa;
    float dx, dy, dz;

    pa = t;
    dx = to->x - pos->x; dy = to->y - pos->y; dz = to->z - pos->z;
    dir->z = dz;
    dir->x = dx;
    dir->y = dy;
    t[0] = dir->x;
    pa[1] = dir->y;
    pa[2] = dir->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%2)\n\t"
        : "=m"(*(Vec4f *)t) : "0"(*(Vec4f *)t), "r"(pa));
    dir->x = t[0]; dir->y = pa[1]; dir->z = pa[2];
}

int actor_turn_toward_point(Actor *actor, RwV3d *point, int a2)
{
    RwV3d to, dir;
    RwV3d *pos, *pos0, *axis;
    RwV3d *tp;      /* the original keeps &to in s0, shared with a2's register; passing &to changes that */
    int answer, clip;
    int ans;
    float ty;
    float tz;
    float tx;
    RwV3d *pt;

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
    actor_send_message(actor, 0, MSG_CAN_TURN, (int)&answer, 0);
    ans = answer;
    if (ans) {
        tp = &to;
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        turn_direction(&dir, tp, pos);
        {
            RwV3d left;
            float nz;
            float nx;
            float ny;
            float ex;
            float ez;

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
    }
    return 0;
}
