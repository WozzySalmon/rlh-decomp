/* spline_step_to_crossing 0x1d7488: walks the walker along its spline, in steps that shrink to a tenth (and turn round) each time the distance to the target passes the radius, until the step is under 0.001 (or a thousand rounds, or six rounds ending within 0.001 of where they began). Sets `reached` when the walker is inside the radius. Written from the disassembly; roles inferred. */
#include "spline.h"
#include "system.h"

/* The part of the walker spline_advance reads and writes (verified: the
 * original copies exactly these fields into a stack walker). */
static void copy_walker(SplineWalker *to, SplineWalker *from)
{
    to->spline = from->spline;
    to->control[0].pos = from->control[0].pos;
    to->control[1].pos = from->control[1].pos;
    to->control[2].pos = from->control[2].pos;
    to->control[3].pos = from->control[3].pos;
    to->t = from->t;
    to->segment = from->segment;
    to->segments = from->segments;
    to->looped = from->looped;
}

static float distance_squared(RwV3d *p, RwV3d *q)
{
    RwV3d d;

    d.x = p->x - q->x;
    d.y = p->y - q->y;
    d.z = p->z - q->z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

void spline_step_to_crossing(SplineWalker *w)
{
    SplineWalker trial;
    RwV3d p;
    float dist2, over, next, next_over, step, param;
    int rounds = 0, close = 0;

    spline_walker_point(w, &p);
    dist2 = distance_squared(&p, &w->target);
    over = dist2 - w->radius2;          /* negative: inside the radius */
    if (over <= 0.0f)
        w->reached = 1;
    copy_walker(&trial, w);
    spline_advance(&trial, 0.001f);
    spline_walker_point(&trial, &p);
    next = distance_squared(&p, &w->target);
    if (over < 0.0f)
        step = (dist2 < next) ? 0.01f : -0.01f;
    else
        step = (dist2 < next) ? -0.01f : 0.01f;

    do {
        double length;
        int accept = 0;

        param = w->t + (float)w->segment;
        copy_walker(&trial, w);
        spline_advance(&trial, step);
        spline_walker_point(&trial, &p);
        next = distance_squared(&p, &w->target);
        next_over = next - w->radius2;
        if (next_over * over <= 0.0f) {         /* crossed the radius */
            step = step * 0.1f;
        } else if (next_over < 0.0f) {          /* inside, as before */
            w->reached = 1;
            if (next < dist2)
                step = step * -0.1f;
            else
                accept = 1;
        } else if (dist2 < next) {              /* outside and farther */
            accept = 1;
            step = step * -0.1f;
        } else {
            accept = 1;
        }
        if (accept) {
            over = next_over;
            dist2 = next;
            copy_walker(w, &trial);
        }
        length = step;
        if (length < 0.0)
            length = 0.0 - length;
        if (length < (double)0.001f)
            break;
        if (spline_param_gap(w, param) < 0.001f) {
            close++;
            if (close >= 6)
                rounds = 1000;
        }
        rounds++;
    } while (rounds < 1000);
}
