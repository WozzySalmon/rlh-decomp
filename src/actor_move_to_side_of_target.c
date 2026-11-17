/* actor_move_to_side_of_target 0x199eb8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since
 * the three identity copies share one no-unit asm and a tied write of t.x with px as an extra input puts the t.x
 * load in its original clock).
 * Moves the actor to a point beside the target: the target's position plus
 * `side` (x, z used) turned into the ACTOR's own frame (its forward axis, or the path point's third row when
 * attached). Returns 1 at once if the actor is already nearer the target (flat) than the offset's length;
 * otherwise sets the move point (+0x280) and, by mode, turns toward it (0), walks (1, within `radius`) or runs
 * (2); returns that step's result, 0 for another mode. (verified from the disassembly; the "strafe" role is
 * inferred) */
#include "npc.h"
#include "attach.h"

int actor_move_to_side_of_target(Actor *actor, Actor *target, RwV3d *side, int mode, float radius)
{
    RwV3d t, d, fwd, right, off, dest;
    RwV3d *pos, *src;
    RwMatrix *m;
    RwV3d *mt;
    float dx, dz, ox, oz, fx, a, b, c, e, g, h;
    register float pz asm("$f3");
    register float px asm("$f0");

    pos = target->attach ? actor_target_position(target->attach) : &target->pos;
    t.x = pos->x;
    t.y = pos->y;
    t.z = pos->z;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pz = pos->z;
    px = pos->x;
    dx = px - t.x;
    dz = pz - t.z;
    d.y = pos->y - t.y;
    d.x = dx;
    d.z = dz;
    if (dx * dx + dz * dz < side->x * side->x + side->z * side->z)
        return 1;
    if (actor->attach) {
        m = path_point_position(actor->attach);
        {
            register float fx asm("$f1");

            fx = m->at.x;
            fwd.x = fx;
        }
        src = &m->at;
    } else {
        {
            register float fx asm("$f1");

            fx = actor->forward.x;
            fwd.x = fx;
        }
        src = &actor->forward;
    }
    fwd.y = src->y;
    fwd.z = src->z;
    if (actor->attach) {
        m = path_point_position(actor->attach);
        a = m->right.x;
        b = m->right.y;
        c = m->right.z;
        right.x = -a;
        right.y = -b;
        right.z = -c;
    } else {
        src = &actor->right;
        e = src->x;
        g = src->y;
        h = src->z;
        right.x = -e;
        right.y = -g;
        right.z = -h;
    }
    {
        /* nudge: this block's values belong in the original's FPRs; pins emit no instruction. */
        register float sx asm("$f0");
        register float sz asm("$f3");
        register float fz asm("$f1");
        register float nx asm("$f2");
        register float fx2 asm("$f7");
        register float pz asm("$f8");
        register float px asm("$f0");
        register float ty asm("$f4");
        register float nxz asm("$f2");
        register float oy asm("$f5");
        register float zfx asm("$f3");
        register float tz asm("$f1");
        register float oz2 asm("$f0");
        register float tx asm("$f6");
        register float dy asm("$f4");
        register float ox2 asm("$f2");
        register float dz2 asm("$f1");
        register float dx2 asm("$f6");
        register float reload asm("$f0");
        register float fx2b asm("$f7");
        register float szb asm("$f3");
        register float fzb asm("$f1");

        sz = side->z;
        sx = side->x;
        fz = fwd.z;
        nx = -sx;
        fx2 = fwd.x;
        pz = sz * fz;
        px = sx * fx2;
        fzb = fz;
        fx2b = fx2;
        szb = sz;
        /* nudge: the three identity copies share one no-unit asm, which gives the loads the original's clocks. */
        asm("" : "=f"(fzb), "=f"(fx2b), "=f"(szb) : "0"(fzb), "1"(fx2b), "2"(szb));
        nxz = nx * fzb;
        /* nudge: a tied write of t.x with px as an extra input holds the t.x load until its original clock. */
        asm("" : "=m"(t.x) : "0"(t.x), "f"(px));
        tx = t.x;
        ty = t.y;
        off.y = 0.0f;
        oy = off.y;
        oz2 = px + pz;
        tz = t.z;
        mt = &ACTOR_MOVE_TARGET(actor);
        off.z = oz2;
        dz2 = tz + oz2;
        zfx = szb * fx2b;
        ox2 = nxz + zfx;
        off.x = ox2;
        dx2 = tx + ox2;
        mt->x = dx2;
        dy = ty + oy;
        mt->y = dy;
        dest.y = dy;
        dest.z = dz2;
        dest.x = dx2;
        asm volatile("" ::: "memory");
        reload = dest.z;
        mt->z = reload;
    }

    if (mode == 0)
        return actor_turn_toward_point(actor, mt, 0);
    if (mode == 1)
        return path_step_walk(actor, mt, radius);
    if (mode == 2)
        return path_step_run(actor, (PathNode *)mt, radius);
    return 0;
}
