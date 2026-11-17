/* world_section_at_fn 0x1e9188: byte for byte the original's (match_check.py: MATCH, 2026-11-17, lead: the collision_world load read through a volatile pointer, after the nudge asms, so the delay-slot filler leaves it in place (from r1218's 2-word file)).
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
    register int flagged asm("$22");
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
    asm volatile("" : : "r"(flagged)); /* nudge */
        if (world_sections[i].world == 0)
            continue;
        if (world_sections[i].flags & SECTION_SWAPPED)
            continue;
        if (RwBBoxContainsPoint(&world_sections[i].box_min, &p) == 0)
            continue;
        if (collision_line_hits_world(world_sections[i].world, &p, &end) == 0)
            continue;
    asm volatile("" ::: "$17"); /* nudge */
        found[count++] = i;
    }
    if (count == 1) {
        best = found[0];
        goto done;
    }
    if (count < 2)
        goto done;
    asm volatile("" : : "r"(i)); /* nudge: ref count */
    asm volatile("" : : "r"(i)); /* nudge: ref count */
    asm volatile("" : : "r"(i)); /* nudge: ref count */
    asm volatile("" : : "r"(i)); /* nudge: ref count */
    asm volatile("" ::: "$20"); /* nudge */
    saved = *(void * volatile *)&collision_world; /* the original never puts this load in a delay slot */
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
    asm volatile("" ::: "$16"); /* nudge: reserve register */
    asm volatile("" ::: "$16"); /* nudge */
skip:
    count--;
    if (count != 0xffffffff)
        goto next;
restore:
    collision_world = saved;
done:
    return best;
}
