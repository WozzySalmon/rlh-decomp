/* creature_init 0x11e230: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the kind's own
 * +0x168 data block is built once into s1 and every field past it is read off that base, the spot's vector is
 * copied word by word with its first word loaded in each arm and the rest after the merge, the switch's case
 * bodies are in the original's order, the two nudges below give the original's $f1 and its point.y reload, and
 * creature_vermin_value is the three words at 0x2b4778 that the original builds, with the proposed creature.h
 * line).
 * A creature starts up. By its template type word (+0x174) it picks its first-update function and sets
 * flag bits (flags 0x10000 / 0x80, flags2 0x40 / 0x1000); the type record is applied; a creature with
 * flag 0x10000 notes whether it starts level (flag 0x20000) or below its spot (0x40000); then its
 * fields start, its model is put on, CREATURE_STATE_IDLE, clip 1. */
#include "creature.h"
#include "system.h"
#include "gameplay.h"

void creature_init(Creature *creature)
{
    Actor *actor = (Actor *)creature;
    char *data = ACTOR_DATA(creature);                    /* the +0x168 data block, built once (verified) */
    char *record = creature_type_record(*(int *)(data + 0xc));   /* template_type */

    switch (*(int *)(data + 0xc)) {
    case 0x2d:
        actor->update = creature_first_update_weapon;
        break;
    case 0x2e:
        actor->update = creature_first_update_held;
        break;
    case 0x29:
        creature->flags2 |= 0x1000;
        break;
    case 0x25:
        actor->update = creature_first_update_gun;
        creature->flags2 |= 0x40;
        break;
    case 0x1a:
        actor->update = creature_first_update_gun_alt;
        creature->flags2 |= 0x40;
        break;
    case 0x22:
        actor->update = creature_first_update_gun;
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
    case 0x1d:
    case 0x24:
    case 0x28:
        creature->flags2 |= 0x40;
        creature->flags |= 0x10000;
        break;
    case 0x3a:
        actor->update = creature_gun_shoot;
        creature->flags2 |= 0x40;
        break;
    case 0x38:
        actor->update = creature_first_update_gun_checked;
        break;
    case 0x1f:
        actor->update = creature_first_update_vermin;
        creature_vermin_value[2] = (float)*(unsigned int *)(record + 0x14);
        creature->flags2 |= 0x40;
        break;
    case 0x1c:
        actor->update = creature_first_update_armed_decl;
        creature->flags |= 0x10000;
        creature->flags2 |= 0x40;
        break;
    case 0x2c:
    case 0x35:
    case 0x39:
        break;
    default:
        creature->flags2 |= 0x40;
        break;
    }
    if (record)
        creature_apply_type_record(creature, record, data);
    if (creature->flags & 0x10000) {
        RwV3d *spot;
        RwV3d point;
        register float x asm("$f1");   /* nudge: the original keeps the spot's x in $f1 (the else arm's load in the beql delay slot); the allocator gives that temporary $f0 without the pin */

        if (actor->attach) {
            spot = (RwV3d *)((char *)path_point_position(actor->attach) + 0x10);   /* a point at +0x10 of the point record (verified) */
            x = spot->x;
        } else {
            spot = &actor->up;
            x = spot->x;
        }
        point.x = x;
        point.y = spot->y;
        point.z = spot->z;
        asm volatile("" : "=m"(point.y) : "0"(point.y));   /* nudge: the original reloads point.y from 4(sp) for its two tests, it does not forward the word it just stored */
        if (__builtin_fabsf(point.y) < 0.1f)
            creature->flags |= 0x20000;
        else if (point.y < 0.0f)
            creature->flags |= 0x40000;
    }
    *(float *)(data + 0x60) = 1.0f;                       /* field_1c8 */
    *(int *)(data + 0x64) = 0;                            /* field_1cc */
    *(int **)(data + 0xd4) = 0;                           /* partner */
    if (*(int *)(data + 0xb4))                            /* field_21c */
        *(int *)(data + 0xd8) = (int)((float)*(unsigned int *)(data + 0x18)     /* field_180 */
                                      * ((float)*(int *)(data + 0xb4) * 0.01f));
    actor_change_model(actor, *(int *)data);              /* template_model */
    creature->state = CREATURE_STATE_IDLE;
    actor_start_clip(actor, 1, 0x11);
    *(int *)(data + 0xe8) = 0;                            /* field_250 */
    *(int **)(data + 0xe4) = 0;                           /* link */
}
