/* fx_bsp_draw_back_to_front 0x18a1a8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * draw's next-level record sits in a later block (so its slot is at sp+16, after the 8-byte list/swap slot), the
 * plane test is computed into a float before the two stores to next, and an empty asm in each arm that reads the
 * normal's y makes GCC give y $f6 and the plane offset $f5).
 * Draws a translucent BSP tree's triangles and its depth-sorted particles
 * back to front from the eye at draw->eye: splits the pair range [first, end) on each node's plane into the pairs
 * behind it (kept at the front) and in front (swapped to the back), draws the far side first, then queues the
 * node's own polygons (fx_im3d_queue_triangle_list) and draws the near side; at an empty node it flushes the
 * immediate queue, sorts the range by depth and draws its particles. Returns nothing (inferred from the words;
 * roles from the port's note and translucent_draw_section's call). */
#include "bsp.h"
#include "effect.h"

void fx_bsp_draw_back_to_front(BspNode *node, BspDraw *draw)
{
    int last, i;

    if (node == 0) {
        if (draw->first < draw->end) {
            DepthEntry *list[4];

            fx_im3d_flush();
            fx_sort_pairs_by_key_desc(&draw->pairs[draw->first], draw->end - draw->first);
            list[0] = draw->pairs;
            list[1] = (DepthEntry *)(draw->end - draw->first);
            effects_draw_particles(list, draw->first, draw->end - draw->first);
        }
        return;
    }
    last = draw->end;
    i = draw->first;
    while (i < last) {
        Particle *particle = draw->pairs[i].particle;
        float dist = node->plane_normal.x * particle->view_position[0]
                   + node->plane_normal.y * particle->view_position[1]
                   + node->plane_normal.z * particle->view_position[2] - node->plane_d;

        if (0 < dist) {
            DepthEntry tmp = draw->pairs[i];

            draw->pairs[i] = draw->pairs[--last];
            draw->pairs[last] = tmp;
        } else {
            i++;
        }
    }
    {
    BspDraw next;
    RwV3d *eye = draw->eye;
    float side;

    side = node->plane_normal.x * eye->x + node->plane_normal.y * eye->y
        + node->plane_normal.z * eye->z - node->plane_d;
    next.eye = eye;
    next.pairs = draw->pairs;
    if (side < 0) {
        /* nudge: an empty asm that reads the normal's y, so GCC ranks it after the plane offset when it picks float registers (the original has d in $f5, y in $f6) */
        asm("" : : "f"(node->plane_normal.y));
        next.end = draw->end;
        next.first = last;
        fx_bsp_draw_back_to_front(node->next, &next);
        fx_im3d_queue_triangle_list(node->polygon);
        next.first = draw->first;
        next.end = last;
        fx_bsp_draw_back_to_front(node->front, &next);
    } else {
        /* nudge: an empty asm that reads the normal's y, so GCC ranks it after the plane offset when it picks float registers (the original has d in $f5, y in $f6) */
        asm("" : : "f"(node->plane_normal.y));
        next.first = draw->first;
        next.end = last;
        fx_bsp_draw_back_to_front(node->front, &next);
        fx_im3d_queue_triangle_list(node->polygon);
        next.first = last;
        next.end = draw->end;
        fx_bsp_draw_back_to_front(node->next, &next);
    }
    }
}
