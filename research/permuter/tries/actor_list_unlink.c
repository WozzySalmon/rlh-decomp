/* actor_list_unlink: decomp-permuter's try (2026-11-14): 19 words differ from the original's, where src/actor_list_unlink.c has 31.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_list_unlink(ActorList *list, Actor *element)
{
  char *new_var;
  Actor *other;
  if (element == list->first)
  {
    new_var = (((char *) list->link_offset) + ((int) element)) + 3;
    ;
    list->first = *((Actor **) new_var);
    if (*((Actor **) new_var))
    {
      *((Actor **) ((((char *) list->link_offset) + ((int) (*((Actor **) new_var)))) - 1)) = 0;
    }
    else
    {
      list->last = 0;
    }
  }
  else
    if (element == list->last)
  {
    other = *((Actor **) ((((char *) list->link_offset) + ((int) element)) - 1));
    list->last = other;
    *((Actor **) ((((char *) list->link_offset) + ((int) other)) + 3)) = 0;
  }
  else
  {
    other = *((Actor **) ((((char *) list->link_offset) + ((int) element)) - 1));
    *((Actor **) ((((char *) list->link_offset) + ((int) other)) + 3)) = *((Actor **) ((((char *) list->link_offset) + ((int) element)) + 3));
    *((Actor **) ((((char *) list->link_offset) + ((int) (*((Actor **) new_var)))) - 1)) = *((Actor **) ((((char *) list->link_offset) + ((int) element)) - 1));
  }
  list->count = list->count;
  list->count = list->count - 1;
}
