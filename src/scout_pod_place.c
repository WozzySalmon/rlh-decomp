/* scout_pod_place 0x12bcf0: lets a grown pod go: detaches it from its host and puts it either on its landing path node or a body radius from the host, facing along the host's heading; scales it by the host, sends it message 0x6d with the landing point, clears flags2 0x10004 and makes the host's owner its owner (counting it in pods_live, with scout_pod_destroy as its destroy hook). */
#include "scout.h"
#include "attach.h"
#include "grid.h"
#include "path.h"
#include "player.h"
#include "camera_actor.h"
#include "scriptent.h"
#include "body.h"

void scout_pod_place(Creature *pod, Actor *host)
{
    Actor *p = (Actor *)pod;
    RwV3d spot, land, here, flat, dir;
    RwMatrix m;
    RwV3d *q;
    RwV3d tmp;
    RwMatrix *am;

    q = p->attach ? actor_target_position(p->attach) : &p->pos;
    spot.x = q->x; spot.y = q->y; spot.z = q->z;

    if (pod->field_18c >= 0) {
        PathNode *node = path_node_by_index(pod->field_18c);

        land.x = node->pos.x; land.y = node->pos.y; land.z = node->pos.z;
    } else {
        q = host->attach ? actor_target_position(host->attach) : &host->pos;
        here.x = q->x; here.y = q->y; here.z = q->z;
        flat.x = spot.x - here.x;
        flat.y = 0.0f;
        flat.z = spot.z - here.z;
        camera_vu0_normalize(&flat);
        {
            float radius = ((Body *)ACTOR_BODY(host))->radius;

            tmp.x = flat.x * radius; tmp.y = flat.y * radius; tmp.z = flat.z * radius;
            land.x = here.x + tmp.x; land.y = here.y + tmp.y; land.z = here.z + tmp.z;
        }
    }

    if (p->attach) {
        am = path_point_position(p->attach);
        dir.x = am->at.x; dir.y = am->at.y; dir.z = am->at.z;
    } else {
        dir.x = p->forward.x; dir.y = p->forward.y; dir.z = p->forward.z;
    }
    dir.y = 0.0f;
    camera_vu0_normalize(&dir);
    matrix_from_direction(&m, &dir);

    p->model_scale = p->model_scale * host->model_scale;
    actor_detach_from_parent(p);
    actor_set_body_position(p, &spot);
    body_sync_to_actor(p);
    p->right = m.right;
    p->up = m.up;
    p->forward = m.at;
    actor_size_from_model(p);
    actor_grid_move(&actor_grid, p);
    actor_send_message(p, p, 0x6d, (int)&land, 0);
    p->flags2 &= 0xfffefffb;
    if (host && host->owner) {
        Actor *owner = host->owner;

        p->owner = owner;
        p->destroy = scout_pod_destroy;
        SCOUT_SPAWNER_DATA(owner)->pods_live++;
    }
}
