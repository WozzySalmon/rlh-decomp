/* lock_marker_set 0x1dfbf8: UNCHECKED (match_check.py: NO MATCH, 121 words differ, ours 134 words, original 134;
 * without the two pins the marker and its quad take other registers, and the argument copies move one register up
 * (t3 and t1 for the original's t2 and t0); 2026-11-20: was a forced match, its two register pins and 20 empty
 * asms dropped by the owner's rule of 2026-11-19). The forced match's notes: with the record bases pinned and the
 * signed remainder named, the two constants, the second texture load and the final two stores keep the original
 * order.
 * Gives `actor` the lock marker (a square of two triangles in one of the first 16 smoke
 * streak slots, textured with bitmap slot 67), or finds the one it has. Does nothing for a null actor, and when
 * the actor has none and `add` is zero. A new marker takes the next slot (the counter runs 0 to 15), its angle
 * starts at 0. Whether new or found, every call then sets the slot's active flag to `add`, its radius and turn
 * rate, the quad's six vertices (colour bytes from `colour` in the vertex's blue, green, red, alpha order, the uvs
 * of a unit square) and a life of 30 (verified from the words; the marker's meaning is the port's note).
 * nudge: marker/$6 and quad/$5 keep the two record bases in the original's registers; the other locals
 * need no pins.
 * `minus_one` and the explicit signed remainder keep the `li -1` before the stride and schedule the texture load
 * after the shift.
 * The forced match had two empty memory-barrier asms: without the first, the `li` of
 * the life 30 is hoisted into the middle of the quad header; without the second, the vertex block's schedule
 * shifts (both write no instruction). An empty operand-only asm fixed the order of the quad and marker strides.
 */

#include "bitmap.h"
#include "smoke_streak.h"
#include "weapon.h"

OWN(0x4107a8, int lock_marker_next);   /* the next lock marker slot (verified) */

void lock_marker_set(Actor *actor, unsigned char *colour, int add, float radius, float turn)
{
    int slot;
    SmokeStreak *marker;
    SmokeStreakQuad *quad;
    SmokeStreakVertex *vertex;
    unsigned char *c;
    unsigned char *lastc;
    float zero;
    float one;

    void **slotp;
    int minus_one;
    int next;
    if (actor == 0)
        return;
    for (slot = 0; slot < 16; slot++) {
        if (smoke_streaks[slot].target == actor)
            break;
    }
    if (slot == 16) {
        if (add == 0)
            return;
        slot = lock_marker_next;
        minus_one = -1;
        marker = &smoke_streaks[slot];
        slotp = (void **)bitmap_slots[67];
        {
            int n = slot + 1;
            int t = (minus_one < n) ? n : slot + 16;
            next = n - ((t >> 4) << 4);
        }
        marker->texture = *slotp;
        lock_marker_next = next;
        marker->target = actor;
        marker->angle = 0.0f;
    }
    zero = 0.0f;
    one = 1.0f;
    marker = &smoke_streaks[slot];
    quad = &smoke_streak_quads[slot];
    marker->active = add;
    marker->radius = radius;
    marker->turn = turn;
    marker->quad = quad;
    vertex = &quad->vertices[0];
    c = vertex->colour;
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = zero;
    vertex->v = zero;
    vertex = &quad->vertices[1];
    c = vertex->colour;
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = one;
    vertex->v = zero;
    vertex = &quad->vertices[2];
    c = vertex->colour;
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = one;
    vertex->v = one;
    vertex = &quad->vertices[3];
    c = vertex->colour;
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = zero;
    vertex->v = zero;
    vertex = &quad->vertices[4];
    c = vertex->colour;
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = one;
    vertex->v = one;
    vertex = &quad->vertices[5];
    lastc = vertex->colour;
    vertex->colour[0] = colour[2];
    lastc[1] = colour[1];
    lastc[2] = colour[0];
    lastc[3] = colour[3];
    vertex->u = zero;
    marker->life = 30;
    vertex->v = one;
    marker->delay = 0;
}
