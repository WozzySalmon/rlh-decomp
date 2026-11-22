/* ammo_steer_to_target 0x14c538: UNCHECKED (match_check.py: NO MATCH, 26 words differ, ours 137 words, original
 * 137; scaled and the second VU0 buffer sit in separate blocks so the frame is 16 bytes larger (sp-176 vs sp-160),
 * out/r still swap s2/s1, and the fwd.z store follows the message argument moves).
 * The step of a projectile steered at its target (flag 0x400). Asks the target (AMMO_TARGET) for its aim point
 * (message 0x7e), takes the unit vector from the projectile's position (attach point or own) to it, adds the
 * projectile's forward axis (the attach matrix's at row, or its own forward) scaled by the record's f54,
 * normalises the sum, turns the projectile to it with weapon_orient_to_direction when flag 0x100 is set, and
 * writes the step (that direction x speed / 30) to `out`. Returns `out` (verified from the words; the roles
 * inferred). `fwd.x` and `fwd.y` are set inside both arms to keep the original's per-arm x load. */
#include "ammo.h"
#include "attach.h"
#include "maths.h"

RwV3d *ammo_steer_to_target(RwV3d *out, Actor *ammo)
{
    RwV3d pos;
    RwV3d aim;
    RwV3d fwd;
    RwV3d diff;
    RwV3d n __attribute__((aligned(16)));
    RwV3d *p;
    AmmoRecord *r = &((Ammo *)ammo)->r;
    float s, k;

    if (ammo->attach)
        p = actor_target_position(ammo->attach);
    else
        p = &ammo->pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    if (ammo->attach) {
        p = (RwV3d *)((char *)path_point_position(ammo->attach) + 32);
        fwd.x = p->x;
        fwd.y = p->y;
    } else {
        p = &ammo->forward;
        fwd.x = p->x;
        fwd.y = p->y;
    }
    fwd.z = p->z;
    actor_send_message(AMMO_TARGET(ammo), ammo, 0x7e, (int)&aim, 0);
    diff.x = aim.x - pos.x;
    diff.y = aim.y - pos.y;
    diff.z = aim.z - pos.z;
    {
        float *pn = (float *)&n;
        pn[0] = diff.x;
        pn[1] = diff.y;
        pn[2] = diff.z;
        VU0_NORMALIZE_AT(pn);
        diff.x = pn[0];
        diff.y = pn[1];
        diff.z = pn[2];
    }
    /* nudge: separate scaled and VU0 buffer blocks keep the scaled.x store alive and match the entire
     * scaled-vector and sum schedule/registers, at the cost of a 16-byte larger frame. */
    {
        RwV3d scaled __attribute__((aligned(16)));
        s = r->f54;
        scaled.x = s * fwd.x;
        scaled.y = s * fwd.y;
        scaled.z = s * fwd.z;
        n.x = scaled.x + diff.x;
        n.y = scaled.y + diff.y;
        n.z = scaled.z + diff.z;
    }
    {
        float buf[4] __attribute__((aligned(16)));
        float *pw = buf;
        pw[0] = n.x;
        pw[1] = n.y;
        pw[2] = n.z;
        VU0_NORMALIZE_AT(pw);
        n.x = pw[0];
        n.y = pw[1];
        n.z = pw[2];
    }
    {
        RwV3d step;
        k = r->speed * 0.033333335f;
        step.x = k * n.x;
        step.y = k * n.y;
        step.z = k * n.z;
        if (r->flags & 0x100)
            weapon_orient_to_direction(ammo, &n);
        out->x = step.x;
        out->y = step.y;
        out->z = step.z;
    }
    return out;
}
