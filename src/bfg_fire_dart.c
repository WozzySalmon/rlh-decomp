/* bfg_fire_dart 0x106b50: Fires one dart burst (mode 1) when the charge is at least 1 / darts_per_charge: aims along
 * the forward axis (the attach point's, else the actor's) flattened to the ground plane and normalised on VU0, builds
 * a matrix looking along it, places the dart gun (data +0xa0) with it at the position of model frame 2, lowers the
 * charge by that share, hitscans with the gun and the dart record (0x411580) at the player (controlled_actor) and
 * enters state 1 (verified: disassembly; roles inferred).
 * Written this way to match: the facing vector is copied whole by an inline helper in both arms of the attach test
 * (GCC merges the y and z tails, and x lands in $f1). */
#include "bfg.h"
#include "gameplay.h"
#include "attach.h"
#include "weapon.h"
#include "camera_actor.h"

void bfg_fire_dart(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwV3d pos;
    RwV3d direction;
    RwV3d up;
    RwV3d unit __attribute__((aligned(16)));
    RwV3d *v;
    Actor *gun;
    float cost;

    if (!(d->charge < 1.0f / (float)d->darts_per_charge)) {
        bfg_bone_position(&pos, actor, 2);
        if (actor->attach)
            copy_vec3(&direction, &((RwMatrix *)path_point_position(actor->attach))->at);
        else
            copy_vec3(&direction, &actor->forward);
        set_vec3(&up, 0.0f, 1.0f, 0.0f);
        direction.y = 0.0f;
        v = &unit;
        {
            RwV3d *u = v;

            u->x = direction.x;
            u->y = direction.y;
            u->z = direction.z;
        }
        vu0_normalize_in_place(v);
        {
            RwV3d *u = v;

            direction.x = u->x;
            direction.y = u->y;
            direction.z = u->z;
        }
        {
        RwMatrix matrix;

        actor_matrix_look_along(&matrix, &direction, &up);
        gun = d->dart_gun;
        copy_vec3(&gun->right, &matrix.right);
        gun->flags |= ACTOR_MOVED;
        copy_vec3(&gun->up, &matrix.up);
        copy_vec3(&gun->forward, &matrix.at);
        copy_vec3(&gun->pos, &pos);
        }
        cost = 1.0f / (float)d->darts_per_charge;
        d->charge = d->charge - cost;
        weapon_hitscan((Weapon *)gun, &pos, &direction, controlled_actor, (int)&bfg_dart_record);
        ACTOR_STATE(actor) = 1;
    }
}
