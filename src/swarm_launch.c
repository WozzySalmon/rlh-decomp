/* swarm_launch 0x144238: UNCHECKED (match_check.py: NO MATCH, 15 words differ, ours 206 words, original 206;
 * vu0_norm's u_long128 buf lands at 192(sp) instead of reusing prod's 112(sp), so the frame is 16 bytes larger
 * (sp-288 vs sp-272); sharing 112(sp) drops prod.x's store).
 * State 1 of a swarm member: the launch (verified from the disassembly; roles inferred). Starts clip 84 (once) if
 * it is not the current clip. While it is below the hive's height (the hive's y + the member's scale + half its
 * +0x1a0) it climbs by its speed (+0x198) and the step reports not done. It asks its target (+0x27c) for its
 * position (message 0x7e) and turns flat toward it: the new facing is the unit vector of (10 x the forward axis +
 * the flat unit direction to the target) until the forward axis is within the cosine 0.999 of the direction
 * (0x3f7fbe77, verified), when the turn is done. Returns 1 when it neither climbed this step nor still had to
 * turn, else 0. */
#include "vermin.h"
#include "attach.h"
#include "maths.h"
#include "player.h"
#include "boss.h"

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void scale_add(RwV3d *out, RwV3d *a, float s, RwV3d *b)
{
    RwV3d prod __attribute__((aligned(16)));

    prod.x = a->x * s;
    prod.y = a->y * s;
    prod.z = a->z * s;
    out->x = prod.x + b->x;
    out->y = prod.y + b->y;
    out->z = prod.z + b->z;
}

static __inline__ void vu0_norm(RwV3d *v)
{
    /* nudge: u_long128 keeps t[1]/t[2] register-based (4(v0)/8(v0)) and keeps prod.x's store alive, matching
     * every instruction, register and schedule, at the cost of a 16-byte larger frame (buf at 192(sp), not
     * 112(sp)). */
    u_long128 buf;
    float *t = (float *)&buf;

    t[0] = v->x;
    t[1] = v->y;
    t[2] = v->z;
    VU0_NORMALIZE_AT(t);
    v->x = t[0];
    v->y = t[1];
    v->z = t[2];
}

int swarm_launch(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d cur, origin, hive, tpos;
    RwV3d dir;
    /* The aligned VU0 block for dir and the forward-axis copy share one stack slot, as in the original. */
    union { u_long128 b; RwV3d v; } axis;
    RwV3d face;
    RwV3d *p;
    int done = 1;
    int turned = 1;
    float limit;

    if (*(int *)((char *)actor->anim + 16) != 84)
        actor_start_clip(actor, 84, 1);
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    cur.x = p->x;
    cur.y = p->y;
    cur.z = p->z;
    origin.x = cur.x;
    origin.y = cur.y;
    origin.z = cur.z;
    p = (*(Actor **)(d + 0x24))->attach ? actor_target_position((*(Actor **)(d + 0x24))->attach)
                                        : &(*(Actor **)(d + 0x24))->pos;
    hive.x = p->x;
    hive.y = p->y;
    hive.z = p->z;
    hive.y = hive.y + *(float *)(d + 0x34);
    limit = hive.y + *(float *)(d + 0x38) * 0.5f;
    if (cur.y < limit) {
        cur.y = cur.y + *(float *)(d + 0x30);
        actor_set_body_position(actor, &cur);
        done = 0;
    }
    actor_send_message(((Vermin *)actor)->attack_target, actor, 126, (int)&tpos, 0);
    tpos.y = cur.y;
    dir.x = tpos.x - cur.x;
    dir.y = tpos.y - cur.y;
    dir.z = tpos.z - cur.z;
    {
        float *t = (float *)&axis;

        t[0] = dir.x;
        t[1] = dir.y;
        t[2] = dir.z;
        VU0_NORMALIZE_AT(t);
        dir.x = t[0];
        dir.y = t[1];
        dir.z = t[2];
    }
    if (actor->attach) {
        copy_vec3(&axis.v, &((RwMatrix *)path_point_position(actor->attach))->at);
    } else {
        copy_vec3(&axis.v, &actor->forward);
    }
    if (axis.v.x * dir.x + axis.v.y * dir.y + axis.v.z * dir.z < 0.999f) {
        scale_add(&face, &axis.v, 10.0f, &dir);
        vu0_norm(&face);
        turned = 0;
        {
            RwMatrix mat;

            matrix_from_direction(&mat, &face);
            copy_vec3(&actor->right, &mat.right);
            copy_vec3(&actor->up, &mat.up);
            copy_vec3(&actor->forward, &mat.at);
        }
    }
    return done && turned;
}
