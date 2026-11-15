/* flashes_draw: decomp-permuter's try (2026-11-15): 18 words differ from the original's, where src/flashes_draw.c has 34.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void flashes_draw(void)
{
  Im3DVertex *verts;
  register int vertices asm("$23");
  int raster;
  int cmp_raster;
  int i;
  int j;
  Vec4f quad_a;
  Vec4f quad_b;
  float u;
  float v;
  float u1;
  float v1;
  float f2c;
  float f30;
  float f34;
  float f38;
  int fresh;
  int spin;
  RwV3d *fp;
  ParticleBurst *bursts;
  RwMatrix *view;
  FlashRecord *flashes;
  ParticleBurst *bursts2;
  gs_reg_set(1, 0);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(8, 0);
  RwRenderStateSet(12, 1);
  vertices = 0;
  raster = 0;
  verts = flash_vertices;
  bursts = particle_bursts;
  for (i = 0; i < 256; i++)
  {
    BurstParticle *p;
    if (!bursts[i].stamp)
    {
      continue;
    }
    p = bursts[i].particles;
    u = bursts[i].arg_b;
    v = bursts[i].arg_c;
    u1 = u + 0.25f;
    v1 = v + 0.25f;
    for (j = 0; j < bursts[i].count; j++)
    {
      if (j > 0)
      {
        p++;
      }
      cmp_raster = raster;
      if ((vertices >= 300) || (bursts[i].raster != ((void *) cmp_raster)))
      {
        if (vertices > 0)
        {
          if (rw_im3d_transform(flash_vertices, vertices, 0, 1))
          {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
          }
          verts = flash_vertices;
          vertices = 0;
        }
        RwRenderStateSet(1, (int) bursts[i].raster);
        raster = (int) bursts[i].raster;
      }
      if (p->life <= 0)
      {
        continue;
      }
      if (bursts[i].locked > 0)
      {
        float cell_f = ((((float) (p->life_start - p->life)) / ((float) p->life_start)) * ((float) bursts[i].locked)) + 0.5f;
        int cell = (int) cell_f;
        if (cell > (bursts[i].locked - 1))
        {
          cell = bursts[i].locked - 1;
        }
        particle_atlas_cell(cell + bursts[i].unknown_94, &u, &v);
        u1 = u + 0.125f;
        v1 = v + 0.125f;
      }
      quad_a.v[0] = p->position.x;
      quad_a.v[1] = p->position.y;
      quad_a.v[2] = p->position.z;
      spin = p->spin_a;
      quad_b = p->vec4;
      view = (RwMatrix *) (&game_camera.view[0][0]);
      flash_quad_draw(verts, spin, (RwV3d *) (&quad_a), &quad_b, view, p->unknown_30, u, v, u1, v1);
      verts += 6;
      vertices += 6;
    }

  }

  flashes = flash_records;
  bursts2 = particle_bursts;
  for (i = 0; i < 16; i++)
  {
    FlashRecord *flash;
    if (flashes[i].fresh != 0)
    {
      flashes[i].fresh--;
    }
    if (update_counter != flashes[i].stamp)
    {
      if (flashes[i].stamp == (update_counter - 1))
      {
        flashes[i].fresh = 5;
      }
      if (flashes[i].fresh == 0)
      {
        continue;
      }
    }
    flash = &flashes[i];
    f2c = *((float *) (&flashes[i].unknown_2c));
    f30 = *((float *) (&flashes[i].unknown_30));
    f34 = flashes[i].unknown_34;
    f38 = flashes[i].unknown_38;
    if ((vertices >= 300) || (flashes[i].raster != ((void *) raster)))
    {
      if (vertices > 0)
      {
        if (rw_im3d_transform(flash_vertices, vertices, 0, 1))
        {
          RwIm3DRenderPrimitive(3);
          RwIm3DEnd();
        }
        verts = flash_vertices;
        vertices = 0;
      }
      RwRenderStateSet(1, (int) flash->raster);
      raster = (int) bursts2[i].raster;
    }
    quad_a.v[0] = (float) flash->colour[2];
    quad_a.v[1] = (float) flash->colour[1];
    quad_a.v[2] = (float) flash->colour[0];
    fresh = flashes[i].fresh;
    if (fresh != 0)
    {
      if (flashes[i].stamp == update_counter)
      {
        quad_a.v[3] = (((float) flash->colour[3]) * (5.0f - ((float) fresh))) / 5.0f;
      }
      else
      {
        quad_a.v[3] = (((float) flash->colour[3]) * ((float) fresh)) / 5.0f;
      }
    }
    else
    {
      quad_a.v[3] = (float) flash->colour[3];
    }
    quad_b.v[0] = flash->position.x;
    fp = &flash->position;
    quad_b.v[1] = fp->y;
    quad_b.v[2] = fp->z;
    flash_quad_draw(verts, 1792, (RwV3d *) (&quad_b), &quad_a, view, flash->strength, f2c, f30, f34, f38);
    verts += 6;
    vertices += 6;
  }

  if (vertices > 0)
  {
    if (rw_im3d_transform(flash_vertices, vertices, 0, 1))
    {
      RwIm3DRenderPrimitive(3);
      RwIm3DEnd();
    }
  }
  RwRenderStateSet(8, 1);
  view = (RwMatrix *) (&game_camera.view[0][0]);
  gs_reg_set(1, 1);
}
