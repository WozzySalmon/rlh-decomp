/* anim_aim_pose 0x19d088: turns a model's aim joint (hierarchy node 0x447) about x by the angle that
 * vec2_rotate_toward turned `facing` toward the target, and blends the upper body's aim-up / aim-down
 * clip (0x116 / 0x117) in by the pitch / 35 degrees. Returns 0 when the pitch was clamped, else 1. */
#include "anim_hierarchy.h"
#include "camera_actor.h"
#include "player.h"
#include "water.h"

int rw_hanim_id_to_index(void *hierarchy, int id);               /* 0x2169c0 */
void *rw_interp_sub_create(void *interp, int index, int a2, int a3);   /* 0x2150b8: args inferred */
void anim_key_quat_read(float *out, char *anim, int index);      /* 0x1d1f58 */
void anim_key_quat_write(float *in, char *anim, int index);      /* 0x1d1fd8 */
void RtQuatRotate(float *quat, float *axis, float angle, int combine);   /* 0x26e0b8 */
void RpHAnimHierarchyUpdateMatrices(void *hierarchy);            /* 0x215e00 */

int anim_aim_pose(AnimState *anim, RwV3d *origin, RwV3d *facing, RwV3d *target)
{
    int result = 1;
    RwV3d dir, face, flat, full;
    float turned, pitch;
    Hierarchy *hier;
    HierarchyRecord *rec;
    float quat[4];
    int node;

    anim_bind_instance = anim->instance;
    if (!anim->instance)
        return 1;
    dir.x = target->x - origin->x;
    dir.y = target->y - origin->y;
    dir.z = target->z - origin->z;
    camera_vu0_normalize(&dir);
    anim_find_frame_by_id(anim, 0x415);
    face = *facing;
    turned = vec2_rotate_toward(&face, &dir, 180.0f);
    hier = anim_hierarchy(anim);
    if (!hier)
        return 1;
    rec = anim_hierarchy_record_find(hier);
    if (rec->upper) {
        float horiz;
        float dot;
        void *clip;

        horiz = vu0_sqrt((target->x - origin->x) * (target->x - origin->x) +
                         (target->z - origin->z) * (target->z - origin->z));
        atan2f(target->y - origin->y, horiz);    /* the result is unused (verified) */
        full.x = target->x - origin->x;
        full.y = target->y - origin->y;
        full.z = target->z - origin->z;
        camera_vu0_normalize(&full);
        flat.x = target->x - origin->x;
        flat.y = 0.0f;
        flat.z = target->z - origin->z;
        camera_vu0_normalize(&flat);
        dot = flat.x * full.x + flat.y * full.y + flat.z * full.z;
        if (dot > 1.0f)
            pitch = 0.0f;
        else
            pitch = acosf(dot);
        pitch = pitch * 57.295776f;
        if (target->y < origin->y)
            pitch = -pitch;
        pitch = pitch / 35.0f;
        if (pitch < -1.0f) {
            pitch = -1.0f;
            result = 0;
        } else if (pitch > 1.0f) {
            pitch = 1.0f;
            result = 0;
        }
        clip = anim_clip_find(anim->group, pitch < 0.0f ? 0x117 : 0x116, 0);
        if (clip) {
            if (!aim_blend_interp)
                aim_blend_interp = rw_interp_sub_create(hier, rw_hanim_id_to_index(hier, 0x447),
                                                        *(int *)hier, 0x24);
            rw_interp_set_anim(aim_blend_interp, clip);
            rw_interp_blend(rec->upper, rec->upper, aim_blend_interp, pitch < 0.0f ? -pitch : pitch);
        }
        hier = rec->upper;
    }
    node = rw_hanim_id_to_index(hier, 0x447);
    anim_key_quat_read(quat, (char *)hier, node);
    RtQuatRotate(quat, unit_axis_x, turned * 57.295776f, 2);
    anim_key_quat_write(quat, (char *)hier, node);
    anim_key_quat_read(quat, (char *)hier, node);
    anim_key_quat_write(quat, (char *)hier, node);
    RpHAnimHierarchyUpdateMatrices(hier);
    return result;
}
