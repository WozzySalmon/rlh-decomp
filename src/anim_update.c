/* anim_update 0x1c0ad8: one update of an actor's animation (the port's
 * animation-rules.md): frame animations, then the interpolated clip
 * (crossfades and the upper layer included) by rate x 1/30 s, root
 * motion as the root frame's move since the last update turned by the
 * group's model frame, and the frame counters. `moved` gets the root
 * motion; `report` flags: 1 moved is set, 2 the group has root motion,
 * 4 (open). */
#include "anim.h"

typedef struct FrameAnim { char unknown_00[0x04]; float duration, time; } FrameAnim;  /* inferred */

void rw_frameanim_for_each_animation(void *clump, void *callback, FrameAnim **data);
void rw_frameanim_update_clump(void *clump, float dt);
int anim_root_sample(AnimState *anim);
void anim_crossfade_weight(AnimState *anim);
void anim_rebind_if_pending(AnimState *anim);
unsigned int anim_step_locomotion(AnimState *anim);
void anim_upper_weight(AnimState *anim);
void anim_upper_update(AnimState *anim);
void anim_advance(AnimState *anim, int a1, float dt, float upper_dt);

/* The root's move since the last sample, in the group's model frame. */
static void root_move(AnimState *anim, RwV3d *out)
{
    float dx, dy, dz;
    float (*m)[4];

    *out = anim->root_pos;
    anim_root_sample(anim);
    dz = anim->root_pos.z - out->z;
    dy = anim->root_pos.y - out->y;
    dx = anim->root_pos.x - out->x;
    m = model_groups[anim->group].frame;
    out->x = dx * m[0][0] + dy * m[1][0] + dz * m[2][0];
    out->y = dx * m[0][1] + dy * m[1][1] + dz * m[2][1];
    out->z = dx * m[0][2] + dy * m[1][2] + dz * m[2][2];
}

void anim_update(AnimState *anim, RwV3d *moved, unsigned char *report)
{
    ModelGroup *g;
    float dt, upper_dt, scale;

    *report = 0;
    if (!anim->clump || !anim->group)
        return;
    g = &model_groups[anim->group];

    if (g->frame_anims && anim->playing && !(anim->mode & ANIM_CROSSFADE_BIND)) {
        dt = anim->rate * FRAME_TIME;
        if ((anim->mode & ANIM_FRAME_LIMIT) && dt != FRAME_TIME) {
            FrameAnim *a;

            rw_frameanim_for_each_animation(anim->clump, frameanim_take_first, &a);
            if (a->time < a->duration && a->duration < a->time + dt)
                dt = a->duration - a->time;
        }
        anim->mode &= ~ANIM_BOUND;
        rw_frameanim_update_clump(anim->clump, dt);
        if (anim->root_frame) {
            root_move(anim, moved);
            *report |= 1;
        }
    }

    if (g->interp || g->root_motion) {
        if (!anim->playing)
            goto stopped;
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
        anim_advance(anim, 0, dt, upper_dt);
        if (g->root_motion && anim->root_frame && !(anim->mode & ANIM_CROSSFADE_BIND)) {
            *report |= 2;
            if (dt == 0.0f) {
                anim->root_pos.x = anim->root_pos.x - anim->root_pos.x;
                anim->root_pos.y = anim->root_pos.y - anim->root_pos.y;
                anim->root_pos.z = anim->root_pos.z - anim->root_pos.z;
            } else {
                scale = g->scale * anim->root_scale;
                root_move(anim, moved);
                moved->x *= scale;
                moved->y *= scale;
                moved->z *= scale;
                *report |= 1;
            }
        }
    }

    if (!anim->playing)
        goto stopped;
    if ((anim->mode & ANIM_FROM_END) || anim->rate < 0.0f)
        anim->frame--;
    else if (!(anim->mode & ANIM_CROSSFADE_BIND))
        anim->frame++;
    if (anim->mode & ANIM_LOOP_FLAG)
        *report |= 4;
    if ((anim->mode & ANIM_STOP_AT_LOOP) && anim->frame == anim->record->loop_frame)
        anim->playing = 0;
    goto upper;

stopped:
    if (anim->root_frame)
        *report |= 2;
    *report |= 4;

upper:
    if (anim->upper_playing) {
        if (anim->rate < 0.0f)
            anim->upper_frame--;
        else
            anim->upper_frame++;
    }
}
