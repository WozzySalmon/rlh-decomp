/* bolt_instance_setup 0x185628: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the three float
 * rows are written one value after another through a stepping pointer, as particle_upload writes its own).
 * Instance callback for bolts: for each of the node's bolt count, from the draw list on, writes the bolt's core and edge
 * colours (alpha scaled by the life left), start and end points, random value, jitter, shape, step base and scaled half
 * width into the pipeline's arrays; a bolt at the end of the list is repeated for any further entries; the draw list is
 * left at the last bolt used; returns 1 (verified). */
#include "bolt.h"

int bolt_instance_setup(BoltNode *node, BoltInstanceBuffers *buffers)
{
    BoltDrawObject *object;
    Bolt *bolt;
    RwRGBA *core;
    RwRGBA *edge;
    float *start;
    float *end;
    float *params;
    unsigned int i;

    object = node->object;
    core = buffers->core_colour;
    edge = buffers->edge_colour;
    start = buffers->start;
    end = buffers->end;
    params = buffers->params;
    bolt = bolt_pool.draw_list;

    for (i = 0; i < object->count; i++) {
        float left = 1.0f - bolt->age / bolt->life;

        core->red = bolt->core_colour.rgba[0];
        core->green = bolt->core_colour.rgba[1];
        core->blue = bolt->core_colour.rgba[2];
        core->alpha = (int)((float)bolt->core_colour.rgba[3] * left);
        core++;
        edge->red = bolt->edge_colour.rgba[0];
        edge->green = bolt->edge_colour.rgba[1];
        edge->blue = bolt->edge_colour.rgba[2];
        edge->alpha = (int)((float)bolt->edge_colour.rgba[3] * left);
        edge++;
        *start++ = bolt->start.x;
        *start++ = bolt->start.y;
        *start++ = bolt->start.z;
        {   /* the fourth word is a whole number: 1 on the list's last bolt */
            int *last = (int *)start++;

            *last = bolt->next == 0;
        }
        *end++ = bolt->end.x;
        *end++ = bolt->end.y;
        *end++ = bolt->end.z;
        *end++ = bolt->random;
        *params++ = bolt->jitter;
        *params++ = bolt->shape;
        *params++ = bolt->step_base;
        *params++ = bolt->half_width * left;
        if (bolt->next != 0)
            bolt = bolt->next;
    }
    bolt_pool.draw_list = bolt;
    return 1;
}
