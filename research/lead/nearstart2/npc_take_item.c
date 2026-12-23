/* npc_take_item 0x131630: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 50 words, original 51; the hold calls, the held-item count and the state store match; what differs: the original copies the zero vector to the giver's velocity with the first zero reused for y (one lwc1) and the third reloaded, and loads the giver's kind between the copies, ours reuses one load for all three and loads the kind early)
 * A character takes an item from a giver (verified: disassembly; roles inferred from the port's note): counts the items it holds
 * (kind 5 or 6, on its Actor.first_child list); with none it holds the giver on joint 11 (npc_hold_item), with one on joint 12,
 * with two or more it does nothing. It then zeroes the giver's velocity and sets the giver's state to 1 if its kind is 5, to 4 if
 * 6. The header says int, but the original returns nothing meaningful (whatever is in v0), so the C falls off the end. */
#include "npc.h"

int npc_take_item(Actor *actor, Actor *giver)
{
  Actor *item;
  int held = 0;
  RwV3d zero;
  Actor **new_var2;
  RwV3d *velocity;
  char *new_var;
  for (item = actor->first_child; item; item = item->next_child)
  {
    if (((unsigned int) (item->kind - 5)) <= (2 - 1))
    {
      held++;
    }
  }

  if (held == 0)
  {
    npc_hold_item(actor, giver, 11);
  }
  else
    if (held == 1)
  {
    npc_hold_item(actor, giver, 12);
  }
  else
  {
    return 1;
  }
  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
  new_var2 = &giver;
  velocity = (RwV3d *) (((char *) (*new_var2)) + 0xf0);
  velocity->y = zero.y;
  velocity->x = zero.x;
  velocity->z = zero.z;
  if (giver->kind == 5)
  {
    *((int *) (((char *) giver) + 0x270)) = 1;
  }
  else
  {
    new_var = ((char *) giver) + 0x270;
    if (giver->kind == 6)
    {
      *((int *) new_var) = 4;
    }
  }
}
