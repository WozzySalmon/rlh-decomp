/* scout_pod_place 0x12bcf0: UNCHECKED (match_check.py: NO MATCH, 60 words differ, ours 202 words, original 202;
 * the body pointer takes s1 where the original has v1, which holds the first VU0 block's readbacks four words
 * lower). The forced match's notes: the pod's own record is one ACTOR_DATA base, each position pointer is a local
 * of its own, the unit vectors work in a declared
 * 16-byte block and (for the heading) in the dead flat's, the landing point is also stored into that block before
 * land, and the frame keeps the 32 bytes the original reserves under land.
 * Lets a grown pod go: detaches it from its host and puts it either on its landing path node or a body radius from
 * the host, facing along the host's heading; scales it by the host, sends it message 0x6d with the landing point,
 * clears flags2 0x10004 and makes the host's owner its owner (counting it in pods_live, with scout_pod_destroy as
 * its destroy hook). */
#include "scout.h"
#include "attach.h"
#include "grid.h"
#include "path.h"
#include "player.h"
#include "scriptent.h"
#include "body.h"
#include "maths.h"

/* The pod's own record from +0x168, of which this function reads one word. */
typedef struct ScoutPodRecord {
    char unknown_00[0x24];
    int land_node;               /* +0x24 is the creature's +0x18c (Creature.field_18c), the path node the pod
                                    lands on, negative for none (verified: scout_spawner_update copies the
                                    spawner's land_node here) */
} ScoutPodRecord;

/* d = *s, one component at a time (the original's vector copies are lwc1/swc1 pairs, not a struct move). */
static __inline__ void v3_set(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* The unit vector of *v on VU0, worked out in the 16-byte block *t, of which the original stores and reads
 * back only three words; the block is filled through t and read back through the local pointer pa.
   The x, z, y order of the readbacks is shape only: it changes which value the scheduler puts in each float. */
static __inline__ void unit_vector(RwV3d *v, float *t)
{
    float *pa;

    pa = t;
    t[0] = v->x;
    pa[1] = v->y;
    pa[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(pa) : "memory");
    v->x = t[0];
    v->z = pa[2];
    v->y = pa[1];
}

/* Keeps the 32 bytes the original's frame reserves under `land`, which no word of its code writes: an
   otherwise unused local would be dropped, and the frame's slots must stay the original's. */
static __inline__ void reserved_block(float *b)
{
    (void)b;
}

void scout_pod_place(Creature *pod, Actor *host)
{
    Actor *p = (Actor *)pod;
    ScoutPodRecord *d = (ScoutPodRecord *)ACTOR_DATA(pod);
    RwV3d spot;
    float pad[8] __attribute__((aligned(16)));
    RwV3d land, here, flat;
    float t[4] __attribute__((aligned(16)));
    RwV3d *pos, *q;

    reserved_block(pad);
    pos = p->attach ? actor_target_position(p->attach) : &p->pos;
    spot.x = pos->x; spot.y = pos->y; spot.z = pos->z;

    if (d->land_node >= 0) {
        PathNode *node = path_node_by_index(d->land_node);

        land.x = node->pos.x; land.y = node->pos.y; land.z = node->pos.z;
    } else {
        /* Reading the body at the head of the arm, rather than beside the radius, keeps the pre-call register
           setup the original has; the cost is that this pointer lands in s1 where the original has v1. */
        Body *body = (Body *)ACTOR_BODY(host);

        q = host->attach ? actor_target_position(host->attach) : &host->pos;
        here.x = q->x; here.y = q->y; here.z = q->z;
        flat.x = spot.x - here.x;
        flat.y = 0.0f;
        flat.z = spot.z - here.z;
        unit_vector(&flat, t);
        {
            float radius = body->radius;

            flat.x *= radius;
            flat.y *= radius;
            flat.z *= radius;
            t[0] = here.x + flat.x;
            t[1] = here.y + flat.y;
            t[2] = here.z + flat.z;
            /* the landing point also goes into `land` (the block's stores stay: the original has both) */
            land.x = t[0];
            land.y = t[1];
            land.z = t[2];
        }
    }

    if (p->attach)
        v3_set(&here, &path_point_position(p->attach)->at);
    else
        v3_set(&here, &p->forward);
    here.y = 0.0f;
    unit_vector(&here, (float *)&flat);   /* the block is the one `flat` had: it is dead here */
    {
        RwMatrix m;

        matrix_from_direction(&m, &here);
        p->model_scale = p->model_scale * host->model_scale;
        actor_detach_from_parent(p);
        actor_set_body_position(p, &spot);
        body_sync_to_actor(p);
        v3_set(&p->right, &m.right);
        v3_set(&p->up, &m.up);
        v3_set(&p->forward, &m.at);
    }
    actor_size_from_model(p);
    actor_grid_move(&actor_grid, p);
    actor_send_message(p, p, 0x6d, (int)&land, 0);
    p->flags2 &= 0xfffefffb;
    if (host && host->owner) {
        Actor *owner = host->owner;
        ScoutSpawnerData *spawner = SCOUT_SPAWNER_DATA(owner);

        /* the original's stores come out owner, then destroy, then pods_live */
        p->destroy = scout_pod_destroy;
        p->owner = owner;
        spawner->pods_live++;
    }
}
