/* actor_spawn_level_declarations: decomp-permuter's try (2026-11-22): 1 words differ from the original's, where src/actor_spawn_level_declarations.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int actor_spawn_level_declarations(void)
{
  int spawned;
  ActorDeclaration *declaration;
  unsigned int i;
  Actor *actor;
  spawned = 0;
  i = spawned;
  spawned = spawned;
  declaration = (ActorDeclaration *) decl_table;
  if (actor_decl_count != spawned)
  {
    do
    {
      if ((!(declaration->flags & 1)) && (!actor_declaration_excluded(5, declaration->exclusion, spawned, 1)))
      {
        actor = ((Actor *(*)(char *)) actor_spawn_from_record)((char *) declaration);
        spawned++;
        actor->field_2c = i;
        actor->flags |= 0x800;
        decl_actors[i] = actor;
      }
      i++;
      declaration++;
    }
    while (i < actor_decl_count);
  }
  return spawned;
}
