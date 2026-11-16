/* bolt_instance_setup 0x185628: UNCHECKED (match_check.py: NO MATCH, 106 word(s) differ, ours 90 words, original
 * 106; the original's loop keeps a base, a +4 and a +12 pointer per 16-byte array where ours keeps one walked
 * pointer, and it holds object in s0 and the pool's page in s1; the rows below say why the C must walk the end
 * array).
   Instance callback for bolts: for each of the node's bolt count, from the draw list on, writes the bolt's core and edge colours (alpha scaled by the life left), start and end points, random value, jitter, shape, step base and scaled half width into the pipeline's arrays; a bolt at the end of the list is repeated for any further entries; the draw list is left at the last bolt used; returns 1 (verified). */
#include "bolt.h"

int bolt_instance_setup(BoltNode *node, BoltInstanceBuffers *buffers)
{
    BoltDrawObject *object = node->object;
    Bolt *bolt = bolt_pool.draw_list;
    unsigned char (*core)[4] = buffers->core_colour;
    unsigned char (*edge)[4] = buffers->edge_colour;
    float (*start)[4] = buffers->start;
    /* nudge: the original's loop walks the end array in $t3 and leaves the pointer past the last bolt
       there; the game copies that register into the bolt packet (the scratchpad words the replays found),
       so the value has to be the same. */
    register float (*end)[4] asm("$11") = buffers->end;
    float (*params)[4] = buffers->params;
    unsigned int i;

    for (i = 0; i < object->count; i++) {
        float left = 1.0f - bolt->age / bolt->life;

        core[i][0] = bolt->core_colour.rgba[0];
        core[i][1] = bolt->core_colour.rgba[1];
        core[i][2] = bolt->core_colour.rgba[2];
        core[i][3] = (int)((float)bolt->core_colour.rgba[3] * left);
        edge[i][0] = bolt->edge_colour.rgba[0];
        edge[i][1] = bolt->edge_colour.rgba[1];
        edge[i][2] = bolt->edge_colour.rgba[2];
        edge[i][3] = (int)((float)bolt->edge_colour.rgba[3] * left);
        start[i][0] = bolt->start.x;
        *(int *)&start[i][3] = (bolt->next == 0);
        start[i][1] = bolt->start.y;
        start[i][2] = bolt->start.z;
        (*end)[0] = bolt->end.x;
        (*end)[1] = bolt->end.y;
        (*end)[2] = bolt->end.z;
        (*end)[3] = bolt->random;
        end++;
        params[i][0] = bolt->jitter;
        params[i][1] = bolt->shape;
        params[i][2] = bolt->step_base;
        params[i][3] = bolt->half_width * left;
        if (bolt->next != 0)
            bolt = bolt->next;
    }
    bolt_pool.draw_list = bolt;
    return 1;
}
