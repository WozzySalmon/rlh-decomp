/* fx_quads_update 0x1dfe10: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * Steps the 96 smoke streak slots (the records at smoke_streaks). Slots 0 to 15 are the lock markers: one whose
 * actor is gone or no longer flagged (flags2 bit 0x80 set, flags bits 0, 3 and 24 clear) is dropped; otherwise
 * the marker turns by turn / 30 degrees (kept in 0 to 360), is centred on the actor's target position (its attach
 * record's, else the actor's own) 0.1 above it (0.1 below when the actor has flag 0x40000), gets its four corners
 * radius away from the centre at the turned angle, writes them to the quad's six vertices, clears the actor's
 * flags2 bit 0x80 (the aim sets it again every update) and has life 10, delay 0. Slots 16 to 95: an active one
 * counts its delay down, then its life; at life 0 it is dropped; its alpha grows by alpha_rate and, below 0, ends
 * its life; otherwise the alpha byte is stored, every vertex moves by its velocity and takes the colour (verified
 * from the words; the roles are the port's notes). */
#include "actor.h"
#include "fx.h"
#include "maths.h"
#include "smoke_streak.h"

/* nudge: RenderWare's RwIm3DVertexSetPos and RwIm3DVertexSetRGBA do/while(0) macro shapes keep the corner stores,
 * vertex copies, and loop alignment nops in the original order. */
#define SET_POS(vert, pt) do { \
    RwV3d copy; \
    copy.x = (pt).x; \
    copy.y = (pt).y; \
    copy.z = (pt).z; \
    (vert)->position = copy; \
} while (0)

#define SET_RGBA(vert, r, g, b, a) do { \
    unsigned char *_c = (vert)->colour; \
    _c[0] = (r); \
    _c[1] = (g); \
    _c[2] = (b); \
    _c[3] = (a); \
} while (0)

void fx_quads_update(void)
{
    int i, j, index;
    SmokeStreak *marker;
    SmokeStreak *streak;
    SmokeStreakVertex *vertex;
    Actor *actor;
    RwV3d *position;
    RwV3d centre, corner0, corner1, corner2, corner3;
    float sine, cosine;
    float *cos_base;
    SmokeStreak *base;

    base = smoke_streaks;
    cos_base = cos_table;
    for (i = 0; i < 16; i++) {
        marker = &base[i];
        if (!marker->active)
            continue;
        actor = marker->target;
        if (!actor) {
            marker->active = 0;
            continue;
        }
        if ((*(unsigned long long *)&actor->flags & 0x8001000009ULL) != 0x8000000000ULL) {
            marker->active = 0;
            continue;
        }
        position = &actor->pos;
        if (actor->attach)
            position = actor_target_position(actor->attach);
        centre.x = position->x;
        centre.y = position->y;
        centre.z = position->z;
        if (marker->target && (((Actor *)marker->target)->flags & 0x40000))
            centre.y = centre.y - 0.1f;
        else
            centre.y = centre.y + 0.1f;
        marker->angle = marker->angle + marker->turn * 0.033333335f;
        if (marker->angle < 0.0f)
            marker->angle = marker->angle + 360.0f;
        else if (marker->angle > 360.0f)
            marker->angle = marker->angle - 360.0f;
        index = (int)(marker->angle * 2048.0f / 360.0f) & 0x7ff;
        cosine = marker->radius * cos_base[index];
        sine = marker->radius * sin_table[index];
        corner0.x = -cosine + centre.x;
        corner0.y = centre.y;
        corner0.z = sine + centre.z;
        corner1.x = -sine + centre.x;
        corner1.y = centre.y;
        corner1.z = -cosine + centre.z;
        corner3.x = cosine + centre.x;
        corner3.y = centre.y;
        corner3.z = -sine + centre.z;
        corner2.x = sine + centre.x;
        corner2.y = centre.y;
        corner2.z = cosine + centre.z;
        vertex = marker->quad->vertices;
        SET_POS(vertex, corner2); vertex++;
        SET_POS(vertex, corner3); vertex++;
        SET_POS(vertex, corner1); vertex++;
        SET_POS(vertex, corner2); vertex++;
        SET_POS(vertex, corner1); vertex++;
        SET_POS(vertex, corner0);
        ((Actor *)marker->target)->flags2 &= ~0x80;
        marker->life = 10;
        marker->delay = 0;
    }
    for (i = 16; i < 96; i++) {
        streak = &smoke_streaks[i];
        if (streak->active) {
            if (streak->delay > 0) {
                streak->delay--;
            } else {
                streak->life--;
                if (streak->life > 0) {
                    streak->alpha = streak->alpha + streak->alpha_rate;
                    if (streak->alpha < 0.0f) {
                        streak->life = 0;
                    } else {
                        streak->colour[3] = (int)streak->alpha;
                        for (j = 0; j < 6; j++) {
                            /* nudge: integer offset + base keeps the original addu operand order (t2, a0) */
                            SmokeStreakVertex *v = (SmokeStreakVertex *)(
                                j * sizeof(SmokeStreakVertex) + (unsigned int)streak->quad->vertices);
                            v->position.x += ((float *)streak->velocity)[j * 4];
                            v->position.y += ((float *)streak->velocity)[j * 4 + 1];
                            v->position.z += ((float *)streak->velocity)[j * 4 + 2];
                            SET_RGBA(v, streak->colour[2], streak->colour[1],
                                     streak->colour[0], streak->colour[3]);
                        }
                    }
                } else {
                    streak->active = 0;
                }
            }
        }
    }
}
