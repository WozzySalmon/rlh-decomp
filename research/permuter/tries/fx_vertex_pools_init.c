/* fx_vertex_pools_init: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/fx_vertex_pools_init.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void fx_vertex_pools_init(void)
{
  BspNode *new_var2;
  BspPolygon *next;
  BspPolygon **link;
  BspNode *next_node;
  unsigned long long new_var;
  BspNode **node_link;
  int i;
  bsp_free_polygons = &bsp_polygon_pool[0];
  link = &bsp_polygon_pool[0].next;
  next = &bsp_polygon_pool[1];
  new_var2 = &bsp_node_pool[0];
  for (i = 998; i >= 0; i--)
  {
    *link = next;
    link = (BspPolygon **) (((char *) link) + (sizeof(BspPolygon)));
    next++;
  }

  {
    BspPolygon *pool = bsp_polygon_pool;
    BspPolygon **end = &pool[999].next;
    *end = 0;
  }
  if (node_link || i)
  {
    bsp_free_nodes = &bsp_node_pool[0];
    node_link = &bsp_node_pool[0].next;
    next_node = &bsp_node_pool[1];
  }
  else
  {
    bsp_free_nodes = new_var2;
    node_link = &bsp_node_pool[0].next;
    next_node = &bsp_node_pool[1];
  }
  for (i = 98; i >= 0; i--)
  {
    *node_link = next_node;
    node_link = (BspNode **) (((char *) node_link) + (new_var = sizeof(BspNode)));
    next_node++;
  }

  bsp_node_pool[99].next = 0;
  bsp_node_count = (bsp_polygon_count = 0.0f);
}
