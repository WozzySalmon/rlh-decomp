/* cts_change_actor_state: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/cts_change_actor_state.c had 17 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void cts_change_actor_state(Creature *creature, StateCommand *command)
{
  Actor *actor = (Actor *) creature;
  char *d;
  int clip;
  d = ((char *) creature) + 0x168;
  switch (command->command)
  {
    case 11:
      creature->health = 0;
      creature_enter_dead_state(creature);
      creature->flags |= 0x1000000;
      return;

    case 17:
      if (creature->state == 0xf)
    {
      actor_start_clip(actor, 0xae, 6);
    }
    else
      if (creature->state == 0xe)
    {
      if (((unsigned int) (creature->type - 0x31)) < 2)
      {
        actor_start_clip(actor, 0xaf, 2);
      }
      else
      {
        actor_start_clip(actor, 0xb0, 6);
      }
      creature->state = 0x1a;
      creature->prev_state = 0xd;
      return;
    }
    else
    {
      creature_set_clip(creature, 1, 0x11);
      creature->state = 0xd;
      return;
    }
      creature->state = 0x1a;
      creature->prev_state = 0xd;
      return;

    case 18:
      if (creature->state == 0xe)
    {
      return;
    }
      actor_start_clip(actor, 0xb0, 0x12);
      creature->state = 0xe;
      return;

    case 2:
      if (creature->state == 0xf)
    {
      return;
    }
      actor_start_clip(actor, 0xae, 0x12);
      creature->state = 0x1c;
      return;

    case 14:
      if (command->decl_index == (-1))
    {
      *((Actor **) (d + 0x70)) = 0;
    }
    else
      if (0.0f < command->value)
    {
      Actor *w = actor_by_decl_index(command->decl_index);
      *((Actor **) (d + 0x70)) = w;
      if (!w)
      {
        *((Actor **) (d + 0x70)) = 0;
      }
      else
        if ((*((short *) (((char *) w) + 0x26c))) <= 0)
      {
        *((Actor **) (d + 0x70)) = 0;
      }
      else
      {
        *((float *) (d + 0x68)) = command->value;
      }
    }
    else
    {
      *((Actor **) (d + 0x70)) = 0;
    }
      return;

    case 12:
      if (creature->state != 0xb8000001)
    {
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
      if (creature->state == 0xb8000003)
    {
      return;
    }
      body_disable_collision(actor);
      if (command->command == 24)
    {
      clip = 0x90;
    }
    else
      if (command->command == 25)
    {
      clip = 0x91;
    }
    else
      if (command->command == 21)
    {
      clip = 0x92;
    }
    else
    {
      clip = (command->command == 22) ? (0x93) : (0x8e);
    }
      actor_start_clip(actor, clip, 0x12);
      creature->state = 0xb8000003;
      return;

    case 20:
      actor_send_in_radius(actor, 5, 0, 0, 2.5f);
      return;

    case 10:
      actor_disable_gravity(actor);
      *((float *) (d + 0x80)) = (float) command->amount;
      actor_start_clip(actor, 0xd0, 0x11);
      creature->state = 0x1a;
      creature->prev_state = 0xd;
      return;

    case 46:
      if (creature->type != 0x19)
    {
      printf("[CTS_ChangeActorState]\tERROR : %s cannot be set to ACTOR_STATE_IGNORE!  Skipping...\n", actor_type_names[creature->type].name);
      return;
    }
      creature->state = 0x29;
      return;

    case 26:
      if (!anim_clip_lookup(0x13, creature->anim->group))
    {
      return;
    }
      actor_start_clip(actor, 0x13, 2);
      creature->state = 0x2a;
      return;

    case 13:
      creature->state = 0x8000008;
      command->command++;
      command->command--;
      return;

  }

}
