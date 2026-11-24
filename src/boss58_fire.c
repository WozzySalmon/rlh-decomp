/* boss58_fire 0x10a338: UNCHECKED (match_check.py: NO MATCH, 9 words differ, ours 138 words, original 138; buf
 * sits in its own slot at 96(sp) instead of reusing dir's 64(sp), so the frame is 16 bytes larger (sp-144 vs
 * sp-128); sharing 64(sp) lets flow.c drop dir.x's store).
 * Fires boss 0x58's gun: takes the muzzle's forward and right axes (the attach point's matrix rows, or the boss's
 * own at +0x80 and +0x60), asks the boss for the muzzle point (message 126, into muzzle), aims along cos(n) x
 * forward - sin(n) x right flattened to the ground plane and normalised on VU0, where n is the shot counter
 * (boss58_shots & 0x7ff) through the sin and cos tables, moves the muzzle 2 along it, hitscans with the gun
 * (boss58_weapon) and advances the counter by a random 76.5 to 102.0 (verified: the arithmetic and calls; roles
 * inferred). */
#include "creature_update.h"
#include "weapon.h"
#include "rand.h"
#include "maths.h"

OWN(0x40f59c, Actor *boss58_weapon);
OWN(0x40f5a0, int boss58_shots);

static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void v3_neg(RwV3d *o, RwV3d *v)
{
    float x = -v->x;
    float y = -v->y;
    float z = -v->z;
    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

void boss58_fire(Creature *creature)
{
    RwV3d muzzle;
    RwV3d forward;
    RwV3d back;
    RwV3d aim;
    RwV3d dir;
    RwV3d scaled_back;
    /* nudge: a separate VU0 buffer keeps dir.x's store alive through flow.c and matches every instruction,
     * register and schedule, at the cost of a 16-byte larger frame (buf at 96(sp) instead of reusing 64(sp)). */
    float buf[4] __attribute__((aligned(16)));
    int n;

    if (creature->attach) {
        v3_copy(&forward, &((RwMatrix *)path_point_position(creature->attach))->at);
    } else {
        v3_copy(&forward, &((Actor *)creature)->forward);
    }
    if (creature->attach) {
        v3_neg(&back, (RwV3d *)path_point_position(creature->attach));
    } else {
        v3_neg(&back, &creature->back_axis);
    }
    actor_send_message((Actor *)creature, 0, MSG_AIM_POINT, (int)&muzzle, 0);
    n = boss58_shots & TURN_MASK;
    v3_scale(&dir, &forward, cos_table[n]);
    v3_scale(&scaled_back, &back, sin_table[n]);
    v3_add(&aim, &dir, &scaled_back);
    aim.y = 0.0f;
    {
        float *pa = buf;
        pa[0] = aim.x;
        pa[1] = aim.y;
        pa[2] = aim.z;
        VU0_NORMALIZE_AT(pa);
        aim.x = pa[0];
        aim.y = pa[1];
        aim.z = pa[2];
    }
    v3_scale(&dir, &aim, 2.0f);
    v3_add(&muzzle, &muzzle, &dir);
    weapon_hitscan((Weapon *)boss58_weapon, &muzzle, &aim, 0, 0);
    boss58_shots += (int)rand_float_range(76.5f, 102.0f);
}
