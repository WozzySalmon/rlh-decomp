/* shot_smoke_streak 0x1df3f8: starts a smoke streak, a square of two triangles across `direction` (the corners at
 * position + direction x 0.01 plus or minus two random perpendicular axes times `size`), textured from cell (u, v)
 * of the particle sheet, that the update then grows along its diagonals by growth / life per step. Takes the next
 * of the slots 0x10 to 0x5f. `drift`, when given, is added (over 30 x life) to every corner's velocity (verified).
 */
#include "ammo.h"
#include "fx.h"
#include "smoke_streak.h"
#include "system.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x4107a4, int smoke_streak_next);

static void set_vertex(SmokeStreakVertex *vtx, RwV3d *position, unsigned char *colour, float u, float v)
{
    vtx->position = *position;
    vtx->colour[0] = colour[2];
    vtx->colour[1] = colour[1];
    vtx->colour[2] = colour[0];
    vtx->colour[3] = colour[3];
    vtx->u = u;
    vtx->v = v;
}

void shot_smoke_streak(RwV3d *position, RwV3d *direction, unsigned char *colour, float size, float life, float delay,
                       float growth, float alpha_rate, float u, int drift_address, float v)
{
    int slot;
    SmokeStreak *s;
    SmokeStreakQuad *q;
    float step;
    float k;
    RwV3d d, a, b, c, bs, as;
    RwV3d p_mp, p_pm, p_pp, p_mm;
    float u1, v1;
    RwV3d *drift = (RwV3d *)drift_address;
    int i;

    if (particle_texture == 0)
        return;
    slot = smoke_streak_next;
    s = &smoke_streaks[slot];
    step = 0.033333335f / life;
    s->texture = *particle_texture;
    *(unsigned int *)s->colour = *(unsigned int *)colour;   /* an unaligned copy in the original */
    s->alpha_rate = alpha_rate * 0.033333335f;
    k = growth * step;
    s->active = 1;
    s->alpha = (float)colour[3];
    d = *direction;
    random_cross_axes(direction, &a, &b);
    c.x = position->x + d.x * 0.01f;
    c.y = position->y + d.y * 0.01f;
    c.z = position->z + d.z * 0.01f;
    as.x = a.x * size; as.y = a.y * size; as.z = a.z * size;
    bs.x = b.x * size; bs.y = b.y * size; bs.z = b.z * size;
    q = &smoke_streak_quads[slot];
    s->quad = q;

    p_mp.x = (c.x - bs.x) + as.x; p_mp.y = (c.y - bs.y) + as.y; p_mp.z = (c.z - bs.z) + as.z;
    p_mm.x = (c.x - bs.x) - as.x; p_mm.y = (c.y - bs.y) - as.y; p_mm.z = (c.z - bs.z) - as.z;
    p_pm.x = (c.x + bs.x) - as.x; p_pm.y = (c.y + bs.y) - as.y; p_pm.z = (c.z + bs.z) - as.z;
    p_pp.x = (c.x + bs.x) + as.x; p_pp.y = (c.y + bs.y) + as.y; p_pp.z = (c.z + bs.z) + as.z;
    u1 = u + 0.25f;
    v1 = v + 0.25f;

    set_vertex(&q->vertices[0], &p_mp, colour, u, v);
    s->velocity[0].v.x = k * (-b.x + a.x);
    s->velocity[0].v.y = k * (-b.y + a.y);
    s->velocity[0].v.z = k * (-b.z + a.z);
    set_vertex(&q->vertices[1], &p_pp, colour, u1, v);
    s->velocity[1].v.x = k * (b.x + a.x);
    s->velocity[1].v.y = k * (b.y + a.y);
    s->velocity[1].v.z = k * (b.z + a.z);
    set_vertex(&q->vertices[2], &p_mm, colour, u, v1);
    s->velocity[2].v.x = k * (-b.x - a.x);
    s->velocity[2].v.y = k * (-b.y - a.y);
    s->velocity[2].v.z = k * (-b.z - a.z);
    set_vertex(&q->vertices[3], &p_pp, colour, u1, v);
    s->velocity[3].v.x = k * (b.x + a.x);
    s->velocity[3].v.y = k * (b.y + a.y);
    s->velocity[3].v.z = k * (b.z + a.z);
    set_vertex(&q->vertices[4], &p_pm, colour, u1, v1);
    s->velocity[4].v.x = k * (b.x - a.x);
    s->velocity[4].v.y = k * (b.y - a.y);
    s->velocity[4].v.z = k * (b.z - a.z);
    set_vertex(&q->vertices[5], &p_mm, colour, u, v1);
    s->velocity[5].v.x = k * (-b.x - a.x);
    s->velocity[5].v.y = k * (-b.y - a.y);
    s->velocity[5].v.z = k * (-b.z - a.z);
    s->life = (int)(life * 30.0f + 0.5f);
    s->delay = (int)(delay * 30.0f + 0.5f);

    if (drift != 0) {
        RwV3d dv;

        dv.x = step * drift->x;
        dv.y = step * drift->y;
        dv.z = step * drift->z;
        for (i = 0; i < 6; i++) {
            s->velocity[i].v.x = s->velocity[i].v.x + dv.x;
            s->velocity[i].v.y = s->velocity[i].v.y + dv.y;
            s->velocity[i].v.z = s->velocity[i].v.z + dv.z;
        }
    }
    smoke_streak_next = (slot > 0x5e) ? 0x10 : slot + 1;
}
