/* bolt_instance_setup 0x185628: instance callback for bolts: for each of the node's bolt count, from the draw list on, writes the bolt's core and edge colours (alpha scaled by the life left), start and end points, random value, jitter, shape, step base and scaled half width into the pipeline's arrays; a bolt at the end of the list is repeated for any further entries; the draw list is left at the last bolt used; returns 1 (verified). */
#include "bolt.h"

int bolt_instance_setup(BoltNode *node, BoltInstanceBuffers *buffers)
{
    BoltDrawObject *object = node->object;
    Bolt *bolt = bolt_pool.draw_list;
    unsigned int i;

    for (i = 0; i < object->count; i++) {
        float left = 1.0f - bolt->age / bolt->life;

        buffers->core_colour[i][0] = bolt->core_colour.rgba[0];
        buffers->core_colour[i][1] = bolt->core_colour.rgba[1];
        buffers->core_colour[i][2] = bolt->core_colour.rgba[2];
        buffers->core_colour[i][3] = (int)((float)bolt->core_colour.rgba[3] * left);
        buffers->edge_colour[i][0] = bolt->edge_colour.rgba[0];
        buffers->edge_colour[i][1] = bolt->edge_colour.rgba[1];
        buffers->edge_colour[i][2] = bolt->edge_colour.rgba[2];
        buffers->edge_colour[i][3] = (int)((float)bolt->edge_colour.rgba[3] * left);
        buffers->start[i][0] = bolt->start.x;
        *(int *)&buffers->start[i][3] = (bolt->next == 0);
        buffers->start[i][1] = bolt->start.y;
        buffers->start[i][2] = bolt->start.z;
        buffers->end[i][0] = bolt->end.x;
        buffers->end[i][1] = bolt->end.y;
        buffers->end[i][2] = bolt->end.z;
        buffers->end[i][3] = bolt->random;
        buffers->params[i][0] = bolt->jitter;
        buffers->params[i][1] = bolt->shape;
        buffers->params[i][2] = bolt->step_base;
        buffers->params[i][3] = bolt->half_width * left;
        if (bolt->next != 0)
            bolt = bolt->next;
    }
    bolt_pool.draw_list = bolt;
    return 1;
}
