/* actor_list_push: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/actor_list_push.c has 13.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_list_push(ActorList *list, Actor *element)
{
  int new_var3;
  Actor **new_var2;
  char *base = (char *) list->link_offset;
  struct Actor **new_var;
  Actor *first;
  ActorList *new_var4;
  ;
  new_var = (Actor **) ((base + ((int) element)) + 3);
  *new_var = list->first;
  *(new_var2 = (Actor **) ((base + ((int) element)) - 1)) = 0;
  first = element;
  if (list->first != 0)
  {
    new_var = &list->first;
    *((Actor **) ((((char *) list->link_offset) + ((int) (*new_var))) - 1)) = element;
  }
  else
  {
    list->last = element;
  }
  list->first = first;
  new_var4 = list;
  list->count = new_var4->count + 1;
}
