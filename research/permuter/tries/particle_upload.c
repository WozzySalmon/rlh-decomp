/* particle_upload: decomp-permuter's try (2026-11-22): 15 words differ from the original's, where src/particle_upload.c has 17.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int particle_upload(ParticleUpload *upload)
{
  DepthEntry *entry = particle_submitted;
  ParticleCount *header = *upload->header;
  EffectTexture *new_var;
  float *positions = upload->positions;
  float *colours = upload->colours;
  float *shapes = upload->shapes;
  unsigned long long *packets = upload->packets;
  unsigned int i = 0;
  if (header->count != 0)
  {
    do
    {
      Particle *p = entry->particle;
      ParticleDef *def = p->def;
      float life;
      float colour[3];
      float alpha;
      float rotation;
      float cosine;
      float sine;
      int angle;
      int *record;
      *(positions++) = p->view_position[0];
      *(positions++) = p->view_position[1];
      *(positions++) = p->view_position[2];
      {
        unsigned int *bits = (unsigned int *) (positions++);
        life = 1.0f - (p->life / p->life_total);
        *bits = (p->flip_v << 1) | p->flip_u;
      }
      curve_vector(&def->colour_curve, life, colour);
      alpha = curve_scalar(&def->alpha_curve, life);
      *(colours++) = colour[0];
      *(colours++) = colour[1];
      *(colours++) = colour[2];
      *(colours++) = alpha;
      rotation = curve_scalar(&def->rotation_curve, life);
      angle = (int) ((((rotation * p->rotation_scale) + p->rotation_base) * 2048.0f) / 360.0f);
      cosine = particle_sin_table[(angle + 512) & 0x7ff];
      sine = particle_sin_table[angle & 0x7ff];
      *(shapes++) = cosine;
      *(shapes++) = sine;
      *(shapes++) = (float) (p->size * 0.5);
      *(shapes++) = (float) (p->size * 0.5);
      new_var = &effect_system.textures[p->frames->textures[p->frame]];
      record = (int *) (((char *) (*new_var).raster) + raster_gs_offset);
      ((volatile int *) packets)[2] = record[2];
      ((volatile int *) packets)[3] = record[3];
      if ((def->flags & 0xc00) == 0)
      {
        packets[0] = 0x8000000044ULL;
      }
      else
      {
        packets[0] = 0x8000000048ULL;
      }
      packets += 2;
      entry++;
    }
    while ((++i) < header->count);
  }
  particle_submitted = entry;
  rwsky_dma_open_packet(0x88000501UL, -3);
  if (dma_cursor)
  {
    do
    {
      u128 _w;
      unsigned long _l = 0x10000001ULL;
      unsigned long _h = 0x6c0103cf01000404ULL;
      asm volatile("pcpyld %0, %1, %2" : "=r"(_w) : "r"(_h), "r"(_l));
      *(((u128 *) dma_cursor)++) = _w;
    }
    while (0);
    do
    {
      u128 _w;
      unsigned long _l = 0xb02e400000000000ULL;
      unsigned long _h = 0x0000424242412e6ULL;
      asm volatile("pcpyld %0, %1, %2" : "=r"(_w) : "r"(_h), "r"(_l));
      *(((u128 *) dma_cursor)++) = _w;
    }
    while (0);
    do
    {
      u128 _w;
      unsigned long _l = 0xf0000000ULL;
      unsigned long _h = 0ULL;
      asm volatile("pcpyld %0, %1, %2" : "=r"(_w) : "r"(_h), "r"(_l));
      *(((u128 *) dma_cursor)++) = _w;
    }
    while (0);
    rwsky_dma_open_packet(1, 0);
  }
  return 1;
}
