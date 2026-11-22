/* water_ripple_mesh: decomp-permuter's try (2026-11-22): 6 words differ from the original's, where src/water_ripple_mesh.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void water_ripple_mesh(int grid_index, void *model)
{
  RwV3d n;
  RwV3d eye;
  float t[4] __attribute__((aligned(16)));
  RwV3d dir;
  RwV3d view;
  RwV3d point;
  WaterGrid *grid;
  WaterGrid *g;
  RwV3d *normal;
  WaterMeshAtomic *atomic;
  WaterMeshGeometry *geometry;
  RwV3d *positions;
  float *uvs;
  float *uv;
  float k;
  float len;
  int i;
  eye.x = game_camera.eye.x;
  eye.y = game_camera.eye.y;
  eye.z = game_camera.eye.z;
  grid_index = grid_index - 1;
  if (((unsigned int) grid_index) >= 64)
  {
    return;
  }
  ;
  if ((&water_grids[grid_index])->used == 0)
  {
    return;
  }
  normal = &water_grids[grid_index].normal;
  n.x = normal->x;
  n.y = normal->y;
  n.z = normal->z;
  {
    float *pv;
    pv = t;
    t[0] = n.x;
    pv[1] = n.y;
    pv[2] = n.z;
    asm __volatile__("lqc2 $vf5, 0(%2)\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvrsqrt Q, $vf0w, $vf4x\n\tvwaitq\n\tvmulq.xyz $vf5, $vf5, Q\n\tvnop\n\tsqc2 $vf5, 0(%2)" : "=m"(*((Vec4f *) pv)) : "0"(*((Vec4f *) pv)), "r"(pv));
    n.x = t[0];
    n.y = pv[1];
    n.z = pv[2];
  }
  atomic = model_first_atomic(model);
  geometry = atomic->geometry;
  positions = geometry->morph->vertices;
  uvs = geometry->uvs;
  if (uvs == 0)
  {
    if (1)
    {
    }
    return;
  }
  g = grid;
  RpGeometryLock(geometry, 0x16);
  if ((&water_grids[grid_index])->vertex_count > 0)
  {
    i = 0;
    uv = uvs;
    do
    {
      WaterLayer *layer = g->layers;
      if (layer->uv_mode == 1)
      {
        point.x = positions[i].x;
        point.y = positions[i].y;
        point.z = positions[i].z;
        view.x = eye.x - point.x;
        view.y = eye.y - point.y;
        view.z = eye.z - point.z;
        dir.x = view.x;
        dir.y = view.y;
        dir.z = view.z;
        k = (((view.x * n.x) + (view.y * n.y)) + (view.z * n.z)) * 2.0f;
        t[0] = view.x - (k * n.x);
        t[1] = view.y - (k * n.y);
        t[2] = view.z - (k * n.z);
        len = sqrtf(((t[0] * t[0]) + (t[1] * t[1])) + (t[2] * t[2]));
        t[0] /= len;
        t[1] /= len;
        t[2] /= len;
        uv[0] = 0.5f;
        uv[1] = 0.5f;
      }
      else
        if (layer->uv_mode == 2)
      {
        float u = ((float) (i % g->columns)) / ((float) g->columns);
        float v = ((float) (i / g->columns)) / ((float) g->rows);
        if (uvs != 0)
        {
          uv[0] = n.x + (layer->uv_scale * u);
          uv[1] = n.z + (layer->uv_scale * v);
        }
      }
      i++;
      uv += 2;
    }
    while (i < g->vertex_count);
  }
  RpGeometryUnlock(geometry);
}
