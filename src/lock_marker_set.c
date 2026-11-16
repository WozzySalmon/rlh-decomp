/* lock_marker_set 0x1dfbf8: gives `actor` the lock marker (a square of two triangles in one of the first 16 smoke
 * streak slots, textured with bitmap slot 67), or finds the one it has. Does nothing for a null actor, and when
 * the actor has none and `add` is zero. A new marker takes the next slot (the counter runs 0 to 15), its angle
 * starts at 0. Whether new or found, every call then sets the slot's active flag to `add`, its radius and turn
 * rate, the quad's six vertices (colour bytes from `colour` in the vertex's blue, green, red, alpha order, the uvs
 * of a unit square) and a life of 30 (verified from the words; the marker's meaning is the port's note). */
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
    float zero, one;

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
        lock_marker_next = (slot + 1) % 16;
        marker = &smoke_streaks[slot];
        marker->texture = *(void **)bitmap_slots[67];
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
    c = vertex->colour;
    vertex->colour[0] = colour[2];
    c[1] = colour[1];
    c[2] = colour[0];
    c[3] = colour[3];
    vertex->u = zero;
    vertex->v = one;
    marker->life = 30;
    marker->delay = 0;
}
