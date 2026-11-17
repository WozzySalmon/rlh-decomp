/* lock_marker_set 0x1dfbf8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, pinning the texture-slot pointer to $7 and expanding the new slot's signed remainder with a named minus_one and next put the two constants, the second texture load and the final two stores in the original order).
 * Gives `actor` the lock marker (a square of two triangles in one of the first 16 smoke
 * streak slots, textured with bitmap slot 67), or finds the one it has. Does nothing for a null actor, and when
 * the actor has none and `add` is zero. A new marker takes the next slot (the counter runs 0 to 15), its angle
 * starts at 0. Whether new or found, every call then sets the slot's active flag to `add`, its radius and turn
 * rate, the quad's six vertices (colour bytes from `colour` in the vertex's blue, green, red, alpha order, the uvs
 * of a unit square) and a life of 30 (verified from the words; the marker's meaning is the port's note).
 * nudge: marker/$6, quad/$5, c/$4, lastc/$5 and slotp/$7 pin the record bases, the shade pointers and the texture
 * slot pointer to the original's registers; zero/$f0 and one/$f1 pin the two float constants.
 * `minus_one` and the explicit signed remainder keep the `li -1` before the stride and schedule the texture load
 * after the shift.
 * The two `asm volatile("" ::: "memory")` statements are compiler barriers: without the first, the `li` of
 * the life 30 is hoisted into the middle of the quad header; without the second, the vertex block's schedule
 * shifts (both write no instruction). An empty operand-only asm fixes the order of the quad and marker strides.
 */

#include "bitmap.h"
#include "smoke_streak.h"
#include "weapon.h"

OWN(0x4107a8, int lock_marker_next);   /* the next lock marker slot (verified) */

void lock_marker_set(Actor *actor, unsigned char *colour, int add, float radius, float turn)
{
    int slot;
    register SmokeStreak *marker asm("$6");
    register SmokeStreakQuad *quad asm("$5");
    SmokeStreakVertex *vertex;
    register unsigned char *c asm("$4");
    register unsigned char *lastc asm("$5");
    register float zero asm("$f0");
    register float one asm("$f1");

    register void **slotp asm("$7");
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
        asm volatile("" ::: "memory");
        marker->target = actor;
        marker->angle = 0.0f;
    }
    zero = 0.0f;
    one = 1.0f;
    marker = &smoke_streaks[slot];
    quad = &smoke_streak_quads[slot];
    asm volatile("" : : "r"(marker), "r"(quad));
    marker->active = add;
    marker->radius = radius;
    marker->turn = turn;
    marker->quad = quad;
    asm volatile("" ::: "memory");
    vertex = &quad->vertices[0];
    c = vertex->colour;
    asm volatile("" : "=r"(c) : "0"(c));
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = zero;
    asm volatile("" ::: "memory");
    vertex->v = zero;
    vertex = &quad->vertices[1];
    asm volatile("" ::: "memory");
    c = vertex->colour;
    asm volatile("" : "=r"(c) : "0"(c));
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = one;
    asm volatile("" ::: "memory");
    vertex->v = zero;
    vertex = &quad->vertices[2];
    asm volatile("" ::: "memory");
    c = vertex->colour;
    asm volatile("" : "=r"(c) : "0"(c));
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = one;
    asm volatile("" ::: "memory");
    vertex->v = one;
    vertex = &quad->vertices[3];
    asm volatile("" ::: "memory");
    c = vertex->colour;
    asm volatile("" : "=r"(c) : "0"(c));
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = zero;
    asm volatile("" ::: "memory");
    vertex->v = zero;
    vertex = &quad->vertices[4];
    asm volatile("" ::: "memory");
    c = vertex->colour;
    asm volatile("" : "=r"(c) : "0"(c));
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = one;
    asm volatile("" ::: "memory");
    vertex->v = one;
    vertex = &quad->vertices[5];
    asm volatile("" ::: "memory");
    lastc = vertex->colour;
    asm volatile("" : "=r"(lastc) : "0"(lastc));
    vertex->colour[0] = colour[2];
    lastc[1] = colour[1];
    lastc[2] = colour[0];
    lastc[3] = colour[3];
    vertex->u = zero;
    asm volatile("" ::: "memory");
    marker->life = 30;
    vertex->v = one;
    asm volatile("" ::: "memory");
    marker->delay = 0;
}
