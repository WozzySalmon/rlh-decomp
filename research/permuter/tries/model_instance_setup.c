/* model_instance_setup: decomp-permuter's try (2026-11-16): 151 words differ from the original's, where src/model_instance_setup.c has 172.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int model_instance_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
  RpAtomic *atomic = instance->atomic;
  RpGeometry *geometry = atomic->geometry;
  MeshHeader *mesh;
  unsigned int flags;
  unsigned int packed;
  unsigned int cached;
  char *base;
  RpAtomic *new_var;
  int count;
  float *sphere;
  float *plane;
  char *camera;
  RwMatrix *view;
  int *visible_out;
  int visible;
  int i;
  int morphs;
  instance->mesh = geometry->mesh;
  asm volatile("" : : : "memory");
  new_var = atomic;
  if (geometry->morph_count != 1)
  {
    base = ((char *) atomic) + atomic_instance_offset;
    count = geometry->mesh->count;
  }
  else
  {
    base = ((char *) geometry) + geometry_instance_offset;
    count = geometry->mesh->count;
  }
  instance->cache = *rwsky_mesh_instance_cache_ensure_size(base, count);
  geometry = new_var->geometry;
  morphs = geometry->morph_count;
  instance->morph_count = morphs;
  if (morphs >= 2)
  {
    float *scales = (float *) (((char *) atomic) + 0x4c);
    instance->scale = scales[3] * scales[4];
  }
  if (!(new_var->geometry->flags & 0x01000000))
  {
    int *arec = (int *) (((char *) new_var) + 0x4c);
    unsigned char *g = (unsigned char *) new_var->geometry;
    mesh = instance->mesh;
    flags = ((int) instance->flags) & (~1);
    packed = (mesh->word6 | ((g[8] & 0x9f) << 16)) | ((g[24] & 0xff) << 24);
    instance->packed = packed;
    instance->flags = flags;
    if (instance->cache->data)
    {
      unsigned char *change = ((unsigned char *) instance->cache->data) + 0x18;
      cached = *((unsigned int *) (change + 0x10));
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
      if (new_var->geometry->lock_flags)
      {
        if (new_var->geometry->lock_flags & 1)
        {
          instance->flags |= 8;
        }
        else
        {
          instance->flags |= 2 | (new_var->geometry->lock_flags << 3);
        }
      }
      if (arec[0] & 1)
      {
        if ((*((int *) (change + 0x28))) != ((short *) arec)[3])
        {
          instance->flags |= 4;
        }
        else
          if ((*((int *) (change + 0x24))) != ((short *) arec)[2])
        {
          instance->flags |= 4;
        }
      }
    }
  }
  new_var->geometry->lock_flags = 0;
  *((int *) (((char *) new_var) + 0x4c)) &= ~1;
  view = (RwMatrix *) (render_camera + 0x20);
  RwMatrixMultiply(*matrix_out, RwFrameGetLTM(atomic->frame), view);
  visible_out = &visible;
  visible = 2;
  sphere = rw_bounding_sphere_world(new_var);
  camera = render_camera + camera_frustum_offset;
  plane = (float *) (camera + 0x60);
  i = 5;
  if ((-sphere[3]) < ((((sphere[0] * plane[0]) + (sphere[1] * plane[1])) + (sphere[2] * plane[2])) - plane[3]))
  {
    visible = 1;
  }
  else
  {
    again:
    i--;

    if (i == 0xffffffff)
    {
      goto out;
    }
    plane += 5;
    if ((-sphere[3]) < ((((sphere[0] * plane[0]) + (sphere[1] * plane[1])) + (sphere[2] * plane[2])) - plane[3]))
    {
      *visible_out = 1;
    }
    else
    {
      goto again;
    }
  }
  out:
  ;

  if ((*((unsigned int *) instance->mesh)) & 1)
  {
    instance->draw_type = 4;
    instance->draw_flags = instance_base_draw_flags;
  }
  else
    if ((((*((unsigned int *) instance->mesh)) & 0xff) == 0) || ((*((unsigned int *) instance->mesh)) & 2))
  {
    instance->draw_type = 3;
    instance->draw_flags = instance_base_draw_flags | 4;
  }
  else
    if ((*((unsigned int *) instance->mesh)) & 0x10)
  {
    instance->draw_type = 4;
    instance->draw_flags = instance_base_draw_flags;
  }
  else
    if ((*((unsigned int *) instance->mesh)) & 8)
  {
    instance->draw_type = 2;
    instance->draw_flags = instance_base_draw_flags | 0x10;
  }
  else
  {
    instance->draw_type = 1;
    instance->draw_flags = instance_base_draw_flags | 0x14;
  }
  if (visible != 2)
  {
    instance->draw_flags |= 2;
  }
  instance->bit6 = (((int) new_var->geometry->flags) >> 6) & 1;
  atomic_apply_world_lights(0, atomic, 0);
  return 1;
}
