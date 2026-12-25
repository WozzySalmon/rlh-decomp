/* ammo_steer_to_target 0x14c538: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the unit
 * vectors are maths.h's inline VU0 helpers, with their volatile scratch buffer, and the summed direction is a local
 * of the block after the first).
 * The step of a projectile steered at its target (flag 0x400). Asks the target (AMMO_TARGET) for its aim point
 * (message 0x7e), takes the unit vector from the projectile's position (attach point or own) to it, adds the
 * projectile's forward axis (the attach matrix's at row, or its own forward) scaled by the record's heading_weight,
 * normalises the sum, turns the projectile to it with weapon_orient_to_direction when flag 0x100 is set, and
 * writes the step (that direction x speed / 30) to `out`. Returns `out` (verified from the words; the roles
 * inferred). `fwd.x` and `fwd.y` are set inside both arms to keep the original's per-arm x load. */
#include "ammo.h"
#include "attach.h"
#include "maths.h"

/* o = v x k + w. */
static __inline__ void scale_add(RwV3d *o, RwV3d *v, float k, RwV3d *w)
{
    RwV3d p;

    times_vec3_each(&p, v, k);
    add_vec3_each(o, &p, w);
}

RwV3d *ammo_steer_to_target(RwV3d *out, Actor *ammo)
{
    RwV3d pos;
    RwV3d aim;
    RwV3d fwd;
    RwV3d diff;
    AmmoRecord *r = &((Ammo *)ammo)->r;

    copy_vec3(&pos, ammo->attach ? actor_target_position(ammo->attach) : &ammo->pos);
    if (ammo->attach)
        copy_vec3(&fwd, &((RwMatrix *)path_point_position(ammo->attach))->at);
    else
        copy_vec3(&fwd, &ammo->forward);
    actor_send_message(AMMO_TARGET(ammo), ammo, 0x7e, (int)&aim, 0);
    sub_vec3_each(&diff, &aim, &pos);
    vec3_normalize_inline(&diff);
    {
        RwV3d n;

        scale_add(&n, &fwd, r->heading_weight, &diff);
        vec3_normalize_inline(&n);
        {
            RwV3d step;

            times_vec3_each(&step, &n, r->speed * 0.033333335f);
            if (r->flags & 0x100)
                weapon_orient_to_direction(ammo, &n);
            copy_vec3(out, &step);
        }
    }
    return out;
}
