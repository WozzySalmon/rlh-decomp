/* platform_setup 0x1cd7e0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the two VU0 points share one 8-float buffer (one base register, offsets 4 to 24), each loop declares its own sd, and the platform data and nearest stop are pinned to s4/s5).
 * first-update setup of a platform. It walks the platform's chain of stops (first_stop, then each stop's
 * next_link), claiming each stop for itself (the stop's platform field, +0x34); a lift (no turntable) stops at the
 * first stop already claimed by another platform and picks the unclaimed stop nearest its own position (distance
 * taken on VU0; starts from 9999.9 as the bound), and moves its body there; a turntable takes the first stop's
 * position. The nearest stop becomes current_stop (previous_stop and target_stop cleared) and is sent message 22;
 * with none it prints "Unable to find summoner for platform" (verified from the words; the actor's world section,
 * d->section = actor +0x16c, is read after the walk and put back after the move unless it was -1, inferred). The
 * distance block keeps both of its points in one 8-float buffer, the VU0 quadwords v[0] and v[4]: the original
 * reaches five of the six stores off that buffer's base register (4(s1), 8(s1), 16(s1), 20(s1), 24(s1)) and only
 * the first from the frame (80(sp)), which one array with constant indices gives and two arrays do not (they
 * address the second vector off its own base). Each loop declares its own sd: as one function-level variable its
 * references outrank the buffer's base and the whole saved-register map shifts by one. The distance block's asm is
 * just the VU0 distance (lqc2, vsub/vmul/vaddy/vaddz, vsqrt, cfc2, mtc1). */
#include "platform.h"
#include "path.h"
#include "player.h"
#include "attach.h"
#include "system.h"

void platform_setup(Actor *actor)
{
    register PlatformData *d asm("$20") = PLATFORM(actor);    /* nudge: the original keeps it in s4 */
    RwV3d best, pos, stop_pos, ta, tb;
    RwV3d *p;
    Actor *stop;
    register Actor *nearest asm("$21");    /* nudge: the original keeps it in s5 */
    float best_distance = 9999.9f;
    float distance;
    int index;
    int section;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    best.x = p->x;
    best.y = p->y;
    best.z = p->z;
    pos.x = best.x;
    pos.y = best.y;
    pos.z = best.z;
    nearest = 0;
    index = d->first_stop;
    if (!d->turntable) {
        while (index != -1) {
            PlatformSummonerData *sd;
            stop = actor_by_decl_index(index);
            sd = PLATFORM_SUMMONER(stop);
            if (sd->platform)
                break;
            platform_stop_point(stop, &stop_pos);
            ta.x = pos.x; ta.y = pos.y; ta.z = pos.z;
            tb.x = stop_pos.x; tb.y = stop_pos.y; tb.z = stop_pos.z;
            {
                float v[8] __attribute__((aligned(16)));
                float *pa = v;
                float r;
                pa[0] = ta.x; pa[1] = ta.y; pa[2] = ta.z; pa[4] = tb.x; pa[5] = tb.y; pa[6] = tb.z;
                __asm__ __volatile__(
                    "lqc2 $vf4, 0(%1)\n\t"
                    "lqc2 $vf5, 0(%2)\n\t"
                    "vsub.xyz $vf5, $vf5, $vf4\n\t"
                    "vmul.xyz $vf4, $vf5, $vf5\n\t"
                    "vaddy.x $vf4, $vf4, $vf4\n\t"
                    "vaddz.x $vf4, $vf4, $vf4\n\t"
                    "vsqrt Q, $vf4x\n\t"
                    "vwaitq\n\t"
                    "cfc2 $2, $vi22\n\t"
                    "mtc1 $2, %0"
                    : "=f"(r) : "r"(v), "r"(v + 4), "m"(*v), "m"(v[4]) : "$2");
                distance = r;
            }
            if (distance < best_distance) {
                best_distance = distance;
                nearest = stop;
                best.x = stop_pos.x;
                best.y = stop_pos.y;
                best.z = stop_pos.z;
            }
            sd->platform = actor;
            index = sd->next_link;
        }
    } else if (index != -1) {
        nearest = actor_by_decl_index(index);
        platform_stop_point(nearest, &best);
        while (index != -1) {
            PlatformSummonerData *sd;
            stop = actor_by_decl_index(index);
            sd = PLATFORM_SUMMONER(stop);
            if (sd->platform)
                break;
            sd->platform = actor;
            index = sd->next_link;
        }
    }
    section = d->section;
    actor_set_body_position(actor, &best);
    if (section != -1)
        d->section = section;
    d->current_stop = nearest;
    d->target_stop = 0;
    d->previous_stop = 0;
    if (nearest)
        actor_send_message(nearest, actor, 22, 0, 0);
    else
        debug_printf("Unable to find summoner for platform\n");
}
