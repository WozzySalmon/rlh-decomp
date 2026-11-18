/* water_update 0x1e57d8: per-update step of the water actor (kind 0x18). State 0 up, 1 going down, 2 down, 4
 * coming up: the three triggers start a drop (trigger_out set, ripples at the corners and the actor for mode 3) or
 * a rise; the grid's level (+0x98) moves by its step. Then it shows or hides the actor (mode 3 fades vertex alpha
 * by distance to the level; other modes hide at random in proportion to the level), steps the ripple grid and
 * keeps the looping sounds. */
#include "water.h"
#include "collision.h"
#include "model.h"
#include "rand.h"
#include "trigger.h"

/* The position the original reads: actor +0x80 when free, else the attach target's +0x20 (verified). */
static RwV3d *water_anchor(Actor *actor)
{
    if (actor->attach)
        return (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    return &actor->forward;
}

void water_update(Actor *actor)
{
    WaterData *w = WATER_DATA(actor);
    Body *body = (Body *)actor->body;
    WaterGrid *g = &water_grids[w->grid - 1];
    int state = w->state;
    int started_down = 0;   /* the original's s8 */
    int came_up = 0;        /* the original's stack word */
    int lvl_step = 0;

    body->sweep_enabled = 0;
    if (state == 2) {
        body->pre_cb = body_place_from_matrix;
    } else if (w->type == 0x60 && (g->normal.y < 0 ? -g->normal.y : g->normal.y) < 0.1f) {
        float v[4] __attribute__((aligned(16)));
        float s;

        v[0] = -g->normal.z;
        v[1] = 0.0f;
        v[2] = g->normal.x;
        body->pre_cb = collision_sheet_walls;
        __asm__ __volatile__(
            "lqc2 $vf5, %0\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vrsqrt Q, $vf0w, $vf4x\n\t"
            "vwaitq\n\t"
            "vmulq.xyz $vf5, $vf5, Q\n\t"
            "vnop\n\t"
            "sqc2 $vf5, %0"
            : "=m"(v[0]), "=m"(v[1]), "=m"(v[2]), "=m"(v[3]) : "0"(v[0]), "1"(v[1]), "2"(v[2]), "3"(v[3]));
        s = body->box_half_x;
        body->half_size.x = v[0] * s;
        body->half_size.y = v[1] * s;
        body->half_size.z = v[2] * s;
    }

    if (state == 2) {
        if (!trigger_get(w->trigger_a) || !trigger_get(w->trigger_b) || trigger_get(w->trigger_c)) {
            w->state = 4;
            came_up = 1;
            if (w->mode == 3) {
                water_add_ripple(w->grid, &g->corner_a, 1.0f);
                water_add_ripple(w->grid, &g->corner_c, 1.0f);
                water_add_ripple(w->grid, water_anchor(actor), 4.0f);
            }
            lvl_step = 1;
        }
    } else if (state == 4) {
        lvl_step = 1;
    } else if (state == 0) {
        if (trigger_get(w->trigger_a) && trigger_get(w->trigger_b) && !trigger_get(w->trigger_c)) {
            RwV3d first, second;
            RwV3d *p;
            w->state = 1;
            trigger_set(w->trigger_out, 1);
            started_down = 1;
            if (w->mode == 3) {
                p = water_anchor(actor);
                first = *p;
                p = water_anchor(actor);
                second = *p;
                water_add_ripple(w->grid, &second, 4.0f);
            }
            lvl_step = -1;
        }
    } else if (state == 1) {
        lvl_step = -1;
    }

    if (lvl_step > 0) {
        float lv = g->level + g->step;
        g->level = lv;
        if (1.0f <= lv) {
            w->state = 0;
            g->level = 1.0f;
            trigger_set(w->trigger_out, 0);
        }
    } else if (lvl_step < 0) {
        float lv = g->level - g->step;
        g->level = lv;
        if (lv <= 0.0f) {
            g->level = 0.0f;
            w->state = 2;
        }
    }

    state = w->state;
    if (state == 2) {
        actor->flags |= 8;
        return;
    }
    if (state == 0) {
        if (w->type != 0x62)
            actor->flags &= ~8;
    } else if (w->mode == 3) {
        char *atomic;
        char *geom;
        int count;
        char *colors;
        char *verts;
        RwV3d d;
        float level_len, fade_start, dist;

        actor->flags &= ~8;
        actor->class_flags |= 0x40;
        atomic = (char *)model_first_atomic(*(void **)((char *)actor->anim + 4));
        geom = *(char **)(atomic + 0x18);
        colors = (char *)((RpGeometry *)geom)->preLitLum;
        count = ((RpGeometry *)geom)->numVertices;
        verts = (char *)((RpGeometry *)geom)->morphTarget->verts;
        d.x = g->corner_b.x - g->corner_a.x;
        d.y = g->corner_b.y - g->corner_a.y;
        d.z = g->corner_b.z - g->corner_a.z;
        level_len = vu0_sqrt(d.x * d.x + d.y * d.y + d.z * d.z) * (1.0f - g->level);
        fade_start = level_len - w->fade_width;
        if (!(0.0f < fade_start))
            fade_start = 0.0f;
        RpGeometryLock(geom, 8);
        colors += 3;
        for (; count > 0; count--) {
            dist = RwV3dLength((RwV3d *)verts);
            if (dist < level_len) {
                if (fade_start < dist)
                    *colors = (int)(((dist - fade_start) / (level_len - fade_start)) * 255.0f);
                else
                    *colors = 0;
            } else {
                *colors = 255;
            }
            colors += 4;
            verts += 12;
        }
        RpGeometryUnlock(geom);
    } else {
        if (rand_float_range(0.0f, 1.0f) < g->level && w->type != 0x62)
            actor->flags &= ~8;
        else
            actor->flags |= 8;
    }

    if (actor->flags & 8) {
        if (g->sound_a) {
            actor_sound_stop(g->sound_a, 0.0f);
            g->sound_a = 0;
        }
        if (g->sound_b) {
            actor_sound_stop(g->sound_b, 0.0f);
            g->sound_b = 0;
        }
        return;
    }

    water_ripple_step(w->grid, *(void **)((char *)actor->anim + 4), actor->flags & 0x400, w->mode);
    if ((unsigned)(w->type - 0x60) < 2) {
        if (w->state == 1) {
            if (started_down && g->sound_a) {
                actor_sound_stop(g->sound_a, 0.0f);
                g->sound_c = actor_play_sound(w->down_sound, actor, 0, 0.0f, 0.0f, 0);
            }
        } else {
            if (came_up && g->sound_a) {
                actor_sound_stop(g->sound_a, 0.0f);
                g->sound_a = 0;
            }
            if (g->sound_a == 0)
                g->sound_a = actor_play_sound(w->idle_sound, actor, 0, 0.0f, 0.0f, 0);
        }
    }
}
