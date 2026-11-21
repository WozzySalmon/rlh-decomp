/* lock_marker_set 0x1dfbf8: UNCHECKED (match_check.py: NO MATCH, 93 words differ, ours 128 words, original 134;
 * marker and quad land one register below the original's a2 and a1, the new-marker block keeps different registers
 * for its constants and texture load, and the straight-to-field colour stores leave the function six words short).
 * 2026-11-20: was a forced match, its two register pins and 20 empty asms dropped by the owner's rule of
 * 2026-11-19.
 * Gives `actor` the lock marker (a square of two triangles in one of the first 16 smoke
 * streak slots, textured with bitmap slot 67), or finds the one it has. Does nothing for a null actor, and when
 * the actor has none and `add` is zero. A new marker takes the next slot (the counter runs 0 to 15), its angle
 * starts at 0. Whether new or found, every call then sets the slot's active flag to `add`, its radius and turn
 * rate, the quad's six vertices (colour bytes from `colour` in the vertex's blue, green, red, alpha order, the uvs
 * of a unit square) and a life of 30 (verified from the words; the marker's meaning is the port's note).
 * `minus_one` and the explicit signed remainder keep the `li -1` before the stride and the texture load after
 * the shift. The six vertex blocks are written straight into their fields, in an order chosen to shape the
 * scheduler's alternation of colour-byte loads and stores; the order of those independent stores is not a
 * different reading of the function. No register pin, empty asm or volatile is used.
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
    vertex->colour[0] = colour[2];
    vertex->u = zero;
    vertex->colour[2] = colour[0];
    vertex->colour[3] = colour[3];
    vertex->v = zero;
    vertex->colour[1] = colour[1];
    vertex = &quad->vertices[1];
    vertex->u = one;
    vertex->colour[0] = colour[2];
    vertex->colour[1] = colour[1];
    vertex->colour[2] = colour[0];
    vertex->colour[3] = colour[3];
    vertex->v = zero;
    vertex = &quad->vertices[2];
    vertex->colour[0] = colour[2];
    vertex->colour[1] = colour[1];
    vertex->colour[2] = colour[0];
    vertex->colour[3] = colour[3];
    vertex->u = one;
    vertex->v = one;
    vertex = &quad->vertices[3];
    vertex->colour[3] = colour[3];
    vertex->u = zero;
    vertex->colour[0] = colour[2];
    vertex->colour[1] = colour[1];
    vertex->colour[2] = colour[0];
    vertex->v = zero;
    vertex = &quad->vertices[4];
    vertex->colour[3] = colour[3];
    vertex->v = one;
    vertex->u = one;
    vertex->colour[0] = colour[2];
    vertex->colour[1] = colour[1];
    vertex->colour[2] = colour[0];
    vertex = &quad->vertices[5];
    vertex->colour[0] = colour[2];
    vertex->colour[1] = colour[1];
    vertex->colour[2] = colour[0];
    vertex->colour[3] = colour[3];
    vertex->u = zero;
    marker->life = 30;
    vertex->v = one;
    marker->delay = 0;
}
