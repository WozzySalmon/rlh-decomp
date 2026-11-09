/* platform_setup 0x1cd7e0: UNCHECKED (match_check.py: NO MATCH, 123 words differ, ours 151 words, original 153; same structure, different register assignment, and the original copies the two vectors through stack temporaries the compiler here partly folds). first-update setup of a platform. It walks the platform's chain of stops (first_stop, then each stop's next_link), claiming each stop for itself (the stop's platform field, +0x34); a lift (no turntable) stops at the first stop already claimed by another platform and picks the unclaimed stop nearest its own position (distance taken on VU0; starts from 9999.9 as the bound), and moves its body there; a turntable takes the first stop's position. The nearest stop becomes current_stop (previous_stop and target_stop cleared) and is sent message 22; with none it prints "Unable to find summoner for platform" (verified from the words; the world section, actor +0x16c, is read after the walk and put back after the move unless it was -1, inferred). */
#include "platform.h"
#include "path.h"
#include "player.h"
#include "attach.h"
#include "system.h"

static __inline__ float vu0_distance_values(RwV3d *a, RwV3d *b)
{
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    float r;

    va[0] = a->x; va[1] = a->y; va[2] = a->z;
    vb[0] = b->x; vb[1] = b->y; vb[2] = b->z;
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
        : "=f"(r) : "r"(va), "r"(vb), "m"(*va), "m"(*vb) : "$2");
    return r;
}

void platform_setup(Actor *actor)
{
    PlatformData *d = PLATFORM(actor);
    RwV3d best, pos, stop_pos, ta, tb;
    RwV3d *p;
    PlatformSummonerData *sd;
    Actor *stop;
    Actor *nearest;
    float best_distance = 9999.9f;
    float distance;
    int index;
    int section;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    best.x = p->x;
    best.y = p->y;
    best.z = p->z;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    nearest = 0;
    index = d->first_stop;
    if (!d->turntable) {
        while (index != -1) {
            stop = actor_by_decl_index(index);
            sd = PLATFORM_SUMMONER(stop);
            if (sd->platform)
                break;
            platform_stop_point(stop, &stop_pos);
            ta.x = pos.x; ta.y = pos.y; ta.z = pos.z;
            tb.x = stop_pos.x; tb.y = stop_pos.y; tb.z = stop_pos.z;
            distance = vu0_distance_values(&ta, &tb);
            if (distance < best_distance) {
                best_distance = distance;
                nearest = stop;
                best.x = stop_pos.x;
                best.y = stop_pos.y;
                best.z = stop_pos.z;
            }
            index = sd->next_link;
            sd->platform = actor;
        }
    } else if (index != -1) {
        nearest = actor_by_decl_index(index);
        platform_stop_point(nearest, &best);
        while (index != -1) {
            stop = actor_by_decl_index(index);
            sd = PLATFORM_SUMMONER(stop);
            if (sd->platform)
                break;
            index = sd->next_link;
            sd->platform = actor;
        }
    }
    section = ACTOR_SECTION(actor);
    actor_set_body_position(actor, &best);
    if (section != -1)
        ACTOR_SECTION(actor) = section;
    d->previous_stop = 0;
    d->current_stop = nearest;
    d->target_stop = 0;
    if (nearest)
        actor_send_message(nearest, actor, 22, 0, 0);
    else
        debug_printf("Unable to find summoner for platform\n");
}
