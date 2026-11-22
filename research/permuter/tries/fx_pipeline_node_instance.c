/* fx_pipeline_node_instance: decomp-permuter's try (2026-11-22): 9 words differ from the original's, where src/fx_pipeline_node_instance.c has 13.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int fx_pipeline_node_instance(ModelInstance *instance, RwMatrix **matrix_out)
{
  RpAtomic *atomic = instance->atomic;
  RpGeometry *geometry;
  unsigned int flags;
  unsigned int packed;
  unsigned int cached;
  MeshHeader *mesh;
  unsigned short count;
  char *base;
  char *entry;
  float *sphere;
  float *plane;
  char *info;
  RwMatrix *view;
  char *camera;
  int visible;
  int mc;
  long long mask;
  unsigned int hflags;
  int vis;
  int *visible_out;
  unsigned int i;
  char *off;
  RwRenderStateSet(1, capture_get_raster());
  RwRenderStateSet(9, 2);
  instance->mesh = *((MeshHeader **) (((char *) atomic->geometry) + ((int) (&((RpGeometry *) 0)->mesh))));
  if (atomic->geometry->morph_count == 1)
  {
    off = (char *) geometry_instance_offset;
    base = (char *) (((int) atomic->geometry) + ((int) off));
    count = atomic->geometry->mesh->count;
    cache_call:
    instance->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);

  }
  else
  {
    count = atomic->geometry->mesh->count;
    off = (char *) atomic_instance_offset;
    base = (char *) (((int) atomic) + ((int) off));
    goto cache_call;
  }
  mesh = instance->mesh;
  geometry = atomic->geometry;
  if (mesh->count == 0)
  {
    return 0;
  }
  mc = geometry->morph_count;
  instance->morph_count = mc;
  if (mc >= 2)
  {
    char *scales = ((char *) atomic) + 76;
    do
    {
      float sb = *((float *) ((((char *) scales) + ((int) (&((RpAtomic *) 0)->scale_b))) - 76));
      float sa = *((float *) ((((char *) scales) + ((int) (&((RpAtomic *) 0)->scale_a))) - 76));
      instance->scale = sa * sb;
    }
    while (0);
  }
  mask = -2;
  do
  {
    if (!(geometry->flags & 0x01000000))
    {
      flags = ((int) instance->flags) & mask;
      packed = (instance->mesh->word6 | ((((unsigned char) geometry->flags) & 0x9f) << 16)) | (((unsigned char) geometry->morph_count) << 24);
      instance->packed = packed;
      instance->flags = flags;
      if (instance->cache->data)
      {
        entry = ((char *) instance->cache->data) + 24;
        cached = *((unsigned int *) ((((char *) entry) + ((int) (&((MeshInstanceData *) 0)->packed))) - 24));
        info = ((char *) atomic) + 76;
        if (packed != cached)
        {
          if (((packed >> 16) & 0xff) != ((cached >> 16) & 0xff))
          {
            instance->flags = flags | 8;
          }
          else
            if ((packed >> 24) != (cached >> 24))
          {
            instance->flags = flags | 8;
          }
          else
          {
            instance->flags = flags | 4;
          }
        }
        if (geometry->lock_flags)
        {
          if (geometry->lock_flags & 1)
          {
            instance->flags |= 8;
          }
          else
          {
            instance->flags |= 2 | (geometry->lock_flags << 3);
          }
        }
        if ((*((unsigned int *) ((((char *) info) + ((int) (&((RpAtomic *) 0)->instance_flags))) - 76))) & 1)
        {
          if ((*((int *) ((((char *) entry) + ((int) (&((MeshInstanceData *) 0)->instance_b))) - 24))) != (*((short *) ((((char *) info) + ((int) (&((RpAtomic *) 0)->instance_b))) - 76))))
          {
            instance->flags |= 4;
          }
          else
            if ((*((int *) ((((char *) entry) + ((int) (&((MeshInstanceData *) 0)->instance_a))) - 24))) != (*((short *) ((((char *) info) + ((int) (&((RpAtomic *) 0)->instance_a))) - 76))))
          {
            instance->flags |= 4;
          }
        }
      }
      do
      {
      }
      while (0);
    }
  }
  while (0);
  do
  {
  }
  while (0);
  view = (RwMatrix *) (((char *) render_camera) + ((int) (&((RwCamera *) 0)->view_matrix)));
  RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), view);
  {
    RpAtomic *ap;
 do { } while (0);
    visible_out = &visible;
    ap = atomic;
    visible = 2;
    sphere = rw_bounding_sphere_world(ap);
  }
  camera = render_camera + camera_frustum_offset;
  plane = (float *) (camera + 0x60);
  for (i = 6; i--; plane += 5)
  {
    float sx = sphere[0];
    float sy = sphere[1];
    float sz = sphere[2];
    float sr = sphere[3];
    if ((-sr) < ((((sx * plane[0]) + (sy * plane[1])) + (sz * plane[2])) - plane[3]))
    {
      *visible_out = 1;
      break;
    }
  }

  hflags = *((unsigned int *) instance->mesh);
  vis = visible;
  if (hflags & 1)
  {
    instance->draw_type = 4;
    instance->draw_flags = instance_base_draw_flags;
  }
  else
    if (((hflags & 0xff) == 0) || (hflags & 2))
  {
    do
    {
      instance->draw_type = 3;
      instance->draw_flags = instance_base_draw_flags | 4;
    }
    while (0);
  }
  else
    if (hflags & 0x10)
  {
    instance->draw_type = 4;
    instance->draw_flags = instance_base_draw_flags;
  }
  else
    if (hflags & 8)
  {
    instance->draw_type = 2;
    instance->draw_flags = instance_base_draw_flags | 0x10;
  }
  else
  {
    instance->draw_type = 1;
    instance->draw_flags = instance_base_draw_flags | 0x14;
  }
  if (vis != 2)
  {
    instance->draw_flags |= 2;
  }
  instance->bit6 = (((int) atomic->geometry->flags) >> 6) & 1;
  return 1;
}
