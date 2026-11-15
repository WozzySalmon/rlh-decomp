/* list_init: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/list_init.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void list_init(AutomapList *list, void (*free_cb)(void *), int (*compare_cb)(void *, void *))
{
 do { list->free_cb = free_cb; list->compare = compare_cb; list->tail = 0; list->count = 0; } while (0);
  list->head = 0;
}
