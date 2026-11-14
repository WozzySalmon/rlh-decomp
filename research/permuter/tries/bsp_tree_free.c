/* bsp_tree_free: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/bsp_tree_free.c had 6 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
