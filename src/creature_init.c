/* creature_init 0x11e230: a creature starts up. By its template type word (+0x174) it picks its
 * first-update function and sets flag bits (flags 0x10000 / 0x80, flags2 0x40 / 0x1000); the
 * type record is applied; a creature with flag 0x10000 notes whether it starts level (flag 0x20000)
 * or below its spot (0x40000); then its fields start, its model is put on, state 0xd, clip 1. */
#include "creature.h"
#include "system.h"
#include "gameplay.h"

void creature_init(Creature *creature)
{
    Actor *actor = (Actor *)creature;
    char *record = creature_type_record(creature->template_type);

    switch (creature->template_type) {
    case 0x1a:
        actor->update = creature_first_update_gun_alt;
        creature->flags2 |= 0x40;
        break;
    case 0x1c:
        actor->update = creature_first_update_armed_decl;
        creature->flags |= 0x10000;
        creature->flags2 |= 0x40;
        break;
    case 0x1d:
    case 0x24:
    case 0x28:
        creature->flags2 |= 0x40;
        creature->flags |= 0x10000;
        break;
    case 0x1f:
        actor->update = creature_first_update_vermin;
        creature_vermin_value = (float)*(unsigned int *)(record + 0x14);
        creature->flags2 |= 0x40;
        break;
    case 0x21:
    case 0x23:
        creature->flags |= 0x80;
        /* fall through */
    case 0x2a:
    case 0x2b:
        creature->flags |= 0x10000;
        creature->flags2 |= 0x1000;
        break;
    case 0x22:
        actor->update = creature_first_update_gun;
        break;
    case 0x25:
        actor->update = creature_first_update_gun;
        creature->flags2 |= 0x40;
        break;
    case 0x29:
        creature->flags2 |= 0x1000;
        break;
    case 0x2c:
    case 0x35:
    case 0x39:
        break;
    case 0x2d:
        actor->update = creature_first_update_weapon;
        break;
    case 0x2e:
        actor->update = creature_first_update_held;
        break;
    case 0x38:
        actor->update = creature_first_update_gun_checked;
        break;
    case 0x3a:
        actor->update = creature_gun_shoot;
        creature->flags2 |= 0x40;
        break;
    default:
        creature->flags2 |= 0x40;
        break;
    }
    if (record)
        creature_apply_type_record(creature, record, &creature->template_model);
    if (creature->flags & 0x10000) {
        RwV3d *spot;

        if (!actor->attach)
            spot = &actor->body_pos;
        else
            spot = (RwV3d *)((char *)path_point_position(actor->attach) + 0x10);   /* a point at +0x10 of the point record (verified) */
        if (__builtin_fabsf(spot->y) < 0.1f)
            creature->flags |= 0x20000;
        else if (spot->y < 0.0f)
            creature->flags |= 0x40000;
    }
    creature->field_1c8 = 1.0f;
    creature->field_1cc = 0;
    creature->partner = 0;
    if (creature->field_21c)
        creature->field_240 = (int)((float)creature->field_180 * ((float)creature->field_21c * 0.01f));
    actor_change_model(actor, creature->template_model);
    creature->state = 0xd;
    actor_start_clip(actor, 1, 0x11);
    creature->link = 0;
    creature->field_250 = 0;
}
