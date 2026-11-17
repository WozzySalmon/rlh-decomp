/* bolt_instance_setup 0x185628: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since a $13 pin
 * and an empty tied asm on the params load put the two prologue loads in the original order, and an empty tied asm
 * on the start-pointer copy with left as an extra input moves the four induction steps into the original slots).
   Instance callback for bolts: for each of the node's bolt count, from the draw list on, writes the bolt's core and edge colours (alpha scaled by the life left), start and end points, random value, jitter, shape, step base and scaled half width into the pipeline's arrays; a bolt at the end of the list is repeated for any further entries; the draw list is left at the last bolt used; returns 1 (verified). */
#include "bolt.h"

int bolt_instance_setup(BoltNode *node, BoltInstanceBuffers *buffers)
{
    BoltDrawObject *object;
    Bolt *bolt;
    unsigned char (*core)[4];
    unsigned char (*edge)[4];
    float (*start)[4];
    float (*end)[4];
    /* nudge: the loop keeps the params row base in $13. */
    register float (*params)[4] asm("$13");
    /* nudge: the original keeps the loop counter in $25. */
    register unsigned int i asm("$25") = 0;

    object = node->object;
    bolt = bolt_pool.draw_list;
    core = buffers->core_colour;
    edge = buffers->edge_colour;
    start = buffers->start;
    end = buffers->end;
    params = buffers->params;
    /* nudge: raise the params load priority over the draw-list load. */
    asm("" : "=r"(params) : "0"(params));

    if (object->count != 0) {
        /* nudge: the original keeps one stepped base, a stepped +12 pointer and a +4 pointer re-derived from
           the stepped base for each of the three float rows, in the registers below. */
        register float *p3 asm("$10") = (float *)&(*params)[3];
        register float *p1 asm("$24") = &(*params)[1];
        register float *e3 asm("$9") = (float *)&(*end)[3];
        register float *e1 asm("$15") = &(*end)[1];
        register float *s3 asm("$5") = (float *)&(*start)[3];
        register float *s1 asm("$14") = &(*start)[1];
        float *sw;

        do {
            float left = 1.0f - bolt->age / bolt->life;

            core[0][0] = bolt->core_colour.rgba[0];
            core[0][1] = bolt->core_colour.rgba[1];
            core[0][2] = bolt->core_colour.rgba[2];
            core[0][3] = (int)((float)bolt->core_colour.rgba[3] * left);
            edge[0][0] = bolt->edge_colour.rgba[0];
            edge[0][1] = bolt->edge_colour.rgba[1];
            edge[0][2] = bolt->edge_colour.rgba[2];
            edge[0][3] = (int)((float)bolt->edge_colour.rgba[3] * left);
            s3[-3] = bolt->start.x;
            sw = s3;
            /* nudge: keep the original's copy of the start +12 pointer in $a0 for the w store. */
            /* nudge: hold the pointer copy until left exists. */
            asm("" : "=r"(sw) : "0"(sw), "f"(left));
            *(int *)sw = (bolt->next == 0);
            s1[0] = bolt->start.y;
            s1[1] = bolt->start.z;
            e3[-3] = bolt->end.x;
            e1[0] = bolt->end.y;
            e1[1] = bolt->end.z;
            e3[0] = bolt->random;
            p3[-3] = bolt->jitter;
            p1[0] = bolt->shape;
            p1[1] = bolt->step_base;
            p3[0] = bolt->half_width * left;
            core++;
            edge++;
            start++;
            end++;
            params++;
            s1 = &(*start)[1];
            e1 = &(*end)[1];
            p1 = &(*params)[1];
            s3 += 4;
            e3 += 4;
            p3 += 4;
            if (bolt->next != 0)
                bolt = bolt->next;
            i++;
            {
                /* nudge: the original's loop-back comparison lands in $v0. */
                register int more asm("$2") = (i < object->count);
                if (!more)
                    break;
            }
        } while (1);
    }
    bolt_pool.draw_list = bolt;
    return 1;
}
