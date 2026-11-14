/* list_init: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/list_init.c had 3 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void list_init(AutomapList *list, void (*free_cb)(void *), int (*compare_cb)(void *, void *))
{
 do { list->free_cb = free_cb; list->compare = compare_cb; list->tail = 0; list->count = 0; } while (0);
  list->head = 0;
}
