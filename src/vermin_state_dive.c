/* vermin_state_dive 0x143018: The three matrix rows are copied by one inlined component-wise helper whose x and y are
 * read into temps first (copy_vec3). A diving vermin. The timer counts down 1/30 a update; while the player
 * (controlled_actor) is in sight the vermin steps `speed` units straight at it and faces along that direction
 * (matrix_from_direction); within 1.5 of it, the speed is zeroed and the timer set to 0.25. The vermin is deleted once
 * the timer is 0 or below (verified from the disassembly).
 * Written this way to match: the caller computes the step block's pointer into a local passed to the VU0 helper, and
 * the asm leaves $2 off its clobbers, so the pointer takes v0 and the stack floats keep the original's registers. */
#include "vermin.h"
#include "attach.h"
#include "cone.h"
#include "player.h"
#include "system.h"

/* Stays here: the original's stack frame (sp offsets in the comments). */
/* the vermin's own record (+0x168) as this function reads it (verified offsets) */
typedef struct DiveData {
    int model_swap;              /* +0x00 (+0x168) Vermin.model_swap */
    int section;                 /* +0x04 (+0x16c) Vermin.section */
    char unknown_08[0x04];       /* +0x08 not read here */
    int template_type;           /* +0x0c (+0x174) Vermin.template_type */
    char unknown_10[0x04];       /* +0x10 not read here */
    int start_health;            /* +0x14 (+0x17c) Vermin.start_health */
    unsigned int max_health;     /* +0x18 (+0x180) Vermin.max_health */
    int armour;                  /* +0x1c (+0x184) Vermin.armour */
    float timer;                 /* +0x20 */
    Actor *owner_creature;       /* +0x24 (+0x18c) Vermin.owner_creature */
    float orbit_angle;           /* +0x28 (+0x190) Vermin.orbit_angle */
    float orbit_step;            /* +0x2c (+0x194) Vermin.orbit_step */
    float speed;                 /* +0x30 */
} DiveData;

typedef struct DiveFrame {
    RwV3d from;                  /* +0x00 the vermin's position */
    float pad_0c;
    RwV3d to;                    /* +0x10 the player's position */
    float pad_1c;
    RwV3d forward;               /* +0x20 the vermin's heading, copied and never read */
    float pad_2c;
    RwV3d delta;                 /* +0x30 to - from, then the unit direction */
    float pad_3c;
    float step[4] __attribute__((aligned(16)));   /* +0x40 the step; also the block the VU0 length reads */
    RwMatrix m;                  /* +0x50 */
} DiveFrame;

void vermin_state_dive(Actor *self)
{
    Actor *actor = self;
    DiveData *d = (DiveData *)ACTOR_DATA(self);
    Actor *player = controlled_actor;
    DiveFrame F;
    RwV3d *p, *tp, *fw;
    float len;
    float *pa;

    d->timer = d->timer - 0.033333335f;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    F.from.x = p->x; F.from.y = p->y; F.from.z = p->z;
    tp = player->attach ? actor_target_position(player->attach) : &player->pos;
    F.to.x = tp->x; F.to.y = tp->y; F.to.z = tp->z;
    if (line_of_sight(actor, player, 1, 0)) {
        if (actor->attach) {
            RwV3d *src = &path_point_position(actor->attach)->at;
            fw = &actor->forward;
            F.forward.x = src->x; F.forward.y = src->y; F.forward.z = src->z;
        } else {
            fw = &actor->forward;
            F.forward.x = fw->x; F.forward.y = fw->y; F.forward.z = fw->z;
        }
        F.delta.x = F.to.x - F.from.x;
        F.delta.y = F.to.y - F.from.y;
        F.delta.z = F.to.z - F.from.z;
        pa = F.step;
        len = vermin_length(pa, &F.delta);
        F.delta.x = F.delta.x / len;
        F.delta.y = F.delta.y / len;
        F.delta.z = F.delta.z / len;
        F.step[0] = d->speed * F.delta.x;
        F.step[1] = d->speed * F.delta.y;
        F.step[2] = d->speed * F.delta.z;
        F.from.x += F.step[0];
        F.from.y += F.step[1];
        F.from.z += F.step[2];
        actor_set_body_position(actor, &F.from);
        matrix_from_direction(&F.m, &F.delta);
        copy_vec3(&actor->right, &F.m.right);
        copy_vec3(&actor->up, &F.m.up);
        copy_vec3(&actor->forward, &F.m.at);
        if (len <= 1.5f) {
            d->speed = 0.0f;
            d->timer = 0.25f;
        }
    }
    if (d->timer <= 0.0f)
        actor_delete(actor);
}
