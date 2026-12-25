/* cts_change_actor_state 0x121298: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since command 14
 * clears the watched actor in one shared place).
 * A script's change-state step on a creature (the command id is command->command, 2..46): starts the clip and AI
 * state that command asks for, e.g. 2 clip 0xae CREATURE_STATE_GUARD_ENTER; 10 floats (gravity off); 11 kills it; 12
 * jumps; 13 CREATURE_STATE_KNOCKED; 14 watches an actor; 17 and 18 lie down / get up; 20 calls its neighbours; 21-25
 * the five fall-and-die clips; 26 clip 0x13; 46 CREATURE_STATE_LOOK_AROUND (only for type 0x19). Other ids do
 * nothing. */
#include "creature.h"
#include "actor_update.h"
#include "system.h"

void cts_change_actor_state(Creature *creature, StateCommand *command)
{
    Actor *actor = (Actor *)creature;
    char *d;
    int clip;

    /* the original builds the kind's record once and reads these three Creature fields off it:
     * watched (+0x70), move_range (+0x68, a float) and trigger_wait (+0x80) */
    d = ACTOR_DATA(creature);

    switch (command->command) {
    case 11:
        creature->health = 0;
        creature_enter_dead_state(creature);
        creature->flags |= 0x1000000;
        return;
    case 17:
        if (creature->state == CREATURE_STATE_GUARD_READY) {
            actor_start_clip(actor, 0xae, 6);
        } else if (creature->state == CREATURE_STATE_GUARD_INACTIVE) {
            if ((unsigned int)(creature->type - 0x31) < 2) {
                actor_start_clip(actor, 0xaf, 2);
            } else {
                actor_start_clip(actor, 0xb0, 6);
            }
            creature->state = CREATURE_STATE_WAIT;
            creature->prev_state = CREATURE_STATE_IDLE;
            return;
        } else {
            creature_set_clip(creature, 1, 0x11);
            creature->state = CREATURE_STATE_IDLE;
            return;
        }
        creature->state = CREATURE_STATE_WAIT;
        creature->prev_state = CREATURE_STATE_IDLE;
        return;
    case 18:
        if (creature->state == CREATURE_STATE_GUARD_INACTIVE)
            return;
        actor_start_clip(actor, 0xb0, 0x12);
        creature->state = CREATURE_STATE_GUARD_INACTIVE;
        return;
    case 2:
        if (creature->state == CREATURE_STATE_GUARD_READY)
            return;
        actor_start_clip(actor, 0xae, 0x12);
        creature->state = CREATURE_STATE_GUARD_ENTER;
        return;
    case 14:
        if (command->decl_index != -1 && command->value > 0.0f) {
            *(Actor **)(d + 0x70) = actor_by_decl_index(command->decl_index);
            if (*(Actor **)(d + 0x70) != 0 && ACTOR_HEALTH(*(Actor **)(d + 0x70)) > 0) {
                *(float *)(d + 0x68) = command->value;
                return;
            }
        }
        *(Actor **)(d + 0x70) = 0;
        return;
    case 12:
        if (creature->state != CREATURE_STATE_JUMP) {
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
        if (creature->state == CREATURE_STATE_FALL)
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
        creature->state = CREATURE_STATE_FALL;
        return;
    case 20:
        actor_send_in_radius(actor, 5, 0, 0, 2.5f);
        return;
    case 10:
        actor_disable_gravity(actor);
        *(float *)(d + 0x80) = (float)command->amount;     /* Creature.trigger_wait */
        actor_start_clip(actor, 0xd0, 0x11);
        creature->state = CREATURE_STATE_WAIT;
        creature->prev_state = CREATURE_STATE_IDLE;
        return;
    case 46:
        if (creature->type != 0x19) {
            printf("[CTS_ChangeActorState]\tERROR : %s cannot be set to ACTOR_STATE_IGNORE!  Skipping...\n",
                   actor_type_names[creature->type].name);
            return;
        }
        creature->state = CREATURE_STATE_LOOK_AROUND;
        return;
    case 26:
        if (!anim_clip_lookup(0x13, creature->anim->group))
            return;
        actor_start_clip(actor, 0x13, 2);
        creature->state = CREATURE_STATE_LIE_DOWN;
        return;
    case 13:
        creature->state = CREATURE_STATE_KNOCKED;
        return;
    }
}
