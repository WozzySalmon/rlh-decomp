/* water_update 0x1e57d8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is one switch
 * whose cases fall into each other, over an enum state, and the vectors go through inline helpers).
 * Per-update step of the water actor (kind 0x18). State 0 up, 1 going down, 2 down, 4
 * coming up: the three triggers start a drop (trigger_out set, a ripple at the actor for mode 3) or a rise (ripples
 * at two corners and the actor); the grid's level (+0x98) moves by its step. Then it shows or hides the actor (mode 3
 * fades the vertices' alpha by their distance; other modes hide at random in proportion to the level), steps the
 * ripple grid and keeps the looping sounds. */
#include "water.h"
#include "collision.h"
#include "model.h"
#include "rand.h"
#include "trigger.h"

/* this water's ripple grid */
#define GRID (water_grids + grid)

static __inline__ void vector_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void vector_scale(RwV3d *o, RwV3d *v, float s)
{
    o->x = v->x * s;
    o->y = v->y * s;
    o->z = v->z * s;
}

static __inline__ void vector_subtract(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ float vector_length(RwV3d *v)
{
    return vu0_sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* the actor's third matrix row (verified: its attachment's when it has one); the original ripples the water there */
static __inline__ void actor_forward(Actor *actor, RwV3d *o)
{
    if (actor->attach)
        vector_copy(o, &path_point_position(actor->attach)->at);
    else
        vector_copy(o, &actor->forward);
}

void water_update(Actor *actor)
{
    WaterData *water = WATER_DATA(actor);
    Body *body = actor->body;
    int grid = water->grid - 1;
    int came_up = 0;
    int went_down = 0;
    RwV3d v;

    body->sweep_enabled = 0;
    if (water->state != WATER_DOWN) {
        if (water->type == 0x60 && __builtin_fabsf(GRID->normal.y) < 0.1f) {
            v.x = -GRID->normal.z;
            v.y = 0.0f;
            v.z = GRID->normal.x;
            body->pre_cb = collision_sheet_walls;
            vec3_normalize_inline(&v);
            vector_scale(&v, &v, body->box_half_x);
            vector_copy(&body->half_size, &v);
        }
    } else {
        body->pre_cb = body_place_from_matrix;
    }

    switch (water->state) {
    case WATER_UP:
        if (!trigger_get(water->trigger_a) || !trigger_get(water->trigger_b) || trigger_get(water->trigger_c))
            break;
        water->state = WATER_GOING_DOWN;
        trigger_set(water->trigger_out, 1);
        went_down = 1;
        if (water->mode == 3) {
            RwV3d at;

            actor_forward(actor, &v);
            actor_forward(actor, &at);
            water_add_ripple(water->grid, &at, 4.0f);
        }
        /* falls into the next case */
    case WATER_GOING_DOWN:
        GRID->level = GRID->level - GRID->step;
        if (GRID->level <= 0.0f) {
            GRID->level = 0.0f;
            water->state = WATER_DOWN;
        }
        break;
    case WATER_DOWN:
        if (trigger_get(water->trigger_a) && trigger_get(water->trigger_b) && !trigger_get(water->trigger_c))
            break;
        water->state = WATER_COMING_UP;
        came_up = 1;
        if (water->mode == 3) {
            water_add_ripple(water->grid, &GRID->corner_a, 1.0f);
            water_add_ripple(water->grid, &GRID->corner_c, 1.0f);
            actor_forward(actor, &v);
            water_add_ripple(water->grid, &v, 4.0f);
        }
        /* falls into the next case */
    case WATER_COMING_UP:
        GRID->level = GRID->level + GRID->step;
        if (GRID->level >= 1.0f) {
            water->state = WATER_UP;
            GRID->level = 1.0f;
            trigger_set(water->trigger_out, 0);
        }
        break;
    case WATER_STATE_UNUSED:
        break;
    }

    if (water->state == WATER_DOWN) {
        actor->flags |= 8;
        return;
    }
    if (water->state != WATER_UP) {
        if (water->mode == 3) {
            RpGeometry *geometry;
            RwRGBA *colours;
            RwV3d *points;
            float far;
            float near;
            int count;
            int i;

            actor->flags &= ~8;
            actor->class_flags |= 0x40;
            geometry = *(RpGeometry **)((char *)model_first_atomic(actor->anim->clump) + 0x18);
            colours = geometry->preLitLum;
            count = geometry->numVertices;
            points = geometry->morphTarget->verts;
            vector_subtract(&v, &GRID->corner_b, &GRID->corner_a);
            far = vector_length(&v) * (1.0f - GRID->level);
            near = far - water->fade_width > 0.0f ? far - water->fade_width : 0.0f;
            RpGeometryLock(geometry, 8);
            for (i = 0; i < count; i++) {
                float distance = RwV3dLength(&points[i]);

                if (distance < far) {
                    if (near < distance)
                        colours[i].alpha = (distance - near) / (far - near) * 255.0f;
                    else
                        colours[i].alpha = 0;
                } else {
                    colours[i].alpha = 255;
                }
            }
            RpGeometryUnlock(geometry);
        } else {
            if (rand_float_range(0.0f, 1.0f) < GRID->level && water->type != 0x62)
                actor->flags &= ~8;
            else
                actor->flags |= 8;
        }
    } else {
        if (water->type != 0x62)
            actor->flags &= ~8;
    }

    if (!(actor->flags & 8)) {
        water_ripple_step(water->grid, actor->anim->clump, actor->flags & 0x400, water->mode);
        if (water->type == 0x60 || water->type == 0x61) {
            if (water->state != WATER_GOING_DOWN) {
                if (came_up && GRID->sound_a) {
                    actor_sound_stop(GRID->sound_a, 0.0f);
                    GRID->sound_a = 0;
                }
                if (GRID->sound_a == 0)
                    GRID->sound_a = actor_play_sound(water->idle_sound, actor, 0, 0.0f, 0.0f, 0);
            } else {
                if (went_down && GRID->sound_a) {
                    actor_sound_stop(GRID->sound_a, 0.0f);
                    GRID->sound_c = actor_play_sound(water->down_sound, actor, 0, 0.0f, 0.0f, 0);
                }
            }
        }
    } else {
        if (GRID->sound_a) {
            actor_sound_stop(GRID->sound_a, 0.0f);
            GRID->sound_a = 0;
        }
        if (GRID->sound_b) {
            actor_sound_stop(GRID->sound_b, 0.0f);
            GRID->sound_b = 0;
        }
    }
}
