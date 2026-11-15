/* atomic_apply_world_lights: decomp-permuter's try (2026-11-15): 26 words differ from the original's, where src/atomic_apply_world_lights.c has 39.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void atomic_apply_world_lights(int unused0, RpAtomic *atomic, int unused2)
{
  RwMatrix inverse;
  RwMatrix *ltm;
  float new_var;
  RpGeometry *geometry;
  MeshHeader *mesh;
  void *new_var2;
  float scale;
  float inverse_scale;
  float sum;
  if (atomic_lights_off)
  {
    return;
  }
  geometry = atomic->geometry;
  new_var2 = atomic->frame;
  ltm = RwFrameGetLTM(new_var2);
  RwMatrixInvert(&inverse, ltm);
  new_var = inverse.at.x;
  if ((ltm->flags & 3) == 3)
  {
    scale = 1.0f;
    inverse_scale = scale;
  }
  else
  {
    if (&inverse)
    {
      sum = ((new_var * new_var) + (inverse.at.y * inverse.at.y)) + (inverse.at.z * inverse.at.z);
 do { asm("sqrt.s %0, %1" : "=f"(scale) : "f"(sum)); inverse_scale = scale; } while (0);
    }
    else
    {
      sum = ((new_var * new_var) + (inverse.at.y * inverse.at.y)) + (inverse.at.z * inverse.at.z);
      asm("sqrt.s %0, %1" : "=f"(scale) : "f"(sum));
      inverse_scale = scale;
    }
    if (0.0f < scale)
    {
      inverse_scale = 1.0f / scale;
    }
  }
  mesh = geometry->mesh;
  world_lights_for_atomic(&inverse, ((char *) (*((char **) ((((char *) mesh) + mesh->record_offset) + 0x18)))) + 12, scale, inverse_scale);
}
