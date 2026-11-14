/* actor_list_push: decomp-permuter's try (2026-11-13): 1 words differ from the original's, where src/actor_list_push.c has 13.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_list_push(ActorList *list, Actor *element)
{
  char *base = (char *) list->link_offset;
  Actor *first = list->first;
  *((Actor **) ((base + ((int) element)) + 3)) = first;
  *((Actor **) ((base + ((int) element)) - 1)) = 0;
  first = element;
  if (list->first != 0)
  {
    *((Actor **) ((((char *) list->link_offset) + ((int) list->first)) - 1)) = element;
  }
  else
  {
    list->last = element;
  }
  list->first = first;
  list->count = list->count + 1;
}
