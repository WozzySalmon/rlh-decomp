/* path_first_link: decomp-permuter's try (2026-11-15): 28 words differ from the original's, where src/path_first_link.c has 33.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
PathNode *path_first_link(PathNode *node, PathNode *excluded)
{
  PathNode *last = 0;
  PathNode *skipped = 0;
  short new_var;
  int group = node->group;
  int i;
  for (i = 0; i < 8; i++)
  {
    new_var = node->links[i];
    if (((unsigned short) new_var) == 0xffff)
    {
      continue;
    }
    last = path_nodes->nodes[new_var];
    if (((unsigned char) last->group) != group)
    {
      continue;
    }
    if (last == excluded)
    {
      skipped = last;
      continue;
    }
    break;
  }

  return (last) ? (last) : (skipped);
}
