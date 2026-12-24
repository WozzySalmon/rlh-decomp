/* anim_update 0x1c0ad8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the root's move goes
 * through whole-vector inline helpers that take the matrix first, and three prototypes were wrong).
 * One update of an actor's animation (the port's animation-rules.md): frame animations, then the
 * interpolated clip (crossfades and the upper layer included) by rate x 1/30 s, root motion as the root frame's move
 * since the last update turned by the group's model frame, and the frame counters. `moved` gets the root motion;
 * `report` flags: 1 moved is set, 2 the group has root motion, 4 (open). */
#include "anim_hierarchy_types.h"
#include "anim.h"
#include "renderware.h"

static __inline__ void vector_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void vector_scale(RwV3d *o, RwV3d *v, float s)
{
    float x = v->x * s;
    float y = v->y * s;
    float z = v->z * s;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void vector_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    o->x = x;
    o->y = y;
    o->z = z;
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

static __inline__ void vector_reset(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void vector_times(RwV3d *o, float s, RwV3d *v)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

/* The way from `from` to `to`, left in *delta, and in *o turned by a model's axis matrix. */
static __inline__ void frame_move(RwV3d *o, RwMatrix *m, RwV3d *delta, RwV3d *to, RwV3d *from)
{
    RwV3d turned;
    RwV3d xy;
    RwV3d dx;
    RwV3d dy;
    RwV3d dz;

    vector_subtract(delta, to, from);
    vector_times(&dx, delta->x, &m->right);
    vector_times(&dy, delta->y, &m->up);
    vector_add(&xy, &dx, &dy);
    vector_times(&dz, delta->z, &m->at);
    vector_add(&turned, &xy, &dz);
    vector_copy(o, &turned);
}

void anim_update(AnimState *anim, RwV3d *moved, unsigned char *report)
{
    RwV3d move;
    RwV3d delta;
    RwV3d turned;
    ModelRecord *group;
    float dt;
    float upper_dt;
    void *clump;

    *report = 0;
    clump = anim->clump;
    if (!clump || !anim->group)
        return;
    group = model_records + anim->group;
    if (group->frame_anims && anim->playing && !(anim->mode & ANIM_CROSSFADE_BIND)) {
        dt = anim->rate * FRAME_TIME;
        if ((anim->mode & ANIM_FRAME_LIMIT) && dt != FRAME_TIME) {
            FrameAnim *first;

            rw_frameanim_for_each_animation(clump, frameanim_take_first, &first);
            if (first->time < first->duration && first->time + dt > first->duration)
                dt = first->duration - first->time;
        }
        anim->mode &= ~ANIM_BOUND;
        rw_frameanim_update_clump(clump, dt);
        if (anim->root_frame) {
            vector_copy(moved, &anim->root_pos);
            anim_root_sample(anim);
            frame_move(&turned, (RwMatrix *)model_records[anim->group].frame, &delta, &anim->root_pos, moved);
            vector_copy(&move, &turned);
            vector_copy(moved, &move);
            *report |= 1;
        }
    }
    if (group->interp || group->root_motion) {
        if (anim->playing) {
            dt = anim->rate * FRAME_TIME;
            if (anim->mode & ANIM_CROSSFADE) {
                if ((float)anim->frame < 4.0f) {
                    dt = 0.0f;
                    anim_crossfade_weight(anim);
                    if (anim->mode & ANIM_CROSSFADE_BIND)
                        anim->frame++;
                } else {
                    anim_rebind_if_pending(anim);
                    if (anim->mode & ANIM_CROSSFADE_BIND) {
                        dt = 0.0f;
                        anim->frame++;
                    }
                }
            } else if (anim->mode & ANIM_CROSSFADE_BIND) {
                dt = 0.0f;
                anim->frame = anim_step_locomotion(anim);
            }
            upper_dt = anim->rate * FRAME_TIME;
            if (anim->upper_mode & ANIM_UPPER_BLEND) {
                if ((float)anim->upper_frame < 4.0f) {
                    upper_dt = 0.0f;
                    anim_upper_weight(anim);
                } else {
                    anim_upper_update(anim);
                }
            }
            anim_advance(anim, dt, 0, upper_dt);
            if (group->root_motion && anim->root_frame && !(anim->mode & ANIM_CROSSFADE_BIND)) {
                *report |= 2;
                if (dt != 0.0f) {
                float scale = group->scale * anim->root_scale;

                vector_copy(moved, &anim->root_pos);
                anim_root_sample(anim);
                frame_move(&turned, (RwMatrix *)model_records[anim->group].frame, &delta, &anim->root_pos, moved);
                vector_copy(&move, &turned);
                vector_scale(moved, &move, scale);
                *report |= 1;
                } else {
                    vector_reset(&anim->root_pos, &anim->root_pos, &anim->root_pos);
                }
            }
        }
    }
    if (anim->playing) {
        if ((anim->mode & ANIM_FROM_END) || anim->rate < 0.0f)
            anim->frame--;
        else if (!(anim->mode & ANIM_CROSSFADE_BIND))
            anim->frame++;
        if (anim->mode & ANIM_LOOP_FLAG)
            *report |= 4;
        if ((anim->mode & ANIM_STOP_AT_LOOP) && anim->frame == anim->record->loop_frame)
            anim->playing = 0;
    } else {
        if (anim->root_frame)
            *report |= 2;
        *report |= 4;
    }
    if (anim->upper_playing) {
        if (anim->rate < 0.0f)
            anim->upper_frame--;
        else
            anim->upper_frame++;
    }
}
