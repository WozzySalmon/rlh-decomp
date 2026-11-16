/* automap_add_lock: decomp-permuter's try (2026-11-16): 28 words differ from the original's, where src/automap_add_lock.c has 32.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void automap_add_lock(RwV3d *position)
{
  RwV3d **new_var2;
  RwV3d *lock;
  struct AutomapSection *new_var;
  if (!automap_loaded)
  {
    return;
  }
  new_var2 = &position;
  automap_floor_sync();
  if (list_find(automap_floor->section->locks, *new_var2) != 0)
  {
    return;
  }
  mem_layer_push(3, 0);
  lock = mem_alloc_tracked(16);
  lock->x = position->x;
  lock->y = position->y;
  lock->z = position->z;
  new_var = automap_floor->section;
  list_add(new_var->locks, 0, lock);
  mem_layer_pop(3);
}
