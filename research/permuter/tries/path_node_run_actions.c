/* path_node_run_actions: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/path_node_run_actions.c has 53.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int path_node_run_actions(Actor *actor, PathNode *target)
{
  PathNode *node;
  PathNode **new_var;
  new_var = &node;
  if (target)
  {
    PathNode *copy;
    node = *((PathNode **) (((char *) actor) + 0x290));
    copy = *new_var;
    if (((*new_var) == target) && ((*((unsigned int *) (((char *) actor) + 0x29c))) & 0x20000000))
    {
      *((PathNode **) (((char *) actor) + 0x290)) = 0;
      return 1;
    }
    if (target && (copy != target))
    {
      PathNode *found;
      *((PathNode **) (0x298 + ((char *) actor))) = node;
      found = path_route(actor, node, target, *((unsigned int *) (((char *) actor) + 0x29c)), 1);
      *((PathNode **) (((char *) actor) + 0x290)) = found;
      if (!found)
      {
        *((unsigned int *) (((char *) actor) + 0x29c)) |= 0x40000000;
        return 1;
      }
      *((unsigned int *) (((char *) actor) + 0x29c)) |= 0x80000000;
      return 0;
    }
  }
  else
  {
    node = *((PathNode **) (((char *) actor) + 0x290));
  }
  if (!node)
  {
    return 1;
  }
  {
    PathNode *previous = *((PathNode **) (((char *) actor) + 0x298));
    PathNode *next;
    *((PathNode **) (((char *) actor) + 0x298)) = node;
    next = path_choose_successor(actor, node, previous, *((unsigned int *) (((char *) actor) + 0x29c)), 0.0f);
    *((PathNode **) (((char *) actor) + 0x290)) = next;
    *((PathNode **) (((char *) actor) + 0x294)) = next;
    if (!next)
    {
      goto carry_on;
    }
    script_run_actions(actor, next->actions, next->action_count, 8, 0);
  }
  *((unsigned int *) (((char *) actor) + 0x29c)) |= 0x80000000;
  return 0;
  carry_on:
  return 1;

}
