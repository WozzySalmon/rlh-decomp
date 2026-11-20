/* world_section_at_fn 0x1e9188: UNCHECKED (match_check.py: NO MATCH, 41 words differ, ours 145 words, original
 * 145; the saved registers swap (s0 and s1, s3 and s4) without the pin and the extra uses that raised the loop
 * index's priority; the volatile casts, which went too, held some loads and stores in the original's order;
 * 2026-11-20: was a forced match, its register pin, eight empty asms and a volatile cast dropped by the owner's
 * rule of 2026-11-19). The forced match's notes: lead: the collision_world load read through a volatile
 * pointer,
 * after the nudge asms, so the delay-slot filler leaves it in place (from r1218's 2-word file).
 * The world section holding a point (second argument unused): every loaded,
 * unswapped section whose box holds the point and whose world a line 100 below it meets is a candidate; one
 * candidate is the answer, several are told apart by collision_line_test (nearest wins, a section needed or drawn
 * this frame beating one that is not); -1 when none. */
#include "world.h"
#include "collision.h"
#include "renderware.h"

OWN(0x410950, void *collision_world);

int world_section_at_fn(RwV3d *point, int hint)
{
    RwV3d end, p;
    int found[30];
    int i;
    int best = -1;
    int flagged;
    unsigned int count = 0;
    float best_dist, dist;
    void *saved;

    end.x = 0.0f;
    end.z = end.x;
    end.x = point->x - end.x;
    end.y = point->y - 100.0f;
    end.z = point->z - end.z;
    p.x = point->x;
    p.y = point->y;
    p.z = point->z;
    for (i = 0; i < WORLD_SECTIONS; i++) {
        if (world_sections[i].world == 0)
            continue;
        if (world_sections[i].flags & SECTION_SWAPPED)
            continue;
        if (RwBBoxContainsPoint(&world_sections[i].box_min, &p) == 0)
            continue;
        if (collision_line_hits_world(world_sections[i].world, &p, &end) == 0)
            continue;
        found[count++] = i;
    }
    if (count == 1) {
        best = found[0];
        goto done;
    }
    if (count < 2)
        goto done;
    saved = *(void **)&collision_world; /* the original never puts this load in a delay slot */
    best_dist = 1000.0f;
    count--;
    if (count == 0xffffffff)
        goto restore;
    do {
        flagged = 0;
    } while (0);
next:
    collision_world = world_sections[found[count]].world;
    if (collision_line_test(&p, &end, 0, &dist) == 0)
        goto skip;
    if (world_sections[found[count]].flags & (SECTION_NEEDED | SECTION_DRAWN)) {
        if (dist < best_dist || !flagged) {
            best = found[count];
            best_dist = dist;
            flagged = 1;
        }
    } else if (dist < best_dist && !flagged) {
        best = found[count];
        best_dist = dist;
    }
skip:
    count--;
    if (count != 0xffffffff)
        goto next;
restore:
    collision_world = saved;
done:
    return best;
}
