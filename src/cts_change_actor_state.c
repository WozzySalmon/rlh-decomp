/* cts_change_actor_state 0x121298: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * switch cases are in the original's order (11, 17, 18, 2, 14, 12, 21-25, 20, 10, 46, 26, 13), the kind record is
 * one ACTOR_DATA base for watched/field_1d0/field_1e8 (field_1d0 stored as a float), and case 17's arms 2 and 3
 * share one state/prev_state tail inside the state==0xe block while arm 1's follows the chain).
 * A script's change-state step on a creature (the command id is
 * command->command, 2..46): starts the clip and AI state that command asks for, e.g. 2 clip 0xae
 * state 0x1c; 10 floats (gravity off); 11 kills it; 12 jumps; 13 state 0x8000008; 14 watches an
 * actor; 17 and 18 lie down / get up; 20 calls its neighbours; 21-25 the five fall-and-die
 * clips; 26 clip 0x13; 46 state 0x29 (only for type 0x19). Other ids do nothing. */
#include "creature.h"
#include "actor_update.h"
#include "system.h"

void cts_change_actor_state(Creature *creature, StateCommand *command)
{
    Actor *actor = (Actor *)creature;
    register char *d asm("$18"); /* nudge: the original keeps the kind base in s2, command in s1 */
    int clip;

    /* the original builds the kind's record once and reads these three Creature fields off it:
     * watched (+0x70), field_1d0 (+0x68, a float) and field_1e8 (+0x80) */
    d = ACTOR_DATA(creature);

    switch (command->command) {
    case 11:
        creature->health = 0;
        creature_enter_dead_state(creature);
        creature->flags |= 0x1000000;
        return;
    case 17:
        if (creature->state == 0xf) {
            actor_start_clip(actor, 0xae, 6);
        } else if (creature->state == 0xe) {
            if ((unsigned int)(creature->type - 0x31) < 2) {
                actor_start_clip(actor, 0xaf, 2);
            } else {
                actor_start_clip(actor, 0xb0, 6);
            }
            creature->state = 0x1a;
            creature->prev_state = 0xd;
            return;
        } else {
            creature_set_clip(creature, 1, 0x11);
            creature->state = 0xd;
            return;
        }
        creature->state = 0x1a;
        creature->prev_state = 0xd;
        return;
    case 18:
        if (creature->state == 0xe)
            return;
        actor_start_clip(actor, 0xb0, 0x12);
        creature->state = 0xe;
        return;
    case 2:
        if (creature->state == 0xf)
            return;
        actor_start_clip(actor, 0xae, 0x12);
        creature->state = 0x1c;
        return;
    case 14:
        if (command->decl_index == -1) {
            *(Actor **)(d + 0x70) = 0;                    /* Creature.watched, off the kind base */
        } else if (0.0f < command->value) {
            Actor *w = actor_by_decl_index(command->decl_index);

            *(Actor **)(d + 0x70) = w;
            if (!w)
                *(Actor **)(d + 0x70) = 0;
            else if (ACTOR_HEALTH(w) <= 0)
                *(Actor **)(d + 0x70) = 0;
            else
                *(float *)(d + 0x68) = command->value;     /* Creature.field_1d0 */
        } else {
            *(Actor **)(d + 0x70) = 0;
        }
        return;
    case 12:
        if (creature->state != -0x47ffffff) {
            RwV3d zero;

            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            creature_jump_start(creature, &zero);
        }
        return;
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
        if (creature->state == -0x47fffffd)
            return;
        body_disable_collision(actor);
        if (command->command == 24)
            clip = 0x90;
        else if (command->command == 25)
            clip = 0x91;
        else if (command->command == 21)
            clip = 0x92;
        else
            clip = command->command == 22 ? 0x93 : 0x8e;
        actor_start_clip(actor, clip, 0x12);
        creature->state = -0x47fffffd;
        return;
    case 20:
        actor_send_in_radius(actor, 5, 0, 0, 2.5f);
        return;
    case 10:
        actor_disable_gravity(actor);
        *(float *)(d + 0x80) = (float)command->amount;     /* Creature.field_1e8 */
        actor_start_clip(actor, 0xd0, 0x11);
        creature->state = 0x1a;
        creature->prev_state = 0xd;
        return;
    case 46:
        if (creature->type != 0x19) {
            printf("[CTS_ChangeActorState]\tERROR : %s cannot be set to ACTOR_STATE_IGNORE!  Skipping...\n",
                   actor_type_names[creature->type].name);
            return;
        }
        creature->state = 0x29;
        return;
    case 26:
        if (!anim_clip_lookup(0x13, creature->anim->group))
            return;
        actor_start_clip(actor, 0x13, 2);
        creature->state = 0x2a;
        return;
    case 13:
        creature->state = 0x8000008;
        return;
    }
}
