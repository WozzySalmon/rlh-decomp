/* world_section_at_fn 0x1e9188: the world section holding a point (second argument unused): every loaded, unswapped section whose box holds the point and whose world a line 100 below it meets is a candidate; one candidate is the answer, several are told apart by collision_line_test (nearest wins, a section needed or drawn this frame beating one that is not); -1 when none. */
#include "world.h"
#include "collision.h"

int collision_line_test(RwV3d *from, RwV3d *to, RwV3d *out, float *fraction);   /* 0x1a37d0 */
int RwBBoxContainsPoint(void *box, RwV3d *point) AT(0x23fb68);

int world_section_at_fn(RwV3d *point, int hint)
{
    RwV3d end, p;
    int found[30];
    int count = 0, i, best = -1, flagged = 0;
    float best_dist, dist;
    void *saved;

    end.x = point->x;
    end.y = point->y - 100.0f;
    end.z = point->z;
    p = *point;
    for (i = 0; i < WORLD_SECTIONS; i++) {
        WorldSection *section = &world_sections[i];

        if (section->world == 0)
            continue;
        if (section->flags & SECTION_SWAPPED)
            continue;
        if (RwBBoxContainsPoint(&section->box_min, &p) == 0)
            continue;
        if (collision_line_hits_world(section->world, &p, &end) == 0)
            continue;
        found[count++] = i;
    }
    if (count == 1)
        return found[0];
    if (count < 2)
        return -1;
    saved = collision_world;
    best_dist = 1000.0f;
    for (i = count - 1; i != -1; i--) {
        collision_world = world_sections[found[i]].world;
        if (collision_line_test(&p, &end, 0, &dist) == 0)
            continue;
        if (world_sections[found[i]].flags & (SECTION_NEEDED | SECTION_DRAWN)) {
            if (dist < best_dist || !flagged) {
                best = found[i];
                best_dist = dist;
                flagged = 1;
            }
        } else if (dist < best_dist && !flagged) {
            best = found[i];
            best_dist = dist;
        }
    }
    collision_world = saved;
    return best;
}
