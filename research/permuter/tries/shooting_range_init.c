/* shooting_range_init: decomp-permuter's try (2026-11-15): 18 words differ from the original's, where src/shooting_range_init.c has 22.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void shooting_range_init(Actor *range)
{
  Actor *target;
  int i;
  *((int *) (((char *) range) + 0x270)) = 0;
  target = kind_lists[0x4f].first;
  *((int *) 0x4111cc) = 0;
  while (target && (i < 16))
  {
    range_targets[i].actor = target;
    range_targets[i].unknown_04 = 0;
    i++;
    *((int *) 0x4111cc) = i;
    *((Actor **) (((char *) target) + 0xa0)) = range;
    i = 0;
    target = target->next_of_kind;
  }

}
