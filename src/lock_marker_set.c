/* lock_marker_set 0x1dfbf8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the new marker's
 * actor is stored as another pointer type).
 * Gives `actor` the lock marker (a square of two triangles in one of the first 16 smoke streak slots, textured with
 * bitmap slot 67), or finds the one it has. Does nothing for a null actor, and when the actor has none and `add` is
 * zero. A new marker takes the next slot (the counter runs 0 to 15), its angle starts at 0. Whether new or found,
 * every call then sets the slot's active flag to `add`, its radius and turn rate, the quad's six vertices (colour
 * bytes from `colour` in the vertex's blue, green, red, alpha order, the uvs of a unit square) and a life of 30
 * (verified from the words; the marker's meaning is the port's note). */
#include "bitmap.h"
#include "smoke_streak.h"
#include "weapon.h"

OWN(0x4107a8, int lock_marker_next);   /* the next lock marker slot (verified) */

/* nudge: do-while(0) with a colour pointer matches RenderWare's RwIm3DVertexSetRGBA macro shape. */
#define SET_RGBA(vert, r, g, b, a) do { \
    unsigned char *_c = (vert)->colour; \
    (vert)->colour[0] = (b); \
    _c[1] = (g); \
    _c[2] = (r); \
    _c[3] = (a); \
} while (0)

void lock_marker_set(Actor *actor, unsigned char *colour, int add, float radius, float turn)
{
    int slot;
    SmokeStreak *marker;
    SmokeStreakQuad *quad;
    SmokeStreakVertex *vertex;
    float zero, one;

    if (actor == 0)
        return;
    for (slot = 0; slot < 16; slot++) {
        if (smoke_streaks[slot].target == actor)
            break;
    }
    if (slot == 16) {
        SmokeStreak *init;
        int next;

        if (add == 0)
            return;
        slot = lock_marker_next;
        next = slot + 1;
        next %= 16;
        init = &smoke_streaks[slot];
        init->texture = *(void **)bitmap_slots[67];
        lock_marker_next = next;
        *(char **)&init->target = (char *)actor;   /* stored as another pointer type: the original puts this store after the texture's (verified order) */
        init->angle = 0.0f;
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
    SET_RGBA(vertex, colour[0], colour[1], colour[2], colour[3]);
    vertex->u = zero;
    vertex->v = zero;
    vertex = &quad->vertices[1];
    SET_RGBA(vertex, colour[0], colour[1], colour[2], colour[3]);
    vertex->u = one;
    vertex->v = zero;
    vertex = &quad->vertices[2];
    SET_RGBA(vertex, colour[0], colour[1], colour[2], colour[3]);
    vertex->u = one;
    vertex->v = one;
    vertex = &quad->vertices[3];
    SET_RGBA(vertex, colour[0], colour[1], colour[2], colour[3]);
    vertex->u = zero;
    vertex->v = zero;
    vertex = &quad->vertices[4];
    SET_RGBA(vertex, colour[0], colour[1], colour[2], colour[3]);
    vertex->u = one;
    vertex->v = one;
    vertex = &quad->vertices[5];
    SET_RGBA(vertex, colour[0], colour[1], colour[2], colour[3]);
    vertex->u = zero;
    vertex->v = one;

    marker->life = 30;
    marker->delay = 0;
}
