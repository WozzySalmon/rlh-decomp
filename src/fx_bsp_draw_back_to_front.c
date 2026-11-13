/* fx_bsp_draw_back_to_front 0x18a1a8: draws a translucent BSP tree's triangles and its depth-sorted particles
 * back to front from the eye at draw->eye: splits the pair range [first, end) on each node's plane into the pairs
 * behind it (kept at the front) and in front (swapped to the back), draws the far side first, then queues the
 * node's own polygons (fx_im3d_queue_triangle_list) and draws the near side; at an empty node it flushes the
 * immediate queue, sorts the range by depth and draws its particles. Returns nothing (inferred from the words;
 * roles from the port's note and translucent_draw_section's call). */
#include "bsp.h"
#include "effect.h"

void fx_bsp_draw_back_to_front(BspNode *node, BspDraw *draw)
{
    DepthEntry *list;
    int count, last, i;
    BspDraw next;

    if (node == 0) {
        if (draw->first < draw->end) {
            fx_im3d_flush();
            fx_sort_pairs_by_key_desc(&draw->pairs[draw->first], draw->end - draw->first);
            list = draw->pairs;
            count = draw->end - draw->first;
            effects_draw_particles(&list, draw->first, count);
        }
        return;
    }
    last = draw->end;
    for (i = draw->first; i < last; ) {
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
    if (node->plane_normal.x * draw->eye->x + node->plane_normal.y * draw->eye->y
        + node->plane_normal.z * draw->eye->z - node->plane_d < 0) {
        next.pairs = draw->pairs;
        next.eye = draw->eye;
        next.end = draw->end;
        next.first = last;
        fx_bsp_draw_back_to_front(node->next, &next);
        fx_im3d_queue_triangle_list(node->polygon);
        next.first = draw->first;
        next.end = last;
        fx_bsp_draw_back_to_front(node->front, &next);
    } else {
        next.pairs = draw->pairs;
        next.eye = draw->eye;
        next.first = draw->first;
        next.end = last;
        fx_bsp_draw_back_to_front(node->front, &next);
        fx_im3d_queue_triangle_list(node->polygon);
        next.first = last;
        next.end = draw->end;
        fx_bsp_draw_back_to_front(node->next, &next);
    }
}
