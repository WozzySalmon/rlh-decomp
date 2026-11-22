/* actor_query_state: decomp-permuter's try (2026-11-22): 27 words differ from the original's, where src/actor_query_state.c has 34.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_query_state(Actor *actor, int *question)
{
  struct 
  {
    float value;
    int answer;
  } q;
  int a;
  float value;
  int result;
  float threshold;
  q.answer = 0;
  q.value = 0.0f;
  switch (*question)
  {
    case 0:
      q.answer = 0;
      if (((*((short *) (((char *) actor) + 0x26c))) <= 0) || (actor->flags & 1))
    {
      a = 1;
      result = 1;
      goto answer;
    }
      goto zero;

    case 1:
      actor_send_message(actor, 0, 0x39, (int) (&q), 0);
      value = q.value;
      a = 1;
      threshold = 0.0f;
      q.answer = a;
      if (value == threshold)
    {
      result = 1;
      break;
    }
      q.answer = 0;
      result = 0;
      break;

    case 2:
      actor_send_message(actor, 0, 0x39, (int) (&q), 0);
      q.answer = 0;
      if (!(q.value >= 1.0f))
    {
      goto zero;
    }
      if (q.value < 2.0f)
    {
      a = 1;
      result = 1;
      answer:
      q.answer = a;

      break;
    }
      result = 0;
      break;

    case 3:
      actor_send_message(actor, 0, 0x39, (int) (&q), 0);
      value = q.value;
      a = 1;
      threshold = 2.0f;
      q.answer = a;
      if (value == threshold)
    {
      goto yes;
    }
      q.answer = 0;

    default:
      zero:
    result = 0;

      break;

    case 4:
      actor_send_message(actor, 0, 0x5a, (int) (&q.answer), 0);

    case 7:
      result = q.answer;
      break;

    case 5:
      a = persist_slot_query(actor, 0x07);
      q.answer = a;
      result = a;
      if (result)
    {
      break;
    }
      a = persist_slot_query(actor, 0x06);
      q.answer = a;
      result = a;
      if (result)
    {
      break;
    }
      a = persist_slot_query(actor, 0x05);
      result = a;
      goto store;

    case 6:
      a = ((*((unsigned long long *) (&actor->flags))) & 0x1200000000ULL) == 0x200000000ULL;
      result = a;
      goto store;

    case 8:
      a = (result = 0);
      if (actor->anim)
    {
      a = actor->anim->clip == 0xe5;
    }
      store:
    q.answer = a;

      break;
      yes:
    result = 1;


  }

  *question = result;
}
