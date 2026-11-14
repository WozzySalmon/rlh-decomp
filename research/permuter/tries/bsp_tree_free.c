/* bsp_tree_free: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/bsp_tree_free.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void bsp_tree_free(BspNode *node)
{
  BspPolygon *polygon;
  float new_var;
  BspPolygon *next;
  float count;
  if (node->front != 0)
  {
    bsp_tree_free(node->front);
  }
  if (node->next != 0)
  {
    bsp_tree_free(node->next);
  }
  new_var = 1.0f;
  if (node->polygon != 0)
  {
    polygon = node->polygon;
    do
    {
      next = polygon->next;
      bsp_polygon_free(polygon);
      polygon = next;
    }
    while (polygon != 0);
  }
  count = new_var;
  count = bsp_node_count - count;
  node->next = bsp_free_nodes;
  asm volatile("" : : : "memory");
  bsp_free_nodes = node;
  bsp_node_count = count;
}
