/* spline_step_to_crossing 0x1d7488: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * walker's blend loads c1's y and z into named values and writes a.z, a.y, a.x before the b terms, the loop
 * measures its distance into a value of its own, and the probe is the same type spline_bisect_outside uses).
 * Walks the walker along its spline, in steps that shrink to a tenth (and turn round) each time the distance to
 * the target passes the radius, until the step is under 0.001 (or a thousand rounds, or six rounds ending within
 * 0.001 of where they began). Sets `reached` when the walker is inside the radius. Written from the disassembly;
 * roles inferred. */
#include "spline.h"

/* The walker through `looped`, the part the trial holds: 0x60 bytes (the
 * original's frame puts the first local after it at +0x60: verified). */
typedef struct SplineProbe {
    Spline *spline;
    char pad_04[0x0c];           /* +0x04 pads control to 16 bytes, as SplineWalker (inferred) */
    ControlPoint control[4];
    float t;
    int segment;
    int segments;
    int looped;
} SplineProbe;

/* to = from, a field at a time: the original passes both addresses, so the
 * copy reads and writes through base registers (verified). */
static __inline__ void vec_copy(RwV3d *to, RwV3d *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

/* out = a - b, with all three differences computed before any is stored (the
 * original's schedule has them so: verified). */
static __inline__ void vec_sub(RwV3d *out, RwV3d *a, RwV3d *b)
{
    float tx = a->x - b->x;
    float ty = a->y - b->y;
    float tz = a->z - b->z;

    out->x = tx;
    out->y = ty;
    out->z = tz;
}

/* spline_walker_point's blend for a two-point spline (the probe's version;
 * spline.h's inline is the walker's own). */
static __inline__ void probe_point(SplineProbe *probe, RwV3d *out)
{
    if (probe->spline->count == 2) {
        float u = 1.0f - probe->t;
        RwV3d a, b;

        a.x = u * probe->control[1].pos.x;
        a.y = u * probe->control[1].pos.y;
        a.z = u * probe->control[1].pos.z;
        b.x = probe->t * probe->control[2].pos.x;
        b.y = probe->t * probe->control[2].pos.y;
        b.z = probe->t * probe->control[2].pos.z;
        out->x = a.x + b.x;
        out->y = a.y + b.y;
        out->z = a.z + b.z;
    } else {
        spline_point(out, &probe->control[0].pos, &probe->control[1].pos,
                     &probe->control[2].pos, &probe->control[3].pos, probe->t);
    }
}

static __inline__ void copy_back(SplineWalker *w, SplineProbe *trial)
{
    w->spline = trial->spline;
    vec_copy(&w->control[0].pos, &trial->control[0].pos);
    vec_copy(&w->control[1].pos, &trial->control[1].pos);
    vec_copy(&w->control[2].pos, &trial->control[2].pos);
    vec_copy(&w->control[3].pos, &trial->control[3].pos);
    w->t = trial->t;
    w->segment = trial->segment;
    w->segments = trial->segments;
    w->looped = trial->looped;
}

/* spline_walker_point's blend for a two-point spline, with the points held as
 * pointers (the original keeps their addresses in registers: verified).
 * The operands are read into locals in the order c1.y, c1.z, c1.x, c2.x and
 * the terms written a.z, a.y, a.x then b.y, b.z, b.x, because that is the
 * order the original's scheduler puts the loads, the products and the stores
 * in (another statement order re-plans the block: verified, 10 to 37 words). */
static __inline__ void walker_point(SplineWalker *w, RwV3d *out)
{
    if (w->spline->count == 2) {
        float u, y, z, x, w2x, w2y, w2z;
        RwV3d a, b;
        RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

        u = 1.0f - w->t;
        y = p1->y;
        z = p1->z;
        x = p1->x;
        w2x = p2->x;
        a.z = u * z;
        a.y = u * y;
        a.x = u * x;
        w2y = p2->y;
        w2z = p2->z;
        b.y = w->t * w2y;
        b.z = w->t * w2z;
        b.x = w->t * w2x;
        out->x = a.x + b.x;
        out->y = a.y + b.y;
        out->z = a.z + b.z;
    } else {
        spline_point(out, &w->control[0].pos, &w->control[1].pos,
                     &w->control[2].pos, &w->control[3].pos, w->t);
    }
}

void spline_step_to_crossing(SplineWalker *w)
{
    RwV3d d, p;
    /* next_step is the distance the stepped trial lands at: the original
     * keeps it in a value of its own, apart from the pre-loop `next` (one
     * is in $f0, the other in $f3: verified). */
    float next_step, next_over;
    float dist2, over, next, step, param;
    int rounds, close;

    walker_point(w, &p);
    vec_sub(&d, &p, &w->target);
    dist2 = (d.x * d.x + d.y * d.y) + d.z * d.z;
    over = dist2 - w->radius2;
    if (over <= 0.0f)
        w->reached = 1;
    {
        SplineProbe trial;

        trial.spline = w->spline;
        vec_copy(&trial.control[0].pos, &w->control[0].pos);
        vec_copy(&trial.control[1].pos, &w->control[1].pos);
        vec_copy(&trial.control[2].pos, &w->control[2].pos);
        vec_copy(&trial.control[3].pos, &w->control[3].pos);
        trial.t = w->t;
        trial.segment = w->segment;
        trial.segments = w->segments;
        trial.looped = w->looped;
        spline_advance((SplineWalker *)&trial, 0.001f);
        probe_point(&trial, &p);
        vec_sub(&d, &p, &w->target);
        next = (d.x * d.x + d.y * d.y) + d.z * d.z;
        if (over < 0.0f)
            step = (dist2 < next) ? 0.01f : -0.01f;
        else
            step = (dist2 < next) ? -0.01f : 0.01f;

        rounds = 0;
        close = 0;
        do {
            double length;

            param = w->t + (float)w->segment;
            trial.spline = w->spline;
            vec_copy(&trial.control[0].pos, &w->control[0].pos);
            vec_copy(&trial.control[1].pos, &w->control[1].pos);
            vec_copy(&trial.control[2].pos, &w->control[2].pos);
            vec_copy(&trial.control[3].pos, &w->control[3].pos);
            trial.t = w->t;
            trial.segment = w->segment;
            trial.segments = w->segments;
            trial.looped = w->looped;
            spline_advance((SplineWalker *)&trial, step);
            probe_point(&trial, &p);
            vec_sub(&d, &p, &w->target);
            next_step = (d.x * d.x + d.y * d.y) + d.z * d.z;
            next_over = next_step - w->radius2;
            if (next_over * over <= 0.0f) {         /* crossed the radius */
                step = step * 0.1f;
            } else if (next_over < 0.0f) {          /* inside, as before */
                w->reached = 1;
                if (next_step < dist2) {
                    step = step * -0.1f;
                } else {
                    over = next_over;
                    dist2 = next_step;
                    copy_back(w, &trial);
                }
            } else if (dist2 < next_step) {              /* outside and farther */
                step = step * -0.1f;
                over = next_over;
                dist2 = next_step;
                copy_back(w, &trial);
            } else {
                over = next_over;
                dist2 = next_step;
                copy_back(w, &trial);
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
}
