/* anim_aim_pose 0x19d088: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since every
 * vector is a 16-byte frame block a VU0 operand is reached through, the elevation is its own variable, and the two
 * early exits are the enclosing ifs: a `return result` there adds two words).
 * Turns a model's aim joint (hierarchy node 0x447) about x by the angle that
 * vec2_rotate_toward turned `facing` toward the target, and blends the upper body's aim-up / aim-down
 * clip (0x116 / 0x117) in by the pitch / 35 degrees. Returns 0 when the pitch was clamped, else 1.
 *
 * The shape the original's words need (verified: they are its instructions): every vector lives in a
 * 16-byte block of the frame (`AIM_BLOCK`, 16-byte aligned, 4 floats) that a VU0 operand is read and
 * written through, with the pointer in a register: the direction's block (sp+0x10) is reused for the copy of
 * `facing` and for the joint's quaternion (the last one shares the slot the elevation's `full` vector used).
 * The elevation's own dy is a variable of its own (`elev`) set before the horizontal distance, because the
 * atan2f argument goes to f12 there; the dx/dy/dz the two unit vectors are built from are then computed
 * again after the atan2f call. The degrees are `deg` and the /35 share `pitch`, so the
 * degrees stay in the acosf call's own register and `pitch` gets the callee-saved one. `fabsf` is the
 * blend's weight. */
#include "anim_hierarchy.h"
#include "camera_actor.h"
#include "player.h"
#include "water.h"
#include "renderware.h"
#include "anim.h"
#include "anim_hierarchy_types.h"

OWN(0x410224, Hierarchy *aim_blend_interp);

/* One VU0 operand's 16-byte frame block (16-byte aligned, 4 floats). The original reaches it through a
 * pointer register (`pa`/`bp` below), so its y and z words are stored off that register while the x word is
 * stored off sp. */
#define AIM_BLOCK(name) struct { long align8[0]; float v[4]; } name __attribute__((aligned(16)))

/* The unit vector of the block BLK on VU0, in place (no fourth word is written, as the original does not). */
#define AIM_UNIT(pa, blk)                               \
    __asm__ __volatile__(                               \
        "lqc2 $vf5, 0(%1)\n\t"                          \
        "vmul.xyz $vf4, $vf5, $vf5\n\t"                 \
        "vaddy.x $vf4, $vf4, $vf4\n\t"                  \
        "vaddz.x $vf4, $vf4, $vf4\n\t"                  \
        "vrsqrt Q, $vf0w, $vf4x\n\t"                    \
        "vwaitq\n\t"                                    \
        "vmulq.xyz $vf5, $vf5, Q\n\t"                   \
        "vnop\n\t"                                      \
        "sqc2 $vf5, 0(%1)\n\t"                          \
        : "=m"(blk) : "r"(pa), "0"(blk))

int anim_aim_pose(AnimState *anim, RwV3d *origin, RwV3d *facing, RwV3d *target)
{
    int result = 1;
    RwV3d dir;
    AIM_BLOCK(block);
    float *pa;
    float turned, pitch;
    Hierarchy *hier;
    HierarchyRecord *rec;
    void *clip;

    anim_bind_instance = anim->instance;
    if (anim->instance) {
        pa = block.v;
        dir.x = target->x - origin->x;
        dir.y = target->y - origin->y;
        dir.z = target->z - origin->z;
        block.v[0] = dir.x;
        pa[1] = dir.y;
        pa[2] = dir.z;
        AIM_UNIT(pa, block);
        dir.x = block.v[0];
        dir.y = pa[1];
        dir.z = pa[2];
        anim_find_frame_by_id(anim, 0x415);
        block.v[0] = facing->x;
        block.v[1] = facing->y;
        block.v[2] = facing->z;
        turned = vec2_rotate_toward((RwV3d *)pa, &dir, 180.0f);
        hier = anim_hierarchy(anim);
        if (hier) {
            rec = anim_hierarchy_record_find(hier);
            if (rec->upper) {
                AIM_BLOCK(full);
                AIM_BLOCK(flat);
                AIM_BLOCK(t);
                float *bp;
                float horiz, elev, dx, dy, dz, dot, angle, deg;

                elev = target->y;
                elev -= origin->y;
                horiz = vu0_sqrt((target->x - origin->x) * (target->x - origin->x) +
                                 (target->z - origin->z) * (target->z - origin->z));
                atan2f(elev, horiz);    /* the result is unused (verified) */
                dx = target->x - origin->x;
                dy = target->y - origin->y;
                dz = target->z - origin->z;
                bp = t.v;
                full.v[0] = dx;
                full.v[1] = dy;
                full.v[2] = dz;
                flat.v[0] = dx;
                flat.v[1] = 0.0f;
                flat.v[2] = dz;
                t.v[0] = full.v[0];
                bp[1] = full.v[1];
                bp[2] = full.v[2];
                AIM_UNIT(bp, t);
                full.v[0] = t.v[0];
                full.v[1] = bp[1];
                full.v[2] = bp[2];
                t.v[0] = flat.v[0];
                bp[1] = flat.v[1];
                bp[2] = flat.v[2];
                AIM_UNIT(bp, t);
                flat.v[0] = t.v[0];
                flat.v[1] = bp[1];
                flat.v[2] = bp[2];
                dot = flat.v[0] * full.v[0] + flat.v[1] * full.v[1] + flat.v[2] * full.v[2];
                angle = dot > 1.0f ? 0.0f : acosf(dot);
                deg = angle * 57.295776f;
                if (target->y < origin->y)
                    deg = -deg;
                pitch = deg / 35.0f;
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
                    rw_interp_blend(rec->upper, rec->upper, aim_blend_interp, __builtin_fabsf(pitch));
                }
                hier = rec->upper;
            }
            {
                AIM_BLOCK(quat);
                int node;

                node = rw_hanim_id_to_index(hier, 0x447);
                anim_key_quat_read(quat.v, (char *)hier, node);
                RtQuatRotate(quat.v, unit_axis_x, turned * 57.295776f, 2);
                anim_key_quat_write(quat.v, (char *)hier, node);
                anim_key_quat_read(quat.v, (char *)hier, node);
                anim_key_quat_write(quat.v, (char *)hier, node);
                RpHAnimHierarchyUpdateMatrices(hier);
            }
        }
    }
    return result;
}
